# s_queen: FF8-class royal streamer, a tall woman of about 30 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a pointed royal crown (headwear part 'crown': a band with a ring of points), very long straight
# hair falling to the waist, a regal gown: fitted bodice with a square neckline, long flared skirt to the floor,
# long sleeves widening at the wrist, a short shoulder cape with a fur trim.
# Proportions: ~1.72 to the crown of the head (crown points ~1.82), head .225, shoulders ~.32, waist ~.20, gown hem ~.03.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, hidden_leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_queen', out('s_queen'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, GOWN, GOLD, FUR, SHOE = '#d7a07c', '#3a2014', '#5a1e3a', '#b8902a', '#d0ccc4', '#3a2a2a'

hips = K.part('hips', None, (0, 0, .93), uv='tube', color=GOWN, island=(10, 8))
hips.tube([((0, 0, .82), .1, .08), ((0, 0, 1.0), .124, .088)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .98), uv='frontback', color=GOWN)
torso.tube([((0, -.002, .97), .13, .09), ((0, 0, 1.04), .1, .074), ((0, -.016, 1.2), .134, .102),
            ((0, .006, 1.345), .14, .09), ((0, .01, 1.41), .068, .052)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.4), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.38), .036, .038), ((0, 0, 1.49), .032, .035)], n=6, caps=(False, False))
# the gown's skirt: waist inside the bodice, wide over the hips, a full bell to the floor, longer at the back
sk = K.part('skirt', 'hips', (0, 0, .98), uv='tube', color=GOWN)
sk.tube([((0, 0, 1.0), .106, .078), ((0, .004, .88), .17, .14), ((0, .0, .45), .25, .23, [1, 1.03, 1, .97, 1, 1.03, 1, .97, 1, 1.03]),
         ((0, .01, .03), .32, .3, [1.03, 1, .96, 1, 1.04, 1, .97, 1, 1.03, 1])], n=10, sq=.92, caps=(False, False))
# a short shoulder cape (capelet) with a fur edge, open at the throat
cp = K.part('capelet', 'torso', (0, .01, 1.37), uv='tube', color=GOWN)
cp.tube([((0, .01, 1.39), .1, .076, [1, 1, 1, 1, .9, .9, 1, 1, 1, 1]), ((0, .012, 1.34), .19, .13), ((0, .016, 1.22), .22, .15)], n=10, caps=(False, False), gap=([4], 0))

# --- head: a calm regal face; very long straight hair to the waist, a centre parting; the crown
K.head('neck', (0, -.038, 1.47), .225, style='real', woman=True, color=SKIN)
# 26 Nov 2026: the hair shell stops at the jaw; the long hair is tapering 6-sided tubes (a broad back mass and a lock
# from each cheek) falling BEHIND the shoulders and capelet. The kit's long curtain (side -.9, back -1.9) hung as a
# flat sheet straight through them.
K.hair(front=.74, side=.12, back=.1, fringe=.06, side_len=.06, back_len=.06, flare=.1, clump=2, jitter=.3,
       thick=.13, seed=3, color=HAIR)
hb = K.part('hair_back', 'hair', (0, .1, 1.57), uv='tube', color=HAIR, share='hair')
hb.tube([((0, .08, 1.62), .085, .05), ((0, .12, 1.52), .095, .045), ((0, .17, 1.4), .11, .04), ((0, .205, 1.24), .12, .035),
         ((0, .16, 1.04), .08, .024), ((0, .12, .94), 0, 0)], n=6, caps=(True, False))
for sx, side in ((1, 'L'), (-1, 'R')):
    lk = K.part('hair_lock_' + side, 'hair', (sx * .085, 0, 1.56), uv='tube', color=HAIR, share='hair')
    lk.tube([((sx * .085, 0, 1.56), .028, .04), ((sx * .1, .04, 1.45), .034, .04),
             ((sx * .13, .175, 1.3), .032, .03), ((sx * .12, .2, 1.18), .028, .024), ((sx * .09, .18, 1.06), 0, 0)], n=5, caps=(True, False))
cr = K.part('crown', 'head', K.hair_point(0, .86), uv='tube', color=GOLD)
ang = list(range(0, 360, 30))
r0 = [Vector(K.hair_point(a, .8, .01)) for a in ang]
r1 = [Vector(K.hair_point(a, .88, .016)) for a in ang]
r2 = [Vector(K.hair_point(a, .88, .016)) + Vector((0, 0, .07 if i % 2 == 0 else .02)) for i, a in enumerate(ang)]
cr.loft([r0, r1, r2], caps=(False, False))

hidden_leg(K, .07, .9, .5, .08, .05, GOWN, SHOE, foot=(.036, .04, .2))
arm(K, (.15, .01, 1.36), (.192, .016, 1.1), (.2, .006, .88), (.03, .04), (.046, .05), (.038, .04), (.036, .038),
    GOWN, GOWN, SKIN, cuff=(.05, .054), hand=.95, open_cuff=True)
mirror_limbs(K)

relaxed_pose(K, head=(1, 3, -8), arm_out=4, elbow=(16, 24))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
