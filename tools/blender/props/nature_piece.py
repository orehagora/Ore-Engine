# Terrain and nature set (ASSET_ORDER.md table 1, 42 games) matching library/refs/terrain_ref.png: kind 'level_piece',
# assets/level/na_*. Built like pf_piece.py / rock_small.py: one script, one model per run, through the shared RProp path
# (glb + sidecar + grey texture), 64 px texture. The older tree_pine is kept (it matches the reference's stacked
# skirts); the older round tree, dead tree, rocks, bush, flower clump and cliff read differently from the reference
# (see the sheet), so these are new pieces beside them, not replacements.
#   blender -b --factory-startup --python nature_piece.py -- <na_tree_round|na_tree_dead|na_rock_small|
#       na_rock_large|na_rock_flat|na_bush|na_flowers|na_cliff|na_island|na_planet>
# Lumps (crowns, bushes, rocks, planet) start from a subdivided jittered sphere, never from scaled boxes.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'creatures'))
import _speckle; _speckle.hook(.15)   # fine pixel speckle in every texture (try 2)
NAME = sys.argv[sys.argv.index('--') + 1]
P = RProp(NAME, 'level_piece', tex=(64, 64), budget=(40, 250))
rnd = random.Random(11)
# tints measured on the reference cells (new = old x reference / ours on the first sheet)
ROCK, LEAF, BARK, GRASS, EARTH = '#4a4842', '#3a5c1a', '#564838', '#56821e', '#6a4a2c'
ROCKS = dict(na_rock_small='#64625c', na_rock_large='#5c5a56', na_rock_flat='#66645e')   # lighter (judge, try 1)


def jrings(c, r, n, rows, jit, a0=-90, a1=90, zjit=0.0):
    """rings of a jittered sphere from a0 to a1 degrees (bottom to top); every corner pushed in or out"""
    out = []
    for j in range(rows + 1):
        a = math.radians(a0 + (a1 - a0) * j / rows); k = math.cos(a); z = c[2] + r[2] * math.sin(a)
        if k < 1e-4: out.append([Vector((c[0], c[1], z))]); continue
        out.append([q + Vector((0, 0, rnd.uniform(-zjit, zjit))) for q in hring((c[0], c[1], z), r[0] * k, r[1] * k, n, rnd.uniform(0, 1), 1.0, [1 + rnd.uniform(-jit, jit) for _ in range(n)])])
    return out


def lump(p, c, r, n, rows, jit, a0=-90, a1=90, faceted=False, **kw):
    """a jittered sphere skinned; faceted=True paints every facet by the way it faces (rocks), else the part's sheet"""
    R = jrings(c, r, n, rows, jit, a0, a1, **kw)
    return lskin(p, R, c, cap0=a0 > -89) if faceted else skin(p, R, FULL, cap0=FULL if a0 > -89 else None)


if NAME == 'na_tree_round':   # thick flared trunk, a big round lumpy crown sitting low, wider than half the height
    t = P.part('trunk', 'bark', '#5e4026', island=(22, 26))
    foot = [1.6, .85, 1.5, .9, 1.55, .85]
    lathe(t, [(0, .44), (.2, .3), (.7, .26), (1.2, .22)], n=6, mul=lambda j: foot if j == 0 else None)
    for a in (.6, 2.6, 4.4): tube(t, [((math.cos(a) * .1, math.sin(a) * .1, .9), .09), ((math.cos(a) * .55, math.sin(a) * .5, 1.35), .05)], n=3)
    l = P.part('leaf', 'leaf', LEAF, island=(40, 36), clumps=12)
    lump(l, (0, 0, 2.15), (1.6, 1.5, 1.3), 9, 5, .1)
    for a, z, s_ in ((.3, 1.8, .7), (2.2, 1.9, .68), (4.1, 1.75, .66), (1.2, 2.65, .6)):   # bumps on the outline
        lump(l, (math.cos(a) * 1.15, math.sin(a) * 1.05, z), (s_, s_, s_ * .85), 6, 3, .12)
    what, tags, solid = 'round leafy tree: thick trunk with a flared root foot, a big round lumpy crown sitting low', ['tree', 'round tree', 'oak', 'leafy', 'forest', 'park', 'nature'], [.6, 1.6, .6]
