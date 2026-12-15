# h_mage: fantasy RPG lead, an ORIGINAL young battle mage, a woman of about 22 (700-1000 triangles, one 256x128
# sheet), no reference.
# Shape: hair pulled back into one long thick braid down the back (part 'braid' under 'hair'), a thin circlet on the
# brow (headwear), a short pointed shoulder capelet with a standing collar, a fitted robe with a sash that falls to
# the ankles and flares, wide bell sleeves, a tall staff with a ring head and a crystal held in the right hand.
# Proportions: ~1.68 to the crown, staff ~1.95, head .225, narrow shoulders ~.34, robe hem ~.08.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, hidden_leg, arm, mirror_limbs, relaxed_pose, hring, strand
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_mage', out('h_mage'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, ROBE, CAPE, SASH, SHOE, WOOD, GEM, GOLD = '#d7a07c', '#2a1c22', '#6a2a3a', '#2e3448', '#c0a060', '#3a2a20', '#5a3a22', '#6ab0c0', '#b89a50'

hips = K.part('hips', None, (0, 0, .92), uv='tube', color=ROBE, island=(10, 8))
hips.tube([((0, 0, .82), .104, .084), ((0, 0, .95), .128, .092)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .97), uv='frontback', color=ROBE)
torso.tube([((0, -.002, .94), .132, .096), ((0, 0, 1.03), .11, .082), ((0, -.012, 1.18), .138, .102),
            ((0, .006, 1.32), .148, .092), ((0, .01, 1.395), .07, .056)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.385), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.365), .036, .038), ((0, 0, 1.47), .033, .036)], n=6, caps=(False, False))
# the robe's skirt: from the sash, narrow at the waist, wider at the hips, falling to the ankles, flared uneven hem
rb = K.part('robe', 'hips', (0, 0, .97), uv='tube', color=ROBE)
rb.tube([((0, 0, .99), .136, .098), ((0, .002, .88), .175, .13), ((0, -.004, .48), .2, .17, [1, 1.02, 1, .98, 1, 1.02, 1, .98, 1, 1.02]),
         ((0, -.02, .07), .25, .22, [1.04, 1, .96, 1, 1.05, 1, .97, 1, 1.03, 1])], n=10, sq=.9, caps=(False, False), gap=([5], 2))
for v in rb.verts:
    if v.z < .15: v.z += .018 * math.sin(v.x * 40 + v.y * 25) + .012
# a short capelet over the shoulders with a standing collar, pointed at the front and back
cp = K.part('capelet', 'torso', (0, .01, 1.36), uv='tube', color=CAPE)
cp.tube([((0, .012, 1.4), .085, .07), ((0, .01, 1.36), .17, .12), ((0, .008, 1.25), .2, .14, [1.25, 1, .9, 1, 1.25, 1, .9, 1])],
        n=8, phase=0, caps=(False, False))
cl = K.part('collar', 'capelet', (0, .01, 1.4), uv='tube', color=CAPE)
cl.tube([((0, .012, 1.39), .07, .062), ((0, .018, 1.445), .074, .064, [1, 1.06, 1.06, .85, .85, 1.06, 1.06, 1])], n=8, caps=(False, False))

# --- head: young woman; hair drawn back off the face into a long braid; a thin circlet across the brow
K.head('neck', (0, -.038, 1.45), .225, style='real', woman=True, color=SKIN)
K.hair(front=.74, side=.5, back=.3, fringe=.1, side_len=.06, back_len=.04, thick=.14, lift=.06, clump=2, jitter=.3,
       sweep=.4, seed=4, color=HAIR)
b0 = Vector(K.hair_point(180, .4, -.01))
strand(K, 'braid', 'hair', [b0, b0 + Vector((0, .04, -.08)), b0 + Vector((.005, .05, -.2)), b0 + Vector((.01, .04, -.34)),
                            b0 + Vector((.012, .03, -.42)), b0 + Vector((.012, .03, -.47))], [.04, .038, .032, .024, .02, 0], HAIR, n=6, flat=.8)
rr = [hring(K, .76, .003, 1.0), hring(K, .79, .004, 1.0)]
ci = K.part('circlet', 'head', rr[0][0], uv='tube', color=GOLD)
ci.tube(rr, n=10, caps=(False, False))
f0 = Vector(K.hair_point(0, .78, .01))   # a small gem at the front of the circlet
ci.tube([(tuple(f0 + Vector((0, .006, .016))), 0, 0), (tuple(f0 + Vector((0, -.004, 0))), .012, .006), (tuple(f0 + Vector((0, .006, -.016))), 0, 0)], n=4, caps=(False, False))

hidden_leg(K, .075, .9, .5, .1, .056, ROBE, SHOE, foot=(.04, .045, .22))
arm(K, (.15, .01, 1.35), (.192, .016, 1.09), (.2, .006, .87), (.03, .04), (.046, .05), (.05, .052), (.058, .06),
    ROBE, ROBE, SKIN, cuff=(.08, .082), hand=1.02, open_cuff=True)
mirror_limbs(K)
# the staff, held upright in the right fist: a shaft to the ground, a ring head with a crystal inside it
w = K.parts['hand_R'].pivot; hx, hy = w.x - .002, w.y - .02
st = K.part('staff', 'hand_R', (hx, hy, .8), uv='tube', color=WOOD, island=(8, 40))
st.tube([((hx, hy, .06), .014, .014), ((hx, hy, .8), .017, .017), ((hx, hy, 1.7), .015, .015), ((hx, hy, 1.76), .022, .022)], n=5, caps=(True, False))
rg = K.part('staff_head', 'staff', (hx, hy, 1.86), uv='tube', color=GOLD)
ring = [(hx + .09 * math.sin(a), hy, 1.86 + .1 * math.cos(a) - .0) for a in [math.radians(d) for d in (200, 245, 290, 335, 25, 70, 115, 160)]]
rg.tube([((hx - .02, hy, 1.755), .02, .02)] + [(p, .014, .014) for p in ring] + [((hx + .02, hy, 1.755), .02, .02)], n=4, caps=(False, False), rect=(0, 0, 1, .7))
rg.tube([((hx, hy, 1.8), 0, 0), ((hx, hy, 1.86), .035, .035), ((hx, hy, 1.93), 0, 0)], n=5, caps=(False, False), rect=(0, .7, 1, 1))

relaxed_pose(K, head=(2, -4, -8), arm_out=5, elbow=(14, 10))
K.orient('hand_R', along=(0, 0, -1), side=(-.55, -.85, 0), side_rest=(-1, 0, 0))   # review pose only: the staff stands upright
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
