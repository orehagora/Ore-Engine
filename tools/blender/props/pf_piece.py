# Pickups and furniture: two generic sets matching library/refs/pickups_ref.png and furniture_ref.png (ASSET_ORDER.md
# table 1, rows 3 and 4). Built like kit_piece.py: one script, one model per run, through the shared RProp path
# (glb + sidecar + grey texture). Pickups (kind 'pickup', assets/pickups/pk_*) stay under 60 tris; furniture (kind
# 'prop', assets/props/fu_*) is 30-150 tris on a 64 px texture. Fronts face -Y.
#   blender -b --factory-startup --python pf_piece.py -- <pk_coin|...|fu_clock>
# Paint: every face takes a tone by the way it faces (tops light, fronts mid, sides dark), as the reference is shaded;
# wood grain follows each board's long side.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
NAME = sys.argv[sys.argv.index('--') + 1]
PICK = NAME.startswith('pk_')
P = RProp(NAME, 'pickup' if PICK else 'prop', tex=(64, 64), budget=(20, 59) if PICK else (30, 150))
TONE = dict(T=.45, F=-.12, S=-.7)   # tops, fronts, sides; the painter keeps 60% of an area's mean shift: +.27 / -.07 / -.42 (reference: 134 / 94 / 54)


import _rebuild_common as RC
LIGHT2 = Vector((-.5, -.55, .67)).normalized() if Kit else None


def _lit(p, pts, centre, steps=5, rect=FULL, top=None, jit=0):
    """lit() with the band spread over the facings a viewer sees (-.35 .. .85 to the light, not -1 .. 1), so the side
    away from the light goes dark and the lit side bright, as on the reference's chunky gems and orbs"""
    Pq = [Vector(q) for q in pts]; nrm = Vector()
    for a_, b_ in zip(Pq, Pq[1:] + Pq[:1]): nrm += Vector(((a_.y - b_.y) * (a_.z + b_.z), (a_.z - b_.z) * (a_.x + b_.x), (a_.x - b_.x) * (a_.y + b_.y)))
    if nrm.length < 1e-10: return
    nrm.normalize()
    if nrm.dot(sum(Pq, Vector()) / len(Pq) - Vector(centre)) < 0: nrm = -nrm
    k = int(min(max((nrm.dot(LIGHT2) + .35) / 1.2, 0), .999) * steps)
    if jit: m = sum(Pq, Vector()) / len(Pq); k += random.Random(round(m.x * 977 + m.y * 613 + m.z * 331, 3)).randint(-jit, jit)
    k = min(steps - 1, max(0, k))
    if p in SHINE and nrm.dot(LIGHT2) > SHINE[p][1]: flat(SHINE[p][0], Pq, FULL); return   # facets facing the light go pale: the glint
    flat(p, Pq, sub(rect, (k + .15) / steps, .06, (k + .85) / steps, .94))


SHINE = {}
RC.lit = lit = _lit   # lskin() looks lit() up in its own module
RAMP = (0, 0, 1, .3)   # the five tone bands sit in the island's lower part when a part also has a painted face above


def ramp(name, tint, island=(30, 10), face=None, shine=None, **kw):
    """a faceted part: lit() picks one of five tone bands for every polygon (chunky patches inside each band, like the
    reference's pixel shading). face=Sheet: the island's upper 70% is that painted face instead (lit() then takes RAMP)"""
    k = dict(base='facets', cells=3, contrast=.2, steps=5, lo=-.46, hi=.3); k.update(kw)
    p = P.part(name, 'ramp', tint, island=island, **k)
    if face: P.area(name, RAMP, 'ramp', **k); P.area(name, (0, .3, 1, 1), 'sheet', ops=face.ops, **face.kw)
    if shine: SHINE[p] = (P.part(name + '_shine', 'facets', shine[0], island=(10, 10), cells=2, contrast=.08), shine[1])   # (tint, facing): a separate pale part, as a tint can only darken
    return p


