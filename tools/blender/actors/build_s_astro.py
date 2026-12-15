# s_astro: FF8-class astronaut streamer (no helmet), a woman of about 30 (700-1000 triangles, one 256x128 sheet).
# New for the library: a side-shaved undercut (long top swept over to one side, the sides cropped to stubble),
# a bulky padded spacesuit: a metal neck ring where the helmet would lock on, a control box on the chest, a
# life-support pack on the back, thick padded sleeves and legs with joint rings, big gloves, moon boots.
# Proportions: ~1.70 to the crown, head .225, suited shoulders ~.46, suit waist ~.32, crotch ~.82.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_astro', out('s_astro'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SUIT, METAL, PACK = '#c9906a', '#3a2620', '#d0ccc4', '#8a9098', '#b8b4ac'

hips = K.part('hips', None, (0, 0, .93), uv='tube', color=SUIT)
hips.tube([((0, 0, .8), .124, .1), ((0, 0, .89), .162, .12), ((0, 0, .98), .158, .118)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .97), uv='frontback', color=SUIT)
torso.tube([((0, -.004, .95), .18, .14), ((0, -.006, 1.04), .176, .138), ((0, -.016, 1.2), .21, .158),
            ((0, .006, 1.33), .222, .146), ((0, .01, 1.405), .12, .095)], n=8, sq=.86, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, 1.39), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.37), .038, .04), ((0, 0, 1.47), .034, .037)], n=6, caps=(False, False))
# the metal helmet ring round the neck
nr = K.part('neck_ring', 'torso', (0, .008, 1.4), uv='tube', color=METAL)
nr.tube([((0, .008, 1.37), .112, .1), ((0, .008, 1.41), .114, .102), ((0, .008, 1.43), .088, .078)], n=8, caps=(False, False))
# control box on the chest and the life-support pack on the back
cb = K.part('chestbox', 'torso', (0, -.15, 1.2), uv='front', color=PACK)
cb.tube([((0, -.12, 1.2), .072, .045), ((0, -.175, 1.2), .066, .04)], n=4, sq=.6, caps=(False, True), up=(0, 0, 1))
bp = K.part('backpack', 'torso', (0, .18, 1.2), uv='tube', color=PACK)
bp.tube([((0, .2, 1.0), .17, .075), ((0, .21, 1.2), .18, .08), ((0, .2, 1.4), .165, .072)], n=4, sq=.55, caps=(True, True))

# --- head: woman; side-shaved undercut: cropped sides, a long top swept over to one side
K.head('neck', (0, -.038, 1.45), .225, style='real', woman=True, ears=False, color=SKIN)
K.hair(front=.76, side=.55, back=.24, fringe=.26, side_len=0, back_len=.02, thick=.18, lift=.1, clump=2, jitter=.5,
       sweep=.85, crop=1, seed=4, color=HAIR)
# the space helmet: a big round shell well clear of the head, open at the face (a raised clear visor reads as the
# opening), its lower rim sitting on the neck ring
C = Vector(K._hp['c']) + Vector((0, .012, .02)); RH = .178
hm = K.part('helmet', 'head', tuple(C), uv='tube', color=SUIT)
path = [(tuple(C + Vector((0, 0, RH))), 0, 0)]
for ph in (28, 58, 88, 116, 142):  # a round dome: rings at even angles down the sphere
    r = math.radians(ph); path.append((tuple(C + Vector((0, 0, RH * math.cos(r)))), RH * math.sin(r), RH * math.sin(r) * 1.04))
hm.tube(path, n=12, caps=(False, False), gap=([3, 4, 5, 6, 7], 2))

# --- legs: bulky padded suit legs with a knee ring, moon boots
leg(K, .084, .9, .5, .14, (.088, .094), (.078, .082), (.074, .08), (.068, .072), SUIT, SUIT, PACK, foot=(.058, .07, .25), splay=.012)
for v in K.parts['shin_L'].verts:  # the knee joint ring stands out
    if v.z > .5: v.x = .089 + (v.x - .089) * 1.1; v.y = -.01 + (v.y + .01) * 1.1
arm(K, (.19, .01, 1.36), (.245, .018, 1.1), (.255, .006, .88), (.05, .06), (.074, .078), (.07, .074), (.056, .06),
    SUIT, SUIT, PACK, cuff=(.066, .068), hand=1.25)
mirror_limbs(K)

relaxed_pose(K, head=(2, 4, -8), arm_out=8, elbow=(14, 22))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
