# h_mascot: platformer lead, an original small cartoon hero (a boy of about 10, chibi: about 4 heads tall),
# FF8-class budget (700-1000 triangles, one 256x128 sheet), no reference.
# Shape: a big round head with big eyes and a wide grin, a spiky fringe poking out under a tied bandana whose two
# knot tails stick out behind, a short puffy zip jacket, flared shorts to the knee, big chunky gloves and huge sneakers.
# Proportions: ~1.2 to the bandana, head .3, shoulders ~.30, crotch ~.40.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, shrink, strand
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_mascot', out('h_mascot'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, JACKET, SHORTS, GLOVE, SHOE, BAND = '#a8704a', '#3a2a22', '#d0a030', '#2e3c66', '#e0e0d8', '#c04a2a', '#2a8a7a'

hips = K.part('hips', None, (0, 0, .47), uv='tube', color=SHORTS)
hips.tube([((0, 0, .38), .1, .085), ((0, 0, .45), .132, .1), ((0, 0, .52), .128, .096)], n=8, sq=.85, caps=(False, False))
# a short round puffy jacket: wide chest, slight belly, narrow at the neck
torso = K.part('torso', 'hips', (0, 0, .51), uv='frontback', color=JACKET)
torso.tube([((0, -.004, .49), .14, .108), ((0, -.008, .56), .145, .112), ((0, -.012, .66), .155, .114),
            ((0, 0, .74), .15, .1), ((0, .006, .79), .075, .064)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .004, .78), uv='tube', color=SKIN)
neck.tube([((0, .006, .77), .05, .05), ((0, 0, .85), .046, .048)], n=6, caps=(False, False))
# the jacket's stand-up collar
col = K.part('collar', 'torso', (0, .006, .78), uv='tube', color=JACKET)
col.tube([((0, .006, .76), .084, .072), ((0, .01, .815), .072, .064, [1, 1.05, 1.05, .85, .85, 1.05, 1.05, 1])], n=8, caps=(False, False))

# --- head: big cartoon head (KH-style big eyes, small nose, wide grin); spiky fringe under a tied bandana
K.head('neck', (0, -.03, .83), .3, style='anime', nose=.6, mouth_w=1.35, color=SKIN)
K.hair(front=.68, side=.38, back=.04, fringe=.26, side_len=.1, back_len=.12, thick=.26, lift=.1, sub=2, points=1,
       jitter=.5, clump=2.2, sweep=.2, curl=.2, show_brows=True, seed=2, color=HAIR)
band = K.hat('beanie', sit=.74, height=.3, color=BAND, n=8)
# the knot at the back of the bandana and its two tails sticking out behind
kp = Vector(K.hair_point(180, .72, .02))
for s, sx in (('L', 1), ('R', -1)):
    strand(K, 'hat_tail_' + s, 'hat', [kp, kp + Vector((.035 * sx, .06, -.01)), kp + Vector((.07 * sx, .11, -.05)), kp + Vector((.09 * sx, .15, -.1))],
           [.028, .03, .022, 0], BAND, n=5, flat=.35)

leg(K, .068, .44, .25, .085, (.078, .082), (.08, .08), (.046, .05), (.038, .04), SHORTS, SKIN, SHOE,
    foot=(.068, .075, .25), splay=.012)
shrink(K.parts['shin_L'], .2, .3, .077, -.01, .62)   # the shorts' flared hem steps in to the bare knee
arm(K, (.15, .006, .74), (.205, .014, .6), (.215, .004, .47), (.036, .046), (.058, .06), (.04, .042), (.032, .034),
    JACKET, SKIN, GLOVE, cuff=(.052, .054), hand=1.15)
mirror_limbs(K)

relaxed_pose(K, head=(3, -3, -8), arm_out=12, elbow=(14, 26))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
