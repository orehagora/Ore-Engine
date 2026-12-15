# h_rookie: survival-horror lead, an ORIGINAL rookie patrol officer on her first night, a young woman of about 23
# (700-1000 triangles, one 256x128 sheet), no reference, no badge text or insignia.
# Shape: a peaked uniform cap (K.hat 'cap' = swappable headwear) over hair pulled into a low bun at the nape
# (part 'bun' under 'hair'), a plain short-sleeved uniform shirt with a collar and shoulder straps tucked into dark
# trousers, a heavy duty belt with a holster on the right hip and a radio pouch and a small torch on the left,
# polished shoes.
# Proportions: ~1.70 to the crown (cap ~1.76), head .225, shoulders ~.36, crotch ~.84.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, strand
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_rookie', out('h_rookie'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SHIRT, PANTS, CAP, BELT, SHOE = '#5e3a26', '#1e1816', '#8a9ab0', '#262a36', '#22263a', '#1e1e20', '#1a1a1c'

hips = K.part('hips', None, (0, 0, .92), uv='tube', color=PANTS)
hips.tube([((0, 0, .8), .106, .086), ((0, 0, .88), .14, .1), ((0, 0, .965), .13, .092)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .96), uv='frontback', color=SHIRT)
torso.tube([((0, -.002, .935), .132, .094), ((0, 0, 1.02), .116, .086), ((0, -.014, 1.18), .146, .108),
            ((0, .006, 1.325), .156, .096), ((0, .01, 1.395), .074, .058)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.385), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.365), .037, .039), ((0, 0, 1.47), .034, .037)], n=6, caps=(False, False))
col = K.part('collar', 'torso', (0, .008, 1.39), uv='tube', color=SHIRT)
col.tube([((0, .01, 1.37), .066, .058), ((0, .014, 1.415), .072, .062, [1, 1.05, 1.05, .8, .8, 1.05, 1.05, 1])], n=8, caps=(False, False), gap=([3, 4], 0))
for v in col.verts:
    if v.y < -.03: v.z -= .02
# the duty belt: a thick band round the waist with a holster (right), a radio pouch and a torch (left)
bt = K.part('dutybelt', 'hips', (0, 0, .94), uv='tube', color=BELT)
bt.tube([((0, 0, .91), .146, .104), ((0, 0, .965), .142, .1)], n=8, sq=.85, caps=(False, False))
eq = K.part('belt_gear', 'dutybelt', (0, 0, .93), uv='side', color=BELT, island=(14, 10))
eq.tube([((-.15, -.0, .97), .024, .042), ((-.162, .005, .88), .026, .046), ((-.158, .01, .8), .02, .036)], n=4, sq=.6, caps=(True, True))   # holster
eq.tube([((-.155, -.018, .97), .014, .014), ((-.15, -.04, 1.0), .014, .018)], n=4, caps=(False, True))                                     # pistol grip
eq.tube([((.15, -.03, .96), .022, .02), ((.155, -.03, .89), .024, .022)], n=4, sq=.6, caps=(True, True))                                    # radio
eq.tube([((.135, .06, .97), .014, .014), ((.14, .07, .86), .012, .012), ((.14, .07, .845), .017, .017)], n=5, caps=(True, True))              # torch

# --- head: young woman, worried brows; hair drawn back into a low bun under a peaked cap
K.head('neck', (0, -.038, 1.45), .225, style='real', woman=True, color=SKIN)
K.hair(front=.76, side=.5, back=.3, fringe=.06, side_len=.03, back_len=.03, thick=.14, lift=.06, clump=2, jitter=.3, seed=3, color=HAIR)
b0 = Vector(K.hair_point(180, .3, -.005))
strand(K, 'bun', 'hair', [b0 + Vector((0, -.01, .01)), b0 + Vector((0, .025, .015)), b0 + Vector((0, .055, .005)), b0 + Vector((0, .07, -.01))],
       [.03, .045, .04, 0], HAIR, n=6, flat=1.0)
K.hat('cap', sit=.74, height=.26, color=CAP, n=8)

leg(K, .074, .87, .48, .1, (.07, .074), (.054, .058), (.052, .056), (.046, .05), PANTS, PANTS, SHOE, foot=(.042, .046, .23), splay=.01, hem=(.05, .054))
arm(K, (.156, .01, 1.35), (.2, .016, 1.09), (.208, .006, .87), (.032, .042), (.05, .054), (.036, .038), (.03, .032),
    SHIRT, SKIN, SKIN, hand=1.04, sleeve_end=1.2)
mirror_limbs(K)

relaxed_pose(K, head=(3, 4, -8), arm_out=6, elbow=(14, 22))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
