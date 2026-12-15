import os, sys
sys.path.insert(0, r'tools')
import numpy as np
from PIL import Image
from _paint_actor import paint, hair_crop, rgb

HERE = os.path.dirname(os.path.abspath(__file__))
SHOE, ORANGE = '#2c2829', '#e8740c'
BAND_K, TROUS_K = .68, .49


def box(a, x, y, w, h, k):
    a[y:y + h, x:x + w] *= k


def extra(img, parts):
    a = np.asarray(img, float).copy()
    for name, k in (('hips', BAND_K), ('thigh_L', TROUS_K), ('shin_L', TROUS_K), ('pocket_L', TROUS_K)):
        x, y, w, h = parts[name]['rect']
        box(a, x, y, w, h, k)
    x, y, w, h = parts['hips']['rect']
    box(a, x, y + h - 2, w, 2, .8)
    box(a, x, y, w, 2, .7)
    x, y, w, h = parts['pocket_L']['rect']
    box(a, x, y, w, h, 1.04)
    box(a, x, y, 1, h, .72)
    box(a, x + w - 1, y, 1, h, .72)
    box(a, x, y + h - 1, w, 1, .72)
    box(a, x, y, w, 1, .78)
    box(a, x, y + h // 3, w, 1, .62)
    x, y, w, h = parts['shin_L']['rect']
    box(a, x, y + h - 3, w, 3, .84)
    for k in range(4):
        box(a, x, y + h * (5 + k) // 10, w, 1, .9)
    x, y, w, h = parts['thigh_L']['rect']
    box(a, x, y, w, 2, .82)
    x, y, w, h = parts['foot_L']['rect']
    yy, xx = np.mgrid[0:h, 0:w].astype(float)
    tex = np.asarray(img.crop((x, y, x + w, y + h)).convert('L'), float) / 255
    foot = rgb(SHOE)[None, None, :] * (.85 + .4 * (tex - tex.mean()))[..., None]
    stripe = (np.abs((yy - h * .55) + (xx - w * .35) * .4) < max(1.0, h * .07)) & (xx > w * .15) & (xx < w * .75)
    foot[stripe] = rgb(ORANGE)
    foot[(xx < w * .1) & (yy < h * .75)] = rgb(ORANGE) * .9
    foot[(xx > w * .55) & (xx < w * .8) & (yy < h * .3)] = rgb('#d8d4cc')
    a[y:y + h, x:x + w] = foot
    x, y, w, h = parts['sole_L']['rect']
    box(a, x, y, w, 1, .7)
    return Image.fromarray(np.uint8(np.clip(np.rint(a), 0, 255)))


paint(HERE, skin='#c89270', hair='#3a2a1e', iris='#4a3020', face=dict(smile=.2, brow_weight=1.3),
      hair_style=hair_crop, bare=('uparm_L', 'forearm_L'), extra=extra)
