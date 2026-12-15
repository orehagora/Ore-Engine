# Sci-fi sliding door frame, a tiling 4 m wall piece: a thick wall slab with an eight-sided doorway (chamfered top and
# bottom corners), a raised frame round it with a glowing strip, two heavy door leaves slid half open into the wall,
# hazard stripes on their edges.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('scifi_door_frame', 'level_piece', tex=(128, 64), budget=(90, 220))
HX, Z, T = 2.0, 3.6, .3
OP = [(-.9, 0), (.9, 0), (1.05, .15), (1.05, 2.3), (.75, 2.7), (-.75, 2.7), (-1.05, 2.3), (-1.05, .15)]   # the opening (x, z)
OUT = [(-HX, 0), (HX, 0), (HX, Z), (-HX, Z)]
w = P.part('wall', Sheet((-HX, 0, HX, Z), grad=.25, noise=.05).grid(-HX, 0, HX, Z, 4, 3, -.08, .92, .9).rect(-HX, 0, HX, .25, -.15), '#7a8290', island=(100, 60))
corner = [0, 1, 1, 2, 2, 3, 3, 0]   # which outer corner each opening point bridges to
for y, sg in ((-T / 2, 1), (T / 2, -1)):
    for i in range(8):
        a, b = OP[i], OP[(i + 1) % 8]; ca, cb = OUT[corner[i]], OUT[corner[(i + 1) % 8]]
        pts = [(a[0], y, a[1]), (b[0], y, b[1])] + ([(cb[0], y, cb[1])] if cb != ca else []) + [(ca[0], y, ca[1])]
        if i == 0: continue   # the floor edge of the opening
        proj(w, pts if sg > 0 else pts[::-1], FULL, (-HX, 0, HX, Z), (0, 2))
for y in (-T / 2, T / 2): pass
proj(w, [(-HX, -T / 2, Z), (HX, -T / 2, Z), (HX, T / 2, Z), (-HX, T / 2, Z)], FULL, (-HX, -T, HX, T), (0, 1))
fr = P.part('frame', 'metal', '#3a404a', island=(60, 30), streak=.1)
for i in range(1, 8):
    a, b = Vector((OP[i][0], 0, OP[i][1])), Vector((OP[(i + 1) % 8][0], 0, OP[(i + 1) % 8][1]))
    n = (b - a).cross(Vector((0, 1, 0))).normalized() * -1
    quad(fr, [a + Vector((0, -T / 2, 0)), b + Vector((0, -T / 2, 0)), b + Vector((0, T / 2, 0)), a + Vector((0, T / 2, 0))])
g = P.part('glow_strip', Sheet(grad=.3, noise=.03).grid(0, 0, 1, 1, 8, 1, .2, .6, .6), '#40c8ff', island=(30, 8), edge=0)
for i in range(1, 8):
    a, b = Vector((OP[i][0], -T / 2 - .02, OP[i][1])), Vector((OP[(i + 1) % 8][0], -T / 2 - .02, OP[(i + 1) % 8][1])); c = Vector((0, 0, 1.35))
    a2, b2 = a + (a - Vector((0, a.y, 1.35))).normalized() * .12, b + (b - Vector((0, b.y, 1.35))).normalized() * .12
    quad(g, [a, b, b2, a2])
d = P.part('door', Sheet(grad=.3, noise=.05).outline(.05, .03, .95, .97, -.25, 1).rect(.05, .45, .95, .5, -.2).c if False else
           Sheet(grad=.3, noise=.05).outline(.05, .03, .95, .97, -.25, 1).line(.1, .48, .9, .48, -.25, 1).rect(.82, 0, 1, 1, .0)
           .poly([(.82, 0), (1, .1), (1, .2), (.82, .1)], -.45).poly([(.82, .3), (1, .4), (1, .5), (.82, .4)], -.45).poly([(.82, .6), (1, .7), (1, .8), (.82, .7)], -.45), '#c0c4c8', island=(40, 50))
for sg in (-1, 1):
    x0, x1 = sg * .45, sg * 1.25
    pts = [(x1, 0, 0), (x0, 0, 0), (x0, 0, 2.62), (x1, 0, 2.62)] if sg > 0 else [(x1, 0, 0), (x0, 0, 0), (x0, 0, 2.62), (x1, 0, 2.62)]
    pbox(d, (min(x0, x1), -.06, 0), (max(x0, x1), .06, 2.62), skip='t')
P.finish(describe='sci-fi sliding door frame wall piece, thick wall slab with an eight-sided chamfered doorway, raised frame with a glowing strip round it, two heavy door leaves slid half open with hazard stripes on their edges',
         tags=['door', 'sliding door', 'doorway', 'sci-fi', 'spaceship', 'station', 'corridor', 'airlock', 'wall', 'tiling'], solid=None, tile=4.0,
         made_for='sci-fi corridors and bases, between corridor wall segments')
