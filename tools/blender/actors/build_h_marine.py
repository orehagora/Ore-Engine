# h_marine: sci-fi shooter lead, an ORIGINAL armoured space marine, a big man of about 35 (700-1000 triangles,
# one 256x128 sheet), no reference.
# Shape: a sealed rounded helmet that covers the whole head down past the jaw (part 'helmet' = swappable headwear)
# with a wide wraparound visor band (child 'visor') and a stubby side antenna; under it a crew cut and a scarred
# face for swapping. Heavy layered armour: a deep chest plate, a gorget, huge rounded pauldrons, a power pack on the
# back, armoured forearms and gauntlets, thick thigh plates, knee guards and big armoured boots.
# Proportions: ~1.84 to the crown (helmet ~1.93), head .24, pauldrons ~.66 wide, waist ~.34, crotch ~.90.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, hring
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_marine', out('h_marine'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, ARMOR, SUIT, VISOR, PACK, TRIM = '#b07a58', '#3a3028', '#5a6a7a', '#2a2c30', '#c88a3a', '#4a5260', '#c06a2a'

hips = K.part('hips', None, (0, 0, .98), uv='tube', color=SUIT)
hips.tube([((0, 0, .87), .13, .1), ((0, 0, .96), .17, .12), ((0, 0, 1.04), .166, .116)], n=8, sq=.82, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.03), uv='frontback', color=ARMOR)
torso.tube([((0, -.006, 1.0), .176, .124), ((0, -.008, 1.08), .17, .124), ((0, -.034, 1.26), .225, .165),
            ((0, -.01, 1.41), .235, .15), ((0, .014, 1.49), .13, .1)], n=8, sq=.8, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.48), uv='tube', color=SUIT)
neck.tube([((0, .012, 1.46), .06, .06), ((0, 0, 1.56), .052, .054)], n=6, caps=(False, False))
gg = K.part('gorget', 'torso', (0, .008, 1.48), uv='tube', color=ARMOR)
gg.tube([((0, .01, 1.45), .135, .112), ((0, .012, 1.52), .085, .078)], n=8, caps=(False, False))
pk = K.part('backpack', 'torso', (0, .2, 1.28), uv='tube', color=PACK)
pk.tube([((0, .19, 1.1), .15, .07), ((0, .205, 1.28), .17, .08), ((0, .195, 1.45), .14, .065)], n=4, sq=.55, caps=(True, True))

# --- head: square-jawed man with a crew cut (hidden), a sealed helmet over it
K.head('neck', (0, -.045, 1.56), .24, style='real', jaw=1.2, ears=False, color=SKIN)
K.hair(front=.86, side=.6, back=.3, fringe=0, side_len=0, back_len=0, thick=.13, lift=.08, seed=1, color=HAIR)
rr = [hring(K, 1.0, .03, .55), hring(K, .88, .042, 1.0), hring(K, .6, .05, 1.08), hring(K, .32, .05, 1.08, -.004),
      hring(K, .02, .045, 1.0, -.01)]
top = Vector(rr[0][0]) + Vector((0, 0, .035))
low = (rr[-1][0][0], rr[-1][0][1] + .02, rr[-1][0][2] - .06)
hm = K.part('helmet', 'head', K.hair_point(0, .9), uv='tube', color=ARMOR)
hm.tube([(tuple(top), 0, 0)] + rr + [(low, .095, .1)], n=8, caps=(False, False))
for v in hm.verts:   # the face (nose) sticks out past the hair outline: the helmet's front bulges forward over it
    if v.y < -.06 and v.z < top.z - .06: v.y -= .035
# the visor: a wide wraparound band across the eyes, standing proud of the helmet
vs = K.part('visor', 'helmet', K.hair_point(0, .52, .06), uv='front', color=VISOR)
yaws = (-75, -40, 0, 40, 75)
def vpt(a, t):   # a point just proud of the helmet shell (the shell is the hair outline scaled by ~1.08 about its centre)
    ctr = Vector(hring(K, t, .05)[0]); p = Vector(K.hair_point(a, t, .05)); q = ctr + (p - ctr) * 1.13; q.z = p.z; q.y -= .035 * max(0, -q.y - .02) / .08; return q
r0 = [vpt(a, .4) for a in yaws]; r1 = [vpt(a, .64) for a in yaws]
for i in range(4): vs.face([r0[i], r0[i + 1], r1[i + 1], r1[i]])
# a stubby antenna on the left side of the helmet
an = K.part('antenna', 'helmet', K.hair_point(100, .55, .05), uv='tube', color=PACK, island=(4, 10))
a0 = Vector(K.hair_point(100, .55, .045))
an.tube([(tuple(a0), .016, .016), (tuple(a0 + Vector((.02, .01, .09))), .008, .008), (tuple(a0 + Vector((.024, .012, .14))), 0, 0)], n=4, caps=(False, False))

# --- legs: thick armoured thighs, knee guards, big armoured boots
leg(K, .1, .94, .53, .1, (.096, .1), (.08, .086), (.078, .084), (.068, .072), ARMOR, ARMOR, ARMOR, foot=(.066, .07, .29))
for v in K.parts['shin_L'].verts:   # the knee guard stands out at the front
    if v.z > .5 and v.y < -.02: v.y -= .02
arm(K, (.23, .012, 1.45), (.3, .02, 1.16), (.315, .008, .93), (.05, .06), (.072, .076), (.068, .072), (.058, .062),
    SUIT, ARMOR, ARMOR, cuff=(.074, .076), hand=1.25)
# huge rounded pauldron on the upper arm
pd = K.part('pauldron_L', 'uparm_L', (.23, .012, 1.44), uv='tube', color=ARMOR)
pd.tube([((.17, .012, 1.5), .03, .08), ((.24, .012, 1.52), .1, .125), ((.31, .012, 1.45), .11, .13), ((.335, .012, 1.33), .09, .115)],
        n=6, caps=(True, False))
mirror_limbs(K); K.mirror('pauldron_L', 'pauldron_R')

relaxed_pose(K, head=(2, -3, -8), arm_out=14, elbow=(12, 22))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
