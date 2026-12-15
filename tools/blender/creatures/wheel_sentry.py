# Wheel sentry: a sentry robot balanced on one big wheel, the wheel (a separate spinning part) held in a forked
# mudguard over the wheel, a tall egg-shaped body with a belt of vents, a small domed head on a short neck with a glowing visor
# slot and an aerial, a gun arm with a stubby barrel on the left and a round shield arm on the right.
# Faces -Y; wheel, body, head and arms pivot at their joints. Not the robot guard (that one walks on two legs).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('wheel_sentry', 'enemy', tex=(128, 128), budget=(300, 900))
SHELL, DARK, TYRE = '#d8a43a', '#3a3c42', '#26262a'
WR, WZ = .3, .3
wh = P.part('wheel', Sheet(grad=.2, noise=.06).grid(0, .1, 1, .9, 12, 1, -.35, .4, .8), TYRE, pivot=(0, 0, WZ), island=(44, 20))
rings = [[Vector((x, math.cos(a) * r, WZ + math.sin(a) * r)) for a in [2 * math.pi * k / 12 for k in range(12)]] for x, r in ((-.09, WR - .06), (-.1, WR - .02), (-.07, WR), (.07, WR), (.1, WR - .02), (.09, WR - .06))]
skin(wh, rings, FULL)
for x in (-.09, .09):
    disc(wh, (x, 0, WZ), WR - .06, (1 if x > 0 else -1, 0, 0), n=12)
fk = P.part('fork', Sheet(grad=.3, noise=.06, round_=.2).line(0, .5, 1, .5, -.25, 1), DARK, pivot=(0, 0, .75), island=(30, 30))
for sg in (-1, 1):
    beam(fk, (sg * .14, 0, WZ), (sg * .15, .02, .78), .05, .08)
    tube(fk, [((sg * .1, 0, WZ), 0), ((sg * .11, 0, WZ), .05), ((sg * .16, 0, WZ), .05), ((sg * .17, 0, WZ), 0)], n=6)   # hub caps
lathe(fk, [(.66, .17, .17), (.7, .19, .19), (.78, .17, .17)], n=8, cap0=FULL)
arc = [Vector((0, math.cos(a) * (WR + .06), WZ + math.sin(a) * (WR + .06))) for a in [math.radians(20 + 28 * k) for k in range(6)]]
skin(fk, [[q + Vector((-.13, 0, 0)) for q in arc], [q + Vector((.13, 0, 0)) for q in arc]], FULL, closed=False)
skin(fk, [[q + Vector((.13, 0, 0)) for q in arc], [q + Vector((-.13, 0, 0)) for q in arc]], FULL, closed=False)
ZB = .78
b = P.part('body', Sheet(grad=.3, noise=.06, round_=.3).line(0, .3, 1, .3, -.3, 1).line(0, .75, 1, .75, -.3, 1).line(.5, .3, .5, .75, -.2, 1), SHELL, parent='fork', pivot=(0, 0, ZB), island=(50, 50))
lathe(b, [(ZB, .2, .18), (ZB + .1, .3, .27), (ZB + .35, .33, .3), (ZB + .6, .28, .25), (ZB + .7, .18, .16), (ZB + .74, .1, .1)], n=10)
vt = P.part('vents', Sheet(grad=.2, noise=.06).grid(0, .1, 1, .9, 10, 1, -.4, .5, .8), DARK, parent='body', pivot=(0, 0, ZB + .3), island=(40, 8))
lathe(vt, [(ZB + .25, .335, .305), (ZB + .33, .34, .31)], n=10)
NZ = ZB + .72
h = P.part('head', Sheet(grad=.35, noise=.06, round_=.25).line(0, .2, 1, .2, -.25, 1), SHELL, parent='body', pivot=(0, 0, NZ), island=(30, 26))
lathe(h, [(NZ, .08, .08), (NZ + .05, .08, .08), (NZ + .06, .17, .16), (NZ + .16, .17, .16), (NZ + .24, .12, .11), (NZ + .28, .04, .04), (NZ + .29, 0)], n=10)
g = P.part('glow_visor', Sheet(grad=.2, noise=.04).rect(0, .3, 1, .7, .35), '#30e0ff', parent='head', pivot=(0, 0, NZ + .1), island=(16, 6), edge=0)
pts = [(math.sin(a) * .172, -math.cos(a) * .162) for a in [math.radians(x) for x in range(-50, 51, 25)]]
for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
    quad(g, [(x0, y0, NZ + .09), (x1, y1, NZ + .09), (x1, y1, NZ + .14), (x0, y0, NZ + .14)])
tube(h, [((.08, .05, NZ + .2), .012), ((.1, .07, NZ + .42), .008), ((.1, .07, NZ + .44), .022), ((.1, .07, NZ + .46), 0)], n=4)   # aerial
S = ZB + .5
gl = P.part('arm_L', Sheet(grad=.3, noise=.06, round_=.3).rect(0, .8, 1, 1, -.3), DARK, parent='body', pivot=(.3, 0, S), island=(20, 36))
tube(gl, [((.29, 0, S), .07), ((.4, -.02, S - .1), .06), ((.42, -.1, S - .22), .07, .07), ((.42, -.3, S - .22), .07, .07), ((.42, -.31, S - .22), .035), ((.42, -.45, S - .22), .035), ((.42, -.46, S - .22), 0)], n=6)
sa = P.part('arm_R', Sheet(grad=.3, noise=.06, round_=.3), DARK, parent='body', pivot=(-.3, 0, S), island=(16, 24))
tube(sa, [((-.29, 0, S), .07), ((-.4, -.02, S - .12), .06), ((-.42, -.08, S - .24), .05)], n=6)
sh = P.part('shield', Sheet(grad=.35, noise=.06).ell(.15, .15, .85, .85, .12).ell(.4, .4, .6, .6, -.2), SHELL, parent='arm_R', pivot=(-.42, -.1, S - .24), island=(26, 26))
tube(sh, [((-.46, -.06, S - .24), 0), ((-.46, -.08, S - .24), .21, .21), ((-.46, -.11, S - .24), .22, .22), ((-.46, -.15, S - .24), .16, .16), ((-.46, -.17, S - .24), 0)], n=10)
P.finish(describe='wheel sentry, sentry robot balanced on one big wheel in a forked mudguard, tall egg-shaped body with a belt of vents, small domed head with a glowing visor slot and an aerial, gun arm with a stubby barrel, round shield arm',
         tags=['robot', 'sentry', 'sentry robot', 'unicycle', 'wheel', 'machine', 'droid', 'security', 'sci-fi', 'factory', 'space', 'city', 'monster', 'enemy'], solid=[.9, 1.8, .7],
         made_for='sci-fi, factory and city levels: a rolling patrol robot', rig='rigid_parts', offcentre=True)
