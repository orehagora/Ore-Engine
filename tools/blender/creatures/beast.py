# Four-legged beast base (ASSET_ORDER.md table 2, 44 games): ONE builder, one part layout and one walk rig for every
# farm beast. Variants are this base + a head + tints + a size, matching library/refs/beasts_ref.png:
#   horse (rideable, simple saddle), cow, sheep, pig.
# Every variant has the same parts the engine's quadruped clip moves (motion.cpp: body, leg_FL/FR/RL/RR under the body,
# head, tail); a new beast is a new entry in VARIANTS (proportions) plus a head function. Faces -Y, 64 px texture,
# 150-300 tris. Written like goat.py: kind 'critter', anim 'quadruped', folder assets/enemies/<name>.
#   blender -b --factory-startup --python beast.py -- <horse|cow|sheep|pig>
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
from _refview import sidecar
import _speckle; _speckle.hook(.14)   # fine pixel speckle in every texture (try 2)
NAME = sys.argv[sys.argv.index('--') + 1]
P = RProp(NAME, 'enemy', tex=(64, 64), budget=(150, 300))
rnd = random.Random(7)

# proportions (metres): body from chest (-L/2) to rump (+L/2), centre height zc, half width w, half height h; leg x
# offset; neck/head handled by the head function. Measured on the reference cells as shares of the standing height.
VARIANTS = dict(
    horse=dict(L=1.6, zc=1.12, w=.31, h=.42, lx=.17, coat='#70391c', hoof='#3a2a22', low='#5a3020'),
    cow=dict(L=1.35, zc=.82, w=.33, h=.44, lx=.19, coat='#c7a88d', hoof='#3a2c26', low='#c7a88d'),
    sheep=dict(L=.9, zc=.56, w=.3, h=.3, lx=.13, coat='#3a2c26', hoof='#221a18', low='#2e2420'),
    pig=dict(L=.95, zc=.53, w=.32, h=.31, lx=.16, coat='#ce8071', hoof='#a8685a', low='#ce8071'))
V = VARIANTS[NAME]; L, zc, w, h = V['L'], V['zc'], V['w'], V['h']
NOISE = .14   # the reference's mottled pixel paint


def coat(**kw):
    """lit top, darker belly (u 0 and 1 are the underside of a tube), mottled"""
    k = dict(grad=.1, noise=NOISE, round_=.4); k.update(kw); return Sheet(**k)


# ---------- body: one barrel for every beast (the sheep's is hidden in its fleece) ----------
body_paint = coat()
if NAME == 'sheep':   # the fleece IS the body: a lumpy jittered sphere (not a box), lumps painted on
    body_paint = Sheet(grad=.15, noise=.22, round_=.3)
    for k in range(220): u_, v_, r_ = rnd.random(), rnd.random(), rnd.uniform(.01, .022); body_paint.ell(u_ - r_, v_ - r_ * 1.3, u_ + r_, v_ + r_ * 1.3, (.22 if k % 2 else -.22))   # fine curls
b = P.part('body', body_paint, V['coat'] if NAME != 'sheep' else '#d4b294', island=(30, 26), pivot=(0, 0, zc))
if NAME != 'sheep':
    sq = 1.25 if NAME == 'cow' else 1.0   # the cow's body is boxy, the pig's round (eight sides)
    tail_ = [((0, L * .44, zc + .01), w * .86, h * .86), ((0, L * .51, zc + .02), w * .55, h * .55), ((0, L * .54, zc + .02), w * .2, h * .2)] if NAME == 'pig' else             [((0, L * .44, zc + .01), w * .9, h * .9), ((0, L / 2, zc), w * .55, h * .6)]   # the pig's rump rounds off
    front_ = [((0, -L / 2, zc - .02), w * .6, h * .62), ((0, -L * .4, zc), w * .95, h * .95), ((0, -L * .1, zc - .02), w, h), ((0, L * .25, zc), w, h * .98)]
    if NAME == 'horse':   # try 3: a deep chest and a rounded rump, two bulges with a slimmer waist (it read as a slab)
        front_ = [((0, -L * .5, zc - .02), w * .55, h * .6), ((0, -L * .38, zc - .02), w * 1.02, h * 1.06), ((0, -L * .05, zc + .02), w * .86, h * .86), ((0, L * .3, zc + .02), w * 1.02, h * 1.0)]
        tail_ = [((0, L * .47, zc + .02), w * .72, h * .76), ((0, L * .52, zc + .02), w * .3, h * .35)]
    tube(b, front_ + tail_,
         n=8 if NAME == 'pig' else 6, up=(0, 0, 1), sq=sq, cap0=FULL, cap1=FULL)
