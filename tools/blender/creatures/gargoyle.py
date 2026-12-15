# Gargoyle: a crouching stone demon, a hunched barrel body on bent haunches, long arms with clawed hands resting on
# the ground in front, a horned beast head with a heavy brow, glowing eyes and a wide fanged mouth, two bat wings
# folded tight against its back with the wing tips rising above the shoulders, a long tail curled at its feet.
# Faces -Y; head, jaw, arms, legs, wings and tail pivot at their joints. Unposed: the crouch is its built shape.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('gargoyle', 'enemy', tex=(128, 128), budget=(300, 900))
STONE, DARK = '#8a8880', '#4a4844'
b = P.part('body', 'facets', STONE, pivot=(0, 0, .55), island=(50, 50))
tube(b, [((0, .2, .35), .14, .12), ((0, .12, .45), .22, .2), ((0, .0, .65), .25, .22), ((0, -.1, .85), .26, .2), ((0, -.16, .95), .18, .14)], n=8, up=(0, -1, 0), cap0=FULL, cap1=FULL)
HP = Vector((0, -.2, .98))
h = P.part('head', 'facets', STONE, parent='body', pivot=HP, island=(36, 32))
tube(h, [(HP + Vector((0, .04, -.02)), .12, .12), (HP + Vector((0, -.08, .06)), .14, .12), (HP + Vector((0, -.2, .04)), .1, .08), (HP + Vector((0, -.27, .0)), .07, .05), (HP + Vector((0, -.29, -.01)), 0)], n=7, up=(0, 0, 1))
beam(h, HP + Vector((-.13, -.15, .13)), HP + Vector((.13, -.15, .13)), .05, .045)
for sg in (-1, 1):
    tube(h, [(HP + Vector((sg * .09, -.05, .14)), .04), (HP + Vector((sg * .16, .02, .26)), .028), (HP + Vector((sg * .15, .12, .34)), .012), (HP + Vector((sg * .1, .18, .36)), 0)], n=5)   # horns
    tube(h, [(HP + Vector((sg * .13, -.02, .08)), .03, .015), (HP + Vector((sg * .24, .04, .14)), 0)], n=3)   # pointed ears
eyes(P, 'head', [HP + Vector((sg * .055, -.185, .09)) for sg in (-1, 1)], .025, normal=(.3, -1, .2), tint='#ff5020', n=5)
J = HP + Vector((0, -.05, -.06))
j = P.part('jaw', 'facets', STONE, parent='head', pivot=J, island=(20, 14))
tube(j, [(J, .1, .04), (J + Vector((0, -.17, -.02)), .07, .03), (J + Vector((0, -.23, -.02)), 0)], n=5, up=(0, 0, 1))
t = P.part('fangs', 'bone', '#d8d4c8', parent='head', pivot=HP, island=(8, 8), cracks=0)
for sg in (-1, 1): tube(t, [(HP + Vector((sg * .05, -.22, -.04)), .014), (HP + Vector((sg * .05, -.225, -.1)), 0)], n=3)
P.K.pose_part('jaw', 14)
for nm, sg in (('arm_L', 1), ('arm_R', -1)):
    a = P.part(nm, 'facets', STONE, parent='body', pivot=(sg * .24, -.1, .85), island=(16, 36), share=('arm_L' if sg < 0 else None)); P.tints[nm] = STONE
    tube(a, [((sg * .24, -.1, .86), .09), ((sg * .3, -.2, .55), .07), ((sg * .28, -.32, .22), .06), ((sg * .27, -.36, .04), .07, .05)], n=6)
    for k in (-1, 0, 1): tube(a, [((sg * (.27 + k * .04), -.38, .03), .02), ((sg * (.27 + k * .06), -.48, .0), 0)], n=3)
for nm, sg in (('leg_L', 1), ('leg_R', -1)):
    l = P.part(nm, 'facets', STONE, parent='body', pivot=(sg * .18, .15, .42), island=(16, 30), share=('leg_L' if sg < 0 else None)); P.tints[nm] = STONE
    tube(l, [((sg * .17, .15, .45), .12, .14), ((sg * .26, -.12, .32), .09), ((sg * .25, .08, .12), .06), ((sg * .25, -.02, .03), .07, .04)], n=6)
    for k in (-1, 0, 1): tube(l, [((sg * (.25 + k * .04), -.04, .03), .02), ((sg * (.25 + k * .06), -.14, 0), 0)], n=3)
for nm, sg in (('wing_L', 1), ('wing_R', -1)):   # folded wings: a tall narrow membrane along the back, bone along the top edge
    w = P.part(nm, Sheet(grad=.3, noise=.1).line(.1, .9, .9, .2, -.25, 1.5).line(.1, .9, .5, .05, -.25, 1.5), DARK, parent='body', pivot=(sg * .14, .14, .9), island=(24, 36), share=('wing_L' if sg < 0 else None)); P.tints[nm] = DARK
    A = Vector((sg * .14, .14, .9)); B = Vector((sg * .26, .26, 1.32)); C = Vector((sg * .2, .36, 1.12)); D = Vector((sg * .24, .32, .7)); E = Vector((sg * .2, .26, .45)); F = Vector((sg * .15, .2, .55))
    for q, r_ in ((B, C), (C, D), (D, E), (E, F)): tri(w, [A, q, r_]); tri(w, [A, r_, q])
    tube(w, [(A, .035), (B, .025), (B + Vector((0, .02, .08)), 0)], n=4)
tl = P.part('tail', 'facets', STONE, parent='body', pivot=(0, .22, .36), island=(14, 34))
tube(tl, [((0, .22, .36), .06), ((0, .4, .1), .045), ((.18, .38, .04), .035), ((.3, .22, .03), .025), ((.32, .1, .03), 0)], n=5)
P.finish(describe='gargoyle, crouching stone demon with a hunched barrel body on bent haunches, long clawed arms resting on the ground, horned beast head with a heavy brow, glowing eyes and fanged open mouth, bat wings folded tight on its back with tips above the shoulders, curled tail',
         tags=['gargoyle', 'statue', 'stone', 'demon', 'winged', 'castle', 'cathedral', 'rooftop', 'gothic', 'city', 'fantasy', 'monster', 'enemy'], solid=[.7, 1.3, .9],
         made_for='castle, cathedral and rooftop levels: a statue that wakes up', rig='rigid_parts', offcentre=True)
