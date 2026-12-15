"""Paint the final p_spiky UV atlas. Run with Python 3.9, Pillow and numpy."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageColor
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = "#d09a74"
HAIR = "#5a4636"


def box(rect, scale=1):
    x, y, w, h = rect
    return tuple(v * scale for v in (x, y, x + w, y + h))


def rgb(c):
    return np.array(ImageColor.getrgb(c), dtype=float)


def raster(values):
    return Image.fromarray(np.uint8(np.clip(np.rint(values), 0, 255)))


def bell(x, width):
    return np.exp(-(x / width) ** 2)


def hair_tile(u, v):
    # The five UV wedges end at their column midpoints. Most tip triangles
    # point up, one points down. Keep the middle broad and taper both ends.
    sector = np.floor(np.minimum(u, .999999) * 5).astype(int)
    local = u * 5 - sector - .5
    breadth = .12 + .88 * np.sin(np.pi * v) ** .87
    strand = local / breadth
    bend = .073 * np.sin(np.pi * v) * np.sin(4 * v + sector * 2.1)
    strand -= bend
    crown = bell(v - (.38 + .09 * np.sin(u * 2 * np.pi)), .29)
    front = .5 - .5 * np.cos(2 * np.pi * u)
    value = .49 + .21 * front + .33 * crown + .11 * np.sin(np.pi * v)
    # Broad bevel, recessed part and three fine fibers per facet.
    value += .27 * bell(strand + .09, .26) - .23 * bell(strand - .31, .11)
    for pos, width, light in [(-.35, .032, .22), (-.19, .046, .51),
                              (.04, .035, -.30), (.16, .03, .25)]:
        wiggle = .017 * np.sin(5 * v + sector + 9 * pos)
        value += light * bell(strand - pos - wiggle, width) * (.35 + .65 * crown)
    glint = bell(v - (.37 + .075 * np.sin(sector * 2)), .17)
    value += .65 * np.isin(sector, [1, 3]) * bell(strand + .16, .067) * glint
    value -= .17 * (bell(v, .09) + bell(v - 1, .11))
    return raster(value[..., None] * rgb(HAIR))


def hand_tile(u, v):
    value = .74 + .26 * bell(u - .53, .39) - .16 * bell(v, .17)
    value -= .10 * bell(v - .57, .065)
    for i, centre in enumerate([.30, .47, .64]):
        line = centre + (.50 - centre) * .33 * v + .019 * np.sin(5 * v + i)
        length = np.clip((v - .53 - .035 * i) * 6, 0, 1)
        value -= .33 * bell(u - line, .029) * length
        value += .095 * bell(u - line - .052, .041) * bell(v - .65, .15)
    return raster(rgb(SKIN) * value[..., None] ** [1, 1.25, 1.45])


def material(part, w, h, colour, u, v):
    tile = Image.new("RGB", (w * S, h * S))
    if part == "foot_L":
        on_canvas(leather, 0, 0, w, h, colour, tile, big=S, seed=19)
        gain = 1 - .51 * (v > .84) + .37 * bell(v - .79, .035)
        gain += .40 * bell(u - .20, .19) * bell(v - .50, .15)
        gain -= .24 * bell(u - .59 + .11 * v, .019)
    else:
        settings = {"torso": (7, 5, 75), "uparm_L": (13, 3, 65),
                    "forearm_L": (15, 2, 60), "hips": (21, 4, 68),
                    "thigh_L": (27, 4, 73), "shin_L": (31, 3, 66)}
        seed, count, angle = settings[part]
        panels = [(0, w)] if part != "torso" else [(0, w // 2), (w // 2, w - w // 2)]
        for index, (left, width) in enumerate(panels):
            on_canvas(folds, left, 0, width, h, colour, tile, big=S,
                      seed=seed + index, direction=angle, n=count, strength=1.20,
                      spread=26, round_=.35, drop=.19)
        gain = np.ones_like(u)
        if part == "torso":
            centre = (u * 2) % 1 - .5
            collar = .042 + .056 * (u < .5) * bell(centre, .22)
            gain -= .43 * (v < collar)
            gain += .20 * bell(v - collar + .014, .009)
            gain -= .15 * (u > .5) * bell(centre, .11) * bell(v - .36, .33)
        elif part == "forearm_L":
            gain -= .42 * (v > .927)
            gain += .17 * bell(v - .947, .014)
        elif part == "hips":
            gain -= .20 * bell(v, .11)
            gain -= .19 * bell(u - .5, .105) * v ** 2
    return raster(np.asarray(tile) * gain[..., None])


def bare_scalp(img, rect):
    x, y, w, h = rect
    face = np.asarray(img.crop(box(rect))).astype(float)
    row, col = np.mgrid[:h, :w]
    # With hairline=0 the kit still paints sideburns and one crown line.
    # Extend clean adjacent skin around the temples and into the crown.
    donor_col = np.clip(col, 8, w - 9)
    donor = face[np.maximum(row, 6), donor_col]
    edge = np.minimum(col, w - 1 - col)
    edge_mix = np.clip((8 - edge) / 2, 0, 1) * np.clip((56 - row) / 5, 0, 1)
    mix = np.maximum(edge_mix, np.clip((6 - row) / 2, 0, 1))
    shade = 1 - .11 * bell(row, 9) - .10 * np.clip((8 - edge) / 8, 0, 1)
    skin = donor * shade[..., None] ** [1, 1.25, 1.45]
    img.paste(raster(face + (skin - face) * mix[..., None]), (x, y))


def main():
    layout = json.loads((MODEL_DIR / "islands.json").read_text())
    parts = {p["part"]: p for p in layout["islands"] if not p["shares"]}
    base = Image.open(MODEL_DIR / "texture_base.png").convert("RGB")
    canvas = base.resize(tuple(n * S for n in base.size), Image.NEAREST)
    for name, p in parts.items():
        x, y, w, h = p["rect"]
        v, u = np.mgrid[0:h*S, 0:w*S]
        u, v = (u + .5) / (w*S), (v + .5) / (h*S)
        if name == "hair":
            tile = hair_tile(u, v)
        elif name == "hand_L":
            tile = hand_tile(u, v)
        elif name in ("neck", "head", "mouth"):
            continue
        else:
            tile = material(name, w, h, p["color"], u, v)
        canvas.paste(tile, (x*S, y*S))

    img = canvas.resize(base.size, Image.LANCZOS)
    islands_mask = Image.new("L", base.size)
    # At touching island borders, restrict the filter to that island.
    for p in parts.values():
        x, y, w, h = p["rect"]
        islands_mask.paste(255, box(p["rect"]))
        img.paste(canvas.crop(box(p["rect"], S)).resize((w, h), Image.LANCZOS), (x, y))
    img = Image.composite(img, base, islands_mask)
    hair_rect = parts["hair"]["rect"]
    # Reserve 48 value steps on the exact brown ramp for subsequent tinting.
    ramp = np.linspace(.28, 1.98, 48)
    values = np.asarray(img.crop(box(hair_rect)))[:, :, 0] / rgb(HAIR)[0]
    indices = np.abs(values[..., None] - ramp).argmin(axis=2)
    hair = raster(ramp[indices, None] * rgb(HAIR))
    img = img.quantize(colors=208, dither=Image.NONE).convert("RGB")
    img = paint_head(MODEL_DIR, img, skin=SKIN, iris="#4a3a2a", hair=HAIR,
                     brow_tilt=0, brow_weight=1.1, smile=.3, grin=0,
                     lash=.8, contrast=1.05, hairline=0, fringe=0)
    img.paste(hair, tuple(hair_rect[:2]))
    bare_scalp(img, parts["head"]["rect"])
    for p in parts.values():
        if p["uv"] == "tube" or p["part"] == "hair":
            x, y, w, h = p["rect"]
            img.paste(img.crop((x, y, x+1, y+h)), (x+w-1, y))
    sync_mouth_frames(MODEL_DIR, img).save(MODEL_DIR / "texture.png")


if __name__ == "__main__":
    main()
