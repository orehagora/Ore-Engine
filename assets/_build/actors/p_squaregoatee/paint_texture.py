import os, sys
sys.path.insert(0, r'tools')
import numpy as np
from PIL import ImageColor
from _paint_actor import paint, hair_crop
from _paint_face_marks import big_eyes, beard_line, brows, _blend

D = os.path.dirname(os.path.abspath(__file__))


def cheeks(img, h):
    S = 4
    x0, y0, w, hh = h['rect']
    fm = h['face_marks']
    yy, xx = np.mgrid[:hh * S, :w * S].astype(float) / S
    a = np.zeros_like(xx)
    for key in ('eye_on_image_left', 'eye_on_image_right'):
        ex, ey, ew, eh = fm[key]
        cx, cy = ex - x0 + ew / 2, ey - y0 + eh + 2.4
        cx += -2.2 if cx < w / 2 else 2.2
        a = np.maximum(a, ((np.abs(xx - cx) + np.abs(yy - cy)) < 1.3).astype(float))
    _blend(img, h['rect'], np.array(ImageColor.getrgb('#c8452a'), float), a * .85)
    return img


def marks(img, parts):
    h = parts['head']
    img = big_eyes(img, h, rx=8.2, ry=7.2, apart=.6, flat=True, rim=1.22, lid=2.2)
    img = brows(img, h, lift=9.5, thick=2.6, tilt=4.0)
    img = beard_line(img, h, width=3.0, goatee=(2.2, 6.0), inset=2.0, alpha=.95)
    return cheeks(img, h)


paint(D, skin='#a8754f', hair='#3b2514', iris='#e8b818',
      face=dict(smile=0, brow_tilt=.8, brow_weight=.6, lash=1.0, eye_open=1.0, contrast=1.05), hair_style=hair_crop, extra=marks)
