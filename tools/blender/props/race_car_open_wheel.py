# Open-wheel racing car: long narrow tub tapering to a needle nose, front wing, tall rear wing between end plates,
# side pods, air box behind the open cockpit with the driver's helmet, four exposed fat wheels. Nose at +Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('race_car_open_wheel', tex=(128, 128), budget=(250, 450))
st = [(-2.0, .12, .4, .5, .3, .2), (-1.2, .1, .56, .7, .42, .2), (-.3, .1, .5, .62, .45, .3), (.5, .1, .42, .48, .3, .22), (1.6, .14, .3, .34, .16, .1), (2.3, .18, .24, .27, .08, .05)]
c = car(P, st, None, wx=.74, wy=(-1.45, 1.55), wr=.33, wt=.32, tint='#d83020', lights=False, bumpers=False, mirrors=False, grille=None, plate=False, arches=False, spokes=6)
b = c['body']; PL = CAR['PLAIN']; S = c['S']
for sg in (-1, 1): box(b, (sg * .5 - .2, -1.0, .1), (sg * .5 + .2, .35, .42), side=PL, top=PL)             # side pods
beam(b, (0, -.5, .6), (0, -.66, 1.0), .32, .5, rect=PL, w1=.16, d1=.2)                                      # air box
S['top'].ell(1.0, -.12, 1.4, .12, .3); S['top'].line(-2, 0, 2.3, 0, .18, 2)                                 # number disc, centre stripe
w = P.part('wing', Sheet(grad=.3).line(0, .5, 1, .5, -.2, 1).outline(0, 0, 1, 1, -.2, 1), '#f0f0f0', island=(40, 16))
box(w, (-.92, 2.05, .1), (.92, 2.42, .14), top=FULL, bottom=FULL); box(w, (-.56, -2.3, .88), (.56, -1.92, .93), top=FULL, bottom=FULL)
for sg in (-1, 1):
    box(w, (sg * .92 - .02, 2.02, .08), (sg * .92 + .02, 2.45, .3)); box(w, (sg * .56 - .02, -2.36, .36), (sg * .56 + .02, -1.86, .98))   # end plates
k = P.part('cockpit', Sheet(grad=.3).outline(0, 0, 1, 1, .2, 1), '#141418', island=(12, 12))
quad(k, [(-.2, -.28, .645), (.2, -.28, .645), (.17, .5, .5), (-.17, .5, .5)])
h = P.part('helmet', Sheet(grad=.5).rect(.3, .35, .7, .6, -.4), '#f2c020', island=(16, 10)); lathe(h, [(.56, .13), (.72, .14), (.82, .1), (.86, 0)], n=6, c=(0, -.1))
m = P.part('metal', 'metal', '#2a2c30', island=(30, 8), streak=.2)
for y in (-1.45, 1.55):
    for sg in (-1, 1):
        for dy, z in ((-.14, .42), (.14, .24)): beam(m, (sg * .12, y + dy, z), (sg * .6, y, .33), .03, .03, caps=(False, False))   # suspension arms
P.finish(describe='open-wheel single-seat racing car, long narrow body with needle nose, front wing, tall rear wing between end plates, side pods, air box, driver helmet in an open cockpit, four exposed fat wheels',
         tags=['racing car', 'formula', 'open wheel', 'race', 'racing', 'vehicle', 'car', 'circuit', 'fast', 'single seater'], solid=[1.85, 1.0, 4.8],
         made_for='circuit racing game: the player and rival cars', nose=True)
