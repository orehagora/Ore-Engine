import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, mirror_limbs
from ps1kit import Kit
from mathutils import Vector

K = Kit('s_chibi_cargo', out('s_chibi_cargo'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, TEE, SLEEVE, BAND, TROUS, SHOE = '#8a5a3c', '#2a1a10', '#18181a', '#3a2c26', '#cfcecb', '#a3a19d', '#2c2729'

CHIN = .74


def quad(part, pts, outward):
    p = [Vector(v) for v in pts]
    n = (p[1] - p[0]).cross(p[3] - p[0])
    if n.dot(Vector(outward)) < 0: p = p[::-1]
    part.face([tuple(v) for v in p])


def pocket(part, cx, rx, z0, z1, y0, y1, d):
    x0 = cx + rx * .9
    a, b = x0 + d * .75, x0 + d
    quad(part, [(a, y0, z0), (a, y1, z0), (b, y1, z1), (b, y0, z1)], (1, 0, 0))
    quad(part, [(x0, y0, z0), (a, y0, z0), (b, y0, z1), (x0, y0, z1)], (0, -1, 0))
    quad(part, [(x0, y1, z0), (x0, y1, z1), (b, y1, z1), (a, y1, z0)], (0, 1, 0))
    quad(part, [(x0, y0, z1), (b, y0, z1), (b, y1, z1), (x0, y1, z1)], (0, 0, 1))
    quad(part, [(x0, y0, z0), (x0, y1, z0), (a, y1, z0), (a, y0, z0)], (0, 0, -1))


hips = K.part('hips', None, (0, 0, .44), uv='tube', color=BAND)
hips.tube([((0, .004, .365), .116, .076), ((0, 0, .435), .13, .082), ((0, -.003, .55), .122, .078)],
          n=8, sq=.86, caps=(False, False))

torso = K.part('torso', 'hips', (0, 0, .55), uv='frontback', color=TEE)
torso.tube([((0, .002, .37), .05, .034), ((0, -.002, .5), .1, .062), ((0, -.004, .515), .134, .083),
            ((0, -.004, .54), .134, .083), ((0, -.006, .6), .13, .08), ((0, -.002, .655), .142, .078),
            ((0, .004, .692), .124, .068), ((0, .008, .714), .054, .042)], n=8, sq=.9, caps=(False, False))

neck = K.part('neck', 'torso', (0, .005, .7), uv='tube', color=SKIN)
neck.tube([((0, .008, .69), .034, .033), ((0, 0, .765), .033, .033)], n=6, caps=(False, False))

K.head('neck', (0, -.045, CHIN), .24, width=.24 * .8, style='real', color=SKIN)
K.hair(front=.70, side=.45, back=.18, fringe=.12, side_len=.06, back_len=.08, thick=.16, lift=.08, clump=2, jitter=.5,
       sweep=0, crop=1, seed=3, color=HAIR)

HX, KX, AX = .064, .08, .104
TOP, KNEE = .4, .235
th = K.part('thigh_L', 'hips', (HX, 0, TOP - .01), uv='tube', color=TROUS)
th.tube([((HX, .002, TOP + .03), .068, .074), ((HX + .004, 0, TOP - .02), .072, .076),
         ((HX + .009, -.004, .32), .074, .074), ((KX, -.008, KNEE + .01), .066, .07)], n=8, sq=.8, caps=(False, False))
pocket(th, HX + .009, .074, .262, .345, -.03, .03, .024)

sh = K.part('shin_L', 'thigh_L', (KX, -.008, KNEE), uv='tube', color=TROUS)
sh.tube([((KX, -.008, KNEE + .025), .066, .07), ((KX + (AX - KX) * .5, -.002, .16), .07, .072),
         ((AX, .004, .082), .08, .08)], n=8, sq=.8, caps=(False, False))

FW, FH = .07, .05
ft = K.part('foot_L', 'shin_L', (AX, .006, .1), uv='side', color=SHOE)
ft.tube([((AX, .07, FH), FW * .9, FH), ((AX + .003, -.035, FH * 1.02), FW, FH * 1.02),
         ((AX + .006, -.125, FH * .66), FW * .9, FH * .66)], n=8, sq=.75, up=(0, 0, 1))

SH, EL, WR = Vector((.118, .012, .662)), Vector((.15, .016, .546)), Vector((.17, .006, .455))
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=SKIN)
p0, p1 = SH + Vector((-.026, 0, -.008)), SH + Vector((.01, 0, -.04))
ua.tube([(tuple(p0), .016, .02), (tuple(p1), .029, .032), (tuple(EL), .029, .031)], n=6, caps=(False, True))
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=SKIN)
fa.tube([(tuple(EL + Vector((0, 0, .012))), .029, .03), (tuple(WR), .029, .029)], n=6, caps=(False, True))
hd = K.part('hand_L', 'forearm_L', tuple(WR), uv='side', color=SKIN, density=1.3)
W = WR
hd.tube([((W.x, W.y, W.z + .008), .024, .026), ((W.x + .003, W.y - .002, W.z - .025), .03, .037),
         ((W.x + .004, W.y - .004, W.z - .062), .028, .035), ((W.x + .004, W.y - .005, W.z - .082), .018, .025)],
        n=6, sq=.85, caps=(False, True))
hd.tube([((W.x - .02, W.y - .024, W.z - .018), .011, .011), ((W.x - .03, W.y - .034, W.z - .048), .008, .008)],
        n=4, caps=(False, True))

d = (EL - p1).normalized()
sl = K.part('sleeve_L', 'uparm_L', tuple(SH), uv='tube', color=SLEEVE)
sl.tube([(tuple(Vector((p1.x - .016, SH.y, SH.z - .006))), .044, .046), (tuple(p1), .048, .05),
         (tuple(p1 + d * .06), .05, .051), (tuple(p1 + d * .072), .052, .053)], n=6, caps=(False, False))

mirror_limbs(K)
K.mirror('sleeve_L', 'sleeve_R')

K.pose_part('uparm_L', y=-6).pose_part('forearm_L', x=-6)
K.pose_part('uparm_R', y=6).pose_part('forearm_R', x=-6)
K.face_yaw = 0
K.finish(render=not os.environ.get('S_NORENDER'))
