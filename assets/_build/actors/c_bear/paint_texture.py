"""Paint c_bear (cute bear in a hoodie) in the exported UV layout: warm brown fur, pale round muzzle and inner ears,
dark triangle nose, tall dark-brown eyes with one square highlight, short curved brows, small smile; blue hoodie with
a folded-down hood collar, pale drawstrings with square ends, folded sleeve cuffs, kangaroo pocket, ribbed hem; fur
mittens with finger lines; round paw feet with three toe marks.
Colours are the picture's measured colours times a calibration in linear light (Ore shows paint ~1.45x brighter);
pale colours are darkened less than saturated ones so they do not go grey.
python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)"""
import json, sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageDraw

ROOT = Path(__file__).resolve().parent
S = 4
# measured off library/refs/streamer_cute_bear_in_a_hoodie_ref.png
FUR, FURL, MUZ, INNER, NOSE, EYE = '#a8682e', '#bb7738', '#cfac84', '#cc9c6a', '#5a2e17', '#3a2012'
BLUE, STR = '#5888b0', '#d6cfb8'
CAL = {FUR: .42, FURL: .42, BLUE: .44, NOSE: .7, EYE: .8, MUZ: .4, INNER: .44, STR: .55}   # try 2: measured Ore vs picture
TORSO_R = [(.2, .236), (.28, .252), (.42, .25), (.52, .236), (.595, .195), (.655, .12)]
HEAD_R = [(.735, .19), (.80, .238), (.85, .252), (.91, .246), (.98, .228), (1.04, .19), (1.088, .11)]


def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): c = np.clip(c, 0, 1); return np.where(c <= .0031308, c * 12.92, 1.055 * c ** (1 / 2.4) - .055)
def col(h, k=1.0): return srgb(lin(np.array(ImageColor.getrgb(h), float) / 255) * CAL.get(h, .55) * k) * 255
def shade(h, light): return col(h) * np.clip(light, .05, 2)[..., None]
def fade(a): t = np.clip(a, 0, 1); return t * t * (3 - 2 * t)
def mix(a, b, m): return a + (b - a) * np.asarray(m, float)[..., None]
def grid(w, h): y, x = (np.indices((h * S, w * S)) + .5) / S; return x / w, 1 - y / h
def noise(w, h, seed, amp=.08):
    n = np.random.RandomState(seed).rand(h, w)
    n = np.asarray(Image.fromarray(np.uint8(n * 255)).resize((w * S, h * S), Image.NEAREST), float) / 255
    return 1 + amp * (n - .5) * 2
def fur(w, h, light, seed=1): return shade(FUR, light * noise(w, h, seed, .06))


def paint(name, w, h, box):
    u, v = grid(w, h)
    if name in ('hips', 'thigh_L', 'shin_L'):
        return fur(w, h, .72 + .38 * np.cos((u - .5) * np.pi) ** 2 + .05 * v)
    if name == 'neck':  # fur in the V of the hood, shadowed under the chin
        return fur(w, h, .62 + .12 * (1 - v))
    if name == 'torso':  # left half front view, right half back view
        (x0, _, z0), (x1, _, z1) = box
        front = u < .5
        fx = np.where(front, u * 2, (1 - u) * 2)
        x, z = x0 + fx * (x1 - x0), z0 + v * (z1 - z0)
        hw = np.interp(z, [r[0] for r in TORSO_R], [r[1] for r in TORSO_R])
        edge = np.clip(np.abs(x) / hw, 0, 1)
        light = 1.02 - .4 * edge ** 3 + .1 * (z - .4)
        light -= .12 * np.exp(-((np.abs(x) - .17) / .02) ** 2) * fade((.5 - z) / .1)        # soft side folds
        light -= .1 * fade((z - .54) / .05) * front                                          # shadow under the hood
        hem = fade((.245 - z) / .01)                                                         # ribbed hem band
        light = light * (1 - .08 * hem) * (1 - .05 * hem * (np.abs(np.sin(x * 160)) > .5))
        light -= .2 * np.exp(-((z - .248) / .006) ** 2)                                      # hem seam
        light -= .3 * fade((.212 - z) / .012)
        return shade(BLUE, light * noise(w, h, 4, .03))
    if name == 'torso_pocket':  # front of the pocket: darker rim, dark opening slits on both slanted sides
        light = 1.02 - .2 * (fade((np.abs(u - .5) - .4) / .08) + fade((.08 - v) / .08) + fade((v - .9) / .1))
        return shade(BLUE, light)
    if name == 'hood':  # tube across the roll: centre column = top (lit), edges = underside
        light = .58 + .4 * np.cos((u - .5) * np.pi) ** 2 - .05 * np.abs(np.sin(v * 9 * np.pi)) ** 4
        light -= .12 * fade((np.abs(v - .5) - .4) / .1)                                       # the ends in the V
        return shade(BLUE, light * noise(w, h, 5, .03))
    if name == 'strings':
        (_, _, z0), (_, _, z1) = box
        z = z0 + v * (z1 - z0)
        light = .9 + .15 * np.cos((u - .5) * 6) - .3 * np.exp(-((z - .517) / .006) ** 2) - .1 * fade((.49 - z) / .02)
        return shade(STR, light)
    if name == 'nose':
        return shade(NOSE, .8 + .5 * fade((v - .5) / .5) * np.exp(-((u - .5) / .25) ** 2))
    if name == 'ears':
        (x0, _, z0), (x1, _, z1) = box
        x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
        r = np.sqrt((np.abs(x) - .2) ** 2 + (z - 1.035) ** 2)
        light = 1.0 - .3 * fade((r - .06) / .035) + .1 * (z - 1.03) / .09
        out = shade(FURL, light * noise(w, h, 6, .05))
        return mix(out, shade(INNER, 1.02 - .15 * (r / .055)), fade((.057 - r) / .006))
    if name in ('uparm_L', 'forearm_L'):
        light = .74 + .38 * np.cos((u - .5) * np.pi) ** 2 + .05 * v
        if name == 'forearm_L':  # folded cuff: a dark fold line, the cuff below it a touch lighter
            light = light * (1 + .06 * fade((.33 - v) / .03)) - .32 * np.exp(-((v - .36) / .03) ** 2) - .15 * fade((.06 - v) / .06)
        return shade(BLUE, light * noise(w, h, 7, .03))
    if name == 'hand_L':  # side-view mitten (u = back->front, v = up): rounded light, three finger lines at the bottom
        light = .78 + .34 * np.exp(-((u - .45) / .35) ** 2 - ((v - .5) / .45) ** 2)
        fingers = (np.abs(np.sin(u * 3 * np.pi)) < .12) * fade((.32 - v) / .1) * (u > .2) * (u < .85)
        return fur(w, h, 1.3 * light * (1 - .3 * fingers), 8)   # try 3: hands measured 25% dark in Ore
    if name == 'foot_L':  # front view: rounded paw, lighter toe pad, three short dark toe marks
        (x0, _, z0), (x1, _, z1) = box
        cx = (x0 + x1) / 2; x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
        light = .82 + .3 * np.exp(-((x - cx) / .08) ** 2) - .15 * fade((.015 - z) / .015)
        out = shade(FURL, 1.25 * light * noise(w, h, 9, .05))
        toes = sum(np.exp(-((x - cx - dx) / .006) ** 2) for dx in (-.035, 0, .035)) * fade((.05 - z) / .01) * fade((z - .012) / .01)
        return out * (1 - .55 * np.clip(toes, 0, 1))[..., None]
    raise ValueError(name)


