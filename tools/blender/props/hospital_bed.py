# Hospital bed: a steel tube frame on four castors, a raised backrest section, a thin mattress, tubular head and foot
# boards and side rails.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('hospital_bed', 'prop', tex=(64, 64), budget=(90, 200))
m = P.part('frame', 'metal', '#c8ccd0', island=(40, 40), streak=.2)
for y, h in ((-1.0, .9), (1.0, 1.0)):
    for x in (-.45, .45): tube(m, [((x, y, .1), .025), ((x, y, h), .025)], n=4)
    tube(m, [((-.45, y, h), .025), ((.45, y, h), .025)], n=4, up=(0, 1, 0)); tube(m, [((-.45, y, .55), .02), ((.45, y, .55), .02)], n=4, up=(0, 1, 0))
for x in (-.48, .48): tube(m, [((x, -.6, .75), .015), ((x, .3, .75), .015)], n=3, up=(1, 0, 0))
w = P.part('castor', 'metal', '#2a2c30', island=(10, 10))
for x in (-.4, .4):
    for y in (-.95, .95): pbox(w, (x - .04, y - .05, 0), (x + .04, y + .05, .1))
mt = P.part('mattress', 'fabric', '#c8d0c0', island=(50, 40))
pbox(mt, (-.43, -.98, .5), (.43, .25, .62))
quad(mt, [(-.43, .25, .62), (.43, .25, .62), (.43, .95, .95), (-.43, .95, .95)]); quad(mt, [(.43, .25, .5), (-.43, .25, .5), (-.43, .95, .83), (.43, .95, .83)])
P.finish(describe='hospital bed, steel tube frame on castors, raised backrest, thin mattress, tubular head and foot boards, side rails',
         tags=['hospital bed', 'bed', 'hospital', 'asylum', 'horror', 'medical', 'ward', 'clinic'], solid=True, made_for='abandoned hospitals and asylums')
