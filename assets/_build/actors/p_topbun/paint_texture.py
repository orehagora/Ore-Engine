"""Paint the final p_topbun atlas from its UV layout and flat base."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageColor
from ps1cloth import folds, leather
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = "#d09a74"
HAIR = "#5a4636"


def grid(w, h, scale=S):
    return np.meshgrid(np.linspace(0, 1, w * scale), np.linspace(0, 1, h * scale))


def rgb(values):
    return Image.fromarray(np.clip(np.rint(values), 0, 255).astype(np.uint8))


def gauss(distance, width):
    return np.exp(-(distance / width) ** 2)


def hand(w, h):
    u, v = grid(w, h)
    value = .98 - .30 * (2 * u - 1) ** 2 - .11 * v
    value -= .14 * gauss(v, .09) + .10 * gauss(v - .55, .05)
    for center in (.27, .48, .69):
        track = center + .12 * (.52 - v)
        value -= .39 * gauss(u - track, .036) * np.clip((v - .51) * 7, 0, 1)
        value += .06 * gauss(u - track - .09, .07) * gauss(v - .57, .1)
    return rgb(ImageColor.getrgb(SKIN) * value[..., None] ** [1, 1.32, 1.7])


def fabric(part, w, h, color, seed):
    u, v = grid(w, h)
    if part == "torso":
        panels = []
        for back, width in enumerate((w // 2, w - w // 2)):
            panel = folds(width, h, color, n=5, seed=seed + back, direction=64,
                          spread=24, strength=1.22, round_=.34)
            pu, pv = grid(width, h)
            rim = (.087 if not back else .057) - .43 * (pu - .5) ** 2
            light = 1 - .32 * (pv < rim) + .14 * gauss(pv - rim, .013)
            light -= .15 * gauss(pv - rim - .020, .013)
            if back:
                light -= .13 * gauss(pu - .5, .105) * gauss(pv - .48, .37)
            panels.append(rgb(np.asarray(panel.resize(pu.shape[::-1], Image.BICUBIC)) * light[..., None]))
        tile = Image.new("RGB", (w*S, h*S))
        tile.paste(panels[0])
        tile.paste(panels[1], (panels[0].width, 0))
        return tile
    if part == "foot_L":
        tile = leather(w, h, color, seed=seed)
        light = 1 - .55 * (v > .84) + .22 * gauss(v - .81, .038)
        light -= .2 * gauss(u - .53 - .1*v, .027)
    else:
        tile = folds(w, h, color, seed=seed, n=5 if part == "hips" else 3,
                     direction=57, spread=26, strength=1.13)
        light = 1 - .15 * gauss(u - .25, .012)
        if part == "forearm_L":
            light = light * (1 - .35 * (v > .926) + .12 * gauss(v - .943, .014))
        if part == "hips":
            light -= .23 * gauss(v, .13)
    return rgb(np.asarray(tile.resize((w*S, h*S), Image.BICUBIC)) * light[..., None])


def combed_hair(w, h):
    u, v = grid(w, h)
    # Both meshes use this entire rectangle. The changing pitch wraps the bun
    # and follows the shell up into its narrowing crown.
    phase = u + .18 * (1-v)**1.65 + .035*np.sin(2*np.pi*u + 2*v)*np.sin(np.pi*v)
    sheen = gauss(v - .31 - .075*np.cos(2*np.pi*(u-.38)), .23)
    value = .83 + .42*sheen - .28*v**2 - .16*gauss(1-v, .13)
    value += .09*np.cos(2*np.pi*(u-.46))
    rng = np.random.default_rng(46)
    weights = rng.uniform(.65, 1.5, 14)
    bounds = np.r_[0, np.cumsum(weights)/weights.sum()]
    for i, (left, right) in enumerate(zip(bounds, bounds[1:])):
        width = right - left
        offset = (phase - left + .5) % 1 - .5
        value += rng.uniform(-.10, .11)*gauss(offset-width*.45, width*.36)
        value -= .32 * gauss(offset, width*.16)
        value += (.15 + .24*sheen) * gauss(offset-width*.29, width*.19)
        fine = width*rng.uniform(.55,.76)
        value -= .16*gauss(offset-fine, .006)
        if i in (1, 5, 8, 11):
            value += .78*gauss(offset-fine+.009, .011)*gauss(v-rng.uniform(.22,.40), .17)
    value *= 1 - .17*np.clip((v-.80)/.17, 0, 1)
    # Reduce to native resolution in scalar value space to preserve tintability.
    native = Image.fromarray(value.astype("float32")).resize((w,h), Image.LANCZOS)
    levels = np.round(np.maximum(np.asarray(native), .23)*48)/48
    levels[:, -1] = levels[:, 0]
    return rgb(levels[..., None] * ImageColor.getrgb(HAIR))


def bare_scalp(img, rect):
    x, y, w, h = rect
    u, v = grid(w, h, 1)
    side = abs(2*u-1)
    # Cover the helper's sideburns as well as its scalp, tapering the
    # restoration outside the eye and brow boxes.
    top = np.clip((.27-v)/.12, 0, 1)
    temple = np.clip((side-.72)/.065, 0, 1) * np.clip((.80-v)/.08, 0, 1)
    mask = np.maximum(top, temple)[..., None]
    value = 1 - .50*side**2 - .10*np.clip(1-v/.28, 0, 1)
    value -= .10*side**2*np.clip((v-.5)/.5, 0, 1)
    skin = ImageColor.getrgb(SKIN) * value[..., None]**[1,1.32,1.7]
    original = np.asarray(img.crop((x,y,x+w,y+h)))
    img.paste(rgb(original*(1-mask) + skin*mask), (x,y))


def main():
    data = json.loads((MODEL_DIR / "islands.json").read_text())
    parts = {e["part"]: e for e in data["islands"] if not e["shares"]}
    base = Image.open(MODEL_DIR / "texture_base.png").convert("RGB")
    canvas = base.resize((base.width*S, base.height*S), Image.NEAREST)
    for seed, (name, entry) in enumerate(parts.items(), 17):
        x,y,w,h = entry["rect"]
        if name in ("hair","head","mouth","neck"):
            continue
        tile = hand(w,h) if name == "hand_L" else fabric(name,w,h,entry["color"],seed)
        canvas.paste(tile, (x*S,y*S))
    img = canvas.resize(base.size, Image.LANCZOS).quantize(256, dither=Image.NONE).convert("RGB")
    # Keep sampled border texels inside their own materials across packed UVs.
    for name, entry in parts.items():
        if name in ("hair","head","mouth","neck"):
            continue
        x,y,w,h = entry["rect"]
        tile = img.crop((x,y,x+w,y+h))
        for edge, src in ((0,1),(h-1,h-2)):
            tile.paste(tile.crop((0,src,w,src+1)), (0,edge))
        for edge, src in ((0,1),(w-1,1 if entry["uv"]=="tube" else w-2)):
            tile.paste(tile.crop((src,0,src+1,h)), (edge,0))
        img.paste(tile, (x,y))
    img = paint_head(MODEL_DIR, img, skin=SKIN, hair=HAIR, iris="#4a3a2a",
                     contrast=1.05, brow_tilt=0, brow_weight=1.1, smile=.3,
                     grin=0, lash=.8, blush=.14, hairline=0, fringe=0)
    bare_scalp(img, parts["head"]["rect"])
    x,y,w,h = parts["hair"]["rect"]
    img.paste(combed_hair(w,h), (x,y))
    sync_mouth_frames(MODEL_DIR, img).save(MODEL_DIR / "texture.png")


if __name__ == "__main__":
    main()
