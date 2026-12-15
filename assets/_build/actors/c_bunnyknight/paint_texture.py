"""Paint c_bunnyknight (cute bunny knight) in the exported UV layout: white fur, pink inner ears, tall dark oval eyes with
one highlight and a thin upper lid, pink nose, round blush, an open smile in all three mouth frames; steel breastplate
with a light centre ridge and a bright V rim, steel shoulder caps with a lame line, bracers and boots with light rims;
blue pleated tunic, blue cape with a lighter collar band, a round steel brooch; fluffy tail.
Colours are the picture's measured colours times a calibration in linear light (Ore shows paint ~1.45x brighter);
pale colours are darkened less than saturated ones so they do not go grey.
python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)"""
import json
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageDraw

ROOT = Path(__file__).resolve().parent
S = 4
# measured off library/refs/streamer_cute_bunny_knight_ref.png
FUR, FURD, PINK, STEEL, STEELD, STEELL = '#e5dbd5', '#c4b5af', '#e3939a', '#8c8b8a', '#62605e', '#c4c3c2'
BLUE, BLUEL, TUNIC = '#5f84a6', '#7aa0c4', '#7399ba'
EYE, NOSE, MOUTH, TONGUE, BLUSH = '#382b23', '#d67e84', '#7a3a3a', '#d27a7c', '#ec9aa2'
CAL = {FUR: .5, FURD: .48, PINK: .42, STEEL: .5, STEELD: .5, STEELL: .5, BLUE: .4, BLUEL: .4, TUNIC: .27,  # try 2: measured Ore vs picture
       EYE: .8, NOSE: .55, MOUTH: .7, TONGUE: .55, BLUSH: .5}
HEAD_R = [(.755, .11), (.785, .18), (.825, .222), (.876, .241), (.93, .226), (.985, .198), (1.04, .16), (1.085, .1), (1.103, .02)]
TORSO_R = [(.43, .11), (.47, .113), (.53, .128), (.6, .14), (.675, .132), (.725, .095)]
# ear spines (x, z, half width) as in the build; pink runs only up the standing part of each ear
EAR_R = [(-.112, 1.03, .052), (-.135, 1.16, .074), (-.168, 1.30, .094), (-.196, 1.445, .084), (-.21, 1.53, .052), (-.226, 1.594, 0)]
EAR_L = [(.112, 1.03, .052), (.135, 1.16, .07), (.16, 1.27, .078), (.2, 1.36, .07), (.26, 1.385, .056), (.33, 1.29, .042), (.378, 1.19, 0)]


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
def fur(w, h, light, seed=1): return shade(FUR, light * noise(w, h, seed, .035))
def steel(w, h, light, seed=5): return shade(STEEL, light * noise(w, h, seed, .025))
def box_xyz(box, w, h, axes='xz'):
    u, v = grid(w, h); (x0, y0, z0), (x1, y1, z1) = box
    A = {'x': (x0, x1), 'y': (y0, y1), 'z': (z0, z1)}
    a, b = A[axes[0]], A[axes[1]]
    return a[0] + u * (a[1] - a[0]), b[0] + v * (b[1] - b[0])


def spine_dist(x, z, sp):
    """(distance to the spine / local half width, index of the nearest segment + fraction)"""
    best, idx = np.full(x.shape, 9.0), np.zeros(x.shape)
    for i in range(len(sp) - 1):
        ax, az, aw = sp[i]; bx, bz, bw = sp[i + 1]
        dx, dz = bx - ax, bz - az; L2 = dx * dx + dz * dz
        t = np.clip(((x - ax) * dx + (z - az) * dz) / L2, 0, 1)
        d = np.hypot(x - ax - t * dx, z - az - t * dz) / np.maximum(aw + (bw - aw) * t, .012)
        m = d < best; best = np.where(m, d, best); idx = np.where(m, i + t, idx)
    return best, idx


