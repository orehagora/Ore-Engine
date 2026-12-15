# City bus: long flat-fronted box, a row of windows down each side, big windscreen, two doors painted on, a lit
# destination board over the windscreen. Nose at +Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('bus_city', tex=(256, 128), budget=(250, 450))
st = [(-5, .55, 2.9, 3.0, 1.18, 1.08), (-4.85, .42, 2.94, 3.04, 1.25, 1.15), (4.85, .42, 2.94, 3.04, 1.25, 1.15), (5, .55, 2.9, 3.0, 1.18, 1.08)]
c = car(P, st, None, wx=1.06, wy=(-3.1, 3.3), wr=.48, wt=.3, tint='#2f7fc0', doors=(), handles=False, grille=(.6, .62, .78), head_z=.95, tail_z=1.1)
g = c['glass']; S = c['S']; X = 1.27
for sg in (-1, 1):
    for i in range(7): y = -4.5 + i * 1.22; quad(g, [(sg * X, y, 1.5), (sg * X, y + 1.08, 1.5), (sg * X, y + 1.08, 2.5), (sg * X, y, 2.5)])
    beam(c['trim'], (sg * 1.2, 4.95, 2.2), (sg * 1.5, 5.05, 2.2), .08, .4)                                  # mirrors
quad(g, [(-1.05, 5.016, 1.3), (1.05, 5.016, 1.3), (1.05, 5.016, 2.5), (-1.05, 5.016, 2.5)])                 # windscreen
quad(g, [(-.95, -5.016, 1.6), (.95, -5.016, 1.6), (.95, -5.016, 2.5), (-.95, -5.016, 2.5)])                 # rear window
d = P.part('glow_sign', Sheet(grad=.1).outline(0, 0, 1, 1, -.35, 1).grid(.08, .25, .92, .75, 7, 1, .25, .6, 1), '#ffb030', island=(24, 6))
quad(d, [(-.8, 5.018, 2.58), (.8, 5.018, 2.58), (.8, 5.018, 2.86), (-.8, 5.018, 2.86)])
sd = S['side']; sd.rect(-5, 1.36, 5, 1.44, -.2); sd.rect(-5, .9, 5, 1.0, .2)                                # belt line, stripe
for y in (3.55, 4.45, -.9, 0):                                                                               # two doors: seams and their own tall panes
    sd.line(y, .5, y, 2.6, -.3, 1)
for y0, y1 in ((3.55, 4.45), (-.9, 0)): sd.line((y0 + y1) / 2, .5, (y0 + y1) / 2, 2.6, -.3, 1); sd.grid(y0, .6, y1, 1.3, 2, 1, -.3, .7, .85, .1)
S['top'].grid(-4, -1.1, 4, 1.1, 3, 1, -.16, .5, .5); S['rear'].rect(-.8, .7, .8, 1.3, -.2); S['rear'].grid(-.8, .7, .8, 1.3, 1, 5, -.38, 1, .4)
P.finish(describe='city bus, long flat-fronted box with a row of windows down each side, big windscreen, two doors, destination board over the windscreen',
         tags=['bus', 'vehicle', 'city', 'traffic', 'public transport', 'coach', 'open world', 'drive', 'large'], solid=[2.5, 3.0, 10.0],
         made_for='open world city: traffic, bus stops', nose=True)
