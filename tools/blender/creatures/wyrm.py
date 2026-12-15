# BOSS wyrm (about 4 m long): a long scaled dragon-like beast low on four short clawed legs, a thick body, a long
# rising neck, a wedge head with two swept-back horns, glowing eyes and a hinged toothed jaw, a row of back spines from
# neck to tail, a long tapering tail, two big bat-like wings (separate parts hinged at the shoulders, membranes with
# scalloped edges between finger bones). Faces -Y; every part pivots at its joint.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('wyrm', 'enemy', tex=(256, 256), budget=(600, 1500))
SCALE, WING, HORN, SPINE = '#3e6a4a', '#5a3e5e', '#d8ccb0', '#24382a'
sc = lambda: dict(size=3.0, round_=.3, grad=.1, ops=Sheet().rect(0, 0, .13, 1, .22).rect(.87, 0, 1, 1, .22).ops)
b = P.part('body', 'scales', SCALE, pivot=(0, 0, .88), island=(80, 70), **sc())
tube(b, [((0, -.82, 1.02), .3, .33), ((0, -.6, .98), .52, .55), ((0, -.2, .94), .6, .6), ((0, .25, .9), .5, .5), ((0, .68, .84), .33, .35)], n=10, up=(0, 0, 1))
nk = P.part('neck', 'scales', SCALE, parent='body', pivot=(0, -.72, .98), island=(40, 50), **sc())
tube(nk, [((0, -.72, 1.02), .33, .36), ((0, -1.0, 1.22), .25, .27), ((0, -1.28, 1.44), .2, .21), ((0, -1.48, 1.58), .18, .18)], n=8, up=(0, 0, 1))
HP = Vector((0, -1.48, 1.58))
h = P.part('head', 'scales', SCALE, parent='neck', pivot=HP, island=(44, 36), **sc())
tube(h, [((0, -1.42, 1.62), .19, .2), ((0, -1.58, 1.68), .26, .23), ((0, -1.74, 1.66), .21, .17), ((0, -1.86, 1.6), .14, .11), ((0, -2.06, 1.56), .12, .09), ((0, -2.16, 1.54), .1, .075), ((0, -2.2, 1.53), .06, .045), ((0, -2.21, 1.53), 0)], n=8, up=(0, 0, 1))
for sg in (-1, 1): tube(h, [((sg * .055, -2.13, 1.6), .03), ((sg * .06, -2.17, 1.62), .025), ((sg * .06, -2.19, 1.61), 0)], n=4)   # nostril knobs
beam(h, (-.2, -1.72, 1.78), (.2, -1.72, 1.78), .08, .06)   # brow ridge
hn = P.part('horns', Sheet(grad=.4, noise=.08, round_=.3).line(0, .3, 1, .3, -.2, 1).line(0, .6, 1, .6, -.2, 1), HORN, parent='head', pivot=HP, island=(14, 30))
for sg in (-1, 1):
    tube(hn, [((sg * .12, -1.6, 1.78), .075), ((sg * .19, -1.42, 1.92), .055), ((sg * .24, -1.18, 2.02), .03), ((sg * .26, -1.0, 2.04), 0)], n=5)
eyes(P, 'head', [(sg * .19, -1.75, 1.71) for sg in (-1, 1)], .04, normal=(.6, -1, .3), tint='#ffcc30', n=5, ry=.018)
J = Vector((0, -1.6, 1.52))
j = P.part('jaw', 'scales', SCALE, parent='head', pivot=J, island=(24, 20), **sc())
tube(j, [((0, -1.58, 1.52), .18, .08), ((0, -1.85, 1.47), .14, .065), ((0, -2.08, 1.45), .09, .045), ((0, -2.14, 1.45), 0)], n=6, up=(0, 0, 1))
te = P.part('teeth', 'bone', HORN, parent='jaw', pivot=J, island=(10, 8), cracks=0)
for k in range(4):
    for sg in (-1, 1):
        y = -1.72 - k * .09; w = .12 - k * .015; tube(te, [((sg * w, y, 1.5), .017), ((sg * w, y - .005, 1.58), 0)], n=3)
