# Gamepad lying flat: a wide body with two rounded grips swept back and down, a raised top with a plus-shaped d-pad on
# the left, four round face buttons in a diamond on the right, two thumbsticks between them, two small middle buttons
# and two shoulder buttons on the back edge. Judged from the top render.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('gamepad', 'prop', tex=(64, 64), budget=(90, 170))
# outline seen from above, x across, y back (+) / front (-): the grips are the lobes towards the player (-Y)
O = [(-.06, .045), (.06, .045), (.1, .04), (.125, .01), (.13, -.03), (.115, -.065), (.085, -.075), (.06, -.05), (.035, -.03), (-.035, -.03),
     (-.06, -.05), (-.085, -.075), (-.115, -.065), (-.13, -.03), (-.125, .01), (-.1, .04)]
B = (-.135, -.08, .135, .05)
TOP = Sheet(B, grad=0, noise=.05, round_=0)
TOP.ell(-.115, -.045, -.045, .025, -.1).ell(.045, -.045, .115, .025, -.1)                                     # dished pads under the buttons
TOP.rect(-.012, .0, -.004, .006, -.3).rect(.004, .0, .012, .006, -.3)                                         # start / select
b = P.part('plastic', Sheet(grad=.3, noise=.06), '#3a3a44', island=(50, 44))
TR, SD = (0, .35, 1, 1), (0, 0, 1, .35)
P.paint['plastic'][0][0] = list(SD); P.area('plastic', TR, TOP)
ring = lambda z, k, dz=0.0: [Vector((x * k, y * k + dz, z)) for x, y in O]
r0, r1, r2 = ring(0, .9), ring(.022, 1.0), ring(.034, .9, .002)
skin(b, [r0, r1, r2], SD)
proj(b, r2, TR, B, (0, 1))
dk = P.part('stick', Sheet(grad=.3, noise=.06).ell(.2, .2, .8, .8, -.2), '#1c1c20', island=(14, 10))
for x in (-.03, .03): lathe(dk, [(.034, .014, .014, (x, -.02)), (.052, .019, .019, (x, -.02))], n=5, cap1=FULL)
dp = [(-.09, -.002), (-.09, -.018), (-.074, -.018), (-.074, -.034), (-.058, -.034), (-.058, -.018), (-.042, -.018), (-.042, -.002), (-.058, -.002), (-.058, .014), (-.074, .014), (-.074, -.002)]
flat(dk, [(x, y, .04) for x, y in dp], (0, 0, 1, 1))
bt = P.part('buttons', Sheet(grad=.4, noise=.04).ell(.25, .5, .55, .85, .3), '#d03030', island=(10, 10))
for x, y in ((.08, .012), (.08, -.032), (.058, -.01), (.102, -.01)): disc(bt, (x, y, .038), .011, (0, 0, 1), n=6)
for sg in (-1, 1): pbox(b, (sg * .09 - .028, .036, .012), (sg * .09 + .028, .052, .03), sides=SD, top=SD)   # shoulder buttons
P.finish(describe='gamepad lying flat, wide body with two rounded grips, plus-shaped d-pad, four round face buttons in a diamond, two thumbsticks, two middle buttons, two shoulder buttons',
         tags=['gamepad', 'controller', 'joypad', 'game controller', 'console', 'gaming', 'streamer', 'desk', 'surface'], solid=None, made_for='streamer room template')
