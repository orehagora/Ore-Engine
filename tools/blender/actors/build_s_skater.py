# s_skater: FF8-class skater streamer, a freckled boy of about 15 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a baseball cap worn BACKWARDS (peak at the back of the head), a freckled teenage face, a
# baggy short-sleeved T-shirt, knee-length baggy shorts, bare shins with tube socks, chunky skate shoes.
# Proportions: ~1.62 to the crown, head .23 (6.9 heads, a teen), shoulders ~.34 narrow, crotch ~.79, shorts hem ~.56.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_skater', out('s_skater'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, TEE, SHORTS, CAP, SOCK, SHOE = '#d7a07c', '#8a5a2a', '#c8a030', '#4a5a6a', '#2a3a6a', '#d0ccc4', '#3a3a40'

hips = K.part('hips', None, (0, 0, .87), uv='tube', color=SHORTS)
hips.tube([((0, 0, .77), .1, .08), ((0, 0, .85), .132, .094), ((0, 0, .93), .126, .09)], n=8, sq=.85, caps=(False, False))
# baggy T-shirt: hangs straight from the shoulders to below the waist, slim teen frame inside
torso = K.part('torso', 'hips', (0, 0, .92), uv='frontback', color=TEE)
torso.tube([((0, -.004, .835), .148, .104), ((0, -.004, .87), .148, .104), ((0, -.006, 1.0), .142, .1),
            ((0, -.008, 1.15), .158, .108), ((0, .008, 1.27), .164, .1), ((0, .012, 1.335), .078, .06)], n=8, sq=.88, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.33), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.31), .038, .04), ((0, 0, 1.41), .035, .038)], n=6, caps=(False, False))

# --- head: young, round-ish, freckles painted; a short shaggy mop under the backwards cap
K.head('neck', (0, -.04, 1.39), .23, width=.23 * .74, style='real', nose=.85, color=SKIN)
K.hair(front=.7, side=.46, back=.2, fringe=.14, side_len=.08, back_len=.12, thick=.16, lift=.08, clump=2, jitter=.6,
       sweep=-.2, seed=6, color=HAIR)
cap = K.hat('cap', sit=.72, height=.3, color=CAP)
c = cap.pivot.copy()
zt = max(v.z for v in cap.verts)
for v in cap.verts:  # a baseball cap's crown is a soft dome, not the flaring crown of a peaked uniform cap
    t = (v.z - c.z) / max(zt - c.z, 1e-6)
    if t > .99: v.z += .025                                                     # the button on top of the dome
    elif t > .5: v.x = c.x + (v.x - c.x) * .74; v.y = c.y + (v.y - c.y) * .74 - .006; v.z -= .006
    elif t > .1: v.x = c.x + (v.x - c.x) * 1.02; v.y = c.y + (v.y - c.y) * 1.02
for name in ('hat', 'hat_peak'):  # turn the whole cap round so the peak is at the back
    for v in K.parts[name].verts:
        v.x = c.x - (v.x - c.x); v.y = c.y - (v.y - c.y)
for v in K.parts['hat_peak'].verts: v.z += .012  # the peak rides up over the back hair

# --- legs: baggy shorts to the knee (thigh part), bare shins, socks, chunky skate shoes
th = K.part('thigh_L', 'hips', (.076, 0, .82), uv='tube', color=SHORTS)
th.tube([((.076, 0, .84), .078, .08), ((.088, -.008, .64), .082, .084), ((.09, -.008, .56), .086, .088)], n=6, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.088, -.01, .53), uv='tube', color=SKIN)
sh.tube([((.088, -.01, .6), .04, .044), ((.09, -.01, .47), .042, .046), ((.093, .004, .34), .044, .048, [1.12, 1.05, 1, .95, 1, 1.05]),
         ((.096, .008, .2), .036, .038), ((.098, .008, .09), .034, .036)], n=6, caps=(False, False))
ft = K.part('foot_L', 'shin_L', (.098, .008, .08), uv='side', color=SHOE)
ft.tube([((.098, .05, .055), .05, .055), ((.102, -.05, .05), .056, .05), ((.107, -.17, .03), .046, .03)], n=6, sq=.6, up=(0, 0, 1))
# short wide sleeves, thin bare arms
arm(K, (.16, .012, 1.3), (.205, .018, 1.05), (.212, .006, .83), (.034, .044), (.054, .056), (.034, .036), (.026, .03),
    TEE, SKIN, SKIN, hand=1.0, sleeve_end=1.18)
mirror_limbs(K)

relaxed_pose(K, head=(4, -4, -10), arm_out=5, elbow=(18, 26), knee=18)
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
