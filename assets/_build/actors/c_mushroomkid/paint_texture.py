"""Paint c_mushroomkid (cute mushroom kid) in the exported UV layout: warm brown bell cap with pale irregular flecks,
cream ribbed gill underside, round fair face (kit paint_head) with hand-drawn tall dark-brown cartoon eyes, rosy cheeks
and a small closed smile, light-brown choppy hair, pointed ears, a poncho of big pointed green leaves (one leaf per two
face columns, the tip on the tip vertex, a mid vein and side veins), bare arms, cream leggings, brown shoes.
Colours = the picture's measured colours x CAL in linear light (Ore shows paint ~1.45x brighter); pale colours less.
python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)"""
import json, sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import ps1face

ROOT = Path(__file__).resolve().parent
S = 4
CAL, CAL_PALE = .5, .62
# measured off library/refs/streamer_cute_mushroom_kid_ref.png
CAP, CAP_TOP, CAP_LOW, FLECK = '#8c4e2b', '#7c432a', '#a05c2c', '#d9c39a'
KCAP = .6  # measured in the first Ore shot: cap rendered #b3683a against the picture's #844929
GILL, GILL_D = '#ccb28a', '#8a6f4c'
SKIN, HAIR, EYE = '#d6a47c', '#7a5a32', '#3a261a'
LEAF, LEAF_D, LEAF_L = '#86a238', '#4e5c22', '#a8b848'  # Fable: middle shade #7f9a35 as seen (try 3 leaves rendered ~.9x paint)
LEG, SHOE = '#ccb892', '#6e4424'
PALE = {FLECK, GILL, GILL_D, SKIN, LEG}


def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): c = np.clip(c, 0, 1); return np.where(c <= .0031308, c * 12.92, 1.055 * c ** (1 / 2.4) - .055)
def col(h, k=1.0): return srgb(lin(np.array(ImageColor.getrgb(h), float) / 255) * (CAL_PALE if h in PALE else CAL) * k) * 255
def hexc(h): return '#%02x%02x%02x' % tuple(int(round(v)) for v in col(h))
def shade(h, light): return col(h) * np.clip(light, .05, 2)[..., None]
def fade(a): t = np.clip(a, 0, 1); return t * t * (3 - 2 * t)
def mix(a, b, m): return a + (b - a) * np.asarray(m, float)[..., None]
def grid(w, h): y, x = (np.indices((h * S, w * S)) + .5) / S; return x / w, 1 - y / h   # u right, v up (0..1)
def noise(w, h, seed, amp):
    n = np.random.RandomState(seed).rand(h, w)
    return 1 + amp * (np.asarray(Image.fromarray(np.uint8(n * 255)).resize((w * S, h * S), Image.NEAREST), float) / 255 - .5)


def leaves(name, w, h, n=16):
    """Tube island of one leaf row: leaf j centred on corner 2j (u = 2j/n), tip at v=0, notches at odd corners.
    Each cell holds one pointed leaf (widest at v~.55, to a point at the tip); between leaves near the top the darker
    leaves of the row behind show, so the row reads as separate overlapping leaves, not stripes."""
    u, v = grid(w, h)
    k = u * n / 2; j = np.round(k)
    d = np.abs(k - j) * 2                     # 0 = mid vein, 1 = notch
    half = np.clip(np.sin(np.clip(v / .62, 0, 1) * np.pi / 2), 0, 1) ** .8 * (1 - .25 * fade((v - .75) / .25))
    inside = fade((half - d) / .08)
    ph = (j * 7) % 3 / 2                      # three greens so neighbouring leaves read apart
    base = mix(col(LEAF), col(LEAF_L, .95), .4 * ph)
    light = (1.1 - .35 * (d / np.maximum(half, .05)) ** 2 + .1 * (1 - v)) * noise(w, h, len(name), .1)
    leaf = base * light[..., None]
    vein = np.exp(-(d / .06) ** 2) * (v < .92)
    for sv in (.2, .42, .64):                 # side veins slanting up from the mid vein
        vein = np.maximum(vein, .7 * np.exp(-((v - sv - .3 * d) / .03) ** 2) * (d < half * .85))
    leaf = mix(leaf, col(LEAF_L, 1.35), .8 * vein)  # a clear light midrib
    leaf = mix(leaf, col(LEAF_D, .75), .6 * fade((d - half + .1) / .1))   # dark rim on the leaf's edge
    behind = shade(LEAF_D, .7 + .25 * v) * noise(w, h, len(name) + 1, .1)[..., None]
    return mix(behind, leaf, inside)


