"""Paint c_fox (cute fox adventurer) in the exported UV layout: orange fur with a cream muzzle, cheek ruffs and ear
insides, dark ear tips, big brown eyes, small dark nose, open smile; teal-blue tunic, mustard scarf, brown leather.
python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)"""
import json, sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, leather, metal, on_canvas
import ps1face

ROOT = Path(__file__).resolve().parent
S = 4
FUR, FUR_D, CREAM, TIP = '#d8731f', '#b8561a', '#f0d9a8', '#2a170f'
TUNIC, SCARF, BOOT, BELT, GOLD, BAG, STRAP = '#3f6fa8', '#d9a520', '#6a3e22', '#5a3820', '#c99a34', '#7a4a2a', '#6a4026'
IRIS = '#5a3420'
DARK = .68


def rgb(c): return np.array(ImageColor.getrgb(c), float)
def tint(c, light): return rgb(c) * np.maximum(light, .1)[..., None] ** [1., 1.1, 1.18]
def fade(a): t = np.clip(a, 0, 1); return t * t * (3 - 2 * t)
def mix(base, col, m): return base + (col - base) * np.asarray(m)[..., None]
def spot(x, y, cx, cy, rx, ry): return np.exp(-((x - cx) / rx) ** 2 - ((y - cy) / ry) ** 2)


def material(fn, w, h, colour, **kw):
    c = Image.new('RGB', (w * S, h * S)); on_canvas(fn, 0, 0, w, h, colour, c, big=S, **kw); return np.asarray(c, float)


def fur(x, y, u, v, colour, seed=1):
    """Fur: round tube light plus short broken strand streaks."""
    rng = np.random.RandomState(seed)
    ph = rng.uniform(0, 6.28, 3)
    light = .7 + .38 * np.sin(np.pi * u) ** 2 - .12 * v
    light += .07 * np.sin(x * 1.7 + np.sin(y * .45 + ph[0]) * 2) * np.sin(y * .9 + ph[1])
    return tint(colour, light)


def paint(name, w, h):
    y, x = (np.indices((h * S, w * S)) + .5) / S
    u, v = x / w, y / h
    if name == 'hair':  # the fringe locks: the fur's own orange, no strand lines, a little darker toward each tip
        return tint(FUR, .95 + .12 * np.sin(np.pi * u * 3) ** 2 - .22 * fade((v - .7) / .3))
    if name in ('hips', 'neck'):
        col = fur(x, y, u, v, FUR, 3)
        return mix(col, fur(x, y, u, v, CREAM, 4), fade((.22 - abs(u - .5)) / .08)) if name == 'neck' else col
    if name == 'tail':  # rows run tip (top) to root (bottom); a cream tip with a ragged edge
        col = fur(x, y, u, v, FUR, 5)
        edge = .3 + .05 * np.sin(u * 37) + .03 * np.sin(u * 91)
        return mix(col, fur(x, y, u, v, CREAM, 6), fade((edge - v) / .04))
    if name == 'ears':  # three tubes: ear (u 0-.55, front column .275, tip at the top), two cream ruff tufts
        col = fur(x, y, u, v, FUR, 7)
        ear = u < .55
        ue = u / .55
        inner = fade((.2 - abs(ue - .5)) / .07) * fade((v - .45) / .08)
        col = mix(col, tint(CREAM, .82 + .2 * v), inner * ear)
        col = mix(col, tint(TIP, .75 + .25 * np.sin(np.pi * ue)), fade((.45 + .04 * np.sin(ue * 25) - v) / .04) * ear)
        ruff = fur(x, y, (u - .55) / .45, v, CREAM, 8)
        return np.where(ear[..., None], col, ruff)
    if name == 'torso':  # left half front view, right half back view: plain teal tunic (no V neck: cream on a blue part clips to cyan)
        col = material(folds, w, h, TUNIC, direction=95, spread=20, seed=11, round_=.3)
        return col
    if name == 'tunic_skirt':  # front column .5; a short slit at the front of the hem, darker hem band
        col = material(folds, w, h, TUNIC, direction=90, spread=24, seed=12, round_=.3, drop=.3)
        col *= (1 - .45 * np.exp(-((u - .5) / .012) ** 2) * fade((v - .62) / .05))[..., None]
        col *= (1 - .25 * fade((v - .9) / .05))[..., None]
        return col
    if name == 'uparm_L':
        col = material(folds, w, h, TUNIC, direction=80, spread=20, seed=13)
        return col * (1 - .28 * fade((v - .82) / .08))[..., None]
    if name == 'forearm_L':
        return mix(fur(x, y, u, v, FUR, 14), fur(x, y, u, v, CREAM, 15), .25 * fade((v - .7) / .3))
    if name == 'hand_L':  # side view: cream paw with painted finger lines
        col = tint(CREAM, .8 + .25 * spot(u, v, .45, .4, .5, .5) - .15 * v)
        fingers = np.cos(u * 20) * fade((v - .5) / .1)
        return col * (1 - .12 * np.maximum(fingers, 0))[..., None]
    if name == 'thigh_L':
        return fur(x, y, u, v, FUR, 16)
    if name == 'shin_L':  # knee ring at the top: cream sock band, then the boot with a folded cuff
        col = material(leather, w, h, BOOT, seed=18)
        col = col * (1 + .22 * np.exp(-((v - .48) / .06) ** 2) - .3 * np.exp(-((v - .56) / .03) ** 2))[..., None]
        return mix(col, fur(x, y, u, v, CREAM, 19), fade((.42 - v) / .04))
    if name == 'foot_L':
        col = material(leather, w, h, BOOT, seed=20)
        col += (25 * spot(u, v, .3, .35, .25, .2))[..., None]
        return mix(col, tint('#2e1f17', .9 + .2 * u), fade((v - .78) / .05))
    if name == 'belt':
        col = material(leather, w, h, BELT, seed=21)
        return col * (1 - .35 * (np.exp(-((v - .08) / .06) ** 2) + np.exp(-((v - .92) / .06) ** 2)))[..., None]
    if name == 'buckle':  # a square gold frame round a dark belt gap
        col = material(metal, w, h, GOLD, seed=22)
        hole = (abs(u - .5) < .28) & (abs(v - .5) < .26)
        return mix(col, tint(BELT, .7), hole * 1.0)
    if name == 'satchel_strap':  # front strap with a small gold buckle on the chest
        col = material(leather, w, h, STRAP, seed=23)
        bk = (abs(u - .25) < .2) & (abs(v - .38) < .05)
        col = mix(col, tint(GOLD, .9 + .3 * np.cos(u * 30)), bk * (u < .5) * 1.0)
        return col
    if name == 'satchel':  # front view: bag with a darker rounded flap and a clasp
        col = material(leather, w, h, BAG, seed=24)
        flap = v < .45 + .08 * np.cos((u - .5) * 3)
        col = np.where(flap[..., None], col * .82, col)
        col *= (1 - .45 * np.exp(-((v - (.45 + .08 * np.cos((u - .5) * 3))) / .03) ** 2))[..., None]
        return mix(col, tint(GOLD, 1.0), ((abs(u - .5) < .08) & (abs(v - .45) < .07)) * 1.0)
    if name == 'scarf':
        col = material(folds, w, h, SCARF, direction=8, n=4, spread=18, seed=25, round_=.34)
        return col
    if name == 'scarf_flap':
        col = material(folds, w, h, SCARF, direction=80, n=3, spread=15, seed=26, round_=.2)
        return col * (1 - .3 * fade((v - .85) / .06))[..., None]
    raise ValueError(name)


