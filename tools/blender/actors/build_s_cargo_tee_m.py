import sys, os
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector

K = Kit('s_cargo_tee_m', out('s_cargo_tee_m'), tex=(256, 128), tri_budget=(600, 1000))
SKIN, HAIR, TEE, SLEEVE = '#7a5236', '#25170c', '#1c1b1d', '#3a2e28'
TROUS, BAND, SHOE = '#a8a6a1', '#c6c5c1', '#2c2829'
CHIN = (0, -.03, .785)

hips = K.part('hips', None, (0, 0, .45), uv='tube', color=BAND)
hips.tube([((0, .002, .565), .104, .074), ((0, 0, .53), .128, .086), ((0, 0, .5), .138, .09), ((0, 0, .45), .14, .09),
           ((0, 0, .43), .158, .088), ((0, .004, .395), .17, .082)], n=8, sq=.85, caps=(False, False))

torso = K.part('torso', 'hips', (0, 0, .55), uv='frontback', color=TEE)
torso.tube([((0, 0, .45), .1, .07), ((0, 0, .515), .118, .08), ((0, -.002, .53), .134, .092), ((0, -.004, .6), .13, .09),
            ((0, -.006, .665), .134, .09), ((0, .004, .705), .142, .082), ((0, .01, .738), .056, .05)],
           n=8, sq=.88, caps=(False, False))

neck = K.part('neck', 'torso', (0, .008, .735), uv='tube', color=SKIN)
neck.tube([((0, .01, .72), .04, .04), ((0, .002, .8), .038, .038)], n=6, caps=(False, False))

K.head('neck', CHIN, .24, width=.24 * .8, style='real', jaw=1.1, color=SKIN)
K.hair(front=.74, side=.5, back=.2, fringe=.12, side_len=.04, back_len=.06, thick=.14, lift=.07, clump=2, jitter=.5,
       crop=1, seed=3, color=HAIR)

x, top, knee, ankle = .096, .45, .26, .085
kx, ax = x + .004, x + .006
th = K.part('thigh_L', 'hips', (x, 0, top - .02), uv='tube', color=TROUS)
th.tube([((x, 0, top), .086, .076), ((x + .003, -.006, .35), .094, .08), ((kx, -.01, knee), .09, .078)], n=8, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (kx, -.01, knee), uv='tube', color=TROUS)
sh.tube([((kx, -.01, knee + .015), .088, .076), ((kx + .001, -.002, .19), .093, .08), ((ax, .004, .125), .1, .086),
         ((ax, .006, .1), .104, .088), ((ax, .008, ankle), .1, .086)], n=8, caps=(False, False))
ft = K.part('foot_L', 'shin_L', (ax, .008, ankle), uv='side', color=SHOE)
ft.tube([((ax, .07, .055), .048, .05), ((ax + .002, .03, .062), .06, .06), ((ax + .004, -.04, .054), .066, .052),
         ((ax + .006, -.1, .04), .06, .038), ((ax + .006, -.128, .03), .046, .026)], n=8, sq=.72, up=(0, 0, 1))

ox, y0, y1, z0, z1 = .188, -.046, .04, .262, .362
pk = K.part('pocket_L', 'thigh_L', (ox, 0, .31), uv='side', color=TROUS, island=(14, 14))
fx = ox + .014
pk.face([(fx, y0, z0), (fx, y1, z0), (fx, y1, z1), (fx, y0, z1)])
pk.face([(ox, y0, z0), (ox, y1, z0), (fx, y1, z0), (fx, y0, z0)])
pk.face([(ox, y1, z0), (ox, y1, z1), (fx, y1, z1), (fx, y1, z0)])
pk.face([(ox, y0, z1), (ox, y0, z0), (fx, y0, z0), (fx, y0, z1)])
gx, f0, f1, fz = fx + .006, y0 - .006, y1 + .006, z1 + .012
pk.face([(gx, f0, z1 - .026), (gx, f1, z1 - .026), (gx - .004, f1, fz), (gx - .004, f0, fz)])
pk.face([(ox - .002, f0, fz), (gx - .004, f0, fz), (gx - .004, f1, fz), (ox - .002, f1, fz)])
pk.face([(gx, f0, z1 - .026), (gx - .004, f0, fz), (ox - .002, f0, fz), (fx, f0, z1 - .026)])
pk.face([(gx, f1, z1 - .026), (fx, f1, z1 - .026), (ox - .002, f1, fz), (gx - .004, f1, fz)])

SH, EL = Vector((.142, .006, .69)), Vector((.18, .012, .565))
arm(K, tuple(SH), tuple(EL), (.196, .004, .44), (.02, .024), (.036, .038), (.031, .033), (.025, .027), SKIN, SKIN, SKIN, hand=.62)
p1 = SH + Vector((.012, 0, -.036)); d = (EL - p1).normalized()
sl = K.part('sleeve_L', 'uparm_L', tuple(SH), uv='tube', color=SLEEVE)
sl.tube([(tuple(Vector((p1.x - .014, SH.y, SH.z - .006))), .046, .05), (tuple(p1), .052, .054),
         (tuple(p1 + d * .075), .052, .053), (tuple(p1 + d * .088), .054, .055)], n=6, caps=(False, False))
mirror_limbs(K)
K.mirror('sleeve_L', 'sleeve_R')
K.mirror('pocket_L', 'pocket_R')

relaxed_pose(K, head=(3, -3, -8), arm_out=14, elbow=(10, 16), knee=8)
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
