# Window for a wall: a moulded wooden frame with a deep sill, a cross of glazing bars over the lit glass, a curtain
# rod with ball ends on two brackets, and two curtains gathered by tie-backs so they hang in folds at the sides.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('window_frame', 'prop', tex=(64, 64), budget=(90, 170))
HX, Z0, Z1 = .5, .1, 1.3
w = P.part('wood', Sheet(grad=.3, noise=.12, streak=.3).line(.5, 0, .5, 1, -.2, 1), '#e8e0d0', island=(20, 50))
for x in (-HX, HX - .07): pbox(w, (x, -.03, Z0), (x + .07, .05, Z1))
for z in (Z0, Z1 - .07): pbox(w, (-HX + .07, -.03, z), (HX - .07, .05, z + .07))
pbox(w, (-HX - .05, -.09, Z0 - .04), (HX + .05, .05, Z0)); pbox(w, (-.018, -.015, Z0 + .07), (.018, .03, Z1 - .07), skip='t'); pbox(w, (-HX + .07, -.015, .7), (HX - .07, .03, .735))
g = P.part('glow_glass', Sheet(grad=-.3, noise=.08).poly([(.1, 0), (.3, 0), (.7, 1), (.5, 1)], .18).poly([(.55, 0), (.62, 0), (1, .9), (1, 1), (.95, 1)], .12), '#bfe4ff', island=(30, 36))
quad(g, [(-HX + .07, .02, Z0 + .07), (HX - .07, .02, Z0 + .07), (HX - .07, .02, Z1 - .07), (-HX + .07, .02, Z1 - .07)])
m = P.part('metal', Sheet(grad=.3, round_=.3, noise=.06), '#b89a4a', island=(40, 6))
tube(m, [((-HX - .12, -.07, Z1 + .08), .014), ((HX + .12, -.07, Z1 + .08), .014)], n=4)
for sg in (-1, 1): ball(m, (sg * (HX + .14), -.07, Z1 + .08), .03, n=4, rows=2); beam(m, (sg * (HX - .02), .04, Z1 + .08), (sg * (HX - .02), -.07, Z1 + .08), .02, .02, caps=(False, False))
cu = P.part('curtain', 'fabric', '#a83848', island=(40, 60), direction=90, strength=1.6)
for sg in (-1, 1):
    row = lambda x0, x1, z, dy: [Vector((sg * (x0 + (x1 - x0) * i / 4), -.07 - (dy if i % 2 else 0), z)) for i in range(5)]
    skin(cu, [row(HX + .1, HX - .34, Z0 - .06, .05), row(HX + .08, HX - .08, .62, .035), row(HX + .1, HX - .42, Z1 + .07, .05)], closed=False)
tb = P.part('tie', Sheet(grad=.3, noise=.08), '#e8c860', island=(10, 6))
for sg in (-1, 1): skin(tb, [[Vector((sg * x, y, .59)) for x, y in ((HX + .09, -.06), (HX + .09, -.115), (HX - .09, -.115), (HX - .09, -.06))], [Vector((sg * x, y, .65)) for x, y in ((HX + .09, -.06), (HX + .09, -.115), (HX - .09, -.115), (HX - .09, -.06))]], closed=False)
P.finish(describe='window for a wall, moulded wooden frame with a deep sill, cross of glazing bars over lit glass, curtain rod with ball ends, two curtains gathered by tie-backs hanging in folds at the sides',
         tags=['window', 'window frame', 'curtains', 'glass', 'daylight', 'room', 'decoration', 'wall'], solid=None, made_for='streamer room template', offcentre=True)