def paint(name, w, h, box):
    u, v = grid(w, h)
    if name in ('hips', 'thigh_L', 'uparm_L', 'forearm_L', 'neck'):
        return fur(w, h, .86 + .22 * np.cos((u - .5) * np.pi) ** 2 + .04 * v)
    if name == 'torso':  # left half front view, right half back view: steel breastplate
        (x0, _, z0), (x1, _, z1) = box
        front = u < .5
        fx = np.where(front, u * 2, (1 - u) * 2)
        x, z = x0 + fx * (x1 - x0), z0 + v * (z1 - z0)
        hw = np.interp(z, [r[0] for r in TORSO_R], [r[1] for r in TORSO_R])
        e = np.clip(x / hw, -1, 1)
        light = 1.0 + .18 * e - .35 * np.abs(e) ** 3 + .1 * (z - .55) / .15                       # lit from the right of the picture
        light += .35 * np.exp(-((x - .004) / .01) ** 2) * front - .15 * np.exp(-((x + .012) / .01) ** 2) * front  # centre ridge
        out = steel(w, h, light)
        vz = .425 + .045 * np.clip(np.abs(x) / .1, 0, 1)                                         # the V bottom edge
        rim = fade((vz + .028 - z) / .006) * front
        out = mix(out, shade(STEELL, .95 + .1 * e), rim * .8)
        out = mix(out, shade(STEELD, 1), fade((vz + .034 - z) / .004) * fade((z - vz - .026) / .004) * front)
        return out * (1 - .25 * fade((z - .68) / .04))[..., None]                                    # shade under the collar
    if name == 'tunic':  # u around (6 pleats: light at the out-folds), v up
        light = .92 + .14 * np.cos(2 * np.pi * u * 6) - .22 * fade((v - .75) / .25) + .05 * (1 - v)
        out = shade(TUNIC, light * noise(w, h, 4, .02))
        return mix(out, shade(BLUEL, light * 1.05), .4 * fade((.08 - v) / .06))                    # a lighter hem
    if name == 'capelet':  # u around, v down from the collar: lighter collar band, soft vertical folds, darker hem
        band = fade((v - .8) / .03)
        light = .9 + .08 * np.cos(2 * np.pi * u * 4) - .12 * fade((.2 - v) / .2)
        out = shade(BLUE, light * noise(w, h, 6, .02))
        out = mix(out, shade(BLUEL, .95 + .1 * (v - .8) / .2), band)
        return out * (1 - .2 * np.exp(-((v - .79) / .012) ** 2))[..., None]
    if name == 'brooch':
        r = np.hypot(u - .5, v - .5) / .5
        return mix(shade(STEELL, 1.1 - .4 * r), shade(STEELD, 1), fade((r - .8) / .15))
    if name == 'ears':  # front view: white rim, pink inner up the standing part of each ear
        x, z = box_xyz(box, w, h)
        out = fur(w, h, .98 - .08 * np.clip((z - 1.05) / .5, 0, 1), 7)
        for sp, last in ((EAR_R, 4.6), (EAR_L, 2.9)):
            dd, idx = spine_dist(x, z, sp)
            pink = fade((.6 - dd) / .12) * fade((idx - .45) / .4) * fade((last - idx) / .5)
            out = mix(out, shade(PINK, 1.0 - .15 * dd), pink)
            out = out * (1 - .12 * fade((dd - .8) / .2) * fade((1.2 - idx) / 1))[..., None]          # darker near the root sides
        return out
    if name == 'hand_L':  # front view: four finger lines near the tips
        x, z = box_xyz(box, w, h)
        cx = (box[0][0] + box[1][0]) / 2
        fing = (np.abs(np.sin((x - cx) / .028 * np.pi)) < .2) * fade((box[0][2] + .05 - z) / .015)
        return fur(w, h, (.92 + .1 * v) * (1 - .3 * fing), 8)
    if name == 'shin_L':  # steel boot shaft: light cuff rim at the top
        light = .78 + .25 * np.cos((u - .5) * np.pi * 2) * .5 + .1 * v
        out = steel(w, h, light, 9)
        return mix(out, shade(STEELL, .9 + .2 * np.cos((u - .5) * np.pi * 2) * .5), fade((v - .78) / .05))
    if name == 'foot_L':  # from above: rounded light along the middle, darker sides
        x, y = box_xyz(box, w, h, 'xy')
        cx = (box[0][0] + box[1][0]) / 2
        light = .68 + .35 * np.exp(-((x - cx) / .045) ** 2)
        return steel(w, h, light, 10)
    if name == 'plate_shoulder_L':  # tube, v up: a bright dome crown, one dark lame line with a light edge, darker lip
        light = .8 + .45 * v + .18 * np.cos((u - .5) * np.pi * 2)
        out = steel(w, h, light, 11)
        out = out * (1 - .4 * np.exp(-((v - .42) / .05) ** 2))[..., None]
        out = mix(out, shade(STEELL, 1.0), .7 * np.exp(-((v - .34) / .05) ** 2))
        return out * (1 - .25 * fade((.12 - v) / .1))[..., None]
    if name == 'plate_bracer_L':  # tube: light ridge across the front, darker rims at both ends
        light = .85 + .3 * np.cos((u - .5) * np.pi * 2) * .5 + .1
        out = steel(w, h, light, 12)
        out = mix(out, shade(STEELL, 1), .7 * np.exp(-((v - .82) / .06) ** 2))
        return out * (1 - .3 * (fade((v - .93) / .05) + fade((.06 - v) / .05)))[..., None]
    if name == 'tail':
        r = np.hypot(u - .5, v - .55) / .5
        return fur(w, h, (1.02 - .2 * r ** 2) * noise(w, h, 13, .07), 14)
    raise ValueError(name)


