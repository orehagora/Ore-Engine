"""Paint c_duck (cute duck in a raincoat) in the exported UV layout: yellow duckling with a lighter forehead, three-leaf
feather tuft, tall dark-brown eyes with one square highlight and a thin upper lid, round pink blush, a wide orange bill
(lighter ridge, two nostril dots) over a darker lower bill with a smiling mouth line; red bucket rain hat (lit crown,
darker turned-down brim edge); red raincoat with a placket seam, pointed collar, shaded sleeves with a cuff fold, three
gold buttons; yellow wing hands with finger lines; orange legs; teal wellies with a lighter top rim and dark sole.
Colours are the picture's measured colours times a calibration in linear light (Ore shows paint ~1.45x brighter).
python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)"""
import json
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageDraw

ROOT = Path(__file__).resolve().parent
S = 4
# measured off library/refs/streamer_cute_duck_in_a_raincoat_ref.png
YEL, YELL, RED, BILL, BILLD, TEAL, LEG, GOLD = '#efbb2d', '#f6cf4a', '#c21d1a', '#ea8a1c', '#cf6a10', '#2f8683', '#be5503', '#b98a2e'
EYE, BLUSH = '#43250f', '#f28c74'
TUFT = '#e9a51f'
CAL = {YEL: .39, YELL: .39, TUFT: .42, RED: .45, TEAL: .26, BILL: .45, BILLD: .45, LEG: .45}   # try 2: measured Ore vs picture
DEF = .5
HEAD_R = [(.625, .14), (.68, .212), (.75, .243), (.81, .247), (.875, .235), (.94, .2), (.99, .13)]
TORSO_R = [(.33, .222), (.42, .205), (.5, .195), (.565, .178), (.615, .13)]


def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): c = np.clip(c, 0, 1); return np.where(c <= .0031308, c * 12.92, 1.055 * c ** (1 / 2.4) - .055)
def col(h, k=1.0): return srgb(lin(np.array(ImageColor.getrgb(h), float) / 255) * CAL.get(h, DEF) * k) * 255
def shade(h, light): return col(h) * np.clip(light, .05, 2)[..., None]
def fade(a): t = np.clip(a, 0, 1); return t * t * (3 - 2 * t)
def mix(a, b, m): return a + (b - a) * np.asarray(m, float)[..., None]
def grid(w, h): y, x = (np.indices((h * S, w * S)) + .5) / S; return x / w, 1 - y / h
def noise(w, h, seed, amp=.08):
    n = np.random.RandomState(seed).rand(h, w)
    n = np.asarray(Image.fromarray(np.uint8(n * 255)).resize((w * S, h * S), Image.NEAREST), float) / 255
    return 1 + amp * (n - .5) * 2
def round_light(u): return .74 + .36 * np.cos((u - .5) * np.pi) ** 2   # tube: u=.5 is the front


