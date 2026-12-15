# Giant spider: a big round abdomen with a pale marking on its back, a smaller head-and-chest at the front with a
# cluster of glowing eyes and two hooked fangs, eight long legs each rising to a high knee and bending down to a
# pointed foot, the front legs reaching forward, the back ones trailing. Legs pivot at the body; faces -Y.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('spider', 'enemy', tex=(128, 64), budget=(300, 600))
DK = '#3a2e2a'
b = P.part('body', 'fur', DK, island=(50, 40), length=1.0, round_=.3, grad=0,
           ops=Sheet().poly([(.5, .25), (.56, .5), (.5, .8), (.44, .5)], .45).rect(.47, .3, .53, .75, .2).ops)
ball(b, (0, .25, .32), .2, .25, .19, n=9, rows=5)                                                              # abdomen
ball(b, (0, -.08, .25), .13, .14, .1, n=8, rows=4, rect=(0, 0, .5, .3))                                          # head and chest
eyes(P, 'body', [(sg * .035, -.215, .29) for sg in (-1, 1)], .024, normal=(.25, -1, .3), tint='#ff3020', n=6)
e2 = P.part('glow_eyes_small', Sheet(grad=.2, noise=.05).ell(.2, .5, .5, .8, .3), '#ff3020', parent='body', island=(6, 6), edge=0)
for x, z in ((-.08, .31), (.08, .31), (-.06, .335), (.06, .335)): disc(e2, (x, -.19, z), .012, (x * 4, -1, .5), n=4)
fg = P.part('fangs', Sheet(grad=.4, noise=.06), '#1a1414', parent='body', pivot=(0, -.2, .2), island=(8, 10))
for sg in (-1, 1): tube(fg, [((sg * .03, -.2, .22), .022), ((sg * .035, -.25, .16), .016), ((sg * .015, -.26, .1), 0)], n=4)
# legs: hip on the chest's side, knee high above, foot far out on the ground
LEG = [(-.16, -.5, -.3), (-.1, -.2, -.1), (-.04, .1, .1), (.02, .42, .35)]   # (hip y, knee y, foot y) front to back
for i, (hy, ky, fy) in enumerate(LEG):
    p = P.part('leg_L%d' % (i + 1), Sheet(grad=.2, noise=.1).grid(0, 0, 1, 1, 1, 4, -.2, 1, .2), DK, pivot=(.1, hy, .26), parent='body', island=(10, 34))
    tube(p, [((.1, hy, .26), .028), ((.36, ky, .52), .022), ((.42, ky + (fy - ky) * .35, .4), .02), ((.62, fy, 0), 0)], n=4)
    P.mirror('leg_L%d' % (i + 1), 'leg_R%d' % (i + 1))
P.finish(describe='giant spider, big round abdomen with a pale marking, smaller head and chest with a cluster of glowing eyes and two hooked fangs, eight long legs rising to high knees and bending down to pointed feet',
         tags=['spider', 'tarantula', 'arachnid', 'bug', 'cave', 'forest', 'dungeon', 'creepy', 'monster', 'enemy'], solid=[1.0, .6, 1.0],
         made_for='cave, forest and dungeon levels: a fast creepy enemy', rig='rigid_parts')