P.K.pose_part('jaw', 16)
sp = P.part('spines', Sheet(grad=.4, noise=.06, round_=.2), SPINE, parent='body', pivot=(0, 0, 1.3), island=(20, 20))
for y, z, hgt in ((-1.12, 1.62, .12), (-.85, 1.45, .15), (-.55, 1.5, .2), (-.25, 1.52, .24), (.05, 1.47, .24), (.35, 1.36, .2), (.62, 1.16, .15)):
    tube(sp, [((0, y, z - .02), .03, .09), ((0, y + .08, z + hgt), 0)], n=4)
tl = P.part('tail', 'scales', SCALE, parent='body', pivot=(0, .68, .8), island=(30, 70), **sc())
tube(tl, [((0, .64, .84), .34, .36), ((0, 1.05, .72), .23, .24), ((0, 1.45, .56), .12, .12), ((0, 1.8, .42), .045, .045), ((0, 1.98, .38), 0)], n=8, up=(0, 0, 1))
CL = lambda: Sheet(grad=.3, noise=.08, round_=.3).rect(0, .86, 1, 1, -.4)
fl = P.part('leg_FL', CL(), SCALE, parent='body', pivot=(.62, -.45, .82), island=(16, 36))
tube(fl, [((.55, -.45, .95), .28, .3), ((.62, -.52, .58), .21, .21), ((.66, -.55, .44), .17, .17), ((.67, -.5, .14), .14, .14), ((.67, -.62, .05), .14, .08), ((.66, -.76, 0), 0)], n=6)
rl = P.part('leg_RL', CL(), SCALE, parent='body', pivot=(.62, .35, .8), island=(16, 36))
tube(rl, [((.55, .35, .92), .32, .36), ((.64, .47, .56), .24, .24), ((.67, .42, .42), .17, .17), ((.67, .3, .16), .14, .14), ((.67, .2, .05), .14, .08), ((.66, .06, 0), 0)], n=6)
P.mirror('leg_FL', 'leg_FR'); P.mirror('leg_RL', 'leg_RR')
A = Vector((.3, -.35, 1.42)); B = Vector((.95, -.15, 2.15)); C = Vector((1.75, 0, 1.92)); D = Vector((1.62, .32, 1.25)); E = Vector((1.12, .5, .98)); F = Vector((.25, .35, 1.12))
m1 = Vector((1.48, .12, 1.55)); m2 = Vector((1.25, .38, 1.2)); m3 = Vector((.7, .38, 1.15))
wm = P.part('wing_L', Sheet(grad=.25, noise=.1).line(.05, .95, .95, .55, -.22, 1.5).line(.05, .95, .7, .1, -.22, 1.5).line(.05, .95, .4, .05, -.22, 1.5), WING, parent='body', pivot=A, island=(56, 48))
fan = [B, C, m1, D, m2, E, m3, F]
for a, c in zip(fan, fan[1:]):
    tri(wm, [A, a, c]); tri(wm, [A, c, a])
wb = P.part('wingbone_L', Sheet(grad=.3, noise=.08, round_=.3), SPINE, parent='wing_L', pivot=A, island=(12, 40))
tube(wb, [(A, .06), (B, .04), (C + (C - B) * .06, 0)], n=5)
for t_ in (D, E): tube(wb, [(B, .025), (t_, 0)], n=3)
P.mirror('wing_L', 'wing_R'); P.mirror('wingbone_L', 'wingbone_R', 'wing_R')
P.finish(describe='wyrm boss, long scaled dragon-like beast low on four short clawed legs, long rising neck, wedge head with two swept-back horns, glowing eyes and an open toothed jaw, row of back spines, long tapering tail, two big bat-like wings',
         tags=['wyrm', 'dragon', 'drake', 'boss', 'beast', 'reptile', 'winged', 'flying', 'fire', 'cave', 'mountain', 'castle', 'fantasy', 'monster', 'enemy'],
         solid=[1.2, 1.6, 3.6], made_for='cave, mountain and castle levels: a big final boss', rig='rigid_parts')