def paint(name, w, h, box):
    u, v = grid(w, h)
    if name == 'hips':
        return shade(YEL, (round_light(u) + .08 * v) * noise(w, h, 1, .04))
    if name == 'neck':
        return shade(YEL, .7 + .1 * v)
    if name == 'thigh_L':
        return shade(LEG, round_light(u))
    if name == 'torso':  # left half front view, right half back view
        (x0, _, z0), (x1, _, z1) = box
        front = u < .5
        fx = np.where(front, u * 2, (1 - u) * 2)
        x, z = x0 + fx * (x1 - x0), z0 + v * (z1 - z0)
        hw = np.interp(z, [r[0] for r in TORSO_R], [r[1] for r in TORSO_R])
        edge = np.clip(np.abs(x) / hw, 0, 1)
        light = 1.02 - .38 * edge ** 3 + .12 * (z - .45)
        light -= .1 * fade((z - .57) / .04) * front                                   # shadow under the collar / chin
        seam = np.exp(-((x - .006) / .0045) ** 2) * front                              # placket seam right of the buttons
        light -= .32 * seam
        light += .06 * np.exp(-((x - .03) / .012) ** 2) * front                        # placket edge catching light
        return shade(RED, light * noise(w, h, 4, .035))
    if name == 'coat_skirt':  # tube, u=.5 front; v=1 top
        light = round_light(u) + .06 * v
        light -= .32 * np.exp(-((u - .5) / .012) ** 2)                                 # placket seam
        light -= .25 * fade((.12 - v) / .1)                                            # hem fold
        light -= .12 * np.exp(-((u - .32) / .03) ** 2) + .12 * np.exp(-((u - .68) / .03) ** 2)  # soft folds
        return shade(RED, light * noise(w, h, 5, .035))
    if name == 'collar':  # v=1 at the neck edge, 0 at the outer edge lying on the shoulders
        light = round_light(u) * (.95 + .15 * v) - .45 * fade((.12 - v) / .08)
        return shade(RED, light * noise(w, h, 6, .03))
    if name == 'buttons':
        r = np.sqrt(((u - .5) / .5) ** 2 + ((v % (1 / 3) - 1 / 6) / (1 / 6)) ** 2)
        light = 1.05 - .4 * fade((r - .6) / .4) + .25 * np.exp(-(((u - .4) / .15) ** 2 + ((v % (1 / 3) - .2) / .05) ** 2))
        return shade(GOLD, light)
    if name == 'brows':  # feather leaves: lighter centre ridge, darker edges, a tip
        light = 1.1 - .3 * (2 * np.abs(u - .5)) ** 2 - .1 * (1 - v) - .45 * fade((np.abs(u - .5) - .4) / .1)
        return shade(TUFT, light)
    if name == 'hat':  # crown: lit top, darker at the base
        light = (round_light(u) + .1 * v) * (1 - .12 * fade((.2 - v) / .2))
        return shade(RED, light * noise(w, h, 7, .045))
    if name == 'hat_brim':  # v=1 at the crown base, falling to the turned-down edge and its inner return
        light = round_light(u) * (1.02 - .05 * (1 - v)) - .1 * np.exp(-((v - .92) / .05) ** 2)
        light -= .3 * fade((.3 - v) / .1)                                               # turned-down edge band: shaded
        light -= .25 * fade((.08 - v) / .06)                                            # inner return: darker
        return shade(RED, light * noise(w, h, 8, .045))
    if name in ('uparm_L', 'forearm_L'):
        light = round_light(u) + .05 * v
        if name == 'forearm_L':
            light = light - .3 * np.exp(-((v - .3) / .04) ** 2) - .2 * fade((.08 - v) / .08)   # cuff fold, dark cuff edge
        return shade(RED, light * noise(w, h, 9, .035))
    if name == 'hand_L':  # front view: wing hand, rounded light, finger lines between the three fingers
        (x0, _, z0), (x1, _, z1) = box
        x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
        cx, cz = (x0 + x1) / 2, (z0 + z1) / 2
        light = .82 + .3 * np.exp(-((x - cx) / .05) ** 2 - ((z - cz - .01) / .06) ** 2)
        return shade(YEL, 1.1 * light * noise(w, h, 10, .04))
    if name == 'shin_L':  # boot shaft: lighter rolled top rim
        light = round_light(u) + .08 * v + .18 * fade((v - .8) / .1)
        light -= .15 * np.exp(-((v - .78) / .04) ** 2)
        return shade(TEAL, light * noise(w, h, 11, .035))
    if name == 'foot_L':  # front view of the boot foot: rounded toe light, dark sole
        (x0, _, z0), (x1, _, z1) = box
        cx = (x0 + x1) / 2; x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
        light = .86 + .3 * np.exp(-((x - cx) / .06) ** 2) - .5 * fade((.012 - z) / .008)
        return shade(TEAL, light * noise(w, h, 12, .035))
    if name == 'nose':  # upper bill seen from the front: lighter top ridge, darker underside, two nostrils
        (x0, _, z0), (x1, _, z1) = box
        x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
        zc = (z0 + z1) / 2
        light = .95 + .22 * fade((z - zc) / .03) * np.exp(-(x / .08) ** 2) - .08 * fade((zc - .02 - z) / .02)
        out = shade(BILL, light)
        nos = sum(np.exp(-(((x - sx * .03) / .007) ** 2 + ((z - zc - .012) / .005) ** 2)) for sx in (-1, 1))
        return out * (1 - .4 * np.clip(nos, 0, 1))[..., None]
    raise ValueError(name)


