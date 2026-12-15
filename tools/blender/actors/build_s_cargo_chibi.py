import sys, os, math
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector

K = Kit('s_cargo_chibi', out('s_cargo_chibi'), tex=(256, 128), tri_budget=(600, 1000))
SKIN, HAIR, TEE, SLEEVE = '#5e412b', '#25170c', '#100f10', '#251f1e'
TROUS, BAND, POCKET = '#67625f', '#7a7672', '#615c58'
SHOE, SOLE, TRIM = '#1e1a1a', '#939089', '#8f4710'
CHIN = (0, -.03, .775)

hips = K.part('hips', None, (0, 0, .45), uv='tube', color=TROUS, island=(24, 10))
hips.tube([((0, .002, .53), .1, .062), ((0, 0, .44), .116, .07), ((0, .004, .4), .09, .06)],
          n=8, sq=.85, caps=(False, False))

band = K.part('shirt_hem', 'hips', (0, 0, .5), uv='tube', color=BAND)
band.tube([((0, -.002, .556), .106, .062), ((0, -.002, .536), .116, .07), ((0, -.004, .446), .121, .075),
           ((0, -.002, .438), .112, .068)], n=8, sq=.86, caps=(False, False))

torso = K.part('torso', 'hips', (0, 0, .55), uv='frontback', color=TEE)
torso.tube([((0, -.004, .53), .126, .078), ((0, -.004, .565), .123, .073), ((0, -.006, .625), .128, .072),
            ((0, -.006, .67), .134, .073), ((0, .004, .705), .14, .068), ((0, .01, .736), .058, .048)],
           n=8, sq=.88, caps=(False, False))

neck = K.part('neck', 'torso', (0, .008, .735), uv='tube', color=SKIN)
neck.tube([((0, .01, .72), .038, .036), ((0, .002, .79), .036, .034)], n=6, caps=(False, False))

K.head('neck', CHIN, .24, width=.24 * .8, style='real', jaw=1.1, color=SKIN)
K.hair(front=.74, side=.5, back=.2, fringe=.12, side_len=.04, back_len=.06, thick=.14, lift=.07, clump=2, jitter=.5,
       crop=1, seed=3, color=HAIR)

HX, KX, BX = .062, .088, .118
TOP, KNEE = .44, .27
th = K.part('thigh_L', 'hips', (HX, 0, TOP - .01), uv='tube', color=TROUS)
th.tube([((HX, 0, TOP), .056, .066), ((HX + .012, -.006, .37), .058, .07), ((KX, -.008, KNEE), .06, .072)],
        n=8, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (KX, -.008, KNEE), uv='tube', color=TROUS)
sh.tube([((KX, -.008, KNEE + .012), .059, .071),
         ((.108, -.002, .175), .074, .082, [1.07, .95, 1.05, .93, 1.08, .95, 1.04, .96]),
         ((.116, .003, .13), .079, .087, [.96, 1.06, .95, 1.07, .96, 1.05, .97, 1.06]),
         ((BX, .004, .096), .068, .078)], n=8, caps=(False, False))

ft = K.part('foot_L', 'shin_L', (BX, .004, .1), uv='side', color=SHOE)
ft.tube([((BX, .058, .078), .055, .036), ((BX + .002, .015, .08), .066, .04), ((BX + .004, -.06, .063), .067, .023),
         ((BX + .003, -.108, .052), .05, .012)], n=6, sq=.72, up=(0, 0, 1))

SOLE_OUT = [(.075, .044), (.05, .062), (-.02, .072), (-.09, .066), (-.128, .036)]


def sole_ring(z, grow):
    side = [Vector((BX + .004 + w * grow, y, z)) for y, w in SOLE_OUT]
    other = [Vector((BX + .004 - w * grow, y, z)) for y, w in reversed(SOLE_OUT)]
    return side + other


so = K.part('shoe_sole_L', 'foot_L', (BX, -.03, .02), uv='side', color=SOLE, island=(26, 10))
so.loft([sole_ring(.0, .96), sole_ring(.044, 1.0)], caps=(True, True))

tr = K.part('shoe_trim_L', 'foot_L', (BX, -.03, .1), uv='top', color=TRIM, island=(14, 14))
LACE = [(.025, .121), (-.02, .104), (-.065, .084)]


def lace_ring(lift):
    left = [Vector((BX + .004 + .034, y, z + lift - .006)) for y, z in LACE]
    right = [Vector((BX + .004 - .034, y, z + lift - .006)) for y, z in reversed(LACE)]
    return left + right


tr.loft([lace_ring(.0), lace_ring(.009)], caps=(True, True))
tr.loft([[Vector((BX + .004 + dx, .078 + dy, z)) for dx, dy in ((.026, -.012), (.01, .0), (-.01, .0), (-.026, -.012))]
         for z in (.046, .108)], caps=(False, False))


ANG = .6
NRM, TAN = Vector((math.cos(ANG), -math.sin(ANG), 0)), Vector((-math.sin(ANG), -math.cos(ANG), 0))


def thigh_surface(z):
    k = (TOP - z) / (TOP - KNEE)
    cx, cy = HX + .012 + (KX - HX - .012) * k, -.006 - .002 * k
    return Vector((cx + .056 * math.cos(ANG), cy - .068 * math.sin(ANG), z))


def pocket_ring(out_, shrink, z0, z1, y0, y1, chamfer):
    c = chamfer
    pts = [(y0 + c, z0), (y1 - c, z0), (y1, z0 + c), (y1, z1), (y0, z1), (y0, z0 + c)]
    cy, cz = (y0 + y1) / 2, (z0 + z1) / 2
    return [thigh_surface(cz + (z - cz) * shrink) + NRM * out_ + TAN * (cy + (y - cy) * shrink) for y, z in pts]


pk = K.part('thigh_pocket_L', 'thigh_L', (.13, -.05, .34), uv='side', color=POCKET, island=(14, 16))
pk.loft([pocket_ring(-.008, 1.0, .29, .372, -.038, .038, .012), pocket_ring(.016, .93, .29, .372, -.038, .038, .012)],
        caps=(False, True))
pk.loft([pocket_ring(.01, 1.0, .344, .394, -.044, .044, .006), pocket_ring(.025, .96, .344, .394, -.044, .044, .006)],
        caps=(False, True))

SH, EL = Vector((.13, .006, .69)), Vector((.176, .012, .53))
arm(K, tuple(SH), tuple(EL), (.222, .002, .448), (.02, .024), (.027, .03), (.031, .032), (.032, .029), SKIN, SKIN, SKIN, hand=.76)
p1 = SH + Vector((.012, 0, -.036)); d = (EL - p1).normalized()
sl = K.part('sleeve_L', 'uparm_L', tuple(SH), uv='tube', color=SLEEVE)
sl.tube([(tuple(Vector((p1.x - .014, SH.y, SH.z - .006))), .044, .046), (tuple(p1), .048, .05),
         (tuple(p1 + d * .06), .05, .051), (tuple(p1 + d * .07), .052, .053)], n=6, caps=(False, False))

mirror_limbs(K)
for p in ('sleeve', 'shoe_sole', 'shoe_trim', 'thigh_pocket'):
    K.mirror(p + '_L', p + '_R')

relaxed_pose(K, head=(3, -3, -8), arm_out=12, elbow=(8, 12), knee=6)
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
