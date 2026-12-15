# One tatami mat lying flat (0.9 x 1.8 m, long side along Y): a woven straw top 2 cm up, and the two dark cloth
# borders down the long sides 5 mm above the straw so they never share its plane. Lay several on a floor box.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

W, L, B = .45, .9, .05


def build(R):
    s = R.part('straw', '#b3a666', mat='fabric')
    s.quad([(-W, -L, .02), (W, -L, .02), (W, L, .02), (-W, L, .02)], 'weave', out=(0, 0, 1))
    t = R.part('trim', '#38402c', mat='fabric')
    for x0 in (-W, W - B):
        t.quad([(x0, -L, .025), (x0 + B, -L, .025), (x0 + B, L, .025), (x0, L, .025)], 'border', out=(0, 0, 1))


def paint(T):
    np = T.np; w = T('straw', 'weave'); a = w.a; h, wd = a.shape
    a[...] = 1.0 + np.random.RandomState(3).uniform(-.025, .025, (h, wd))
    for y in range(h):                                    # rush weave: soft alternate rows across the short side
        a[y, :] *= 1.05 if (y // 1) % 2 else .95
    w.frame(0, 0, 1, 1, m=.9, hi=None)
    T('trim', 'border').mul(1.0).frame(0, 0, 1, 1, m=.8, hi=None)


prop('japanese_tea_room_tatami', build, paint, tex=(64, 64), budget=(4, 12),
     describe='tatami floor mat lying flat, long rectangle of woven straw with dark cloth borders down both long sides',
     tags=['tatami', 'mat', 'floor', 'japanese', 'tea room', 'straw', 'rug'], mount='floor')
made_for('japanese_tea_room_tatami', 'japanese tea room streaming room')
