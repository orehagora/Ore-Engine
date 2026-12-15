# Heart: a puffed heart with two full lobes, a deep cleft and a sharp point, the same on both faces, painted with a
# soft highlight on the upper lobe.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('heart', 'pickup', tex=(64, 64), budget=(90, 170))
N = 14; k = .0115
O = [Vector((16 * math.sin(t) ** 3 * k, 0, (13 * math.cos(t) - 5 * math.cos(2 * t) - 2 * math.cos(3 * t) - math.cos(4 * t) + 17) * k)) for t in (2 * math.pi * i / N for i in range(N))]
H = max(q.z for q in O); W = max(q.x for q in O); c = Vector((0, 0, H * .62)); B = (-W, 0, W, H)
fs = Sheet(B, grad=.4, noise=.08).ell(-W * .78, H * .58, -W * .2, H * .92, .3).ell(-W * .62, H * .7, -W * .36, H * .86, .25)
h = P.part('heart', fs, '#e8283a', island=(60, 60))
for sg in (-1, 1):
    R = [[c + (q - c) * s + Vector((0, sg * y, 0)) for q in O] for s, y in ((1, 0), (.8, .065), (.42, .1))] + [[c + Vector((0, sg * .11, 0))]]
    for A_, B_ in zip(R, R[1:]):
        for i in range(N):
            f = [A_[i], A_[(i + 1) % N]] + ([B_[(i + 1) % N], B_[i]] if len(B_) > 1 else [B_[0]]); proj(h, f, FULL, B)
P.finish(describe='heart, puffed with two full lobes, a deep cleft and a sharp point, the same on both faces',
         tags=['heart', 'health', 'life', 'heal', 'love', 'collectible', 'power-up'], solid=None, made_for='any game: health or an extra life')
