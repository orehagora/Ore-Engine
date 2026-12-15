# s_balding: FF8-class streamer, a heavy-set man of about 35 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: BALDING hair, a horseshoe: bare crown and forehead, a thick band of hair from temple to temple
# round the back of the head, falling SHOULDER-LENGTH at the sides and back (tapering 6-sided tubes, no flat strips),
# a short full beard (painted), a plain loose long-sleeved top, trousers, boots. Body copied from build_s_cosy.py.
# Proportions: ~1.74 to the crown, head .24 wide, shoulders ~.46, belly depth ~.34, crotch ~.84.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_balding', out('s_balding'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, TOP, TROUS, BOOT = '#d09a74', '#5a3a22', '#4a4a50', '#3a3a42', '#3a2a20'

hips = K.part('hips', None, (0, 0, .93), uv='tube', color=TROUS)
hips.tube([((0, 0, .81), .13, .1), ((0, 0, .89), .182, .13), ((0, 0, .98), .18, .132)], n=8, sq=.85, caps=(False, False))
# a plain loose top: the belly round and forward, soft broad shoulders, a simple crew neck
torso = K.part('torso', 'hips', (0, 0, .98), uv='frontback', color=TOP)
torso.tube([((0, -.01, .89), .2, .156), ((0, -.012, .925), .205, .16), ((0, -.05, 1.06), .228, .188),
            ((0, -.03, 1.22), .228, .17), ((0, .004, 1.36), .214, .138), ((0, .012, 1.43), .12, .09)], n=8, sq=.9, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.42), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.4), .062, .062), ((0, 0, 1.5), .058, .06)], n=6, caps=(False, False))

# --- head: wide soft face, heavy jaw, a short beard (paint)
K.head('neck', (0, -.05, 1.49), .24, style='real', jaw=1.2, width=.24 * .76, nose=1.2, ears=False, color=SKIN)
surf = K._hp['surf']
# the horseshoe: a thick band round the skull from temple to temple by the back, the crown and forehead left bare.
# Rows across the band (inner top on the skull, outer top, outer middle, outer bottom, inner bottom), each a row of
# points from one temple (yaw 65) round the back to the other (yaw 295); the band thins to nothing at the temples.
YAWS = list(range(65, 300, 23))
def row(t, off):
    pts = []
    for yaw in YAWS:
        k = min(1.0, min(yaw - 65, 295 - yaw) / 35 + .25)  # thinner towards the temples
        top = t if t < .5 else .5 + (t - .5) * (.75 + .25 * k)  # the band is lower at the temples, highest at the back
        pts.append(Vector(surf(math.pi - math.radians(yaw), top, .004 + off * k, 0)))
    return pts
hr = K.part('hair', 'head', tuple(K._hp['c']), uv='tube', color=HAIR, density=1.3)
hr.loft([row(.74, 0), row(.75, .026), row(.55, .036), row(.36, .034), row(.33, 0)], caps=(False, False),
        gap=([len(YAWS) - 1], 0))  # no quads across the face: the band is open at the front
# the long part: a back mass and a lock at each side, hanging from the band to the shoulders, outside the collar
B = Vector(surf(0, .42, .03, 0))
hb = K.part('hair_back', 'hair', tuple(B), uv='tube', color=HAIR, share='hair')
hb.tube([((0, B.y - .02, B.z + .02), .085, .045), ((0, B.y + .02, B.z - .08), .1, .042), ((0, B.y + .06, B.z - .17), .1, .034),
         ((0, B.y + .07, B.z - .23), 0, 0)], n=6, caps=(True, False))
for sx, side in ((1, 'L'), (-1, 'R')):
    S = Vector(surf(math.pi / 2 * sx if sx > 0 else 3 * math.pi / 2, .45, .03, 0))
    lk = K.part('hair_lock_' + side, 'hair', tuple(S), uv='tube', color=HAIR, share='hair')
    # 25 Nov 2026 (hair agent): the locks hug the jaw and neck and fall BEHIND the shoulders (they splayed out like
    # pigtails: rooted at the ear they hung straight down while the face narrows to the chin)
    lk.tube([((S.x - sx * .004, S.y + .02, S.z), .026, .042), ((S.x - sx * .012, S.y + .05, S.z - .08), .026, .04),
             ((S.x - sx * .03, S.y + .1, S.z - .16), .024, .032), ((S.x - sx * .036, S.y + .13, S.z - .22), 0, 0)], n=6, caps=(True, False))

leg(K, .1, .92, .5, .1, (.092, .1), (.07, .074), (.072, .078), (.06, .064), TROUS, TROUS, BOOT,
    foot=(.052, .055, .25), hem=(.066, .07))
arm(K, (.21, .012, 1.39), (.278, .02, 1.11), (.29, .008, .89), (.048, .06), (.07, .074), (.062, .066), (.048, .052),
    TOP, TOP, SKIN, cuff=(.05, .054), hand=1.2)
mirror_limbs(K)

relaxed_pose(K, head=(2, 3, 8), arm_out=8, elbow=(12, 22))
K.face_yaw = 14
K.finish(render=not os.environ.get('S_NORENDER'))
