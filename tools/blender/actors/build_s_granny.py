# s_granny: FF8-class grandmother streamer, a small old woman of about 75 (700-1000 triangles, one 256x128 sheet).
# New for the library: an OLD WOMAN's face (wrinkles, soft jowls, reading glasses painted), grey hair pulled back
# into a round bun at the back of the head (part 'bun' under the hair), a slightly stooped small build, a knitted
# cardigan over a blouse, a long pleated skirt to mid-calf, thick stockings, sensible shoes.
# Proportions: ~1.56 to the crown, head .22, shoulders ~.32 rounded and forward, skirt hem ~.30, crotch ~.74.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_granny', out('s_granny'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, CARDI, SKIRT, SOCK, SHOE = '#c9946e', '#a8a49c', '#7a3a4a', '#4a4a5a', '#8a7a6a', '#3a2a22'

hips = K.part('hips', None, (0, 0, .82), uv='tube', color=SKIRT, island=(10, 8))
hips.tube([((0, 0, .72), .1, .08), ((0, 0, .88), .132, .096)], n=8, sq=.85, caps=(False, False))
# stooped: the chest ring forward, the shoulder ring forward and rounded, the neck forward
torso = K.part('torso', 'hips', (0, 0, .87), uv='frontback', color=CARDI)
torso.tube([((0, -.004, .84), .15, .108), ((0, -.006, .92), .142, .106), ((0, -.02, 1.06), .152, .112),
            ((0, -.008, 1.18), .16, .108), ((0, -.012, 1.245), .08, .064)], n=8, sq=.88, caps=(False, False))
neck = K.part('neck', 'torso', (0, -.012, 1.235), uv='tube', color=SKIN)
neck.tube([((0, -.01, 1.215), .036, .038), ((0, -.03, 1.31), .033, .036)], n=6, caps=(False, False))
# the cardigan's hem over the skirt, and the long pleated skirt
jh = K.part('cardi_hem', 'hips', (0, 0, .86), uv='frontback', color=CARDI)
jh.tube([((0, -.004, .9), .148, .108), ((0, -.004, .8), .158, .116), ((0, -.006, .74), .162, .12)], n=8, sq=.86, caps=(False, False))
sk = K.part('skirt', 'hips', (0, 0, .86), uv='tube', color=SKIRT)
sk.tube([((0, 0, .86), .13, .096), ((0, 0, .72), .152, .114), ((0, -.006, .3), .2, .16, [1, 1.03, 1, .97, 1, 1.03, 1, .97, 1, 1.03])],
        n=10, sq=.9, caps=(False, False))
col = K.part('collar', 'torso', (0, -.01, 1.235), uv='tube', color='#d0ccc4')
col.tube([((0, -.01, 1.22), .05, .048), ((0, -.012, 1.255), .056, .054, [1, 1, 1, .8, .8, 1, 1, 1])], n=8, caps=(False, False))

# --- head: an old woman's face; grey hair pulled back into a round bun
K.head('neck', (0, -.07, 1.29), .22, style='real', woman=True, nose=1.15, color=SKIN)
K.hair(front=.8, side=.46, back=.28, fringe=0, side_len=.04, back_len=0, thick=.15, lift=.08, clump=1, jitter=.2, seed=2, color=HAIR)
c = Vector(K.hair_point(180, .62, .03)); o = Vector((0, 1, .25)).normalized()
bn = K.part('bun', 'hair', tuple(c), uv='tube', color=HAIR)
bn.tube([(tuple(c - o * .035), 0, 0), (tuple(c - o * .02), .048, .044), (tuple(c + o * .02), .06, .056),
         (tuple(c + o * .055), .045, .042), (tuple(c + o * .07), 0, 0)], n=6, caps=(False, False))

leg(K, .066, .76, .42, .08, (.06, .064), (.044, .048), (.048, .052), (.036, .04), SOCK, SOCK, SHOE, foot=(.04, .045, .2), splay=.008)
arm(K, (.15, -.006, 1.2), (.19, .0, .97), (.198, -.01, .77), (.034, .044), (.052, .056), (.044, .046), (.034, .036),
    CARDI, CARDI, SKIN, cuff=(.038, .04), hand=.95)
mirror_limbs(K)

relaxed_pose(K, head=(-4, 4, -8), arm_out=5, elbow=(18, 26))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
