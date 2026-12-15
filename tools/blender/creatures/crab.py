# Crab: a wide flat oval shell with a spiky front rim and a pale belly, two eyes on short stalks, two big claws on
# jointed arms (each claw a heavy palm with a fixed finger and a separate hinged finger), six jointed walking legs
# splayed out sideways. Faces -Y; arms, claw fingers and legs pivot at their joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('crab', 'enemy', tex=(128, 128), budget=(300, 900))
SHELL, LEG, BELLY, EYE = '#b8482c', '#a83e26', '#e0c49a', '#1c1614'
Z = .4
b = P.part('body', Sheet(grad=.35, noise=.1, round_=.3).line(.5, .1, .5, .9, -.2, 1).line(.2, .3, .45, .7, -.15, 1).line(.8, .3, .55, .7, -.15, 1).rect(0, 0, 1, .12, -.2), SHELL, pivot=(0, 0, Z), island=(56, 50))
ball(b, (0, 0, Z), .38, .28, .19, n=12, rows=3, a0=0, a1=90, mul=[1, 1, 1.03, 1.08, 1.03, 1, 1, 1, 1, 1, 1, 1])
for k in range(5):   # spikes along the front rim
    a = math.radians(-145 + 27.5 * k); c = Vector((math.cos(a) * .37, math.sin(a) * .27, Z))
    tube(b, [(c - Vector((0, 0, .01)), .035, .028), (c + Vector((math.cos(a) * .11, math.sin(a) * .11, .02)), 0)], n=3)
bl = P.part('belly', Sheet(grad=.2, noise=.1).line(0, .3, 1, .3, -.2, 1).line(0, .55, 1, .55, -.2, 1).line(.5, 0, .5, 1, -.15, 1), BELLY, parent='body', pivot=(0, 0, Z), island=(40, 30))
ball(bl, (0, 0, Z), .38, .28, .1, n=12, rows=2, a0=-90, a1=0)
es = P.part('eyestalks', Sheet(grad=.3, noise=.08, round_=.3), LEG, parent='body', pivot=(0, -.24, Z + .08), island=(10, 14))
ey = P.part('eyes', Sheet(grad=.4, noise=.04).ell(.25, .55, .5, .8, .35), EYE, parent='eyestalks', pivot=(0, -.24, Z + .08), island=(10, 10))
for sg in (-1, 1):
    tube(es, [((sg * .08, -.22, Z + .06), .022), ((sg * .1, -.27, Z + .17), .016)], n=4)
    ball(ey, (sg * .1, -.27, Z + .19), .03, n=6, rows=3)
# claw arm and claw (left), then mirrored
A0, E, W = Vector((.26, -.14, Z - .02)), Vector((.46, -.3, Z - .01)), Vector((.36, -.46, Z - .03))
ar = P.part('arm_L', Sheet(grad=.3, noise=.08, round_=.35).line(0, .5, 1, .5, -.3, 1), SHELL, parent='body', pivot=A0, island=(14, 30))
tube(ar, [(A0, .05, .045), (E, .045, .04), (E + (W - E) * .15, .045, .04), (W, .055, .05)], n=6)
cl = P.part('claw_L', Sheet(grad=.35, noise=.08, round_=.3).rect(0, .75, 1, 1, -.35).ell(.3, .3, .5, .55, .15), SHELL, parent='arm_L', pivot=W, island=(30, 34))
tube(cl, [(W + Vector((.01, .03, 0)), .06, .05), (W + Vector((-.01, -.07, .01)), .14, .11), (W + Vector((-.03, -.18, .01)), .12, .09),
          (W + Vector((-.045, -.27, .015)), .045, .035), (W + Vector((-.05, -.33, .02)), 0)], n=7)
F0 = W + Vector((.02, -.16, -.05))
fg = P.part('pincer_L', Sheet(grad=.35, noise=.08, round_=.3).rect(0, .7, 1, 1, -.35), SHELL, parent='claw_L', pivot=F0, island=(12, 22))
tube(fg, [(F0, .04, .035), (F0 + Vector((0, -.09, -.04)), .032, .026), (F0 + Vector((-.03, -.17, .0)), 0)], n=5)
P.mirror('arm_L', 'arm_R'); P.mirror('claw_L', 'claw_R', 'arm_R'); P.mirror('pincer_L', 'pincer_R', 'claw_R')
for k, y in enumerate((-.06, .07, .19)):
    nm = 'leg_%d_L' % (k + 1); dy = (y - .05) * .9; p0 = Vector((.3, y, Z - .03)); kn = Vector((.54, y + dy, Z + .06)); ft = Vector((.66, y + dy * 1.5, 0))
    lg = P.part(nm, Sheet(grad=.3, noise=.08, round_=.35).line(0, .5, 1, .5, -.3, 1).rect(0, 0, 1, .2, -.2), LEG, parent='body', pivot=p0, island=(12, 36))
    tube(lg, [(p0, .05, .042), (kn, .045, .04), (kn + Vector((.04, dy * .1, -.05)), .042, .036), (ft + Vector((-.02, 0, .08)), .022), (ft, 0)], n=5)
    P.mirror(nm, nm[:-1] + 'R')
shift(P, (0, .19, 0))
P.finish(describe='crab, wide flat oval shell with a spiky front rim, two eyes on short stalks, two big claws on jointed arms with hinged pincer fingers, six jointed walking legs splayed out sideways',
         tags=['crab', 'crustacean', 'beach', 'sea', 'ocean', 'shore', 'cave', 'water', 'claws', 'beast', 'monster', 'enemy'],
         solid=[1.3, .6, 1.0], made_for='beach, sea-cave and water levels: a sideways-scuttling pincher', rig='rigid_parts')
