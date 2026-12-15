import sys, os
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, finish, plate
from ps1kit import Kit
from mathutils import Vector

SKIN, HAIR, BEARD, TOP = '#8a5a3a', '#2a1a10', '#1c120c', '#2a2a2e'
Z0, Y0, F, DC = 1.535, .02, -.125, .135
PIVOT = (0, Y0, Z0 + .019)

SKULL = [
    (.0, [(0, .004), (.058, .004), (.074, .045), (.08, .10), (.065, .15), (.035, .17), (0, .175)]),
    (.062, [(0, -.012), (.122, 0), (.132, .05), (.138, .12), (.12, .19), (.075, .235), (0, .245)]),
    (.15, [(0, -.012), (.123, 0), (.137, .05), (.143, .13), (.133, .21), (.088, .262), (0, .275)]),
    (.235, [(0, -.008), (.122, .002), (.137, .05), (.142, .13), (.132, .21), (.088, .262), (0, .275)]),
    (.29, [(0, .02), (.1, .03), (.12, .065), (.126, .13), (.115, .2), (.075, .24), (0, .25)]),
    (.318, [(0, .06), (.055, .065), (.07, .09), (.075, .13), (.068, .18), (.045, .2), (0, .205)]),
]


def _row(h):
    h = min(max(h, SKULL[0][0]), SKULL[-1][0])
    for (h0, r0), (h1, r1) in zip(SKULL, SKULL[1:]):
        if h0 <= h <= h1:
            k = (h - h0) / (h1 - h0)
            return [(a[0] + (b[0] - a[0]) * k, a[1] + (b[1] - a[1]) * k) for a, b in zip(r0, r1)]
    return SKULL[-1][1]


def skull(slot, h, off=0.0):
    r = _row(h)
    s = min(abs(slot), 6.0)
    i = min(int(s), 5)
    k = s - i
    x = r[i][0] + (r[i + 1][0] - r[i][0]) * k
    d = r[i][1] + (r[i + 1][1] - r[i][1]) * k
    n = Vector((x, d - DC))
    n = n.normalized() if n.length > 1e-6 else Vector((0, -1))
    x, d = x + n.x * off, d + n.y * off
    return Vector((x if slot >= 0 else -x, Y0 + F + d, Z0 + h))


def ring(slots, h, off=0.0):
    return [skull(s, h, off(s) if callable(off) else off) for s in slots]


HEAD_SLOTS = [0, 1, 2, 3, 4, 5, 6, -5, -4, -3, -2, -1]


def build_head(K, skin=SKIN):
    hp = K.part('head', 'neck', PIVOT, uv='face', color=skin, density=2.7)
    hp.loft([ring(HEAD_SLOTS, h) for h, _ in reversed(SKULL)], caps=(True, True))
    fy = lambda h: skull(.42, h).y
    K.marks = dict(eye_L=(.051, fy(.101), Z0 + .101), eye_R=(-.051, fy(.101), Z0 + .101),
                   brow=(0, fy(.145), Z0 + .145), nose=(0, skull(0, .058).y - .002, Z0 + .058),
                   mouth=(0, skull(0, .039).y - .002, Z0 + .039), ear_L=(.13, Y0 + F + .12, Z0 + .09),
                   ear_R=(-.13, Y0 + F + .12, Z0 + .09), crown=(0, Y0 + F + .13, Z0 + .318),
                   forehead=(0, skull(0, .2).y, Z0 + .2))
    K._eye = (.056, .05); K._mouthsz = (.042, .016); K.face_style = 'anime'; K._woman = False
    mp = K.part('mouth', 'head', K.marks['mouth'], (72, 12), 'front', skin)
    mp.frames = ['closed', 'half', 'open']; mp._texmouth = True
    return hp


def build_ears(K, skin=SKIN):
    ea = K.part('ears', 'head', (.13, Y0 + F + .12, Z0 + .09), uv='tube', color=skin, density=1.6)
    root = skull(2.8, .09) - Vector((.006, 0, 0))
    u = Vector((.85, 1, 0)).normalized()
    n = Vector((u.y, -u.x, 0))
    outline = [(-.004, .044), (-.006, .13), (.03, .15), (.064, .138), (.076, .096), (.058, .054), (.022, .034)]
    sheet = lambda t: [Vector((root.x, root.y, Z0)) + u * s + Vector((0, 0, h)) + n * t for s, h in outline]
    ea.loft([sheet(.008), sheet(-.004)], caps=(True, True))
    ea.mirror_x()
    return ea


STRAP_TOP = [(2.3, .15), (2.2, .09), (1.06, .078), (.9, .05), (.5, .03), (0, .026)]
STRAP_LOW = [(2.75, .15), (2.7, .07), (2.4, .04), (1.4, .012), (.8, 0), (0, 0)]
GOAT_TOP = [(-.18, .027), (0, .028), (.18, .027)]
GOAT_LOW = [(-.16, .004), (0, .002), (.16, .004)]


def build_beard(K, colour=BEARD):
    bd = K.part('beard', 'head', (0, Y0 + F, Z0 + .03), uv='front', color=colour, density=.7)
    for sg in (1, -1):
        plate(bd, [[skull(sg * s, h, .0045) for s, h in STRAP_TOP], [skull(sg * s, h, .0045) for s, h in STRAP_LOW]], t=.0012)
    plate(bd, [[skull(s, h, .0055) for s, h in GOAT_TOP], [skull(s, h, .0055) for s, h in GOAT_LOW]], t=.0012)
    return bd


HAIR_HALF = [0, .5, 1, 1.35, 2, 3, 4, 5, 6]
HAIR_SLOTS = HAIR_HALF + [-s for s in reversed(HAIR_HALF[1:-1])]
LINE = {0: .222, .5: .222, 1: .222, 1.35: .15, 2: .142, 3: .138, 4: .11, 5: .085, 6: .075}
EDGE = {0: .016, .5: .017, 1: .024, 1.35: .034, 2: .04, 3: .042, 4: .038, 5: .03, 6: .028}


def build_hair(K, colour=HAIR):
    hr = K.part('hair', 'head', (0, Y0 + F + DC, Z0 + .26), uv='tube', color=colour, density=1.1)
    c = Vector((0, Y0 + F + DC, 0))
    line = lambda s: LINE[abs(s)]
    edge = lambda s: EDGE[abs(s)]
    base = [skull(s, .235, edge(s)) for s in HAIR_SLOTS]

    def scaled(k, h):
        return [Vector((c.x + (p.x - c.x) * k, c.y + (p.y - c.y) * k, Z0 + h)) for p in base]
    rings = [scaled(.42, .349), scaled(.64, .337), scaled(.92, .292), scaled(1.0, .25)]
    rings.append([skull(s, (.25 + line(s)) / 2 if line(s) < .2 else .24, edge(s)) for s in HAIR_SLOTS])
    rings.append([skull(s, line(s) + .006, edge(s)) for s in HAIR_SLOTS])
    rings.append([skull(s, line(s) - .002, -.006) for s in HAIR_SLOTS])
    hr.loft(rings, caps=(True, False))
    return hr


def make(name, beard=True):
    K = Kit(name, out(name), tex=(256, 128), tri_budget=(700, 1000))
    body(K, skin=SKIN, top=TOP)
    build_head(K)
    build_ears(K)
    if beard: build_beard(K)
    build_hair(K)
    finish(K)
    return K
