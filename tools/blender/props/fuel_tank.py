# Fuel tank: a big upright capsule tank with domed ends on four splayed legs, a ladder strip, banded hoops and a pipe
# valve at the foot.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('fuel_tank', 'level_piece', tex=(64, 64), budget=(90, 220))
t = P.part('tank', Sheet(grad=.3, noise=.05).rect(0, .44, 1, .56, -.25), '#d8d8d0', island=(50, 50))
ball(t, (0, 0, 1.2), 1.0, rz=.5, n=10, rows=2, a0=-90, a1=0)
lathe(t, [(1.2, 1.0), (3.0, 1.0)], n=10)
ball(t, (0, 0, 3.0), 1.0, rz=.5, n=10, rows=2, a0=0, a1=90)
l = P.part('legs', 'metal', '#5a5e62', island=(20, 30), streak=.2)
for k in range(4):
    a = 2 * math.pi * (k + .5) / 4; d = Vector((math.cos(a), math.sin(a), 0)); beam(l, d * 1.3, d * .85 + Vector((0, 0, 1.4)), .1, .1)
h = P.part('hoops', 'metal', '#c02a22', island=(40, 8), streak=.1)
for z in (1.6, 2.6): lathe(h, [(z - .06, 1.03), (z + .06, 1.03)], n=10)
P.finish(describe='fuel tank, big upright capsule tank with domed ends on four splayed legs, two red hoops',
         tags=['fuel tank', 'tank', 'gas', 'silo', 'sci-fi', 'industrial', 'refinery', 'explosive', 'space port'], solid=[2.6, 3.5, 2.6], made_for='space ports, refineries and industrial yards')
