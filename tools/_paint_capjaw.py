import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import numpy as np
from PIL import Image, ImageColor
from _paint_actor import paint
from _paint_face_marks import big_eyes, brows, _blend

SKIN, HAIR, BEARD, INK = '#8a5a3a', '#2a1a10', '#1c120c', '#150c07'
IRIS = '#f2c41c'


def rgb(c): return np.array(ImageColor.getrgb(c), float)


def box(img, rect, pts, colour, alpha=1.0):
    x, y, w, h = rect
    a = np.zeros((h * 4, w * 4))
    for px, py, pw, ph in pts:
        a[max(0, int(py * 4)):int((py + ph) * 4), max(0, int(px * 4)):int((px + pw) * 4)] = alpha
    _blend(img, rect, np.array(colour, float), a)
    return img


def skin(img, rect, seed=3):
    x, y, w, h = rect
    rng = np.random.default_rng(seed)
    yy, xx = np.mgrid[:h, :w].astype(float)
    v = 1.0 + .015 * rng.standard_normal((h, w))
    img.paste(Image.fromarray(np.uint8(np.clip(rgb(SKIN) * v[..., None], 0, 255))), (x, y))
    return img


def flat(img, rect, colour, seed=5, rows=0, cols=0):
    x, y, w, h = rect
    rng = np.random.default_rng(seed)
    yy, xx = np.mgrid[:h, :w].astype(float)
    v = 1 + .05 * rng.standard_normal((h, w))
    if cols:
        tone = rng.uniform(.86, 1.14, cols)
        v *= tone[np.clip((xx / w * cols).astype(int), 0, cols - 1)]
        v -= .07 * ((xx * cols / w) % 1 < .1)
    if rows:
        band = np.linspace(1.22, .72, rows)
        v *= band[np.clip((yy / h * rows).astype(int), 0, rows - 1)]
    img.paste(Image.fromarray(np.uint8(np.clip(rgb(colour) * v[..., None], 0, 255))), (x, y))
    return img


def mouth(img, rect, frame):
    x, y, w, h = rect
    img.paste(Image.fromarray(np.uint8(np.full((h, w, 3), rgb(SKIN)))), (x, y))
    cx, cy = w / 2, h / 2 - 1
    gap = {'closed': 0, 'half': 1.5, 'open': 2.6}[frame]
    img = box(img, rect, [(cx - 3.5, cy - .6, 7, 1)], rgb(INK))
    if gap:
        img = box(img, rect, [(cx - 3, cy + .4, 6, gap)], (52, 16, 12))
    img = box(img, rect, [(cx - 1.4, cy + .3, 2.8, 1.3)], (240, 236, 226))
    img = box(img, rect, [(cx - 2.6, cy + gap + 1.3, 5.2, 1.3)], (156, 64, 52), .9)
    return img


def face(img, h):
    r = h['rect']; x0, y0 = r[:2]
    fm = h['face_marks']
    img = skin(img, r)
    img = big_eyes(img, h, iris=IRIS, ring=INK, rx=8.2, ry=7.4, apart=.6, flat=True, rim=1.1, lid=1.8)
    img = brows(img, h, colour=INK, lift=9.5, thick=1.9, tilt=4.5)
    nx, ny = fm['nose'][0] - x0, fm['nose'][1] - y0
    img = box(img, r, [(nx - 2, ny, 4, 1)], (66, 34, 22), .85)
    img = box(img, r, [(nx - .5, ny - 3.5, 1, 3)], (176, 122, 88), .45)
    for key in ('eye_on_image_left', 'eye_on_image_right'):
        ex, ey, ew, eh = fm[key]
        cx = ex - x0 + ew / 2
        side = -1 if cx < r[2] / 2 else 1
        img = box(img, r, [(cx + side * ew * .62 - 1, ey - y0 + eh + 2.5, 2, 2)], (178, 74, 60), .7)
    return img


def ears(img, e):
    x, y, w, h = e['rect']
    yy, xx = np.mgrid[:h, :w].astype(float)
    v = .96 - .1 * np.abs(xx - w / 2) / (w / 2)
    v -= .22 * np.exp(-((xx - w * .5) / 1.4) ** 2) * ((yy > h * .25) & (yy < h * .8))
    img.paste(Image.fromarray(np.uint8(np.clip(rgb(SKIN) * v[..., None], 0, 255))), (x, y))
    return img


def marks(model_dir):
    anim = json.load(open(os.path.join(model_dir, 'islands.json')))['mouth_anim']

    def extra(img, parts):
        img = face(img, parts['head'])
        for name, rr in [('closed', anim['target'])] + list(anim['frames'].items()):
            img = mouth(img, rr, name)
        if 'ears' in parts: img = ears(img, parts['ears'])
        if 'beard' in parts: img = flat(img, parts['beard']['rect'], BEARD, seed=9)
        if 'hair' in parts: img = flat(img, parts['hair']['rect'], HAIR, seed=21, rows=6, cols=16)
        return img
    return extra


def run(model_dir):
    return paint(model_dir, skin=SKIN, hair=HAIR, iris=IRIS,
                 face=dict(smile=0, brow_tilt=.8, brow_weight=.6, lash=1.0, eye_open=1.0, contrast=1.0, blush=0),
                 extra=marks(model_dir))


if __name__ == '__main__':
    run(sys.argv[1])
