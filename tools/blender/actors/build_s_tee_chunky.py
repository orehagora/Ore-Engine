import sys, os, math
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector

K = Kit('s_tee_chunky', out('s_tee_chunky'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, TEE = '#c89270', '#3a2a1e', '#6a6a70'
BAND, TROUS, POCKET, SHOE, SOLE = '#767470', '#4c4a46', '#64625d', '#2c2829', '#dedcd6'
CHIN = 1.2

hips = K.part('hips', None, (0, 0, .78), uv='frontback', color=BAND)
hips.tube([((0, -.002, .7), .176, .136), ((0, -.004, .91), .152, .112), ((0, -.004, .93), .12, .088)], n=8, sq=.86, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .9), uv='frontback', color=TEE)
torso.tube([((0, -.004, .76), .13, .095), ((0, -.004, .875), .142, .104), ((0, -.004, .886), .168, .124),
            ((0, -.006, 1.03), .172, .12), ((0, .002, 1.135), .182, .108), ((0, .008, 1.188), .074, .06)],
           n=8, sq=.88, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.17), uv='tube', color=SKIN)
neck.tube([((0, .006, 1.15), .062, .057), ((0, -.004, CHIN + .06), .058, .054)], n=6, caps=(False, False))
collar = K.part('collar', 'torso', (0, .006, 1.18), uv='tube', color=TEE, island=(24, 6))
collar.tube([((0, .008, 1.172), .088, .074), ((0, .004, 1.203), .071, .062)], n=8, caps=(False, False))

K.head('neck', (0, -.03, CHIN), .28, width=.28 * .72, style='real', color=SKIN)
K.hair(front=.70, side=.45, back=.18, fringe=.12, side_len=.06, back_len=.08, thick=.16, lift=.08, clump=2, jitter=.5,
       sweep=0, crop=1, seed=3, color=HAIR)

BULGE = [1.04, 1, .97, 1.03, 1.06, .98, 1.02]
th = K.part('thigh_L', 'hips', (.1, 0, .75), uv='tube', color=TROUS)
th.tube([((.095, .0, .74), .08, .085), ((.132, -.003, .675), .108, .11), ((.138, -.008, .565), .114, .115, BULGE),
         ((.142, -.01, .44), .112, .111)], n=7, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.127, -.01, .44), uv='tube', color=TROUS)
sh.tube([((.142, -.01, .452), .11, .109), ((.148, -.005, .32), .122, .118, [1, 1.05, .96, 1.04, 1, .95, 1.05]),
         ((.153, .0, .228), .13, .124, [1.06, 1, 1.04, .97, 1.05, 1, .98]), ((.155, .004, .198), .113, .106)],
        n=7, caps=(False, False))

A = math.radians(34)
NX, NY, TX, TY = math.cos(A), -math.sin(A), math.sin(A), math.cos(A)


def P(w, u, z):
    return (.138 + NX * w + TX * u, -.008 + NY * w + TY * u, z)


w0, w1, u0, u1, z0, z1 = .096, .152, -.064, .064, .49, .645
pk = K.part('pocket_L', 'thigh_L', P(w0, 0, .56), uv='side', color=POCKET, island=(16, 18))
pk.face([P(w1, u0, z0), P(w1, u1, z0), P(w1, u1, z1), P(w1, u0, z1)])
pk.face([P(w0, u0, z0), P(w0, u1, z0), P(w1, u1, z0), P(w1, u0, z0)])
pk.face([P(w0, u1, z0), P(w0, u1, z1), P(w1, u1, z1), P(w1, u1, z0)])
pk.face([P(w0, u0, z1), P(w0, u0, z0), P(w1, u0, z0), P(w1, u0, z1)])
gw, f0, f1, ft, fb = w1 + .01, u0 - .008, u1 + .008, z1 + .03, z1 - .035
pk.face([P(gw, f0, fb), P(gw, f1, fb), P(gw - .004, f1, ft), P(gw - .004, f0, ft)])
pk.face([P(w0 - .004, f0, ft), P(gw - .004, f0, ft), P(gw - .004, f1, ft), P(w0 - .004, f1, ft)])
pk.face([P(gw, f0, fb), P(gw - .004, f0, ft), P(w0 - .004, f0, ft), P(w1, f0, fb)])
pk.face([P(gw, f1, fb), P(w1, f1, fb), P(w0 - .004, f1, ft), P(gw - .004, f1, ft)])

fx = .158
ft_ = K.part('foot_L', 'shin_L', (fx, .005, .15), uv='side', color=SHOE)
ft_.tube([((fx, .1, .11), .072, .05), ((fx, .045, .135), .094, .075), ((fx + .003, -.075, .115), .104, .058),
          ((fx + .005, -.185, .09), .088, .034)], n=6, sq=.78, up=(0, 0, 1))
so = K.part('sole_L', 'foot_L', (fx, -.04, .04), uv='side', color=SOLE, island=(26, 9))
so.tube([((fx, .122, .042), .084, .042), ((fx + .003, -.04, .04), .11, .042),
         ((fx + .006, -.222, .046), .086, .04)], n=6, sq=.84, up=(0, 0, 1))

SH, EL, WR = Vector((.165, .0, 1.1)), Vector((.235, .01, .875)), Vector((.278, .0, .685))
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=SKIN)
ua.tube([(tuple(SH + Vector((-.03, 0, -.01))), .048, .052), (tuple(SH + Vector((.012, 0, -.05))), .056, .058),
         (tuple(EL), .051, .053)], n=6, caps=(False, False))
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=SKIN)
fa.tube([(tuple(EL + Vector((0, 0, .015))), .05, .052), (tuple(WR + Vector((0, 0, .02))), .045, .048)], n=6, caps=(False, False))
d = (WR - EL).normalized()
hd = K.part('hand_L', 'forearm_L', tuple(WR), uv='side', color=SKIN, density=1.3)
hd.tube([(tuple(WR - d * .02), .045, .048), (tuple(WR + d * .035), .054, .052), (tuple(WR + d * .098), .057, .054),
         (tuple(WR + d * .126), .046, .043)], n=6, sq=.9, caps=(False, True))
du = (EL - SH).normalized(); p1 = SH + Vector((.012, 0, -.035))
sl = K.part('sleeve_L', 'uparm_L', tuple(SH), uv='tube', color=TEE)
sl.tube([(tuple(SH + Vector((-.012, 0, -.012))), .064, .068), (tuple(p1), .079, .079), (tuple(p1 + du * .13), .074, .074)],
        n=6, caps=(False, False))

mirror_limbs(K)
K.mirror('sleeve_L', 'sleeve_R')
K.mirror('pocket_L', 'pocket_R')
K.mirror('sole_L', 'sole_R')

relaxed_pose(K, head=(4, -4, -10), arm_out=4, elbow=(14, 20), knee=14)
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
