"""Paint c_penguin (cute penguin in a scarf) in the exported UV layout: dark navy head, back and flippers, white
heart-shaped face mask and belly, tall dark eyes with two glints, pink blush, orange beak and feet, teal ribbed bobble
hat with a cream pom-pom, teal/cream striped scarf, teal mittens.
Colours are the picture's measured colours times CAL in linear light (paint shows about 2x brighter in Ore).
python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)"""
import json, sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageDraw

ROOT = Path(__file__).resolve().parent
S = 4      # supersampling
CAL = float(sys.argv[1]) if len(sys.argv) > 1 else .5
# measured off library/refs/streamer_cute_penguin_in_a_scarf_ref.png
NAVY, WHITE, BEAK, TEAL, CREAM, FOOT, EYE, BLUSH = '#252a45', '#e2d8cd', '#ea8c29', '#2a7570', '#d8ccbf', '#d8761c', '#16131e', '#d8907a'
TORSO_R = [(.19, .243), (.29, .258), (.40, .248), (.50, .224), (.58, .19)]   # (z, half width) of the torso rings (build script)


def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): c = np.clip(c, 0, 1); return np.where(c <= .0031308, c * 12.92, 1.055 * c ** (1 / 2.4) - .055)
KCOL = {'#e2d8cd': .72, '#d8ccbf': .72, '#ea8c29': .85, '#252a45': .9}   # measured in the first Ore shot: white blew out, beak bright
def col(h, k=1.0): k *= KCOL.get(h, 1.0); return srgb(lin(np.array(ImageColor.getrgb(h), float) / 255) * CAL * k) * 255
def shade(h, light): return col(h) * np.clip(light, .05, 2)[..., None]
def fade(a): t = np.clip(a, 0, 1); return t * t * (3 - 2 * t)
def mix(a, b, m): return a + (b - a) * np.asarray(m, float)[..., None]
def grid(w, h): y, x = (np.indices((h * S, w * S)) + .5) / S; return x / w, 1 - y / h   # u right, v up (0..1)


def knit(u, v, ribs, rows):
    """Ribbed knit: soft vertical ribs plus faint stitch rows."""
    return 1 + .14 * np.cos(u * ribs * 2 * np.pi) - .06 * np.abs(np.sin(v * rows * np.pi))


