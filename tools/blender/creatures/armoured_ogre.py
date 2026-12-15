# BOSS armoured ogre (about 3 m): a huge fat giant with a round sagging pot belly, thick limbs and a small head with
# a double chin, a riveted iron cap helmet with a nose guard, a heavy brow and small glowing eyes, an iron breastplate
# strapped across the upper chest, round iron shoulder plates, iron bracers and knee guards, a skirt of iron-studded
# leather strips, a huge wooden club studded with iron spikes in the right fist. Not the orc brute (hunched, tusked,
# lean waist). humanoid() parts unposed, origins at the joints; faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
import _common as CR
P = RProp('armoured_ogre', 'enemy', tex=(256, 256), budget=(600, 1500))
SKIN, IRON, LEATHER, WOOD = '#b09a72', '#6c6e72', '#5a4030', '#7a5634'
iron = Sheet(grad=.35, noise=.08, round_=.3, streak=.1).line(0, .15, 1, .15, -.3, 1).line(0, .85, 1, .85, .2, 1)
d = P.humanoid(dict(skin=SKIN, hips=LEATHER), dict(skin=Sheet(grad=.25, noise=.12, round_=.3), torso=Sheet(grad=.2, noise=.12).ell(.08, .05, .42, .5, .08).rect(.72, .1, .78, .9, -.15), hips='hide'),
               crotch=.62, waist=.88, chest=1.12, sh=1.3, neck_top=1.37, chestr=(.3, .24), shr=(.34, .2), waistr=(.4, .36), pelvis=(.31, .25), shx=.38,
               neckr=.1, arm=(.1, .09, .085), elbow=(.48, .98), wrist=(.52, .66), hand=(.17, .1, .065), hipx=.17, leg=(.13, .11, .095), calf=.11,
               knee=(.18, .34), ankle=(.18, .09), foot=(.3, .12, .08), hunch=.05, limb_n=7, torso_n=10)
