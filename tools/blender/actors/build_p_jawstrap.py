import sys, os, math
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, finish, plate
from ps1kit import Kit
from mathutils import Vector

NAME = 'p_jawstrap'
SKIN, HAIR, BEARD, TOP = '#9a6444', '#2a1a12', '#24160e', '#2a2a2e'
Z0, Y0, F = 1.535, .02, -.122
PIVOT = (0, Y0, Z0 + .019)

SKULL = [
    (.0, [(0, .008), (.02, .009), (.032, .022), (.036, .05), (.03, .085), (.018, .1), (0, .104)]),
    (.028, [(0, .0), (.04, .002), (.066, .028), (.074, .08), (.07, .15), (.045, .18), (0, .19)]),
    (.06, [(0, -.004), (.06, -.001), (.098, .03), (.109, .1), (.106, .19), (.072, .235), (0, .245)]),
    (.1, [(0, -.006), (.075, -.003), (.118, .03), (.125, .112), (.121, .21), (.086, .258), (0, .268)]),
    (.15, [(0, -.006), (.075, -.004), (.118, .03), (.125, .115), (.123, .215), (.089, .262), (0, .273)]),
    (.2, [(0, .0), (.072, .002), (.114, .035), (.121, .116), (.119, .21), (.086, .256), (0, .266)]),
    (.24, [(0, .026), (.06, .029), (.095, .055), (.104, .12), (.1, .2), (.07, .235), (0, .244)]),
    (.263, [(0, .072), (.035, .074), (.055, .092), (.06, .13), (.057, .18), (.04, .2), (0, .206)]),
]
DC = .13


def _row(h):
    h = min(max(h, SKULL[0][0]), SKULL[-1][0])
    for (h0, r0), (h1, r1) in zip(SKULL, SKULL[1:]):
        if h0 <= h <= h1:
            k = (h - h0) / (h1 - h0)
            return [(a[0] + (b[0] - a[0]) * k, a[1] + (b[1] - a[1]) * k) for a, b in zip(r0, r1)]
    return SKULL[-1][1]


def skull(slot, h, off=0.0, down=0.0):
    r = _row(h)
    s = min(abs(slot), 6.0)
    i = min(int(s), 5)
    k = s - i
    x = r[i][0] + (r[i + 1][0] - r[i][0]) * k
    d = r[i][1] + (r[i + 1][1] - r[i][1]) * k
    n = Vector((x, d - DC))
    n = n.normalized() if n.length > 1e-6 else Vector((0, -1))
    return Vector((x + n.x * off if slot >= 0 else -(x + n.x * off), Y0 + F + d + n.y * off, Z0 + h - down))


SLOTS = [0, 1, 2, 3, 4, 5, 6, -5, -4, -3, -2, -1]


def build_head(K):
    hp = K.part('head', 'neck', PIVOT, uv='face', color=SKIN, density=2.9)
    hp.loft([[skull(s, h) for s in SLOTS] for h, _ in reversed(SKULL)], caps=(True, True))
    fy = lambda h: skull(.45, h).y
    K.marks = dict(eye_L=(.054, fy(.112), Z0 + .112), eye_R=(-.054, fy(.112), Z0 + .112),
                   brow=(0, fy(.158), Z0 + .158), nose=(0, skull(0, .066).y - .002, Z0 + .066),
                   mouth=(0, skull(0, .044).y - .002, Z0 + .044), ear_L=(.125, Y0 + F + .12, Z0 + .09),
                   ear_R=(-.125, Y0 + F + .12, Z0 + .09), crown=(0, Y0 + F + .14, Z0 + .263),
                   forehead=(0, skull(0, .2).y, Z0 + .2))
    K._eye = (.06, .052); K._mouthsz = (.036, .014); K.face_style = 'anime'; K._woman = False
    mp = K.part('mouth', 'head', K.marks['mouth'], (72, 12), 'front', SKIN)
    mp.frames = ['closed', 'half', 'open']; mp._texmouth = True
    return hp


