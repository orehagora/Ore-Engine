# s_tee_m: general library body (26 Nov 2026), copied from build_s_skater.py and changed only where it differs: a
# slim young man in a PLAIN short-sleeved crew-neck T-shirt (no print, no cap) with bare arms, loose trousers and
# trainers. The sleeves are their own parts (sleeve_L/R over a bare upper arm), so a top colour takes the sleeves and
# a skin colour the arms (sidecar "skin"). His own hair is a short back and sides; presets swap head and hair.
# Proportions: ~1.66 to the crown, head .23, shoulders ~.36, T-shirt hem ~.84.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_tee_m', out('s_tee_m'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, TEE, TROUS, SHOE = '#c89270', '#3a2a1e', '#6a6a70', '#3a3a42', '#d0ccc4'

hips = K.part('hips', None, (0, 0, .87), uv='tube', color=TROUS)
hips.tube([((0, 0, .77), .1, .08), ((0, 0, .85), .124, .088), ((0, 0, .9), .118, .084)], n=8, sq=.85, caps=(False, False))
# the T-shirt: straight and a little loose from the shoulders to just below the waist, a round crew neck
torso = K.part('torso', 'hips', (0, 0, .92), uv='frontback', color=TEE)
torso.tube([((0, -.004, .83), .146, .104), ((0, -.004, .87), .146, .104), ((0, -.006, 1.0), .14, .1),
            ((0, -.008, 1.15), .158, .108), ((0, .008, 1.27), .166, .1), ((0, .012, 1.335), .07, .056)], n=8, sq=.88, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.33), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.31), .038, .04), ((0, 0, 1.41), .035, .038)], n=6, caps=(False, False))

# --- head: a young man's face; a short back and sides (the recipe's settings)
K.head('neck', (0, -.04, 1.39), .23, width=.23 * .72, style='real', color=SKIN)
K.hair(front=.70, side=.45, back=.18, fringe=.12, side_len=.06, back_len=.08, thick=.16, lift=.08, clump=2, jitter=.5,
       sweep=0, crop=1, seed=3, color=HAIR)

# --- legs: loose trousers to the shoes (a flared hem over the trainers)
leg(K, .08, .84, .47, .09, (.078, .08), (.064, .066), (.064, .068), (.056, .058), TROUS, TROUS, SHOE,
    foot=(.052, .055, .24), hem=(.064, .066), splay=.016)
# bare arms (the whole arm is skin); the short sleeve is its own open tube over the top of the upper arm
SH, EL = Vector((.16, .012, 1.285)), Vector((.205, .018, 1.05))
arm(K, tuple(SH), tuple(EL), (.212, .006, .83), (.018, .022), (.044, .048), (.036, .038), (.027, .03), SKIN, SKIN, SKIN, hand=1.0)
p1 = SH + Vector((.012, 0, -.05)); d = (EL - p1).normalized()
sl = K.part('sleeve_L', 'uparm_L', tuple(SH), uv='tube', color=TEE)
sl.tube([(tuple(Vector((p1.x - .014, SH.y, SH.z - .01))), .05, .056), (tuple(p1), .056, .058),  # the cap ring straight above p1: a level ring, so no corner stands up as a peak
         (tuple(p1 + d * .1), .056, .058),
         (tuple(p1 + d * .115), .058, .06)], n=6, caps=(False, False))
mirror_limbs(K)
K.mirror('sleeve_L', 'sleeve_R')

relaxed_pose(K, head=(4, -4, -10), arm_out=5, elbow=(18, 26), knee=18)
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