elif NAME == 'na_tree_dead':   # bare dead tree: thick twisted trunk leaning in an S, crooked forked branches
    t = P.part('trunk', 'bark', BARK, island=(40, 40))
    foot = [1.5, .9, 1.35, .85, 1.45]
    tube(t, [((0, 0, 0), .38), ((.1, 0, .3), .3), ((-.28, .02, 1.0), .25), ((.24, -.02, 1.7), .18), ((.02, 0, 2.3), .11), ((-.12, 0, 2.75), 0)], n=5)
    lathe(t, [(0, .36), (.18, .26)], n=5, mul=lambda j: foot if j == 0 else None)
    for (x0, z0), (dx, dz), r0 in (((.2, 1.6), (.95, .65), .14), ((-.22, 1.15), (-.95, .45), .13), ((.06, 2.15), (.7, .65), .11), ((-.05, 2.3), (-.65, .6), .1), ((.15, 1.95), (.35, .9), .08)):
        a = Vector((x0, 0, z0)); b = a + Vector((dx * .55, .05, dz * .5)); e = a + Vector((dx, -.04, dz))
        tube(t, [(a, r0), (b, r0 * .7), (e, 0)], n=3)
        tube(t, [(b, r0 * .6), (b + Vector((dx * .2, .03, dz * .8)), 0)], n=3)   # a fork
    what, tags, solid = 'bare dead tree: thick twisted trunk leaning in an S, crooked forked branches, no leaves', ['tree', 'dead tree', 'bare tree', 'spooky', 'swamp', 'wasteland', 'nature'], [.5, 2.0, .5]
elif NAME == 'na_rock_small':   # one angular grey rock, a few big facets
    s = P.part('stone', 'ramp', ROCKS[NAME], island=(24, 60), edge=0, lo=-.6, hi=.42)   # strong facet shading: light top, dark underside
    Rw = [jring((0, 0, z), rx, ry, 6, rnd, .12) for z, rx, ry in ((0, .36, .26), (.12, .38, .27), (.24, .26, .19))]
    Rw[2] = [Vector((q.x, q.y, q.z + .13 * q.x / .26)) for q in Rw[2]]   # the top slopes up to one end: a wedge
    lskin(s, Rw, (0, 0, .1), cap1=True)
    what, tags, solid = 'small rock: one angular grey stone with a few big facets', ['rock', 'stone', 'small rock', 'pebble', 'path', 'nature', 'throwable'], [.6, .3, .5]
elif NAME == 'na_rock_large':   # big angular boulder, broad facets, flat-ish base
    s = P.part('stone', 'ramp', ROCKS[NAME], island=(24, 60), edge=0, lo=-.6, hi=.42)   # strong facet shading: light top, dark underside
    lump(s, (0, 0, .55), (.95, .8, .8), 7, 3, .2, a0=-45, faceted=True, zjit=.08)   # few, broad facets
    what, tags, solid = 'large boulder: a big angular grey rock with broad facets', ['rock', 'boulder', 'stone', 'large rock', 'mountain', 'cover', 'nature'], [1.7, 1.2, 1.4]
elif NAME == 'na_rock_flat':   # wide flat slab, chipped uneven rim, a flat mottled top
    s = P.part('stone', 'ramp', ROCKS[NAME], island=(24, 60), edge=0, lo=-.6, hi=.42)   # strong facet shading: light top, dark underside
    R = [jring((0, 0, z), rx, ry, 9, rnd, .12, .02) for z, rx, ry in ((0, .78, .56), (.12, .82, .6), (.24, .74, .52), (.29, .45, .32))]
    lskin(s, R, (0, 0, .05), cap1=True)
    what, tags, solid = 'flat slab rock: a wide low stone with a chipped uneven rim and a flat mottled top', ['rock', 'slab', 'flat rock', 'stone', 'step', 'path', 'nature'], [1.6, .3, 1.2]