def toned(name, mat, tint, island, grain=False, **kw):
    """a part whose island holds columns T | F | S (top, front, side tones); grain=True adds a second row so boards
    can show grain along their length: row 'h' (grain left-right) and row 'v' (grain up-down). Returns rect(face, g)."""
    P.part(name, mat, tint, island=island, **kw)
    rows = ('h', 'v') if grain else ('h',)
    R = {}
    for j, g in enumerate(rows):
        for i, f in enumerate('TFS'):
            r = (i / 3, j / len(rows), (i + 1) / 3, (j + 1) / len(rows)); R[f, g] = r
            k = dict(kw)
            if mat == 'planks': k.update(dir=g, n=2 if f != 'T' else 3, nails=False)
            k['ops'] = k.get('ops', []) + [['r', 0, 0, 1, 1, TONE[f], 0]]
            P.area(name, r, mat, **k)
    return lambda f, g='h': R[f, g if grain else 'h']


def fbox(p, R, lo, hi, skip='d'):
    """a box with toned faces: top T, front/back F, left/right S; grain along each face's long side. skip letters:
    f r b l (walls), t (top), d (bottom, skipped by default)"""
    x0, y0, z0 = lo; x1, y1, z1 = hi; dx, dy, dz = x1 - x0, y1 - y0, z1 - z0
    g = lambda w, h: 'v' if h > w else 'h'
    walls = dict(f=([(x0, y0), (x1, y0)], 'F', dx), r=([(x1, y0), (x1, y1)], 'S', dy), b=([(x1, y1), (x0, y1)], 'F', dx), l=([(x0, y1), (x0, y0)], 'S', dy))
    for k, ((a, b), f, w) in walls.items():
        if k not in skip: quad(p, [(a[0], a[1], z0), (b[0], b[1], z0), (b[0], b[1], z1), (a[0], a[1], z1)], R(f, g(w, dz)))
    if 't' not in skip: quad(p, [(x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1)], R('T', g(dx, dy)))
    if 'd' not in skip: quad(p, [(x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0)], R('S', g(dx, dy)))


