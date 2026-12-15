# Ice slab desk for the "ice cave" room: one thick slab of ice with a chipped, irregular outline and a bevelled
# underside, resting on two squat ice blocks. Top at 0.74 m (keyboard height), 2.2 m wide.
#   blender -b --factory-startup --python tools\blender\props\ice_cave_desk.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _ice_cave_common import *

H, T = .74, .11


def build(R):
    from mathutils import Vector
    ice = R.part('ice', '#8cc0e0'); blk = R.part('ice_block', '#5f94bc')
    rnd = random.Random(8)
    # outline: a rounded slab, front (+z) edge chipped into facets
    outline = [(-1.1, -.3), (-1.13, .04), (-1.02, .3), (-.78, .37), (-.6, .32), (-.15, .36), (.05, .31), (.3, .37), (.62, .32), (.85, .36), (1.08, .27), (1.13, 0), (1.07, -.28), (.86, -.36), (.55, -.3), (.2, -.36), (-.15, -.31), (-.5, -.37), (-.82, -.32)]   # chipped both long edges
    r = random.Random(2)
    top = [Vector(O(x, H + r.uniform(-.006, .004), z)) for x, z in outline]
    mid = [Vector(O(x * .99, H - .05 + r.uniform(-.012, .012), z * .99 + (.012 if z > 0 else 0))) for x, z in outline]   # chipped lip
    under = [Vector(O(x * .95, H - T, z * .9)) for x, z in outline]
    facets(ice, mid, top, 'edge', rnd)
    facets(ice, under, mid, 'edge', rnd)
    ice.poly(top, 'top', out=(0, 0, 1))
    ice.poly(under, 'under', out=(0, 0, -1))
    # two squat blocks under the slab
    for s in (-1, 1):
        rs = random.Random(10 + s)
        ring = lambda y, k: [Vector(O(s * .72 + x * k + rs.uniform(-.015, .015), y, z * k + rs.uniform(-.015, .015))) for x, z in ((-.17, -.22), (-.17, .22), (.17, .22), (.17, -.22))]
        a, b = ring(0, 1.08), ring(H - T - .005, .95)
        facets(blk, a, b, 'block', rnd)


def paint(T):
    paint_ice(T, 'ice', 1.0)
    c = T('ice', 'top'); c.a[...] = RC._noise(c.w, c.h, max(2, c.w // 8), max(2, c.h // 4), 21, .05) * 1.06
    r = T.np.random.RandomState(6)
    for _ in range(7): x0, y0 = r.rand(), r.rand(); c.line(x0, y0, x0 + r.uniform(-.25, .25), y0 + r.uniform(-.4, .4), 1.1)
    T('ice', 'under').mul(.7)
    paint_ice(T, 'ice_block', .9, seed=5)


prop('ice_cave_desk', build, paint, tex=(128, 128), budget=(40, 200),
     describe='desk made of one thick ice slab with a chipped irregular outline and bevelled underside, resting on two squat ice blocks',
     tags=['desk', 'table', 'ice', 'slab', 'frozen', 'cave', 'workstation', 'streamer'], mount='floor')
made_for('ice_cave_desk')