def paint(name, w, h):
    u, v = grid(w, h)
    if name == 'hat':  # tube rows: rim (v=0) up to the flat top; front at u~.5
        c = mix(col(CAP_LOW, KCAP), col(CAP_TOP, KCAP), fade(v * 1.1))
        light = (.86 + .22 * np.cos((u - .47) * 2 * np.pi) - .25 * fade((.08 - v) / .08)) * noise(w, h, 5, .14)
        out = c * light[..., None]
        rng = np.random.RandomState(7)
        px, py = u * w, (1 - v) * h  # island pixels
        for fu, fv in [(.4, .72), (.55, .5), (.33, .36), (.6, .22), (.47, .88), (.05, .55), (.85, .4)]:  # 5 on the front half
            m = np.zeros_like(u, bool)
            for _ in range(5):  # a ragged cluster of 1-2 px squares, 4-6 px across: an irregular blotch, never a round spot
                ox, oy = rng.randint(-2, 3), rng.randint(-2, 3); sx, sy = rng.randint(1, 3), rng.randint(1, 3)
                cx, cy = int(fu * w) + ox, int((1 - fv) * h) + oy
                m |= (px >= cx) & (px < cx + sx) & (py >= cy) & (py < cy + sy)
            out = mix(out, shade(FLECK, .8 * light), m * .92)
        return out
    if name == 'gills':  # tube: rim (v=0) inwards/up (v=1); radial ribs: dark at every corner column, two fine ones between
        n = 16; t = (u * n) % 1
        rib = np.maximum(np.exp(-(np.minimum(t, 1 - t) / .07) ** 2), .55 * np.exp(-((t - .33) / .05) ** 2) + .55 * np.exp(-((t - .66) / .05) ** 2))
        c = mix(col(GILL), col(GILL_D), fade(v * 1.15))
        light = (1.05 - .35 * rib + .1 * np.cos((u - .47) * 2 * np.pi)) * (1 + .12 * fade((.1 - v) / .1)) * noise(w, h, 9, .08)
        return c * light[..., None]
    if name in ('capelet', 'capelet_mid', 'capelet_hem'):
        return leaves(name, w, h)
    if name == 'torso':  # leaf green under the poncho
        return leaves('torso', w, h, n=8) * .8
    if name in ('hips', 'thigh_L', 'shin_L'):  # cream leggings, round light, faint knit
        light = .88 * (.78 + .3 * np.sin(np.pi * u) ** 2) * (1 + .05 * np.sin(v * h * 2.2)) * noise(w, h, 3, .06)
        return shade(LEG, light)
    if name == 'neck':
        return shade(SKIN, .8 + 0 * u)
    if name in ('uparm_L', 'forearm_L'):
        return shade(SKIN, .78 + .3 * np.sin(np.pi * u) ** 2 - .05 * (1 - v))
    if name == 'hand_L':  # side view mitten, fingers painted as three soft lines at the bottom
        light = .82 + .25 * np.exp(-((u - .45) / .35) ** 2 - ((v - .5) / .4) ** 2)
        fing = sum(np.exp(-((u - c) / .04) ** 2) for c in (.35, .55, .75)) * fade((.4 - v) / .15)
        return shade(SKIN, light * (1 - .25 * fing))
    if name == 'foot_L':  # side view shoe: lit upper, dark sole line
        light = (.85 + .25 * v) * (1 - .45 * fade((.2 - v) / .1)) * noise(w, h, 4, .1)
        return shade(SHOE, light)
    raise ValueError(name)


def up(a): return np.asarray(Image.fromarray(np.uint8(np.clip(a, 0, 255))).resize((a.shape[1] * S, a.shape[0] * S), Image.BICUBIC))


def clear(face, x0, y0, x1, y1):
    """Fill a rectangle of the face with skin blended from the rows just above and below it (wipes kit eyes/brows/mouth)."""
    hh, hw = face.shape[:2]; x0, y0 = max(1, int(x0)), max(1, int(y0)); x1, y1 = min(hw - 1, int(x1)), min(hh - 2, int(y1))
    top, bot = face[y0 - 1, x0:x1].copy(), face[y1, x0:x1].copy()
    for k, yi in enumerate(range(y0, y1)): face[yi, x0:x1] = top + (bot - top) * (k + 1) / (y1 - y0 + 1)
    return face


def eyes(face, boxes, hh_):
    """Big tall dark-brown oval eyes set wide apart, one white highlight each, a thin upper lid, round pink blush."""
    hh, hw = face.shape[:2]; im = Image.fromarray(up(face)); d = ImageDraw.Draw(im)
    dark, lower = tuple(int(c) for c in col('#4a2c1a')), tuple(int(c) for c in col('#6a4026'))
    ry = .135 * hh_ * S; rx = ry * .66
    for i, (x, y, w, h) in enumerate(boxes):
        out_ = -1 if i == 0 else 1  # image-left box is the face's outer left
        cx, cy = (x + w / 2 + out_ * w * .1) * S, (y + h / 2 + .5) * S
        bl = Image.new('L', im.size, 0); ImageDraw.Draw(bl).ellipse([cx - rx * 1.25, cy + ry * 1.05, cx + rx * 1.25, cy + ry * 1.75], fill=200)
        from PIL import ImageFilter
        im.paste(Image.new('RGB', im.size, tuple(int(c) for c in col('#e88a86', 1.05))), (0, 0), bl.filter(ImageFilter.GaussianBlur(S * 1.2)))
        d.ellipse([cx - rx, cy - ry, cx + rx, cy + ry], fill=dark)
        d.chord([cx - rx * .8, cy - ry * .1, cx + rx * .8, cy + ry * .9], 0, 180, fill=lower)
        d.arc([cx - rx * 1.15, cy - ry * 1.08, cx + rx * 1.15, cy + ry * .9], 205, 335, fill=(36, 20, 12), width=3)
        g = rx * .36; gx = cx - out_ * rx * .3
        d.ellipse([gx - g, cy - ry * .5 - g, gx + g, cy - ry * .5 + g], fill=(255, 255, 255))
    return np.asarray(im.resize((hw, hh), Image.LANCZOS), float)