else:
    mul = lambda j: [1 + rnd.uniform(-.13, .13) for _ in range(9)]
    ball(b, (0, .0, zc + .08), .35, .58, .34, n=9, rows=5, a0=90, a1=-60, mul=mul, sq=.8, cap1=FULL)   # a flat-bottomed loaf   # rings top to bottom: faces point out
if NAME == 'cow':   # black patches: the painter cannot go below 56% of a tint, so they are a black part. Try 3: rounded blobs
    # with soft irregular rims, each a fan whose points are ray-cast from the body's axis onto its own facets and lifted
    # a little, spread over shoulder, flank, back and rump on both sides (about 40% of what the camera sees)
    from mathutils.geometry import intersect_ray_tri
    sp = P.part('spots', Sheet(grad=.1, noise=.15), '#262022', parent='body', pivot=(0, 0, zc), island=(10, 10))
    T = []
    for f, _ in b.faces:
        Q = [b.verts[k] for k in f]; T += [(Q[0], Q[i], Q[i + 1]) for i in range(1, len(Q) - 1)]
    def onbody(y, th, lift):
        o = Vector((0, y, zc)); d = Vector((math.sin(th), 0, -math.cos(th)))
        for t in T:
            hit = intersect_ray_tri(t[0], t[1], t[2], d, o, True) or intersect_ray_tri(t[0], t[2], t[1], d, o, True)
            if hit: return hit + d * lift
        return o + d * .3
    pick = random.Random(5)
    for y, th, r_ in ((-.36, 105, .25), (.04, 70, .3), (.4, 115, .26), (-.06, 170, .2), (.12, -85, .3), (-.38, -125, .22)):
        th = math.radians(th); c = onbody(y, th, .045)
        rim = [onbody(y + r_ * math.cos(a) * k, th + r_ * math.sin(a) * k / .36, .02) for a, k in ((2 * math.pi * i / 7, pick.uniform(.75, 1.15)) for i in range(7))]
        for i in range(7): flat(sp, [c, rim[i], rim[(i + 1) % 7]], FULL)

# ---------- legs: front straight, hind with the hock back; dark hooves ----------
lt, lb = zc - h * .55, 0.0
LEGP = lambda: coat(grad=-.2, round_=.2).rect(0, .75 if NAME == 'horse' else .85, 1, 1, -.45 if NAME == 'horse' else 0).rect(0, .88, 1, 1, -.75)   # horse: dark fetlock and hoof only
lw = {'horse': .088, 'cow': .1, 'sheep': .066, 'pig': .078}[NAME]
fy, ry = (-L * .26, L * .26) if NAME == 'sheep' else (-L * .33, L * .33)
fl = P.part('leg_FL', LEGP(), V['coat'] if NAME != 'sheep' else V['low'], parent='body', pivot=(V['lx'], fy, lt + .1), island=(8, 20))
tube(fl, [((V['lx'], fy, lt + .15), lw * 1.3, lw * 1.5), ((V['lx'], fy, lt * .3), lw * .8, lw * .9), ((V['lx'], fy - .02, 0), lw * .95, lw * 1.05)], n=4, cap1=FULL)
rl = P.part('leg_RL', LEGP(), V['coat'] if NAME != 'sheep' else V['low'], parent='body', pivot=(V['lx'], ry, lt + .1), island=(8, 20))
tube(rl, [((V['lx'] + .01, ry, lt + .18), lw * 1.5, lw * 1.9), ((V['lx'] + .01, ry + .02, lt * .3), lw * .85, lw * .95), ((V['lx'] + .01, ry + .01, 0), lw * .95, lw * 1.05)], n=4, cap1=FULL)
P.mirror('leg_FL', 'leg_FR'); P.mirror('leg_RL', 'leg_RR')

