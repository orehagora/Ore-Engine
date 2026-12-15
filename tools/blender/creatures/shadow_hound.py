# Shadow hound: a gaunt black hound made of shadow, a skeletal deep chest and sunken belly, a row of ragged smoke
# spikes rising along its spine, a long narrow skull-like head with swept-back horn ears, glowing slit eyes, a hinged
# jaw with long fangs, long thin legs, a tail that frays into smoky wisps. Faces -Y; parts pivot at their joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('shadow_hound', 'enemy', tex=(128, 128), budget=(300, 900))
SHADOW, WISP = '#24222c', '#4a3a6a'
b = P.part('body', 'fur', SHADOW, island=(64, 50), length=2.6, round_=.4, grad=.1, pivot=(0, 0, .72), ops=Sheet().rect(.4, 0, .6, 1, -.1).line(.3, .3, .3, .7, .15, 1).line(.7, .3, .7, .7, .15, 1).ops)
tube(b, [((0, .52, .74), .06, .06), ((0, .45, .74), .13, .13), ((0, .28, .72), .12, .12), ((0, .06, .74), .1, .11), ((0, -.16, .75), .15, .22),
         ((0, -.34, .78), .15, .24), ((0, -.48, .86), .11, .15), ((0, -.58, .98), .08, .09)], n=8, up=(0, 0, 1), cap0=FULL)
sp = P.part('smoke', 'fur', WISP, parent='body', pivot=(0, 0, .95), island=(20, 30), length=3.0)
for y, z, hgt in ((-.5, 1.0, .18), (-.36, 1.0, .24), (-.2, .96, .26), (-.04, .86, .2), (.12, .86, .16), (.28, .85, .12)):
    tube(sp, [((0, y, z - .04), .04, .07), ((0, y + .1, z + hgt * .6), .025, .03), ((0, y + .2, z + hgt), 0)], n=4)
NK = Vector((0, -.6, 1.0))
h = P.part('head', 'fur', SHADOW, parent='body', pivot=NK, island=(40, 30), length=1.4, round_=.25)
tube(h, [((0, -.58, 1.02), .07, .08), ((0, -.65, 1.05), .1, .1), ((0, -.76, 1.04), .09, .08), ((0, -.92, .99), .05, .045), ((0, -1.02, .97), .03, .03), ((0, -1.04, .97), 0)], n=6, up=(0, 0, 1))
for sg in (-1, 1):   # swept-back horn ears
    tube(h, [((sg * .06, -.66, 1.1), .03, .02), ((sg * .1, -.58, 1.2), .018, .012), ((sg * .12, -.46, 1.26), 0)], n=4)
eyes(P, 'head', [(sg * .07, -.79, 1.06) for sg in (-1, 1)], .035, normal=(.5, -1, .3), tint='#c040ff', n=5, ry=.012)
J = Vector((0, -.74, .97))
j = P.part('jaw', 'fur', SHADOW, parent='head', pivot=J, island=(20, 14), length=1.0)
tube(j, [((0, -.72, .97), .06, .03), ((0, -.88, .93), .04, .022), ((0, -.99, .92), .025, .015), ((0, -1.0, .92), 0)], n=5, up=(0, 0, 1))
t = P.part('teeth', 'bone', '#d8d0c0', parent='head', pivot=NK, island=(10, 8), cracks=0)
for sg in (-1, 1):
    tube(t, [((sg * .03, -.95, .97), .012), ((sg * .03, -.96, .91), 0)], n=3); tube(t, [((sg * .025, -.88, .94), .01), ((sg * .025, -.89, .99), 0)], n=3)
P.K.pose_part('jaw', 18)
fl = P.part('leg_FL', 'fur', SHADOW, parent='body', pivot=(.1, -.36, .74), island=(12, 44), length=1.6)
tube(fl, [((.1, -.36, .8), .065, .08), ((.11, -.33, .45), .04, .045), ((.11, -.35, .12), .03, .03), ((.11, -.38, .03), .035, .03), ((.11, -.46, .015), 0)], n=5)
rl = P.part('leg_RL', 'fur', SHADOW, parent='body', pivot=(.11, .38, .72), island=(12, 44), length=1.6)
tube(rl, [((.11, .38, .8), .08, .12), ((.12, .32, .55), .06, .07), ((.12, .46, .25), .03, .035), ((.12, .42, .06), .03, .03), ((.12, .36, .02), .035, .025), ((.12, .3, .015), 0)], n=5)
P.mirror('leg_FL', 'leg_FR'); P.mirror('leg_RL', 'leg_RR')
tl = P.part('tail', 'fur', WISP, parent='body', pivot=(0, .52, .74), island=(16, 30), length=2.0)
tube(tl, [((0, .5, .76), .04), ((0, .66, .8), .06, .05), ((0, .8, .74), .07, .05), ((0, .92, .66), 0)], n=5)
for sg in (-1, 1): tube(tl, [((0, .78, .75), .03), ((sg * .08, .92, .8), 0)], n=3)
P.finish(describe='shadow hound, gaunt black hound made of shadow, skeletal deep chest and sunken belly, ragged smoke spikes along the spine, long narrow head with swept-back horn ears, glowing slit eyes, open jaw with long fangs, long thin legs, tail fraying into smoky wisps',
         tags=['hound', 'shadow hound', 'dog', 'wolf', 'hellhound', 'shadow', 'demon', 'beast', 'dark', 'haunted', 'night', 'dungeon', 'monster', 'enemy'], solid=[.35, 1.0, 1.7],
         made_for='haunted, night and dungeon levels: a fast shadow chaser', rig='rigid_parts')
