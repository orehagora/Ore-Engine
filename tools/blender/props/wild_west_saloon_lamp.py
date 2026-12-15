# Wild west saloon hanging oil lamp: a square glowing glass box between corner posts, a flared pyramid cap with a top
# ring, a small base with a drip point, hung on a chain. Origin = footprint centre, bottom at 0: hang it by its top.
#   blender -b --factory-startup --python tools\blender\props\wild_west_saloon_lamp.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *


def build(R):
    iron = R.part('metal', '#3a3230'); glow = R.part('glow_light', '#ffc860')
    iron.tube([(O(0, 0, 0), 0, 0), (O(0, .06, 0), .07, .07), (O(0, .09, 0), .1, .1)], 'base', n=4, caps=(False, True))
    glow.tube([(O(0, .09, 0), .085, .085), (O(0, .3, 0), .095, .095)], 'glass', n=4, caps=(False, False))
    iron.tube([(O(0, .29, 0), .13, .13), (O(0, .33, 0), .12, .12), (O(0, .44, 0), .03, .03), (O(0, .48, 0), .03, .03)], 'cap', n=4, caps=(True, True))
    iron.tube([(O(0, .48, 0), .008, .008), (O(0, .9, 0), .008, .008)], 'chain', n=3, caps=(False, False))
    placement(R)


def paint(T):
    for n in T.parts['metal']: T('metal', n).grad(1.1, .8)
    for k in range(10): T('metal', 'chain').hline(min(k / 10, .99), .6)
    g = T('glow_light', 'glass'); g.mat('glow', seed=3, level=1.08)
    for k in range(4): g.vline(min(k / 4, .99), .55)   # the corner posts


prop('wild_west_saloon_lamp', build, paint, tex=(32, 32), budget=(30, 90),
     describe='hanging oil lamp: square glowing glass box, flared pyramid cap with a top ring, small pointed base, hung on a chain',
     tags=['lamp', 'lantern', 'oil', 'hanging', 'light', 'saloon', 'western', 'ceiling'], mount='ceiling')
