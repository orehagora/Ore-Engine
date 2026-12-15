# h_healer: fantasy RPG lead, an ORIGINAL travelling healer, a sturdy dark-skinned woman of about 55
# (700-1000 triangles, one 256x128 sheet), no reference.
# Shape: a deep hood worn up (part 'hood' = swappable headwear) with grey hair showing at the brow, a mantle over the
# shoulders that comes to a point at the chest, a long belted tunic dress to the shins with an apron panel, a fat
# leather satchel on the right hip on a cross-body strap (painted), soft boots, a small pouch on the belt.
# Proportions: ~1.64 to the crown (hood ~1.70), head .23, broad sturdy shoulders ~.38, waist ~.30, hem ~.30.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, hring
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_healer', out('h_healer'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, HOOD, DRESS, APRON, BAG, BOOT = '#6e4630', '#8a8682', '#4a5a4a', '#8a7a62', '#c8bc9c', '#6a4426', '#4a3626'

hips = K.part('hips', None, (0, 0, .9), uv='tube', color=DRESS, island=(10, 8))
hips.tube([((0, 0, .8), .112, .09), ((0, 0, .93), .145, .104)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .95), uv='frontback', color=DRESS)
torso.tube([((0, -.004, .92), .152, .11), ((0, -.006, 1.01), .148, .11), ((0, -.018, 1.16), .17, .124),
            ((0, .004, 1.3), .172, .108), ((0, .01, 1.37), .08, .064)], n=8, sq=.86, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.36), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.34), .042, .044), ((0, 0, 1.44), .038, .041)], n=6, caps=(False, False))
# the tunic dress below the belt: wider over the hips, down to the shins, a slightly uneven hem
dr = K.part('skirt', 'hips', (0, 0, .95), uv='tube', color=DRESS)
dr.tube([((0, 0, .96), .156, .114), ((0, 0, .84), .19, .14), ((0, -.012, .3), .23, .19, [1.03, 1, .97, 1, 1.04, 1, .97, 1])],
        n=8, sq=.88, caps=(False, False))
for v in dr.verts:
    if v.z < .35: v.z += .014 * math.sin(v.x * 35 + v.y * 20)
# the apron: a flat panel lying on the front of the skirt
ap = K.part('apron', 'skirt', (0, -.15, .8), uv='front', color=APRON)
ap.face([(-.12, -.128, .93), (.12, -.128, .93), (.15, -.2, .4), (-.15, -.2, .4)])
ap.face([(-.12, -.124, .93), (-.15, -.196, .4), (.15, -.196, .4), (.12, -.124, .93)])
# the mantle: over the shoulders, down over the upper arms, pointed at the chest and the back
mt = K.part('mantle', 'torso', (0, .01, 1.33), uv='tube', color=HOOD)
mt.tube([((0, .01, 1.38), .09, .076), ((0, .008, 1.33), .2, .14), ((0, .004, 1.19), .23, .16, [1.3, 1, .95, 1, 1.35, 1, .95, 1])],
        n=8, phase=0, caps=(False, False))
# the satchel on the right hip (part of the torso so the painted strap and the bag move together)
sb = K.part('satchel', 'torso', (-.17, -.02, .9), uv='tube', color=BAG)
sb.tube([((-.175, -.02, .8), .045, .1), ((-.185, -.02, .9), .05, .11), ((-.18, -.02, .97), .044, .1)], n=4, sq=.55, caps=(True, True), phase=.5)
pc = K.part('pouch', 'hips', (.1, -.11, .92), uv='front', color=BAG)
pc.tube([((.1, -.115, .86), .03, .02), ((.1, -.12, .9), .034, .024), ((.1, -.115, .93), .028, .018)], n=5, caps=(True, True))

# --- head: older woman, calm and kind; grey hair under a deep hood
K.head('neck', (0, -.04, 1.43), .23, style='real', woman=True, ears=False, color=SKIN)
K.hair(front=.72, side=.35, back=.15, fringe=.1, side_len=.08, back_len=.06, thick=.14, lift=.06, clump=2, jitter=.3,
       sweep=.15, seed=3, color=HAIR)
rr = [hring(K, 1.0, .03, .55), hring(K, .9, .04, 1.0), hring(K, .65, .045, 1.08), hring(K, .4, .045, 1.08, .01), hring(K, .12, .04, 1.04, .02)]
top = Vector(rr[0][0]) + Vector((0, .01, .02))
hd = K.part('hood', 'head', K.hair_point(0, .9), uv='tube', color=HOOD)
hd.tube([(tuple(top), 0, 0)] + rr + [((rr[-1][0][0], rr[-1][0][1] + .02, rr[-1][0][2] - .1), rr[-1][1] * 1.2, rr[-1][2] * 1.15)], n=10, caps=(False, False), gap=([3, 4, 5, 6], 2))
for v in hd.verts:   # the hood's opening: its front edge folds back a little and peaks over the brow
    if v.y < -.05 and v.z > 1.6: v.y -= .012

leg(K, .078, .86, .48, .1, (.07, .074), (.054, .058), (.054, .058), (.046, .05), DRESS, BOOT, BOOT, foot=(.044, .05, .23), splay=.01)
arm(K, (.17, .01, 1.33), (.215, .016, 1.07), (.224, .006, .85), (.036, .046), (.056, .058), (.048, .05), (.038, .04),
    DRESS, DRESS, SKIN, cuff=(.046, .048), hand=1.05)
mirror_limbs(K)

relaxed_pose(K, head=(4, -3, -8), arm_out=6, elbow=(14, 22))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