def band(p, A, B, centre):
    """triangles between two rings of different counts (a round bow round a smaller hole), paired by angle round
    their shared centre, every one painted by lit()"""
    cx = sum((q for q in A), Vector()) / len(A)
    ang = lambda q: math.atan2((q - cx).x, (q - cx).z) % (2 * math.pi)
    sa = sorted(range(len(A)), key=lambda i: ang(A[i])); sb = sorted(range(len(B)), key=lambda i: ang(B[i]))
    A2 = [A[i] for i in sa]; B2 = [B[i] for i in sb]; i = j = 0; n, m = len(A2), len(B2)
    ka = lambda i: ang(A2[i % n]) + 2 * math.pi * (i // n); kb = lambda j: ang(B2[j % m]) + 2 * math.pi * (j // m)
    while i < n or j < m:
        if j >= m or (i < n and ka(i + 1) <= kb(j + 1)): lit(p, [A2[i % n], A2[(i + 1) % n], B2[j % m]], centre); i += 1
        else: lit(p, [A2[i % n], B2[(j + 1) % m], B2[j % m]], centre); j += 1


def vring(c, rx, rz, n, y, phase=.5):
    """a ring standing in the XZ plane (facing -Y) at depth y round c=(x, z); corner 0 at the top"""
    return [Vector((c[0] + rx * math.sin(2 * math.pi * (k + phase) / n), y, c[1] + rz * math.cos(2 * math.pi * (k + phase) / n))) for k in range(n)]


def settle(rot=0.0):
    """turn every part about Y by rot degrees (a key held at a slant), then centre the footprint and stand it on z = 0"""
    a = math.radians(rot); ca, sa = math.cos(a), math.sin(a); ps = [p for p in P.K.parts.values() if p.verts]
    for p in ps: p.verts = [Vector((v.x * ca - v.z * sa, v.y, v.x * sa + v.z * ca)) for v in p.verts]
    vs = [v for p in ps for v in p.verts]
    d = Vector(((min(v.x for v in vs) + max(v.x for v in vs)) / 2, (min(v.y for v in vs) + max(v.y for v in vs)) / 2, min(v.z for v in vs)))
    for p in ps: p.verts = [v - d for v in p.verts]; p._key = {}


def disc_coin(p, n, r, t, fr, fz=None, sink=.03, c=(0, .32)):
    """a thick coin-like disc facing -Y: lit side band, a rim sloping in to a sunk field (fr = field radius share,
    fz = field height share for an oval). Front, rim and back show the part's painted face (proj over the disc)."""
    F = vring(c, r, r, n, -t / 2); B = vring(c, r, r, n, t / 2); I = vring(c, r * fr, r * (fz or fr), n, -t / 2 + sink)
    lskin(p, [F, B], (c[0], 0, c[1]), rect=RAMP); bd = (c[0] - r, c[1] - r, c[0] + r, c[1] + r); FACE = (0, .3, 1, 1)
    proj(p, B, FACE, bd); proj(p, I, FACE, bd)
    for i in range(n): proj(p, [F[i], F[(i + 1) % n], I[(i + 1) % n], I[i]], FACE, bd)
    return I


SOLID, OFF = True, False
if NAME == 'pk_coin':   # thick eight-sided gold coin on edge, a bevelled rim and a sunk upright oval field
    # face shaded like the reference: rim lighter top-left and darker bottom-right, a dark ring round the oval field,
    # the field lit top-left; side band lit facet by facet
    cf = Sheet(grad=.2, noise=.05).ell(0, 0, 1, 1, -.3).ell(-.04, .04, .94, 1.0, .14)
    cf.ell(.13, .07, .87, .93, -.46).ell(.19, .13, .81, .87, -.16).ell(.17, .17, .77, .89, .02).ell(.24, .5, .52, .82, .14)
    p = ramp('coin', '#e2a818', island=(40, 56), face=cf); disc_coin(p, 8, .3, .13, .66, .78)
    what, tags = 'thick gold coin standing on edge, eight-sided with a bevelled rim round a sunk oval field', ['coin', 'gold', 'money', 'treasure']
elif NAME == 'pk_gem':   # wide red cut gem, point down: wide flat table, short crown, deep pavilion about twice the crown
    p = ramp('gem', '#c0142a', cells=4, contrast=.25)
    G = hring((0, 0, .4), .32, .32, 8); C = hring((0, 0, .48), .25, .25, 8); T = hring((0, 0, .52), .17, .17, 8)
    lskin(p, [[Vector((0, 0, 0))], G, C, T], (0, 0, .34), jit=1); lit(p, T, (0, 0, .34))
    what, tags = 'faceted red gem, wide brilliant cut with the point down: flat table, short faceted crown, deep pointed pavilion', ['gem', 'jewel', 'ruby', 'crystal', 'treasure']
elif NAME == 'pk_key':   # brass key at a slant: a thick eight-sided ring bow, a thick square shank, two square teeth
    p = ramp('key', '#a8781c'); y0, y1 = -.05, .05; Z = .66
    O0, O1 = vring((0, Z), .19, .19, 8, y0), vring((0, Z), .19, .19, 8, y1)
    I0, I1 = vring((0, Z), .07, .07, 4, y0), vring((0, Z), .07, .07, 4, y1)   # hole about a third of the bow
    lskin(p, [O0, O1], (0, 0, Z)); band(p, O0, I0, (0, .2, Z)); band(p, O1, I1, (0, -.2, Z))
    a, b = .06, Z - .16   # shank: front, back and left; the right side is covered by the teeth
    sh = [(-a, y0), (a, y0), (a, y1), (-a, y1)]
    for i, j in ((0, 1), (2, 3), (3, 0)): lit(p, [(sh[i][0], sh[i][1], 0), (sh[j][0], sh[j][1], 0), (sh[j][0], sh[j][1], b), (sh[i][0], sh[i][1], b)], (0, 0, .25))
    for z0, z1, L in ((.0, .11, .13), (.17, .28, .11)):   # square teeth: front, back, outer end
        x0, x1 = a, a + L
        for q in ([(x0, y0, z0), (x1, y0, z0), (x1, y0, z1), (x0, y0, z1)], [(x0, y1, z0), (x1, y1, z0), (x1, y1, z1), (x0, y1, z1)], [(x1, y0, z0), (x1, y1, z0), (x1, y1, z1), (x1, y0, z1)]):
            lit(p, q, (a, 0, (z0 + z1) / 2))
    settle(-42)
    what, tags = 'brass key held at a slant, a thick round eight-sided ring bow, square shank, two square teeth at the tip', ['key', 'brass', 'unlock', 'door key']
elif NAME == 'pk_star':   # fat yellow five-pointed star: inner radius half the outer, thick edge, a raised ridge on every arm
    p = ramp('star', '#e6ae1c'); c = Vector((0, 0, .34)); rimF, rimB = [], []
    for k in range(10):
        a = math.pi / 2 + math.pi * k / 5; r = .34 if k % 2 == 0 else .17
        rimF.append(c + Vector((math.cos(a) * r, -.06, math.sin(a) * r))); rimB.append(c + Vector((math.cos(a) * r, .06, math.sin(a) * r)))
    lskin(p, [rimF, rimB], c)
    for rim, tip in ((rimF, c + Vector((0, -.17, 0))), (rimB, c + Vector((0, .17, 0)))):
        for k in range(10): lit(p, [rim[k], rim[(k + 1) % 10], tip], c)
    what, tags = 'fat yellow five-pointed star standing upright, thick edges rising to a raised ridge on every arm, both faces', ['star', 'gold', 'power', 'bonus']
elif NAME == 'pk_orb':   # glowing deep blue faceted ball, small facets painted into the texture, a cyan-white glint top-left
    p = ramp('glow_orb', '#2a66ec', shine=('#b4f4ff', .87), cells=6, contrast=.32)
    rings = [[Vector((0, 0, 0))]] + [hring((0, 0, .27 - .27 * math.cos(math.radians(a))), .27 * math.sin(math.radians(a)), .27 * math.sin(math.radians(a)), 8, .5 + (i % 2) * .5) for i, a in enumerate((45, 90, 135))] + [[Vector((0, 0, .54))]]
    lskin(p, rings, (0, 0, .27), jit=1)
    what, tags = 'glowing deep blue orb, a faceted ball with a bright glint', ['orb', 'magic', 'mana', 'energy', 'glow', 'power']
elif NAME == 'pk_potion':   # round red potion: wide round seven-sided body, short grey glass neck, a brown cork wider than the neck
    body = ramp('liquid', '#b8142a', island=(30, 12), shine=('#e88890', .95)); glass = ramp('glass', '#a6b2b6', island=(16, 8)); cork = ramp('cork', '#8a531e', island=(20, 8))
    lskin(body, [hring((0, 0, z), r, r, 7, 0) for z, r in ((0, .19), (.16, .32), (.37, .29), (.5, .1))], (0, 0, .22))
    lskin(glass, [hring((0, 0, .49), .075, .075, 3, 0), hring((0, 0, .57), .075, .075, 3, 0)], (0, 0, .47))
    lskin(cork, [hring((0, 0, .56), .11, .11, 4), hring((0, 0, .68), .13, .13, 4)], (0, 0, .5), cap1=True)
    what, tags = 'round red potion bottle, a wide round belly full of red liquid, short grey glass neck and a brown cork', ['potion', 'health', 'bottle', 'flask', 'heal']
elif NAME == 'pk_token':   # round silver token on edge: ten-sided, bevelled rim round a sunk field with a recessed cross
    fs = Sheet(grad=.3, noise=.07).ell(.08, .08, .92, .92, -.3).ell(.12, .12, .88, .88, -.1)
    fs.rect(.37, .17, .63, .83, -.42).rect(.17, .37, .83, .63, -.42).rect(.4, .2, .6, .8, -.3).rect(.2, .4, .8, .6, -.3)
    p = ramp('token', '#9a9ab0', island=(40, 56), face=fs); disc_coin(p, 10, .3, .09, .8)
    what, tags = 'round silver token standing on edge, a bevelled rim round a sunk field with a recessed cross', ['token', 'silver', 'coin', 'medal', 'arcade']
elif NAME == 'pk_badge':   # blue shield badge facing the viewer: silver bevelled rim, blue field with a centre crease, two blues
    rim = ramp('rim', '#8e8ca4'); fld = ramp('face', '#2c3e9c')
    O = [(-.29, .64), (.29, .64), (.29, .4), (.2, .15), (0, 0), (-.2, .15), (-.29, .4)]
    I = [(x * .76, .06 + z * .86) for x, z in O]
    Of = [Vector((x, -.03, z)) for x, z in O]; Ob = [Vector((x, .04, z)) for x, z in O]; If = [Vector((x, -.045, z)) for x, z in I]
    cc = (0, .2, .34); lskin(rim, [Of, Ob], (0, 0, .34)); lit(rim, Ob, (0, 0, .34)); lskin(rim, [Of, If], cc)
    top, bot = Vector((0, -.075, .6)), If[4] + Vector((0, -.03, 0))   # a shallow crease: the halves face a little left and right
    lit(fld, [If[6], If[0], top, bot, If[5]], (-.3, .3, .3)); lit(fld, [top, If[1], If[2], If[3], bot], (.3, .3, .3))
    what, tags = 'blue shield-shaped badge, silver bevelled rim round a blue field bowed along a centre crease', ['badge', 'shield', 'armour', 'defence', 'emblem']

elif NAME == 'fu_bed':   # single bed: posts, arched headboard, low footboard, side rails, white sheet and pillow, red blanket
    W = toned('wood', 'planks', '#5e4430', (36, 24), grain=True); w = P.K.parts['wood']
    Sh = toned('sheet', 'plain', '#a8a8aa', (18, 8)); s = P.K.parts['sheet']
    B = toned('blanket', 'sheet', '#962a2e', (24, 10), noise=.12, ops=[['l', 0, .78, 1, .78, -.14, 1]]); b = P.K.parts['blanket']
    for x in (-.5, .44):
        fbox(w, W, (x, .94, 0), (x + .06, 1.0, 1.0)); fbox(w, W, (x, -1.0, 0), (x + .06, -.94, .58))
        fbox(w, W, (x, -.94, .16), (x + .06, .94, .33), skip='dfb')
    hb = [(-.44, .38), (.44, .38), (.44, .82), (.22, .88), (0, .9), (-.22, .88), (-.44, .82)]
    A = [Vector((x, .955, z)) for x, z in hb]; Bk = [Vector((x, .985, z)) for x, z in hb]
    flat(w, A, W('F', 'h')); flat(w, Bk, W('F', 'h')); skin(w, [A[2:] + A[:2], Bk[2:] + Bk[:2]], W('T', 'h'), closed=False)
    fbox(w, W, (-.44, -.985, .24), (.44, -.955, .5), skip='d')
    fbox(s, Sh, (-.44, -.94, .3), (.44, .94, .47), skip='dfl')          # mattress in a white sheet (front and left are under the blanket)
    fbox(s, Sh, (-.33, .55, .47), (.33, .9, .6), skip='d')              # pillow across the head
    fbox(b, B, (-.47, -.97, .26), (.47, .4, .51), skip='db')            # blanket hanging over the sides and the foot
    what, tags = 'single wooden bed: four posts, arched headboard, low footboard, side rails, white sheet and pillow, red blanket over the foot end', ['bed', 'bedroom', 'sleep', 'furniture']
elif NAME == 'fu_table':   # square wooden table, thick plank top, four square legs
    W = toned('wood', 'planks', '#684c32', (48, 32), grain=True); w = P.K.parts['wood']
    fbox(w, W, (-.48, -.48, .68), (.48, .48, .76))
    for x in (-.42, .33):
        for y in (-.42, .33): fbox(w, W, (x, y, 0), (x + .09, y + .09, .68), skip='dt')
    what, tags = 'square wooden table, thick plank top, four square legs', ['table', 'kitchen', 'dining', 'furniture']
elif NAME == 'fu_chair':   # wooden chair: plank seat, four legs, back legs rising to a top rail, a back panel
    W = toned('wood', 'planks', '#684c32', (48, 32), grain=True); w = P.K.parts['wood']
    fbox(w, W, (-.23, -.23, .42), (.23, .23, .48))
    for x in (-.21, .16):
        fbox(w, W, (x, -.21, 0), (x + .05, -.16, .42), skip='dt'); fbox(w, W, (x, .17, 0), (x + .05, .22, 1.0), skip='d')
    fbox(w, W, (-.16, .175, .84), (.16, .215, .98), skip='d'); fbox(w, W, (-.16, .185, .48), (.16, .205, .84), skip='dt')
    what, tags = 'wooden chair: plank seat, four square legs, the back legs rising to a top rail over a back panel', ['chair', 'seat', 'kitchen', 'furniture']
elif NAME == 'fu_sofa':   # green two-seat sofa: base, two seat and two back cushions, square arms, small dark feet
    F_ = toned('fabric', 'sheet', '#4a5a3e', (48, 16), noise=.16); f = P.K.parts['fabric']
    Ft = toned('feet', 'plain', '#3a2e24', (12, 6)); ft = P.K.parts['feet']
    fbox(f, F_, (-.68, -.4, .08), (.68, .42, .36), skip='dt')
    for sx in (-1, 1):
        a, b = sorted((sx * .68, sx * .88)); fbox(f, F_, (a, -.42, .08), (b, .42, .64))
        c0, c1 = sorted((sx * .01, sx * .67)); fbox(f, F_, (c0, -.42, .36), (c1, .14, .5), skip='db'); fbox(f, F_, (c0, .14, .36), (c1, .36, .86), skip='d')
        for y in (-.38, .32): fbox(ft, Ft, (sx * .82 - .04, y, 0), (sx * .82 + .04, y + .06, .08), skip='dt')
    fbox(f, F_, (-.68, .36, .08), (.68, .42, .9), skip='df')
    what, tags = 'green two-seat sofa: two plump seat cushions and two back cushions between square padded arms, small dark feet', ['sofa', 'couch', 'living room', 'furniture', 'seat']
elif NAME == 'fu_bookshelf':   # tall open wooden bookcase, four shelves of book blocks in red, blue, green and yellow
    W = toned('wood', 'planks', '#684c32', (48, 32), grain=True); w = P.K.parts['wood']
    spines = [['l', u, 0, u, 1, -.6, 1.6] for u in (.34, .67)] + [['r', 0, .64, 1, .74, .16, 0]]   # dark gaps between three books, a pale label band
    BK = {c: toned('books_' + c, 'sheet', t, (12, 8), noise=.06, ops=spines) for c, t in (('red', '#8e2a28'), ('blue', '#2c4892'), ('green', '#2c6634'), ('yellow', '#a88a2a'))}
    X0, X1 = -.51, .51
    for x in (-.55, X1): fbox(w, W, (x, -.16, 0), (x + .04, .16, 1.9))
    fbox(w, W, (-.55, -.17, 1.85), (.55, .16, 1.92), skip='d'); fbox(w, W, (X0, -.16, 0), (X1, .16, .09), skip='dt')
    quad(w, [(X0, .14, .09), (X1, .14, .09), (X1, .14, 1.85), (X0, .14, 1.85)], W('F', 'v'))   # back board
    zs = (.09, .53, .97, 1.41)
    for z in zs[1:]: fbox(w, W, (X0, -.16, z - .05), (X1, .14, z), skip='dbrl')
    cols = ('red', 'blue', 'green', 'yellow'); rnd = random.Random(4)
    for j, z in enumerate(zs):   # six groups of three books a shelf, front and top only (the case hides the rest)
        xs = [X0 + (X1 - X0) * (i + rnd.uniform(-.2, .2) * (0 < i < 6)) / 6 for i in range(7)]
        for i in range(6):
            c = cols[(i + 2 * j + j // 2) % 4]; R_ = BK[c]; p = P.K.parts['books_' + c]
            fbox(p, R_, (xs[i] + .004, -.12, z), (xs[i + 1] - .004, .12, z + rnd.uniform(.29, .37)), skip='dblr')
    what, tags = 'tall open wooden bookcase, four shelves packed with red, blue, green and yellow book blocks', ['bookshelf', 'bookcase', 'books', 'library', 'study', 'furniture']
elif NAME == 'fu_desk':   # wooden desk: thick top, two solid side panels, a back panel, one drawer with a brass knob
    W = toned('wood', 'planks', '#684c32', (48, 32), grain=True); w = P.K.parts['wood']
    K_ = toned('knob', 'plain', '#b08a38', (6, 4)); k = P.K.parts['knob']
    fbox(w, W, (-.62, -.32, .68), (.62, .32, .77))
    for x in (-.58, .52): fbox(w, W, (x, -.28, 0), (x + .06, .28, .68), skip='dt')
    fbox(w, W, (-.52, .22, .3), (.52, .25, .68), skip='dtrlb')
    fbox(w, W, (-.52, -.26, .5), (.52, -.22, .68), skip='dtrlb')               # apron under the top
    fbox(w, W, (-.1, -.29, .52), (.34, -.26, .66), skip='db')                 # the drawer front, proud of the apron
    fbox(k, K_, (.08, -.33, .56), (.16, -.29, .62), skip='db')
    what, tags = 'wooden writing desk: thick top, two solid side panels, a back panel and one drawer with a brass knob', ['desk', 'study', 'office', 'writing', 'furniture']
elif NAME == 'fu_floor_lamp':   # floor lamp: dark octagonal base, thin dark pole, cream cone shade
    base = ramp('base', '#585048', island=(20, 6)); pole = ramp('pole', '#423e3a', island=(10, 6)); sh = ramp('shade', '#b89a66', island=(30, 10))
    lskin(base, [hring((0, 0, 0), .2, .2, 8), hring((0, 0, .04), .19, .19, 8), hring((0, 0, .07), .13, .13, 8)], (0, 0, -.2), cap1=True)
    tube(pole, [((0, 0, .07), .032), ((0, 0, 1.14), .032)], n=4)
    lskin(sh, [hring((0, 0, 1.1), .3, .3, 8), hring((0, 0, 1.42), .13, .13, 8)], (0, 0, 1.2), cap1=True)
    what, tags = 'floor lamp: dark octagonal weighted base, thin dark pole, cream cone shade wider at the bottom', ['lamp', 'floor lamp', 'light', 'living room', 'furniture']
elif NAME == 'fu_door':   # panelled wooden door in its frame: four raised panels, a brass knob
    W = toned('wood', 'planks', '#5e4026', (48, 32), grain=True); w = P.K.parts['wood']
    K_ = toned('knob', 'plain', '#b08a38', (6, 4)); k = P.K.parts['knob']
    fbox(w, W, (-.44, -.03, 0), (.44, .03, 2.0), skip='d')
    for x in (-.54, .44): fbox(w, W, (x, -.07, 0), (x + .1, .07, 2.1), skip='d')
    fbox(w, W, (-.44, -.07, 2.0), (.44, .07, 2.1), skip='drl')
    pn = P.part('panel', 'planks', '#5e4026', island=(12, 18), dir='v', n=2, nails=False, ops=[['o', 0, 0, 1, 1, -.5, 2.4], ['o', .1, .07, .9, .93, .14, 1.2]])
    for y0, y1 in ((-.045, -.03), (.03, .045)):   # raised panels on both faces, each framed by a dark groove
        for x0, x1 in ((-.34, -.05), (.05, .34)):
            for z0, z1 in ((.16, .88), (1.04, 1.86)): fbox(pn, lambda f, g='h': FULL, (x0, y0, z0), (x1, y1, z1), skip='db' if y0 < 0 else 'df')
    fbox(k, K_, (.27, -.1, .95), (.35, -.03, 1.05), skip='b')
    OFF = False; SOLID = None
    what, tags = 'panelled wooden door in its frame: four raised panels, two jambs and a head, a brass knob', ['door', 'room', 'house', 'furniture', 'exit']
elif NAME == 'fu_window':   # four-pane window in a thick wooden frame, a cross of glazing bars, light blue glass with streaks
    W = toned('wood', 'planks', '#684c32', (48, 32), grain=True); w = P.K.parts['wood']
    g = P.part('glass', Sheet(grad=.25, noise=.04).poly([(.0, .55), (.55, .0), (.75, .0), (.0, .75)], .3).poly([(.3, 1), (1, .3), (1, .45), (.45, 1)], .22), '#5e7698', island=(16, 16))
    for x in (-.44, .34): fbox(w, W, (x, -.06, 0), (x + .1, .06, 1.1), skip='d')
    for z in (0, 1.0): fbox(w, W, (-.34, -.06, z), (.34, .06, z + .1), skip='drl')
    fbox(w, W, (-.03, -.03, .1), (.03, .03, 1.0), skip='dt'); fbox(w, W, (-.34, -.03, .52), (.34, .03, .58), skip='drl')
    for x0, x1 in ((-.34, -.03), (.03, .34)):
        for z0, z1 in ((.1, .52), (.58, 1.0)): quad(g, [(x0, 0, z0), (x1, 0, z0), (x1, 0, z1), (x0, 0, z1)])
    SOLID = None
    what, tags = 'four-pane window in a thick wooden frame, a cross of glazing bars, light blue glass with pale streaks', ['window', 'room', 'house', 'glass', 'furniture']
elif NAME == 'fu_clock':   # round wall clock: octagonal wooden case, cream dial with hour marks, dark hands at ten past ten
    case = ramp('case', '#6c4a2e', island=(30, 10))
    ds = Sheet(grad=.12, noise=.06)
    for k in range(12):
        a = math.radians(90 - 30 * k); L = .1 if k % 3 == 0 else .07; w_ = 3.2 if k % 3 == 0 else 2.4
        ds.line(.5 + .42 * math.cos(a), .5 + .42 * math.sin(a), .5 + (.42 - L) * math.cos(a), .5 + (.42 - L) * math.sin(a), -.75, w_)
    dial = P.part('dial', ds, '#b4a690', island=(32, 32)); hands = ramp('hands', '#2c2a2a', island=(10, 4))
    c = (0, .25); F = vring(c, .25, .25, 8, -.05); B = vring(c, .25, .25, 8, 0); I = vring(c, .2, .2, 8, -.035)
    lskin(case, [F, B], (0, 0, .25)); lit(case, B, (0, 0, .25)); lskin(case, [F, I], (0, .2, .25))
    flat(dial, I, FULL)
    for ang, L, wd in ((60, .1, .036), (0, .15, .028)):   # hour hand to ten, minute hand to twelve (angles from straight up): an L, not a V
        a = math.radians(ang); d = Vector((-math.sin(a), 0, math.cos(a))); sd = Vector((math.cos(a), 0, math.sin(a))) * wd / 2; o = Vector((0, -.04, .25)) - d * .02
        lit(hands, [o - sd, o + sd, o + d * L + sd, o + d * L - sd], (0, 0, .25))
    SOLID = None
    what, tags = 'wall clock: octagonal wooden case, cream dial with dark hour marks, dark hands at ten o\'clock', ['clock', 'wall clock', 'time', 'room', 'furniture']
else:
    raise SystemExit('unknown model ' + NAME)

if NAME != 'pk_key': settle(0)
P.finish(describe=what, tags=tags + (['pickup', 'collectible'] if PICK else ['interior', 'prop']), solid=None if PICK else SOLID,
         made_for='any game: a spinning collectible' if PICK else 'any room or interior level', offcentre=OFF, rig='none' if PICK else None)
