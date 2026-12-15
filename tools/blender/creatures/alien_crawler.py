# Alien crawler: an eyeless four-legged predator, a low body of overlapping armour bands with a row of bony spikes
# down the back, a flat shovel-shaped head with no eyes (sense pits only) and two hooked mouth claws under its tip,
# four long arched legs with high knees ending in blade points, a short tapering tail with a barb.
# Faces -Y; legs, mouth claws, head and tail pivot at their joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('alien_crawler', 'enemy', tex=(128, 128), budget=(300, 900))
HIDE, DARK, SPIKE = '#5e4c70', '#342a3e', '#cfc0a2'
b = P.part('body', Sheet(grad=.35, noise=.08, round_=.3).rect(0, 0, .15, 1, -.15).rect(.85, 0, 1, 1, -.15).line(0, .2, 1, .2, -.45, 2.5).line(0, .4, 1, .4, -.45, 2.5).line(0, .6, 1, .6, -.45, 2.5).line(0, .8, 1, .8, -.45, 2.5)
           , HIDE, pivot=(0, 0, .45), island=(56, 56))
segs = []
for k, y in enumerate((-.44, -.32, -.18, -.04, .1, .24, .36, .46)):
    big = k % 2 == 0; w = .27 if k < 6 else (.2 if k == 6 else .12); segs.append(((0, y, .45 + (.01 if big else 0)), w * (1 if big else .86), w * (.8 if big else .68)))
tube(b, segs, n=8, up=(0, 0, 1), cap0=FULL, cap1=FULL)
h = P.part('head', Sheet(grad=.35, noise=.08, round_=.3).line(.5, 0, .5, 1, -.3, 2).line(.38, .2, .42, .8, -.15, 1).line(.62, .2, .58, .8, -.15, 1).line(.3, .55, .7, .55, -.2, 1), HIDE,
           parent='body', pivot=(0, -.42, .46), island=(40, 36))
tube(h, [((0, -.40, .47), .19, .15), ((0, -.52, .49), .26, .14), ((0, -.67, .44), .25, .09), ((0, -.80, .37), .15, .05), ((0, -.86, .34), .04, .02), ((0, -.87, .34), 0)], n=8, up=(0, 0, 1), cap0=FULL)
if True:
    j = P.part('jaw_L', Sheet(grad=.3, noise=.06, round_=.3).rect(0, .75, 1, 1, .2), DARK, parent='head', pivot=(.06, -.7, .36), island=(10, 22))
    tube(j, [((.06, -.7, .36), .032, .026), ((.1, -.8, .3), .024, .02), ((.07, -.9, .25), .014), ((.03, -.93, .25), 0)], n=5)
P.mirror('jaw_L', 'jaw_R')
sp = P.part('spines', Sheet(grad=.5, noise=.06, round_=.2), SPIKE, parent='body', pivot=(0, 0, .6), island=(16, 16))
for y, hgt in ((-.32, .14), (-.18, .17), (-.04, .18), (.1, .16), (.24, .12)):
    tube(sp, [((0, y, .64), .03, .06), ((0, y + .05, .66 + hgt), 0)], n=4)
LEGS = {'leg_FL': [(.16, -.3, .42), (.46, -.46, .7), (.6, -.6, .28), (.62, -.68, 0)],
        'leg_RL': [(.16, .24, .42), (.48, .36, .68), (.62, .54, .28), (.63, .64, 0)]}
for nm, pts in LEGS.items():
    lg = P.part(nm, Sheet(grad=.3, noise=.08, round_=.35).line(0, .45, 1, .45, -.3, 1).rect(0, .85, 1, 1, .15), DARK, parent='body', pivot=pts[0], island=(14, 44))
    kn = Vector(pts[1])
    tube(lg, [(pts[0], .08, .075), ((pts[0][0] + (kn.x - pts[0][0]) * .5, pts[0][1] + (kn.y - pts[0][1]) * .5, pts[0][2] + (kn.z - pts[0][2]) * .55), .07, .065),
              (kn, .06, .055), (kn + Vector((.03, -.02 if nm[-2] == 'F' else .02, -.06)), .055, .05), (pts[2], .036, .03), (pts[3], 0)], n=5)
    P.mirror(nm, nm[:-1] + 'R')
t = P.part('tail', Sheet(grad=.3, noise=.08, round_=.3).line(0, .3, 1, .3, -.25, 1).line(0, .6, 1, .6, -.25, 1), HIDE, parent='body', pivot=(0, .45, .45), island=(16, 36))
tube(t, [((0, .44, .45), .09, .08), ((0, .6, .48), .065, .055), ((0, .76, .43), .04, .035), ((0, .86, .33), .022), ((0, .89, .24), 0)], n=6, up=(0, 0, 1))
P.finish(describe='alien crawler, eyeless four-legged predator with a low body of overlapping armour bands and a row of bony spikes down the back, flat shovel-shaped head with sense pits and no eyes, two hooked mouth claws, four long arched legs with high knees and blade points, short barbed tail',
         tags=['alien', 'alien crawler', 'creature', 'xeno', 'bug', 'beast', 'eyeless', 'sci-fi', 'space', 'cave', 'horror', 'monster', 'enemy'],
         solid=[1.1, .7, 1.6], made_for='sci-fi, space-station and cave levels: a fast eyeless hunter', rig='rigid_parts')
