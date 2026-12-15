# Effects: six small generic hit / impact effects, matching library/refs/effects_ref.png. Parts named glow_* draw
# unlit in the engine. Kind 'effect' in assets/effects/ (make_index.py picks up every assets/*/*/*.json; the library's
# prop picker skips the kind, so an effect is never placed as furniture).
#   blender -b --factory-startup --python fx_piece.py -- <puff|spark|splash|ring|smoke|flash>
# Each sidecar carries "fx": how the spawn path should play it (life in s, scale from -> to, rise m/s, turn to camera).
import sys, os, json; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
FOLDER['effect'] = 'effects'
fx = sys.argv[sys.argv.index('--') + 1]
NAME = 'fx_' + fx
P = RProp(NAME, 'effect', tex=(32, 32), budget=(8, 128))


def lump(p, c, r, n=5, rows=2, seed=1, jit=.18, sq=(1, 1, 1)):
    """a faceted ball: every facet painted by the way it faces the light (lit()), corners pushed in or out a little"""
    rnd = random.Random(seed); c = Vector(c); rings = [[c - Vector((0, 0, r * sq[2]))]]
    for j in range(1, rows):
        a = math.radians(-90 + 180 * j / rows); k = math.cos(a)
        rings.append([q + Vector((0, 0, rnd.uniform(-jit, jit) * r * .5)) for q in
                      hring((c.x, c.y, c.z + r * sq[2] * math.sin(a)), r * k * sq[0], r * k * sq[1], n, .5 + rnd.uniform(-.2, .2), 1, [1 + rnd.uniform(-jit, jit) for _ in range(n)])])
    rings.append([c + Vector((0, 0, r * sq[2]))]); lskin(p, rings, c)


def spike(p, a, b, w, rect=FULL):
    """a thin three-sided spike from a (a point) out to b (a point), widest a third of the way"""
    A, B = Vector(a), Vector(b); tube(p, [(A, 0), (A + (B - A) * .3, w), (B, 0)], n=3, rect=rect, up=(0, 1, 0) if abs((B - A).normalized().z) > .9 else (0, 0, 1))


