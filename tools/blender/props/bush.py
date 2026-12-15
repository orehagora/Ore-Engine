# Bush: three leafy lobes of different height grown into one clump, flat on the ground, a ragged edge of single
# leaves sticking out of the outline and a few berries sitting on the leaves.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('bush', 'level_piece', tex=(64, 64), budget=(90, 170))
l = P.part('leaf', 'leaf', '#3a8a36', island=(60, 44), clumps=10)
rnd = random.Random(11)
L = (((0, .05, .2), (.52, .46, .58)), ((-.5, .1, .15), (.38, .36, .4)), ((.5, -.04, .14), (.38, .34, .36)))
for c, r in L: ball(l, c, *r, n=7, rows=3, a0=-20, mul=lambda j: [1 + rnd.uniform(-.12, .12) for _ in range(7)], phase=rnd.uniform(0, 1))
# single leaves standing out of the outline, so the edge reads ragged and leafy instead of a smooth lump
for k in range(12):
    c, r = L[k % 3]; a = 2 * math.pi * k / 12 + rnd.uniform(-.3, .3); e = rnd.uniform(.25, .7)
    nrm = Vector((math.sin(a) * math.cos(e), -math.cos(a) * math.cos(e), math.sin(e)))
    base = Vector(c) + Vector((nrm.x * r[0], nrm.y * r[1], nrm.z * r[2])) * .85
    blade(l, base, base + nrm * .3 + Vector((0, 0, .06)), .2, sub(FULL, .1, .6, .4, .95), facing=(0, 0, 1))
be = P.part('berry', Sheet(grad=.4, noise=.04).ell(.2, .5, .55, .85, .3), '#d8303a', island=(8, 8), edge=0)
for k in range(7):
    c, r = L[k % 3]; a = rnd.uniform(-1.4, 1.4); e = rnd.uniform(.2, .8); n = Vector((math.sin(a) * math.cos(e), -math.cos(a) * math.cos(e), math.sin(e)))
    disc(be, Vector(c) + Vector((n.x * r[0], n.y * r[1], n.z * r[2])) * .99, .05, Vector((n.x / r[0], n.y / r[1], n.z / r[2])), n=4)
P.finish(describe='bush, three leafy lobes of different height grown into one low clump, flat on the ground, ragged edge of single leaves, scattered berries',
         tags=['bush', 'shrub', 'berry bush', 'plant', 'forest', 'garden', 'park', 'nature', 'cover'], solid=[1.4, .7, 1.0], made_for='any outdoor level: hedgerow, forest floor, garden')
