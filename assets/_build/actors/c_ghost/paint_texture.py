"""Paint c_ghost (cute ghost) in the exported UV layout: a white sheet with soft lavender shade toward the sides and the
hem, big dark oval eyes with one highlight and a thin upper lid, round pink blush, an open D smile with a tongue (a
smaller smile when closed); lavender bow tie with a darker knot and folds; party hat with lavender and white spiral
stripes, a deeper purple cuff and a lavender pom; mitten hands with a soft crease.
Colours are the picture's measured colours times a calibration in linear light (Ore shows paint ~1.45x brighter);
pale colours are darkened less than saturated ones so they do not go grey.
python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)"""
import json
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageDraw

ROOT = Path(__file__).resolve().parent
S = 4
# measured off library/refs/streamer_cute_ghost_ref.png
WHITE, LAV, EYE, BLUSH, MOUTH, MOUTHD, TONGUE = '#f2eaee', '#ddd2e6', '#42353f', '#e7adb8', '#b86e7b', '#6e2f3c', '#d9808f'
PURP, PURPD, HATW, HATP, CUFF, POM = '#c6a5df', '#9c80bd', '#ece2e9', '#aa90be', '#9f86b5', '#d1b0e5'
CAL = {WHITE: .42, LAV: .44, EYE: .8, BLUSH: .5, MOUTH: .55, MOUTHD: .7, TONGUE: .55,
       PURP: .48, PURPD: .5, HATW: .42, HATP: .5, CUFF: .5, POM: .48}
HEAD_R = [(.52, .295), (.6, .29), (.66, .286), (.73, .278), (.81, .266), (.87, .236), (.925, .2), (.965, .15), (.995, .085), (1.01, .0)]


def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): c = np.clip(c, 0, 1); return np.where(c <= .0031308, c * 12.92, 1.055 * c ** (1 / 2.4) - .055)
def col(h, k=1.0): return srgb(lin(np.array(ImageColor.getrgb(h), float) / 255) * CAL.get(h, .5) * k) * 255
def shade(h, light): return col(h) * np.clip(light, .05, 2)[..., None]
def fade(a): t = np.clip(a, 0, 1); return t * t * (3 - 2 * t)
def mix(a, b, m): return a + (b - a) * np.asarray(m, float)[..., None]
def grid(w, h): y, x = (np.indices((h * S, w * S)) + .5) / S; return x / w, 1 - y / h
def noise(w, h, seed, amp=.08):
    n = np.random.RandomState(seed).rand(h, w)
    n = np.asarray(Image.fromarray(np.uint8(n * 255)).resize((w * S, h * S), Image.NEAREST), float) / 255
    return 1 + amp * (n - .5) * 2
def sheet(w, h, light, lav, seed=1):  # white sheet blended toward lavender
    return mix(shade(WHITE, light * noise(w, h, seed, .025)), shade(LAV, light), np.clip(lav, 0, 1))
def box_xyz(box, w, h, axes='xz'):
    u, v = grid(w, h); (x0, y0, z0), (x1, y1, z1) = box
    A = {'x': (x0, x1), 'y': (y0, y1), 'z': (z0, z1)}
    a, b = A[axes[0]], A[axes[1]]
    return a[0] + u * (a[1] - a[0]), b[0] + v * (b[1] - b[0])


def paint(name, w, h, box):
    u, v = grid(w, h)
    if name == 'hips':  # tube: v = 1 at the top (z .2), 0 at the hem; lavender grows toward the hem, soft fold columns
        fold = .025 * np.cos(u * 2 * np.pi * 4)
        return sheet(w, h, .98 + fold - .05 * (1 - v), .32 + .4 * (1 - v), 2)
    if name in ('neck', 'thigh_L', 'shin_L', 'foot_L'):
        return sheet(w, h, .9 + 0 * u, .3 + 0 * u)
    if name in ('uparm_L', 'forearm_L'):
        return sheet(w, h, .92 + .08 * np.cos((u - .5) * np.pi) ** 2, .2 + 0 * u, 5)
    if name == 'torso':  # left half front view, right half back view; lavender toward the sides and lower down
        (x0, _, z0), (x1, _, z1) = box
        front = u < .5
        fx = np.where(front, u * 2, (1 - u) * 2)
        x, z = x0 + fx * (x1 - x0), z0 + v * (z1 - z0)
        edge = np.clip(np.abs(x) / .31, 0, 1)
        light = 1.0 - .08 * edge ** 2
        return sheet(w, h, light, .12 + .4 * edge ** 2 + .2 * fade((.4 - z) / .2), 3)
    if name == 'tie':  # front view: lavender wings, a darker knot, two fold lines on each wing
        x, z = box_xyz(box, w, h)
        light = 1.0 - .12 * np.abs(z - .52) / .06
        out = shade(PURP, light)
        knot = (np.abs(x) < .03)
        out = mix(out, shade(PURPD, 1.05 - 2 * np.abs(z - .52)), knot * 1.0)
        fold = np.exp(-((np.abs(z - .52) - (np.abs(x) - .03) * .45) / .006) ** 2) * (np.abs(x) > .035)
        return out * (1 - .14 * fold)[..., None]
    if name == 'hat':  # tube: spiral stripes, lavender and white
        stripe = ((u * 2 + v * 2.2) % 1) < .5
        out = mix(shade(HATW, .98 + 0 * u), shade(HATP, .98 + 0 * u), stripe * 1.0)
        return out * (.86 + .14 * np.cos((u - .5) * 2 * np.pi) ** 2)[..., None]
    if name == 'hat_cuff':
        return shade(CUFF, .9 + .1 * np.sin(v * np.pi))
    if name == 'hat_pom':
        return shade(POM, .85 + .2 * v)
    if name == 'hand_L':  # front view: soft mitten with a darker crease at the base of the thumb
        x, z = box_xyz(box, w, h)
        return sheet(w, h, .95 + .06 * v, .15 + .25 * (1 - v), 8)
    raise ValueError(name)