def paint(name, w, h, box):
    u, v = grid(w, h)
    if name in ('neck', 'thigh_L', 'shin_L'):
        return shade(NAVY, .9 + 0 * u)
    if name == 'hips':  # tube: centre column = front; white belly front, navy sides, darker underneath
        light = .75 + .35 * v
        return mix(shade(NAVY, light), shade(WHITE, light), fade((.3 - abs(u - .5)) / .05) * fade((v + .1) / .15))
    if name == 'torso':  # left half front view, right half back view
        (x0, _, z0), (x1, _, z1) = box
        front = u < .5
        fx = np.where(front, u * 2, (1 - u) * 2)
        x, z = x0 + fx * (x1 - x0), z0 + v * (z1 - z0)
        hw = np.interp(z, [r[0] for r in TORSO_R], [r[1] for r in TORSO_R])
        edge = np.abs(x) / hw
        light = 1.05 - .35 * edge ** 3 + .1 * (z - .35)
        bf = np.interp(z, [.15, .3, .45, .55, .6], [.76, .82, .74, .6, .55])
        belly = fade((bf - edge) / .06) * front
        out = mix(shade(NAVY, light), shade(WHITE, light + .02 - .18 * fade((.25 - z) / .1)), belly)
        return out
    if name == 'scarf':  # tube: stripes running round the neck, a rolled bulge across the rows
        band = (np.floor(np.floor(u * w) / (w / 10)) % 2) == 0   # hard pixel-aligned stripes: finer ones blurred to mint in Ore
        light = .82 + .3 * np.sin(np.pi * v) - .06 * np.abs(np.cos(u * 12 * np.pi)) ** 6
        return np.where(band[..., None], shade(TEAL, light), shade(CREAM, light))
    if name == 'scarf_flap':  # front view: stripes across the hanging end, fringe strands at the bottom
        (_, _, z0), (_, _, z1) = box
        z = z0 + v * (z1 - z0)
        band = (np.floor((z - .252) / .058) % 2) == 1
        light = .95 - .12 * np.abs(u - .5) * 2 + .05 * np.sin(z * 40)
        out = np.where((band & (z > .252))[..., None], shade(CREAM, light), shade(TEAL, light))
        fringe = z < .252
        out = mix(out, shade(TEAL, .55 + 0 * u), fringe * (np.abs(np.sin(u * 4 * np.pi)) < .35))
        return out
    if name == 'hat':  # tube rows: band (bottom) up to the crown tip
        return shade(TEAL, (.8 + .3 * v) * knit(u, v, 24, 6))
    if name == 'hat_cuff':  # a fat turned-up cuff: brighter across its middle, shadow at the lower edge
        light = (.78 + .32 * np.sin(np.pi * np.clip(v * 1.1, 0, 1)) - .25 * fade((.15 - v) / .15)) * knit(u, v, 30, 1)
        return shade(TEAL, light)
    if name == 'hat_pom':
        rng = np.random.RandomState(3); n = rng.rand(h, w)
        n = np.asarray(Image.fromarray(np.uint8(n * 255)).resize((w * S, h * S), Image.BICUBIC), float) / 255
        return shade(CREAM, (.8 + .3 * np.sin(np.pi * v)) * (.88 + .2 * n))
    if name == 'nose':  # front view of the upper beak: lit top, darker towards the lower edge
        return shade(BEAK, 1.08 - .3 * (1 - v) ** 2)
    if name in ('uparm_L', 'forearm_L'):
        return shade(NAVY, .78 + .35 * np.cos((u - .5) * np.pi) ** 2 + .05 * v)
    if name == 'hand_L':  # side view mitten: rounded light, a darker cuff at the top
        light = .8 + .3 * np.exp(-((u - .45) / .35) ** 2 - ((v - .45) / .4) ** 2)
        return shade(TEAL, light * (1 - .22 * fade((v - .82) / .06)) * knit(u, v, 6, 1) ** .5)
    if name == 'foot_L':  # top view, toes at the bottom: three toes split by two lines
        light = .85 + .25 * np.exp(-((u - .5) / .4) ** 2) - .15 * fade((v - .7) / .3)
        toes = np.exp(-((np.abs(u - .5) - .17) / .03) ** 2) * fade((.45 - v) / .15)
        return shade(FOOT, light * (1 - .45 * toes))
    raise ValueError(name)


