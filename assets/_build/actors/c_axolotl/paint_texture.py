"""Paint c_axolotl (cute axolotl) in the exported UV layout: pink skin, pale pink belly, darker pink feathery gills,
big dark oval eyes with one highlight and a thin upper lid, round blush, a wide U smile; blue sailor collar with a
white stripe near its edge, yellow neckerchief with a shaded knot; four-finger hands, toe marks on the feet.
Colours are the picture's measured colours times a calibration in linear light (Ore shows paint ~1.45x brighter);
pale colours are darkened less than saturated ones so they do not go grey.
python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)"""
import json
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageDraw

ROOT = Path(__file__).resolve().parent
S = 4
# measured off library/refs/streamer_cute_axolotl_ref.png
SKIN, SKINL, BELLY, GILL, GILLD = '#f2a5b7', '#f9b2c2', '#eec0c4', '#de6384', '#a3465e'
BLUE, WHITE, YEL, YELD, EYE, MOUTH, BLUSH = '#6d90b6', '#e8eef5', '#e4aa69', '#c98a3c', '#4a302c', '#b0607a', '#ec7f9c'
CAL = {SKIN: .5, SKINL: .5, BELLY: .55, GILL: .4, GILLD: .42, BLUE: .45, WHITE: .6, YEL: .62, YELD: .55, EYE: .8, MOUTH: .6, BLUSH: .5}
TORSO_R = [(.14, .19), (.2, .24), (.29, .262), (.38, .242), (.48, .208), (.58, .178), (.67, .12)]
HS = 1.06  # the build widens the head by this
HEAD_R = [(z, w * HS) for z, w in [(.705, .2), (.745, .31), (.80, .395), (.87, .43), (.94, .425), (1.01, .37), (1.075, .28), (1.125, .16)]]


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
def skin(w, h, light, seed=1): return shade(SKIN, light * noise(w, h, seed, .04))
def box_xyz(box, w, h, axes='xz'):
    u, v = grid(w, h); (x0, y0, z0), (x1, y1, z1) = box
    A = {'x': (x0, x1), 'y': (y0, y1), 'z': (z0, z1)}
    a, b = A[axes[0]], A[axes[1]]
    return a[0] + u * (a[1] - a[0]), b[0] + v * (b[1] - b[0])


def paint(name, w, h, box):
    u, v = grid(w, h)
    if name in ('hips', 'thigh_L', 'shin_L', 'uparm_L', 'forearm_L'):
        return skin(w, h, .78 + .3 * np.cos((u - .5) * np.pi) ** 2 + .04 * v)
    if name == 'neck':
        return skin(w, h, .72 + .1 * v)
    if name == 'torso':  # left half front view, right half back view; pale belly oval on the front
        (x0, _, z0), (x1, _, z1) = box
        front = u < .5
        fx = np.where(front, u * 2, (1 - u) * 2)
        x, z = x0 + fx * (x1 - x0), z0 + v * (z1 - z0)
        hw = np.interp(z, [r[0] for r in TORSO_R], [r[1] for r in TORSO_R])
        edge = np.clip(np.abs(x) / hw, 0, 1)
        light = 1.02 - .32 * edge ** 3 + .08 * (z - .3) - .12 * fade((.17 - z) / .05)
        light -= .1 * fade((z - .55) / .06) * front                                     # shadow under the collar
        out = skin(w, h, light, 3)
        m = np.sqrt((x / .145) ** 2 + ((z - .31) / .19) ** 2)
        return mix(out, shade(BELLY, light * (1.03 - .06 * m)), fade((1 - m) / .07) * front)
    if name == 'collar':  # seen from above: blue, white stripe near the outer edge, darker underside edge
        x, y = box_xyz(box, w, h, 'xy')
        r = np.sqrt((x / .25) ** 2 + ((y + .005) / .215) ** 2)
        light = .9 + .1 * (1 - r) - .05 * (y > 0)
        out = shade(BLUE, light * noise(w, h, 4, .03))
        stripe = fade((r - .78) / .03) * fade((.88 - r) / .03)
        stripe = np.maximum(stripe, (y < -.12) * fade((.03 - np.abs(np.abs(x) - (.05 + (y + .2) * .5) * .82)) / .015) * (r > .45))
        out = mix(out, shade(WHITE, .95), np.clip(stripe, 0, 1))
        return out * (1 - .18 * fade((r - .95) / .05))[..., None]
    if name == 'kerchief':
        x, z = box_xyz(box, w, h)
        knot = np.sqrt((x / .038) ** 2 + ((z - .588) / .026) ** 2)
        light = 1.0 + .08 * (z - .5) / .1 - .08 * np.abs(x) / .1
        out = shade(YEL, light)
        out = mix(out, shade(YELD, 1.05 - .25 * knot), fade((1.1 - knot) / .2) * (z > .555))
        fold = np.exp(-((np.abs(x) - .015 - (.56 - z) * .4) / .006) ** 2) * (z < .55)               # two soft fold lines
        return out * (1 - .12 * fold)[..., None]
    if name == 'ears':  # gills from the front: stalk lighter, fronds darker toward the tips, feather striations
        x, z = box_xyz(box, w, h)
        r = np.clip((np.abs(x) - .33) / .33, 0, 1)
        light = 1.0 - .15 * r + .05 * np.sin(x * 220 + z * 140)
        out = mix(shade(GILL, light * noise(w, h, 6, .06)), shade(GILLD, light), fade((r - .45) / .5))
        return out
    if name == 'tail':  # side view: u = y (back), v = z; top fin edge a touch lighter, belly side darker
        light = .82 + .22 * v - .1 * u
        return mix(skin(w, h, light, 9), shade(BELLY, light), .4 * fade((v - .7) / .3))
    if name == 'hand_L':  # front view: four finger lines on the lower part
        x, z = box_xyz(box, w, h)
        cx = (box[0][0] + box[1][0]) / 2
        light = .92 + .1 * v
        fing = (np.abs(np.sin((x - cx) / .032 * np.pi)) < .25) * fade((box[0][2] + .055 - z) / .015)
        return skin(w, h, light * (1 - .45 * fing), 8)
    if name == 'foot_L':  # from above: rounded light, three toe marks at the front (low y)
        x, y = box_xyz(box, w, h, 'xy')
        cx = (box[0][0] + box[1][0]) / 2
        light = .88 + .15 * np.exp(-((x - cx) / .07) ** 2)
        toes = sum(np.exp(-((x - cx - dx) / .006) ** 2) for dx in (-.03, 0, .03)) * fade((box[0][1] + .04 - y) / .01)
        return skin(w, h, light * (1 - .45 * np.clip(toes, 0, 1)), 7)
    raise ValueError(name)


