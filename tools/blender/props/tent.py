# Ridge tent: low upright side walls, steep roof panels meeting on a ridge pole that pokes out at both ends, two
# upright poles, a dark doorway with both flaps pulled aside, a closed back, four guy ropes to pegs.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('tent', 'level_piece', tex=(64, 64), budget=(60, 200))
HW, HL, ZW, ZR, WX = 1.0, 1.0, .42, 1.6, .9
SIDE, END = (0, 0, 1, .5), (0, .5, 1, 1)
c = P.part('cloth', Sheet(grad=.3, noise=.16), '#c8b48a', island=(64, 64))
P.area('cloth', SIDE, Sheet(grad=.4, noise=.16).line(.5, 0, .5, 1, -.22, 1).line(0, .27, 1, .27, -.25, 1).rect(0, 0, 1, .06, -.2).rect(.62, .5, .78, .72, -.1).outline(.62, .5, .78, .72, -.25, 1))
P.area('cloth', END, Sheet(grad=.4, noise=.16).line(.5, 0, .5, 1, -.25, 1).rect(0, 0, 1, .05, -.2))
for sg in (-1, 1):
    for i, (ya, yb) in enumerate(((-HL, 0), (0, HL))):
        quad(c, [(sg * HW, ya, 0), (sg * HW, yb, 0), (sg * WX, yb, ZW), (sg * WX, ya, ZW)], sub(SIDE, i / 2, 0, (i + 1) / 2, .27))
        quad(c, [(sg * WX, ya, ZW), (sg * WX, yb, ZW), (0, yb, ZR), (0, ya, ZR)], sub(SIDE, i / 2, .27, (i + 1) / 2, 1))
for y in (-HL, HL): proj(c, [(-HW, y, 0), (HW, y, 0), (WX, y, ZW), (0, y, ZR), (-WX, y, ZW)], END, (-HW, 0, HW, ZR))
for sg in (-1, 1): tri(c, [(sg * .4, -HL - .03, 0), (sg * .82, -HL - .16, .04), (0, -HL - .03, 1.22)], sub(END, .1, 0, .4, .8))   # flaps pulled aside
o = P.part('opening', Sheet(grad=-.3, noise=.08), '#2a2420', island=(14, 20), edge=0)
tri(o, [(-.42, -HL - .015, 0), (.42, -HL - .015, 0), (0, -HL - .015, 1.24)])
po = P.part('pole', 'bark', '#7a5a36', island=(10, 40), round_=.2)
for y in (-HL, HL): tube(po, [((0, y, 0), .035), ((0, y, ZR + .16), .03)], n=4, cap1=FULL)
tube(po, [((0, -HL - .14, ZR + .01), .03), ((0, HL + .14, ZR + .01), .03)], n=4, cap0=FULL, cap1=FULL)
ro = P.part('rope', 'rope', '#b8a070', island=(8, 30))
for sx in (-1, 1):
    for sy in (-1, 1):
        a, b = Vector((sx * WX, sy * HL, ZW)), Vector((sx * 1.25, sy * (HL + .2), 0)); quad(ro, [a + Vector((0, .02, 0)), a - Vector((0, .02, 0)), b - Vector((0, .02, 0)), b + Vector((0, .02, 0))])
        tube(po, [(b + Vector((sx * .04, 0, .14)), .022), (b + Vector((-sx * .02, 0, -.02)), .012)], n=3)
P.finish(describe='ridge tent, low upright side walls, steep roof panels on a ridge pole that pokes out at both ends, two upright poles, dark doorway with both flaps pulled aside, closed back, four guy ropes to pegs',
         tags=['tent', 'camp', 'camping', 'shelter', 'canvas', 'bandit camp', 'army', 'wilderness'], solid=[2.5, 1.6, 2.5], made_for='camp sites in forest, desert and battlefield levels')
