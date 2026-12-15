# s_kimono: FF8-class streamer in a kimono-style robe, a woman of about 26 (700-1000 triangles, one 256x128 sheet).
# New for the library: hair pulled back into one long braid down to the waist (part 'braid' under the hair, swaps
# with it), a flower crown (headwear part 'flower_crown': a ring of blossoms over the hair), a kimono-style robe:
# crossed collar, wide sash at the waist, long straight skirt to the ankles, wide hanging sleeves; sandals.
# Proportions: ~1.66 to the crown, head .225, shoulders ~.30 soft, sash at ~1.0-1.1, robe hem ~.08.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, hidden_leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_kimono', out('s_kimono'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, ROBE, SASH, FLOWER, SHOE = '#d7a07c', '#221c1c', '#3a5a7a', '#a83a3a', '#d8a0b0', '#4a3a2a'

hips = K.part('hips', None, (0, 0, .9), uv='tube', color=ROBE, island=(10, 8))
hips.tube([((0, 0, .8), .1, .08), ((0, 0, .97), .124, .088)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .95), uv='frontback', color=ROBE)
torso.tube([((0, -.002, .94), .135, .096), ((0, 0, 1.02), .118, .086), ((0, -.012, 1.17), .134, .1),
            ((0, .006, 1.3), .14, .09), ((0, .01, 1.37), .07, .052)], n=8, sq=.88, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.36), uv='tube', color=SKIN)
neck.tube([((0, .012, 1.34), .036, .038), ((0, 0, 1.45), .032, .035)], n=6, caps=(False, False))
# the crossed collar: a band standing round the back of the neck, dipping to a deep V at the front
col = K.part('collar', 'torso', (0, .012, 1.35), uv='tube', color=ROBE)
col.tube([((0, .012, 1.32), .09, .072, [1, 1, 1, .9, .9, 1, 1, 1]), ((0, .02, 1.385), .07, .06, [1, 1.04, 1.02, .75, .75, 1.02, 1.04, 1])], n=8, caps=(False, False))
for v in col.verts:
    if v.y < -.02: v.z -= .1 * min(1, (-v.y - .02) / .05)
# the wide sash (obi): a stiff band round the waist standing a little off the robe, with a bow at the back
ob = K.part('sash', 'torso', (0, 0, 1.05), uv='tube', color=SASH)
ob.tube([((0, -.004, .985), .132, .096), ((0, -.004, 1.04), .128, .094), ((0, -.006, 1.1), .134, .1)], n=8, sq=.9, caps=(False, False))
ob.tube([((0, .1, 1.05), .02, .02), ((0, .14, 1.07), .09, .03), ((0, .15, 1.04), .1, .028)], n=6, caps=(False, True))  # the bow
# the robe's long straight skirt, overlapped at the front, a little wider at the hem
rb = K.part('robe', 'hips', (0, 0, .95), uv='tube', color=ROBE)
rb.tube([((0, 0, .99), .124, .09), ((0, .002, .86), .16, .118), ((0, -.004, .45), .17, .13), ((0, -.012, .07), .19, .15, [1, 1.02, 1, .98, 1, 1.03, 1, .97, 1, 1.02])],
        n=10, sq=.92, caps=(False, False))

# --- head: young woman; hair pulled back smooth with a short side-parted fringe
K.head('neck', (0, -.038, 1.425), .225, style='real', woman=True, color=SKIN)
K.hair(front=.76, side=.5, back=.3, fringe=.1, side_len=.06, back_len=0, thick=.14, lift=.08, clump=2, jitter=.3,
       sweep=.5, show_brows=True, seed=3, color=HAIR)
# the braid: from the back of the head down the back to the waist, thick plaits narrowing to a tied tip
b0 = Vector(K.hair_point(180, .38, -.01)); br = K.part('braid', 'hair', tuple(b0), uv='tube', color=HAIR)
pts = [(0, 0, 0, .042), (0, .04, -.06, .05), (0, .075, -.16, .04), (0, .085, -.26, .046), (0, .085, -.36, .034),
       (0, .08, -.46, .038), (0, .075, -.54, .02), (0, .072, -.61, .03), (0, .07, -.65, 0)]
br.tube([(tuple(b0 + Vector(p[:3])), p[3], p[3]) for p in pts], n=6, caps=(True, False))
# flower crown: a ring of blossoms over the hair at the top of the forehead (bumpy ring, petals painted)
fc = K.part('flower_crown', 'head', K.hair_point(0, .8), uv='front', color=FLOWER)  # front view: the blossoms keep their shape (a tube island 16 px round the head squeezed them)
r1 = [Vector(K.hair_point(a, .74, .004)) for a in range(0, 360, 30)]
r2 = [Vector(K.hair_point(a + 15, .79, .02 if i % 2 == 0 else .008)) + Vector((0, 0, .008 if i % 2 == 0 else 0)) for i, a in enumerate(range(0, 360, 30))]
r3 = [Vector(K.hair_point(a, .85, .004)) for a in range(0, 360, 30)]
fc.loft([r1, r2, r3], caps=(False, False))

hidden_leg(K, .07, .86, .47, .08, .05, ROBE, SHOE, foot=(.034, .035, .2))
# --- arms: kimono sleeves: wide, hanging, open at the end, the hand coming out of the opening
arm(K, (.15, .012, 1.32), (.19, .02, 1.07), (.2, .008, .86), (.03, .04), (.05, .056), (.06, .07), (.075, .085),
    ROBE, ROBE, SKIN, cuff=(.08, .09), hand=.95, open_cuff=True)
mirror_limbs(K)

relaxed_pose(K, head=(3, 4, -8), arm_out=3, elbow=(18, 22))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
