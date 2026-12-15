# Yeti: a big shaggy snow ape-man, hunched heavy shoulders, long arms with big dark hands, a domed head sunk into the
# shoulders with a bare dark face, heavy brow, glowing eyes and two short tusks, ragged fur fringes hanging at the
# shoulders, elbows, waist and shins, broad dark feet. humanoid() parts unposed, origins at the joints; faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('yeti', 'enemy', tex=(256, 128), budget=(500, 900))
FUR, FACE = '#dfe6ec', '#4a4a56'
fur = 'fur'
d = P.humanoid(dict(skin=FUR, hand=FACE, foot=FACE), dict(skin=fur, hand=Sheet(grad=.3, noise=.1, round_=.3), foot=Sheet(grad=.3, noise=.1, round_=.3)),
               chestr=(.27, .2), shr=(.31, .18), waistr=(.2, .16), pelvis=(.21, .16), shx=.34, arm=(.09, .08, .075), elbow=(.44, 1.0), wrist=(.48, .66),
               hand=(.16, .08, .05), leg=(.11, .095, .085), calf=.1, foot=(.3, .1, .07), hipx=.13, hunch=.1, neck_top=1.4)
NT = d['neck_top']; Y = -.16
h = P.part('head', 'fur', FUR, pivot=(0, Y, NT), parent='neck', island=(44, 40), length=1.0)
ball(h, (0, Y + .02, NT + .14), .15, .15, .17, n=9, rows=5)
fc = P.part('face', Sheet(grad=.3, noise=.1, round_=.3).rect(.1, .72, .9, .82, -.2), FACE, parent='head', pivot=(0, Y, NT + .1), island=(24, 24))
tube(fc, [((0, Y - .06, NT + .22), .11, .05), ((0, Y - .12, NT + .15), .1, .05), ((0, Y - .14, NT + .06), .08, .04), ((0, Y - .12, NT), .05, .03)], n=6, up=(0, -1, 0))
beam(fc, (-.11, Y - .145, NT + .2), (.11, Y - .145, NT + .2), .05, .04)
eyes(P, 'head', [(sg * .05, Y - .17, NT + .17) for sg in (-1, 1)], .022, normal=(.3, -1, 0), tint='#5ad8ff', n=5)
tk = P.part('tusks', 'bone', '#ece6d4', parent='face', pivot=(0, Y, NT + .05), island=(8, 8), cracks=0)
for sg in (-1, 1): tube(tk, [((sg * .05, Y - .17, NT + .06), .015), ((sg * .06, Y - .19, NT + .13), 0)], n=4)
sh = P.part('shag', 'fur', FUR, parent='torso', pivot=(0, 0, d['sh']), island=(40, 30), length=2.0, dense=1.3)
def fringe(c, rx, ry, drop, n=9, z=0):
    for k in range(n):
        a0, a1 = 2 * math.pi * k / n, 2 * math.pi * (k + 1) / n; am = (a0 + a1) / 2; dr = drop * (1.2 if k % 2 else .8)
        A = c + Vector((math.sin(a0) * rx, -math.cos(a0) * ry, 0)); B = c + Vector((math.sin(a1) * rx, -math.cos(a1) * ry, 0))
        T = c + Vector((math.sin(am) * rx * 1.15, -math.cos(am) * ry * 1.15, -dr)); tri(sh, [A, B, T]); tri(sh, [B, A, T])
fringe(Vector((0, -d['hunch'], d['sh'] + .02)), .36, .24, .2, 11)    # mane over the shoulders
fringe(Vector((0, 0, d['crotch'] + .14)), .24, .19, .22, 9)          # waist fringe
for nm, par, c, r, dr in (('shag_arm_L', 'forearm_L', Vector((.45, -d['hunch'], .95)), .1, .14), ('shag_leg_L', 'shin_L', Vector((.13, 0, .3)), .12, .14)):
    sh = P.part(nm, 'fur', FUR, parent=par, pivot=c, island=(20, 12), length=2.0); fringe(c, r, r, dr, 7)
    P.mirror(nm, nm[:-1] + 'R', par[:-1] + 'R')
P.scale(1.22); shift(P, (0, .09, 0))
P.finish(describe='yeti, big shaggy snow ape-man with hunched heavy shoulders, long arms with big dark hands, domed head with a bare dark face, heavy brow, glowing eyes and two short tusks, ragged fur fringes at the shoulders, elbows, waist and shins, broad dark feet',
         tags=['yeti', 'abominable snowman', 'bigfoot', 'ape', 'beast', 'humanoid', 'shaggy', 'snow', 'ice', 'mountain', 'winter', 'monster', 'enemy'], solid=[.9, 2.1, .6],
         made_for='snow and mountain levels: a heavy brawler', rig='humanoid')
