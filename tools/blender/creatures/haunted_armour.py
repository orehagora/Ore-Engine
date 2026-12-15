# Haunted armour: an empty suit of old plate armour held together by nothing, every plate hovering a hand's width
# apart from the next so the gaps show there is no one inside, a round open-faced helmet with a T-shaped opening onto
# black emptiness and two glowing eyes floating in it, a broken plume, a glowing ghost wisp where the neck should be,
# a notched broken sword in the right gauntlet. humanoid() parts unposed (each plate shrunk about its own centre).
# Not the dark knight (that one is a solid figure in a closed great helm).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('haunted_armour', 'enemy', tex=(256, 128), budget=(500, 900))
STEEL, DARK, VOID, GHOST = '#8a8c88', '#4a4844', '#06060a', '#7affc8'
plate = Sheet(grad=.35, noise=.1, round_=.3, streak=.1).line(0, .15, 1, .15, -.3, 1).line(0, .85, 1, .85, .2, 1).rect(.47, 0, .53, 1, .12)
d = P.humanoid(dict(skin=STEEL, hips=DARK, neck=GHOST, hand=DARK), dict(skin=plate, hips=Sheet(grad=.3, noise=.1).grid(0, 0, 1, 1, 8, 4, -.25, .7, .7), neck=Sheet(grad=.3, noise=.1).line(.5, 0, .5, 1, .2, 2)),
               chestr=(.25, .17), shr=(.27, .15), waistr=(.15, .11), arm=(.065, .06, .058), hand=(.12, .06, .035), leg=(.09, .075, .065), calf=.075, foot=(.28, .075, .06),
               sq=.6, limb_sq=.7, limb_n=7)
K = P.K
for n_, p_ in K.parts.items():   # pull every plate in about its own centre: hovering gaps at every joint
    if n_ == 'neck': continue
    c_ = sum(p_.verts, Vector()) / len(p_.verts); k_ = .8 if n_ in ('hand_L', 'hand_R', 'foot_L', 'foot_R') else .76
    p_.verts = [c_ + (v - c_) * k_ for v in p_.verts]; p_._key = {}
NT = d['neck_top']
import _common as CR
CR.shoulder_pad(K, d, STEEL, k=1.35); P.adopt('pad_L', STEEL, plate); P.mirror('pad_L', 'pad_R', 'uparm_R')
kn = P.part('knee_L', plate, STEEL, parent='shin_L', pivot=(d['knee'][0], 0, d['knee'][1]), island=(16, 14))
ball(kn, (d['knee'][0], -.06, d['knee'][1]), .07, .05, .07, n=6, rows=3)
P.mirror('knee_L', 'knee_R', 'shin_R')
h = P.part('head', plate, STEEL, pivot=(0, 0, NT), parent='neck', island=(44, 40))
ball(h, (0, 0, NT + .16), .13, .145, .15, n=10, rows=5, a0=-60)
vd = P.part('void', Sheet(grad=.4, noise=.1).ell(.3, .5, .7, .9, -.2), VOID, parent='head', pivot=(0, 0, NT + .15), island=(10, 12), edge=0)
yv = -.152
vd.face([Vector(q) for q in ((-.07, yv, NT + .22), (.07, yv, NT + .22), (.07, yv, NT + .17), (.025, yv, NT + .17), (.03, yv - .005, NT + .05), (-.03, yv - .005, NT + .05), (-.025, yv, NT + .17), (-.07, yv, NT + .17))])
eyes(P, 'head', [(sg * .04, yv - .008, NT + .195) for sg in (-1, 1)], .022, normal=(0, -1, 0), tint=GHOST, n=5, ry=.012)
pl = P.part('plume', Sheet(grad=.3, noise=.14).line(.5, 0, .5, 1, -.2, 1), '#7a2424', parent='head', pivot=(0, .02, NT + .3), island=(14, 24))
tube(pl, [((0, -.02, NT + .29), .02, .02), ((0, .04, NT + .38), .035, .025), ((0, .16, NT + .4), .03, .02), ((0, .22, NT + .32), 0)], n=4)   # broken short
w = P.part('glow_wisp', Sheet(grad=.2, noise=.1).line(.5, 0, .5, 1, .2, 2), GHOST, parent='torso', pivot=(0, 0, d['sh']), island=(14, 20))
for k in range(4):   # wisps at the waist gap
    a = 2 * math.pi * k / 4 + .4; c, s_ = math.cos(a) * .12, math.sin(a) * .08
    tube(w, [((c, s_, d['waist'] - .06), .025), ((c * 1.1, s_ * 1.1, d['waist'] + .02), .02), ((c * .7, s_ * .7, d['waist'] + .1), 0)], n=4)
for k in range(3):
    a = 2 * math.pi * k / 3; c, s_ = math.cos(a) * .04, math.sin(a) * .04
    tube(w, [((c, s_, d['sh'] - .05), .03), ((c * 1.6 + .02, s_ * 1.6, d['sh'] + .08), .022), ((-c, -s_, NT + .06), 0)], n=4)
wx, wz = d['wrist']; hl = d['hand'][0]; G = Vector((-wx, -.03, wz - hl * .55))
sw = P.part('sword', Sheet(grad=.4, noise=.08).line(0, .5, .75, .5, .3, 1).rect(.75, 0, 1, 1, -.25), '#a8aaa6', parent='hand_R', pivot=G, island=(14, 40))
tube(sw, [(G + Vector((0, .08, 0)), .018), (G + Vector((0, -.05, 0)), .018)], n=4)
tube(sw, [(G + Vector((-.11, -.05, 0)), .015), (G + Vector((.11, -.05, 0)), .015)], n=4)
tube(sw, [(G + Vector((0, -.06, 0)), .045, .008), (G + Vector((0, -.4, 0)), .04, .007), (G + Vector((.02, -.5, 0)), .035, .006), (G + Vector((-.03, -.56, 0)), 0)], n=4, up=(1, 0, 0))   # snapped tip
P.finish(describe='haunted armour, empty suit of old plate armour with every plate hovering apart so the gaps show nothing inside, round open-faced helmet with a T-shaped opening onto black emptiness and two glowing eyes, broken plume, glowing ghost wisp at the neck, broken sword',
         tags=['haunted armour', 'armor', 'living armor', 'knight', 'ghost', 'undead', 'possessed', 'humanoid', 'sword', 'castle', 'haunted', 'dungeon', 'fantasy', 'monster', 'enemy'], solid=[.6, 1.75, .5],
         made_for='castle, haunted and dungeon levels: an empty suit of armour that walks', rig='humanoid', offcentre=True)
