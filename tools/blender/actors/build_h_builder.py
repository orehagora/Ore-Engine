# h_builder: sandbox / crafting lead, an ORIGINAL blocky miner-builder with chunky squared-off proportions, a big
# broad man of about 40 with a short dark beard (700-1000 triangles, one 256x128 sheet), no reference, no logos.
# Shape: a squared mining helmet with a brim and a headlamp on the front (part 'hat' with child 'headlamp' =
# swappable headwear), a boxy body and squared-off limbs (4-corner box rings), a sleeveless padded work tunic over a
# shirt with rolled sleeves, a leather apron, a tool belt with box pouches, a pickaxe slung across the back, heavy
# box-toed boots and big work gloves.
# Proportions: ~1.78 to the crown (helmet ~1.88), head .25, shoulders ~.54 (blocky), waist ~.40, crotch ~.82.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, block_leg, block_arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_builder', out('h_builder'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SHIRT, TUNIC, PANTS, BOOT, HAT, APRON, GLOVE, STEEL, WOOD, LAMP = ('#9a6a46', '#2a201a', '#a89a7a', '#4a6a4a', '#4a4a5a', '#5a3a22',
                                                                            '#6a6a5a', '#7a5a3a', '#8a7050', '#8a8c90', '#7a5a34', '#e0d090')

hips = K.part('hips', None, (0, 0, .9), uv='tube', color=PANTS)
hips.tube([((0, 0, .79), .14, .11), ((0, 0, .87), .175, .125), ((0, 0, .96), .172, .124)], n=8, sq=.6, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .95), uv='frontback', color=TUNIC)
torso.tube([((0, -.004, .93), .178, .128), ((0, -.012, 1.04), .19, .14), ((0, -.018, 1.2), .215, .146),
            ((0, 0, 1.36), .225, .13), ((0, .012, 1.43), .11, .086)], n=8, sq=.6, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.42), uv='tube', color=SKIN)
neck.tube([((0, .012, 1.4), .06, .058), ((0, 0, 1.5), .055, .055)], n=6, caps=(False, False))
# a square leather apron hanging from the belt over the thighs
ap = K.part('apron', 'hips', (0, -.14, .85), uv='front', color=APRON)
ap.face([(-.15, -.135, .97), (.15, -.135, .97), (.16, -.17, .62), (-.16, -.17, .62)])
ap.face([(-.15, -.131, .97), (-.16, -.166, .62), (.16, -.166, .62), (.15, -.131, .97)])
# the tool belt: a thick band with two box pouches at the hips
tb = K.part('toolbelt', 'hips', (0, 0, .93), uv='tube', color=APRON)
tb.tube([((0, 0, .9), .186, .134), ((0, 0, .965), .184, .132)], n=8, sq=.55, caps=(False, False), rect=(0, 0, 1, .5))
for sx in (1, -1):
    tb.tube([((.19 * sx, -.02, .94), .03, .05), ((.215 * sx, -.02, .92), .032, .055), ((.215 * sx, -.02, .83), .03, .05)], n=4, sq=.4, caps=(False, True),
            rect=(0, .5, .5, 1) if sx > 0 else (.5, .5, 1, 1))
# the pickaxe slung across the back: a handle from the right hip to over the left shoulder, a curved head at the top
pk = K.part('pickaxe', 'torso', (0, .17, 1.2), uv='side', color=WOOD, island=(10, 30))
a, b = Vector((-.16, .16, .92)), Vector((.2, .16, 1.58))
pk.tube([(tuple(a), .016, .016), (tuple(b), .018, .018)], n=4, caps=(True, True))
ph = K.part('pickaxe_head', 'pickaxe', tuple(b), uv='side', color=STEEL, island=(12, 8))
d = (b - a).normalized(); s = Vector((d.z, 0, -d.x))
ph.tube([(tuple(b - s * .2 - d * .05), 0, 0), (tuple(b - s * .1 - d * .005), .016, .012), (tuple(b + Vector((0, 0, .01))), .024, .018),
         (tuple(b + s * .1 - d * .005), .016, .012), (tuple(b + s * .2 - d * .05), 0, 0)], n=4, caps=(False, False))

# --- head: broad face, heavy square jaw, short dark beard (paint); a squared mining helmet with a headlamp
K.head('neck', (0, -.05, 1.5), .25, style='real', jaw=1.3, nose=1.2, color=SKIN)
K.hair(front=.74, side=.45, back=.18, fringe=.1, side_len=.12, back_len=.08, thick=.15, lift=.07, clump=2, jitter=.4, crop=1, seed=3, color=HAIR)
hat = K.hat('brim', sit=.74, height=.45, brim=.12, n=8, color=HAT)
c = hat.pivot.copy()
for v in hat.verts:   # square the dome off: push it towards a box (blocky look)
    dx, dy = v.x - c.x, v.y - c.y; r = max(abs(dx), abs(dy), 1e-6); q = math.hypot(dx, dy) / r
    if v.z > c.z - .002: v.x = c.x + dx * min(q, 1.25) * .95; v.y = c.y + dy * min(q, 1.25) * .95
lp = Vector(K.hair_point(0, .84, .03))
hl = K.part('headlamp', 'hat', tuple(lp), uv='tube', color=LAMP, island=(8, 6))
hl.tube([(tuple(lp + Vector((0, .02, 0))), .032, .028), (tuple(lp - Vector((0, .02, 0))), .034, .03), (tuple(lp - Vector((0, .028, 0))), .028, .024)],
        n=6, up=(0, 0, 1), caps=(False, True))

block_leg(K, .1, .88, .48, .1, (.09, .095), (.078, .084), (.07, .074), PANTS, PANTS, BOOT, foot=(.072, .08, .3))
block_arm(K, (.23, .012, 1.38), (.3, .02, 1.1), (.31, .008, .88), (.05, .06), (.072, .076), (.064, .068), (.056, .06),
          SHIRT, SKIN, GLOVE, cuff=(.066, .07), hand=1.3)
for v in K.parts['forearm_L'].verts:   # the rolled sleeve: a square roll at the elbow
    if v.z > 1.08: v.x = .3 + (v.x - .3) * 1.2; v.y = .02 + (v.y - .02) * 1.2
mirror_limbs(K)

relaxed_pose(K, head=(3, -3, -8), arm_out=10, elbow=(12, 22))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
