# Wolf: lean deep-chested body with a raised ruff over the shoulders and a tucked belly, long wedge head with a
# stepped brow, narrow muzzle, dark nose and tall pointed ears, a hinged lower jaw with two pale fangs up and two down,
# glowing slanted eyes, long legs with a backward hock on the hind legs, a bushy tail hanging low.
# Rigid parts with origins at the joints; faces -Y.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('wolf', 'enemy', tex=(128, 128), budget=(300, 600))
FUR = '#6e6a66'
b = P.part('body', 'fur', FUR, island=(70, 60), length=2.4, round_=.4, grad=.0, dense=.9,
           ops=Sheet().ell(.36, .05, .64, .9, -.2).rect(0, 0, .14, 1, .16).rect(.86, 0, 1, 1, .16).ops)   # dark saddle, pale belly
# rump (+Y) to the neck; centre z and half width, half height; the ruff makes the chest and shoulders deep
tube(b, [((0, .55, .70), .07, .08), ((0, .46, .70), .14, .15), ((0, .30, .68), .155, .17), ((0, .06, .69), .13, .15),
         ((0, -.18, .69), .165, .21), ((0, -.36, .70), .17, .24), ((0, -.50, .80), .15, .20), ((0, -.60, .92), .1, .12)],
     n=8, up=(0, 0, 1), cap0=FULL)
NK = Vector((0, -.62, .95))
h = P.part('head', 'fur', FUR, pivot=NK, parent='body', island=(44, 36), length=1.6, round_=.25, grad=.1)
HS, HM = (0, 0, 1, .6), (0, .6, 1, 1)
P.paint['head'][0][0] = list(HS); P.area('head', HM, 'fur', length=1.0, round_=.35, grad=-.2, ops=Sheet().rect(0, 0, .22, 1, .2).rect(.78, 0, 1, 1, .2).rect(0, .8, 1, 1, -.25).ops)
tube(h, [((0, -.56, .97), .07, .07), ((0, -.62, 1.0), .12, .12), ((0, -.72, 1.0), .12, .11), ((0, -.80, .98), .09, .08)], n=6, up=(0, 0, 1), rect=HS, cap0=FULL)
tube(h, [((0, -.80, .975), .085, .075), ((0, -.88, .955), .055, .05), ((0, -.97, .945), .04, .038), ((0, -1.0, .945), 0)], n=6, up=(0, 0, 1), rect=HM)
for sg in (-1, 1):   # tall ears: a flat three-sided cone leaning back a little
    tube(h, [((sg * .075, -.66, 1.07), .045, .025), ((sg * .085, -.63, 1.16), .025, .014), ((sg * .09, -.61, 1.24), 0)], n=3, phase=0, rect=sub(HS, .4, .7, .6, 1))
nz_ = P.part('nose', Sheet(grad=.4, noise=.05).ell(.2, .5, .5, .8, .35), '#1a1816', parent='head', pivot=NK, island=(8, 8), edge=0)
tube(nz_, [((0, -.975, .962), .03, .022), ((0, -1.012, .955), .02, .015), ((0, -1.02, .95), 0)], n=5, up=(0, 0, 1))
eyes(P, 'head', [(sg * .083, -.775, 1.005) for sg in (-1, 1)], .04, normal=(.55, -1, .25), tint='#ffd23a', ry=.018, n=5)
J = Vector((0, -.74, .93))
j = P.part('jaw', 'fur', FUR, pivot=J, parent='head', island=(20, 16), length=1.0, round_=.3, grad=-.15)
tube(j, [((0, -.72, .925), .06, .03), ((0, -.84, .905), .045, .026), ((0, -.95, .9), .03, .02), ((0, -.97, .9), 0)], n=5, up=(0, 0, 1), cap0=FULL)
t = P.part('teeth', 'bone', '#ece6d4', parent='head', pivot=NK, island=(10, 8), cracks=0)
for sg in (-1, 1):
    tube(t, [((sg * .03, -.935, .93), .011, .011), ((sg * .03, -.94, .895), 0)], n=3)          # upper fangs pointing down
    tube(t, [((sg * .022, -.925, .912), .009, .009), ((sg * .022, -.928, .94), 0)], n=3)       # lower fangs pointing up
P.K.pose_part('jaw', 14)
# legs: front ones straight, hind ones with the stifle forward and the hock back; each a tube of 5 corners
fl = P.part('leg_FL', 'fur', FUR, pivot=(.11, -.34, .74), parent='body', island=(14, 40), length=1.4, round_=.4)
tube(fl, [((.11, -.34, .80), .075, .085), ((.115, -.32, .5), .052, .06), ((.115, -.34, .2), .035, .04), ((.115, -.36, .06), .036, .044),
          ((.115, -.42, .025), .04, .025), ((.115, -.46, .02), 0)], n=5)
rl = P.part('leg_RL', 'fur', FUR, pivot=(.12, .38, .72), parent='body', island=(14, 40), length=1.4, round_=.4)
tube(rl, [((.12, .38, .80), .09, .14), ((.13, .34, .62), .085, .12), ((.13, .30, .44), .055, .065), ((.13, .44, .22), .035, .04), ((.125, .40, .06), .034, .042),
          ((.125, .34, .025), .04, .025), ((.125, .30, .02), 0)], n=5)
P.mirror('leg_FL', 'leg_FR'); P.mirror('leg_RL', 'leg_RR')
tl = P.part('tail', 'fur', FUR, pivot=(0, .54, .72), parent='body', island=(16, 30), length=1.6, round_=.3)
tube(tl, [((0, .52, .74), .045, .045), ((0, .64, .70), .085, .08), ((0, .76, .56), .095, .085), ((0, .82, .40), .055, .05), ((0, .84, .30), 0)], n=5, up=(0, -1, 0))
P.finish(describe='wolf, lean deep-chested four-legged beast with a raised ruff, tucked belly, long wedge head with tall pointed ears, narrow muzzle, open jaw with fangs, glowing eyes, long legs with backward hocks, bushy low tail',
         tags=['wolf', 'dog', 'beast', 'animal', 'canine', 'predator', 'forest', 'monster', 'enemy'], solid=[.4, 1.0, 1.6],
         made_for='any level: a fast forest predator', rig='rigid_parts')
