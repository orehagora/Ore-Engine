# Bird of prey in flight: plump body tapering to the tail, round head with a hooked beak and glowing eyes, two broad
# wings spread out and lifted a little, each with a thick leading edge and a fringe of long stepped flight feathers,
# a fanned tail with a notched end, two legs tucked back with three talons each. Wings pivot at the shoulder; faces -Y.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('bird', 'enemy', tex=(128, 64), budget=(300, 600))
FEA = '#3c3a44'
b = P.part('body', 'scales', FEA, island=(40, 34), size=2.2, round_=.35, grad=0, ops=Sheet().rect(0, 0, .16, 1, .14).rect(.84, 0, 1, 1, .14).ops)
tube(b, [((0, .26, .33), .03, .02), ((0, .21, .332), .06, .05), ((0, .16, .335), .085, .075), ((0, .09, .34), .105, .1), ((0, .03, .345), .118, .118), ((0, -.04, .352), .115, .115), ((0, -.09, .365), .1, .105), ((0, -.17, .41), .065, .07)],
     n=8, up=(0, 0, 1))
NK = Vector((0, -.17, .42))
h = P.part('head', 'fur', FEA, pivot=NK, parent='body', island=(24, 20), length=.8, round_=.3, grad=.1)
ball(h, (0, -.24, .46), .075, .08, .072, n=8, rows=5)
bk = P.part('beak', Sheet(grad=.4, noise=.06).line(0, .45, 1, .45, -.3, 1), '#e8b030', parent='head', pivot=NK, island=(12, 10))
tube(bk, [((0, -.29, .455), .032, .03), ((0, -.35, .45), .022, .022), ((0, -.39, .435), .012, .012), ((0, -.405, .41), 0)], n=4, up=(0, 0, 1), phase=0, cap0=FULL)
eyes(P, 'head', [(sg * .05, -.285, .478) for sg in (-1, 1)], .021, normal=(.85, -1, .25), tint='#ffcc22', n=5)
# wing: a thick arm along the leading edge and a flat feathered sheet behind it, painted from above in metres
LE = [Vector(q) for q in ((.07, -.07, .38), (.30, -.10, .43), (.52, -.07, .47), (.67, .0, .48))]
TR = [Vector(q) for q in ((.69, .06, .48), (.62, .07, .475), (.60, .15, .47), (.53, .13, .465), (.50, .21, .46), (.43, .17, .45), (.39, .23, .445),
                          (.31, .18, .43), (.26, .22, .42), (.18, .16, .405), (.08, .13, .385))]
WB = (.05, -.12, .72, .25)
WS = Sheet(WB, grad=0, noise=.06, round_=0)
for k in range(0, len(TR) - 1, 2): WS.line(TR[k].x * .9 + .02, TR[k].y - .01, TR[k].x * .6 + .02, -.05, -.25, 1)
WS.poly([(.05, -.12), (.72, -.12), (.72, -.02), (.4, .02), (.05, .0)], .14)          # covert feathers along the front: lighter
w = P.part('wing_L', WS, FEA, pivot=(.08, -.04, .38), parent='body', island=(48, 26))
for dz in (0, -.014):
    pts = [q + Vector((0, 0, dz)) for q in LE + TR]
    proj(w, pts, FULL, WB, (0, 1))
tube(w, [(LE[0], .035, .03), (LE[1], .028, .022), (LE[2], .02, .016), (LE[3], 0)], n=4, rect=(0, .9, 1, 1), up=(0, -1, 0))
P.mirror('wing_L', 'wing_R')
tl = P.part('tail', Sheet(grad=.3, noise=.06).line(.5, 0, .5, 1, -.2, 1).line(.25, 0, .45, 1, -.2, 1).line(.75, 0, .55, 1, -.2, 1), FEA, pivot=(0, .22, .33), parent='body', island=(18, 16))
tp = [(-.035, .2, .335), (.035, .2, .335), (.12, .4, .30), (.06, .38, .30), (0, .42, .30), (-.06, .38, .30), (-.12, .4, .30)]
flat(tl, tp); flat(tl, [(x, y, z - .012) for x, y, z in tp])
lg = P.part('leg_L', Sheet(grad=.3, noise=.06).grid(0, 0, 1, 1, 1, 5, -.15, 1, .5), '#e8b030', pivot=(.045, .03, .27), parent='body', island=(8, 14))
if 1:
        tube(lg, [((.045, .03, .28), .022, .022), ((.05, .1, .22), .012, .012), ((.05, .14, .2), .012, .012)], n=4)
        for dx, dy in ((-.025, .04), (0, .055), (.025, .04)): tube(lg, [((.05, .14, .2), .007, .007), ((.05 + dx, .14 + dy, .19), 0)], n=3)
P.mirror('leg_L', 'leg_R')
P.finish(describe='bird of prey in flight, plump body, round head with a hooked beak and glowing eyes, two broad spread wings with a thick leading edge and long stepped flight feathers, fanned notched tail, legs tucked back with talons',
         tags=['bird', 'crow', 'raven', 'hawk', 'eagle', 'flying', 'sky', 'monster', 'enemy'], solid=[1.0, .5, .6],
         made_for='any level: a flying enemy that swoops', rig='rigid_parts')
