# s_punk: FF8-class punk streamer, a lean young man of about 24 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a tall spiked mohawk (shaved sides painted), sunglasses (painted), a sleeveless studded
# vest worn open over a ripped T-shirt (short sleeves, bare forearms), skinny jeans, heavy boots.
# Proportions: ~1.78 to the crown (mohawk tips ~1.95), head .235, shoulders ~.40, crotch ~.88, boots to ~.3.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_punk', out('s_punk'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, VEST, TEE, JEANS, BOOT = '#c99470', '#2a6a3a', '#2a2a2e', '#8a2a2a', '#26262c', '#1e1c1e'

hips = K.part('hips', None, (0, 0, .97), uv='tube', color=JEANS)
hips.tube([((0, 0, .85), .106, .086), ((0, 0, .93), .146, .1), ((0, 0, 1.02), .138, .094)], n=8, sq=.85, caps=(False, False))
# torso: the T-shirt under the open vest (vest edges are paint on the torso), narrow waist, a flat strong chest
torso = K.part('torso', 'hips', (0, 0, 1.02), uv='frontback', color=VEST)
torso.tube([((0, -.004, .99), .15, .104), ((0, 0, 1.08), .138, .096), ((0, -.012, 1.26), .182, .126),
            ((0, .008, 1.405), .19, .112), ((0, .012, 1.475), .095, .072)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.465), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.445), .048, .048), ((0, 0, 1.545), .043, .046)], n=6, caps=(False, False))
# the vest's studded collar: a turned-over leather collar round the back of the neck, open in front
col = K.part('collar', 'torso', (0, .01, 1.455), uv='tube', color=VEST)
col.tube([((0, .012, 1.425), .125, .095, [1, 1, 1, .8, .8, 1, 1, 1]), ((0, .02, 1.49), .108, .086, [1, 1.05, 1.03, .66, .66, 1.03, 1.05, 1])], n=8, caps=(False, False))
for v in col.verts:
    if v.y < -.02: v.z -= .07 * min(1, (-v.y - .02) / .06)

# --- head: lean face; mohawk = cropped shell (shaved sides) plus a crest of tall spikes from the brow to the nape
K.head('neck', (0, -.042, 1.52), .235, width=.235 * .7, style='real', color=SKIN)
K.hair(front=.82, side=.55, back=.25, fringe=0, side_len=0, back_len=0, thick=.13, lift=.07, crop=1, seed=1, color=HAIR)
for yaw, h, ln, sw in ((0, .88, .07, (0, .03, .07)), (0, .99, .11, (0, .03, .06)), (180, .96, .12, (0, .01, .07)),
                       (180, .82, .11, (0, .04, .06)), (180, .66, .09, (0, .06, .03))):
    K.hair_spike(yaw, h, ln, sw)

leg(K, .086, .94, .53, .12, (.074, .08), (.054, .058), (.054, .06), (.05, .054), JEANS, BOOT, BOOT,
    foot=(.05, .06, .24), hem=(.062, .066))
# --- arms: T-shirt sleeve ending a little above the elbow, then bare skin; studded leather wristband as the cuff
arm(K, (.195, .012, 1.43), (.252, .02, 1.15), (.262, .008, .92), (.036, .05), (.046, .054), (.044, .048), (.034, .038),
    TEE, SKIN, SKIN, cuff=(.04, .044), hand=1.08, sleeve_end=1.3)
mirror_limbs(K)

relaxed_pose(K, head=(2, -4, -10), arm_out=3, elbow=(12, 24))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
