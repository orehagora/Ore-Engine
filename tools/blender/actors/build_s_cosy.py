# s_cosy: FF8-class cosy streamer, a heavy-set man of about 30 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a big curly mop of hair, a full soft face with a short beard (painted), a heavy-set build
# (round belly, broad soft shoulders, thick neck and limbs) in a chunky knitted jumper with a roll collar, cord
# trousers, soft boots.
# Proportions: ~1.76 to the crown (curls ~1.85), head .24 wide, shoulders ~.46, belly depth ~.34, crotch ~.84.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_cosy', out('s_cosy'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, KNIT, TROUS, BOOT = '#d09a74', '#5a3a22', '#6a7a4a', '#5a4a3a', '#4a3424'

hips = K.part('hips', None, (0, 0, .93), uv='tube', color=TROUS)
hips.tube([((0, 0, .81), .13, .1), ((0, 0, .89), .182, .13), ((0, 0, .98), .18, .132)], n=8, sq=.85, caps=(False, False))
# the jumper: a ribbed band over the hips, the belly round and forward, soft broad shoulders
torso = K.part('torso', 'hips', (0, 0, .98), uv='frontback', color=KNIT)
torso.tube([((0, -.01, .89), .2, .156), ((0, -.012, .925), .205, .16), ((0, -.05, 1.06), .228, .188),
            ((0, -.03, 1.22), .228, .17), ((0, .004, 1.36), .214, .138), ((0, .012, 1.43), .12, .09)], n=8, sq=.9, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.42), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.4), .062, .062), ((0, 0, 1.5), .058, .06)], n=6, caps=(False, False))
# the jumper's thick roll collar
col = K.part('collar', 'torso', (0, .008, 1.42), uv='tube', color=KNIT)
col.tube([((0, .01, 1.4), .09, .086), ((0, .006, 1.44), .094, .09), ((0, .006, 1.475), .078, .076)], n=8, caps=(False, False))

# --- head: wide soft face, double chin feel (heavy jaw), a short beard (paint); a big curly mop
K.head('neck', (0, -.05, 1.49), .24, style='real', jaw=1.2, width=.24 * .76, nose=1.2, ears=False, color=SKIN)
# the curly mop: a lumpy ball of curls round the skull, built ring by ring (each column from the top of the mop down
# to the hairline on the skull; every other vertex pushed out so the outline is bumpy like curls), low over the brow
C = Vector(K._hp['c']) + Vector((0, .008, .03)); RX, RY, RZ = .14, .15, .13
surf = K._hp['surf']
YAWS = [i * 30 for i in range(12)]
def hairline(yaw):
    c = math.cos(math.radians(yaw)); return .5 + .27 * max(c, 0) - .26 * max(-c, 0)
def ball(yaw, f, k=1.0):
    y = math.radians(yaw); c = math.cos(y)
    pm = math.radians(62 + 50 * (1 - c) / 2 + 18 * max(-c, 0))
    ph = pm * f
    return C + Vector((math.sin(y) * math.sin(ph) * RX * k, -math.cos(y) * math.sin(ph) * RY * k, math.cos(ph) * RZ * k))
def foot(yaw):
    return Vector(surf(math.pi - math.radians(yaw), hairline(yaw), .006, 0))
hr = K.part('hair', 'head', tuple(C), uv='tube', color=HAIR, density=1.3)
rings = [[ball(a, f, 1.0 + (.09 if (i + j) % 2 else -.03)) for i, a in enumerate(YAWS)] for j, f in enumerate((.2, .45, .7, .92))]
rings.append([ball(a, 1.0, 1.04) * .55 + foot(a) * .45 for a in YAWS])
rings.append([foot(a) for a in YAWS])
hr.loft(rings, caps=(True, False))

leg(K, .1, .92, .5, .1, (.092, .1), (.07, .074), (.072, .078), (.06, .064), TROUS, TROUS, BOOT,
    foot=(.052, .055, .25), hem=(.066, .07))
arm(K, (.21, .012, 1.39), (.278, .02, 1.11), (.29, .008, .89), (.048, .06), (.07, .074), (.062, .066), (.048, .052),
    KNIT, KNIT, SKIN, cuff=(.05, .054), hand=1.2)
mirror_limbs(K)

relaxed_pose(K, head=(2, 3, 8), arm_out=8, elbow=(12, 22))
K.face_yaw = 14
K.finish(render=not os.environ.get('S_NORENDER'))
