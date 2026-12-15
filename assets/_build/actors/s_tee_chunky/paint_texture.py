import os, sys
sys.path.insert(0, r'tools')
import numpy as np
from PIL import Image
from _paint_actor import paint, hair_crop, rgb

HERE = os.path.dirname(os.path.abspath(__file__))
SHOE, ORANGE, WHITE = '#2a2627', '#e8740c', '#e2ded6'


def box(a, x, y, w, h, k):
    a[y:y + h, x:x + w] *= k


def mottle(a, x, y, w, h, seed, amp=.09):
    rng = np.random.default_rng(seed)
    n = rng.standard_normal((h // 2 + 1, w // 2 + 1))
    n = np.kron(n, np.ones((2, 2)))[:h, :w]
    a[y:y + h, x:x + w] *= (1 + amp * n)[..., None]


def fold(a, x, y, w, h, c, r, slope, k=.8):
    yy, xx = np.mgrid[0:h, 0:w].astype(float)
    d = np.abs((xx - c) - slope * (yy - r))
    m = (d < 1.2) & (np.abs(yy - r) < h * .12)
    a[y:y + h, x:x + w][m] *= k


def extra(img, parts):
    a = np.asarray(img, float).copy()
    for i, name in enumerate(('thigh_L', 'shin_L', 'hips', 'pocket_L')):
        x, y, w, h = parts[name]['rect']
        mottle(a, x, y, w, h, 11 + i, .05 if name != 'hips' else .025)
    x, y, w, h = parts['hips']['rect']
    box(a, x, y + h - 3, w, 3, .62)
    box(a, x, y, w, 2, .72)
    hw = w // 2
    px0, pw, py0, ph = x + hw // 4, hw // 2, y + int(h * .35), int(h * .35)
    box(a, px0, py0, pw, ph, 1.08)
    box(a, px0, py0, pw, 1, .7)
    box(a, px0, py0 + ph - 1, pw, 1, .78)
    box(a, px0, py0, 1, ph, .78)
    box(a, px0 + pw - 1, py0, 1, ph, .78)
    x, y, w, h = parts['thigh_L']['rect']
    box(a, x, y, w, 2, .8)
    for c, r, s in ((w * .2, h * .55, .5), (w * .62, h * .7, -.4), (w * .85, h * .4, .3)):
        fold(a, x, y, w, h, c, r, s, .82)
    x, y, w, h = parts['shin_L']['rect']
    for c, r, s in ((w * .3, h * .45, -.5), (w * .7, h * .62, .45)):
        fold(a, x, y, w, h, c, r, s, .82)
    box(a, x, y + h - 3, w, 3, .86)
    x, y, w, h = parts['pocket_L']['rect']
    box(a, x, y, 1, h, .7)
    box(a, x + w - 1, y, 1, h, .7)
    box(a, x, y + h - 1, w, 1, .7)
    box(a, x, y, w, 1, .8)
    box(a, x, y + h // 3, w, 1, .6)
    x, y, w, h = parts['foot_L']['rect']
    yy, xx = np.mgrid[0:h, 0:w].astype(float)
    tex = np.asarray(img.crop((x, y, x + w, y + h)).convert('L'), float) / 255
    foot = rgb(SHOE)[None, None, :] * (.9 + .3 * (tex - tex.mean()))[..., None]
    swoosh = (np.abs((yy - h * .6) + (xx - w * .55) * .3) < max(1.0, h * .07)) & (xx > w * .35) & (xx < w * .85)
    foot[swoosh] = rgb(ORANGE)
    chk = (xx > w * .15) & (xx < w * .45) & (yy < h * .3)
    cell = ((xx // 2 + yy // 2) % 2 == 0)
    foot[chk & cell] = rgb(ORANGE)
    foot[chk & ~cell] = rgb(WHITE)
    foot[(xx > w * .88) & (yy > h * .3) & (yy < h * .6)] = rgb(ORANGE) * .85
    a[y:y + h, x:x + w] = foot
    x, y, w, h = parts['sole_L']['rect']
    box(a, x, y + h - 2, w, 2, .72)
    box(a, x, y, w, 1, .85)
    x, y, w, h = parts['collar']['rect']
    box(a, x, y, w, h, .85)
    box(a, x, y + h - 1, w, 1, .7)
    return Image.fromarray(np.uint8(np.clip(np.rint(a), 0, 255)))


paint(HERE, skin='#c89270', hair='#3a2a1e', iris='#4a3020', face=dict(smile=.2, brow_weight=1.3),
      hair_style=hair_crop, bare=('uparm_L', 'forearm_L'), extra=extra)
