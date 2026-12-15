import os, sys, json
sys.path.insert(0, r'tools')
import numpy as np
from PIL import Image
from _paint_actor import paint, hair_crop, rgb

HERE = os.path.dirname(os.path.abspath(__file__))
BAND, TROUS, SHOE, SOLE, ORANGE = '#cfcecb', '#a3a19d', '#2c2729', '#dedcd6', '#e8740c'
LAY = json.load(open(os.path.join(HERE, 'islands.json')))


def rect(parts, name):
    return [int(v) for v in parts[name]['rect']]


def pocket_box(parts):
    small = parts['thigh_L']['polys'][-5:]
    xs = [v[0] for p in small for v in p]; ys = [v[1] for p in small for v in p]
    return int(min(xs)), int(min(ys)), int(np.ceil(max(xs))), int(np.ceil(max(ys)))


def extra(img, parts):
    a = np.asarray(img, float).copy()
    x, y, w, h = rect(parts, 'hips')
    cut = y + int(round(h * .62))
    a[cut:y + h, x:x + w] *= rgb(TROUS) / rgb(BAND)
    a[cut:cut + 1, x:x + w] *= .72
    a[cut - 2:cut, x:x + w] *= .9
    a[cut + 1:cut + 3, x:x + w] *= 1.06
    x0, y0, x1, y1 = pocket_box(parts)
    a[y0:y1, x0:x1] *= 1.05
    a[y0:y1, x0:x0 + 1] *= .7
    a[y0:y1, x1 - 1:x1] *= .7
    a[y1 - 1:y1, x0:x1] *= .7
    flap = y0 + max(2, (y1 - y0) * 3 // 10)
    a[flap:flap + 1, x0:x1] *= .62
    a[flap + 1:flap + 2, x0:x1] *= 1.08
    a[y0:y0 + 1, x0:x1] *= .8
    a[flap - 1:flap, (x0 + x1) // 2 - 1:(x0 + x1) // 2 + 1] *= .7
    x, y, w, h = rect(parts, 'shin_L')
    a[y + h - 3:y + h, x:x + w] *= .82
    a[y + h - 1:y + h, x:x + w] *= .85
    x, y, w, h = rect(parts, 'thigh_L')
    a[y:y + 2, x:x + w] *= .85
    x, y, w, h = rect(parts, 'foot_L')
    yy, xx = np.mgrid[0:h, 0:w].astype(float)
    tex = np.asarray(img.crop((x, y, x + w, y + h)).convert('L'), float) / 255
    shade = .8 + .4 * (tex - tex.mean())
    foot = rgb(SHOE)[None, None, :] * shade[..., None]
    sole = yy >= h * .66
    foot[sole] = rgb(SOLE) * (.92 + .08 * np.cos(xx[sole] * 1.3))[..., None]
    foot[(yy >= h * .66) & (yy < h * .66 + 1)] *= .62
    stripe = (np.abs((yy - h * .6) + (xx - w * .3) * .45) < 1.1) & (xx > w * .18) & (xx < w * .72) & ~sole
    foot[stripe] = rgb(ORANGE)
    heel = (xx > w * .86) & (yy < h * .5)
    foot[heel] = rgb(ORANGE) * .95
    lace = (xx > w * .2) & (xx < w * .5) & (yy < h * .22)
    foot[lace] = rgb(ORANGE) * 1.0
    a[y:y + h, x:x + w] = foot
    return Image.fromarray(np.uint8(np.clip(np.rint(a), 0, 255)))


paint(HERE, skin='#8a5a3c', hair='#2a1a10', iris='#3a2414', face=dict(smile=.1, brow_weight=1.4),
      hair_style=hair_crop, bare=('uparm_L', 'forearm_L'), extra=extra)
