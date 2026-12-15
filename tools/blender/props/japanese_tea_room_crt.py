# CRT monitor in a wooden housing (front = -Y): a case tapering to a lower, narrower back with the top sloping down,
# a thick wooden bezel round a bulging screen, a recessed lattice vent (dark slot, wooden bars) on each side, four
# block feet.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

FY, BYY = -.21, .21
FRONT = [(-.22, .04), (.22, .04), (.22, .45), (-.22, .45)]
BACK = [(-.16, .04), (.16, .04), (.16, .30), (-.16, .30)]


def side_pt(s, y, z, out):
    """A point on the side face (s = -1 left, 1 right) at depth y and height z, pushed `out` metres off it."""
    f = (y - FY) / (BYY - FY); x = s * (.22 - .06 * f)
    return (x + s * out, y, z)


def build(R):
    w = R.part('wood', '#7a4222')
    w.loft([contour((0, FY, 0), FRONT, 'y'), contour((0, BYY, 0), BACK, 'y')], 'case', caps=('bezel', 'back'))
    for x in (-.17, .13):
        for y0 in (-.20, .12):
            w.box((x, y0, 0), (x + .04, y0 + .07, .04), 'foot', faces='lfrb')
    v = R.part('vent', '#2a1a10')
    for s in (-1, 1):
        y0, y1, z0, z1 = -.14, .12, .10, .30
        q = [side_pt(s, y0, z0, .006), side_pt(s, y1, z0, .006), side_pt(s, y1, z1, .006), side_pt(s, y0, z1, .006)]
        v.poly(q, 'slot', out=(s, 0, 0))
        for k in range(1, 4):                                    # three upright bars
            y = y0 + (y1 - y0) * k / 4
            w.poly([side_pt(s, y - .011, z0, .014), side_pt(s, y + .011, z0, .014), side_pt(s, y + .011, z1, .014), side_pt(s, y - .011, z1, .014)], 'bar', out=(s, 0, 0))
        for k in range(1, 4):                                    # three cross bars, a little further out
            z = z0 + (z1 - z0) * k / 4
            w.poly([side_pt(s, y0, z - .01, .02), side_pt(s, y1, z - .01, .02), side_pt(s, y1, z + .01, .02), side_pt(s, y0, z + .01, .02)], 'bar', out=(s, 0, 0))
    g = R.part('glow_screen', '#7a8ac8', mat='glass')
    q = [(-.165, FY - .004, .11), (.165, FY - .004, .11), (.165, FY - .004, .39), (-.165, FY - .004, .39)]; c = (0, FY - .018, .25)
    uv = [(0, 0), (1, 0), (1, 1), (0, 1)]
    for i in range(4): g.poly([q[i], q[(i + 1) % 4], c], 'screen', uvs=[uv[i], uv[(i + 1) % 4], (.5, .5)], out=(0, -1, 0))


def paint(T):
    b = T('wood', 'bezel'); b.frame(.1, .13, .9, .82, m=.55, hi=None, fill=.8)     # dark rim round the tube
    T('wood', 'case').grad(1.05, .9)
    v = T('vent', 'slot'); v.grad(1.0, .8)
    s = T('glow_screen', 'screen'); s.stripes(max(2, s.h // 2), .9)


prop('japanese_tea_room_crt', build, paint, tex=(128, 64), budget=(60, 200),
     describe='CRT monitor in a wooden housing, tall front tapering to a lower narrower back, thick wooden bezel, bulging screen, lattice vent of wooden bars on each side, four block feet',
     tags=['monitor', 'crt', 'screen', 'computer', 'wooden', 'japanese', 'retro', 'desk'], mount='surface')
made_for('japanese_tea_room_crt', 'japanese tea room streaming room')
