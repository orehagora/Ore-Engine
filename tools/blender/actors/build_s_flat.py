# s_flat: FF8-class countryside streamer, a sturdy older man of about 60 (700-1000 triangles, one 256x128 sheet).
# New for the library: a flat cap (low flat crown pulled forward over a short peak), an older man's face with grey
# stubble and bushy brows, a tweed jacket with elbow patches over a knitted waistcoat and a shirt with a tie, a
# scarf tucked in, cord trousers, brogues.
# Proportions: ~1.76 to the crown, head .24, shoulders ~.44 rounded, jacket hem ~.84, crotch ~.86.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_flat', out('s_flat'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, TWEED, CAP, TROUS, SHOE = '#c48c68', '#8a8680', '#6a5a3e', '#5a5040', '#4a3a2a', '#3a2418'

hips = K.part('hips', None, (0, 0, .96), uv='tube', color=TROUS)
hips.tube([((0, 0, .84), .112, .09), ((0, 0, .92), .152, .108), ((0, 0, 1.0), .15, .108)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.0), uv='frontback', color=TWEED)
torso.tube([((0, -.008, .97), .162, .118), ((0, -.014, 1.07), .162, .124), ((0, -.016, 1.24), .19, .132),
            ((0, .006, 1.385), .196, .12), ((0, .012, 1.455), .1, .078)], n=8, sq=.86, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.445), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.425), .05, .05), ((0, 0, 1.525), .046, .048)], n=6, caps=(False, False))
jh = K.part('jacket_hem', 'hips', (0, 0, .99), uv='frontback', color=TWEED)
jh.tube([((0, -.006, 1.04), .16, .118), ((0, -.006, .94), .17, .124), ((0, -.008, .84), .174, .128)], n=8, sq=.85, caps=(False, False))
col = K.part('collar', 'torso', (0, .01, 1.44), uv='tube', color=TWEED)
col.tube([((0, .012, 1.415), .13, .1, [1, 1, 1, .82, .82, 1, 1, 1]), ((0, .02, 1.475), .114, .09, [1, 1.05, 1.03, .68, .68, 1.03, 1.05, 1])], n=8, caps=(False, False))
for v in col.verts:
    if v.y < -.02: v.z -= .07 * min(1, (-v.y - .02) / .06)

# --- head: an older man, heavy brows, broad nose; short grey hair under a flat cap
K.head('neck', (0, -.046, 1.51), .24, style='real', jaw=1.1, nose=1.3, color=SKIN)
K.hair(front=.7, side=.45, back=.18, fringe=.06, side_len=.06, back_len=.08, thick=.14, lift=.07, clump=2, jitter=.5, crop=1, seed=3, color=HAIR)
cap = K.hat('cap', sit=.72, height=.16, color=CAP, n=10)
c = cap.pivot.copy()
zt = max(v.z for v in cap.verts)
for v in cap.verts:  # the flat crown: squashed down and pulled forward over the peak, wider at the sides
    t = (v.z - c.z) / max(zt - c.z, 1e-6)
    if t > .5:  # the crown's top: flattened and sloping down at the front onto the peak (a flat cap, not a peaked uniform cap)
        fr = max(0.0, (c.y - v.y) / .1)
        v.z = c.z + (v.z - c.z) * .7 - .04 * fr
        v.y -= .02 + .035 * fr
        v.x = c.x + (v.x - c.x) * 1.06
for v in K.parts['hat_peak'].verts:  # a short stiff peak, tipped down
    d = v.y - c.y
    if d < 0: v.y = c.y + d * .8; v.z += .006 * (-d) / .1   # short and nearly level, tucked under the crown's front

leg(K, .09, .93, .53, .1, (.082, .088), (.06, .064), (.06, .066), (.052, .056), TROUS, TROUS, SHOE,
    foot=(.046, .046, .25), hem=(.06, .064))
arm(K, (.205, .012, 1.41), (.264, .02, 1.13), (.276, .008, .905), (.038, .052), (.058, .064), (.054, .058), (.042, .046),
    TWEED, TWEED, SKIN, cuff=(.044, .048), hand=1.14)
mirror_limbs(K)

relaxed_pose(K, head=(4, -3, -8), arm_out=4, elbow=(14, 24))
K.face_yaw = -12; K.face_pitch = -1
K.finish(render=not os.environ.get('S_NORENDER'))
