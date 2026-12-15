import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import numpy as np
from PIL import Image, ImageColor
from _paint_actor import paint
from _paint_face_marks import big_eyes, brows, _blend, _mask

SKIN, HAIR, INK = '#8a5a3a', '#2e1c12', '#1a0f08'
LIP, TOOTH = (150, 62, 52), (236, 232, 222)


def rgb(c): return np.array(ImageColor.getrgb(c), float)


def flat_skin(img, h, seed=11):
    x, y, w, hh = h['rect']
    rng = np.random.default_rng(seed)
    yy, xx = np.mgrid[:hh, :w].astype(float)
    v = 1.0 - .1 * np.clip((yy - hh * .78) / (hh * .22), 0, 1) - .05 * np.clip(np.abs(xx - w / 2) / (w / 2) - .75, 0, 1) * 4
    v += .025 * rng.standard_normal((hh, w))
    img.paste(Image.fromarray(np.uint8(np.clip(rgb(SKIN) * v[..., None], 0, 255))), (x, y))
    return img


def dots(img, rect, pts, colour, alpha=1.0):
    x, y, w, h = rect
    a = np.zeros((h * 4, w * 4))
    for px, py, pw, ph in pts:
        a[int(py * 4):int((py + ph) * 4), int(px * 4):int((px + pw) * 4)] = alpha
    _blend(img, rect, np.array(colour, float), a)
    return img


def mouth(img, rect, frame):
    x, y, w, h = rect
    cx, cy = w / 2, h / 2 - .5
    sk = np.array(img.crop((x, y, x + w, y + h)), float)
    img.paste(Image.fromarray(np.uint8(np.full_like(sk, rgb(SKIN)))), (x, y))
    gap = {'closed': 0, 'half': 1.5, 'open': 3}[frame]
    pts = [(cx - 4, cy - 1, 8, 1)]
    img = dots(img, rect, pts, rgb(INK))
    if gap:
        img = dots(img, rect, [(cx - 3.5, cy, 7, gap + 1)], (40, 14, 12))
    img = dots(img, rect, [(cx - 1.5, cy, 1.4, 1.2), (cx + .2, cy, 1.4, 1.2)], TOOTH)
    img = dots(img, rect, [(cx - 3, cy + gap + 1, 6, 1.2)], LIP, .9)
    return img


def beard(img, h, fm, width=2.2, inset=2.6):
    S = 4
    x0, y0, w, hh = h['rect']
    m = _mask(h, w, hh, S, 0)
    yy, xx = np.mgrid[:hh * S, :w * S].astype(float) / S
    def erode(k):
        e = m.copy()
        for dx, dy in ((k, 0), (-k, 0), (0, -k), (k // 2, -k), (-k // 2, -k)):
            e = np.minimum(e, np.roll(np.roll(m, dx, 1), dy, 0))
        return e
    mx, my = fm['mouth'][0] - x0, fm['mouth'][1] - y0
    band = np.clip(erode(int(inset * S)) - erode(int((inset + width) * S)), 0, 1) * (yy > my - 3)
    goat = (np.abs(xx - mx) < 3.2 - 1.0 * np.clip((yy - my - 3) / 6, 0, 1)) & (yy > my + 2.4)
    tash = (np.abs(xx - mx) < 3.8) & (np.abs(yy - (my - 2.7)) < .6)
    a = np.clip(band + goat * m + tash * .9, 0, 1) * .97
    _blend(img, h['rect'], rgb(INK), a)
    return img


def face_extras(img, h, fm):
    x0, y0, w, hh = h['rect']
    nx, ny = fm['nose'][0] - x0, fm['nose'][1] - y0
    img = dots(img, h['rect'], [(nx - 1.5, ny, 1, 1), (nx + .5, ny, 1, 1)], (70, 38, 26), .8)
    img = dots(img, h['rect'], [(nx - .5, ny - 3, 1, 2.5)], (178, 124, 90), .5)
    for key in ('eye_on_image_left', 'eye_on_image_right'):
        ex, ey, ew, eh = fm[key]
        cx = ex - x0 + ew / 2
        side = -1 if cx < w / 2 else 1
        bx = cx + side * (ew * .55)
        img = dots(img, h['rect'], [(bx - 1, ey - y0 + eh + 2.5, 2, 1.5)], (176, 70, 58), .75)
    return img


def facet_hair(tile, hair, seed=21):
    w, h = tile.size
    rng = np.random.default_rng(seed)
    yy, xx = np.mgrid[:h, :w].astype(float)
    cols = 12
    tone = rng.uniform(.82, 1.12, cols)
    col = tone[np.clip((xx / w * cols).astype(int), 0, cols - 1)]
    rows = np.array([1.18, 1.05, .95, .86, .8, .74, .6])
    row = rows[np.clip((yy / h * 6).astype(int), 0, 6)]
    v = col * row + .06 * rng.standard_normal((h, w))
    v -= .08 * ((xx * cols / w) % 1 < .08)
    return Image.fromarray(np.uint8(np.clip(rgb(hair) * v[..., None], 0, 255)))


def ear_paint(img, e):
    x, y, w, h = e['rect']
    yy, xx = np.mgrid[:h, :w].astype(float)
    v = .95 - .12 * (np.abs(xx - w / 2) / (w / 2))
    t = np.zeros_like(v)
    t += .28 * np.exp(-((xx - w * .55) / 1.1) ** 2) * ((yy > h * .2) & (yy < h * .85))
    t += .2 * np.exp(-((yy - h * .3) / 1.2) ** 2) * (np.abs(xx - w * .45) < w * .3)
    v -= t
    img.paste(Image.fromarray(np.uint8(np.clip(rgb(SKIN) * v[..., None], 0, 255))), (x, y))
    return img


def marks(model_dir):
    lay = json.load(open(os.path.join(model_dir, 'islands.json')))
    anim = lay['mouth_anim']

    def extra(img, parts):
        h = parts['head']
        fm = h['face_marks']
        mt = anim['target']
        keep = img.crop((mt[0], mt[1], mt[0] + mt[2], mt[1] + mt[3]))
        img = flat_skin(img, h)
        img = big_eyes(img, h, iris='#f4c818', ring=INK, rx=7.4, ry=6.2, apart=.8, flat=True, rim=1.3, lid=2.4)
        img = brows(img, h, colour=INK, lift=6.5, thick=2.1, tilt=4.5)
        img = face_extras(img, h, fm)
        img = beard(img, h, fm)
        for name, r in [('closed', mt)] + list(anim['frames'].items()):
            img = mouth(img, r, name)
        if 'ears' in parts:
            img = ear_paint(img, parts['ears'])
        return img
    return extra


def run(model_dir):
    return paint(model_dir, skin=SKIN, hair=HAIR, iris='#f4c818',
                 face=dict(smile=0, brow_tilt=.8, brow_weight=.6, lash=1.0, eye_open=1.0, contrast=1.0),
                 hair_style=facet_hair, extra=marks(model_dir))
