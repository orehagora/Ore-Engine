# s_pirate: FF8-class pirate streamer, a rangy man of about 35 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a tricorn hat (brim turned up on three sides), dreadlocks tied back into a hanging bundle
# (parts under the hair, they swap with it), an eye patch (painted), a long open-fronted coat to the knees with big
# turned-back cuffs, a sash at the waist, tall boots with turned-down tops.
# Proportions: ~1.80 to the crown, head .24, shoulders ~.44, coat hem ~.50, boot tops ~.48.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_pirate', out('s_pirate'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, COAT, HAT, TROUS, BOOT = '#a87450', '#2a2018', '#6a1e22', '#1e1a1a', '#4a4030', '#2a1e16'

hips = K.part('hips', None, (0, 0, .97), uv='tube', color=TROUS)
hips.tube([((0, 0, .85), .108, .088), ((0, 0, .93), .148, .102), ((0, 0, 1.02), .14, .096)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.02), uv='frontback', color=COAT)
torso.tube([((0, -.004, .99), .156, .11), ((0, 0, 1.08), .146, .102), ((0, -.012, 1.26), .186, .128),
            ((0, .006, 1.405), .2, .116), ((0, .012, 1.475), .1, .076)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.465), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.445), .048, .048), ((0, 0, 1.545), .043, .046)], n=6, caps=(False, False))
col = K.part('collar', 'torso', (0, .01, 1.46), uv='tube', color=COAT)
col.tube([((0, .012, 1.43), .135, .1, [1, 1, 1, .8, .8, 1, 1, 1]), ((0, .024, 1.5), .12, .094, [1, 1.05, 1.03, .66, .66, 1.03, 1.05, 1])], n=8, caps=(False, False))
for v in col.verts:
    if v.y < -.02: v.z -= .07 * min(1, (-v.y - .02) / .06)
# long coat skirt: open down the front, flaring to the knees, longer at the back
ct = K.part('coat', 'hips', (0, 0, 1.0), uv='tube', color=COAT)
ct.tube([((0, 0, 1.05), .158, .11), ((0, .004, .86), .19, .14), ((0, .012, .5), .24, .19, [1.06, 1.03, 1, .97, .97, 1, 1.03, 1.06])],
        n=8, sq=.85, caps=(False, False), gap=([3, 4], 0))
for v in ct.verts:
    if v.z < .6 and v.y > .05: v.z -= .05  # the back hangs lower

# --- head: lean, hollow cheeks, a big nose; dreadlocks tied back, a tricorn hat
K.head('neck', (0, -.044, 1.525), .24, style='real', jaw=1.0, nose=1.35, color=SKIN)
K.hair(front=.8, side=.48, back=.28, fringe=0, side_len=.04, back_len=0, thick=.16, lift=.08, clump=1.5, jitter=.4,
       seed=2, color=HAIR)
# the dreadlocks: a bundle of thick locks tied at the back of the head, hanging between the shoulder blades
d0 = Vector(K.hair_point(180, .42, -.005))
dr = K.part('dreads', 'hair', tuple(d0), uv='tube', color=HAIR)
for i, (dx, ln, ky) in enumerate(((-.032, .3, .0), (0, .34, .012), (.032, .31, .0), (-.016, .26, .035), (.016, .27, .035))):
    a = d0 + Vector((dx * .5, .014 + ky, 0))
    dr.tube([(tuple(a), .02, .02), (tuple(a + Vector((dx * 1.3, .08 + ky, -ln * .45))), .022, .022),   # thick rope locks arcing out from the head
             (tuple(a + Vector((dx * 1.6, .08 + ky, -ln))), .012, .012)], n=5, caps=(False, True))
dr.tube([(tuple(d0 + Vector((0, .006, .012))), .03, .02), (tuple(d0 + Vector((0, .02, -.03))), .034, .026)], n=6, caps=(False, False))  # the tie
# tricorn: a low round crown and a wide brim turned up on three sides, the corners at the front and back-left/right
hat = K.hat('brim', sit=.78, height=.42, brim=.62, n=12, color=HAT)
c = hat.pivot.copy()
for v in hat.verts:
    if v.z < c.z - .004:
        a = math.atan2(v.x - c.x, -(v.y - c.y))  # 0 = front
        up = .5 - .5 * math.cos(3 * a)          # 0 at the three corners, 1 between them
        d = Vector((v.x - c.x, v.y - c.y, 0))
        v.x = c.x + d.x * (1 - .32 * up); v.y = c.y + d.y * (1 - .32 * up)   # the brim folds in where it is turned up
        v.z += .085 * up + .012

leg(K, .088, .94, .53, .1, (.076, .084), (.058, .062), (.06, .066), (.05, .054), TROUS, BOOT, BOOT,
    foot=(.046, .05, .25))
for v in K.parts['shin_L'].verts:  # the boot's turned-down top flares out just under the knee
    if v.z > .5: v.x = .088 + .012 + (v.x - .1) * 1.25; v.y *= 1.25
arm(K, (.2, .012, 1.43), (.26, .02, 1.15), (.272, .008, .92), (.036, .05), (.056, .062), (.05, .054), (.042, .046),
    COAT, COAT, SKIN, cuff=(.07, .074), hand=1.1, open_cuff=True)
mirror_limbs(K)

relaxed_pose(K, head=(2, -4, -9), arm_out=4, elbow=(14, 24))
K.face_yaw = -12; K.face_pitch = -2
K.finish(render=not os.environ.get('S_NORENDER'))
