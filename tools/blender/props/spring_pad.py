# Spring pad: a round metal base plate, a fat coil spring of stacked zig-zag rings, and a round bounce cap on top with
# an arrow mark pointing up.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('spring_pad', 'level_piece', tex=(64, 64), budget=(90, 220))
b = P.part('base', Sheet(grad=.2, noise=.05).outline(.05, .05, .95, .95, -.2, 1), '#5a5e66', island=(30, 20))
lathe(b, [(0, .55), (.08, .55), (.12, .48)], n=8, cap1=FULL)
c = P.part('coil', 'metal', '#c8ccd0', island=(30, 40), streak=.2)
for k in range(3):   # each turn of the spring: a ring leaning one way then the other
    z = .15 + k * .12; tilt = .03 if k % 2 else -.03
    ring = [q + Vector((0, 0, tilt * q.x / .34)) for q in hring((0, 0, z), .34, n=7)]
    tube(c, [(q, .03) for q in ring + ring[:1]], n=3)
t = P.part('cap', Sheet(grad=.2, noise=.05).poly([(.5, .85), (.75, .55), (.6, .55), (.6, .2), (.4, .2), (.4, .55), (.25, .55)], .3).outline(.03, .03, .97, .97, -.3, 2), '#e02a2a', island=(30, 30))
lathe(t, [(.5, .4), (.58, .46), (.62, .44)], n=8, cap1=FULL)
P.finish(describe='spring pad, round metal base plate, fat coil spring and a round bounce cap on top with an arrow mark',
         tags=['spring', 'jump pad', 'bounce pad', 'trampoline', 'platformer', 'launcher'], solid=[1.1, .62, 1.1],
         made_for='platformer levels: launches the player upwards')
