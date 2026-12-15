# s_streamer: FF8-class night-owl streamer, a young woman of about 21 (700-1000 triangles, one 256x128 sheet).
# New for the library: cat-ear headphones (headwear part 'headphones': band over the crown, two big round ear cups,
# two pointed cat ears standing on the band), messy bed-head hair (uneven tufts sticking out every way), an
# oversized long T-shirt with sleeves past the elbow, loose sweatpants, fluffy slippers.
# Proportions: ~1.64 to the crown (cat ears ~1.76), head .225, shoulders ~.32, T-shirt hem ~.80, crotch ~.80.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_streamer', out('s_streamer'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, TEE, PANTS, SLIP, PHONES = '#d7a07c', '#3a2a3a', '#6a5a8a', '#5a5a62', '#d0c4c8', '#d8d0d4'

hips = K.part('hips', None, (0, 0, .88), uv='tube', color=PANTS)
hips.tube([((0, 0, .77), .104, .084), ((0, 0, .85), .138, .1), ((0, 0, .93), .13, .094)], n=8, sq=.85, caps=(False, False))
# the oversized T-shirt: hangs straight and loose from the shoulders to the upper thigh
torso = K.part('torso', 'hips', (0, 0, .92), uv='frontback', color=TEE)
torso.tube([((0, -.004, .79), .162, .12), ((0, -.004, .83), .162, .12), ((0, -.006, .98), .15, .11),
            ((0, -.01, 1.15), .156, .112), ((0, .006, 1.28), .158, .1), ((0, .01, 1.345), .074, .058)], n=8, sq=.9, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.335), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.315), .035, .037), ((0, 0, 1.42), .032, .035)], n=6, caps=(False, False))

# --- head: young, sleepy friendly face; bed-head hair with tufts sticking out in all directions
K.head('neck', (0, -.038, 1.4), .225, style='real', woman=True, ears=False, color=SKIN)
K.hair(front=.72, side=.3, back=.1, fringe=.15, side_len=.14, back_len=.15, thick=.22, lift=.12, points=1, clump=1.6, jitter=.7,
       curl=-.1, show_brows=True, seed=7, color=HAIR)
for yaw, h, ln, sw in ((30, .96, .035, (.02, -.01, .015)), (150, .9, .04, (.02, .03, .01)), (-150, .8, .035, (-.02, .03, -.01)), (-110, .58, .03, (-.03, .01, .0))):
    K.hair_spike(yaw, h, ln, sw)
# the headphones: a band over the crown from cup to cup, two round cups over the ears, two cat ears on the band
hp = K.part('headphones', 'head', K.hair_point(0, 1.0), uv='tube', color=PHONES)
bp = [K.hair_point(-90, .5, .02), K.hair_point(-60, .88, .016), K.hair_point(0, 1.0, .016), K.hair_point(60, .88, .016), K.hair_point(90, .5, .02)]
hp.tube([(p, .012, .014) for p in bp], n=4, caps=(False, False))
for sx in (1, -1):
    e0 = Vector(K.hair_point(sx * 90, .46, -.01)); e1 = Vector(K.hair_point(sx * 90, .46, .034))
    hp.tube([(tuple(e0), .038, .042), (tuple(e0 + (e1 - e0) * .5), .044, .048), (tuple(e1), .036, .04)], n=8, caps=(False, True))
    r = Vector(K.hair_point(sx * 45, .93, .018)); o = (r - Vector(K.hair_point(sx * 45, .93, 0))).normalized()
    hp.tube([(tuple(r), .04, .014), (tuple(r + o * .07 + Vector((0, 0, .03))), 0, 0)], n=4, caps=(True, False))

leg(K, .072, .84, .46, .1, (.072, .076), (.056, .06), (.056, .062), (.05, .054), PANTS, PANTS, SLIP,
    foot=(.05, .055, .22), splay=.01)
arm(K, (.15, .01, 1.3), (.192, .016, 1.05), (.2, .006, .85), (.034, .044), (.056, .058), (.046, .048), (.028, .031),
    TEE, SKIN, SKIN, hand=.95)
mirror_limbs(K)

relaxed_pose(K, head=(4, -6, -8), arm_out=6, elbow=(18, 26))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