def up4(a): return np.asarray(Image.fromarray(np.uint8(np.clip(a, 0, 255))).resize((a.shape[1] * S, a.shape[0] * S), Image.BICUBIC))
def down4(im, w, h): return np.asarray(im.resize((w, h), Image.LANCZOS), float)


def paint_eyes(face, boxes):
    """Tall dark-brown oval fox eyes: no white showing, a slightly lighter lower half, one small white highlight."""
    from PIL import ImageDraw
    hh, hw = face.shape[:2]; im = Image.fromarray(up4(face)); d = ImageDraw.Draw(im)
    for i, (x, y, w, h) in enumerate(boxes):
        X, Y, W_, H_ = x * S, y * S, w * S, h * S
        d.ellipse([X, Y, X + W_, Y + H_], fill=(26, 14, 10))
        d.ellipse([X + 4, Y + 4, X + W_ - 4, Y + H_ - 3], fill=(58, 32, 18))
        d.ellipse([X + W_ * .2, Y + H_ * .5, X + W_ * .8, Y + H_ * .9], fill=(92, 52, 26))
        d.ellipse([X + W_ * .22, Y + H_ * .14, X + W_ * .5, Y + H_ * .36], fill=(255, 255, 255))
    out = down4(im, hw, hh)
    m = np.zeros((hh, hw))
    for x, y, w, h in boxes: m[max(0, y - 2):y + h + 2, max(0, x - 2):x + w + 2] = 1
    return mix(face, out, m)


def smile(face, mx, my, k, sc=1.0):
    """An open fox smile under the nose: k 0 = resting open smile, 1 = talking, 2 = wide open."""
    from PIL import ImageDraw
    hh, hw = face.shape[:2]; im = Image.fromarray(up4(face)); d = ImageDraw.Draw(im)
    X, Y = mx * S, (my - 2) * S; w = hw * (.12 + .015 * k) * S; h = hw * (.05 + .03 * k) * S
    d.chord([X - w, Y - h, X + w, Y + h], 0, 180, fill=(60, 16, 20), outline=(50, 22, 18), width=3)
    d.ellipse([X - w * .55, Y + h * .35, X + w * .55, Y + h * 1.0], fill=(222, 104, 112))
    d.line([(X - w - 3, Y - 4), (X - w * .6, Y), (X, Y - 2), (X + w * .6, Y), (X + w + 3, Y - 4)], fill=(50, 22, 18), width=4)
    out = down4(im, hw, hh); m = np.zeros((hh, hw)); m[int(my - 4):int(my + 2 + hw * .14), int(mx - hw * .17):int(mx + hw * .17) + 1] = 1
    return mix(face, out, m)


