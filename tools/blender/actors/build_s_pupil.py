# s_pupil: FF8-class school-kid streamer, a small boy of about 13 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a short neat bowl cut (straight fringe all round, no points), a small young face, a school
# blazer with lapels and a crest pocket (paint) over a shirt and striped tie, grey shorts... no: long school trousers,
# knee socks hidden, black school shoes. A small slight build.
# Proportions: ~1.52 to the crown, head .225 (6.7 heads), shoulders ~.30, blazer hem ~.78, crotch ~.72.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_pupil', out('s_pupil'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, BLAZER, TROUS, SHOE, SHIRT = '#d7a07c', '#2a2220', '#2a3a5a', '#55565a', '#1c1a1c', '#d0ccc4'

hips = K.part('hips', None, (0, 0, .8), uv='tube', color=TROUS)
hips.tube([((0, 0, .7), .092, .074), ((0, 0, .77), .118, .086), ((0, 0, .85), .112, .082)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .85), uv='frontback', color=BLAZER)
torso.tube([((0, -.004, .82), .126, .09), ((0, 0, .9), .12, .086), ((0, -.008, 1.04), .136, .096),
            ((0, .006, 1.165), .148, .09), ((0, .01, 1.23), .066, .052)], n=8, sq=.82, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.22), uv='tube', color=SKIN)
neck.tube([((0, .008, 1.2), .033, .035), ((0, 0, 1.3), .031, .034)], n=6, caps=(False, False))
col = K.part('collar', 'torso', (0, .008, 1.22), uv='tube', color=SHIRT)
col.tube([((0, .008, 1.2), .045, .045), ((0, .008, 1.245), .044, .044, [1, 1, 1, .9, .9, 1, 1, 1])], n=8, caps=(False, False))
# the blazer's skirt over the hips
jh = K.part('jacket_hem', 'hips', (0, 0, .84), uv='frontback', color=BLAZER)
jh.tube([((0, 0, .88), .122, .088), ((0, 0, .8), .13, .094), ((0, -.002, .74), .134, .098)], n=8, sq=.82, caps=(False, False))
lp = K.part('lapels', 'torso', (0, -.09, 1.1), uv='front', color=BLAZER)
for s in (1, -1):
    pts = [(s * .01, -.094, 1.0), (s * .04, -.1, 1.1), (s * .07, -.098, 1.18), (s * .05, -.086, 1.215), (s * .03, -.08, 1.21), (s * .016, -.094, 1.1)]
    lp.face(pts if s > 0 else list(reversed(pts)))

# --- head: young, soft, a little big for the body; a neat bowl cut: straight fringe and a clean level edge all round
K.head('neck', (0, -.034, 1.28), .228, width=.228 * .76, style='real', nose=.8, color=SKIN)
K.hair(front=.66, side=.48, back=.28, fringe=0, side_len=0, back_len=0, thick=.22, lift=.08, clump=1, jitter=0,
       seed=1, color=HAIR)

leg(K, .066, .78, .43, .08, (.062, .066), (.046, .05), (.046, .05), (.04, .044), TROUS, TROUS, SHOE,
    foot=(.038, .04, .2), hem=(.046, .05), splay=.008)
arm(K, (.14, .01, 1.18), (.176, .016, .95), (.184, .006, .76), (.03, .04), (.046, .05), (.04, .042), (.032, .034),
    BLAZER, BLAZER, SKIN, cuff=(.036, .038), hand=.9)
mirror_limbs(K)

relaxed_pose(K, head=(4, -4, -8), arm_out=4, elbow=(14, 22))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
