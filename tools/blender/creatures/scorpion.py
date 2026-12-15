# Scorpion: a low flat armoured body of overlapping plates, two big pincer claws on jointed arms reaching forward
# (each claw a heavy palm with a fixed finger and a hinged finger), eight jointed legs, and a segmented tail arching
# high over the back ending in a swollen bulb with a hooked stinger. Faces -Y; arms, fingers, legs, tail and stinger
# pivot at their joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('scorpion', 'enemy', tex=(128, 128), budget=(300, 900))
SHELL, LEG, STING = '#5a3e2a', '#4a3222', '#2a1c14'
plates = lambda n: Sheet(grad=.3, noise=.08, round_=.3).rect(0, 0, .14, 1, -.15).rect(.86, 0, 1, 1, -.15).line(.5, 0, .5, 1, -.12, 1)
def bands(s, n):
    for k in range(1, n): s.line(0, k / n, 1, k / n, -.4, 1.5)
    return s
Z = .24
b = P.part('body', bands(plates(6), 6), SHELL, pivot=(0, 0, Z), island=(56, 56))
tube(b, [((0, -.44, Z - .02), .1, .05), ((0, -.38, Z), .21, .085), ((0, -.22, Z + .01), .25, .1), ((0, -.05, Z + .01), .27, .1), ((0, .12, Z + .01), .25, .1),
         ((0, .3, Z), .2, .09), ((0, .44, Z + .01), .13, .07), ((0, .5, Z + .02), .08, .05)], n=8, up=(0, 0, 1), cap0=FULL, cap1=FULL)
eyes(P, 'body', [(sg * .04, -.37, Z + .085) for sg in (-1, 1)], .02, normal=(.2, -.4, 1), tint='#ff5020', n=5)
T0 = Vector((0, .48, Z + .04))
tp = [T0, Vector((0, .6, .4)), Vector((0, .66, .58)), Vector((0, .63, .76)), Vector((0, .55, .9))]
tl = P.part('tail', bands(plates(4), 4), SHELL, parent='body', pivot=T0, island=(20, 50))
ring = []
for i in range(len(tp) - 1):   # bead-like segments: fat in the middle, pinched at the joints
    a, c = tp[i], tp[i + 1]; r = .085 - .008 * i
    ring += [(a + (c - a) * .05, r * .7, r * .6), (a + (c - a) * .5, r, r * .85)]
tube(tl, ring + [(tp[-1], .055, .05)], n=6, up=(0, -1, 0))
S0 = tp[-1]
st = P.part('stinger', Sheet(grad=.35, noise=.06, round_=.3).rect(0, .6, 1, 1, -.3), STING, parent='tail', pivot=S0, island=(16, 26))
tube(st, [(S0, .05), (S0 + Vector((0, -.08, .07)), .085, .08), (S0 + Vector((0, -.18, .09)), .075, .07), (S0 + Vector((0, -.26, .06)), .035),
          (S0 + Vector((0, -.32, .0)), .02), (S0 + Vector((0, -.32, -.07)), 0)], n=6, up=(0, -1, 0))
A0, E, W = Vector((.18, -.36, Z)), Vector((.42, -.52, Z + .04)), Vector((.34, -.7, Z + .03))
ar = P.part('arm_L', Sheet(grad=.3, noise=.08, round_=.35).line(0, .5, 1, .5, -.3, 1), SHELL, parent='body', pivot=A0, island=(14, 30))
tube(ar, [(A0, .045, .04), (E, .045, .04), (E + (W - E) * .15, .045, .04), (W, .055, .05)], n=6)
cl = P.part('claw_L', Sheet(grad=.35, noise=.08, round_=.3).rect(0, .75, 1, 1, -.35), SHELL, parent='arm_L', pivot=W, island=(30, 34))
tube(cl, [(W + Vector((0, .03, 0)), .06, .05), (W + Vector((.0, -.07, .0)), .12, .075), (W + Vector((-.02, -.18, 0)), .1, .06),
          (W + Vector((-.035, -.28, 0)), .045, .03), (W + Vector((-.045, -.34, 0)), 0)], n=7)
F0 = W + Vector((-.05, -.16, -.02))
fg = P.part('pincer_L', Sheet(grad=.35, noise=.08, round_=.3).rect(0, .7, 1, 1, -.35), SHELL, parent='claw_L', pivot=F0, island=(12, 22))
tube(fg, [(F0, .035, .025), (F0 + Vector((-.05, -.08, 0)), .028, .02), (F0 + Vector((-.04, -.17, 0)), 0)], n=5)
P.mirror('arm_L', 'arm_R'); P.mirror('claw_L', 'claw_R', 'arm_R'); P.mirror('pincer_L', 'pincer_R', 'claw_R')
for k, y in enumerate((-.24, -.1, .04, .18)):
    nm = 'leg_%d_L' % (k + 1); dy = (y + .03) * .7; p0 = Vector((.22, y, Z - .02)); kn = Vector((.44, y + dy * .6, Z + .16)); ft = Vector((.58, y + dy * 1.3, 0))
    lg = P.part(nm, Sheet(grad=.3, noise=.08, round_=.35).line(0, .5, 1, .5, -.3, 1), LEG, parent='body', pivot=p0, island=(10, 30))
    tube(lg, [(p0, .03, .026), (kn, .026, .024), (kn + Vector((.03, dy * .1, -.04)), .024, .02), (ft + Vector((-.01, 0, .06)), .013), (ft, 0)], n=5)
    P.mirror(nm, nm[:-1] + 'R')
shift(P, (0, .12, 0))
P.finish(describe='scorpion, low flat armoured body of overlapping plates, two big pincer claws on jointed arms reaching forward, eight jointed legs, segmented tail arching high over the back with a swollen bulb and hooked stinger',
         tags=['scorpion', 'arachnid', 'bug', 'insect', 'stinger', 'claws', 'desert', 'cave', 'tomb', 'beast', 'monster', 'enemy'], solid=[1.0, .9, 1.4],
         made_for='desert, cave and tomb levels: a stinging ambusher', rig='rigid_parts')