def star(p, c, n, r0, r1, d, rect=FULL, plane='xz'):
    """a flat n-pointed star with a little depth: points round c in the XZ plane, a centre point d in front and behind"""
    c = Vector(c); rim = []; R0 = max(r0) if isinstance(r0, (list, tuple)) else r0
    for k in range(2 * n):
        a = math.pi * k / n; r = (r0[k // 2] if isinstance(r0, (list, tuple)) else r0) if k % 2 == 0 else r1; rim.append(c + Vector((math.cos(a) * r, 0, math.sin(a) * r)))
    for s in (-1, 1):
        tip = c + Vector((0, s * d, 0))
        for k in range(2 * n): p.face([rim[k], rim[(k + 1) % (2 * n)], tip], [uvmap(rect, .5 + .5 * (rim[k] - c).x / R0, .5 + .5 * (rim[k] - c).z / R0),
                                                                            uvmap(rect, .5 + .5 * (rim[(k + 1) % (2 * n)] - c).x / R0, .5 + .5 * (rim[(k + 1) % (2 * n)] - c).z / R0), uvmap(rect, .5, .5)])


GLOW = lambda: Sheet(grad=0, noise=.06).ell(.25, .25, .75, .75, .25)
off = False
if fx == 'puff':   # a cluster of warm grey faceted balls, one clearly the biggest, the others overlapping it; origin at the biggest lump
    p = P.part('puff', 'ramp', '#817a77', island=(32, 32), base='plain', steps=5, lo=-.62, hi=.48, gain=1.35)   # tint measured: old x reference / seen
    for c, r, n, s in (((0, 0, .12), .46, 6, 1), ((-.62, .02, -.14), .3, 5, 2), ((.6, -.06, -.2), .28, 5, 3), ((.66, .04, .34), .16, 5, 4), ((-.9, .02, .2), .11, 4, 5), ((-.16, -.2, -.42), .15, 4, 6)):
        lump(p, c, r, n, 3 if r > .2 else 2, seed=s, jit=.12)
    info = dict(life=.35, scale=[.6, 1.4], rise=.4, origin='centre of the biggest lump'); off = True
elif fx == 'spark':   # a big white star core, ten thin rays of mixed length, four short detached dashes; origin at the core
    core = P.part('glow_core', GLOW(), '#ffffff', island=(16, 16)); sp = P.part('glow_spark', Sheet(grad=.4, noise=.05), '#ffd848', island=(24, 24))
    star(core, (0, 0, 0), 6, .26, .12, .08)
    for k in range(10):
        a = math.radians(k * 36 + 9); L = (.85, .4, .62, .35, .78, .45, .9, .38, .6, .42)[k]; t = math.radians((12, -8, 5, -14, 9, -5, 14, -10, 6, -6)[k])
        spike(sp, (0, 0, 0), (math.cos(a) * L * math.cos(t), math.sin(t) * L, math.sin(a) * L * math.cos(t)), .045 if L > .55 else .035)
    for k in range(4):   # short dashes flying off between the rays
        a = math.radians(k * 90 + 50); r0, r1 = .55, .72
        spike(sp, (math.cos(a) * r0, 0, math.sin(a) * r0), (math.cos(a) * r1, 0, math.sin(a) * r1), .03)
    info = dict(life=.15, scale=[.5, 1.2], face_camera=True, origin='centre of the core'); off = True   # uneven rays: the footprint is not centred
elif fx == 'splash':   # a crown of seven broad spikes curling 30-40 degrees outward from a ring, in two blues with a light edge, three drops above, a wide rippled disc; origin on the water line
    SP = lambda: Sheet(grad=.45, noise=.06).outline(0, 0, 1, 1, .35, 1)
    ca = P.part('crown', SP(), '#7fa6d0', island=(28, 20)); cb = P.part('crown_dark', SP(), '#4f7fb8', island=(28, 20))
    rp = P.part('ripple', Sheet(grad=0, noise=.08).ell(.02, .02, .98, .98, .28).ell(.08, .08, .92, .92, -.06).ell(.24, .24, .76, .76, .22).ell(.3, .3, .7, .7, -.04), '#5e88b7', island=(24, 24))
    for k in range(7):
        a = 2 * math.pi * (k + .3) / 7; h = (.72, .54, .66, .5, .7, .56, .52)[k]; R = Vector((math.cos(a), math.sin(a), 0)); Z = Vector((0, 0, 1))
        A = R * .2 + Z * .02; M = R * .27 + Z * (h * .5); B = R * (.27 + h * .42) + Z * h   # upright at the foot, curling out about 35 degrees at the top
        tube(ca if k % 2 == 0 else cb, [(A, .13, .03), (M, .1, .03), (B, 0)], n=4, up=tuple(R), phase=0)
    for c, r in (((.14, -.05, 1.0), .075), ((-.3, .1, .9), .065), ((.42, .14, .86), .055)): lump(ca, c, r, 4, 2, seed=int(r * 1000))
    flat(rp, hring((0, 0, .01), .74, .74, 10), FULL)
    info = dict(life=.5, scale=[.5, 1.2], origin='water line')
elif fx == 'ring':   # a flat twelve-sided blue-grey band lying on the ground with an outer edge; origin at its centre on the ground
    S_ = Sheet(grad=0, noise=.3).rect(0, .3, 1, .36, -.12).rect(0, .94, 1, 1, -.12)
    for k in range(16): u = k / 16 + .02; S_.ell(u, .45 + (k % 3) * .12, u + .05, .55 + (k % 3) * .12, .2)
    g = P.part('glow_ring', S_, '#9ea9c2', island=(32, 16))
    n = 12; I = hring((0, 0, .08), .74, .74, n); O = hring((0, 0, .08), 1.0, 1.0, n); Ob = hring((0, 0, 0), 1.03, 1.03, n); Ib = hring((0, 0, 0), .72, .72, n)
    skin(g, [I, O], (0, .3, 1, 1)); skin(g, [Ob, O], (0, 0, 1, .3)); skin(g, [Ib, I], (0, 0, 1, .3))
    info = dict(life=.4, scale=[.3, 2.5], origin='ground')
elif fx == 'smoke':   # four charcoal faceted lumps in a clearly leaning column, biggest at the foot; origin at the foot
    p = P.part('smoke', 'ramp', '#494548', island=(32, 32), base='plain', steps=5, lo=-.62, hi=.48, gain=1.35)
    for i, (c, r) in enumerate((((0, 0, .46), .46), ((.26, .02, 1.04), .38), ((.48, -.03, 1.52), .28), ((.64, .02, 1.88), .15))):
        lump(p, c, r, 5, 3 if r > .25 else 2, seed=11 + i, jit=.1, sq=(1.15, 1, .85))
    info = dict(life=1.2, scale=[.7, 1.3], rise=.8, origin='foot'); off = True
elif fx == 'flash':   # orange -> yellow -> white: three nested stars, four long points and shorter uneven ones between; origin at its centre
    o = P.part('glow_flash', Sheet(grad=0, noise=.06), '#e8641e', island=(24, 24)); y = P.part('glow_mid', Sheet(grad=0, noise=.05), '#ffc848', island=(20, 20))
    i = P.part('glow_core', GLOW(), '#fff6e0', island=(16, 16))
    star(o, (0, 0, 0), 12, [1.12, .7, .82, 1.1, .66, .78, 1.14, .72, .8, 1.08, .64, .76], .4, .03)
    star(y, (0, 0, 0), 8, [.74, .56, .7, .6, .76, .54, .68, .58], .34, .05); star(i, (0, 0, 0), 6, .4, .27, .07)
    info = dict(life=.1, scale=[.8, 1.3], face_camera=True, origin='centre')
else:
    raise SystemExit('unknown effect ' + fx)

WHAT = dict(puff='dust puff, a cluster of six chunky warm grey faceted balls, one clearly the biggest', spark='spark burst, a big white star core with ten thin glowing rays of mixed length and a few short dashes',
            splash='water splash, a crown of seven broad spikes in two blues curling outward from a ring over a wide rippled disc, three drops above', ring='shockwave ring, a flat glowing blue-grey twelve-sided band lying on the ground',
            smoke='smoke column, four chunky charcoal faceted lumps stacked in a leaning column, smaller towards the top', flash='impact flash, three nested flat glowing stars, orange outside, yellow, a white core, four long points and shorter uneven ones')[fx]
P.finish(describe='%s; a generic effect, played by the engine (grow, then gone)' % WHAT, tags=['effect', 'fx', fx] + dict(puff=['dust', 'cloud', 'landing', 'teleport'], spark=['hit', 'impact', 'sparks'],
         splash=['water', 'splash'], ring=['shockwave', 'slam', 'pulse'], smoke=['smoke', 'fire', 'chimney'], flash=['explosion', 'muzzle flash', 'impact', 'hit'])[fx],
         solid=None, made_for='any game: hits, landings, splashes, explosions', offcentre=off)
f = os.path.join(ROOT, 'assets', 'effects', NAME, NAME + '.json'); d = json.load(open(f)); d['fx'] = info; json.dump(d, open(f, 'w'), indent=1)
