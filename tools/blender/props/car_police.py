# Police car: the sedan shape in two tones (dark body, light door panels and roof), roof light bar with two glowing
# halves, push bar on the nose. Generic: no badge, no lettering. Nose at +Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('car_police', tex=(128, 128), budget=(250, 450))
st = [(-2.2, .34, .70, .84, .76, .64), (-2.02, .24, .76, .92, .86, .72), (-1.0, .22, .80, .94, .87, .72), (0, .22, .80, .94, .87, .72),
      (.9, .22, .80, .93, .87, .72), (1.9, .24, .70, .80, .85, .70), (2.2, .34, .60, .70, .76, .62)]
pn = P.part('panel', Sheet((-.95, .3, .92, .8), grad=.3).line(-.02, .3, -.02, .8, -.26, 1).rect(-.9, .5, .88, .58, -.2).rect(-.2, .68, -.06, .72, -.3).rect(.72, .68, .86, .72, -.3), '#e8e8ea', island=(40, 14))
c = car(P, st, ((-1.45, 1.0, .92, .71), (-.8, .3, 1.42, .6)), wx=.78, wy=(-1.32, 1.36), wr=.31, tint='#1a2030', doors=(-.95, -.02, .92), roof=pn, handles=False)
for sg in (-1, 1): quad(pn, [(sg * .885, -.95, .3), (sg * .885, .92, .3), (sg * .885, .92, .8), (sg * .885, -.95, .8)])   # door panels
m = P.part('metal', 'metal', '#2a2c30', island=(20, 8), streak=.2)
box(m, (-.5, -.37, 1.42), (.5, -.13, 1.46), top=FULL)                                                       # light bar foot
for nm, x0, x1, tint in (('glow_bar_L', -.5, -.04, '#e8281e'), ('glow_bar_R', .04, .5, '#2850e8')):
    p = P.part(nm, lens_sheet(3), tint, island=(16, 8)); box(p, (x0, -.34, 1.46), (x1, -.16, 1.6), each=True, top=FULL)
t = c['trim']                                                                                               # push bar
for sg in (-1, 1): beam(t, (sg * .32, 2.3, .3), (sg * .32, 2.3, .78), .06, .06)
beam(t, (-.42, 2.3, .72), (.42, 2.3, .72), .06, .06); beam(t, (-.42, 2.3, .5), (.42, 2.3, .5), .06, .06)
P.finish(describe='police patrol car, four-door sedan in two tones with light door panels and roof, roof light bar with two lamps, push bar on the nose',
         tags=['car', 'police', 'cop', 'patrol', 'vehicle', 'city', 'chase', 'siren', 'open world', 'crime'], solid=[1.8, 1.6, 4.5],
         made_for='open world city crime game: chases', nose=True)
