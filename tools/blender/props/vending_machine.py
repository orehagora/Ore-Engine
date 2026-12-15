# Vending machine: a tall box cabinet on four short feet, a glowing window of blank product slots set back behind a frame,
# a keypad and coin panel standing proud of the front, a dark delivery slot recess with a lip at the bottom; no brand marks.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('vending_machine', 'prop', tex=(64, 64), budget=(60, 170))
F = -.4
b = P.part('cabinet', 'sheet', '#c83a3a', island=(40, 50), grad=.3)
pbox(b, (-.45, F, .06), (.45, .4, 1.9), skip='f')
for x0, x1, z0, z1 in ((-.45, -.4, .06, 1.9), (.15, .45, .06, 1.9), (-.4, .15, 1.8, 1.9), (-.4, .15, .45, .55), (-.4, .15, .06, .12)):   # front frame round the window and slot
    pbox(b, (x0, F - .02, z0), (x1, F + .02, z1), skip='t' if z1 < 1.85 else '')
g = P.part('glow_front', Sheet(grad=.2, noise=.04).rect(0, 0, 1, 1, -.35).grid(.05, .05, .95, .95, 5, 5, .3, .75, .7), '#e8f0ff', island=(30, 40), edge=0)
quad(g, [(-.4, F + .04, .55), (.15, F + .04, .55), (.15, F + .04, 1.8), (-.4, F + .04, 1.8)])
k = P.part('keypad', Sheet(grad=.2, noise=.04).rect(0, 0, 1, 1, -.3).grid(.15, .45, .85, .85, 3, 4, .3, .7, .7).rect(.35, .2, .65, .28, -.6), '#3a3c40', island=(14, 24))
pbox(k, (.2, F - .07, .9), (.4, F - .02, 1.5))
s = P.part('slot', Sheet(grad=-.3, noise=.05), '#1a1a1e', island=(14, 8), edge=0)
quad(s, [(-.4, F + .06, .12), (.15, F + .06, .12), (.15, F + .06, .45), (-.4, F + .06, .45)])
beam(k, (-.4, F - .03, .2), (.15, F - .03, .2), .05, .08, caps=(False, False))   # flap lip
ft = P.part('feet', 'metal', '#2a2c30', island=(10, 10))
for x in (-.38, .38):
    for y in (-.33, .33): pbox(ft, (x - .04, y - .04, 0), (x + .04, y + .04, .06))
P.finish(describe='vending machine, tall box cabinet on short feet, glowing window of blank product slots set back in a frame, keypad and coin panel standing proud, dark delivery slot with a lip',
         tags=['vending machine', 'machine', 'snacks', 'drinks', 'school', 'station', 'city', 'office', 'horror'], solid=[.9, 1.9, .8], made_for='schools, stations, offices and city streets')
