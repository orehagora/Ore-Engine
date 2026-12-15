# s_skeleton: FF8-class skeleton streamer (non-human, humanoid part names), about 1.75 tall (700-1000 triangles,
# one 256x128 sheet), no reference.
# New for the library: a skull face (the kit's head shape painted as a skull: deep eye sockets, nose hole, teeth;
# the mouth pictures show the jaw opening), no hair, a ribcage over a narrow spine, a pelvis, thin bone limbs with
# knobbly joints, bony hands and feet. Bones are geometry where they change the outline (joint knobs, ribcage,
# pelvis wings); ribs and vertebrae are paint.
# Proportions: ~1.75 to the crown, head .235, shoulders ~.38 (collarbones), waist (spine) ~.08, crotch ~.86.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_skeleton', out('s_skeleton'), tex=(256, 128), tri_budget=(700, 1000))
BONE, DARK = '#c8c0a8', '#3a3430'

# pelvis: wide hip wings narrowing to the spine
hips = K.part('hips', None, (0, 0, .95), uv='tube', color=BONE)
hips.tube([((0, 0, .86), .1, .06), ((0, -.004, .93), .15, .08), ((0, .01, 1.0), .13, .07), ((0, .02, 1.02), .04, .035)], n=8, sq=.8, caps=(True, False))
# torso: the lumbar spine (thin) up into the ribcage (barrel, deeper than wide at the bottom), the collarbones on top
torso = K.part('torso', 'hips', (0, .02, 1.0), uv='frontback', color=BONE)
torso.tube([((0, .025, .99), .032, .03), ((0, .025, 1.1), .03, .028), ((0, .015, 1.13), .12, .1), ((0, -.005, 1.24), .158, .118),
            ((0, .004, 1.36), .17, .104), ((0, .012, 1.43), .2, .07), ((0, .014, 1.46), .06, .045)], n=8, sq=.9, caps=(False, False))
neck = K.part('neck', 'torso', (0, .01, 1.45), uv='tube', color=BONE)
neck.tube([((0, .015, 1.43), .025, .025), ((0, .006, 1.54), .022, .022)], n=6, caps=(False, False))

# --- head: the kit head painted as a skull; slightly gaunt, no hair, no ears
K.head('neck', (0, -.04, 1.515), .235, style='real', jaw=.95, nose=.4, ears=False, color=BONE)

# --- legs: thin femur and shin bones with knobbly knee and ankle joints, a long bony foot
def bone_leg():
    x = .085
    th = K.part('thigh_L', 'hips', (x, 0, .9), uv='tube', color=BONE)
    th.tube([((x, 0, .93), .04, .04), ((x + .006, -.004, .86), .022, .022), ((x + .01, -.008, .58), .02, .02),
             ((x + .012, -.01, .52), .036, .034)], n=6, caps=(True, True))
    sh = K.part('shin_L', 'thigh_L', (x + .012, -.01, .5), uv='tube', color=BONE)
    sh.tube([((x + .012, -.01, .535), .034, .032), ((x + .014, -.004, .44), .022, .022), ((x + .018, .004, .12), .016, .016),
             ((x + .02, .006, .08), .03, .028)], n=6, caps=(True, True))
    ft = K.part('foot_L', 'shin_L', (x + .02, .006, .06), uv='side', color=BONE)
    ft.tube([((x + .02, .04, .045), .03, .04), ((x + .024, -.05, .03), .042, .026), ((x + .028, -.16, .015), .036, .014)], n=6, sq=.6, up=(0, 0, 1))
bone_leg()
# --- arms: thin bones with a round shoulder knob, a knobbly elbow, a bony hand
arm(K, (.19, .012, 1.42), (.245, .02, 1.14), (.256, .008, .9), (.04, .04), (.026, .026), (.03, .03), (.02, .02),
    BONE, BONE, BONE, cuff=(.026, .026), hand=1.0)
mirror_limbs(K)

relaxed_pose(K, head=(4, 5, -10), arm_out=6, elbow=(16, 28))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