elif NAME == 'na_bush':   # round leafy dome with a lumpy outline
    l = P.part('leaf', 'leaf', LEAF, island=(40, 32), clumps=10)
    lump(l, (0, 0, .45), (.62, .58, .55), 9, 4, .12, a0=-35)
    for a in (.4, 1.5, 2.5, 3.4, 4.3, 5.3): lump(l, (math.cos(a) * .5, math.sin(a) * .46, .5 + .08 * math.sin(3 * a)), (.3, .3, .28), 5, 3, .12)
    what, tags, solid = 'round bush: a leafy dome with a lumpy outline', ['bush', 'shrub', 'hedge', 'garden', 'forest', 'cover', 'nature'], [1.2, .9, 1.1]
elif NAME == 'na_flowers':   # a rosette of broad leaves, four stems, four five-petal flowers (white, two pink, purple)
    lf = P.part('leaves', 'leaf', '#3a7a22', island=(24, 16), clumps=4)
    for k in range(7):
        a = 2 * math.pi * k / 7 + .2; blade(lf, (0, 0, .02), (math.cos(a) * .36, math.sin(a) * .36, .12), .2, at=.4)
    st = P.part('stems', 'plain', '#3f7a2a', island=(6, 10))
    cols = dict(petal_white='#d8d0c4', petal_pink='#c86a8a', petal_purple='#8a68b8')
    pp = {k: P.part(k, Sheet(grad=.3, noise=.08).ell(.3, .3, .7, .7, .15), v, island=(10, 10)) for k, v in cols.items()}
    ce = P.part('centre', Sheet(grad=.2, noise=.1), '#d8b020', island=(6, 6))
    for (x, y, z), col in (((-.12, .02, .36), 'petal_white'), ((.06, .08, .5), 'petal_pink'), ((.16, -.02, .38), 'petal_purple'), ((.02, -.12, .28), 'petal_pink')):
        c = Vector((x, y, z)); tube(st, [((x * .3, y * .3, 0), .018), (c, .015)], n=3)
        tilt = Vector((.0, -.45, 1)).normalized(); ax = tilt.cross(Vector((1, 0, 0))).normalized(); ay = tilt.cross(ax)
        star = [c + (ax * math.cos(2 * math.pi * k / 10) + ay * math.sin(2 * math.pi * k / 10)) * (.11 if k % 2 == 0 else .06) for k in range(10)]
        flat(pp[col], star, FULL)
        flat(ce, [c + tilt * .005 + (ax * math.cos(2 * math.pi * k / 5) + ay * math.sin(2 * math.pi * k / 5)) * .032 for k in range(5)], FULL)
    what, tags, solid = 'flower clump: a rosette of broad leaves under four five-petal flowers, white, pink and purple with yellow centres', ['flowers', 'flower', 'garden', 'meadow', 'plant', 'nature'], None
elif NAME == 'na_cliff':   # tall rock block, ragged vertical facets, a thick grass cap overhanging with drips
    s = P.part('rock', 'ramp', '#57513f', island=(56, 40), edge=0)
    R = [jring((0, 0, z), rx, ry, 8, rnd, .14, .05) for z, rx, ry in ((0, .82, .5), (.9, .86, .52), (1.8, .9, .54), (2.5, .94, .56))]
    lskin(s, R, (0, 0, 1.2))
    ck = P.part('cracks', Sheet(grad=.1, noise=.1), '#2a261e', island=(4, 8))
    for i in (0, 2, 3, 5, 7):   # dark vertical cracks down the faces
        for A, B in zip(R, R[1:]):
            a, b_ = (A[i] + A[(i + 1) % 8]) / 2, (B[i] + B[(i + 1) % 8]) / 2; o = Vector((a.x, a.y, 0)).normalized() * .02; sd = Vector((-o.y, o.x, 0)).normalized() * .025
            quad(ck, [a + o - sd, a + o + sd, b_ + o + sd, b_ + o - sd])
    g = P.part('grass', 'grass_top', GRASS, island=(40, 28))
    top = [q * 1.08 for q in R[-1]]; top = [Vector((q.x, q.y, 2.62 + rnd.uniform(-.05, .08))) for q in top]
    lip = [Vector((q.x * 1.05, q.y * 1.05, q.z - .3 + rnd.uniform(-.06, .06))) for q in top]
    skin(g, [lip, top], FULL, cap1=FULL)
    for i in range(0, 8, 2):   # grass drips hanging over the edge
        a, b = lip[i], lip[(i + 1) % 8]; m = (a + b) / 2 + Vector((0, 0, -.3)); flat(g, [a, m, b], FULL)
    what, tags, solid = 'cliff piece: a tall rock block with ragged vertical facets under a thick overhanging grass cap', ['cliff', 'rock', 'ledge', 'mountain', 'wall', 'terrain', 'nature'], [1.4, 2.6, 1.0]
