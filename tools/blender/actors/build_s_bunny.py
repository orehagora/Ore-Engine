# s_bunny: FF8-class cute streamer, a young woman of about 19 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a hairband with tall bunny ears (headwear part 'bunny_band'), hair with two round buns high
# on the head (parts 'bun_L/R' under the hair), a short fringe; a denim pinafore dress over a striped long-sleeved top,
# a short A-line skirt, striped knee socks, chunky strap shoes.
# Proportions: ~1.62 to the crown (ears ~1.82), head .225, shoulders ~.30, waist ~.20, skirt hem ~.66, crotch ~.80.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_bunny', out('s_bunny'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, DENIM, TOP, SOCK, SHOE, BAND = '#d7a07c', '#c8a0a8', '#4a6a8a', '#d0ccc4', '#d0ccc4', '#3a2a2a', '#e0d8dc'

hips = K.part('hips', None, (0, 0, .88), uv='tube', color=DENIM, island=(10, 8))
hips.tube([((0, 0, .78), .098, .078), ((0, 0, .94), .122, .086)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .93), uv='frontback', color=DENIM)
torso.tube([((0, -.002, .91), .126, .088), ((0, 0, .98), .1, .074), ((0, -.014, 1.13), .13, .098),
            ((0, .006, 1.27), .136, .088), ((0, .01, 1.335), .066, .05)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.325), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.305), .035, .037), ((0, 0, 1.41), .032, .035)], n=6, caps=(False, False))
sk = K.part('skirt', 'hips', (0, 0, .93), uv='tube', color=DENIM)
sk.tube([((0, 0, .955), .106, .078), ((0, .002, .86), .16, .128), ((0, -.006, .66), .22, .18, [1, 1.03, 1, .97, 1, 1.03, 1, .97])],
        n=8, sq=.9, caps=(False, False))

# --- head: young, round soft face; pastel hair with a short fringe, two buns, the bunny-ear hairband
K.head('neck', (0, -.038, 1.39), .225, style='real', woman=True, color=SKIN)
K.hair(front=.74, side=.4, back=.22, fringe=.2, side_len=.14, back_len=.08, thick=.15, lift=.08, clump=2, jitter=.5,
       show_brows=True, seed=1, color=HAIR)
def bun(sx):
    c = Vector(K.hair_point(sx * 70, .86, .035)); o = (c - Vector(K.hair_point(sx * 70, .86, 0))).normalized()
    b = K.part('bun_' + ('L' if sx > 0 else 'R'), 'hair', tuple(c), uv='tube', color=HAIR)
    b.tube([(tuple(c - o * .03), 0, 0), (tuple(c - o * .02), .04, .04), (tuple(c + o * .015), .052, .052),
            (tuple(c + o * .05), .04, .04), (tuple(c + o * .062), 0, 0)], n=6, caps=(False, False))
bun(1); K.mirror('bun_L', 'bun_R', parent='hair')
# the hairband: a thin strip over the crown from ear to ear, two tall ears standing from it, bent a little back
bp = [K.hair_point(-90, .5, .006), K.hair_point(-50, .9, .006), K.hair_point(0, 1.0, .006), K.hair_point(50, .9, .006), K.hair_point(90, .5, .006)]
bb = K.part('bunny_band', 'head', bp[2], uv='tube', color=BAND)
bb.tube([(p, .01, .012) for p in bp], n=4, caps=(True, True))
for sx in (1, -1):
    r = Vector(K.hair_point(sx * 28, .97, .004))
    bb.tube([(tuple(r), .024, .012), (tuple(r + Vector((sx * .02, .01, .07))), .038, .013), (tuple(r + Vector((sx * .04, .03, .16))), .032, .011),
             (tuple(r + Vector((sx * .05, .05, .2))), 0, 0)], n=4, caps=(True, False))

leg(K, .07, .84, .46, .08, (.064, .068), (.04, .044), (.046, .05), (.032, .036), SKIN, SOCK, SHOE, foot=(.04, .05, .21), splay=.01)
arm(K, (.148, .01, 1.29), (.188, .016, 1.04), (.198, .006, .84), (.03, .04), (.046, .05), (.036, .04), (.028, .032),
    TOP, TOP, SKIN, cuff=(.032, .036), hand=.95)
mirror_limbs(K)

relaxed_pose(K, head=(3, 6, -8), arm_out=5, elbow=(18, 26))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
