# Locker row, tiling 1.5 m along X: a plinth, three tall steel lockers with recessed doors set behind upright stiles (a
# gap between doors), vent slots painted on the doors, handle nubs, a top rail and a sloped top, a back against the wall.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('locker_row', 'level_piece', tex=(64, 64), budget=(60, 170))
L, Y0, Y1 = .75, -.25, .25
b = P.part('carcass', 'sheet', '#3a6a9a', island=(40, 40), grad=.3)
pbox(b, (-L, Y0 + .04, 0), (L, Y1, .1), skip='lr')                        # plinth, set back a little
for x in (-L + .02, -.25, .25, L - .02): beam(b, (x, Y0, .1), (x, Y0, 1.9), .04, .05, caps=(False, False))   # stiles
beam(b, (-L, Y0, 1.92), (L, Y0, 1.92), .05, .05, caps=(False, False))     # top rail
quad(b, [(-L, Y0 - .025, 1.945), (L, Y0 - .025, 1.945), (L, Y1, 2.05), (-L, Y1, 2.05)])                       # sloped top
quad(b, [(L, Y1, 0), (-L, Y1, 0), (-L, Y1, 2.05), (L, Y1, 2.05)])
d = P.part('door', Sheet(grad=.3, noise=.05).grid(.15, .82, .85, .92, 1, 4, -.4, .9, .4).grid(.15, .12, .85, .22, 1, 4, -.4, .9, .4).rect(.35, .95, .65, .98, .3), '#4a7aaa', island=(20, 40))
for x0, x1 in ((-L + .04, -.27), (-.23, .23), (.27, L - .04)): quad(d, [(x0, Y0 + .015, .1), (x1, Y0 + .015, .1), (x1, Y0 + .015, 1.9), (x0, Y0 + .015, 1.9)])
h = P.part('handle', 'metal', '#c8ccd0', island=(10, 10), streak=.1)
for x in (-.32, .18, .68): pbox(h, (x - .015, Y0 - .02, .95), (x + .015, Y0 + .015, 1.12))
P.finish(describe='locker row, plinth and three tall steel lockers with recessed vented doors between upright stiles, handle nubs, top rail and sloped top',
         tags=['locker', 'lockers', 'school', 'gym', 'changing room', 'corridor', 'horror school', 'hiding spot', 'tiling'], solid=None, tile=1.5,
         made_for='school corridors and changing rooms: set against a wall, repeat along X')
