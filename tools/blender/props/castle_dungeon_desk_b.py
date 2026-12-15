import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *

HW, Y0, Y1, T, CH = 1.45, -.5, .5, .06, .03
XS = [-HW + 2 * HW * k / 3 for k in range(4)]
BOARDS = 4
PROFILE = [(Y0, 0), (Y1, 0), (Y1, T - .025), (Y1 - CH, T), (Y0, T)]


def build(R):
    w = R.part('wood', '#4c2c1b')
    seg = XS[1] - XS[0]; tw = Y1 - CH - Y0
    w._panel('top', seg, tw, grain='h')
    for x0, x1 in zip(XS, XS[1:]):
        for j in range(BOARDS):
            a, b = Y0 + tw * j / BOARDS, Y0 + tw * (j + 1) / BOARDS
            va, vb = j / BOARDS, (j + 1) / BOARDS
            w.poly([(x0, a, T), (x1, a, T), (x1, b, T), (x0, b, T)], 'top', uvs=[(0, va), (1, va), (1, vb), (0, vb)], out=(0, 0, 1))
        w.poly([(x0, Y1 - CH, T), (x1, Y1 - CH, T), (x1, Y1, T - .025), (x0, Y1, T - .025)], 'lip', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=(0, 1, 1))
        w.poly([(x1, Y1, 0), (x0, Y1, 0), (x0, Y1, T - .025), (x1, Y1, T - .025)], 'back', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=(0, 1, 0))
        w.poly([(x0, Y0, 0), (x1, Y0, 0), (x1, Y0, T), (x0, Y0, T)], 'front', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=(0, -1, 0))
    w.poly([(HW, y, z) for y, z in PROFILE], 'end', out=(1, 0, 0))
    w.poly([(-HW, y, z) for y, z in reversed(PROFILE)], 'end', out=(-1, 0, 0))


def paint(Tx):
    np = Tx.np
    c = Tx('wood', 'top'); h, w = c.a.shape
    rs = np.random.RandomState(35060)
    u = np.arange(w) / w
    M = np.ones((h, w))
    rows = np.convolve(rs.normal(0, 1, h + 4), [.25, .5, .25], 'same')[2:h + 2]
    for y in range(h):
        k = rs.randint(1, 4); ph = rs.rand()
        M[y] = 1 + .05 * rows[y] * (1 + .5 * np.sin(2 * np.pi * (k * u + ph)))
    for _ in range(h // 3):
        y = rs.randint(0, h); a = rs.randint(0, w); n = rs.randint(w // 4, w * 3 // 4)
        M[y, (a + np.arange(n)) % w] *= rs.uniform(.8, .9)
    for _ in range(h // 6):
        y = rs.randint(0, h); a = rs.randint(0, w); n = rs.randint(w // 6, w // 2)
        M[y, (a + np.arange(n)) % w] *= rs.uniform(1.06, 1.12)
    bh = h / BOARDS
    for j in range(BOARDS):
        y0, y1 = int(round(j * bh)), int(round((j + 1) * bh))
        M[y0:y1] *= rs.uniform(.9, 1.06) * np.linspace(1.03, .95, y1 - y0)[:, None]
        M[y0:min(y0 + 2, h)] *= .62
        if y0 + 2 < h: M[y0 + 2] *= 1.08
    M[-2:] *= .62
    c.a[...] = M
    l = Tx('wood', 'lip'); l.a[...] = 1.12 * (1 + .04 * rs.normal(0, 1, l.a.shape))
    for p in ('back', 'front'):
        Tx('wood', p).mul(.8)


prop('castle_dungeon_desk_b', build, paint, tex=(128, 128), budget=(20, 150),
     describe='desk top, one long thick plank slab of four lengthwise boards with a chamfered far edge, no legs (only the top is seen)',
     tags=['desk', 'desk top', 'table top', 'plank', 'wood', 'castle', 'dungeon'])
made_for('castle_dungeon_desk_b', 'castle dungeon streaming room')
