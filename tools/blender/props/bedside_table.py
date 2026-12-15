# Bedside table: overhanging top, a drawer with a round metal knob and a framed front, an open shelf under it, two
# side panels and a back, four short tapered legs.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('bedside_table', 'prop', tex=(64, 64), budget=(90, 170))
PL, DR, IN = (0, .4, 1, 1), (0, 0, .6, .4), (.6, 0, 1, .4)
w = P.part('wood', boards(Sheet(grad=.3, noise=.14, streak=.3), 0, 0, 1, 1, 3, 5), '#7a4e2a', island=(60, 60)); P.paint['wood'][0][0] = list(PL)
P.area('wood', DR, Sheet(grad=.3, noise=.12, streak=.25).outline(.06, .12, .94, .88, -.3, 1).outline(.1, .18, .9, .82, .15, 1)); P.area('wood', IN, Sheet(grad=-.3, noise=.1).rect(0, 0, 1, 1, -.3))
pbox(w, (-.25, -.21, .5), (.25, .21, .54), PL)
for x in (-.22, .2): pbox(w, (x, -.19, .14), (x + .02, .19, .5), PL, skip='t')
quad(w, [(-.2, .18, .14), (.2, .18, .14), (.2, .18, .5), (-.2, .18, .5)], IN); quad(w, [(-.2, .19, .14), (.2, .19, .14), (.2, .19, .5), (-.2, .19, .5)], PL)
pbox(w, (-.2, -.19, .14), (.2, .19, .17), PL); pbox(w, (-.2, -.2, .34), (.2, .18, .5), DR, sides=PL, skip='tb')
quad(w, [(-.2, -.2, .34), (.2, -.2, .34), (.2, -.2, .5), (-.2, -.2, .5)], DR)
for x in (-.2, .2):
    for y in (-.17, .17): beam(w, (x, y, .14), (x * .95, y * .95, 0), .045, .045, PL, w1=.028)
m = P.part('metal', Sheet(grad=.5, noise=.06).ell(.25, .5, .5, .8, .3), '#c8a850', island=(12, 12), edge=0)
tube(m, [((0, -.2, .42), .012), ((0, -.222, .42), .012), ((0, -.228, .42), .024), ((0, -.245, .42), .02), ((0, -.252, .42), 0)], n=6)
P.finish(describe='bedside table, overhanging top, one drawer with a framed front and a round knob, open shelf under it, side panels and back, four short tapered legs',
         tags=['bedside table', 'nightstand', 'side table', 'drawer', 'bedroom', 'furniture', 'floor'], solid=None, made_for='streamer room template')
