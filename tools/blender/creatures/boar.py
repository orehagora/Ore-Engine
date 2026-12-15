# Boar: a heavy wild pig, a massive humped front with a bristly mane ridge along the spine, a lean rump, a long wedge
# head ending in a flat round snout disc, small glowing eyes, short pointed ears, a hinged lower jaw with two big pale
# tusks curving up, short sturdy legs with dark hooves, a thin tail. Faces -Y; parts pivot at their joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('boar', 'enemy', tex=(128, 128), budget=(300, 900))
HIDE, MANE, SNOUT, TUSK = '#6a5040', '#2c221c', '#b88a78', '#ece2c8'
b = P.part('body', 'fur', HIDE, island=(70, 60), length=1.8, round_=.4, grad=.1, dense=1.1, pivot=(0, 0, .6),
           ops=Sheet().rect(0, 0, .15, 1, .14).rect(.85, 0, 1, 1, .14).ell(.35, .3, .65, .95, -.12).ops)
tube(b, [((0, .56, .56), .07, .07), ((0, .5, .58), .19, .2), ((0, .3, .6), .24, .25), ((0, .02, .66), .28, .32), ((0, -.24, .69), .29, .35),
         ((0, -.42, .63), .22, .27), ((0, -.5, .61), .14, .17)], n=8, up=(0, 0, 1), cap0=FULL)
mn = P.part('mane', 'fur', MANE, parent='body', pivot=(0, 0, .95), island=(14, 40), length=2.5, round_=.2, dense=1.4)
tube(mn, [((0, .36, .84), .0), ((0, .3, .87), .03, .04), ((0, .1, .97), .04, .07), ((0, -.1, 1.02), .045, .09), ((0, -.28, 1.03), .045, .09), ((0, -.42, .95), .035, .06), ((0, -.5, .86), 0)], n=6, up=(0, 0, 1))   # bristle crest
NK = Vector((0, -.5, .62))
h = P.part('head', 'fur', HIDE, parent='body', pivot=NK, island=(44, 36), length=1.4, round_=.3, grad=.1)
tube(h, [((0, -.47, .63), .15, .18), ((0, -.6, .61), .14, .16), ((0, -.72, .53), .1, .1), ((0, -.86, .45), .07, .07), ((0, -.92, .43), .065, .065)], n=7, up=(0, 0, 1))
for sg in (-1, 1):
    tube(h, [((sg * .09, -.56, .74), .04, .02), ((sg * .14, -.53, .82), .025, .012), ((sg * .16, -.5, .88), 0)], n=3, up=(0, -1, 0), phase=0)
nz = P.part('snout', Sheet(grad=.2, noise=.06).ell(.25, .35, .45, .6, -.5).ell(.55, .35, .75, .6, -.5), SNOUT, parent='head', pivot=NK, island=(10, 10), edge=0)
disc(nz, (0, -.925, .43), .068, (0, -1, 0), n=8)
eyes(P, 'head', [(sg * .095, -.68, .62) for sg in (-1, 1)], .022, normal=(.8, -.5, .2), tint='#ff4a20', n=5)
J = Vector((0, -.6, .5))
j = P.part('jaw', 'fur', HIDE, parent='head', pivot=J, island=(20, 16), length=1.0, round_=.3, grad=-.15)
tube(j, [((0, -.58, .51), .08, .04), ((0, -.75, .43), .06, .03), ((0, -.86, .39), .04, .02), ((0, -.88, .39), 0)], n=5, up=(0, 0, 1))
t = P.part('tusks', 'bone', TUSK, parent='jaw', pivot=J, island=(10, 14), cracks=0)
for sg in (-1, 1):
    tube(t, [((sg * .055, -.8, .41), .022), ((sg * .11, -.86, .47), .017), ((sg * .12, -.84, .55), .01), ((sg * .1, -.79, .6), 0)], n=4)
LEG = lambda: Sheet(grad=-.2, noise=.08).rect(0, .87, 1, 1, -.55)
fl = P.part('leg_FL', LEG(), HIDE, parent='body', pivot=(.15, -.33, .55), island=(14, 34))
tube(fl, [((.15, -.33, .62), .09, .1), ((.15, -.31, .36), .06, .07), ((.155, -.33, .14), .045, .05), ((.155, -.35, .05), .05, .05), ((.155, -.36, 0), .045, .045)], n=6, cap1=FULL)
rl = P.part('leg_RL', LEG(), HIDE, parent='body', pivot=(.15, .36, .55), island=(14, 34))
tube(rl, [((.15, .36, .62), .11, .15), ((.16, .33, .4), .08, .09), ((.16, .42, .2), .05, .05), ((.16, .4, .05), .05, .05), ((.16, .39, 0), .045, .045)], n=6, cap1=FULL)
P.mirror('leg_FL', 'leg_FR'); P.mirror('leg_RL', 'leg_RR')
tl = P.part('tail', 'fur', HIDE, parent='body', pivot=(0, .55, .6), island=(8, 20), length=1.0)
tube(tl, [((0, .55, .62), .025), ((0, .63, .57), .018), ((0, .66, .47), .014), ((0, .64, .42), 0)], n=4)
shift(P, (0, .13, 0))
P.finish(describe='boar, heavy wild pig with a massive humped front and a bristly mane ridge, lean rump, long wedge head with a flat round snout, small glowing eyes, short pointed ears, two big curved tusks on the lower jaw, short sturdy legs with hooves, thin tail',
         tags=['boar', 'pig', 'hog', 'wild boar', 'beast', 'animal', 'tusks', 'forest', 'plains', 'farm', 'monster', 'enemy'], solid=[.6, 1.0, 1.5],
         made_for='forest and plains levels: a charging brute', rig='rigid_parts')
