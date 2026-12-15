# s_catfolk: FF8-class cat-person streamer (non-human, humanoid part names), a young woman of about 22 (700-1000
# triangles, one 256x128 sheet), no reference.
# New for the library: tall furry cat ears standing out of the hair (headwear part 'cat_ears'), a long curving cat
# tail (part 'tail' on the hips), a cat-like face (slit-pupil eyes, small pink nose, whiskers painted), shaggy
# shoulder-length hair; a cropped zip jacket over a top, shorts over leggings, furry ankle boots.
# Proportions: ~1.65 to the crown (ears ~1.78), head .225, shoulders ~.32, crotch ~.80.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_catfolk', out('s_catfolk'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, JACKET, SHORTS, LEGS, BOOT = '#d7a07c', '#c87a3a', '#4a6a5a', '#3a3a44', '#2a2a30', '#c8a888'

hips = K.part('hips', None, (0, 0, .88), uv='tube', color=SHORTS)
hips.tube([((0, 0, .77), .104, .084), ((0, 0, .85), .138, .098), ((0, 0, .935), .126, .09)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .93), uv='frontback', color=JACKET)
torso.tube([((0, -.002, .91), .128, .09), ((0, 0, .98), .106, .078), ((0, -.014, 1.13), .136, .1),
            ((0, .006, 1.28), .148, .092), ((0, .01, 1.345), .068, .052)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.335), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.315), .035, .037), ((0, 0, 1.42), .032, .035)], n=6, caps=(False, False))
col = K.part('collar', 'torso', (0, .008, 1.34), uv='tube', color=JACKET)
col.tube([((0, .01, 1.32), .066, .06), ((0, .012, 1.375), .07, .064, [1, 1.04, 1, .82, .82, 1, 1.04, 1])], n=8, caps=(False, False))
# the cat tail: from the base of the spine, curving out, up and over in an S
t0 = Vector((0, .1, .9)); tl = K.part('tail', 'hips', tuple(t0), uv='tube', color=HAIR)
tl.tube([(tuple(t0 + Vector((0, -.02, 0))), .026, .026), (tuple(t0 + Vector((0, .08, -.06))), .03, .03), (tuple(t0 + Vector((.04, .2, -.04))), .03, .03),
         (tuple(t0 + Vector((.08, .27, .08))), .028, .028), (tuple(t0 + Vector((.09, .26, .22))), .024, .024), (tuple(t0 + Vector((.07, .2, .3))), 0, 0)],
        n=6, caps=(False, False))

# --- head: young woman with a cat-like face; shaggy shoulder-length hair; cat ears through the hair
K.head('neck', (0, -.038, 1.4), .225, style='real', woman=True, nose=.7, ears=False, color=SKIN)
K.hair(front=.7, side=.02, back=-.06, fringe=.13, side_len=.1, back_len=.1, flare=-.25, clump=2, jitter=.6,
       thick=.15, sweep=0, seed=3, color=HAIR)
ce = K.part('cat_ears', 'head', K.hair_point(0, 1.0), uv='tube', color=HAIR)
for sx in (1, -1):
    b = Vector(K.hair_point(sx * 50, .9, -.01)); o = (Vector(K.hair_point(sx * 50, .9, .02)) - b).normalized()
    up = (o + Vector((0, 0, 1.2))).normalized()
    ce.tube([(tuple(b), .036, .016), (tuple(b + up * .045), .03, .013), (tuple(b + up * .1 + Vector((sx * .01, .01, 0))), 0, 0)], n=4, caps=(True, False))

leg(K, .072, .84, .46, .09, (.066, .07), (.042, .046), (.046, .05), (.034, .038), LEGS, LEGS, BOOT, foot=(.046, .06, .22), splay=.01)
for v in K.parts['thigh_L'].verts:  # the shorts' hem stands off the top of the thigh
    if v.z > .86: v.x = .072 + (v.x - .072) * 1.12; v.y *= 1.12
arm(K, (.15, .01, 1.3), (.19, .016, 1.05), (.198, .006, .85), (.032, .042), (.044, .05), (.038, .042), (.03, .033),
    JACKET, JACKET, SKIN, cuff=(.036, .038), hand=.95)
mirror_limbs(K)

relaxed_pose(K, head=(3, 6, -8), arm_out=5, elbow=(16, 24))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