def head(w, h, box, open_=0.0):
    (x0, _, z0), (x1, _, z1) = box
    u, v = grid(w, h)
    x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
    r = np.abs(x) / np.interp(z, [q[0] for q in HEAD_R], [q[1] for q in HEAD_R])
    light = 1.02 - .38 * np.clip(r, 0, 1) ** 3 + .1 * (z - .8)
    face = shade(YEL, light * noise(w, h, 2, .04))
    face = mix(face, shade(YELL, light), .45 * np.exp(-(x / .11) ** 2 - ((z - .9) / .06) ** 2))       # lighter forehead
    # lower bill (front-projected wedge under the upper bill): darker orange
    lb = (np.abs(x) < .104 * np.sqrt(np.clip(1 - ((z - .689) / .03) ** 2, 0, 1)))
    face = mix(face, shade(BILL, .88 - .2 * fade((.68 - z) / .02)), lb.astype(float))
    img = Image.fromarray(np.uint8(np.clip(face, 0, 255))); d = ImageDraw.Draw(img)
    P = lambda X, Z: ((X - x0) / (x1 - x0) * w * S, (1 - (Z - z0) / (z1 - z0)) * h * S)
    eye, lid = tuple(int(c) for c in col(EYE)), tuple(int(c) for c in col(EYE, .7))
    blush = tuple(int(c) for c in col(BLUSH, 1.1))
    for sx in (-1, 1):
        cx, cz = sx * .096, .824
        d.ellipse([*P(sx * .155 - .024, .775 + .02), *P(sx * .155 + .024, .775 - .02)], fill=blush)     # round blush
        d.ellipse([*P(cx - .026, cz + .048), *P(cx + .026, cz - .048)], fill=eye)                         # tall dark eye
        hx = cx - .004
        d.rectangle([*P(hx - .01, cz + .032), *P(hx + .006, cz + .01)], fill=(236, 233, 226))           # one highlight
    dark = tuple(int(c) for c in col('#7a2a06'))
    if open_ <= 0:  # smile: the mouth line along the top of the lower bill, corners curling up
        d.line([P(-.1, .722), P(-.07, .711), P(-.035, .705), P(0, .703), P(.035, .705), P(.07, .711), P(.1, .722)], fill=dark, width=int(S * 1.1))
    else:
        dz = .022 * open_
        d.chord([*P(-.036, .716), *P(.036, .694 - dz)], 0, 180, fill=(50, 12, 8))
        d.ellipse([*P(-.02, .698 - dz * .4), *P(.02, .688 - dz)], fill=tuple(int(c) for c in col('#d0606a', 1.2)))
        d.line([P(-.1, .722), P(-.036, .705)], fill=dark, width=int(S * 1.4)); d.line([P(.036, .705), P(.1, .722)], fill=dark, width=int(S * 1.4))
    out = np.asarray(img.resize((w, h), Image.LANCZOS), float)
    return out


def main():
    spec = json.loads((ROOT / 'islands.json').read_text()); marks = json.loads((ROOT / 'marks.json').read_text())
    W, H = spec['texture']; atlas = Image.new('RGB', (W, H), tuple(int(c) for c in col(YEL)))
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
    # texture repeat: the top row of an island at y=0 samples the bottom row; copy row 0 into the free bottom rows
    used = np.zeros((H, W), bool)
    for e in spec['islands']:
        x, y, w, h = e['rect']; used[y:y + h, x:x + w] = True
    for (fx, fy, fw, fh) in ma['frames'].values(): used[fy:fy + fh, fx:fx + fw] = True
    A = np.asarray(atlas).copy()
    for _ in range(3):  # bleed every island 3 px into the free sheet so edge samples keep the island's colour
        for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            sh = np.roll(np.roll(A, dy, 0), dx, 1); su = np.roll(np.roll(used, dy, 0), dx, 1)
            take = ~used & su; A[take] = sh[take]; used = used | take
    for yy in (H - 1, H - 2, H - 3):
        free = ~used[yy]; A[yy, free] = A[0, free]
    atlas = Image.fromarray(A)
    atlas.save(ROOT / 'texture.png'); print('painted', atlas.size)


if __name__ == '__main__':
    main()