def mouth(face, mx, my, k, fw):
    """Small curved smile, dark brown, ~15% of the face's width. k 0 = closed smile, 1 = half open, 2 = open."""
    hh, hw = face.shape[:2]; im = Image.fromarray(up(face)); d = ImageDraw.Draw(im)
    X, Y, w = mx * S, my * S, .075 * fw * S
    ink = tuple(int(c) for c in col('#4a2214'))
    if k == 0:
        d.arc([X - w, Y - w * .9, X + w, Y + w * .5], 20, 160, fill=ink, width=int(S * 1.1))
    else:
        h = w * (.45 if k == 1 else .8)
        d.chord([X - w, Y - h, X + w, Y + h], 0, 180, fill=(70, 22, 22), outline=ink, width=3)
        d.ellipse([X - w * .5, Y + h * .25, X + w * .5, Y + h * 1.0], fill=tuple(int(c) for c in col('#d8707a', 1.3)))
    return np.asarray(im.resize((hw, hh), Image.LANCZOS), float)


def main():
    spec = json.loads((ROOT / 'islands.json').read_text())
    base = Image.open(ROOT / 'texture_base.png').convert('RGB')
    isl = {e['part']: e for e in spec['islands']}
    atlas = ps1face.paint_head(str(ROOT), base.copy(), skin=hexc(SKIN), iris=hexc(EYE), hair=hexc(HAIR), smile=0, grin=0,
                               blush=0, hairline=0, fringe=0, socket_depth=0, brow_weight=.8)
    hx, hy, hw, hh = isl['head']['rect']; fm = isl['head']['face_marks']
    face = np.asarray(atlas.crop((hx, hy, hx + hw, hy + hh)), float)
    # no skin brighter than the skin colour: the kit's anime face paint lights cheekbones + nose bridge up to 1.4x the skin in one band
    # under the eyes, and Ore's light on those upward-facing rows turns it into a pale streak across the face (not seen unlit in Blender)
    _sl = np.array(ImageColor.getrgb(hexc(SKIN)), float) @ [.299, .587, .114]
    face = face * np.minimum(1, _sl / np.maximum(face @ [.299, .587, .114], 1))[..., None]
    boxes = [[v - o for v, o in zip(fm[k], (hx, hy, 0, 0))] for k in ('eye_on_image_left', 'eye_on_image_right')]
    for x, y, w, h in boxes: face = clear(face, x - 3, y - 6, x + w + 3, y + h + 2)   # the kit's ringed eyes and brows
    tx, ty, tw, th = spec['mouth_anim']['target']; tx -= hx; ty -= hy
    face = clear(face, tx - 1, ty, tx + tw + 1, ty + th)                                 # the kit's mouth
    face = eyes(face, boxes, hh)
    fwid = boxes[1][0] + boxes[1][2] - boxes[0][0]                                        # eye span ~ face width
    mx, my = fm['mouth'][0] - hx, fm['mouth'][1] - hy - 1
    frames = {n: mouth(face, mx, my, k_, fwid * 1.25) for k_, n in enumerate(('closed', 'half', 'open'))}
    face = frames['closed']
    atlas.paste(Image.fromarray(np.uint8(np.clip(face, 0, 255))), (hx, hy))
    for n, (fx, fy, fw, fh) in spec['mouth_anim']['frames'].items():
        atlas.paste(Image.fromarray(np.uint8(np.clip(frames[n][ty:ty + th, tx:tx + tw], 0, 255))), (fx, fy))
    for e in spec['islands']:
        if e['shares'] or e['part'] in ('head', 'mouth', 'hair', 'ears'): continue
        x, y, w, h = e['rect']
        tile = Image.fromarray(np.uint8(np.clip(paint(e['part'], w, h), 0, 255))).resize((w, h), Image.BOX)
        if e['uv'] == 'tube': tile.paste(tile.crop((0, 0, 1, h)), (w - 1, 0))
        atlas.paste(tile, (x, y))
    # mouth frames: closed must equal the face's own mouth area (eyes never reach it)
    atlas.save(ROOT / 'texture.png'); print('painted', atlas.size)


if __name__ == '__main__':
    main()
