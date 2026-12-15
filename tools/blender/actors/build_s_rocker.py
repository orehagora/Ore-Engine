# s_rocker: FF8-class rock-music streamer, a woman of about 27 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: straight hair with a blunt straight-cut fringe at the brows and a long straight back falling
# past the shoulder blades, a cropped denim jacket with the sleeves pushed up, a band T-shirt, ripped black jeans,
# chunky boots.
# Proportions: ~1.68 to the crown, head .225, shoulders ~.32, jacket hem ~1.08 (cropped), crotch ~.83.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_rocker', out('s_rocker'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, DENIM, TEE, JEANS, BOOT = '#d7a07c', '#1e1a1c', '#4a6a8a', '#2a2a2e', '#26262c', '#1e1c1e'

hips = K.part('hips', None, (0, 0, .91), uv='tube', color=JEANS)
hips.tube([((0, 0, .8), .102, .082), ((0, 0, .87), .136, .096), ((0, 0, .955), .124, .088)], n=8, sq=.85, caps=(False, False))
# the band T-shirt below, the cropped jacket above: one torso tube, the jacket hem painted at the waist
torso = K.part('torso', 'hips', (0, 0, .95), uv='frontback', color=TEE)
torso.tube([((0, -.002, .925), .128, .09), ((0, 0, 1.0), .108, .078), ((0, -.012, 1.08), .128, .094), ((0, -.014, 1.17), .14, .104),
            ((0, .006, 1.315), .15, .094), ((0, .01, 1.38), .07, .054)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.37), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.35), .036, .038), ((0, 0, 1.455), .032, .035)], n=6, caps=(False, False))
# the denim jacket's collar standing round the back of the neck, open at the front
col = K.part('collar', 'torso', (0, .01, 1.37), uv='tube', color=DENIM)
col.tube([((0, .012, 1.34), .1, .08, [1, 1, 1, .8, .8, 1, 1, 1]), ((0, .02, 1.4), .088, .072, [1, 1.05, 1.03, .66, .66, 1.03, 1.05, 1])], n=8, caps=(False, False))
for v in col.verts:
    if v.y < -.02: v.z -= .06 * min(1, (-v.y - .02) / .05)
# cropped jacket hem: a short band standing off the waist, open at the front
jh = K.part('jacket_hem', 'torso', (0, 0, 1.08), uv='tube', color=DENIM)
jh.tube([((0, -.012, 1.11), .134, .1), ((0, -.012, 1.06), .132, .098)], n=8, sq=.85, caps=(False, False), gap=([3, 4], 0))

# --- head: young woman; straight blunt fringe at the brows, long straight hair falling down the back
K.head('neck', (0, -.038, 1.435), .225, style='real', woman=True, color=SKIN)
# 26 Nov 2026: the shell stops at the jaw; the long back is tapering 6-sided tubes (a back mass and a lock from each
# cheek) lying behind the shoulders, not the kit's flat curtain (side -.5, back -1.05) that hung through them.
K.hair(front=.65, side=.12, back=.1, fringe=0, side_len=.04, back_len=.06, flare=.1, clump=1, jitter=0,
       thick=.14, seed=1, color=HAIR)   # front rim low with no points = a blunt straight fringe at the brows
hb = K.part('hair_back', 'hair', (0, .1, 1.535), uv='tube', color=HAIR, share='hair')
hb.tube([((0, .08, 1.585), .085, .05), ((0, .12, 1.485), .095, .045), ((0, .145, 1.37), .11, .035), ((0, .145, 1.21), .105, .03),
         ((0, .12, 1.07), .07, .022), ((0, .11, 1.0), 0, 0)], n=6, caps=(True, False))
for sx, side in ((1, 'L'), (-1, 'R')):
    lk = K.part('hair_lock_' + side, 'hair', (sx * .085, 0, 1.525), uv='tube', color=HAIR, share='hair')
    lk.tube([((sx * .085, 0, 1.525), .028, .04), ((sx * .1, .04, 1.415), .034, .04), ((sx * .125, .125, 1.3), .03, .03),
             ((sx * .11, .135, 1.18), .026, .022), ((sx * .08, .12, 1.08), 0, 0)], n=5, caps=(True, False))

leg(K, .074, .87, .48, .1, (.068, .072), (.048, .052), (.05, .054), (.042, .046), JEANS, JEANS, BOOT,
    foot=(.044, .055, .22), splay=.01)
# sleeves pushed up: denim to below the elbow, a bunched ring there, bare forearms
arm(K, (.152, .01, 1.34), (.195, .016, 1.08), (.204, .006, .86), (.034, .044), (.046, .052), (.04, .044), (.028, .031),
    DENIM, SKIN, SKIN, hand=.95)
for v in K.parts['forearm_L'].verts:
    if v.z > 1.06: v.x = .195 + (v.x - .195) * 1.3; v.y = .016 + (v.y - .016) * 1.3
mirror_limbs(K)

relaxed_pose(K, head=(2, 5, -8), arm_out=5, elbow=(16, 26))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