def head(w, h, box, open_=0.0):
    (x0, _, z0), (x1, _, z1) = box
    u, v = grid(w, h)
    x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
    r = np.abs(x) / np.interp(z, [q[0] for q in HEAD_R], [q[1] for q in HEAD_R])
    light = 1.0 - .22 * np.clip(r, 0, 1) ** 3 + .06 * (z - .9) / .2 - .12 * fade((.79 - z) / .04) + .04 * x / .24
    face = mix(shade(FUR, light * noise(w, h, 2, .03)), shade(FURD, light), .5 * fade((r - .85) / .15))
    for sx in (-1, 1):                                                                           # round blush
        b = np.sqrt(((x - sx * .172) / .036) ** 2 + ((z - .856) / .024) ** 2)
        face = mix(face, shade(BLUSH, light), .8 * fade((1 - b) / .45))
    img = Image.fromarray(np.uint8(np.clip(face, 0, 255))); d = ImageDraw.Draw(img)
    P = lambda X, Z: ((X - x0) / (x1 - x0) * w * S, (1 - (Z - z0) / (z1 - z0)) * h * S)
    c = lambda hx, k=1.0: tuple(int(q) for q in col(hx, k))
    for sx in (-1, 1):
        cx, cz = sx * .1, .915
        d.ellipse([*P(cx - .029, cz + .041), *P(cx + .029, cz - .041)], fill=c(EYE))                # tall dark oval
        d.ellipse([*P(cx - .02, cz - .006), *P(cx + .02, cz - .036)], fill=c(EYE, 1.7))              # warm lower half
        d.arc([*P(cx - .031, cz + .045), *P(cx + .031, cz - .035)], 215, 325, fill=c(EYE, .7), width=int(S * .6))  # thin upper lid
        hx = cx + .009
        d.rectangle([*P(hx - .009, cz + .03), *P(hx + .009, cz + .01)], fill=(242, 240, 238))      # one highlight
    d.polygon([P(-.016, .884), P(.016, .884), P(0, .866)], fill=c(NOSE))                              # pink nose
    mc = c(MOUTH)
    d.line([P(0, .868), P(0, .856)], fill=mc, width=int(S * .9))
    dz = .02 + .02 * open_                                                                        # open smile in every frame, inside the frame window
    d.chord([*P(-.04 - .004 * open_, .858 + dz), *P(.04 + .004 * open_, .858 - dz)], 0, 180, fill=mc)
    d.ellipse([*P(-.022, .858 - dz * .45), *P(.022, .858 - dz * 1.05)], fill=c(TONGUE))
    out = np.asarray(img.resize((w, h), Image.LANCZOS), float)
    out[:max(2, h // 25)] = col(FUR, .85)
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
