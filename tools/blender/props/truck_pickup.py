# Pickup truck: high bonnet, two-door cab, open load bed with three low walls behind it, big wheels. Nose at +Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('truck_pickup', tex=(128, 128), budget=(250, 450))
st = [(-2.6, .44, .66, .72, .90, .86), (-2.45, .38, .68, .74, .95, .9), (-.55, .36, .68, .74, .96, .9), (-.5, .36, 1.0, 1.1, .96, .82),
      (1.1, .36, 1.0, 1.1, .96, .82), (2.3, .38, .94, 1.04, .94, .8), (2.6, .46, .8, .88, .86, .72)]
c = car(P, st, ((-.48, 1.08, 1.08, .8), (-.4, .55, 1.78, .7)), wx=.84, wy=(-1.6, 1.62), wr=.4, wt=.26, tint='#3d6b45', doors=(-.45, .95),
        sides=((.1, .9),), grille=(.5, .6, .9), head_z=.92, tail_z=.9)
b = c['body']; PL = CAR['PLAIN']
box(b, (-.96, -2.5, .7), (-.88, -.55, 1.1), side=PL, top=PL); box(b, (.88, -2.5, .7), (.96, -.55, 1.1), side=PL, top=PL)   # bed walls
box(b, (-.96, -2.6, .7), (.96, -2.5, 1.1), side=PL, top=PL)                                                # tailgate
c['S']['top'].rect(-2.5, -.88, -.55, .88, -.3); c['S']['top'].grid(-2.5, -.88, -.55, .88, 1, 6, -.42, 1, .2)             # bed floor ribs
c['S']['side'].line(-2.6, .72, -.55, .72, -.2, 1)
P.finish(describe='pickup truck, high bonnet, two-door cab, open load bed with low walls and tailgate, big wheels',
         tags=['truck', 'pickup', 'car', 'vehicle', 'city', 'farm', 'traffic', 'drive', 'open world', 'offroad'], solid=[1.95, 1.8, 5.2],
         made_for='open world city and country roads', nose=True)
