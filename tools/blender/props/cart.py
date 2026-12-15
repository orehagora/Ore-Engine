# Two-wheeled hand cart: an open plank box bed with four corner posts standing proud, two big spoked wheels on one
# axle (part `wheel`, origin on the axle), two long pulling shafts joined by a grip bar and two rest legs under the front.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('cart', 'level_piece', tex=(64, 64), budget=(120, 250))
R, AX, ZB = .42, -.2, .52
PL, BE = (0, .3, 1, 1), (0, 0, 1, .3)
w = P.part('wood', boards(Sheet(grad=.3, noise=.16, streak=.3), 0, 0, 1, 1, 3, 2, vertical=False), '#8a6238', island=(50, 50)); P.paint['wood'][0][0] = list(PL)
P.area('wood', BE, Sheet(grad=.5, noise=.14, streak=.3))
pbox(w, (-.8, -.42, ZB - .06), (.42, .42, ZB), PL)
for lo, hi in (((-.8, -.42, ZB), (.42, -.37, ZB + .38)), ((-.8, .37, ZB), (.42, .42, ZB + .38)), ((-.8, -.37, ZB), (-.75, .37, ZB + .38)), ((.37, -.37, ZB), (.42, .37, ZB + .3))): pbox(w, lo, hi, PL)
for x in (-.8, .42):
    for y in (-.42, .42): beam(w, (x, y, ZB - .1), (x, y, ZB + .5), .09, .09, BE)
for y in (-.34, .34): beam(w, (.42, y, ZB - .03), (1.12, y, ZB + .1), .07, .07, BE); beam(w, (.3, y, ZB - .06), (.36, y, 0), .07, .07, BE, w1=.05)
beam(w, (1.05, -.4, ZB + .09), (1.05, .4, ZB + .09), .06, .06, BE); beam(w, (AX, -.5, R), (AX, .5, R), .08, .08, BE)
wh = P.part('wheel', 'wheel', '#7a5630', pivot=(AX, 0, R), island=(40, 50), spokes=8, edge=0); FACE, TREAD = (0, 0, 1, .8), (0, .8, 1, 1)
P.paint['wheel'][0][0] = list(FACE); P.area('wheel', TREAD, Sheet(grad=.2, noise=.12).grid(0, 0, 1, 1, 10, 1, -.15, .5, 1))
for sg in (-1, 1):
    A, B = yring(sg * .6, (AX, R), R, n=10), yring(sg * .5, (AX, R), R, n=10)
    for ring in (A, B): wh.face(ring, [uvmap(FACE, .5 + .5 * (q.x - AX) / R, .5 + .5 * (q.z - R) / R) for q in ring])
    skin(wh, [A, B], TREAD, vs=[0, 1])
P.finish(describe='two-wheeled wooden hand cart, open plank box bed with four corner posts, two big spoked wheels on one axle, two long pulling shafts joined by a grip bar, two rest legs',
         tags=['cart', 'hand cart', 'wagon', 'barrow', 'market', 'farm', 'village', 'transport'], solid=[1.9, 1.0, 1.3], made_for='village, market and farm levels', offcentre=True)
