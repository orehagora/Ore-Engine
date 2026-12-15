# Old wheelchair: two big spoked rear wheels with push rims, small front castors, a sagging canvas seat and back on a
# tube frame with push handles and footrests.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('wheelchair', 'prop', tex=(64, 64), budget=(90, 200))
f = P.part('frame', 'metal', '#a8acb0', island=(30, 40), streak=.2)
for x in (-.25, .25):
    tube(f, [((x, .25, .5), .015), ((x, -.25, .5), .015), ((x, -.35, .15), .015), ((x, -.38, .1), .015)], n=3)
    tube(f, [((x, .25, .5), .015), ((x, .3, 1.0), .015), ((x, .38, 1.02), .015)], n=3)
c = P.part('canvas', 'fabric', '#4a3a3a', island=(30, 30))
quad(c, [(-.25, -.22, .48), (.25, -.22, .48), (.25, .22, .46), (-.25, .22, .46)]); quad(c, [(.25, .25, .55), (-.25, .25, .55), (-.25, .29, .95), (.25, .29, .95)])
wheel(P, 'wheel_L', -.32, .12, .3, t=.04, n=10, tint='#3a3c40', spokes=8)
wheel(P, 'wheel_R', .32, .12, .3, t=.04, n=10, owner='wheel_L', tint='#3a3c40')
P.paint['wheel_L'][0][1] = 'wheel'
cs = P.part('castors', 'metal', '#2a2c30', island=(10, 10))
for x in (-.25, .25): disc(cs, (x, -.35, .07), .07, (1, 0, 0), n=6)
P.finish(describe='old wheelchair, two big spoked rear wheels, small front castors, sagging canvas seat and back on a tube frame with push handles and footrests',
         tags=['wheelchair', 'hospital', 'asylum', 'horror', 'medical', 'chair', 'creepy'], solid=[.7, 1.05, .8], made_for='abandoned hospitals and asylums')