def head(w, h, box, open_=0.0):
    (x0, _, z0), (x1, _, z1) = box
    u, v = grid(w, h)
    x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
    r = np.abs(x) / np.interp(z, [q[0] for q in HEAD_R], [q[1] for q in HEAD_R])
    light = 1.02 - .4 * np.clip(r, 0, 1) ** 3 + .15 * (z - .85)
    face = shade(FUR, light * noise(w, h, 2, .05))
    face = mix(face, shade(FURL, light), .5 * np.exp(-(x / .1) ** 2 - ((z - .96) / .06) ** 2))   # lighter forehead
    m = np.sqrt((x / .102) ** 2 + ((z - .80) / .058) ** 2)                                          # pale round muzzle
    face = mix(face, shade(MUZ, 1.04 - .18 * m ** 2 - .1 * fade((.775 - z) / .03)), fade((1 - m) / .08))
    img = Image.fromarray(np.uint8(np.clip(face, 0, 255))); d = ImageDraw.Draw(img)
    P = lambda X, Z: ((X - x0) / (x1 - x0) * w * S, (1 - (Z - z0) / (z1 - z0)) * h * S)
    eye, brow, dark = tuple(int(c) for c in col(EYE)), tuple(int(c) for c in col(EYE, 1.4)), tuple(int(c) for c in col(NOSE, .6))
    for sx in (-1, 1):
        cx, cz = sx * .113, .89
        d.ellipse([*P(cx - .033, cz + .053), *P(cx + .033, cz - .053)], fill=eye)                  # tall dark eye
        d.ellipse([*P(cx - .03, cz - .01), *P(cx + .03, cz - .05)], fill=tuple(int(c) for c in col(EYE, 1.9)))  # warm lower half
        d.ellipse([*P(cx - .024, cz + .044), *P(cx + .024, cz - .03)], fill=eye)
        hx = cx + sx * .006
        d.rectangle([*P(hx - .01, cz + .036), *P(hx + .01, cz + .016)], fill=(235, 232, 225))    # one square highlight
        d.line([P(cx - .04, .955), P(cx - .015, .968), P(cx + .02, .968), P(cx + .04, .957)], fill=brow, width=int(S * 2))
    # smile: a short line down from the nose, then a curved mouth
    d.line([P(0, .815), P(0, .79)], fill=dark, width=int(S * 1.5))
    if open_ <= 0:
        d.line([P(-.045, .79), P(-.03, .776), P(-.012, .772), P(0, .784), P(.012, .772), P(.03, .776), P(.045, .79)], fill=dark, width=int(S * 1.5))
    else:
        dz = .03 * open_
        d.chord([*P(-.04, .795), *P(.04, .785 - dz - .012)], 0, 180, fill=(40, 12, 10))
        d.ellipse([*P(-.02, .78 - dz * .3), *P(.02, .773 - dz - .008)], fill=tuple(int(c) for c in col('#c8606a', 1.2)))
    out = np.asarray(img.resize((w, h), Image.LANCZOS), float)
    out[:max(2, h // 25)] = col(FUR, .8)
    return out


def main():
    spec = json.loads((ROOT / 'islands.json').read_text()); marks = json.loads((ROOT / 'marks.json').read_text())
    W, H = spec['texture']; atlas = Image.new('RGB', (W, H), tuple(int(c) for c in col(FUR)))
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
