# Fruit pickup: a plump apple with a dimpled top and bottom, a short curved stalk and one leaf.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('fruit_apple', 'pickup', tex=(64, 64), budget=(40, 120))
a = P.part('skin', Sheet(grad=.35, noise=.1, round_=.3).ell(.15, .55, .35, .8, .3).line(.6, .2, .62, .8, .08, 1), '#d02a20', island=(40, 40))
lathe(a, [(.02, 0), (0, .06), (.04, .13), (.12, .17), (.22, .16), (.28, .1), (.27, .04), (.25, 0)], n=8)
st = P.part('stalk', 'bark', '#5a3a20', island=(8, 16))
tube(st, [((0, 0, .24), .012), ((.02, 0, .32), .01), ((.05, 0, .36), .008)], n=3)
l = P.part('leaf', 'blade', '#4a9a30', island=(16, 16), edge=0)
blade(l, (.02, 0, .3), (.15, -.05, .36), .07, facing=(0, -.3, 1))
P.finish(describe='apple fruit, plump round apple with a dimpled top and bottom, short curved stalk and one leaf',
         tags=['fruit', 'apple', 'food', 'health', 'pickup', 'farm', 'snack', 'heal'], solid=True, rig='none',
         made_for='food and health pickups; farm produce')
