# Landing pad: a wide eight-sided raised deck on short sloped sides, a big landing ring and cross marks painted on top,
# a ring of glowing edge lights, a short ramp down on one side, and two small beacon masts at opposite corners.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('landing_pad', 'level_piece', tex=(128, 64), budget=(90, 260))
R, Z = 4.0, .4
d = P.part('deck', Sheet(grad=0, noise=.06).ell(.12, .12, .88, .88, -.3).ell(.17, .17, .83, .83, .0).rect(.47, .25, .53, .75, -.3).rect(.25, .47, .75, .53, -.3)
           .grid(0, 0, 1, 1, 8, 8, -.04, .97, .97), '#8a9098', island=(100, 60))
top = hring((0, 0, Z), R, n=8, phase=.5)
d.face(top, [(.5 + q.x / (2 * R), .5 + q.y / (2 * R)) for q in top])
sd = P.part('side', Sheet(grad=.3, noise=.05).c if False else Sheet(grad=.3, noise=.05).check(0, 0, 1, 1, 24, 1, .18), '#c8a030', island=(60, 10))
lathe(sd, [(0, R + .4), (Z, R)], n=8, phase=.5)
g = P.part('glow_lights', Sheet(grad=.2, noise=.03).rect(0, 0, 1, 1, -.4).grid(0, 0, 1, 1, 16, 1, .4, .5, .7), '#60ff90', island=(60, 6), edge=0)
for i in range(8):
    a, b = top[i], top[(i + 1) % 8]; n = ((a + b) / 2).normalized() * 0
    quad(g, [a + Vector((0, 0, .01)), b + Vector((0, 0, .01)), b * .96 + Vector((0, 0, .01)), a * .96 + Vector((0, 0, .01))])
rp = P.part('ramp', 'metal', '#6a6e72', island=(30, 20), streak=.2)
slab(rp, [(-1.0, -R * .92, Z), (1.0, -R * .92, Z), (1.0, -R - 1.6, 0), (-1.0, -R - 1.6, 0)], (0, 0, -.06))
m = P.part('mast', 'metal', '#3a3c40', island=(14, 30), streak=.2)
bc = P.part('glow_beacon', Sheet(grad=.2), '#ff4020', island=(8, 8), edge=0)
for a in (math.pi / 4, 5 * math.pi / 4):
    x, y = math.cos(a) * (R - .4), math.sin(a) * (R - .4)
    tube(m, [((x, y, Z), .06), ((x, y, Z + 1.4), .04)], n=4)
    ball(bc, (x, y, Z + 1.5), .1, n=4, rows=2)
P.finish(describe='sci-fi landing pad, wide eight-sided raised deck with sloped striped sides, landing ring and cross marks on top, ring of glowing edge lights, ramp down one side, two beacon masts',
         tags=['landing pad', 'helipad', 'pad', 'spaceport', 'sci-fi', 'base', 'platform', 'ship', 'outpost'], solid=[8.8, .4, 8.8],
         made_for='sci-fi outposts and spaceports: where ships land; the player can walk on it')
