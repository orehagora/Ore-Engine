# Cryo pod: an upright capsule on a stepped base, a rounded metal shell with a tall glowing window at the front and two
# coolant hoses running into the base.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('cryo_pod', 'prop', tex=(64, 64), budget=(90, 200))
m = P.part('shell', Sheet(grad=.3, noise=.05).line(0, .5, 1, .5, -.2, 1).grid(0, .1, 1, .9, 6, 1, -.08, .1, 1), '#c8ccd4', island=(50, 50))
lathe(m, [(.25, .5, .42), (.4, .52, .44), (1.9, .5, .42), (2.15, .35, .3), (2.25, 0)], n=8)
b = P.part('base', 'sheet', '#4a525c', island=(30, 20), grad=.2)
lathe(b, [(0, .6, .52), (.25, .55, .48)], n=8, cap1=FULL)
g = P.part('glow_window', Sheet(grad=.3, noise=.12).ell(.25, .2, .75, .85, .2), '#80e8ff', island=(24, 40), edge=0)
quad(g, [(-.28, -.45, .55), (.28, -.45, .55), (.25, -.45, 1.85), (-.25, -.45, 1.85)])
c = P.part('hose', 'metal', '#3a3c40', island=(14, 30), streak=.3)
for sg in (-1, 1): tube(c, [((sg * .5, .1, 1.5), .05), ((sg * .66, .2, 1.0), .05), ((sg * .55, .2, .26), .05)], n=4)
P.finish(describe='cryo pod, upright capsule on a stepped base, rounded metal shell with a tall glowing window at the front and coolant hoses',
         tags=['cryo pod', 'stasis', 'capsule', 'pod', 'sci-fi', 'spaceship', 'lab', 'sleep chamber'], solid=[1.2, 2.25, 1.05], made_for='sci-fi labs and ship sleeping bays')
