# s_gamer: FF8-class gamer streamer, a young man of about 22 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a hooded sweatshirt with the hood UP (part 'hood' on the head, open round the face),
# round glasses (painted), a baggy hoodie with a front pouch and drawstrings, loose jeans, chunky trainers.
# Proportions: ~1.76 to the crown, head .235 (young face width .72), shoulders ~.40 soft and rounded, hoodie hem ~.93.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_gamer', out('s_gamer'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, HOOD, JEANS, SHOE = '#d09a74', '#2a2422', '#4a4e58', '#3a4a66', '#d8d4cc'

# --- trunk: a soft baggy hoodie, little waist, rounded shoulders; hem band over the jeans
hips = K.part('hips', None, (0, 0, .96), uv='tube', color=JEANS)
hips.tube([((0, 0, .84), .11, .088), ((0, 0, .92), .148, .102), ((0, 0, 1.0), .14, .098)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.0), uv='frontback', color=HOOD)
torso.tube([((0, -.004, .935), .168, .124), ((0, -.006, .965), .172, .126), ((0, -.008, 1.1), .17, .128),
            ((0, -.008, 1.27), .19, .136), ((0, .01, 1.405), .19, .12), ((0, .014, 1.47), .1, .08)], n=8, sq=.88, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.46), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.44), .046, .046), ((0, 0, 1.54), .042, .045)], n=6, caps=(False, False))

# --- head and a short dark fringe under the hood
K.head('neck', (0, -.042, 1.51), .235, width=.235 * .72, style='real', ears=False, color=SKIN)
K.hair(front=.72, side=.47, back=.2, fringe=.11, side_len=.06, back_len=.06, thick=.14, lift=.07, clump=2, jitter=.5,
       sweep=0, seed=1, color=HAIR)
# the hood: a soft shell round the hair, closed over the top and back, open round the face, its lower edge
# spreading onto the shoulders behind the neck. Rings from the top down, built on the hair's own outline.
def hring(t, o, k=1.0, dy=0.0):
    L, R, F, B = (Vector(K.hair_point(a, t, o)) for a in (90, -90, 0, 180))
    return ((((L.x + R.x) / 2), (F.y + B.y) / 2 + dy, max(L.z, F.z, B.z)), (L.x - R.x) / 2 * k, (B.y - F.y) / 2 * k)
hd = K.part('hood', 'head', K.hair_point(0, .9), uv='tube', color=HOOD)
rings = [hring(1.0, .03, .55), hring(.85, .034, 1.04), hring(.55, .034, 1.06, .006), hring(.22, .032, 1.1, .02), hring(-.06, .03, 1.3, .04), hring(-.25, .03, 1.5, .05)]
rings = [((c[0], c[1], c[2]), rx, ry) for c, rx, ry in rings]
rings[0] = ((rings[0][0][0], rings[0][0][1] + .01, rings[0][0][2] + .012), rings[0][1], rings[0][2])
hd.tube([(Vector(rings[0][0]) + Vector((0, .01, .012)), 0, 0)] + rings, n=10, caps=(False, False), gap=([3, 4, 5], 2))

# --- legs: loose jeans, a little baggy at the knee, flaring over chunky trainers
leg(K, .086, .93, .52, .1, (.08, .086), (.062, .066), (.062, .066), (.058, .062), JEANS, JEANS, SHOE,
    foot=(.05, .055, .25), hem=(.064, .066))
# --- arms: baggy hoodie sleeves bunching at a ribbed cuff; hands
arm(K, (.195, .012, 1.42), (.255, .02, 1.15), (.266, .008, .91), (.04, .052), (.05, .06), (.056, .06), (.046, .05),
    HOOD, HOOD, SKIN, cuff=(.04, .044), hand=1.08)
mirror_limbs(K)

relaxed_pose(K, head=(4, 3, -8), arm_out=3, elbow=(16, 28))
K.face_yaw = -12; K.face_pitch = 0
K.finish(render=not os.environ.get('S_NORENDER'))
