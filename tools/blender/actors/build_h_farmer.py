# h_farmer: farming-sim lead, an ORIGINAL farmer, a short plump cheerful woman of about 60 (700-1000 triangles,
# one 256x128 sheet), no reference, no logos.
# Shape: a tall-crowned straw hat with a wide drooping brim and a cloth band (K.hat 'brim' = swappable headwear),
# grey hair in a short plait over one shoulder (part 'plait' under 'hair'), a neckerchief, a long-sleeved check shirt
# under bib overalls with a big bib pocket (painted) and wide legs rolled into tall rubber boots, work gloves.
# Proportions: ~1.58 to the crown (hat ~1.70), head .23, round soft shoulders ~.38, wide waist ~.34, crotch ~.74.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, strand
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_farmer', out('h_farmer'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SHIRT, OVERALL, BOOT, STRAW, SCARF, GLOVE = '#c89068', '#a8a49c', '#8a4a3a', '#5a6a4a', '#2e3a2a', '#c8a860', '#c8a040', '#a08a60'

hips = K.part('hips', None, (0, 0, .82), uv='tube', color=OVERALL)
hips.tube([((0, 0, .72), .12, .1), ((0, 0, .8), .16, .124), ((0, 0, .9), .162, .126)], n=8, sq=.85, caps=(False, False))
# a round, soft torso: belly and bust fuller than the shoulders
torso = K.part('torso', 'hips', (0, 0, .89), uv='frontback', color=OVERALL)
torso.tube([((0, -.006, .87), .164, .128), ((0, -.016, .97), .168, .138), ((0, -.022, 1.1), .17, .132),
            ((0, 0, 1.22), .16, .11), ((0, .01, 1.29), .076, .062)], n=8, sq=.88, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.28), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.26), .04, .042), ((0, 0, 1.36), .036, .039)], n=6, caps=(False, False))
nk = K.part('neckerchief', 'torso', (0, .008, 1.28), uv='tube', color=SCARF)
nk.tube([((0, .01, 1.255), .068, .062), ((0, .012, 1.3), .058, .054)], n=8, caps=(False, False), rect=(0, 0, 1, .5))
nk.tube([((0, -.05, 1.27), .045, .01), ((0, -.07, 1.22), .025, .008), ((0, -.075, 1.19), 0, 0)], n=4, caps=(False, False), rect=(0, .5, 1, 1))

# --- head: round kind old face, smiling; grey hair with a short plait over the left shoulder; a big straw hat
K.head('neck', (0, -.04, 1.35), .23, style='real', woman=True, nose=1.2, color=SKIN)
K.hair(front=.74, side=.4, back=.2, fringe=.08, side_len=.06, back_len=.06, thick=.14, lift=.06, clump=2, jitter=.4, sweep=.3, seed=2, color=HAIR)
p0 = Vector(K.hair_point(115, .3, -.01))
strand(K, 'plait', 'hair', [p0, p0 + Vector((.02, -.03, -.06)), p0 + Vector((.025, -.06, -.14)), p0 + Vector((.02, -.075, -.21)), p0 + Vector((.018, -.08, -.25))],
       [.03, .03, .026, .02, 0], HAIR, n=5, flat=.85)
hat = K.hat('brim', sit=.76, height=.62, brim=.62, n=12, color=STRAW)
c = hat.pivot.copy()
for v in hat.verts:   # the wide brim droops down all round, a little more at the back, with a soft wave
    if v.z < c.z - .004:
        a = math.atan2(v.x - c.x, v.y - c.y); r = math.hypot(v.x - c.x, v.y - c.y)
        v.z -= .025 * max(0, r - .1) / .12 + .01 * math.sin(a * 4) + .015 * max(0, math.cos(a)) - .012 * max(0, -math.cos(a))

leg(K, .08, .8, .44, .1, (.082, .088), (.07, .074), (.066, .07), (.06, .064), OVERALL, BOOT, BOOT, foot=(.048, .052, .23), splay=.012)
for v in K.parts['shin_L'].verts:   # the rubber boot tops stand wide below the knee
    if v.z > .37: v.x = .089 + (v.x - .089) * 1.18; v.y = -.004 + (v.y + .004) * 1.18
arm(K, (.17, .01, 1.24), (.214, .016, .99), (.222, .006, .78), (.038, .046), (.056, .06), (.05, .052), (.04, .042),
    SHIRT, SHIRT, GLOVE, cuff=(.048, .05), hand=1.08)
mirror_limbs(K)

relaxed_pose(K, head=(3, -4, -8), arm_out=10, elbow=(16, 24))
K.face_yaw = -12; K.face_pitch = -8
K.finish(render=not os.environ.get('S_NORENDER'))
