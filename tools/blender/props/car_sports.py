# Sports car: low wide wedge, long bonnet, small two-door cabin set back, rear wing, twin stripes. Nose at +Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('car_sports', tex=(128, 128), budget=(250, 450))
st = [(-2.15, .36, .72, .82, .80, .68), (-1.95, .2, .78, .88, .94, .78), (-.9, .18, .76, .86, .95, .78), (.3, .18, .70, .78, .94, .76),
      (1.3, .2, .58, .64, .91, .72), (2.0, .22, .46, .52, .84, .64), (2.2, .3, .40, .44, .72, .54)]
c = car(P, st, ((-1.3, .65, .84, .72), (-.75, -.1, 1.17, .56)), wx=.84, wy=(-1.3, 1.38), wr=.34, wt=.26, tint='#c8281e', doors=(-.7, .4),
        sides=((.1, .9),), grille=(.5, .26, .34), head_z=.5, spokes=6)
for k in ('top', 'roof'):
    for sg in (-1, 1): c['S'][k].rect(-3, sg * .22 - .08, 3, sg * .22 + .08, .22)                          # twin stripes nose to tail
b = c['body']                                                                                               # rear wing on two posts
box(b, (-.9, -2.12, 1.0), (.9, -1.8, 1.05), side=CAR['PLAIN'], top=CAR['PLAIN'], bottom=CAR['PLAIN'])
for sg in (-1, 1): box(b, (sg * .6 - .03, -2.05, .8), (sg * .6 + .03, -1.88, 1.0), side=CAR['PLAIN'])
P.finish(describe='low wide two-door sports car coupe, wedge nose, long bonnet, small cabin set back, rear wing on two posts, twin stripes',
         tags=['car', 'sports car', 'coupe', 'vehicle', 'city', 'racing', 'fast', 'drive', 'open world', 'street race'], solid=[1.9, 1.15, 4.4],
         made_for='open world city and street racing', nose=True)
