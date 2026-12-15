# Imp: a small wiry demon, a round pot belly on skinny limbs, a big head with a pointed chin, two curved horns sweeping
# back, glowing slanted eyes and a toothy grin, two small bat wings on its back (separate parts hinged at the shoulder
# blades, membranes with scalloped edges between thin finger bones), a long thin tail ending in a spade.
# humanoid() parts unposed, origins at the joints; faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('imp', 'enemy', tex=(256, 128), budget=(500, 900))
SKIN, HORN, WING = '#b0402e', '#2c2422', '#6a2a2a'
skin_m = Sheet(grad=.25, noise=.12, round_=.3)
d = P.humanoid(dict(skin=SKIN), dict(skin=skin_m, torso=Sheet(grad=.2, noise=.12).ell(.08, .1, .42, .55, .1).rect(.72, .1, .78, .9, -.15)),
               crotch=.66, waist=.86, chest=1.05, sh=1.18, neck_top=1.25, knee=(.1, .36), ankle=(.1, .08), elbow=(.25, .93), wrist=(.28, .68), hipx=.09,
               pelvis=(.14, .11), chestr=(.15, .11), shr=(.16, .09), waistr=(.17, .15), arm=(.035, .03, .025), hand=(.11, .045, .022),
               leg=(.06, .045, .035), calf=.045, foot=(.2, .055, .045), limb_n=6, shx=.18)
NT = d['neck_top']
h = P.part('head', Sheet(grad=.3, noise=.12, round_=.3).ell(.15, .5, .35, .72, -.14), SKIN, pivot=(0, 0, NT), parent='neck', island=(60, 44))
ball(h, (0, .01, NT + .18), .17, .155, .165, n=9, rows=5)                                                                          # skull
tube(h, [((0, -.03, NT + .12), .11, .08), ((0, -.1, NT + .06), .08, .05), ((0, -.13, NT + .0), .03, .025), ((0, -.135, NT - .03), 0)], n=6, up=(0, -1, 0))   # pointed chin
tube(h, [((0, -.13, NT + .19), .025, .022), ((0, -.17, NT + .14), .02, .016), ((0, -.165, NT + .12), 0)], n=4, up=(0, 0, 1))      # snub nose
for sg in (-1, 1):   # pointed ears
    tube(h, [((sg * .13, .0, NT + .17), .02, .045), ((sg * .2, .03, NT + .2), .012, .03), ((sg * .27, .07, NT + .24), 0)], n=4, up=(0, -1, 0), phase=0)
hn = P.part('horns', Sheet(grad=.35, noise=.08, round_=.3).line(0, .3, 1, .3, -.2, 1).line(0, .6, 1, .6, -.2, 1), HORN, pivot=(0, 0, NT + .25), parent='head', island=(16, 30))
for sg in (-1, 1):
    tube(hn, [((sg * .07, -.03, NT + .27), .035), ((sg * .11, .0, NT + .37), .026), ((sg * .13, .08, NT + .44), .016), ((sg * .12, .17, NT + .46), 0)], n=5)
eyes(P, 'head', [(sg * .058, -.148, NT + .2) for sg in (-1, 1)], .03, normal=(.4, -1, .15), tint='#ffd030', n=6, ry=.017)
mo = P.part('mouth', Sheet(grad=.3, noise=.04), '#2a1012', pivot=(0, 0, NT), parent='head', island=(10, 8), edge=0)
mo.face([(-.075, -.125, NT + .125), (-.03, -.145, NT + .095), (.03, -.145, NT + .095), (.075, -.125, NT + .125), (.04, -.138, NT + .075), (-.04, -.138, NT + .075)],
        [(0, 1), (.3, 1), (.7, 1), (1, 1), (.7, 0), (.3, 0)])
te = P.part('teeth', 'bone', '#ece2c0', pivot=(0, 0, NT), parent='head', island=(10, 6), cracks=0)
for k in range(4):
    x = -.036 + .024 * k; tri(te, [(x - .011, -.15, NT + .097), (x + .011, -.15, NT + .097), (x, -.152, NT + .072)])
# bat wing on the left shoulder blade: thin bones and a scalloped membrane, both faces
A = Vector((.06, .1, 1.13)); B = Vector((.28, .2, 1.33)); C = Vector((.52, .24, 1.26)); D = Vector((.46, .25, 1.02)); E = Vector((.3, .21, .95)); F = Vector((.07, .11, .96))
m1 = Vector((.44, .25, 1.16)); m2 = Vector((.37, .23, 1.03)); m3 = Vector((.2, .17, 1.0))
wm = P.part('wing_L', Sheet(grad=.2, noise=.08).line(.1, .9, .9, .5, -.2, 1).line(.1, .9, .7, .2, -.2, 1), WING, pivot=A, parent='torso', island=(36, 30))
fan = [B, C, m1, D, m2, E, m3, F]
for a, b in zip(fan, fan[1:]):
    tri(wm, [A, a, b]); tri(wm, [A, b, a])
wb = P.part('wingbone_L', Sheet(grad=.3, noise=.08), HORN, pivot=A, parent='wing_L', island=(10, 24))
tube(wb, [(A, .02), (B, .016), (C + (C - B) * .08, 0)], n=4)
for t_ in (D, E): tube(wb, [(B, .012), (t_, 0)], n=3)
P.mirror('wing_L', 'wing_R', 'torso'); P.mirror('wingbone_L', 'wingbone_R', 'wing_R')
tl = P.part('tail', Sheet(grad=.3, noise=.1, round_=.3), SKIN, pivot=(0, .1, d['crotch'] + .12), parent='hips', island=(12, 40))
tube(tl, [((0, .09, d['crotch'] + .12), .032), ((0, .26, d['crotch'] + .02), .024), ((0, .40, d['crotch'] - .2), .017), ((0, .48, d['crotch'] - .36), .013), ((0, .53, d['crotch'] - .42), .01)], n=5)
sp = P.part('tail_tip', Sheet(grad=.3, noise=.08).line(.5, 0, .5, 1, -.2, 1), HORN, pivot=(0, .53, d['crotch'] - .42), parent='tail', island=(10, 10))
tube(sp, [((0, .52, d['crotch'] - .42), .012, .01), ((0, .6, d['crotch'] - .44), .095, .016), ((0, .72, d['crotch'] - .46), 0)], n=4, up=(0, 0, 1))
P.scale(.68)
P.finish(describe='imp, small wiry demon with a round pot belly on skinny limbs, big head with a pointed chin, two curved horns sweeping back, pointed ears, glowing slanted eyes, toothy grin, small bat wings on its back, long thin tail with a spade tip',
         tags=['imp', 'demon', 'devil', 'fiend', 'humanoid', 'winged', 'horns', 'hell', 'fire', 'dungeon', 'fantasy', 'monster', 'enemy'], solid=[.5, .9, .4],
         made_for='dungeon, fire and hell levels: a small fast flying pest', rig='humanoid', offcentre=True)