elif NAME == 'na_island':   # floating island: a thick grass cap on an earth-and-rock cone ending in a point, one round tree
    g = P.part('grass', 'grass_top', GRASS, island=(30, 26))
    e = P.part('earth', Sheet(grad=.35, noise=.22).rect(0, 0, 1, .4, -.3).line(.2, .5, .3, .9, -.3, 1.5).line(.7, .3, .62, .8, -.3, 1.5), EARTH, island=(34, 26))
    top = jring((0, 0, 0), 1.0, .9, 9, rnd, .1)
    lip = [Vector((q.x * 1.03, q.y * 1.03, -.16)) for q in top]   # a thick turf edge
    skin(g, [lip, top], FULL, cap1=FULL)
    core = [jring((0, 0, z), .95 * w, .85 * w, 9, rnd, .16) for z, w in ((-.16, .98), (-.5, .72))]
    skin(e, core, FULL)
    rk = P.part('rock', 'ramp', '#66645e', island=(30, 24), edge=0, lo=-.6, hi=.42)
    lskin(rk, [core[-1], jring((0, 0, -.95), .4, .36, 9, rnd, .2), [Vector((.06, -.04, -1.6))]], (0, 0, -.6))   # a long rock taper to a point
    t = P.part('trunk', 'bark', BARK, island=(8, 12))
    tube(t, [((.05, .05, 0), .14), ((.04, .05, .4), .1), ((.0, .06, .62), .07)], n=4)
    l = P.part('crown', 'leaf', LEAF, island=(24, 20), clumps=7)
    lump(l, (.0, .06, 1.0), (.5, .5, .44), 7, 4, .13)
    what, tags, solid = 'small floating island: a thick grass cap on an earth and rock cone ending in a point, one small round tree on top', ['island', 'floating island', 'sky island', 'platform', 'fantasy', 'nature'], [1.9, .1, 1.7]
elif NAME == 'na_planet':   # faceted globe: every facet of a finer sphere is sea, tan coast or green land (irregular continents)
    parts = dict(sea=P.part('sea', 'water', '#2a4c90', island=(40, 30)), coast=P.part('coast', 'dirt', '#a8905a', island=(14, 10)),
                 land=P.part('land', 'grass_top', '#3e6a20', island=(30, 22)))
    R = jrings((0, 0, .5), (.5, .5, .5), 14, 9, .0); C = Vector((0, 0, .5))
    seeds = [(Vector(v).normalized(), r_) for v, r_ in (((-.6, -.7, .5), .8), ((.3, -.8, -.45), .84), ((.85, .1, .5), .82), ((-.4, .55, -.6), .8), ((-.9, .2, -.2), .86), ((.1, -.3, .95), .9))]
    def zone(d):
        k = max(d.dot(s_) - r_ + .05 * math.sin(9 * d.x + 4 * d.z) + .04 * math.sin(7 * d.y - 5 * d.x) for s_, r_ in seeds)
        return 'land' if k > .05 else 'coast' if k > .025 else 'sea'
    for A, B in zip(R, R[1:]):
        n_ = max(len(A), len(B))
        for i in range(n_):
            f = []
            for q in (A[i % len(A)], A[(i + 1) % len(A)], B[(i + 1) % len(B)], B[i % len(B)]):
                if all((q - e).length > 1e-6 for e in f): f.append(q)
            if len(f) >= 3: flat(parts[zone((sum(f, Vector()) / len(f) - C).normalized())], f, FULL)
    what, tags, solid = 'small round planet: a faceted ball of blue sea with irregular green continents and tan coasts', ['planet', 'globe', 'world', 'space', 'moon', 'nature'], None
else:
    raise SystemExit('unknown model ' + NAME)

if NAME == 'na_flowers': P.scale(1.5)   # judge, try 1: about 1.5x bigger
P.finish(describe=what, tags=tags, solid=solid, made_for='any outdoor or space level', offcentre=NAME in ('na_tree_dead', 'na_flowers'))
