"""Paint c_frog (cute frog wizard) in the exported UV layout: green frog skin with a cream lower jaw and belly, a huge
open smile (dark red mouth, lighter tongue), two nostrils, cartoon eyes (cream eyeball, big dark pupil, one highlight,
green lids), purple wizard hat and robe with soft folds, gold trim bands.
Front-projected parts (head, ears, hands, belly) are painted from world coordinates using boxes.json from the build.
python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)"""
import json, sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, metal, on_canvas

ROOT = Path(__file__).resolve().parent
S = 4
GREEN, GREEN_D, CREAM, PURPLE, HATP, GOLD = '#7b973a', '#55702a', '#d8c59a', '#723f79', '#8a4c92', '#d4a22b'
RED, MDARK, PUPIL, EYEW, LINE = '#b0503f', '#4a1a1c', '#2a2220', '#e4d6b0', '#2e3416'
DARK = .68   # Ore shows actor paint brighter than painted (c_fox measured ~1.45x): calibrated against the Ore shot


def rgb(c): return np.array(ImageColor.getrgb(c), float)
def fade(a): t = np.clip(a, 0, 1); return t * t * (3 - 2 * t)
def mix(base, col, m): return base + (np.broadcast_to(col, base.shape) - base) * np.asarray(m, float)[..., None]
def shade(c, light): return rgb(c) * np.maximum(light, .1)[..., None]


def material(fn, w, h, colour, **kw):
    c = Image.new('RGB', (w * S, h * S)); on_canvas(fn, 0, 0, w, h, colour, c, big=S, **kw); return np.asarray(c, float)


def grid(w, h): y, x = (np.indices((h * S, w * S)) + .5) / S; return x, y, x / w, y / h


def world(box, w, h, mode='front'):
    """world (horizontal, z) of every supersampled pixel of a front-projected island (kit: u = x, v = z)."""
    lo, hi = box; x, y, u, v = grid(w, h)
    X = lo[0] + (x - .5) / (w - 1) * (hi[0] - lo[0]); Z = lo[2] + (1 - (y - .5) / (h - 1)) * (hi[2] - lo[2])
    return X, Z


HS, HZ = 1.2, .71   # the build scales the head group 1.2x about z .71: paint in the unscaled frame
def unscale(X, Z): return X / HS, HZ + (Z - HZ) / HS


def skin(X, Z, light):
    rng = np.random.RandomState(3)
    mott = .05 * np.sin(X * 90 + np.sin(Z * 70) * 2) * np.sin(Z * 110)
    return shade(GREEN, light + mott)


def mouth_lines(X, k):
    """top and bottom of the open smile (metres); k = 0 resting (the picture), 1 half, 2 open (centre drops)."""
    t = np.clip(np.abs(X) / .262, 0, 1)
    top = .9 + .024 * t ** 2
    win = np.cos(np.clip(X / .12, -1, 1) * np.pi / 2) ** 2
    bot = top - (.082 + .012 * k * win) * (1 - t ** 2) ** .75
    return top, bot


def head(box, w, h, k=0):
    X, Z = unscale(*world(box, w, h))
    r = np.sqrt((X / .34) ** 2 + ((Z - .88) / .2) ** 2)
    light = 1.02 - .32 * fade((r - .55) / .5) + .08 * fade((Z - .93) / .08)
    col = skin(X, Z, light)
    top, bot = mouth_lines(X, k)
    inmouth = (np.abs(X) < .262) & (Z < top) & (Z > bot)
    # cream lower jaw: an oval under the mouth, the cheeks stay green at the sides
    jaw = ((X / .31) ** 2 + ((Z - .8) / .16) ** 2 < 1) & (Z < top + .004)
    jl = .98 - .22 * fade(((X / .31) ** 2 + ((Z - .79) / .15) ** 2 - .45) / .6)
    col = mix(col, shade(CREAM, jl), jaw * 1.0)
    # the open mouth: dark red throat at the top, a lighter tongue in the lower half
    tongue = (Z < bot + .035 * (1 - (X / .2) ** 2)) & (np.abs(X) < .2)
    mcol = mix(shade(MDARK, 1.0 + 0 * X), shade(RED, 1 - 2 * np.abs(X)), tongue * 1.0)
    col = mix(col, mcol, inmouth * 1.0)
    # dark lip line round the opening, thicker at the top; little dimples at the corners
    edge = (np.abs(X) < .275) & (((Z - top) > -.007) & ((Z - top) < .005) | ((Z - bot) > -.005) & ((Z - bot) < .004)) & (Z > bot - .006)
    col = mix(col, shade(LINE, 1 + 0 * X), edge * .85)
    for sx in (1, -1):
        cn = ((X - sx * .27) / .014) ** 2 + ((Z - .928) / .02) ** 2 < 1
        col = mix(col, shade(LINE, 1 + 0 * X), cn * .7)
        no = ((X - sx * .036) / .011) ** 2 + ((Z - .955) / .006) ** 2 < 1   # nostrils
        col = mix(col, shade(LINE, 1 + 0 * X), no * .9)
    return col


def eyes(box, w, h):
    X, Z = unscale(*world(box, w, h))
    col = np.zeros(X.shape + (3,))
    for sx in (1, -1):
        cx, cz = sx * .2, 1.08
        r = np.sqrt((X - cx) ** 2 + (Z - cz) ** 2)
        lid = skin(X, Z, 1.05 + 1.6 * (Z - cz) - .25 * fade((r - .09) / .02))
        ball = shade(EYEW, 1.02 - 1.2 * np.maximum(0, -(Z - cz) - .02) - .5 * fade((r - .06) / .02))
        e = mix(lid, ball, (r < .078) * 1.0)
        e = mix(e, shade(LINE, 1 + 0 * X), ((r > .074) & (r < .084)) * .8)
        pr = np.sqrt((X - cx + sx * .006) ** 2 + (Z - cz + .006) ** 2)
        e = mix(e, shade(PUPIL, 1 + 0 * X), (pr < .046) * 1.0)
        hl = np.sqrt((X - cx - .014) ** 2 + (Z - cz - .016) ** 2)
        e = mix(e, rgb('#fbf6ea'), (hl < .014) * 1.0)
        col = np.where((np.sign(X) == sx)[..., None], e, col)
    return col


