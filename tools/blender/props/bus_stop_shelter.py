# Bus stop shelter: four posts, shallow arched roof, glass back and half-depth glass sides, plank bench, a stop sign
# on a raised post at one end. Open side faces -Y (the road).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('bus_stop_shelter', tex=(64, 64), budget=(90, 170))
m = P.part('metal', 'metal', '#3a4a5a', island=(40, 20), streak=.2)
for x in (-1.5, 1.5):
    for y in (-.6, .6): beam(m, (x, y, 0), (x, y, 2.9 if (x > 0 and y < 0) else 2.36), .08, .08, caps=(False, True))
for x in (-.8, .8): box(m, (x - .04, .2, 0), (x + .04, .45, .42))                                          # bench legs
r = P.part('roof', Sheet(grad=.2).grid(0, 0, 1, 1, 1, 6, -.14, 1, .88), '#2a3440', island=(40, 30))
pr = [(-.85, 2.36), (-.3, 2.5), (.3, 2.5), (.85, 2.36)]
skin(r, [[(-1.65, y, z) for y, z in pr], [(1.65, y, z) for y, z in pr]], closed=False)
for y, z in (pr[0], pr[-1]): beam(r, (-1.65, y, z - .03), (1.65, y, z - .03), .06, .1)
g = P.part('glass', glass_sheet().line(.5, 0, .5, 1, -.25, 1), '#5a7a8a', island=(30, 20))
quad(g, [(-1.5, .6, .3), (1.5, .6, .3), (1.5, .6, 2.2), (-1.5, .6, 2.2)])
for sg in (-1, 1): quad(g, [(sg * 1.5, -.05, .3), (sg * 1.5, .6, .3), (sg * 1.5, .6, 2.2), (sg * 1.5, -.05, 2.2)])
w = P.part('bench', 'planks', '#7a5a36', island=(40, 12), n=3, dir='h'); box(w, (-1.1, .12, .42), (1.1, .5, .48), top=FULL, bottom=FULL)
s = P.part('sign', Sheet(grad=.2).outline(0, 0, 1, 1, -.3, 1).ell(.25, .38, .75, .9, .28).rect(.2, .1, .8, .26, -.25), '#2a60c0', island=(16, 16))
slab(s, [(1.24, -.66, 2.5), (1.76, -.66, 2.5), (1.76, -.66, 3.05), (1.24, -.66, 3.05)], (0, .04, 0))
P.finish(describe='bus stop shelter, four posts under a shallow arched roof, glass back and side panels, plank bench, square stop sign on a raised post',
         tags=['bus stop', 'shelter', 'city', 'street', 'sidewalk', 'bench', 'transit', 'waiting'], solid=[3.3, 2.5, 1.5],
         made_for='open world city sidewalks')
