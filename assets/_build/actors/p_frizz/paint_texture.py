"""Paint the final p_frizz UV layout. Run with Python, Pillow and NumPy."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageDraw, ImageColor
from ps1cloth import folds, leather, on_canvas
from ps1face import paint_head, strands, sync_mouth_frames

MODEL = Path(__file__).resolve().parent
S = 4
SKIN = "#d09a74"


def raster(values):
    return Image.fromarray(np.uint8(np.clip(values, 0, 255)))


def skin(value):
    return raster(np.array(ImageColor.getrgb(SKIN)) * value[..., None] ** [1, 1.32, 1.7])


def frizz(w, h, polygons):
    rng = np.random.default_rng(313)
    y, x = np.mgrid[:h*S, :w*S] / S
    phase = 2 * np.pi * x / (w - 1)
    v = y / h
    # Bend the kit's lock pattern in different directions across the crown.
    warp = (3.6*np.sin(y*.22 + 2*np.sin(phase*3)) +
            2*np.sin(y*.49 + phase*4) + 4*np.sin(y*.085 + phase*2))
    locks = np.asarray(strands(w, h, (138,)*3).convert("L"), dtype=float)
    sample = locks[np.minimum(y.astype(int), h-1), np.rint(x + warp).astype(int) % w]
    ridge = np.cos((x + warp)*2*np.pi/(w/13) + 1.6*np.sin(phase*3 + y*.08))
    value = 142 + .85*(sample - np.median(locks)) + 19*ridge - 28*np.maximum(-ridge, 0)**4
    value += 15*np.exp(-((v-.24)/.23)**2) - 48*v**2
    strokes = Image.new("L", (w*S, h*S), 128)
    draw = ImageDraw.Draw(strokes)
    for i in range(1250):
        start = rng.uniform([0, -8], [w-1, h])
        length = rng.uniform(3, 17)
        t = np.linspace(0, 1, max(9, int(length*2)))
        angle = rng.uniform(-.95, .95)
        wobble = rng.uniform(.6, 2.3)*np.sin(t*rng.uniform(4, 13) + rng.uniform(0, 6))
        offset = length*t*np.sin(angle) + wobble
        px = start[0] + offset
        py = start[1] + length*t*np.cos(angle)
        tone = int(rng.choice([48, 73, 159, 185, 212, 239], p=[.18,.18,.22,.22,.16,.04]))
        width = int(rng.integers(2, 5))
        for wrap in (-w+1, 0, w-1):
            draw.line(list(zip((px+wrap)*S, py*S)), fill=tone, width=width)
    value += (np.asarray(strokes, dtype=float)-128)*.83
    # The receding shell's spikes end at different heights in the atlas.
    # Reused UV triangles have a common point; shade that tip only once.
    tips = set()
    for poly in polygons:
        if len(poly) == 3:
            top, middle, tip = sorted(poly, key=lambda p: p[1])
            if tip[1]-middle[1] > 8 and middle[1]-top[1] < 7:
                tips.add(tuple(tip))
    occlusion = np.zeros_like(value)
    for tx, ty in sorted(tips):
        occlusion = np.maximum(occlusion, np.exp(-((x-tx)/2.3)**2-((y-ty)/4.2)**2))
    value -= 35*occlusion
    return raster(np.clip(value + 138 - np.median(value), 24, 239)).convert("RGB")


def material(part, w, h, color):
    tile = Image.new("RGB", (w*S, h*S))
    y, x = np.mgrid[:h*S, :w*S] / S
    if part == "hand_L":
        value = .99 - .34*((x-7)/8)**2 - .13*(y/h)**2
        value -= .12*np.exp(-((y-14)/2)**2)
        for k in (4.3, 7.0, 9.8):
            line = k + .07*(21-y)
            value -= .38*np.exp(-((x-line)/.53)**2)*np.clip((y-13)/4, 0, 1)
            value += .08*np.exp(-((x-line-1.1)/.85)**2-((y-14)/2)**2)
        return skin(value)
    if part == "foot_L":
        on_canvas(leather, 0, 0, w, h, color, tile, seed=13)
        gain = 1 - .44*np.clip(y-6.7, 0, 1) + .17*np.exp(-((y-6.3)/.5)**2)
    elif part == "torso":
        half = w//2
        for side in (0, 1):
            on_canvas(folds, half*side, 0, half, h, color, tile, seed=21+side,
                      direction=67+side*35, n=6, strength=1.3)
        u = (x % half - half/2) / (half/2)
        collar = np.maximum(0, 1-(u/.56)**2)
        edge = np.where(x < half, 4.4, 3.6)*collar
        gain = 1 - .36*(y < edge) + .15*np.exp(-((y-edge)/.48)**2)*collar
        gain -= .14*(x >= half)*np.exp(-(u/.19)**2-((y-25)/22)**2)
        gain -= .13*np.clip((y-h+4)/3, 0, 1)
    else:
        seed, count, direction = {"hips": (16,5,64), "uparm_L": (7,3,64),
            "forearm_L": (12,3,112), "thigh_L": (20,2,64), "shin_L": (34,2,109)}[part]
        on_canvas(folds, 0, 0, w, h, color, tile, seed=seed, n=count, direction=direction)
        gain = np.ones_like(x)
        if part == "forearm_L":
            gain[y >= 23.5] *= .66
            gain += .14*np.exp(-((y-24)/.4)**2)
        if part == "hips":
            gain -= .22*np.exp(-((x-w/2)/4)**2)*np.clip((y-24)/12, 0, 1)
    return raster(np.asarray(tile)*gain[..., None])


def bare_scalp(img, rect):
    x, y, w, h = rect
    yy, xx = np.mgrid[:h, :w] + .5
    side = np.abs(2*xx/w-1)
    value = 1 - .525*side**2
    value -= .10*np.exp(-(yy/(8+8*side))**2)
    value -= .08*side**2*np.clip((yy-33)/28, 0, 1)
    # Cover the helper's zero-height crown band and both tapered sideburns.
    edge = np.minimum(xx, w-xx)
    mask = np.maximum(np.clip((9-yy)/4, 0, 1),
                      np.clip((8-edge)/2, 0, 1)*np.clip((48-yy)/4, 0, 1))
    img.paste(skin(value), (x, y), raster(mask*255))


def main():
    layout = json.loads((MODEL/"islands.json").read_text())
    base = Image.open(MODEL/"texture_base.png").convert("RGB")
    canvas = base.resize((base.width*S, base.height*S), Image.NEAREST)
    islands = {e["part"]: e for e in layout["islands"] if not e["shares"]}
    tiles = {}
    for part, entry in islands.items():
        x, y, w, h = entry["rect"]
        if part in ("head", "neck", "mouth"):
            continue
        tile = frizz(w, h, entry["polys"]) if part == "hair" else material(part, w, h, entry["color"])
        canvas.paste(tile, (x*S, y*S))
        # Filter each packed rectangle independently at its touching borders.
        small = tile.resize((w, h), Image.LANCZOS)
        if entry["uv"] == "tube":
            small.paste(small.crop((0, 0, 1, h)), (w-1, 0))
        tiles[part] = small
    sheet = canvas.resize(base.size, Image.LANCZOS)
    for part, tile in tiles.items():
        sheet.paste(tile, tuple(islands[part]["rect"][:2]))
    sheet = sheet.quantize(colors=256, dither=Image.NONE).convert("RGB")
    x, y, w, h = islands["hair"]["rect"]
    donor = sheet.crop((x,y,x+w,y+h)).convert("L").convert("RGB")
    sheet = paint_head(MODEL, sheet, skin=SKIN, hair="#5a4636", iris="#4a3a2a",
                       brow_tilt=0, brow_weight=1.1, contrast=1.05, smile=.3,
                       grin=0, lash=.8, hairline=0, fringe=0)
    sheet.paste(donor, (x,y))
    bare_scalp(sheet, islands["head"]["rect"])
    sync_mouth_frames(MODEL, sheet).save(MODEL/"texture.png")


if __name__ == "__main__":
    main()
