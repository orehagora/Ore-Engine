# Pipe run segment, tiling 2 m along X: three pipes of different size along a wall on two bracket clamps, one pipe with a
# flange joint and a valve wheel, pipes running the full length with open ends.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('pipe_run', 'level_piece', tex=(64, 64), budget=(60, 200))
L = 1.0
p = P.part('pipe', 'metal', '#7a828c', island=(50, 30), streak=.3)
for y, z, r in ((-.15, .3, .12), (-.12, .6, .08), (-.1, .82, .06)): tube(p, [((-L, y, z), r), ((L, y, z), r)], n=6, up=(0, 1, 0))
b = P.part('bracket', 'metal', '#3a3c40', island=(20, 20), streak=.2)
for x in (-.6, .6): pbox(b, (x - .05, -.32, .12), (x + .05, 0, .95), skip='t')
fl = P.part('flange', 'metal', '#5a5e62', island=(20, 14), streak=.2)
skin(fl, [[Vector((-.04, -.15 + .17 * math.sin(a), .3 + .17 * math.cos(a))) for a in (2 * math.pi * k / 6 for k in range(6))], [Vector((.04, -.15 + .17 * math.sin(a), .3 + .17 * math.cos(a))) for a in (2 * math.pi * k / 6 for k in range(6))]], cap0=FULL, cap1=FULL)
v = P.part('valve', 'metal', '#c02a22', island=(16, 16), streak=.1)
tube(v, [((.3, -.2, .6), .02), ((.3, -.36, .6), .02)], n=3)
rg = [Vector((.3 + .12 * math.cos(a), -.37, .6 + .12 * math.sin(a))) for a in (2 * math.pi * k / 7 for k in range(7))]
tube(v, [(q, .015) for q in rg + rg[:1]], n=3)
P.finish(describe='pipe run segment, three pipes of different size along a wall on bracket clamps, a flange joint and a red valve wheel',
         tags=['pipes', 'pipe', 'industrial', 'sci-fi', 'factory', 'boiler room', 'wall', 'valve', 'tiling'], solid=None, tile=2.0, made_for='sci-fi and industrial corridors: repeat along X against a wall')
