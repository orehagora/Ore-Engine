# Forest plank desk: a top of five thick planks running left to right with dark gaps and staggered rough ends,
# two cleats under the top, four rough log legs and a low back stretcher. Top surface at 0.74 m (keyboard height).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

W, D, H, T = 1.50, .72, .74, .045
N = 5


def build(R):
    w = R.part('wood', '#5e3d22')
    rnd = random.Random(7); pw = (D - (N - 1) * .008) / N
    for i in range(N):
        y = -D / 2 + pw / 2 + i * (pw + .008); h = pw / 2; dz = rnd.uniform(-.003, 0)
        sec = [(-h, -T), (h, -T), (h, -.008 + dz), (h - .01, dz), (-h + .012, dz), (-h, -.009 + dz)]   # rounded worn top edges
        x0, x1 = -W / 2 + rnd.uniform(0, .03), W / 2 - rnd.uniform(0, .03)
        rings = [[q + Vector((0, rnd.uniform(-.002, .002), 0)) for q in contour((x, y, H), sec, 'x')] for x in (x0, x1)]
        w.loft(rings, 'plank', caps=('end', 'end'), dens=1.5)
    for s in (-1, 1):
        beam(w, (s * .6, -D / 2 + .05, H - T - .02), (s * .6, D / 2 - .05, H - T - .02), .06, .04, 'cleat', 3 + s, stations=2, corners=4)
        for t in (-1, 1):
            r = random.Random(20 + s * 3 + t); c0 = Vector((s * .63, t * (D / 2 - .09), 0))
            ring = lambda z, k: [c0 + Vector((math.cos(2 * math.pi * j / 6 + .3) * .045 * k * r.uniform(.85, 1.1), math.sin(2 * math.pi * j / 6 + .3) * .045 * k * r.uniform(.85, 1.1), z)) for j in range(6)]
            w.loft([ring(0, 1.08), ring(H - T - .04, .95)], 'leg', caps=(False, True))
    beam(w, (-.63, D / 2 - .09, .16), (.63, D / 2 - .09, .16), .045, .05, 'stretch', 9, stations=2, caps=(False, False), corners=4)


def paint(T):
    p = T('wood', 'plank'); r = T.np.random.RandomState(3)
    p.col(0).mul(.72); p.col(1).mul(.8); p.col(5).mul(.85)          # sides and under darker than the top
    top = p.col(3)
    for k in range(5): top.dot(r.uniform(.2, .8), r.uniform(.05, .95), 1.4, .72, hi=None)     # knots
    for k in range(5): top.vline(r.uniform(.1, .9), .86, y0=r.uniform(0, .4), y1=r.uniform(.6, 1))   # long grain streaks along the plank
    T('wood', 'end').mul(.75)
    for n in ('leg', 'cleat', 'stretch'):
        q = T('wood', n)
        for x in (.15, .4, .62, .85): q.vline(x, .82)                                            # bark ridges
    T('wood', 'leg').mul(.85)


prop('forest_plank_desk', build, paint, tex=(128, 128), budget=(120, 300),
     describe='rustic plank desk, top of five thick planks with gaps and rough ends running across, cleats under the top, four rough log legs, low back stretcher',
     tags=['desk', 'table', 'plank', 'rustic', 'wooden', 'forest', 'treehouse', 'workstation', 'streamer', 'furniture'])
made_for('forest_plank_desk')
