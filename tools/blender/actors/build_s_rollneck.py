# s_rollneck: general library body (26 Nov 2026), copied from build_s_cosy.py and changed only where it differs: a
# SLIM young man (not heavy-set) in a fitted plain knitted jumper with a TALL ribbed roll neck covering the neck up
# to under the jaw, ribbed cuffs and hem; slim trousers, boots; a slim young face with short hair (presets swap them).
# Proportions: ~1.74 to the crown, head .235, shoulders ~.38, roll neck ~7 cm tall, jumper hem ~.92.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_rollneck', out('s_rollneck'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, KNIT, TROUS, BOOT = '#d6a882', '#4a3a2a', '#b8b0bc', '#3a3a42', '#3a2a24'

hips = K.part('hips', None, (0, 0, .93), uv='tube', color=TROUS)
hips.tube([((0, 0, .81), .11, .086), ((0, 0, .89), .13, .092), ((0, 0, .95), .122, .088)], n=8, sq=.85, caps=(False, False))
# the jumper: fitted, a ribbed band at the hips, a slim waist, a flat chest, sloping shoulders
torso = K.part('torso', 'hips', (0, 0, .98), uv='frontback', color=KNIT)
torso.tube([((0, -.004, .89), .145, .102), ((0, -.004, .925), .142, .1), ((0, -.008, 1.06), .136, .096),
            ((0, -.014, 1.22), .16, .108), ((0, .004, 1.385), .174, .1), ((0, .012, 1.45), .095, .072)], n=8, sq=.9, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.42), uv='tube', color=SKIN)
# pvstelblu try 3: up to 1.59 (inside this body's own head) so a grafted head lifted clear of the roll neck still meets
# it behind the jaw
neck.tube([((0, .01, 1.42), .042, .044), ((0, .004, 1.5), .038, .042), ((0, .006, 1.59), .037, .041), ((0, .008, 1.63), .036, .04)], n=6, caps=(False, False))
# try 3: the chin sat a long neck above the shoulders; the reference's shoulders start just under the roll neck,
# so the shoulders are 2 cm higher and the head 2 cm lower.
# the tall roll neck: a thick ribbed tube up the neck to just under the jaw, folded over at the top
col = K.part('collar', 'torso', (0, .008, 1.42), uv='tube', color=KNIT)
# 5 Dec 2026 (owner's picture): a TALL CLOSE-FITTING ribbed roll neck, a little wider than the neck, flaring only where
# it meets the shoulders, its top just under the chin (the chunky drum was for the retired Worker picture).
col.tube([((0, .012, 1.41), .1, .088), ((0, .01, 1.428), .082, .074), ((0, .008, 1.45), .074, .068), ((0, .008, 1.468), .072, .066),
          ((0, .01, 1.476), .066, .06)], n=8, caps=(False, False))

# --- head: a slim young face with a pointed chin; short hair
# pvstelblu try 3: the head mount 2 cm up so the chin clears the tall roll neck (only the mount changed)
K.head('neck', (0, -.045, 1.5), .235, style='real', jaw=.88, width=.235 * .7, ears=False, color=SKIN)
K.hair(front=.70, side=.45, back=.18, fringe=.12, side_len=.06, back_len=.08, thick=.16, lift=.08, clump=2, jitter=.5,
       sweep=0, crop=1, seed=3, color=HAIR)

leg(K, .088, .9, .5, .1, (.078, .08), (.058, .062), (.06, .066), (.05, .054), TROUS, TROUS, BOOT,
    foot=(.05, .055, .25))
arm(K, (.175, .012, 1.395), (.222, .02, 1.12), (.232, .008, .9), (.04, .05), (.05, .056), (.042, .046), (.034, .038),
    KNIT, KNIT, SKIN, cuff=(.04, .044), hand=1.05)
mirror_limbs(K)

relaxed_pose(K, head=(2, 3, 8), arm_out=8, elbow=(12, 22))
K.face_yaw = 14
K.finish(render=not os.environ.get('S_NORENDER'))
