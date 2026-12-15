# h_trainer: monster-collecting RPG lead, an ORIGINAL young creature trainer, a girl of about 11 (700-1000
# triangles, one 256x128 sheet), no reference, no logos or emblems.
# Shape: a peaked cap with a short flat peak (K.hat 'cap' = swappable headwear) over two short twin tails sticking
# out sideways at the back (parts 'tail_L/R' under 'hair'), a big round-cornered rucksack, a short sleeveless
# zip vest over a long-sleeved top, a belt with small round capsule pouches, knee-length shorts, striped socks and
# chunky trainers. Child proportions: about 6 heads tall.
# Proportions: ~1.40 to the crown (cap ~1.45), head .23, narrow shoulders ~.28, crotch ~.64.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, strand
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_trainer', out('h_trainer'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, TOP, VEST, SHORTS, SHOE, CAP, PACK, BELT = '#c99470', '#3a2418', '#d8d0b8', '#3a7a4a', '#4a4a6a', '#d06a30', '#d89a30', '#8a5a3a', '#4a3a2a'

hips = K.part('hips', None, (0, 0, .7), uv='tube', color=SHORTS)
hips.tube([((0, 0, .61), .094, .076), ((0, 0, .68), .122, .088), ((0, 0, .75), .114, .084)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .74), uv='frontback', color=TOP)
torso.tube([((0, -.002, .72), .118, .086), ((0, 0, .8), .112, .084), ((0, -.008, .93), .124, .09),
            ((0, .004, 1.06), .13, .082), ((0, .01, 1.12), .062, .05)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.11), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.09), .032, .034), ((0, 0, 1.19), .03, .032)], n=6, caps=(False, False))
# the zip vest: a short shell over the chest, open at the neck, ending above the belt
vs = K.part('vest', 'torso', (0, 0, .95), uv='frontback', color=VEST)
vs.tube([((0, -.002, .8), .124, .092), ((0, -.01, .94), .134, .098), ((0, .006, 1.09), .12, .08)], n=8, sq=.8, caps=(False, False))
# the rucksack with rounded corners, and a belt with three small round capsule pouches
bp = K.part('backpack', 'torso', (0, .14, .93), uv='tube', color=PACK)
bp.tube([((0, .125, .76), .1, .055), ((0, .145, .9), .118, .07), ((0, .14, 1.02), .108, .062), ((0, .13, 1.06), .07, .04)], n=4, sq=.6, caps=(True, True))
bt = K.part('belt', 'hips', (0, 0, .73), uv='tube', color=BELT)
bt.tube([((0, 0, .71), .124, .09), ((0, 0, .75), .12, .088)], n=8, caps=(False, False), rect=(0, 0, 1, .5))
for i, a in enumerate((-35, 0, 35)):
    t = math.radians(a); p = Vector((.13 * math.sin(t) + .08, -.095 * math.cos(t), .73))
    bt.tube([(tuple(p + Vector((0, .01, 0))), .02, .02), (tuple(p - Vector((0, .012, 0))), .022, .022), (tuple(p - Vector((0, .026, 0))), 0, 0)], n=5, up=(0, 0, 1), caps=(False, False),
            rect=(i / 3, .5, (i + 1) / 3, 1))

# --- head: young girl, big bright smile, keen brows; twin tails under a peaked cap
K.head('neck', (0, -.034, 1.18), .23, style='real', woman=True, width=.23 * .78, nose=.7, color=SKIN)
K.hair(front=.72, side=.3, back=.15, fringe=.07, side_len=.12, back_len=.08, thick=.15, lift=.06, clump=2, jitter=.4, sweep=0, seed=2, color=HAIR)
for s, sx in (('L', 1), ('R', -1)):
    b0 = Vector(K.hair_point(120 * sx, .45, -.01))
    strand(K, 'tail_' + s, 'hair', [b0, b0 + Vector((.04 * sx, .02, -.01)), b0 + Vector((.08 * sx, .03, -.05)), b0 + Vector((.1 * sx, .035, -.11)),
                                    b0 + Vector((.105 * sx, .03, -.14))], [.026, .034, .03, .018, 0], HAIR, n=5, flat=.85)
cap = K.hat('cap', sit=.76, height=.14, color=CAP, n=8)
c = cap.pivot.copy()
# rebuild the crown as a rounded dome from rings (the kit's cap is a flat-topped drum that read boxy):
# band ring = the kit's own lowest ring (fits the hair), top = the kit's top (clears the hair)
zb = min(v.z for v in cap.verts); zt = max(v.z for v in cap.verts)
band = [v for v in cap.verts if v.z < zb + .002]
rx = max(abs(v.x - c.x) for v in band); ry = max(abs(v.y - c.y) for v in band); cy = (max(v.y for v in band) + min(v.y for v in band)) / 2
hgt = zt - zb + .006
cap.verts.clear(); cap.faces.clear(); cap._key.clear()
cap.tube([((c.x, cy, zb), rx, ry), ((c.x, cy - .004, zb + hgt * .55), rx * .93, ry * .93),
          ((c.x, cy - .004, zb + hgt * .82), rx * .66, ry * .66), ((c.x, cy, zb + hgt), 0, 0)], n=8, caps=(False, False))
for v in K.parts['hat_peak'].verts:   # a curved peak: the sides bend down
    v.z -= 2.2 * (v.x - c.x) ** 2

leg(K, .066, .67, .37, .08, (.07, .074), (.068, .07), (.044, .048), (.036, .04), SHORTS, SKIN, SHOE, foot=(.046, .056, .21), splay=.012)
for v in K.parts['shin_L'].verts:   # shorts' hem steps in to the bare knee
    if v.z > .33: v.x = .075 + (v.x - .075) * .68; v.y = -.01 + (v.y + .01) * .68
arm(K, (.12, .008, 1.06), (.16, .014, .86), (.168, .005, .68), (.028, .036), (.04, .044), (.034, .036), (.028, .03),
    TOP, TOP, SKIN, cuff=(.034, .036), hand=.88)
mirror_limbs(K)

relaxed_pose(K, head=(1, 4, -8), arm_out=10, elbow=(18, 28))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
