# s_worker: FF8-class construction-worker streamer, a sturdy woman of about 32 (700-1000 triangles, one 256x128 sheet).
# New for the library: a hard hat (smooth dome, a narrow brim that juts out at the front, a ridge painted), a
# high-visibility safety vest with reflective bands over a long-sleeved work shirt, work trousers with knee pads
# and a tool belt (paint), steel-toe work boots.
# Proportions: ~1.70 to the crown (hat ~1.76), head .225, shoulders ~.38, waist ~.26, crotch ~.84.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_worker', out('s_worker'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, VEST, SHIRT, TROUS, BOOT, HAT = '#b88458', '#3a2418', '#d0a020', '#4a5a6a', '#4a4a44', '#3a2a1e', '#d8a020'

hips = K.part('hips', None, (0, 0, .93), uv='tube', color=TROUS)
hips.tube([((0, 0, .81), .106, .086), ((0, 0, .89), .144, .1), ((0, 0, .975), .136, .096)], n=8, sq=.85, caps=(False, False))
# the vest over the shirt: boxy and stiff, a little longer than the waist
torso = K.part('torso', 'hips', (0, 0, .97), uv='frontback', color=VEST)
torso.tube([((0, -.004, .93), .15, .106), ((0, -.004, 1.02), .142, .1), ((0, -.012, 1.18), .16, .114),
            ((0, .006, 1.33), .17, .104), ((0, .01, 1.4), .078, .06)], n=8, sq=.86, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.39), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.37), .04, .042), ((0, 0, 1.47), .036, .039)], n=6, caps=(False, False))
col = K.part('collar', 'torso', (0, .008, 1.39), uv='tube', color=SHIRT)
col.tube([((0, .01, 1.37), .06, .056), ((0, .012, 1.42), .066, .06, [1, 1.04, 1, .75, .75, 1, 1.04, 1])], n=8, caps=(False, False))
for v in col.verts:
    if v.y < -.03: v.z -= .03

# --- head: strong friendly face; hair tied back in a short low tail, under a hard hat
K.head('neck', (0, -.04, 1.45), .225, style='real', woman=True, jaw=1.05, color=SKIN)
K.hair(front=.74, side=.48, back=.24, fringe=.12, side_len=.08, back_len=.06, thick=.14, lift=.07, clump=2, jitter=.5,
       sweep=.4, seed=2, color=HAIR)
hat = K.hat('brim', sit=.74, height=.44, brim=.1, n=10, color=HAT)
c = hat.pivot.copy()
for v in hat.verts:
    if v.z < c.z - .002 and v.y < c.y: v.y = c.y + (v.y - c.y) * 1.3; v.z += .006   # the front of the brim juts out

leg(K, .078, .9, .5, .1, (.074, .078), (.058, .062), (.056, .062), (.05, .054), TROUS, TROUS, BOOT,
    foot=(.05, .055, .24), hem=(.058, .062), splay=.012)
for v in K.parts['shin_L'].verts:  # knee pads
    if v.z > .5 and v.y < -.02: v.y -= .016
arm(K, (.17, .01, 1.36), (.218, .018, 1.1), (.228, .006, .88), (.034, .046), (.052, .056), (.046, .05), (.034, .038),
    SHIRT, SHIRT, SKIN, cuff=(.04, .042), hand=1.05)
mirror_limbs(K)

relaxed_pose(K, head=(2, 4, 8), arm_out=5, elbow=(14, 22))
K.face_yaw = 14
K.finish(render=not os.environ.get('S_NORENDER'))