# ---------- heads: the swappable part, one function per beast ----------
EYE = dict(normal=(1, -.3, .25), name='eyes', tint='#141010', n=4)


def head_horse():
    # neck arching up well above the back to a high poll (try 2: was a straight wedge), long head angled down
    nk = P.part('neck', coat(), V['coat'], parent='body', pivot=(0, -L * .4, zc + .1), island=(14, 12))
    tube(nk, [((0, -L * .36, zc + .08), w * .95, h * .95), ((0, -L * .47, zc + .42), .2, .24), ((0, -L * .55, zc + .7), .15, .17), ((0, -L * .59, zc + .86), .11, .13)], n=5, up=(0, -1, 0))   # wide at the shoulder, tapering up in a curve
    mane = P.part('mane', Sheet(grad=.2, noise=.2).grid(0, 0, 1, 1, 2, 6, -.3, .6, .5), '#2a160e', parent='neck', pivot=(0, -L * .5, zc + .6), island=(8, 14))
    tube(mane, [((0, -L * .24, zc + .4), .03, .03), ((0, -L * .34, zc + .58), .06, .1), ((0, -L * .44, zc + .8), .06, .11), ((0, -L * .55, zc + 1.0), .05, .08), ((0, -L * .67, zc + .93), 0)], n=3, up=(0, -1, 0))   # ridge along the whole neck top, ending in a forelock
    HP = (0, -L * .59, zc + .9)
    hp = coat(round_=.3).rect(0, .82, 1, 1, -.35)   # dark muzzle end
    hd = P.part('head', hp, V['coat'], parent='neck', pivot=HP, island=(16, 14))
    H = [((0, -.94, zc + .95), .1, .13), ((0, -1.02, zc + .88), .12, .17), ((0, -1.15, zc + .66), .085, .11), ((0, -1.24, zc + .5), .075, .085), ((0, -1.26, zc + .45), .05, .05)]   # long wedge, tilted down, big jaw
    tube(hd, H, n=5, up=(0, -1, .6), cap1=FULL)
    bl = P.part('blaze', Sheet(grad=.2, noise=.1), '#e6dcc8', parent='head', pivot=HP, island=(4, 8))   # a white part: paint cannot lighten a brown tint
    up_ = lambda a, b: Vector((0, -(Vector(b[0]) - Vector(a[0])).normalized().z, (Vector(b[0]) - Vector(a[0])).normalized().y)) * -1
    S_ = [(Vector(H[k][0]) + up_(H[k], H[k + 1]) * (H[k][2] + .006), .035 if k < 2 else .025) for k in (1, 2, 3)]
    for (a, wa), (b_, wb) in zip(S_, S_[1:]): quad(bl, [a + Vector((-wa, 0, 0)), a + Vector((wa, 0, 0)), b_ + Vector((wb, 0, 0)), b_ + Vector((-wb, 0, 0))])
    for sg in (-1, 1): tube(hd, [((sg * .055, -.93, zc + 1.04), .03, .02), ((sg * .06, -.91, zc + 1.13), 0)], n=3, phase=0)   # small ears
    eyes(P, 'head', [(sg * .115, -1.03, zc + .92) for sg in (-1, 1)], .02, **EYE)
    # a small curved seat (pommel, cantle), a girth strap round the belly and a square buckle on each side
    sd = P.part('saddle', Sheet(grad=.3, noise=.1).outline(0, 0, 1, 1, -.5, 1), '#2e140a', parent='body', pivot=(0, 0, zc + h), island=(14, 10))   # darker than the coat so it reads
    st = [(y, w * .95, h * 1.05, zc) for y in (-L * .15, L * .07)]
    arcs(sd, st, 90, 25, n=3, side=1); arcs(sd, st, 90, 25, n=3, side=-1)
    tube(sd, [((0, -L * .15, zc + h * 1.03), .1, .03), ((0, -L * .16, zc + h * 1.03 + .09), 0)], n=3)
    tube(sd, [((0, L * .07, zc + h * 1.03), .13, .03), ((0, L * .09, zc + h * 1.03 + .1), .09, .02)], n=3)
    gs = [(y, w * 1.03, h * 1.03, zc) for y in (-L * .07, -L * .07 + .07)]
    arcs(sd, gs, 30, -95, n=3, side=1); arcs(sd, gs, 30, -95, n=3, side=-1)
    bk = P.part('buckle', Sheet(grad=.2, noise=.05).rect(.3, .3, .7, .7, -.5), '#b8ae94', parent='body', pivot=(0, 0, zc), island=(4, 4))
    for sg in (-1, 1):
        a = math.radians(-45); x = sg * (w * 1.03 * math.cos(a) + .015); z = zc + h * 1.03 * math.sin(a); y = -L * .07 + .035
        quad(bk, [(x, y - .045, z - .045), (x, y + .045, z - .045), (x, y + .045, z + .045), (x, y - .045, z + .045)])
    tl = P.part('tail', Sheet(grad=.2, noise=.2).grid(0, 0, 1, 1, 3, 1, -.25, .4, 1), '#2a160e', parent='body', pivot=(0, L / 2, zc + .2), island=(8, 16))
    tube(tl, [((0, L * .5, zc + .3), .06, .06), ((0, L * .6, zc + .2), .1, .08), ((0, L * .68, zc - .25), .13, .09), ((0, L * .67, zc - .75), 0)], n=3, up=(0, 1, 0))   # full, hanging clear of the rump


