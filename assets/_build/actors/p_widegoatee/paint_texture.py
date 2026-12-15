import os, sys, json
sys.path.insert(0, r'tools')
import numpy as np
from PIL import Image, ImageColor, ImageFilter
from _paint_actor import paint, hair_crop
from _paint_face_marks import big_eyes, beard_line, brows, _blend, _mask

D = os.path.dirname(os.path.abspath(__file__))
SKIN, HAIR, INK = '#a8643a', '#2e1c12', '#170d07'


def flatten(img, h):
    x, y, w, hh = h['rect']
    a = np.asarray(img, float).copy()
    t = a[y:y + hh, x:x + w]
    lum = t @ np.array([.2126, .7152, .0722])
    cap = np.array(ImageColor.getrgb(SKIN), float) @ np.array([.2126, .7152, .0722])
    a[y:y + hh, x:x + w] = t * np.minimum(1.0, cap / np.maximum(lum, 1))[..., None]
    return Image.fromarray(np.uint8(np.clip(a, 0, 255)))


def goatee_and_lips(img, h):
    S = 4
    x0, y0, w, hh = h['rect']
    tx, ty, tw, th = json.load(open(os.path.join(D, 'islands.json')))['mouth_anim']['target']
    mx, my = tx - x0 + tw / 2, ty - y0 + th / 2
    yy, xx = np.mgrid[:hh * S, :w * S].astype(float) / S
    goat = (np.abs(xx - mx) < 2.3 - .5 * np.clip((yy - my) / 6, 0, 1)) & (yy > my + 1.6) & (yy < hh)
    _blend(img, h['rect'], np.array(ImageColor.getrgb(INK), float), goat.astype(float) * .95)
    lips = (np.abs(xx - mx) < 3.2) & (np.abs(yy - my) < .9)
    _blend(img, h['rect'], np.array([150, 52, 44], float), lips.astype(float) * .9)
    mid = (np.abs(xx - mx) < 2.6) & (np.abs(yy - my) < .35)
    _blend(img, h['rect'], np.array([40, 14, 10], float), mid.astype(float) * .9)
    return img


def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): return np.where(c <= .0031308, c * 12.92, 1.055 * np.clip(c, 0, 1) ** (1 / 2.4) - .055)


def calibrate(img, isl, gain):
    x, y, w, h = isl['rect']
    used = np.asarray(Image.fromarray(np.uint8(_mask(isl, w, h, 1, 0) > 0) * 255).filter(ImageFilter.MaxFilter(5))) > 0
    a = np.asarray(img, float).copy()
    t = lin(a[y:y + h, x:x + w] / 255)
    want = t.reshape(-1, 3).mean(0) / np.array(gain)
    free = ~used
    u = np.clip((want * t.shape[0] * t.shape[1] - t[used].sum(0)) / max(free.sum(), 1), 0, 1)
    t[free] = u
    a[y:y + h, x:x + w] = srgb(t) * 255
    print(isl['part'], 'free %.2f' % free.mean(), 'fill', np.round(srgb(u) * 255), 'mean ratio', np.round(t.reshape(-1, 3).mean(0) / want, 2))
    return Image.fromarray(np.uint8(np.clip(a.round(), 0, 255)))


GAIN = (.78, .57, .48)


def marks(img, parts):
    h = parts['head']
    img = flatten(img, h)
    img = big_eyes(img, h, iris='#f6c81c', ring=INK, rx=6.6, ry=6.2, apart=1.0, flat=True, rim=1.24, lid=1.6)
    img = brows(img, h, colour=INK, lift=4.6, thick=2.8, tilt=4.2)
    img = beard_line(img, h, colour=INK, width=1.5, goatee=(.1, .1), tash=False, inset=.5, alpha=.95)
    img = goatee_and_lips(img, h)
    img = calibrate(img, h, GAIN)
    return calibrate(img, parts['ears'], GAIN) if 'polys' in parts.get('ears', {}) else img


paint(D, skin=SKIN, hair=HAIR, iris='#f6c81c',
      face=dict(smile=0, brow_tilt=.8, brow_weight=.5, lash=1.0, eye_open=1.0, contrast=.75, blush=0), hair_style=hair_crop, extra=marks)
