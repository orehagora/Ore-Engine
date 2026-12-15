# Bat: a small furry body with a round head, two tall pointed ears, a pug snout with two white fangs and glowing
# eyes, two wide leathery wings spread out to the sides, each a bony arm to the wrist and three long finger bones
# with the membrane scalloped between them, tiny clawed feet tucked under. Wings pivot at the shoulders; faces -Y.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('bat', 'enemy', tex=(128, 64), budget=(300, 600))
FUR, SKIN = '#4a3a44', '#5a4250'
b = P.part('body', 'fur', FUR, island=(30, 30), length=1.2, round_=.35)
ball(b, (0, .02, .3), .085, .075, .12, n=9, rows=6)
h = P.part('head', 'fur', FUR, pivot=(0, 0, .4), parent='body', island=(24, 20), length=1.0, round_=.3)
ball(h, (0, -.02, .47), .075, .07, .068, n=9, rows=6)
tube(h, [((0, -.07, .45), .035, .03), ((0, -.1, .445), .03, .024), ((0, -.11, .44), 0)], n=5, up=(0, 0, 1))        # pug snout
for sg in (-1, 1): tube(h, [((sg * .045, -.0, .52), .03, .018), ((sg * .07, .0, .6), .02, .01), ((sg * .085, .01, .67), 0)], n=3, phase=0, rect=sub(FULL, .4, .7, .6, 1))
eyes(P, 'head', [(sg * .036, -.074, .49) for sg in (-1, 1)], .017, normal=(.5, -1, .2), tint='#ff4030', n=5)
t = P.part('teeth', 'bone', '#f0ead8', parent='head', pivot=(0, 0, .4), island=(6, 6), cracks=0)
for sg in (-1, 1): tri(t, [(sg * .012 - .007, -.106, .43), (sg * .012 + .007, -.106, .43), (sg * .012, -.104, .4)])
# wing in the XZ plane: membrane polygon painted flat over (x, z), bones as thin tubes on top of it
SH, WR = Vector((.07, .01, .34)), Vector((.26, .0, .47))
TIPS = [Vector((.66, .02, .5)), Vector((.6, .02, .24)), Vector((.42, .02, .06))]
SC = [Vector((.52, .01, .36)), Vector((.46, .01, .17)), Vector((.24, .01, .14))]
WB = (.05, .0, .7, .7)
WS = Sheet(WB, grad=.1, noise=.1)
for tp in TIPS: WS.line(WR.x, WR.z, tp.x, tp.z, .25, 1.5)
WS.line(SH.x, SH.z, WR.x, WR.z, .25, 2)
w = P.part('wing_L', WS, SKIN, pivot=SH, parent='body', island=(50, 40))
mem = [SH, WR, TIPS[0], SC[0], TIPS[1], SC[1], TIPS[2], SC[2], Vector((.07, .01, .22))]
for dy in (0, .008): proj(w, [q + Vector((0, dy, 0)) for q in mem], FULL, WB, (0, 2))
for a, c, r in [(SH, WR, .018)] + [(WR, tp, .01) for tp in TIPS]: tube(w, [(a + Vector((0, -.008, 0)), r), (c + Vector((0, -.008, 0)), r * .5)], n=4, rect=(0, .9, .2, 1))
P.mirror('wing_L', 'wing_R')
ft = P.part('feet', Sheet(grad=.3, noise=.06), '#2a2028', parent='body', pivot=(0, .03, .19), island=(6, 8))
for sg in (-1, 1): tube(ft, [((sg * .03, .04, .2), .012), ((sg * .035, .05, .14), .008), ((sg * .03, .02, .12), 0)], n=3)
P.finish(describe='bat, small furry body with a round head, tall pointed ears, pug snout with two fangs, glowing eyes, wide leathery wings spread out with an arm and three finger bones, scalloped membrane, tiny clawed feet',
         tags=['bat', 'vampire bat', 'flying', 'cave', 'night', 'spooky', 'swarm', 'monster', 'enemy'], solid=[.6, .4, .3],
         made_for='cave, castle and night levels: a small flying swooper', rig='rigid_parts')
