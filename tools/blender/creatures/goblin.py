# Goblin: a small hunched green humanoid with a big head, long pointed ears sweeping out and back, a long hooked
# nose, a heavy brow over glowing yellow eyes, a wide dark grin with a row of pointed teeth, skinny arms with big
# hands, a ragged loincloth and a knobbly wooden club held forward. humanoid() parts with origins at the joints.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
import _common as CR
P = RProp('goblin', 'enemy', tex=(256, 128), budget=(700, 1000))
SKIN = '#6c9a3c'
skin_m = Sheet(grad=.25, noise=.12, round_=.3)
d = P.humanoid(dict(skin=SKIN), dict(skin=skin_m, torso=Sheet(grad=.2, noise=.12).rect(.2, .55, .3, .9, -.12).ell(.05, .3, .45, .55, .08).rect(.72, .1, .78, .9, -.15)),
               crotch=.6, waist=.8, chest=1.02, sh=1.17, neck_top=1.25, knee=(.12, .33), ankle=(.125, .08), elbow=(.28, .9), wrist=(.32, .64), hipx=.11,
               pelvis=(.18, .12), hunch=.1, chestr=(.18, .13), shr=(.18, .1), waistr=(.13, .1), arm=(.042, .036, .03), hand=(.13, .055, .026),
               leg=(.07, .055, .042), calf=.05, foot=(.27, .065, .055), limb_n=6)
NT = d['neck_top']; Y = -d['hunch'] * 1.4
h = P.part('head', Sheet(grad=.3, noise=.12, round_=.3).ell(.15, .45, .35, .7, -.12), SKIN, pivot=(0, Y, NT), parent='neck', island=(60, 44))
ball(h, (0, Y + .0, NT + .17), .165, .155, .16, n=9, rows=5)                                                                     # skull
tube(h, [((0, Y - .04, NT + .04), .1, .06), ((0, Y - .1, NT + .05), .1, .06), ((0, Y - .14, NT + .07), .075, .045)], n=6, up=(0, 0, 1), cap1=FULL)   # jaw and cheeks
tube(h, [((0, Y - .12, NT + .2), .028, .03), ((0, Y - .2, NT + .15), .026, .024), ((0, Y - .25, NT + .1), .016, .016), ((0, Y - .24, NT + .07), 0)], n=5, up=(0, 0, 1))   # hooked nose
beam(h, (-.11, Y - .11, NT + .225), (.11, Y - .11, NT + .225), .04, .035)                                                     # heavy brow
ea = P.part('ears', Sheet(grad=.2, noise=.1).line(.1, .5, .9, .5, -.2, 1), SKIN, pivot=(0, Y, NT), parent='head', island=(30, 12))
for sg in (-1, 1):
    tube(ea, [((sg * .14, Y + .02, NT + .17), .025, .07), ((sg * .28, Y + .06, NT + .23), .02, .055), ((sg * .44, Y + .13, NT + .3), 0)], n=4, up=(0, -1, 0), phase=0)
eyes(P, 'head', [(sg * .058, Y - .13, NT + .183) for sg in (-1, 1)], .032, normal=(.4, -1, .1), tint='#ffe030', n=6, ry=.02)
mo = P.part('mouth', Sheet(grad=.3, noise=.04), '#2a1214', pivot=(0, Y, NT), parent='head', island=(10, 8), edge=0)
mo.face([(-.08, Y - .118, NT + .075), (-.04, Y - .14, NT + .065), (.04, Y - .14, NT + .065), (.08, Y - .118, NT + .075), (.05, Y - .135, NT + .035), (-.05, Y - .135, NT + .035)],
        [(0, 1), (.3, 1), (.7, 1), (1, 1), (.7, 0), (.3, 0)])
te = P.part('teeth', 'bone', '#ece2c0', pivot=(0, Y, NT), parent='head', island=(10, 6), cracks=0)
for k in range(5):
    x = -.048 + .024 * k; tri(te, [(x - .01, Y - .145, NT + .066), (x + .01, Y - .145, NT + .066), (x, Y - .147, NT + .045)])
lc = CR.loincloth(P.K, d, '#7a5a3a', drop=.2); P.adopt('loincloth', '#7a5a3a', 'hide')
# club in the right fist, pointing forward and up
wx, wz = d['wrist']; hl = d['hand'][0]; F = Vector((-wx, -.03 - d['hunch'], wz - hl * .55))
c = P.part('club', 'bark', '#8a5a32', pivot=(-wx, -d['hunch'], wz), parent='hand_R', island=(20, 40), round_=.3)
dirc = Vector((0, -1, .7)).normalized(); rnd = random.Random(2)
tube(c, [(F - dirc * .08, .022), (F + dirc * .2, .03), (F + dirc * .4, .075), (F + dirc * .55, .095), (F + dirc * .64, .075), (F + dirc * .69, 0)], n=6,
     mul=[1 + rnd.uniform(-.2, .2) for _ in range(6)])
K = P.K   # hunched, knees bent, head up to look ahead
K.pose_part('torso', 20); K.pose_part('neck', -8); K.pose_part('head', -12)
for s_ in ('_L', '_R'): K.pose_part('thigh' + s_, -22); K.pose_part('shin' + s_, 30); K.pose_part('foot' + s_, -8); K.pose_part('uparm' + s_, -10); K.pose_part('forearm' + s_, -15)
P.scale(.8)
P.finish(describe='goblin, small hunched humanoid with a big head, long pointed ears sweeping out, long hooked nose, heavy brow over glowing eyes, wide grin with pointed teeth, skinny arms with big hands, ragged loincloth, wooden club held forward',
         tags=['goblin', 'gremlin', 'imp', 'humanoid', 'green', 'club', 'cave', 'forest', 'dungeon', 'monster', 'enemy'], solid=[.6, 1.1, .5],
         made_for='any level: a small sneaky melee enemy', rig='humanoid', offcentre=True)
