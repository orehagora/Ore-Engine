# Snake: a big serpent lying in a flat coil with the tail end tucked outside, the front third rising in an S-curve to
# hold a flat arrow-shaped head level, a hinged lower jaw, two fangs, a forked tongue, small glowing eyes, a row of
# diamonds down the back and a pale belly. Faces -Y; tail, neck, head, jaw and tongue pivot at their joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('snake', 'enemy', tex=(128, 128), budget=(300, 900))
SKIN, BELLY = '#6a7a3a', '#d8cc98'


def snake_sheet(n):
    s = Sheet(grad=0, noise=.08, round_=.3).rect(0, 0, .16, 1, .25).rect(.84, 0, 1, 1, .25)
    for k in range(n):
        v = (k + .5) / n; dv = .38 / n; s.poly([(.5, v - dv), (.66, v), (.5, v + dv), (.34, v)], -.35)
    return s


C = Vector((0, .12, 0))
def coil(t): a = -math.pi / 2 + 2 * math.pi * 1.2 * (1 - t); R = .42 - .17 * t; return C + Vector((R * math.cos(a), R * math.sin(a), .075 + .085 * t))


T0 = .22
tl = P.part('tail', snake_sheet(4), SKIN, pivot=coil(T0), island=(16, 40))
tube(tl, [(coil(0), 0)] + [(coil(T0 * k / 4), .06 * k / 4 + .012, .05 * k / 4 + .01) for k in range(1, 5)], n=6, up=(0, 0, 1))
b = P.part('body', snake_sheet(14), SKIN, parent='tail', pivot=coil(.6), island=(24, 90))
tube(b, [(coil(T0 + (1 - T0) * k / 14), .075, .062) for k in range(15)], n=6, up=(0, 0, 1))
E = coil(1.0)
nk = P.part('neck', snake_sheet(6), SKIN, parent='body', pivot=E, island=(20, 50))
tube(nk, [(E, .075, .062), (E + Vector((0, -.1, .07)), .073, .061), (E + Vector((0, -.15, .2)), .07, .059), (E + Vector((0, -.06, .33)), .067, .057), (E + Vector((0, .02, .45)), .064, .055), (E + Vector((0, -.04, .55)), .06, .052)], n=6, up=(0, -1, 0))
HP = E + Vector((0, -.07, .56))
h = P.part('head', Sheet(grad=.2, noise=.08, round_=.25).poly([(.5, .2), (.62, .5), (.5, .8), (.38, .5)], -.3).rect(0, 0, .15, 1, .2).rect(.85, 0, 1, 1, .2), SKIN, parent='neck', pivot=HP, island=(30, 30))
tube(h, [(HP + Vector((0, .02, 0)), .06, .05), (HP + Vector((0, -.06, .01)), .095, .048), (HP + Vector((0, -.16, 0)), .07, .036), (HP + Vector((0, -.22, -.005)), .03, .02), (HP + Vector((0, -.235, -.005)), 0)], n=6, up=(0, 0, 1))
eyes(P, 'head', [HP + Vector((sg * .07, -.09, .028)) for sg in (-1, 1)], .018, normal=(.8, -.5, .4), tint='#ffd23a', n=5, ry=.01)
J = HP + Vector((0, -.01, -.035))
j = P.part('jaw', Sheet(grad=.2, noise=.08).rect(0, 0, 1, 1, .2), BELLY, parent='head', pivot=J, island=(16, 14))
tube(j, [(J, .055, .02), (J + Vector((0, -.12, -.005)), .045, .016), (J + Vector((0, -.19, 0)), .02, .01), (J + Vector((0, -.2, 0)), 0)], n=5, up=(0, 0, 1))
f = P.part('fangs', 'bone', '#ece6d4', parent='head', pivot=HP, island=(6, 6), cracks=0)
for sg in (-1, 1): tube(f, [(HP + Vector((sg * .03, -.17, -.02)), .01), (HP + Vector((sg * .03, -.175, -.065)), 0)], n=3)
P.K.pose_part('jaw', 14)
tg = P.part('tongue', Sheet(grad=.2, noise=.05), '#b02a3a', parent='jaw', pivot=J, island=(6, 10))
TB = HP + Vector((0, -.2, -.03))
tube(tg, [(TB, .008, .004), (TB + Vector((0, -.07, -.005)), .007, .004)], n=3, up=(0, 0, 1))
for sg in (-1, 1): tube(tg, [(TB + Vector((0, -.07, -.005)), .006, .003), (TB + Vector((sg * .025, -.12, -.01)), 0)], n=3, up=(0, 0, 1))
P.tints['body'] = SKIN
shift(P, (0, .07, 0))
P.finish(describe='snake, big serpent lying in a flat coil with its front rising in an S-curve, flat arrow-shaped head held level, open jaw with two fangs, forked tongue, small glowing eyes, row of diamonds down the back',
         tags=['snake', 'serpent', 'viper', 'reptile', 'beast', 'animal', 'jungle', 'desert', 'swamp', 'cave', 'tomb', 'monster', 'enemy'], solid=[.9, .8, .9],
         made_for='jungle, desert, swamp and tomb levels: a coiled ambusher', rig='rigid_parts')
