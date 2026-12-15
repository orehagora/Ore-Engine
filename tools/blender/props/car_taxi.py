# Taxi: the sedan shape with a glowing roof sign and a checker band along the doors. Nose at +Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('car_taxi', tex=(128, 128), budget=(250, 450))
st = [(-2.2, .34, .70, .84, .76, .64), (-2.02, .24, .76, .92, .86, .72), (-1.0, .22, .80, .94, .87, .72), (0, .22, .80, .94, .87, .72),
      (.9, .22, .80, .93, .87, .72), (1.9, .24, .70, .80, .85, .70), (2.2, .34, .60, .70, .76, .62)]
c = car(P, st, ((-1.45, 1.0, .92, .71), (-.8, .3, 1.42, .6)), wx=.78, wy=(-1.32, 1.36), wr=.31, tint='#e6b41a', doors=(-.95, -.02, .92))
c['S']['side'].check(-.95, .5, .92, .64, 16, 2, .34)                                                        # checker band
s = P.part('glow_sign', Sheet(grad=.2).outline(0, 0, 1, 1, -.3, 1).check(.1, .3, .9, .7, 6, 2, .2), '#fff0a0', island=(20, 8))
box(s, (-.28, -.34, 1.44), (.28, -.16, 1.6), each=True, top=FULL)
lathe(c['trim'], [(1.42, .12, .1), (1.45, .1, .08)], n=4, c=(0, -.25), sq=.01)                               # sign foot
P.finish(describe='taxi cab, four-door sedan with a lit sign box on the roof and a checker band along the doors',
         tags=['car', 'taxi', 'cab', 'vehicle', 'city', 'traffic', 'drive', 'open world', 'fare'], solid=[1.8, 1.6, 4.4],
         made_for='open world city: traffic and taxi missions', nose=True)