def head_cow():
    nk = P.part('neck', coat(), V['coat'], parent='body', pivot=(0, -L * .42, zc + .1), island=(12, 10))
    tube(nk, [((0, -L * .42, zc + .05), w * .75, h * .8), ((0, -L * .56, zc + .2), w * .55, h * .55)], n=5)
    HP = (0, -L * .56, zc + .25)
    hp = coat(round_=.2)   # white head; the eye patches and ears are black parts
    hd = P.part('head', hp, V['coat'], parent='neck', pivot=HP, island=(16, 12))
    tube(hd, [((0, -L * .52, zc + .36), .16, .16), ((0, -L * .64, zc + .32), .16, .18), ((0, -L * .76, zc + .16), .12, .13)], n=4, up=(0, -1, .4))
    mz = P.part('muzzle', coat(round_=.2).ell(.3, .55, .45, .8, -.35).ell(.55, .55, .7, .8, -.35), '#d88878', parent='head', pivot=HP, island=(10, 8))
    tube(mz, [((0, -L * .755, zc + .17), .14, .14), ((0, -L * .83, zc + .07), .155, .125), ((0, -L * .855, zc + .03), .12, .09)], n=4, up=(0, -1, .4), cap1=FULL)
    ep = P.part('ears', coat(round_=.2), '#262022',parent='head', pivot=HP, island=(6, 6))
    hn = P.part('horns', Sheet(grad=.3, noise=.06).rect(0, .7, 1, 1, -.4), '#d8c8a0', parent='head', pivot=HP, island=(6, 8))
    for sg in (-1, 1):
        tube(ep, [((sg * .12, -L * .55, zc + .42), .04, .06), ((sg * .24, -L * .555, zc + .41), .035, .055), ((sg * .31, -L * .56, zc + .38), 0)], n=3, phase=0)
        tube(hn, [((sg * .09, -L * .53, zc + .47), .03), ((sg * .18, -L * .535, zc + .5), .024), ((sg * .22, -L * .545, zc + .58), 0)], n=3)   # short, curving out to the sides
    ep2 = P.part('eye_patch', Sheet(grad=.1, noise=.15), '#262022', parent='head', pivot=HP, island=(6, 6))
    for sg in (-1, 1):   # a black patch over the eye running up to the ear
        c = Vector((sg * .168, -L * .62, zc + .36))
        flat(ep2, [c + Vector((0, math.cos(a) * r_ * 1.2, math.sin(a) * r_)) for a, r_ in zip([k * math.pi / 3 for k in range(6)], (.1, .12, .1, .11, .09, .1))][::sg], FULL)
    eyes(P, 'head', [(sg * .165, -L * .65, zc + .32) for sg in (-1, 1)], .024, **EYE)
    ud = P.part('udder', coat(round_=.3), '#f0a090', parent='body', pivot=(0, L * .2, zc - h), island=(8, 8))
    ball(ud, (0, L * .2, zc - h * .9), .14, .15, .13, n=4, rows=2, a0=0, a1=-90)
    tl = P.part('tail', coat(round_=.1).rect(0, .75, 1, 1, -.8), V['coat'], parent='body', pivot=(0, L / 2, zc + .25), island=(4, 14))
    tube(tl, [((0, L * .5, zc + .28), .025), ((0, L * .52, zc - .2), .02), ((0, L * .52, zc - .38), .04), ((0, L * .52, zc - .44), 0)], n=3, up=(0, 1, 0))


