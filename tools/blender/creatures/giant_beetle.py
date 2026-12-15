# Giant beetle: a low oval beetle, a domed pronotum shield behind a small head with one curved horn rising from the
# snout, two curved pincer mandibles, short feelers, two glossy wing cases (separate parts hinged at the front so they
# can open) over the abdomen with a seam down the middle, six jointed spiky legs splayed out to the sides.
# Faces -Y; legs, mandibles and wing cases pivot at their joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('giant_beetle', 'enemy', tex=(128, 128), budget=(300, 900))
SHELL, BODY, JAW = '#3e5c4a', '#2e2a28', '#5c3e26'
gloss = lambda: Sheet(grad=.3, noise=.04, round_=.35).ell(.3, .55, .45, .85, .22).line(0, .5, 1, .5, -.1, 1)
b = P.part('body', Sheet(grad=.3, noise=.06, round_=.3).line(0, .45, 1, .45, -.25, 1).rect(0, 0, 1, .2, -.15), BODY, pivot=(0, -.2, .34), island=(60, 50))
tube(b, [((0, -.50, .31), .12, .07), ((0, -.47, .35), .22, .13), ((0, -.36, .40), .28, .17), ((0, -.22, .40), .27, .16), ((0, -.13, .35), .17, .1),
         ((0, -.10, .29), .2, .09), ((0, .10, .28), .25, .1), ((0, .35, .27), .2, .08), ((0, .52, .27), .07, .05), ((0, .55, .27), 0)], n=8, up=(0, 0, 1))
sl = P.part('shell_L', gloss(), SHELL, parent='body', pivot=(.02, -.13, .44), island=(44, 40))
arcs(sl, [(-.15, .25, .16, .33), (-.02, .31, .21, .31), (.16, .33, .23, .30), (.34, .28, .19, .29), (.48, .17, .13, .28), (.56, .04, .05, .28)],
     a0=88, a1=-25, n=5, x0=.008)
P.mirror('shell_L', 'shell_R')
h = P.part('head', Sheet(grad=.3, noise=.06, round_=.3).rect(0, .7, 1, 1, .1), BODY, parent='body', pivot=(0, -.5, .33), island=(30, 30))
tube(h, [((0, -.47, .33), .12, .08), ((0, -.56, .33), .14, .09), ((0, -.65, .31), .1, .07), ((0, -.69, .30), .05, .04), ((0, -.70, .30), 0)], n=8, up=(0, 0, 1))
tube(h, [((0, -.62, .35), .065, .07), ((0, -.71, .44), .05, .05), ((0, -.74, .56), .032, .032), ((0, -.70, .66), .015, .015), ((0, -.64, .70), 0)], n=5, up=(0, 1, 0))   # horn
for sg in (-1, 1):   # feelers
    tube(h, [((sg * .08, -.62, .35), .01), ((sg * .16, -.70, .42), .008), ((sg * .22, -.74, .44), 0)], n=3)
eyes(P, 'head', [(sg * .118, -.60, .335) for sg in (-1, 1)], .028, normal=(1, -.4, .2), name='eyes', tint='#1c1612', n=5)
j = P.part('jaw_L', Sheet(grad=.3, noise=.05, round_=.3).rect(0, .7, 1, 1, .15), JAW, parent='head', pivot=(.06, -.66, .28), island=(12, 20))
tube(j, [((.06, -.65, .28), .028, .02), ((.11, -.74, .27), .022, .017), ((.08, -.83, .265), .014, .012), ((.02, -.86, .26), 0)], n=5)
P.mirror('jaw_L', 'jaw_R')
LEGS = {'leg_FL': [(.17, -.33, .31), (.38, -.44, .44), (.48, -.52, .08), (.52, -.58, 0)],
        'leg_ML': [(.20, -.12, .27), (.45, -.08, .42), (.54, .0, .06), (.57, .05, 0)],
        'leg_RL': [(.18, .06, .27), (.42, .24, .38), (.5, .42, .05), (.52, .47, 0)]}
for nm, pts in LEGS.items():
    lg = P.part(nm, Sheet(grad=.3, noise=.06, round_=.35).line(0, .55, 1, .55, -.3, 1), BODY, parent='body', pivot=pts[0], island=(12, 34))
    tube(lg, [(pts[0], .05, .045), (pts[1], .044, .04), ((pts[1][0] + .02, pts[1][1], pts[1][2] - .04), .04, .034), (pts[2], .024, .02), (pts[3], 0)], n=5)
    P.mirror(nm, nm[:-1] + 'R')
shift(P, (0, .155, 0))
P.finish(describe='giant beetle, low oval insect with a domed shield behind a small head, one curved horn rising from the snout, two curved pincer mandibles, short feelers, two glossy wing cases with a seam down the back, six jointed spiky legs splayed to the sides',
         tags=['beetle', 'giant beetle', 'insect', 'bug', 'scarab', 'beast', 'cave', 'desert', 'forest', 'swamp', 'monster', 'enemy'],
         solid=[1.1, .6, 1.3], made_for='cave, desert and forest levels: a tough armoured crawler', rig='rigid_parts')
