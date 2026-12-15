# School desk and chair: a small desk with a sloped lift-up lid, a pencil groove and a tubular steel frame, and a matching
# chair with a moulded seat and backrest on four tube legs, pushed in at the front.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('school_desk', 'prop', tex=(64, 64), budget=(90, 170))
w = P.part('wood', 'planks', '#c8945a', island=(40, 40), n=3, dir='h', nails=False, ops=Sheet().line(0, .88, 1, .88, -.4, 1.4).ops)
pbox(w, (-.35, -.25, .68), (.35, .25, .74))
quad(w, [(-.32, -.45, .42), (.32, -.45, .42), (.32, -.75, .42), (-.32, -.75, .42)][::-1])
quad(w, [(-.3, -.95, .5), (.3, -.95, .5), (.3, -.97, .85), (-.3, -.97, .85)])
m = P.part('frame', 'metal', '#3a5a8a', island=(30, 30), streak=.2)
for x in (-.32, .32):
    for y in (-.22, .22): tube(m, [((x, y, 0), .015), ((x, y, .68), .015)], n=3)
    for y in (-.48, -.92): tube(m, [((x * .9, y, 0), .015), ((x * .9, y, .42), .015)], n=3)
    tube(m, [((x * .9, -.92, .42), .015), ((x * .9, -.95, .85), .015)], n=3)
P.finish(describe='school desk and chair, small desk with a lift-up lid and pencil groove on a tubular steel frame, matching chair with a seat and backrest on four tube legs',
         tags=['school desk', 'desk', 'chair', 'classroom', 'school', 'student', 'horror school', 'furniture'], solid=[.7, .86, 1.0], made_for='classrooms')
