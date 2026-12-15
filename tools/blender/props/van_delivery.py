# Delivery van: tall box body, short sloping bonnet, raked windscreen, cab side windows, two rear doors. Nose at +Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('van_delivery', tex=(128, 128), budget=(250, 450))
st = [(-2.5, .38, 2.12, 2.22, .92, .84), (-2.4, .3, 2.16, 2.26, .96, .88), (.75, .28, 2.16, 2.26, .96, .88), (1.55, .28, 1.2, 1.3, .95, .86),
      (2.3, .3, 1.0, 1.08, .93, .82), (2.5, .4, .86, .92, .86, .74)]
c = car(P, st, None, wx=.84, wy=(-1.55, 1.62), wr=.37, wt=.24, tint='#e4e2da', doors=(-2.3, -.2, .62, 1.52), handles=False,
        grille=(.5, .62, .8), head_z=.82, tail_z=1.0)
g = c['glass']; S = c['S']
pane(g, [(-.86, 1.55, 1.3), (.86, 1.55, 1.3), (.88, .75, 2.26), (-.88, .75, 2.26)], u0=.05, u1=.95, v0=.06, v1=.9, centre=(0, 0, 1))     # windscreen
for sg in (-1, 1): quad(g, [(sg * .975, .66, 1.32), (sg * .975, 1.46, 1.32), (sg * .975, 1.0, 2.0), (sg * .975, .66, 2.0)])           # cab windows
for sg in (-1, 1): beam(c['trim'], (sg * .97, 1.4, 1.5), (sg * 1.2, 1.36, 1.5), .07, .26)                                             # mirrors
sd = S['side']; sd.outline(-2.3, .5, -.2, 2.0, -.16, 1); sd.rect(-.36, 1.1, -.26, 1.2, -.3)                                              # cargo panel, handle
for z in (.9, 1.3, 1.7): sd.line(-2.3, z, -.2, z, -.1, 1)
r = S['rear']; r.line(0, .4, 0, 2.1, -.3, 1); r.outline(-.82, .42, .82, 2.1, -.24, 1); r.rect(-.16, 1.1, -.06, 1.2, -.3); r.rect(.06, 1.1, .16, 1.2, -.3)
r.grid(-.7, 1.45, .7, 1.95, 2, 1, -.3, .8, 1, .1)                                                           # rear door windows (painted)
P.finish(describe='delivery van, tall box cargo body with ribbed sides, short sloping bonnet, raked windscreen, two rear doors',
         tags=['van', 'delivery', 'truck', 'vehicle', 'city', 'traffic', 'cargo', 'drive', 'open world', 'courier'], solid=[1.95, 2.25, 5.0],
         made_for='open world city: traffic and delivery missions', nose=True)
