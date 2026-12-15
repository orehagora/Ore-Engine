# h_agent: stealth-action lead, an ORIGINAL covert agent, a lean woman of about 32 (700-1000 triangles, one 256x128
# sheet), no reference, no insignia.
# Shape: a blunt jaw-length black bob, slim twin-lens goggles pushed up on the brow (part 'goggles' = swappable
# headwear), a close-fitting sneaking suit with a high roll collar, a shoulder harness (painted) carrying a flat pack
# on the back, a utility belt with a thigh pouch on the left leg, gloves and soft-soled boots.
# Proportions: ~1.70 to the crown, head .225, shoulders ~.35, waist narrow, crotch ~.86.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, hring
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_agent', out('h_agent'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SUIT, PANEL, GEAR, LENS, BOOT = '#9a6444', '#161416', '#3a3e44', '#262a2e', '#4a4638', '#4a8a6a', '#1e1e22'

hips = K.part('hips', None, (0, 0, .94), uv='tube', color=SUIT)
hips.tube([((0, 0, .82), .104, .084), ((0, 0, .9), .136, .096), ((0, 0, .985), .124, .088)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .98), uv='frontback', color=SUIT)
torso.tube([((0, -.002, .955), .128, .09), ((0, 0, 1.04), .108, .08), ((0, -.012, 1.2), .142, .104),
            ((0, .006, 1.345), .152, .094), ((0, .01, 1.415), .072, .056)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.405), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.385), .036, .038), ((0, 0, 1.49), .033, .036)], n=6, caps=(False, False))
col = K.part('collar', 'torso', (0, .008, 1.41), uv='tube', color=SUIT)
col.tube([((0, .01, 1.39), .07, .062), ((0, .008, 1.47), .048, .05)], n=8, caps=(False, False))
pk = K.part('backpack', 'torso', (0, .14, 1.22), uv='back', color=GEAR)
pk.tube([((0, .115, 1.08), .1, .03), ((0, .125, 1.22), .11, .035), ((0, .12, 1.33), .09, .03)], n=4, sq=.55, caps=(True, True))
bt = K.part('belt', 'hips', (0, 0, .96), uv='tube', color=GEAR)
bt.tube([((0, 0, .945), .142, .102), ((0, 0, .985), .136, .098)], n=8, caps=(False, False))

# --- head: calm, focused; a blunt black bob, slim goggles pushed up on the brow
K.head('neck', (0, -.038, 1.47), .225, style='real', woman=True, color=SKIN)
K.hair(front=.7, side=.1, back=.05, fringe=.12, side_len=.06, back_len=.06, thick=.14, lift=.06, jitter=0, curl=.35,
       sweep=.3, seed=5, color=HAIR)
rr = [hring(K, .8, .004, 1.0), hring(K, .85, .005, 1.0)]
gg = K.part('goggles', 'head', rr[0][0], uv='tube', color=GEAR)
gg.tube(rr, n=10, caps=(False, False), rect=(0, 0, 1, .4))
for sx in (1, -1):
    c = Vector(K.hair_point(28 * sx, .86, .02))
    gg.tube([(tuple(c + Vector((0, .02, -.004))), .024, .016), (tuple(c), .026, .018), (tuple(c - Vector((0, .018, -.006))), .022, .015)], n=6, up=(0, 0, 1),
            caps=(False, True), rect=(0, .5, .5, 1) if sx > 0 else (.5, .5, 1, 1))

leg(K, .074, .9, .49, .1, (.068, .072), (.052, .056), (.052, .056), (.042, .046), SUIT, SUIT, BOOT, foot=(.042, .05, .23), splay=.01)
arm(K, (.154, .01, 1.37), (.198, .016, 1.11), (.206, .006, .89), (.032, .042), (.048, .052), (.04, .042), (.032, .034),
    SUIT, SUIT, PANEL, cuff=(.04, .042), hand=1.05)
mirror_limbs(K)
tp = K.part('thigh_pouch', 'thigh_L', (.13, -.02, .8), uv='front', color=GEAR, island=(8, 8))
tp.tube([((.15, -.02, .84), .02, .04), ((.158, -.02, .78), .022, .044), ((.154, -.018, .73), .018, .036)], n=4, sq=.6, caps=(True, True))

relaxed_pose(K, head=(2, -4, -8), arm_out=7, elbow=(18, 26))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
