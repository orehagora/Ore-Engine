import os, sys
import numpy as np
from PIL import Image, ImageColor
sys.path.insert(0, r'tools')
from _paint_actor import paint


def facets(tile, hair, seed=5):
    w, h = tile.size
    rng = np.random.default_rng(seed)
    y, x = np.mgrid[:h, :w].astype(float)
    col = np.floor(x / w * 20)
    face = rng.uniform(-.09, .09, 21)[col.astype(int)]
    t = y / max(h - 1, 1)
    v = 1.18 - .5 * t ** 1.2 + face
    v += .05 * rng.standard_normal((h, w))
    for k in range(int(w / 3)):
        sx = rng.uniform(0, w)
        sy = rng.uniform(.25, .9) * h
        ln = rng.uniform(.06, .16) * h
        m = (np.abs(x - sx) < .7) & (y > sy) & (y < sy + ln)
        v[m] *= .78
    v[t > .9] *= .8
    base = np.array(ImageColor.getrgb(hair), float)
    return Image.fromarray(np.uint8(np.clip(base * np.clip(v, .4, 1.5)[..., None], 0, 255)))


paint(os.path.dirname(os.path.abspath(__file__)), skin='#a8754f', hair='#2a1a12', hair_style=facets)
