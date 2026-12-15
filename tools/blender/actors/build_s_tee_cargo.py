import sys, os
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector

K = Kit('s_tee_cargo', out('s_tee_cargo'), tex=(256, 128), tri_budget=(700, 1150))
SKIN, HAIR, TEE = '#c89270', '#3a2a1e', '#6a6a70'
BAND, TROUS, SHOE, SOLE = '#c6c5c1', '#a3a19d', '#2c2829', '#dedcd6'

hips = K.part('hips', None, (0, 0, .87), uv='tube', color=BAND)
hips.tube([((0, 0, .752), .12, .084), ((0, 0, .765), .166, .106), ((0, -.004, .905), .15, .104),
           ((0, -.004, .935), .13, .092)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .92), uv='frontback', color=TEE)
torso.tube([((0, -.004, .9), .146, .104), ((0, -.004, .925), .148, .106), ((0, -.006, 1.0), .14, .1),
            ((0, -.008, 1.15), .158, .108), ((0, .008, 1.27), .166, .1), ((0, .012, 1.335), .07, .056)], n=8, sq=.88, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.33), uv='tube', color=SKIN)
neck.tube([((0, .01, 1.305), .046, .046), ((0, 0, 1.41), .041, .041)], n=6, caps=(False, False))

K.head('neck', (0, -.04, 1.39), .23, width=.23 * .72, style='real', color=SKIN)
K.hair(front=.70, side=.45, back=.18, fringe=.12, side_len=.06, back_len=.08, thick=.16, lift=.08, clump=2, jitter=.5,
       sweep=0, crop=1, seed=3, color=HAIR)

x, top, knee, ankle = .08, .84, .47, .09
kx, ax = x + .012, x + .016
th = K.part('thigh_L', 'hips', (x, 0, top - .02), uv='tube', color=TROUS)
th.tube([((.078, .002, .80), .074, .076), ((.088, -.002, .7), .096, .09), ((.098, -.007, .6), .098, .09),
         ((.102, -.012, knee), .094, .086)], n=8, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (kx, -.01, knee), uv='tube', color=TROUS)
sh.tube([((.102, -.012, knee + .012), .093, .085), ((.107, -.002, .28), .099, .091),
         ((.11, .004, .15), .11, .1, [1, 1.06, 1, .96, 1, 1.06, 1, .96]), ((.111, .004, ankle + .006), .094, .088)], n=8, caps=(False, False))

import math
A = math.radians(32)
NX, NY, TX, TY = math.cos(A), -math.sin(A), math.sin(A), math.cos(A)


def P(w, u, z):
    return (.098 + NX * w + TX * u, -.007 + NY * w + TY * u, z)


ox, y0, y1, z0, z1 = .093, -.044, .042, .535, .665
pk = K.part('pocket_L', 'thigh_L', P(ox, 0, .6), uv='side', color=TROUS, island=(14, 16))
fx = ox + .016
pk.face([P(fx, y0, z0), P(fx, y1, z0), P(fx, y1, z1), P(fx, y0, z1)])
pk.face([P(ox, y0, z0), P(ox, y1, z0), P(fx, y1, z0), P(fx, y0, z0)])
pk.face([P(ox, y1, z0), P(ox, y1, z1), P(fx, y1, z1), P(fx, y1, z0)])
pk.face([P(ox, y0, z1), P(ox, y0, z0), P(fx, y0, z0), P(fx, y0, z1)])
gx, f0, f1, fz = fx + .007, y0 - .007, y1 + .007, z1 + .014
pk.face([P(gx, f0, z1 - .03), P(gx, f1, z1 - .03), P(gx - .005, f1, fz), P(gx - .005, f0, fz)])
pk.face([P(ox - .002, f0, fz), P(gx - .005, f0, fz), P(gx - .005, f1, fz), P(ox - .002, f1, fz)])
pk.face([P(gx, f0, z1 - .03), P(gx - .005, f0, fz), P(ox - .002, f0, fz), P(fx, f0, z1 - .03)])
pk.face([P(gx, f1, z1 - .03), P(fx, f1, z1 - .03), P(ox - .002, f1, fz), P(gx - .005, f1, fz)])

fxc = .112
ft = K.part('foot_L', 'shin_L', (ax, .008, ankle - .01), uv='side', color=SHOE)
ft.tube([((fxc, .082, .072), .056, .036), ((fxc, .045, .092), .066, .056), ((fxc + .003, -.06, .074), .07, .044),
         ((fxc + .005, -.16, .056), .064, .026), ((fxc + .005, -.205, .05), .046, .016)],
        n=6, sq=.72, up=(0, 0, 1))
so = K.part('sole_L', 'foot_L', (fxc, -.05, .02), uv='side', color=SOLE, island=(24, 8))
so.tube([((fxc, .095, .022), .06, .022), ((fxc + .002, .0, .02), .074, .021),
         ((fxc + .005, -.165, .02), .07, .021), ((fxc + .005, -.222, .026), .048, .019)], n=6, sq=.8, up=(0, 0, 1))

SH, EL = Vector((.16, .012, 1.285)), Vector((.205, .018, 1.05))
arm(K, tuple(SH), tuple(EL), (.212, .006, .83), (.018, .022), (.044, .048), (.036, .038), (.027, .03), SKIN, SKIN, SKIN, hand=1.0)
p1 = SH + Vector((.012, 0, -.05)); d = (EL - p1).normalized()
sl = K.part('sleeve_L', 'uparm_L', tuple(SH), uv='tube', color=TEE)
sl.tube([(tuple(Vector((p1.x - .014, SH.y, SH.z - .01))), .05, .056), (tuple(p1), .056, .058),
         (tuple(p1 + d * .1), .056, .058),
         (tuple(p1 + d * .115), .058, .06)], n=6, caps=(False, False))
mirror_limbs(K)
K.mirror('sleeve_L', 'sleeve_R')
K.mirror('pocket_L', 'pocket_R')
K.mirror('sole_L', 'sole_R')

relaxed_pose(K, head=(4, -4, -10), arm_out=5, elbow=(18, 26), knee=18)
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
