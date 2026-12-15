import os, sys
import numpy as np
from PIL import Image
sys.path.insert(0, r'tools')
from _paint_actor import paint, hair_crop, rgb, px


def extra(img, parts):
    a = np.asarray(img, float).copy()
    for name, info in parts.items():
        x, y, w, h = info['rect']
        yy, xx = np.mgrid[:h, :w].astype(float)
        if name.startswith('shoe_sole'):
            v = 1.0 - .28 * (yy > h * .72) - .12 * (np.sin(xx * 1.3) > .6) * (yy > h * .72)
            a[y:y + h, x:x + w] = rgb(info['color']) * v[..., None]
        elif name.startswith('shoe_trim'):
            check = ((xx // 3 + yy // 3) % 2 == 0) & (yy < h * .7)
            v = np.where(check, 1.0, 0.0)[..., None]
            a[y:y + h, x:x + w] = rgb('#9c9890') * v + rgb(info['color']) * (1 - v) * (.85 + .15 * (yy / h))[..., None]
        elif name.startswith('thigh_pocket'):
            seam = (xx < 1) | (xx > w - 2) | (yy > h - 2) | (np.abs(yy - h * .45) < .8)
            a[y:y + h, x:x + w] *= np.where(seam, .7, 1.0)[..., None]
        elif name == 'shirt_hem':
            ky = (yy > h * .3) & (yy < h * .72)
            kx = ((xx % (w / 2)) > w * .12) & ((xx % (w / 2)) < w * .38)
            edge = ky & kx & ((np.abs(yy - h * .3) < .8) | (np.abs(yy - h * .72) < .8) | (np.abs((xx % (w / 2)) - w * .12) < .8) | (np.abs((xx % (w / 2)) - w * .38) < .8))
            a[y:y + h, x:x + w] *= np.where(edge, .8, 1.0)[..., None]
            a[y:y + h, x:x + w] *= (1 - .18 * np.exp(-(yy / 2.5) ** 2))[..., None]
        elif name.startswith('shin'):
            a[y:y + h, x:x + w] *= (1 - .16 * np.clip((yy - h * .45) / (h * .55), 0, 1) * (np.sin(xx * .9) > 0))[..., None]
        elif name.startswith('foot'):
            a[y:y + h, x:x + w] *= (.9 + .2 * np.exp(-((yy - h * .3) / (h * .25)) ** 2))[..., None]
    return px(a)


paint(os.path.dirname(os.path.abspath(__file__)), skin='#5e412b', hair='#25170c', iris='#c8a020',
      face=dict(smile=0, brow_weight=1.4), hair_style=hair_crop, extra=extra, bare=('uparm_L', 'forearm_L'))