def main():
    spec = json.loads((ROOT / 'islands.json').read_text())
    base = Image.open(ROOT / 'texture_base.png').convert('RGB')
    assert base.size == tuple(spec['texture'])
    isl = {e['part']: e for e in spec['islands']}
    kw = dict(iris=IRIS, hair=FUR, smile=1, grin=1, blush=0, hairline=0, fringe=0, eye_open=1.1, sclera='#fbf8f2', socket_depth=0, iris_sheen=.3)
    img_o = ps1face.paint_head(str(ROOT), base.copy(), skin=FUR, **kw)
    img_c = ps1face.paint_head(str(ROOT), base.copy(), skin=CREAM, **kw)
    # head: orange above, cream muzzle and cheeks below the eyes (an orange wedge comes down between the eyes)
    hx, hy, hw, hh = isl['head']['rect']; fm = isl['head']['face_marks']
    ex0 = fm['eye_on_image_left'][0] - hx; ex1 = fm['eye_on_image_right'][0] + fm['eye_on_image_right'][2] - hx
    eb = fm['eye_on_image_left'][1] + fm['eye_on_image_left'][3] - hy; nx, ny = fm['nose'][0] - hx, fm['nose'][1] - hy
    yy, xx = np.indices((hh, hw)) + .5
    start = eb + 2 + (ny - 2 - (eb + 2)) * np.exp(-((xx - nx) / ((ex1 - ex0) * .22)) ** 2)  # orange above and between the eyes, a curved border down to the nose
    m = fade((yy - start) / 1.2)
    o = np.asarray(img_o.crop((hx, hy, hx + hw, hy + hh)), float); c = np.asarray(img_c.crop((hx, hy, hx + hw, hy + hh)), float)
    face = mix(o, c, m)
    # the kit's mouth is replaced by a fox's open smile: clear the mouth area to plain muzzle first
    tx, ty, tw, th = [int(v) for v in isl['head']['mouth_target']]; tx -= hx; ty -= hy
    for xi in range(max(1, tx - 4), min(hw - 1, tx + tw + 4)):
        a_, b_ = face[ty - 1, xi], face[min(ty + th, hh - 1), xi]
        for k_, yi in enumerate(range(ty, ty + th)): face[yi, xi] = a_ + (b_ - a_) * (k_ + 1) / (th + 1)
    face = paint_eyes(face, [[v - o for v, o in zip(fm[k], (hx, hy, 0, 0))] for k in ('eye_on_image_left', 'eye_on_image_right')])
    # philtrum line from the nose down to the mouth
    for yi in range(int(ny + 2), int(fm['mouth'][1] - hy - 2)): face[yi, int(nx)] = face[yi, int(nx)] * .55
    # small dark nose: an inverted triangle with a light glint
    for yi in range(4):
        half = (3.2 - yi * .9) * hw / 69
        for xi in range(int(nx - half), int(nx + half) + 1):
            if 0 <= xi < hw and 0 <= ny - 2 + yi < hh: face[int(ny - 2 + yi), xi] = (42, 28, 24)
    face[int(ny - 2), int(nx - 1)] = (120, 96, 90)
    mo_x, mo_y = nx, fm['mouth'][1] - hy
    frames = {n: smile(face, mo_x, mo_y, k_, hw / 69) for n, k_ in (('closed', 0), ('half', 1), ('open', 2))}
    face = frames['closed']
    head = Image.fromarray(np.uint8(np.clip(face, 0, 255)))
    atlas = img_o.copy()
    atlas.paste(head, (hx, hy))
    mx, my, mw, mh = isl['mouth']['rect']
    atlas.paste(img_c.crop((mx, my, mx + mw, my + mh)), (mx, my))
    # every other own island
    for e in spec['islands']:
        if e['shares'] or e['part'] in ('head', 'mouth'): continue
        x, y, w, h = e['rect']
        tile = Image.fromarray(np.uint8(np.clip(paint(e['part'], w, h), 0, 255))).resize((w, h), Image.LANCZOS)
        if e['uv'] == 'tube': tile.paste(tile.crop((0, 0, 1, h)), (w - 1, 0))
        atlas.paste(tile, (x, y))
    for n, (fx, fy, fw, fh) in spec['mouth_anim']['frames'].items():  # every frame = the face's own mouth area with another mouth
        atlas.paste(Image.fromarray(np.uint8(np.clip(frames[n][ty:ty + th, tx:tx + tw], 0, 255))), (fx, fy))
    # Ore shows this paint about 1.45x brighter than painted (measured on try 3: fur #d8731f rendered (255,168,45),
    # scarf (255,246,45)); darken everything so the render lands on the picture's fur and scarf
    atlas = Image.fromarray(np.uint8(np.clip(np.asarray(atlas, float) * DARK, 0, 255)))
    atlas.save(ROOT / 'texture.png')
    print('painted', atlas.size)


if __name__ == '__main__':
    main()
