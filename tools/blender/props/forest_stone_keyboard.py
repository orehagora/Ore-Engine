# Forest stone keyboard (typist at -Y): a thick chipped stone slab with a bevelled rim, sloping up to the back,
# raised stone key rows (function row, five main rows, two navigation blocks, number pad) and moss pads on the rim.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

HX, HY = .235, .085
zt = lambda y: .026 + (y + HY) / (2 * HY) * .012    # top of the slab, sloping up to the back
MAIN = [(-.064, -.046), (-.043, -.025), (-.022, -.004), (-.001, .017), (.020, .038)]   # rows front -> back (y0, y1)
FN = (.048, .066)


def outline(rnd, j=.003):
    c = .022; pts = [(-HX + c, -HY), (0, -HY - .002), (HX - c, -HY), (HX, -HY + c), (HX + .002, 0), (HX, HY - c), (HX - c, HY), (0, HY + .001), (-HX + c, HY), (-HX, HY - c), (-HX - .002, 0), (-HX, -HY + c)]
    return [(x + rnd.uniform(-j, j), y + rnd.uniform(-j, j)) for x, y in pts]


def build(R):
    s = R.part('stone', '#6a665c'); rnd = random.Random(4); o = outline(rnd)
    lo = [Vector((x, y, 0)) for x, y in o]
    mid = [Vector((x, y, zt(y) - .007)) for x, y in o]
    top = [Vector((x * .975, y * .93, zt(y * .93))) for x, y in o]                  # chamfered rim
    s.loft([lo, mid, top], 'slab', caps=(False, True), dens=.6)
    k = R.part('keys', '#86827a')
    def row(name, x0, x1, y0, y1):
        z0, z1 = zt(y0) - .002, zt(y1) - .002; i = .0022
        b = [Vector((x0, y1, z1)), Vector((x0, y0, z0)), Vector((x1, y0, z0)), Vector((x1, y1, z1))]
        t = [Vector((x0 + i, y1 - i, z1 + .011)), Vector((x0 + i, y0 + i, z0 + .011)), Vector((x1 - i, y0 + i, z0 + .011)), Vector((x1 - i, y1 - i, z1 + .011))]
        k.loft([b, t], name, caps=(False, True), dens=4)
    for j, (y0, y1) in enumerate(MAIN): row('m%d' % j, -.215, .062, y0, y1); row('n%d' % j, .146, .217, y0, y1)
    row('fn', -.215, .062, *FN); row('nvu', .077, .132, -.001, .038); row('nvd', .077, .132, -.064, -.025)
    m = R.part('moss', '#4e6020')
    for n, (x, y, rx, ry) in enumerate(((-.212, -.074, .03, .012), (-.226, .02, .01, .03), (.19, .075, .035, .011), (.03, -.077, .02, .008), (.226, -.04, .009, .022), (-.08, .078, .045, .009), (.1, .079, .025, .008))):
        lump(m, (x, y, zt(y) - .001), rx, ry, .006, 'pad', 40 + n)


def paint(T):
    r = T.np.random.RandomState(2)
    sl = T('stone', 'slab')
    for _ in range(sl.a.size // 25):                                            # pitted stone
        y, x = r.randint(0, sl.h), r.randint(0, sl.w); sl.a[y, x] *= r.choice([.8, 1.1])
    T('stone', 'slab_c').frame(0, 0, 1, 1, m=.8, hi=1.08)
    for _ in range(4): sl.line(r.uniform(0, 1), 0, r.uniform(0, 1), 1, .8)          # cracks
    for j, n in ((0, 7), (1, 12), (2, 13), (3, 13), (4, 14)): T('keys', 'm%d_c' % j).grid(n, 1, m=.42, hi=1.12)
    T('keys', 'fn_c').grid(13, 1, m=.42, hi=1.12)
    for j in range(5): T('keys', 'n%d_c' % j).grid(4, 1, m=.42, hi=1.12)
    T('keys', 'nvu_c').grid(3, 2, m=.42, hi=1.12); T('keys', 'nvd_c').grid(3, 2, m=.42, hi=1.12)
    T('moss', 'pad').mat('fur', seed=8); T('moss', 'pad_c').mat('fur', seed=9, level=1.08)


prop('forest_stone_keyboard', build, paint, tex=(256, 128), budget=(120, 320),
     describe='keyboard carved from stone, thick chipped slab with a bevelled rim sloping up to the back, raised key rows: function row, main keys, navigation blocks, number pad, moss pads on the rim',
     tags=['keyboard', 'keys', 'stone', 'rustic', 'forest', 'mossy', 'computer', 'desk', 'peripheral'], mount='surface')
made_for('forest_stone_keyboard')
