# Shield: an upright heater shield, flat top and curved sides meeting in a point, the face bowed outwards, a raised
# metal rim all round and a raised cross on the face, a plain back.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('shield_pickup', 'pickup', tex=(64, 64), budget=(90, 170))
W, H, BOW, T = .25, .62, .035, .03
# outline from the top-left corner round by the right side to the point and back up the left
side = [(1.0, 1.0), (1.0, .8), (.97, .6), (.86, .4), (.66, .22), (.36, .08), (0, 0)]
O = [(-W, H)] + [(W * x, H * z) for x, z in side] + [(-W * x, H * z) for x, z in reversed(side[1:-1])] + [(-W, H * .8)]
O = O[:1] + O[1:]
def pt(x, z, k=1.0, y0=0.0): return Vector((x * k, y0 - BOW * (1 - (x / W) ** 2) * (1 - abs(z / H - .55)) * 1.2, H * .55 + (z - H * .55) * k))
B = (-W, 0, W, H)
f = P.part('face', Sheet(B, grad=.3, noise=.12).rect(-W, 0, W, H, 0), '#2a4c9a', island=(44, 50))
inner = [pt(x, z, .86) for x, z in O]; outer = [pt(x, z) for x, z in O]; ctr = pt(0, H * .55)
for i in range(len(O)):
    proj(f, [ctr, inner[i], inner[(i + 1) % len(O)]], FULL, B, (0, 2))
back = [Vector((q.x, T, q.z)) for q in outer]; proj(f, back, FULL, B, (0, 2))
r = P.part('rim', 'metal', '#c8ccd2', island=(40, 16), streak=.2, rivets=6)
skin(r, [inner, [q + Vector((0, -.012, 0)) for q in outer], [Vector((q.x, T, q.z)) for q in outer]], FULL)
e = P.part('emblem', Sheet(grad=.3, noise=.06), '#e8c040', island=(20, 20))
cy = ctr.y - .01; cz = H * .55
beam(e, (0, cy, cz - .2), (0, cy, cz + .2), .06, .02, up=(0, -1, 0))
beam(e, (-.15, cy, cz + .07), (.15, cy, cz + .07), .02, .06)
ball(e, (0, cy - .012, cz + .07), .03, .02, .03, n=5, rows=2, a0=0)   # a boss where the arms cross
P.finish(describe='heater shield standing upright, flat top and curved sides meeting in a point, bowed face with a raised metal rim and a raised cross, plain back',
         tags=['shield', 'heater shield', 'armour', 'defence', 'knight', 'medieval', 'fantasy', 'collectible'], solid=None, made_for='any game: a defence pickup', rig='rigid_parts', offcentre=True)   # the face bows forward
