# Mannequin torso: a headless, armless dress-form torso with a sculpted chest and waist on a turned wooden stem and a
# three-legged foot.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('mannequin_torso', 'prop', tex=(64, 64), budget=(90, 170))
t = P.part('torso', Sheet(grad=.4, noise=.06, round_=.35).line(.5, 0, .5, 1, -.1, 1), '#d8c8b0', island=(50, 50))
lathe(t, [(.95, .2, .14), (1.05, .22, .15), (1.2, .17, .12), (1.38, .2, .15), (1.5, .22, .14), (1.6, .19, .12), (1.66, .08, .07), (1.74, .06, .05), (1.78, 0)], n=7)
w = P.part('stand', 'bark', '#6a4a30', island=(20, 30), round_=.3)
lathe(w, [(.1, .03), (.5, .025), (.55, .045), (.6, .025), (.96, .025)], n=5)
for k in range(3):
    a = 2 * math.pi * k / 3; d = Vector((math.cos(a), math.sin(a), 0))
    tube(w, [(Vector((0, 0, .12)), .03), (d * .3 + Vector((0, 0, .02)), .022)], n=3)
P.finish(describe='mannequin torso, headless armless dress-form torso with a sculpted chest and waist on a turned wooden stem and three-legged foot',
         tags=['mannequin', 'dress form', 'tailor', 'horror', 'shop', 'creepy', 'dummy', 'boutique'], solid=[.6, 1.78, .6], made_for='horror houses, attics and tailor shops')
