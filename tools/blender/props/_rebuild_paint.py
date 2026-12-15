# Grey painter for the rebuild pack: python _rebuild_paint.py <out folder>
# Same job as _city_paint.py (reuses its materials, 'sheet' included) plus:
#   fur:    short dark and light strokes along one direction (dir in degrees, 90 = down the island), lit middle column
#   bone:   pale, pitted, a few hairline cracks
#   scales: rows of overlapping arcs
#   facets: big flat angular patches of different tone (cut gems, hammered metal, chipped rock)
import sys, os, math
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import numpy as np
from PIL import Image, ImageDraw
import _level_paint as LP
import _city_paint  # noqa: adds sheet and tyre
S = LP.S


def fur(W, H, seed, rnd, dir=90, length=3.0, round_=.35, grad=.25, dense=1.0, **k):
    u, v = LP.uv(W, H); M = 1 + grad * (.5 - v) - round_ * (2 * u - 1) ** 2; D, L = LP.Lay(W, H), LP.Lay(W, H)
    for _ in range(int(W * H / (S * S) * dense)):
        x, y = rnd.uniform(-.05, 1.05) * W, rnd.uniform(-.1, 1) * H; a = math.radians(dir + rnd.uniform(-25, 25)); ln = length * S * rnd.uniform(.5, 1.3)
        (D if rnd.random() < .55 else L).d.line([x, y, x + math.cos(a) * ln, y + math.sin(a) * ln], fill=rnd.randint(110, 255), width=max(2, S // 2))
    return M - .24 * D.a(S * .3) + .16 * L.a(S * .3) + .1 * (LP.nz(W, H, S * 5, S * 5, seed) - .5)


def bone(W, H, seed, rnd, round_=.35, grad=.25, cracks=3, **k):
    u, v = LP.uv(W, H); M = 1.06 + grad * (.5 - v) - round_ * (2 * u - 1) ** 2 + .12 * (LP.nz(W, H, S * 4, S * 4, seed) - .5); C, Pt = LP.Lay(W, H), LP.Lay(W, H)
    for _ in range(cracks):
        x, y = rnd.uniform(.1, .9) * W, rnd.uniform(.05, .8) * H; a = rnd.uniform(0, math.pi); pts = [(x, y)]
        for _k in range(rnd.randint(3, 5)): a += rnd.uniform(-.9, .9); x += math.cos(a) * 2.5 * S; y += math.sin(a) * 2.5 * S; pts.append((x, y))
        C.d.line(pts, fill=rnd.randint(150, 255), width=max(2, S // 2))
    for _ in range(max(2, W * H // (S * S * 50))):
        x, y = rnd.uniform(0, W), rnd.uniform(0, H); r = rnd.uniform(.3, .8) * S; Pt.d.ellipse([x - r, y - r, x + r, y + r], fill=rnd.randint(80, 200))
    return M - .32 * C.a(S * .15) - .16 * Pt.a(S * .3)


def scales(W, H, seed, rnd, size=3.0, round_=.3, grad=.25, **k):
    u, v = LP.uv(W, H); M = 1 + grad * (.5 - v) - round_ * (2 * u - 1) ** 2; D, L = LP.Lay(W, H), LP.Lay(W, H); sz = size * S; j = 0; y = -sz / 2
    while y < H + sz:
        x = -sz + (sz / 2 if j % 2 else 0)
        while x < W + sz:
            D.d.arc([x, y - sz * .6, x + sz, y + sz * .6], 0, 180, fill=rnd.randint(150, 255), width=max(2, S // 2))
            L.d.arc([x + sz * .15, y - sz * .9, x + sz * .85, y + sz * .25], 20, 160, fill=rnd.randint(90, 200), width=max(2, S // 2)); x += sz
        y += sz * .62; j += 1
    return M - .34 * D.a(S * .25) + .16 * L.a(S * .3) + .08 * (LP.nz(W, H, S * 4, S * 4, seed) - .5)


def facets(W, H, seed, rnd, cells=4, contrast=.3, grad=.2, **k):
    """flat angular patches: nearest of a few random points decides the tone, with a light edge between patches"""
    u, v = LP.uv(W, H); n = max(3, cells * cells); px = np.array([rnd.random() for _ in range(n)]); py = np.array([rnd.random() for _ in range(n)])
    tone = np.array([rnd.uniform(-contrast, contrast) for _ in range(n)]) + (.5 - py) * .3
    d = (u[..., None] - px) ** 2 + (v[..., None] - py) ** 2; o = np.argsort(d, axis=-1); i0 = o[..., 0]
    d0 = np.take_along_axis(d, o[..., :1], -1)[..., 0]; d1 = np.take_along_axis(d, o[..., 1:2], -1)[..., 0]
    edge = (np.sqrt(d1) - np.sqrt(d0)) < 1.2 * S / max(W, H)
    return 1 + tone[i0] + grad * (.5 - v) + .14 * edge + .05 * (LP.nz(W, H, S * 2, S * 2, seed) - .5)


def ramp(W, H, seed, rnd, base='rock', steps=5, lo=-.36, hi=.3, **k):
    """`steps` bands of the base material from dark (left) to light (right): see lit() in _rebuild_common.py"""
    u, v = LP.uv(W, H); M = np.array(LP.MATS[base](W, H, seed, rnd, **k), float); M = 1 + (M - M.mean()) * .6
    return M + lo + (hi - lo) * np.minimum(np.floor(u * steps), steps - 1) / (steps - 1)


def plain(W, H, seed, rnd, **k): return 1 + .14 * (LP.nz(W, H, S * 3, S * 3, seed) - .5) + .1 * (LP.nz(W, H, S, S, seed + 1) - .5)


LP.MATS.update(fur=fur, bone=bone, scales=scales, facets=facets, ramp=ramp, plain=plain)


def _over(f):
    """any material can take ops=[...] (Sheet ops): drawn on top of it as brightness offsets (saddles, stripes, bands)"""
    def g(W, H, seed, rnd, ops=None, **kw):
        M = np.array(f(W, H, seed, rnd, **kw), float)
        return M if not ops else M + (_city_paint.sheet(W, H, seed, rnd, grad=0, noise=0, ops=ops) - 1)
    return g


for _k in list(LP.MATS):
    if _k != 'sheet': LP.MATS[_k] = _over(LP.MATS[_k])
if __name__ == '__main__': LP.main(sys.argv[1])