def head_sheep():
    HP = (0, -L * .42, zc + .08)
    hd = P.part('head', coat(round_=.2, grad=-.1), '#4e3a32', parent='body', pivot=HP, island=(16, 12))
    tube(hd, [((0, -L * .4, zc + .2), .12, .13), ((0, -L * .56, zc + .15), .125, .145), ((0, -L * .72, zc - .02), .09, .1), ((0, -L * .76, zc - .08), .06, .07)],
         n=5, up=(0, -1, .5), cap1=FULL)
    for sg in (-1, 1): tube(hd, [((sg * .11, -L * .53, zc + .22), .055, .025), ((sg * .22, -L * .52, zc + .14), .05, .022), ((sg * .27, -L * .51, zc + .06), 0)], n=3, up=(0, 0, 1), phase=0)
    cap = P.part('fleece_cap', Sheet(grad=.15, noise=.2, round_=.3).grid(0, 0, 1, 1, 3, 2, .1, .6, .6), '#d4b294', parent='head', pivot=HP, island=(10, 8))
    ball(cap, (0, -L * .45, zc + .27), .15, .14, .1, n=6, rows=2, a0=90, a1=-20, mul=lambda j: [1 + rnd.uniform(-.1, .1) for _ in range(6)])
    eyes(P, 'head', [(sg * .115, -L * .6, zc + .16) for sg in (-1, 1)], .02, **EYE)
    tl = P.part('tail', Sheet(grad=.1, noise=.2), '#c6a689', parent='body', pivot=(0, L * .55, zc + .1), island=(4, 6))
    tube(tl, [((0, L * .58, zc + .12), .05), ((0, L * .64, zc), .04), ((0, L * .64, zc - .08), 0)], n=3, up=(0, 1, 0))


