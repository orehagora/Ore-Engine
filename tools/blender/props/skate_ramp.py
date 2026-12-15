# Skate ramp (quarter pipe): a curved plywood ramp rising from the ground to vertical, a steel coping rail on its lip,
# a flat deck behind with a guard rail, boarded side panels and a frame of posts under the deck.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('skate_ramp', 'level_piece', tex=(64, 64), budget=(90, 220))
HX, R, YD = 1.6, 1.5, 1.0       # half width, curve radius, deck depth
C = (-.5, R)                     # curve centre (y, z): the ramp runs from y = -.5 on the ground to y = 1.0 at the lip
arc = [(C[0] + R * math.sin(a), C[1] - R * math.cos(a)) for a in (math.pi / 2 * k / 6 for k in range(7))]
s = P.part('surface', Sheet(grad=.2, noise=.06).grid(0, 0, 1, 1, 1, 6, .05, 1, .92).line(.5, 0, .5, 1, -.15, 1), '#c8a878', island=(50, 50))
skin(s, [[Vector((-HX, -1.2, 0))] + [Vector((-HX, y, z)) for y, z in arc], [Vector((HX, -1.2, 0))] + [Vector((HX, y, z)) for y, z in arc]], closed=False)
d = P.part('deck', 'planks', '#b89868', island=(40, 30), n=6, dir='h', nails=True)
quad(d, [(-HX, 1.0, R), (HX, 1.0, R), (HX, 1.0 + YD, R), (-HX, 1.0 + YD, R)])
sd = P.part('side', 'planks', '#7a8a9a', island=(40, 40), n=5, nails=False)
for x, sg in ((-HX, -1), (HX, 1)):
    corner = (1.0 + YD, 0)
    for (y0, z0), (y1, z1) in zip(arc, arc[1:]):
        pts = [(x, corner[0], 0), (x, y0, z0), (x, y1, z1)]
        proj(sd, pts if sg > 0 else pts[::-1], FULL, (-1.2, 0, 2.0, R), (1, 2))
    pts = [(x, 1.0, R), (x, 1.0 + YD, R), (x, 1.0 + YD, 0)]; proj(sd, pts if sg > 0 else pts[::-1], FULL, (-1.2, 0, 2.0, R), (1, 2))
proj(sd, [(-HX, 1.0 + YD, 0), (HX, 1.0 + YD, 0), (HX, 1.0 + YD, R), (-HX, 1.0 + YD, R)], FULL, (-HX, 0, HX, R), (0, 2))
m = P.part('metal', 'metal', '#9a9ea2', island=(20, 40), streak=.2)
tube(m, [((-HX, 1.0, R), .04), ((HX, 1.0, R), .04)], n=5, up=(0, 1, 0))
for x in (-HX + .05, HX - .05):
    tube(m, [((x, 1.0 + YD - .05, R), .025), ((x, 1.0 + YD - .05, R + .9), .025)], n=4)
tube(m, [((-HX, 1.0 + YD - .05, R + .9), .025), ((HX, 1.0 + YD - .05, R + .9), .025)], n=4, up=(0, 1, 0))
P.finish(describe='skate ramp quarter pipe, curved plywood ramp rising from the ground to vertical, steel coping rail on the lip, flat deck behind with a guard rail, boarded side panels',
         tags=['skate ramp', 'quarter pipe', 'ramp', 'skatepark', 'skateboard', 'sports', 'bmx', 'tricks', 'jump'], solid=None,
         made_for='skateparks and extreme sports levels; set two face to face for a half pipe')
