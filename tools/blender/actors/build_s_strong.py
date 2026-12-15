# s_strong: FF8-class muscular streamer, a big man of about 35 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a shaved BALD head (no hair part at all, so taking his "hair" makes anyone bald), a full short
# beard (painted), a muscular build in a tank top: very wide V-shaped chest, bare thick arms with big shoulders,
# cargo trousers, boots.
# Proportions: ~1.82 to the crown, head .24 (small for the body), shoulders ~.52, waist ~.30, crotch ~.88.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_strong', out('s_strong'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, TANK, TROUS, BOOT = '#b07850', '#d0ccc4', '#5a5a3e', '#2a2420'

hips = K.part('hips', None, (0, 0, .98), uv='tube', color=TROUS)
hips.tube([((0, 0, .85), .118, .094), ((0, 0, .94), .16, .11), ((0, 0, 1.03), .152, .104)], n=8, sq=.85, caps=(False, False))
# the tank top: a narrow waist flaring to a huge chest and lats; the shoulder ring is NARROWER than the shoulders so
# the bare deltoids and traps show outside the straps
torso = K.part('torso', 'hips', (0, 0, 1.02), uv='frontback', color=TANK)
torso.tube([((0, -.004, .99), .162, .112), ((0, -.002, 1.08), .158, .11), ((0, -.024, 1.24), .228, .148),
            ((0, -.01, 1.36), .23, .14), ((0, .012, 1.44), .17, .11), ((0, .014, 1.5), .08, .066)], n=8, sq=.82, caps=(False, False))
# trapezius: the bare muscle sloping from the neck to the shoulders, above the tank top's straps
tr = K.part('traps', 'torso', (0, .012, 1.46), uv='tube', color=SKIN)
tr.tube([((0, .016, 1.43), .2, .115), ((0, .014, 1.48), .145, .09), ((0, .01, 1.52), .08, .07)], n=8, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.5), uv='tube', color=SKIN)
neck.tube([((0, .012, 1.48), .074, .07), ((0, 0, 1.55), .064, .064)], n=6, caps=(False, False))

# --- head: square heavy jaw, a broad nose; shaved bald (no hair part), the short beard is paint
K.head('neck', (0, -.05, 1.535), .24, style='real', jaw=1.22, nose=1.25, width=.24 * .7, color=SKIN)

leg(K, .095, .95, .54, .11, (.092, .098), (.068, .072), (.07, .076), (.056, .06), TROUS, TROUS, BOOT,
    foot=(.054, .06, .26), hem=(.068, .072))
# --- arms: big bare arms: a round deltoid, a thick biceps, a heavy forearm narrowing to the wrist
arm(K, (.22, .012, 1.45), (.3, .025, 1.17), (.315, .01, .93), (.05, .06), (.082, .086), (.064, .068), (.046, .05),
    SKIN, SKIN, SKIN, hand=1.22)
mirror_limbs(K)

relaxed_pose(K, head=(2, -3, -8), arm_out=8, elbow=(14, 22))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