def head(w, h, box, open_=0.0):
    (x0, _, z0), (x1, _, z1) = box
    u, v = grid(w, h)
    x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
    r = np.abs(x) / np.interp(z, [q[0] for q in HEAD_R], [q[1] for q in HEAD_R])
    light = 1.02 - .3 * np.clip(r, 0, 1) ** 3 + .12 * (z - .9) - .1 * fade((.75 - z) / .04)
    face = shade(SKIN, light * noise(w, h, 2, .03))
    face = mix(face, shade(SKINL, light), .6 * np.exp(-(x / .2) ** 2 - ((z - 1.02) / .09) ** 2))    # lighter forehead
    for sx in (-1, 1):                                                                          # round blush
        b = np.sqrt(((x - sx * .315) / .045) ** 2 + ((z - .84) / .03) ** 2)
        face = mix(face, shade(BLUSH, light), .75 * fade((1 - b) / .5))
    img = Image.fromarray(np.uint8(np.clip(face, 0, 255))); d = ImageDraw.Draw(img)
    P = lambda X, Z: ((X - x0) / (x1 - x0) * w * S, (1 - (Z - z0) / (z1 - z0)) * h * S)
    eye, lid = tuple(int(c) for c in col(EYE)), tuple(int(c) for c in col(EYE, .7))
    for sx in (-1, 1):
        cx, cz = sx * .262, .937
        d.ellipse([*P(cx - .035, cz + .056), *P(cx + .035, cz - .056)], fill=eye)                # tall dark oval
        d.ellipse([*P(cx - .028, cz - .005), *P(cx + .028, cz - .05)], fill=tuple(int(c) for c in col(EYE, 1.6)))  # warm lower half
        d.ellipse([*P(cx - .03, cz + .05), *P(cx + .03, cz - .025)], fill=eye)
        d.arc([*P(cx - .04, cz + .064), *P(cx + .04, cz - .03)], 200, 340, fill=lid, width=int(S * 1.2))  # thin upper lid
        hx = cx + .01
        d.rectangle([*P(hx - .011, cz + .04), *P(hx + .011, cz + .016)], fill=(240, 236, 236))   # one highlight
    mc = tuple(int(c) for c in col(MOUTH))
    pts = [(-.185, .866), (-.15, .846), (-.1, .828), (-.05, .82), (0, .818), (.05, .82), (.1, .828), (.15, .846), (.185, .866)]
    if open_ <= 0:
        d.line([P(*p) for p in pts], fill=mc, width=int(S * 1.6))
    else:
        dz = .04 * open_
        d.line([P(*p) for p in pts], fill=mc, width=int(S * 1.6))
        d.chord([*P(-.09, .832), *P(.09, .82 - dz - .01)], 0, 180, fill=(70, 20, 30))
        d.ellipse([*P(-.04, .815 - dz * .3), *P(.04, .812 - dz - .008)], fill=tuple(int(c) for c in col('#d0607a', 1.1)))
    out = np.asarray(img.resize((w, h), Image.LANCZOS), float)
    out[:max(2, h // 25)] = col(SKIN, .8)
    return out


def main():
    spec = json.loads((ROOT / 'islands.json').read_text()); marks = json.loads((ROOT / 'marks.json').read_text())
    W, H = spec['texture']; atlas = Image.new('RGB', (W, H), tuple(int(c) for c in col(SKIN)))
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
