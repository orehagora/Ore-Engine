import sys, os, math
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, finish
from ps1kit import Kit
from mathutils import Vector

SKIN, HAIR, TOP = '#8a5a3a', '#2e1c12', '#2a2a2e'
Z0, Y0 = 1.535, .02
PIVOT = (0, Y0, 1.554)

HEAD = [
    (.272, .080, .050, -.070, .100, 0),
    (.258, .115, .075, -.100, .132, 0),
    (.228, .126, .085, -.112, .145, 0),
    (.190, .125, .090, -.116, .148, 0),
    (.150, .122, .092, -.118, .145, .003),
    (.105, .120, .092, -.118, .132, .005),
    (.074, .118, .088, -.116, .112, .016),
    (.052, .112, .080, -.113, .090, .003),
    (.022, .068, .050, -.108, .045, 0),
    (.000, .040, .034, -.100, .010, 0),
]


def half(W, fw, F, B, ridge):
    return [(0, F - ridge), (fw, F), (W, F * .45), (W, B * .25), (W * .9, B * .7), (W * .55, B * .97), (0, B)]


def ring_xy(W, fw, F, B, ridge):
    h = half(W, fw, F, B, ridge)
    return h + [(-x, y) for x, y in reversed(h[1:-1])]


def head_row(z):
    rows = sorted(HEAD)
    z = min(max(z, rows[0][0]), rows[-1][0])
    for a, b in zip(rows, rows[1:]):
        if a[0] <= z <= b[0]:
            k = (z - a[0]) / (b[0] - a[0]) if b[0] > a[0] else 0
            return tuple(a[i] + (b[i] - a[i]) * k for i in range(1, 6))
    return rows[-1][1:]


def head_pt(slot, z, off=0.0):
    W, fw, F, B, ridge = head_row(z)
    x, y = ring_xy(W, fw, F, B, 0)[slot]
    c = Vector((0, (F + B) / 2))
    p = Vector((x, y))
    d = p - c
    n = d.normalized() if d.length > 1e-6 else Vector((0, -1))
    p = p + n * off
    return Vector((p.x, Y0 + p.y, Z0 + z))


def front_y(z):
    r = head_row(z)
    return Y0 + r[2] - r[4]


def build_head(K):
    hp = K.part('head', 'neck', PIVOT, uv='face', color=SKIN, density=2.7)
    rings = [[Vector((x, Y0 + y, Z0 + z)) for x, y in ring_xy(W, fw, F, B, r)] for z, W, fw, F, B, r in HEAD]
    hp.loft(rings, caps=(True, True))
    zc = lambda h: Z0 + h
    K.marks = dict(eye_L=(.058, front_y(.094), zc(.094)), eye_R=(-.058, front_y(.094), zc(.094)),
                   brow=(0, front_y(.146), zc(.146)), nose=(0, front_y(.074) - .004, zc(.074)),
                   mouth=(0, front_y(.042) - .002, zc(.042)), ear_L=(.122, Y0, zc(.095)), ear_R=(-.122, Y0, zc(.095)),
                   crown=(0, Y0 + .02, zc(.272)), forehead=(0, front_y(.2), zc(.2)))
    K._eye = (.05, .045); K._mouthsz = (.055, .022); K.face_style = 'anime'; K._woman = False
    mp = K.part('mouth', 'head', K.marks['mouth'], (72, 12), 'front', SKIN)
    mp.frames = ['closed', 'half', 'open']; mp._texmouth = True
    build_ears(K)


def build_ears(K):
    ea = K.part('ears', 'head', (.12, Y0, Z0 + .095), uv='tube', color=SKIN, density=1.6)
    root = Vector((.11, Y0 + .006, Z0))
    u = Vector((.8, .6, 0)).normalized()
    n = Vector((u.y, -u.x, 0))
    outline = [(-.014, .05), (.024, .044), (.058, .066), (.068, .104), (.058, .14), (.022, .148), (-.014, .138)]
    def ring(t): return [root + u * s + Vector((0, 0, h)) + n * t for s, h in outline]
    ea.loft([ring(.007), ring(-.005)], caps=(True, True))
    ea.mirror_x()


HAIRLINE = ((0, .200), (38, .200), (55, .140), (120, .132), (150, .085), (180, .055))
SLOT_YAW = [0, 22, 58, 95, 128, 160, 180, 160, 128, 95, 58, 22]


def hairline(slot):
    d = SLOT_YAW[slot]
    for (d0, v0), (d1, v1) in zip(HAIRLINE, HAIRLINE[1:]):
        if d <= d1: return v0 + (v1 - v0) * (d - d0) / (d1 - d0)
    return HAIRLINE[-1][1]


def edge_off(slot):
    d = SLOT_YAW[slot]
    return .024 if d < 40 else .02 if d < 140 else .016


def build_hair(K, color=HAIR):
    hr = K.part('hair', 'head', (0, Y0, Z0 + .2), uv='tube', color=color, density=1.0)
    S = range(12)
    c = Vector((0, Y0 + .02, 0))
    r0 = [Vector((p.x * .55, c.y + (p.y - c.y) * .62, Z0 + .306)) for p in (head_pt(s, .258) for s in S)]
    r1 = [head_pt(s, .250, .02) for s in S]
    for p in r1: p.z = Z0 + .298
    r2 = [head_pt(s, .228, .031) for s in S]
    for p in r2: p.z = Z0 + .262
    r3 = [head_pt(s, .205, .03) for s in S]
    for p in r3: p.z = Z0 + .216
    r4 = [head_pt(s, (.205 + hairline(s)) / 2, .026) for s in S]
    for s, p in zip(S, r4): p.z = Z0 + max((.212 + hairline(s)) / 2, hairline(s) + .004)
    r5 = [head_pt(s, hairline(s), edge_off(s)) for s in S]
    r6 = [head_pt(s, hairline(s) + .012, -.006) for s in S]
    hr.loft([r0, r1, r2, r3, r4, r5, r6], caps=(True, False))
    return hr


def make(name):
    K = Kit(name, out(name), tex=(256, 128), tri_budget=(700, 1000))
    body(K, skin=SKIN, top=TOP)
    build_head(K)
    build_hair(K)
    finish(K)
    return K
