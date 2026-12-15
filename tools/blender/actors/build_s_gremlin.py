# s_gremlin: FF8-class green gremlin streamer (non-human, humanoid part names), a small impish creature about 1.25
# tall (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a big bald green head (4 heads tall) with huge pointed ears (part 'ears', they stay with the
# face), a long hooked nose, a wide toothy grin, a pot belly, a ragged sleeveless tunic tied with a rope belt,
# long arms with big hands, short bandy legs and big bare clawed feet.
# Proportions: ~1.25 to the crown, head .3 (4.2 heads), shoulders ~.34, belly depth ~.28, crotch ~.50.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_gremlin', out('s_gremlin'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, TUNIC, ROPE = '#6a8a3a', '#6a5a3e', '#a08a5a'

hips = K.part('hips', None, (0, 0, .56), uv='tube', color=TUNIC)
hips.tube([((0, 0, .47), .1, .08), ((0, 0, .54), .13, .1), ((0, 0, .6), .13, .1)], n=8, sq=.85, caps=(False, False))
# a pot belly pushed forward, narrow sloping shoulders, a little hunched
torso = K.part('torso', 'hips', (0, 0, .6), uv='frontback', color=TUNIC)
torso.tube([((0, -.01, .57), .14, .11), ((0, -.04, .66), .16, .15), ((0, -.03, .76), .15, .14),
            ((0, .0, .86), .15, .11), ((0, .02, .91), .07, .06)], n=8, sq=.9, caps=(False, False))
neck = K.part('neck', 'torso', (0, .02, .9), uv='tube', color=SKIN)
neck.tube([((0, .025, .88), .045, .045), ((0, .0, .97), .042, .044)], n=6, caps=(False, False))
# the ragged tunic's skirt: a short flared hem with a jagged edge
tn = K.part('tunic_hem', 'hips', (0, 0, .58), uv='tube', color=TUNIC)
tn.tube([((0, -.01, .6), .142, .112), ((0, -.012, .5), .16, .126), ((0, -.012, .4), .172, .136)], n=10, sq=.9, caps=(False, False))
for i, v in enumerate(tn.verts):
    if v.z < .42: v.z += .035 * ((i * 7) % 3) / 2

# --- head: big bald head, huge pointed ears, a long hooked nose, a wide grin
K.head('neck', (0, -.03, .95), .3, style='real', width=.3 * .82, jaw=.9, nose=1.9, ears=False, mouth_w=1.5, color=SKIN)
ex, ey, ez = K.marks['ear_L']
ea = K.part('ears', 'head', (ex, ey, ez), uv='side', color=SKIN, density=2)
ea.tube([((ex - .006, ey, ez + .01), .045, .014), ((ex + .07, ey + .02, ez + .035), .032, .01), ((ex + .17, ey + .05, ez + .08), 0, 0)], n=4, caps=(True, False))  # a solid pointed ear
ea.mirror_x()

# --- legs: short and bandy, big bare feet with long toes
leg(K, .075, .52, .3, .07, (.06, .064), (.045, .048), (.048, .052), (.038, .04), SKIN, SKIN, SKIN, foot=(.055, .045, .22), splay=.03)
# --- arms: long thin arms, big hands
arm(K, (.15, .03, .86), (.2, .03, .64), (.21, .01, .44), (.03, .036), (.04, .044), (.032, .034), (.026, .028),
    SKIN, SKIN, SKIN, hand=1.3)
mirror_limbs(K)

relaxed_pose(K, head=(-4, 6, -10), arm_out=6, elbow=(20, 30), knee=16)
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