def head(w, h, box, open_=0.0):
    (x0, _, z0), (x1, _, z1) = box
    u, v = grid(w, h)
    x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
    r = np.abs(x) / np.maximum(np.interp(z, [q[0] for q in HEAD_R], [q[1] for q in HEAD_R]), .02)
    light = 1.01 - .06 * np.clip(r, 0, 1) ** 2
    face = sheet(w, h, light, .1 + .5 * np.clip(r, 0, 1) ** 3, 2)
    for sx in (-1, 1):                                                                          # round blush
        b = np.sqrt(((x - sx * .164) / .047) ** 2 + ((z - .672) / .036) ** 2)
        face = mix(face, shade(BLUSH, light), fade((1 - b) / .35))
    img = Image.fromarray(np.uint8(np.clip(face, 0, 255))); d = ImageDraw.Draw(img)
    P = lambda X, Z: ((X - x0) / (x1 - x0) * w * S, (1 - (Z - z0) / (z1 - z0)) * h * S)
    eye, lid = tuple(int(c) for c in col(EYE)), tuple(int(c) for c in col(EYE, .7))
    for sx in (-1, 1):
        cx, cz = sx * .11, .766
        d.ellipse([*P(cx - .04, cz + .07), *P(cx + .04, cz - .07)], fill=eye)                    # tall dark oval
        hx = cx - sx * .012
        d.ellipse([*P(hx - .009, cz + .048), *P(hx + .009, cz + .028)], fill=(236, 232, 238))    # one small highlight
    mc, md = tuple(int(c) for c in col(MOUTH)), tuple(int(c) for c in col(MOUTHD))
    tg = tuple(int(c) for c in col(TONGUE))
    # D smile: flat top at .688, round bottom; open_ 0 = a smaller D, 1 = the picture's open mouth
    hw = .05 + .01 * open_; bot = .612 - .012 * open_  # closed = the picture's open D, then wider and deeper
    d.chord([*P(-hw, .688 + (.688 - bot)), *P(hw, bot)], 0, 180, fill=md)
    d.chord([*P(-hw * .7, .688 - (.688 - bot) * .25), *P(hw * .7, bot + .004)], 0, 180, fill=tg)   # tongue
    d.line([P(-hw - .004, .689), P(hw + .004, .689)], fill=mc, width=int(S * 1.0))
    out = np.asarray(img.resize((w, h), Image.LANCZOS), float)
    out[:max(2, h // 25)] = col(WHITE, .9)
    return out


def main():
    spec = json.loads((ROOT / 'islands.json').read_text()); marks = json.loads((ROOT / 'marks.json').read_text())
    W, H = spec['texture']; atlas = Image.new('RGB', (W, H), tuple(int(c) for c in col(WHITE)))
    for e in spec['islands']:
        if e['shares'] or e['part'] in ('head', 'mouth'): continue
        x, y, w, h = e['rect']
        tile = Image.fromarray(np.uint8(np.clip(paint(e['part'], w, h, marks['parts'].get(e['part'])), 0, 255))).resize((w, h), Image.LANCZOS)
        if e['uv'] == 'tube': tile.paste(tile.crop((0, 0, 1, h)), (w - 1, 0))
        atlas.paste(tile, (x, y))
    hx, hy, hw, hh = next(e['rect'] for e in spec['islands'] if e['part'] == 'head')
    face = head(hw, hh, marks['head_box'])
    atlas.paste(Image.fromarray(np.uint8(np.clip(face, 0, 255))), (hx, hy))
    ma = spec['mouth_anim']; tx, ty, tw, th = ma['target']
    for n, o in (('closed', 0), ('half', .5), ('open', 1)):
        f = face if not o else head(hw, hh, marks['head_box'], o)
        atlas.paste(Image.fromarray(np.uint8(np.clip(f, 0, 255))).crop((tx - hx, ty - hy, tx - hx + tw, ty - hy + th)), tuple(ma['frames'][n][:2]))
    atlas.save(ROOT / 'texture.png'); print('painted', atlas.size)


if __name__ == '__main__':
    main()
