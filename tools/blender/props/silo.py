# Farm silo: tall ribbed metal drum on a low concrete footing ring, three raised hoops, a dome roof with a vent cap,
# a caged ladder strip up one side, a loading chute at the foot.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('silo', 'level_piece', tex=(128, 128), budget=(150, 320))
R, Z, n = 1.6, 8.0, 12
m = P.part('drum', Sheet(grad=.35, noise=.06, round_=.0).grid(0, 0, 1, 1, 24, 1, -.14, .4, 1), '#b8bcc0', island=(110, 70))
lathe(m, [(.3, R), (Z, R)], n=n)
h = P.part('hoop', 'metal', '#8a8e92', island=(60, 12), streak=.1)
for z in (3.0, 6.0): lathe(h, [(z - .06, R + .04), (z + .06, R + .04)], n=n)
d = P.part('dome', Sheet(grad=.0, noise=.06).grid(0, 0, 1, 1, 12, 1, -.12, .2, 1), '#c02a22', island=(70, 40))
ball(d, (0, 0, Z), R + .08, rz=1.5, n=n, rows=3, a0=0, a1=78)
top = hring((0, 0, Z + 1.5 * math.sin(math.radians(78))), (R + .08) * math.cos(math.radians(78)), n=n)
lathe(d, [(top[0].z, (R + .08) * math.cos(math.radians(78))), (top[0].z + .25, .3), (top[0].z + .45, 0)], n=6)
f = P.part('footing', 'blocks', '#9a9890', island=(60, 10), rows=1, cols=8)
lathe(f, [(0, R + .25), (.32, R + .1)], n=n)
lad = P.part('ladder', Sheet(grad=.1, noise=.04).rect(0, 0, 1, 1, -.4).grid(0, 0, 1, 1, 1, 30, .25, .8, .25).rect(0, 0, .1, 1, .2).rect(.9, 0, 1, 1, .2), '#3a3c40', island=(10, 80), edge=0)
quad(lad, [(-.25, -R - .12, .6), (.25, -R - .12, .6), (.25, -R - .12, Z + .3), (-.25, -R - .12, Z + .3)])
c = P.part('cage', 'metal', '#3a3c40', island=(24, 30), streak=.1)
for sx in (-1, 1): beam(c, (sx * .32, -R - .1, 2.6), (sx * .32, -R - .62, 2.6), .04, .04); beam(c, (sx * .32, -R - .62, 2.6), (sx * .32, -R - .62, Z + .3), .04, .04)
for z in (2.6, 4.4, 6.2, Z + .2): beam(c, (-.32, -R - .62, z), (.32, -R - .62, z), .04, .04, caps=(False, False))
ch = P.part('chute', 'metal', '#8a8e92', island=(30, 24), streak=.2)
tube(ch, [((R * .7, -R * .7, 1.6), .22), ((R + .5, -R - .5, .9), .22), ((R + .8, -R - .8, .5), .26)], n=6, cap1=FULL)
P.centre()
P.finish(describe='farm silo, tall ribbed metal drum on a concrete footing ring, three raised hoops, dome roof with a vent cap, caged ladder up one side, angled loading chute at the foot',
         tags=['silo', 'farm', 'grain', 'tower', 'storage', 'tank', 'countryside', 'cosy', 'industrial'], solid=[3.4, 9.7, 3.4],
         made_for='farmyards beside the barn; tall landmark on a farm level')