def head(w, h, box):
    """Face uv: the head seen from the front over its own box (back of the skull in the top rows: navy)."""
    (x0, _, z0), (x1, _, z1) = box
    u, v = grid(w, h)
    x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
    r = np.abs(x) / np.interp(z, [.555, .61, .67, .73, .8, .87, .93], [.15, .19, .238, .246, .224, .196, .15])
    light = 1.0 - .38 * np.clip(r, 0, 1) ** 3 + .12 * (z - .7)
    navy = shade(NAVY, light)
    # white heart mask: sides at ~.82 of the head width, a navy wedge coming down to a point between the eyes
    mw = np.interp(z, [.6, .64, .69, .75, .8, .86, .9], [.15, .185, .2, .2, .19, .165, .13])
    wedge = .783 + 1.0 * np.abs(x) - 1.0 * np.maximum(np.abs(x) - .09, 0)  # navy above this line
    mask = fade((mw - np.abs(x)) / .012) * fade((wedge - z) / .008)
    face = mix(navy, shade(WHITE, light + .02), mask)
    # blush
    for sx in (-1, 1):
        face = mix(face, shade(BLUSH, light), .75 * np.exp(-((x - sx * .14) / .028) ** 2 - ((z - .69) / .016) ** 2))
    # lower beak (the wedge in the head mesh, seen from the front)
    lb = (np.abs(x) < .047 * np.clip((z - .643) / .019, 0, 1)) & (z < .69)
    face = mix(face, shade(BEAK, .86 - 3 * np.maximum(.662 - z, 0)), lb * 1.0)
    img = Image.fromarray(np.uint8(np.clip(face, 0, 255))); d = ImageDraw.Draw(img)
    P = lambda X, Z: ((X - x0) / (x1 - x0) * w * S, (1 - (Z - z0) / (z1 - z0)) * h * S)
    for sx in (-1, 1):  # tall dark eyes with a big and a small glint
        cx, cz = sx * .099, .764
        d.ellipse([*P(cx - .025, cz + .047), *P(cx + .025, cz - .047)], fill=tuple(int(c) for c in col(EYE)))
        d.ellipse([*P(cx + .001, cz + .036), *P(cx + .019, cz + .014)], fill=(255, 255, 255))
        d.ellipse([*P(cx - .019, cz - .014), *P(cx - .007, cz - .027)], fill=(235, 235, 245))
    out = np.asarray(img.resize((w, h), Image.LANCZOS), float)
    out[:max(2, h // 25)] = col(NAVY, .8)  # top rows: back of the skull
    return out, P


def main():
    spec = json.loads((ROOT / 'islands.json').read_text()); marks = json.loads((ROOT / 'marks.json').read_text())
    W, H = spec['texture']; atlas = Image.new('RGB', (W, H), tuple(int(c) for c in col(NAVY)))
    for e in spec['islands']:
        if e['shares'] or e['part'] in ('head', 'mouth'): continue
        x, y, w, h = e['rect']
        tile = Image.fromarray(np.uint8(np.clip(paint(e['part'], w, h, marks['parts'].get(e['part'])), 0, 255))).resize((w, h), Image.BOX if e['part'] == 'scarf' else Image.LANCZOS)
        if e['uv'] == 'tube': tile.paste(tile.crop((0, 0, 1, h)), (w - 1, 0))
        atlas.paste(tile, (x, y))
    hx, hy, hw, hh = next(e['rect'] for e in spec['islands'] if e['part'] == 'head')
    face, P = head(hw, hh, marks['head_box'])
    atlas.paste(Image.fromarray(np.uint8(np.clip(face, 0, 255))), (hx, hy))
    # mouth frames: closed = the face as painted; half/open = a dark gap opening at the top of the lower beak
    ma = spec['mouth_anim']; tx, ty, tw, th = ma['target']
    for n, gap in (('closed', 0), ('half', .012), ('open', .022)):
        fr = Image.fromarray(np.uint8(np.clip(face, 0, 255))).resize((hw * S, hh * S), Image.NEAREST); d = ImageDraw.Draw(fr)
        if gap:
            d.polygon([P(-.044, .68), P(.044, .68), P(.032, .662 - gap), P(-.032, .662 - gap)], fill=(28, 10, 14))
            d.ellipse([*P(-.02, .664 - gap * .2), *P(.02, .662 - gap * .9)], fill=tuple(int(c) for c in col('#d06a78')))
        fr = fr.resize((hw, hh), Image.LANCZOS)
        if gap: atlas.paste(fr.crop((tx - hx, ty - hy, tx - hx + tw, ty - hy + th)), tuple(ma['frames'][n][:2]))
        else: atlas.paste(Image.fromarray(np.uint8(np.clip(face, 0, 255))).crop((tx - hx, ty - hy, tx - hx + tw, ty - hy + th)), tuple(ma['frames'][n][:2]))
    atlas.save(ROOT / 'texture.png'); print('painted', atlas.size, 'CAL', CAL)


if __name__ == '__main__':
    main()