def paint(name, w, h, boxes):
    x, y, u, v = grid(w, h)
    if name in ('hips', 'neck', 'thigh_L', 'shin_L'):
        return shade(GREEN, .72 + .38 * np.sin(np.pi * u) ** 2 - .1 * v)
    if name == 'foot_L':  # seen from above: lighter toes, darker heel
        X, Z = world(boxes[name], w, h)
        return shade(GREEN, .8 + .25 * (1 - v) + .1 * np.sin(np.pi * u))
    if name == 'hand_L':
        lo, hi = boxes[name]; X, Z = world(boxes[name], w, h)
        return shade(GREEN, .95 + .25 * np.exp(-((u - .5) / .3) ** 2 - ((v - .5) / .4) ** 2) - .15 * (1 - v))
    if name in ('belly', 'belly_low'):
        col = shade(CREAM, .96 - .2 * np.abs(u - .5) * 2 + (.05 if name == 'belly' else -.03) * (1 - v))
        return col * (1 - .06 * (np.sin(y * 2.2) > .85))[..., None]   # faint belly creases
    if name == 'torso':
        col = material(folds, w, h, PURPLE, direction=92, spread=18, seed=11, round_=.3)
        for c in (.25 - .07, .25 + .07):   # shadows where the robe's front edges lie over the belly
            col *= (1 - .35 * np.exp(-((u - c) / .02) ** 2))[..., None]
        return col
    if name == 'robe_skirt':
        col = material(folds, w, h, PURPLE, direction=90, spread=22, seed=12, round_=.3, drop=.3)
        return col * (1 - .2 * fade((v - .85) / .1))[..., None]
    if name == 'collar':
        col = material(folds, w, h, PURPLE, direction=10, n=3, spread=16, seed=13, round_=.3)
        return col * (1.1 - .35 * v)[..., None]
    if name == 'uparm_L':
        return material(folds, w, h, PURPLE, direction=80, spread=20, seed=14)
    if name == 'forearm_L':
        col = material(folds, w, h, PURPLE, direction=95, spread=16, seed=15, round_=.4)
        return col * (1.05 - .2 * v)[..., None]
    if name in ('trim_hem', 'trim_cuff_L'):
        col = shade(GOLD, .95 + .2 * np.sin(np.pi * u) ** 2 - .05 * np.sin(x * 3))
        return col * (1 - .3 * (np.exp(-((v - .06) / .07) ** 2) + np.exp(-((v - .94) / .07) ** 2)))[..., None]
    if name == 'hat':   # rows: band (bottom) to the bent tip (top)
        col = material(folds, w, h, HATP, direction=90, n=4, spread=24, seed=16, round_=.4)
        return col * (.82 + .3 * (1 - v) * 0 + .25 * (1 - np.abs(v - .45)))[..., None]
    if name == 'hat_brim':  # seen from above: darker in the crown's shadow, light along the rim
        lo, hi = boxes[name]; X, Z = world(boxes[name], w, h)
        r = np.sqrt(((u - .49) / .5) ** 2 + ((v - .42) / .5) ** 2)
        col = material(folds, w, h, HATP, direction=0, n=6, spread=40, seed=17, round_=.2)
        return col * (.72 + .38 * fade((r - .35) / .5))[..., None]
    raise ValueError(name)


def tile(a, w, h): return Image.fromarray(np.uint8(np.clip(a, 0, 255))).resize((w, h), Image.LANCZOS)


def main():
    spec = json.loads((ROOT / 'islands.json').read_text())
    boxes = json.loads((ROOT / 'boxes.json').read_text())
    W_, H_ = spec['texture']; atlas = Image.new('RGB', (W_, H_), (40, 40, 40))
    isl = {e['part']: e for e in spec['islands']}
    for e in spec['islands']:
        if e['shares'] or e['part'] in ('head', 'mouth', 'ears'): continue
        x, y, w, h = e['rect']
        t = tile(paint(e['part'], w, h, boxes), w, h)
        if e['uv'] == 'tube': t.paste(t.crop((0, 0, 1, h)), (w - 1, 0))
        atlas.paste(t, (x, y))
    x, y, w, h = isl['ears']['rect']; atlas.paste(tile(eyes(boxes['ears'], w, h), w, h), (x, y))
    hx, hy, hw, hh = isl['head']['rect']
    faces = {n: tile(head(boxes['head'], hw, hh, k), hw, hh) for n, k in (('closed', 0), ('half', 1), ('open', 2))}
    atlas.paste(faces['closed'], (hx, hy))
    tx, ty, tw, th = spec['mouth_anim']['target']
    mx, my, mw, mh = isl['mouth']['rect']
    atlas.paste(faces['closed'].crop((0, hh - min(hh, mh), min(hw, mw), hh)), (mx, my))   # filler under the frames
    for n, (fx, fy, fw, fh) in spec['mouth_anim']['frames'].items():
        atlas.paste(faces[n].crop((tx - hx, ty - hy, tx - hx + tw, ty - hy + th)), (fx, fy))
    atlas = Image.fromarray(np.uint8(np.clip(np.asarray(atlas, float) * DARK, 0, 255)))
    atlas.save(ROOT / 'texture.png')
    print('painted', atlas.size)


if __name__ == '__main__':
    main()
