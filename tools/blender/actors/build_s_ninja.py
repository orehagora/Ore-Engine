# s_ninja: FF8-class ninja streamer, an athletic woman of about 24 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a high ponytail tied on the crown (part 'ponytail' under the hair), a cloth face mask over the
# nose and mouth (painted), ninja wraps: a fitted wrap-front top with a sash, bound forearms and shins, loose
# trousers gathered into the shin wraps, split-toe boots.
# Proportions: ~1.68 to the crown (ponytail top ~1.74), head .225, shoulders ~.32, waist ~.22, crotch ~.83.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_ninja', out('s_ninja'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, GI, WRAP, SASH, BOOT = '#c99470', '#1e1a1c', '#2a2c36', '#6a6a70', '#7a2a2a', '#1e1e22'

hips = K.part('hips', None, (0, 0, .92), uv='tube', color=GI)
hips.tube([((0, 0, .8), .104, .084), ((0, 0, .88), .138, .096), ((0, 0, .965), .126, .09)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .96), uv='frontback', color=GI)
torso.tube([((0, -.002, .935), .13, .09), ((0, 0, 1.02), .11, .08), ((0, -.012, 1.18), .14, .104),
            ((0, .006, 1.325), .148, .092), ((0, .01, 1.39), .07, .054)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.38), uv='tube', color=GI)
neck.tube([((0, .01, 1.36), .038, .04), ((0, 0, 1.47), .034, .037)], n=6, caps=(False, False))
# the sash: a wide band round the waist with its knotted tails hanging at her left hip
sa = K.part('sash', 'torso', (0, 0, .98), uv='tube', color=SASH)
sa.tube([((0, -.002, .94), .134, .094), ((0, -.002, 1.0), .124, .09)], n=8, sq=.85, caps=(False, False))
sa.tube([((.1, -.07, .965), .018, .01), ((.12, -.08, .88), .022, .008), ((.125, -.075, .8), .018, .006)], n=4, caps=(False, True))

# --- head: young woman, a calm stern look; hair pulled tight up into a high ponytail
K.head('neck', (0, -.038, 1.445), .225, style='real', woman=True, color=SKIN)
K.hair(front=.8, side=.52, back=.3, fringe=.08, side_len=.05, back_len=0, thick=.13, lift=.07, clump=2, jitter=.4,
       show_brows=True, seed=2, color=HAIR)
p0 = Vector(K.hair_point(180, .9, -.01))
pt = K.part('ponytail', 'hair', tuple(p0), uv='tube', color=HAIR)
pt.tube([(tuple(p0), .028, .028), (tuple(p0 + Vector((0, .03, .05))), .036, .034), (tuple(p0 + Vector((0, .085, .05))), .042, .036),
         (tuple(p0 + Vector((.006, .13, -.04))), .038, .03), (tuple(p0 + Vector((.012, .15, -.15))), .028, .022),
         (tuple(p0 + Vector((.016, .145, -.26))), 0, 0)], n=6, caps=(True, False))

# --- legs: loose trousers to the knee, then wrapped shins, split-toe boots
leg(K, .074, .88, .48, .1, (.07, .074), (.05, .054), (.048, .052), (.036, .04), GI, WRAP, BOOT, foot=(.04, .044, .22), splay=.01)
arm(K, (.15, .01, 1.345), (.192, .016, 1.09), (.2, .006, .87), (.03, .04), (.046, .05), (.038, .04), (.03, .033),
    GI, WRAP, SKIN, hand=1.0)
mirror_limbs(K)

relaxed_pose(K, head=(2, -4, -9), arm_out=5, elbow=(16, 26))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
