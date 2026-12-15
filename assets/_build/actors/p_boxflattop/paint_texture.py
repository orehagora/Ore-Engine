import os, sys
sys.path.insert(0, r'tools')
import numpy as np
from _paint_actor import paint, px, rgb


def hair_block(tile, hair, seed=9):
    w, h = tile.size
    rng = np.random.default_rng(seed)
    y, x = np.mgrid[:h, :w].astype(float)
    v = .9 + .07 * rng.standard_normal((h, w))
    for _ in range(int(w / 3)):
        cx, cy, ln = rng.uniform(0, w), rng.uniform(0, h), rng.uniform(2, 5)
        v -= .1 * ((np.abs(x - cx) < .6) & (np.abs(y - cy) < ln)).astype(float)
    v *= 1.04 - .16 * (y / h) ** 2
    return px(rgb(hair) * np.clip(v, .55, 1.2)[..., None])


paint(os.path.dirname(os.path.abspath(__file__)), skin='#a8754f', hair='#2c1a14', hair_style=hair_block)