NT = d['neck_top']; Y = -.08
h = P.part('head', Sheet(grad=.3, noise=.12, round_=.3).ell(.15, .4, .4, .62, -.15), SKIN, pivot=(0, Y, NT), parent='neck', island=(44, 40))
ball(h, (0, Y, NT + .13), .14, .14, .15, n=9, rows=5)
tube(h, [((0, Y - .02, NT + .02), .15, .1), ((0, Y - .07, NT - .01), .12, .08), ((0, Y - .1, NT + .01), .06, .04)], n=8, up=(0, 0, 1))   # double chin
tube(h, [((0, Y - .13, NT + .14), .03, .03), ((0, Y - .17, NT + .1), .035, .025), ((0, Y - .165, NT + .08), 0)], n=5)   # fat nose
beam(h, (-.11, Y - .13, NT + .19), (.11, Y - .13, NT + .19), .045, .04)
eyes(P, 'head', [(sg * .055, Y - .14, NT + .155) for sg in (-1, 1)], .022, normal=(.3, -1, .1), tint='#ffb030', n=5)
mo = P.part('mouth', Sheet(grad=.3, noise=.06).rect(0, .6, 1, .75, .3), '#2a1414', pivot=(0, Y, NT), parent='head', island=(10, 8), edge=0)
mo.face([Vector(q) for q in ((-.07, Y - .12, NT + .07), (.07, Y - .12, NT + .07), (.05, Y - .135, NT + .04), (-.05, Y - .135, NT + .04))])
hm = P.part('helmet', iron.grid(.05, .2, .95, .3, 10, 1, .25, .2, .5), IRON, parent='head', pivot=(0, Y, NT + .2), island=(40, 28))
ball(hm, (0, Y, NT + .13), .155, .155, .165, n=10, rows=3, a0=15, a1=90)
beam(hm, (0, Y - .16, NT + .2), (0, Y - .175, NT + .08), .035, .02)   # nose guard
bp = P.part('breastplate', iron, IRON, parent='torso', pivot=(0, 0, d['chest']), island=(50, 30))
hu = d['hunch']
lathe(bp, [(d['chest'] - .08, .33, .27, (0, -hu * .4)), (d['chest'] + .1, .34, .26, (0, -hu * .7)), (d['sh'] - .02, .33, .2, (0, -hu)), (d['sh'] + .03, .2, .14, (0, -hu))], n=10)
CR.shoulder_pad(P.K, d, IRON, k=1.12); P.adopt('pad_L', IRON, iron); P.mirror('pad_L', 'pad_R', 'uparm_R')
br = P.part('bracer_L', iron, IRON, parent='forearm_L', pivot=d['elbow'] + (0,), island=(20, 20))
ex, ez = d['elbow']; wx, wz = d['wrist']; yy = -hu
tube(br, [((ex + (wx - ex) * .3, yy, ez + (wz - ez) * .3), .11, .11), ((ex + (wx - ex) * .9, yy - .01, ez + (wz - ez) * .9), .1, .1)], n=7)
P.K.parts['bracer_L'].pivot = Vector((ex, yy, ez)); P.mirror('bracer_L', 'bracer_R', 'forearm_R')
kg = P.part('knee_L', iron, IRON, parent='shin_L', pivot=(d['knee'][0], 0, d['knee'][1]), island=(18, 18))
ball(kg, (d['knee'][0], -.08, d['knee'][1]), .12, .08, .12, n=7, rows=3)
tube(kg, [((d['knee'][0], 0, d['knee'][1] - .06), .135, .13), ((d['ankle'][0], .005, d['ankle'][1] + .14), .12, .12)], n=7)   # greave
P.mirror('knee_L', 'knee_R', 'shin_R')
kt = P.part('kilt', Sheet(grad=.3, noise=.1).line(.2, 0, .2, 1, -.25, 1).line(.4, 0, .4, 1, -.25, 1).line(.6, 0, .6, 1, -.25, 1).line(.8, 0, .8, 1, -.25, 1).grid(.05, .7, .95, .9, 8, 1, .3, .2, .3), LEATHER, parent='hips', pivot=(0, 0, d['crotch'] + .1), island=(36, 24))
pw, pd = d['pelvis']; z0 = d['crotch'] + .16
for k in range(10):
    a0, a1 = 2 * math.pi * k / 10, 2 * math.pi * (k + .85) / 10; o = lambda a, r: Vector((math.sin(a) * (pw + r), -math.cos(a) * (pd + r), 0))
    f = [o(a0, .03) + Vector((0, 0, z0)), o(a1, .03) + Vector((0, 0, z0)), o(a1, .07) + Vector((0, 0, z0 - .3)), o(a0, .07) + Vector((0, 0, z0 - .3))]; quad(kt, f); quad(kt, f[::-1])
hl = d['hand'][0]; F = Vector((-wx, -hu - .03, wz - hl * .55)); dc = Vector((0, -1, .55)).normalized()
cl = P.part('club', 'bark', WOOD, parent='hand_R', pivot=(-wx, -hu, wz), island=(24, 56), round_=.3)
rnd = random.Random(4)
tube(cl, [(F - dc * .12, .04), (F + dc * .25, .05), (F + dc * .6, .12), (F + dc * .85, .16), (F + dc * .98, .12), (F + dc * 1.04, 0)], n=7, mul=[1 + rnd.uniform(-.12, .12) for _ in range(7)])
st = P.part('studs', 'metal', IRON, parent='club', pivot=F, island=(12, 12))
for k in range(9):
    t = .55 + .4 * (k // 3) / 2; a = 2 * math.pi * (k % 3) / 3 + k; c = F + dc * t; r = .12 + .04 * (1 - abs(t - .85) * 3)
    n_ = Vector((math.cos(a), 0, 0)) + dc.cross(Vector((1, 0, 0))) * math.sin(a); n_.normalize()
    tube(st, [(c + n_ * (r - .02), .035), (c + n_ * (r + .1), 0)], n=4)
P.scale(1.72)
P.finish(describe='armoured ogre boss, huge fat giant with a round sagging pot belly, small head with a double chin under a riveted iron cap helmet with nose guard, iron breastplate, round shoulder plates, iron bracers and knee guards, studded leather strip skirt, huge spiked wooden club',
         tags=['ogre', 'armoured ogre', 'giant', 'boss', 'brute', 'troll', 'humanoid', 'club', 'armor', 'cave', 'castle', 'mountain', 'fantasy', 'monster', 'enemy'], solid=[1.6, 2.9, 1.1],
         made_for='cave, castle and mountain levels: a slow heavy boss with a club', rig='humanoid', offcentre=True)
