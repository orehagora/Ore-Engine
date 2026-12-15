# h_civilian: survival-horror lead, an ORIGINAL ordinary man caught up in it, about 45, stocky, unshaven
# (700-1000 triangles, one 256x128 sheet), no reference, no logos.
# Shape: short untidy greying hair, stubble; a padded canvas work jacket worn open over a hoodie whose hood lies
# bunched behind the neck, the jacket's hem hanging below the belt, jeans, scuffed boots, a heavy torch held in the
# right fist pointing forward.
# Proportions: ~1.78 to the crown, head .24, shoulders ~.46, jacket hem ~.86, crotch ~.86.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_civilian', out('h_civilian'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, JACKET, HOODIE, JEANS, BOOT, TORCH = '#d7a07c', '#4a4440', '#6a5a3a', '#5a5e66', '#3a4a62', '#4a3a2c', '#3a3a3e'

hips = K.part('hips', None, (0, 0, .96), uv='tube', color=JEANS)
hips.tube([((0, 0, .85), .116, .092), ((0, 0, .93), .156, .108), ((0, 0, 1.01), .152, .106)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.0), uv='frontback', color=JACKET)
torso.tube([((0, -.006, .97), .162, .116), ((0, -.012, 1.06), .166, .122), ((0, -.02, 1.22), .19, .134),
            ((0, -.002, 1.37), .2, .122), ((0, .012, 1.45), .1, .08)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.44), uv='tube', color=SKIN)
neck.tube([((0, .012, 1.42), .05, .05), ((0, 0, 1.53), .045, .048)], n=6, caps=(False, False))
# the jacket's open hem hanging below the belt, and its collar
jh = K.part('jacket', 'torso', (0, 0, 1.0), uv='tube', color=JACKET)
jh.tube([((0, -.006, 1.02), .172, .126), ((0, -.004, .94), .184, .13), ((0, -.002, .86), .19, .132)], n=8, sq=.85, caps=(False, False), gap=([3, 4], 0))
jc = K.part('collar', 'torso', (0, .01, 1.44), uv='tube', color=JACKET)
jc.tube([((0, .012, 1.41), .11, .09), ((0, .02, 1.48), .1, .08, [1, 1.08, 1.12, .9, .9, 1.12, 1.08, 1])], n=8, caps=(False, False), gap=([3, 4], 0))
# the hoodie's hood bunched up behind the neck
hd = K.part('hoodie_hood', 'torso', (0, .09, 1.45), uv='tube', color=HOODIE)
hd.tube([((-.1, .07, 1.43), .03, .03), ((-.06, .1, 1.47), .045, .04), ((0, .115, 1.49), .05, .045), ((.06, .1, 1.47), .045, .04), ((.1, .07, 1.43), .03, .03)],
        n=6, caps=(True, True))

# --- head: stocky middle-aged man, tired stern brows, stubble; short untidy greying hair
K.head('neck', (0, -.046, 1.53), .24, style='real', jaw=1.15, color=SKIN)
K.hair(front=.74, side=.45, back=.18, fringe=.07, side_len=.06, back_len=.08, thick=.16, lift=.08, clump=2, jitter=.6,
       sweep=0, crop=1, recede=.3, seed=1, color=HAIR)

leg(K, .088, .93, .52, .1, (.084, .088), (.066, .07), (.064, .068), (.058, .062), JEANS, JEANS, BOOT, foot=(.05, .056, .27), hem=(.064, .068))
arm(K, (.21, .012, 1.42), (.268, .02, 1.14), (.28, .008, .91), (.042, .054), (.064, .068), (.056, .06), (.046, .05),
    JACKET, JACKET, SKIN, cuff=(.056, .058), hand=1.15)
mirror_limbs(K)
# the torch, gripped in the right fist and pointing forward: a long body, a wider head with the lens at the front
w = K.parts['hand_R'].pivot; c = Vector((w.x - .002, w.y - .015, w.z - .075))
tc = K.part('torch', 'hand_R', tuple(c), uv='tube', color=TORCH, island=(10, 14))
tc.tube([(tuple(c + Vector((0, .07, 0))), .017, .017), (tuple(c + Vector((0, -.08, 0))), .018, .018), (tuple(c + Vector((0, -.1, 0))), .03, .03),
         (tuple(c + Vector((0, -.15, 0))), .032, .032)], n=6, up=(0, 0, 1), caps=(True, True))

relaxed_pose(K, head=(4, -3, -8), arm_out=8, elbow=(12, 34))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
