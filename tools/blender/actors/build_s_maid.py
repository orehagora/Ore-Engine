# s_maid: FF8-class café-maid streamer, a young woman of about 20 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: twin tails (two long tails tied high at the sides, parented to the hair so they swap with it),
# a straight-cut fringe, a maid/waitress uniform: fitted dress with puffed short sleeves, a flared knee-length skirt,
# a white apron and bib (paint), a frilled collar, stockings and strap shoes.
# Proportions: ~1.66 to the crown, head .225, shoulders ~.30, waist ~.20, skirt hem ~.55, crotch ~.82.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_maid', out('s_maid'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, DRESS, APRON, SOCK, SHOE = '#d7a07c', '#5a2e1e', '#2a2a3a', '#d8d4cc', '#d0ccc4', '#1e1c22'

hips = K.part('hips', None, (0, 0, .9), uv='tube', color=DRESS, island=(10, 8))
hips.tube([((0, 0, .8), .1, .08), ((0, 0, .96), .125, .088)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .95), uv='frontback', color=DRESS)
torso.tube([((0, -.002, .93), .13, .09), ((0, 0, 1.0), .1, .074), ((0, -.014, 1.16), .132, .1),
            ((0, .006, 1.305), .138, .09), ((0, .01, 1.37), .068, .05)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.36), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.34), .036, .038), ((0, 0, 1.45), .032, .035)], n=6, caps=(False, False))
# frilled collar: a short stand-up ring, scalloped at its top edge
col = K.part('collar', 'torso', (0, .008, 1.36), uv='tube', color=APRON)
col.tube([((0, .008, 1.345), .056, .052), ((0, .008, 1.385), .066, .06, [1, 1.1, 1, 1.1, 1, 1.1, 1, 1.1])], n=8, caps=(False, False))
# flared skirt: waist inside the bodice, a full bell over the hips, the hem stands off the knees
sk = K.part('skirt', 'hips', (0, 0, .95), uv='tube', color=DRESS)
sk.tube([((0, 0, .975), .108, .08), ((0, .004, .88), .17, .14), ((0, -.004, .72), .23, .2, [1, 1.03, 1, .97, 1, 1.03, 1, .97, 1, 1.03]),
         ((0, -.01, .56), .27, .24, [1.03, 1, .96, 1, 1.04, 1, .97, 1, 1.02, 1])], n=10, sq=.92, caps=(False, False))

# --- head: young woman, straight-cut fringe, hair pulled up into two tails at the sides
K.head('neck', (0, -.038, 1.425), .225, style='real', woman=True, color=SKIN)
K.hair(front=.72, side=.5, back=.3, fringe=.2, side_len=.08, back_len=0, thick=.15, lift=.08, clump=1.5, jitter=.15,
       show_brows=True, seed=2, color=HAIR)
def tail(sx):
    root = Vector(K.hair_point(sx * 120, .82, -.004)); o = Vector((sx, 0, 0))
    tp = K.part('tail_' + ('L' if sx > 0 else 'R'), 'hair', tuple(root), uv='tube', color=HAIR)
    tp.tube([(tuple(root), .026, .026), (tuple(root + o * .055 + Vector((0, .02, .005))), .046, .044),
             (tuple(root + o * .1 + Vector((0, .04, -.08))), .052, .048), (tuple(root + o * .105 + Vector((0, .045, -.19))), .046, .042),
             (tuple(root + o * .085 + Vector((0, .04, -.3))), .03, .028), (tuple(root + o * .07 + Vector((0, .035, -.37))), 0, 0)],
            n=6, caps=(True, False))
    return tp
tail(1); K.mirror('tail_L', 'tail_R', parent='hair')

# --- legs: stockings to above the knee (hidden under the skirt), strap shoes
leg(K, .072, .86, .47, .08, (.064, .068), (.042, .046), (.046, .05), (.032, .036), SOCK, SOCK, SHOE, foot=(.036, .04, .2), splay=.01)
# --- arms: puffed short sleeves, then bare arms; white cuffs at the wrists
arm(K, (.15, .01, 1.325), (.19, .016, 1.07), (.2, .006, .86), (.03, .04), (.058, .058), (.032, .036), (.026, .03),
    DRESS, SKIN, SKIN, cuff=(.032, .034), hand=.95, sleeve_end=1.22)
mirror_limbs(K)

relaxed_pose(K, head=(3, 5, -8), arm_out=4, elbow=(14, 24))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
