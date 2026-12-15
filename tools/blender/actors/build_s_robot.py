# s_robot: FF8-class robot streamer (non-human, humanoid part names), about 1.80 tall (700-1000 triangles, one 256x128
# sheet), no reference.
# New for the library: a boxy robot head with a screen face (eyes painted on the screen, no mouth pictures), side
# ear-discs and a short antenna (headwear part 'antenna'), a barrel chest with a glowing core panel, a segmented
# waist, piston-like limbs with round joint caps, blocky feet and three-part mitten hands.
# Proportions: ~1.80 to the top of the head (antenna ~1.92), head .26 tall boxy, shoulders ~.50, crotch ~.86.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_robot', out('s_robot'), tex=(256, 128), tri_budget=(700, 1000))
METAL, DARK, SCREEN, GLOW = '#8a9098', '#3a3e44', '#1e2a30', '#5ac8d8'

hips = K.part('hips', None, (0, 0, .95), uv='tube', color=DARK)
hips.tube([((0, 0, .84), .11, .09), ((0, 0, .92), .15, .11), ((0, 0, 1.0), .12, .09)], n=8, sq=.6, caps=(True, False))
# torso: a segmented waist (two narrow rings) then a big barrel chest with square shoulders
torso = K.part('torso', 'hips', (0, 0, 1.0), uv='frontback', color=METAL)
torso.tube([((0, 0, .98), .1, .08), ((0, 0, 1.04), .1, .08), ((0, 0, 1.05), .124, .098), ((0, -.01, 1.12), .18, .13),
            ((0, -.012, 1.3), .21, .15), ((0, .004, 1.42), .21, .13), ((0, .01, 1.47), .1, .08)], n=8, sq=.6, caps=(False, True))
# the chest core: a round glowing panel standing out of the chest
cr = K.part('glow_core', 'torso', (0, -.15, 1.3), uv='front', color=GLOW)
cr.tube([((0, -.152, 1.3), .05, .05), ((0, -.168, 1.3), .04, .04)], n=8, caps=(False, True), up=(0, 0, 1))
neck = K.part('neck', 'torso', (0, .005, 1.46), uv='tube', color=DARK)
neck.tube([((0, .01, 1.44), .045, .045), ((0, .01, 1.5), .04, .04), ((0, .01, 1.51), .05, .05), ((0, .01, 1.56), .044, .044)], n=6, caps=(False, False))

# --- head: a rounded box, the front a flat screen; ear discs at the sides
hd = K.part('head', 'neck', (0, .0, 1.56), uv='frontback', color=METAL, density=2.2)
hd.tube([((0, .0, 1.545), .1, .095), ((0, -.004, 1.57), .118, .112), ((0, -.004, 1.75), .118, .112), ((0, 0, 1.79), .1, .095),
         ((0, 0, 1.795), 0, 0)], n=8, sq=.5, caps=(True, False))
for sx in (1, -1):
    hd.tube([((sx * .112, 0, 1.67), .04, .04), ((sx * .14, 0, 1.67), .036, .036)], n=8, caps=(False, True), up=(0, 0, 1))
an = K.part('antenna', 'head', (.06, 0, 1.79), uv='tube', color=DARK)
an.tube([((.06, .01, 1.78), .008, .008), ((.065, .015, 1.88), .006, .006)], n=4, caps=(False, False))
an.tube([((.065, .015, 1.875), .016, .016), ((.065, .015, 1.9), .016, .016), ((.065, .015, 1.91), 0, 0)], n=6, caps=(True, False))

# --- legs: pistons with round joint caps, blocky feet
leg(K, .09, .93, .52, .1, (.07, .074), (.06, .064), (.054, .058), (.05, .054), DARK, METAL, METAL, foot=(.06, .06, .26))
for v in K.parts['shin_L'].verts:  # a round knee cap
    if v.z > .52: v.x = .102 + (v.x - .102) * 1.2; v.y = -.01 + (v.y + .01) * 1.25
arm(K, (.22, .012, 1.43), (.29, .02, 1.15), (.302, .008, .92), (.06, .064), (.062, .066), (.05, .054), (.038, .04),
    METAL, METAL, DARK, cuff=(.05, .052), hand=1.2)
mirror_limbs(K)

relaxed_pose(K, head=(3, -3, -8), arm_out=6, elbow=(12, 22))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
