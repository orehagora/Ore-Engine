# s_tee_f: general library body (26 Nov 2026), copied from build_s_streamer.py and changed only where it differs: a
# slim young woman in a PLAIN fitted short-sleeved crew-neck T-shirt (no print) with bare arms, jeans and trainers.
# The sleeves are their own parts (sleeve_L/R over a bare upper arm), so a top colour takes the sleeves and a skin
# colour the arms (sidecar "skin"). Her own hair is a plain shoulder-length cut with a swept fringe; presets swap it.
# Proportions: ~1.64 to the crown, head .225, shoulders ~.31, T-shirt hem ~.84 (just over the jeans' waist).
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_tee_f', out('s_tee_f'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, TEE, JEANS, SHOE = '#d7a07c', '#4a3224', '#d8d2c4', '#4a5a72', '#d0ccc4'

hips = K.part('hips', None, (0, 0, .88), uv='tube', color=JEANS)
hips.tube([((0, 0, .77), .104, .084), ((0, 0, .85), .124, .088), ((0, 0, .9), .116, .084)], n=8, sq=.85, caps=(False, False))
# the fitted T-shirt: hem just below the waist, a narrow waist, a soft bust, sloping shoulders, a round crew neck
torso = K.part('torso', 'hips', (0, 0, .92), uv='frontback', color=TEE)
torso.tube([((0, -.004, .83), .14, .102), ((0, -.004, .87), .138, .1), ((0, -.008, .99), .122, .09),
            ((0, -.02, 1.15), .146, .112), ((0, .004, 1.27), .152, .098), ((0, .01, 1.335), .066, .054)], n=8, sq=.9, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.335), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.315), .035, .037), ((0, 0, 1.42), .032, .035)], n=6, caps=(False, False))

# --- head: a young soft face; plain shoulder-length hair with a swept fringe (the recipe's example)
K.head('neck', (0, -.038, 1.4), .225, style='real', woman=True, ears=False, color=SKIN)
K.hair(front=.7, side=.02, back=-.06, fringe=.17, side_len=.1, back_len=.1, flare=-.32, clump=2, jitter=.5, thick=.13,
       sweep=.6, seed=3, color=HAIR)

leg(K, .072, .84, .46, .1, (.072, .076), (.056, .06), (.056, .062), (.05, .054), JEANS, JEANS, SHOE,
    foot=(.05, .055, .22), splay=.01)
# bare arms (the whole arm is skin); the short sleeve is its own open tube over the top of the upper arm
SH, EL = Vector((.15, .01, 1.285)), Vector((.19, .016, 1.05))
arm(K, tuple(SH), tuple(EL), (.198, .006, .85), (.016, .02), (.04, .044), (.034, .036), (.025, .028), SKIN, SKIN, SKIN, hand=.95)
p1 = SH + Vector((.012, 0, -.05)); d = (EL - p1).normalized()
sl = K.part('sleeve_L', 'uparm_L', tuple(SH), uv='tube', color=TEE)
sl.tube([(tuple(Vector((p1.x - .014, SH.y, SH.z - .01))), .046, .052), (tuple(p1), .05, .053),  # the cap ring straight above p1: a level ring, so no corner stands up as a peak
         (tuple(p1 + d * .085), .05, .052),
         (tuple(p1 + d * .1), .052, .054)], n=6, caps=(False, False))
mirror_limbs(K)
K.mirror('sleeve_L', 'sleeve_R')

relaxed_pose(K, head=(4, -6, -8), arm_out=6, elbow=(18, 26))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