def head_pig():
    HP = (0, -L * .44, zc + .05)
    hd = P.part('head', coat(round_=.3), V['coat'], parent='body', pivot=HP, island=(16, 12))
    tube(hd, [((0, -L * .4, zc + .07), .25, .26), ((0, -L * .55, zc + .05), .22, .23), ((0, -L * .68, zc - .03), .14, .14)], n=6, up=(0, -1, .3))
    sn = P.part('snout', Sheet(grad=.1, noise=.08).ell(.25, .35, .45, .62, -.55).ell(.55, .35, .75, .62, -.55), '#d07a6a', parent='head', pivot=HP, island=(8, 8))
    tube(sn, [((0, -L * .67, zc - .03), .1, .09), ((0, -L * .76, zc - .05), .1, .09)], n=6, up=(0, -1, .3))
    disc(sn, (0, -L * .76, zc - .05), .1, (0, -1, -.25), n=6, ry=.09)
    for sg in (-1, 1):   # floppy ears tipped forward over the eyes
        tube(hd, [((sg * .13, -L * .43, zc + .27), .12, .03), ((sg * .19, -L * .55, zc + .33), .12, .028), ((sg * .21, -L * .68, zc + .2), 0)], n=3, up=(0, 0, 1), phase=0)
    eyes(P, 'head', [(sg * .14, -L * .6, zc + .12) for sg in (-1, 1)], .02, **EYE)
    tl = P.part('tail', coat(round_=0), V['coat'], parent='body', pivot=(0, L / 2, zc + .12), island=(4, 10))
    a = [(math.cos(t) * r_, math.sin(t) * r_, t * .012) for t, r_ in zip((0, 1.3, 2.6, 3.9, 5.2, 6.5, 7.8), (.075, .07, .062, .055, .047, .04, .032))]   # a shrinking spiral
    tube(tl, [((0, L * .52, zc + .12), .022)] + [((x_, L * .59 + y_, zc + .2 + z_), .02) for y_, z_, x_ in a] + [((.1, L * .6, zc + .21), 0)], n=3, up=(1, 0, 0))


dict(horse=head_horse, cow=head_cow, sheep=head_sheep, pig=head_pig)[NAME]()
ys = [v.y for p in P.K.parts.values() for v in p.verts]; shift(P, (0, -(min(ys) + max(ys)) / 2, 0))   # footprint-centred

ABOUT = dict(
    horse=('horse, a tall riding horse: long legs with dark lower legs and hooves, deep chest, arched neck with a dark mane, long head with a white blaze, long dark tail, a simple brown saddle with pommel and cantle', ['horse', 'pony', 'mount', 'steed', 'ride', 'farm', 'ranch', 'animal', 'beast', 'critter', 'wildlife']),
    cow=('cow, a boxy dairy cow: cream coat with big black patches, black about the ears and eyes, pink muzzle, short pale horns, pink udder, straight legs with dark hooves, thin tail with a dark tuft', ['cow', 'cattle', 'bull', 'dairy', 'milk', 'farm', 'livestock', 'animal', 'critter', 'wildlife']),
    sheep=('sheep, a round lumpy cream fleece on short dark legs, dark face with droopy ears under a fleece cap, a stubby tail', ['sheep', 'lamb', 'ewe', 'wool', 'farm', 'livestock', 'animal', 'critter', 'wildlife']),
    pig=('pig, a round pink barrel body on short legs, big head with a flat round snout and nostrils, floppy ears tipped forward, a curly tail', ['pig', 'hog', 'piglet', 'sow', 'farm', 'livestock', 'animal', 'critter', 'wildlife']))
d, tags = ABOUT[NAME]
sz = dict(horse=[.6, 2.0, 2.2], cow=[.7, 1.5, 2.0], sheep=[.6, .9, 1.1], pig=[.6, .9, 1.4])[NAME]
P.finish(describe=d, tags=tags, solid=sz, made_for='farm, ranch, village and open-world levels: ' + ('a rideable mount' if NAME == 'horse' else 'harmless farm animal that wanders slowly'), rig='rigid_parts')
sidecar(P, kind='critter', anim='quadruped', base='beast', variant=NAME)
