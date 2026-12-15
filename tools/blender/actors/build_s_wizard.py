# s_wizard: FF8-class old wizard streamer, a tall thin old man (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a tall pointed wizard's hat with a wide brim and a bent-back tip, long grey hair to the
# shoulders, a long wizard beard down the chest (geometry, part 'beard', stays with the face), a mage's robe to the
# ankles with a belt and wide bell sleeves.
# Proportions: ~1.80 to the crown (hat tip ~2.15), head .24, narrow sloping shoulders ~.38, robe hem ~.10.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, hidden_leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_wizard', out('s_wizard'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, ROBE, HAT, SHOE, LEG = '#c08a6a', '#9a9690', '#3a3466', '#2e2a58', '#3a2a1e', '#3a3466'

# --- trunk: thin, a little stooped; the robe's bodice, then a long flared skirt
hips = K.part('hips', None, (0, 0, .97), uv='tube', color=ROBE, island=(10, 8))
hips.tube([((0, 0, .86), .11, .09), ((0, 0, 1.03), .135, .095)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.02), uv='frontback', color=ROBE)
torso.tube([((0, -.004, .99), .15, .106), ((0, 0, 1.07), .132, .096), ((0, -.006, 1.26), .17, .118),
            ((0, .012, 1.415), .18, .108), ((0, .016, 1.485), .095, .072)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .01, 1.48), uv='tube', color=SKIN)
neck.tube([((0, .014, 1.46), .045, .046), ((0, .004, 1.56), .041, .045)], n=6, caps=(False, False))
# robe skirt: starts inside the bodice at the belt, wider at the hips, falls to the ankles, the hem flared and uneven
rb = K.part('robe', 'hips', (0, 0, 1.0), uv='tube', color=ROBE)
rb.tube([((0, 0, 1.04), .145, .104), ((0, .004, .9), .19, .14), ((0, -.004, .5), .225, .19, [1, 1.02, 1, .98, 1, 1.02, 1, .98, 1, 1.02]),
         ((0, -.02, .1), .27, .23, [1.04, 1, .96, 1, 1.05, 1, .97, 1, 1.03, 1])], n=10, sq=.9, caps=(False, False))
for v in rb.verts:  # lift the hem unevenly
    if v.z < .2: v.z += .02 * math.sin(v.x * 40 + v.y * 25) + .01
# shawl collar of the robe lying on the shoulders
col = K.part('collar', 'torso', (0, .01, 1.46), uv='tube', color=ROBE)
col.tube([((0, .014, 1.43), .16, .11, [1, 1, 1, .8, .8, 1, 1, 1]), ((0, .02, 1.495), .11, .085, [1, 1.05, 1.03, .7, .7, 1.03, 1.05, 1])], n=8, caps=(False, False))
for v in col.verts:
    if v.y < -.02: v.z -= .06 * min(1, (-v.y - .02) / .07)

# --- head: an old man, gaunt, big nose; long grey hair to the shoulders under the hat
K.head('neck', (0, -.04, 1.535), .24, style='real', jaw=.95, nose=1.5, color=SKIN)
K.hair(front=.76, side=.06, back=-.18, fringe=0, side_len=.06, back_len=.1, flare=-.1, clump=2, jitter=.5,
       thick=.14, lift=.08, recede=.4, seed=2, color=HAIR)
# the wizard's hat: wide brim, tall cone; the tip bends back and droops
hat = K.hat('brim', sit=.78, height=1.55, brim=.5, n=10, color=HAT)
c = hat.pivot.copy()
zt = max(v.z for v in hat.verts)
for v in hat.verts:
    t = (v.z - c.z) / max(zt - c.z, 1e-6)
    if t > .3: v.y += .14 * (t - .3) ** 2; v.z -= .06 * max(t - .7, 0)
    if v.z < c.z - .004: v.z += .012 * math.sin(math.atan2(v.x - c.x, v.y - c.y) * 3)  # a wavy floppy brim
# long beard: starts under the mouth, covers the chin, flows down over the chest to a point
m = Vector(K.marks['mouth']); chin = Vector((0, -.04, 1.535))
bd = K.part('beard', 'head', (0, m.y + .02, m.z - .02), uv='front', color=HAIR, density=1.6)
bd.tube([((0, m.y + .022, m.z - .016), .058, .03), ((0, chin.y - .008, chin.z - .008), .066, .05),
         ((0, chin.y - .055, chin.z - .1), .058, .042), ((0, chin.y - .085, chin.z - .2), .036, .03),
         ((0, chin.y - .095, chin.z - .27), 0, 0)], n=8, caps=(True, False))

# --- legs hidden under the robe, soft shoes peeking out
hidden_leg(K, .08, .93, .52, .1, .06, LEG, SHOE, foot=(.042, .045, .23))
# --- arms: robe sleeves widening into bell cuffs open at the end; thin old hands
arm(K, (.19, .014, 1.44), (.245, .02, 1.16), (.258, .01, .935), (.034, .046), (.052, .058), (.055, .058), (.06, .062),
    ROBE, ROBE, SKIN, cuff=(.085, .088), hand=1.05, open_cuff=True)
mirror_limbs(K)

relaxed_pose(K, head=(5, -3, -8), arm_out=4)
K.face_yaw = -12; K.face_pitch = -4
K.finish(render=not os.environ.get('S_NORENDER'))