EAR = [(-.003, .052), (-.004, .124), (.022, .138), (.046, .13), (.056, .096), (.044, .062), (.018, .046)]


def build_ears(K):
    ea = K.part('ears', 'head', K.marks['ear_L'], uv='side', color=SKIN, density=1.6)
    root = skull(3.1, .09) - Vector((.008, 0, 0))
    u = Vector((1.25, 1, 0)).normalized()
    n = Vector((u.y, -u.x, 0))
    sheet = lambda t: [Vector((root.x, root.y, Z0)) + u * s + Vector((0, 0, h)) + n * t for s, h in EAR]
    ea.loft([sheet(.008), sheet(-.004)], caps=(True, True))
    ea.mirror_x()
    return ea


STRAP_TOP = [(2.82, .135), (2.74, .1), (2.6, .066), (2.32, .038), (1.75, .022), (1.05, .016), (.45, .018)]
STRAP_LOW = [(3.3, .135), (3.3, .1), (3.25, .06), (3.15, .03), (3.0, .008), (2.0, .0), (.45, .0)]
GOAT_TOP = [(-.42, .034), (-.2, .036), (0, .036), (.2, .036), (.42, .034)]
GOAT_MID = [(-.48, .012), (-.24, .01), (0, .008), (.24, .01), (.48, .012)]
GOAT_LOW = [(-.5, .0), (-.25, .0), (0, .0), (.25, .0), (.5, .0)]
TASH_TOP = [(-.38, .062), (0, .064), (.38, .062)]
TASH_LOW = [(-.44, .055), (0, .058), (.44, .055)]


def build_beard(K):
    bd = K.part('beard', 'head', (0, Y0 + F, Z0 + .03), uv='front', color=BEARD, density=1.4)
    for sg in (1, -1):
        plate(bd, [[skull(sg * s, h, .006) for s, h in STRAP_TOP], [skull(sg * s, h, .007, .003 if h < .01 else 0) for s, h in STRAP_LOW]], t=.0014)
    plate(bd, [[skull(s, h, .007) for s, h in GOAT_TOP], [skull(s, h, .009) for s, h in GOAT_MID],
               [skull(s, h, .009, .006) for s, h in GOAT_LOW]], t=.0014)
    plate(bd, [[skull(s, h, .005) for s, h in TASH_TOP], [skull(s, h, .006) for s, h in TASH_LOW]], t=.0012)
    return bd


HAIR_HALF = [0, .5, 1, 1.5, 2, 2.5, 3, 4, 5, 6]
HAIR_SLOTS = HAIR_HALF + [-s for s in reversed(HAIR_HALF[1:-1])]
LINE = {0: .21, .5: .21, 1: .21, 1.5: .2, 2: .16, 2.5: .12, 3: .14, 4: .12, 5: .08, 6: .07}


def build_hair(K):
    hr = K.part('hair', 'head', (0, Y0 + F + DC, Z0 + .26), uv='tube', color=HAIR, density=1.1)
    c = Vector((0, Y0 + F + DC, 0))
    base = [skull(s, .2, .016) for s in HAIR_SLOTS]
    sc = lambda k, h: [Vector((c.x + (p.x - c.x) * k, c.y + (p.y - c.y) * k, Z0 + h)) for p in base]
    rings = [sc(.5, .285), sc(.86, .272), sc(1.0, .24)]
    rings.append([skull(s, (.22 + LINE[abs(s)]) / 2, .014) for s in HAIR_SLOTS])
    rings.append([skull(s, LINE[abs(s)] + .006, .012) for s in HAIR_SLOTS])
    rings.append([skull(s, LINE[abs(s)] - .002, -.006) for s in HAIR_SLOTS])
    hr.loft(rings, caps=(True, False))
    return hr


K = Kit(NAME, out(NAME), tex=(256, 128), tri_budget=(700, 1000))
body(K, skin=SKIN, top=TOP)
build_head(K)
build_ears(K)
build_beard(K)
build_hair(K)
finish(K)
