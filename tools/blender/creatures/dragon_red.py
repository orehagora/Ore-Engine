# BOSS dragon_red, "the ashwing" (about 6.5 m nose to tail, 7 m wingspan): an original four-legged western red dragon
# built heavy: a wide deep barrel body wider than the head, bulging shoulders and haunches on short thick legs with big
# clawed feet, a neck nearly chest-wide at the base standing up in an S, a big horned wedge head (long swept-back horns,
# heavy brow, cheek horns, open hinged jaw with teeth rows, amber glowing eyes), two huge bat wings raised about 35
# degrees (thick dark arm and five finger bones proud of a double-layer membrane with deep scallops), dark spines from
# the head down the back and tail, a big arrow-spade tail tip, a broad cream banded belly panel from throat to tail.
# Faces -Y; wings pivot at the shoulder, legs at the hip, jaw at its hinge, tail at the body.
# Red parts are painted by facing (lit(): each polygon takes a light band by its angle), so they read as faceted planes.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
from _refview import ref_views, sidecar
P = RProp('dragon_red', 'enemy', tex=(256, 256), budget=(1000, 1500))
# default set BLACK (owner, 25 Nov 2026); the red set stays in the sidecar as tints_red (same parts, red body #7e1612)
RED, BELLY, MEMB, BONE, DARK, WBONE, EYE = '#34303a', '#4a4650', '#38303a', '#d8c8a8', '#121012', '#141214', '#ffc028'   # body lifted from #1c1a1e: at that tint the facets crushed to a flat silhouette
RED_SET = dict(RED='#7e1612', BELLY='#e2a46c', MEMB='#c85a3a', BONE='#d8c8a8', DARK='#3a1814', WBONE='#5a120c', EYE='#ffc028')
FACET = dict(base='plain', lo=-.42, hi=.12)   # crimson: try 2 at hi .3 read orange


class _Void:   # swallows faces: lets tube() work out its rings without building them
    def face(self, *a, **k): pass


def ftube(p, path, n=8, up=(0, 0, 1), steps=5):
    """tube() whose polygons are painted by facing: each segment's polygons judged from the middle of that segment"""
    R = tube(_Void(), path, n=n, up=up)
    for k in range(len(R) - 1):
        lskin(p, [R[k], R[k + 1]], (Vector(path[k][0]) + Vector(path[k + 1][0])) / 2, steps)
    return R


def band_sheet(n, val=-.35, w=1.3):
    S = Sheet(grad=.2, noise=.05, round_=.25)
    for k in range(1, n): S.line(0, k / n, 1, k / n, val, w)
    return S


# ---- body: a wide deep barrel (boss: about 1.5x)
b = P.part('body', 'ramp', RED, pivot=(0, 0, 1.55), island=(80, 60), **FACET)
BODY = [((0, -1.4, 1.85), .62, .66), ((0, -1.0, 1.62), 1.0, .96), ((0, -.45, 1.56), 1.02, .94), ((0, .15, 1.5), .88, .82), ((0, .65, 1.46), .8, .76), ((0, 1.05, 1.42), .48, .5)]
ftube(b, BODY, n=10)

# ---- neck: nearly chest-wide at the base, standing up in an S
NECK = [((0, -1.2, 1.95), .74, .8), ((0, -1.5, 2.5), .58, .6), ((0, -1.62, 3.0), .48, .48), ((0, -1.78, 3.45), .42, .42), ((0, -2.02, 3.78), .38, .38)]
nk = P.part('neck', 'ramp', RED, parent='body', pivot=NECK[0][0], island=(44, 50), **FACET)
ftube(nk, NECK, n=8, up=(0, 1, 1))

# ---- head: drawn in the try-1 frame round HO, then scaled 1.42x onto the neck top HN
HO, HN, HK = Vector((0, -2.15, 3.12)), Vector((0, -2.12, 3.82)), 1.42
h = P.part('head', 'ramp', RED, parent='neck', pivot=HO, island=(56, 40), **FACET)
ftube(h, [((0, -2.05, 3.13), .3, .33), ((0, -2.3, 3.2), .37, .34), ((0, -2.55, 3.14), .31, .27), ((0, -2.85, 3.04), .22, .18), ((0, -3.08, 2.98), .16, .13),
          ((0, -3.18, 2.96), .1, .08), ((0, -3.21, 2.96), 0)], n=8)
for sg in (-1, 1):
    beam(h, (sg * .08, -2.6, 3.37), (sg * .38, -2.36, 3.45), .12, .1)   # heavy brow ridge over each eye
    tube(h, [((sg * .07, -3.02, 3.08), .035), ((sg * .08, -3.1, 3.1), .03), ((sg * .08, -3.15, 3.07), 0)], n=4)   # nostril knobs
eyes(P, 'head', [(sg * .31, -2.47, 3.3) for sg in (-1, 1)], .06, normal=(.75, -1, .25), tint=EYE, n=5, ry=.032)
P.K.parts['glow_eyes'].pivot = Vector((0, -2.47, 3.3))   # on the head, between the eyes
hn = P.part('horns', Sheet(grad=.4, noise=.08, round_=.3).line(0, .3, 1, .3, -.2, 1).line(0, .55, 1, .55, -.2, 1).line(0, .8, 1, .8, -.2, 1), BONE, parent='head', pivot=HO, island=(18, 44))
for sg in (-1, 1):
    tube(hn, [((sg * .2, -2.25, 3.42), .13), ((sg * .3, -1.95, 3.62), .1), ((sg * .42, -1.55, 3.78), .07), ((sg * .52, -1.15, 3.85), .035), ((sg * .56, -.85, 3.82), 0)], n=5)   # long horns swept back
    tube(hn, [((sg * .33, -2.12, 3.08), .06), ((sg * .52, -1.9, 3.05), .035), ((sg * .64, -1.72, 3.02), 0)], n=4)   # cheek horns
    for k in range(2): tube(hn, [((sg * .34, -2.35 - k * .16, 2.98), .035), ((sg * .47, -2.3 - k * .16, 2.92), 0)], n=3)   # jaw-line spikes
    for k in range(4): tube(hn, [((sg * (.2 - k * .03), -2.6 - k * .14, 2.9), .024), ((sg * (.2 - k * .03), -2.61 - k * .14, 2.78), 0)], n=3)   # upper teeth row
J = Vector((0, -2.25, 2.92))
j = P.part('jaw', 'ramp', RED, parent='head', pivot=J, island=(30, 20), **FACET)
ftube(j, [((0, -2.2, 2.92), .29, .12), ((0, -2.6, 2.84), .22, .09), ((0, -2.95, 2.79), .15, .07), ((0, -3.1, 2.78), .09, .05), ((0, -3.13, 2.78), 0)], n=6)
te = P.part('teeth', 'bone', BONE, parent='jaw', pivot=J, island=(10, 8), cracks=0)
for k in range(4):
    for sg in (-1, 1):
        y = -2.55 - k * .13; w = .19 - k * .025; tube(te, [((sg * w, y, 2.86), .026), ((sg * w, y - .01, 3.0), 0)], n=3)
for nm in ('head', 'jaw', 'horns', 'teeth', 'glow_eyes'):
    q = P.K.parts[nm]; q.verts = [HN + (v - HO) * HK for v in q.verts]; q.pivot = HN + (q.pivot - HO) * HK; q._key = {}
P.K.pose_part('jaw', 25)

# ---- belly: a broad banded cream panel, under the body (arcs) and up the front of the neck (a strip along its path)
bl = P.part('belly', band_sheet(14), BELLY, parent='body', pivot=(0, 0, 1.0), island=(34, 90))
ST = [(-1.0, 1.0, .96, 1.62), (-.45, 1.02, .94, 1.56), (.15, .88, .82, 1.5), (.65, .8, .76, 1.46), (1.0, .52, .54, 1.42)]
arcs(bl, [(y, w * 1.03, hh * 1.03, z) for y, w, hh, z in ST][::-1], a0=-155, a1=-25, n=5, rect=(0, 0, 1, .55))
TH = [((0, -1.3, 1.6), .86, .74)] + NECK[1:]   # stops at the neck top: a ring inside the jaw showed red streaks on the cream
rings = []
for k, (c, rx, ry) in enumerate(TH):
    c = Vector(c); t = (Vector(TH[min(k + 1, len(TH) - 1)][0]) - Vector(TH[max(k - 1, 0)][0])).normalized()
    f = Vector((0, -1, -.4)); f = (f - t * f.dot(t)).normalized(); sx = t.cross(f).normalized()
    rings.append([c + sx * rx * 1.06 * math.sin(math.radians(a)) + f * ry * 1.06 * math.cos(math.radians(a)) for a in (-62, -31, 0, 31, 62)])
skin(bl, rings, (0, .55, 1, 1), closed=False)

# ---- spines: dark plates down the back of the neck and the top of the body
sp = P.part('spines', Sheet(grad=.4, noise=.06, round_=.2), DARK, parent='body', pivot=(0, 0, 2.4), island=(20, 24))
def spine(p, base, hg, back=(0, 1, 0), lean=.14, w=.05, l=.15):
    base = Vector(base); up_ = Vector((0, 0, 1)); tube(p, [(base - up_ * .06, w, l), (base + up_ * hg + Vector(back) * lean, 0)], n=4)
for k in range(1, len(NECK)):   # neck: on its back line
    (c0, r0, _), (c1, r1, _) = NECK[k - 1], NECK[k]; c = (Vector(c0) + Vector(c1)) / 2; r = (r0 + r1) / 2
    t = (Vector(c1) - Vector(c0)).normalized(); bk_ = Vector((0, 1, .5)); bk_ = (bk_ - t * bk_.dot(t)).normalized()
    tube(sp, [(c + bk_ * (r - .06), .05, .14), (c + bk_ * (r + .2) + Vector((0, .1, .05)), 0)], n=4)
for y, z, hg in ((-1.0, 2.5, .34), (-.6, 2.44, .38), (-.2, 2.38, .36), (.2, 2.28, .32), (.6, 2.18, .28), (.95, 1.94, .22)):
    spine(sp, (0, y, z), hg, lean=.16)

# ---- tail: thick at the root, spines along it and a big arrow spade (children of the tail: they sway with it)
TP = [((0, .95, 1.45), .52, .54), ((0, 1.45, 1.28), .36, .36), ((0, 1.9, 1.16), .23, .23), ((0, 2.25, 1.1), .12, .12), ((0, 2.45, 1.08), .05, .05), ((0, 2.52, 1.08), 0)]
tl = P.part('tail', 'ramp', RED, parent='body', pivot=(0, 1.0, 1.45), island=(36, 70), **FACET)
ftube(tl, TP, n=8)
ts = P.part('tail_spade', Sheet(grad=.35, noise=.06, round_=.2).line(.5, 0, .5, 1, -.25, 1.2), DARK, parent='tail', pivot=(0, 2.3, 1.1), island=(22, 26))
slab(ts, [(-.52, 2.28, 1.12), (.52, 2.28, 1.12), (0, 3.02, 1.12)], (0, 0, -.09))   # an arrowhead: a triangle stays convex
for y, z, hg in ((1.2, 1.88, .24), (1.62, 1.6, .19), (1.98, 1.42, .14), (2.25, 1.26, .1)):
    spine(ts, (0, y, z), hg, lean=.12, w=.04, l=.11)
tb = P.part('tail_belly', band_sheet(6), BELLY, parent='tail', pivot=(0, 1.0, 1.45), island=(16, 50))
arcs(tb, [(2.3, .12, .12, 1.1), (1.9, .245, .245, 1.16), (1.45, .38, .38, 1.28), (1.0, .53, .55, 1.44)], a0=-145, a1=-35, n=3)

# ---- legs: short and thick, the shoulder and haunch a bulging mass at the top, big flat feet with bone claws
fl = P.part('leg_fl', 'ramp', RED, parent='body', pivot=(.78, -.95, 1.55), island=(26, 40), **FACET)
ftube(fl, [((.72, -.95, 1.95), .38, .4), ((.95, -.9, 1.35), .52, .55), ((1.0, -.78, .75), .36, .36), ((1.0, -.92, .3), .3, .3), ((1.0, -1.02, .12), .4, .14), ((1.0, -1.32, .03), 0)], n=7)
bk = P.part('leg_bl', 'ramp', RED, parent='body', pivot=(.72, .6, 1.6), island=(28, 44), **FACET)
ftube(bk, [((.66, .62, 1.95), .42, .44), ((.96, .52, 1.3), .62, .66), ((1.02, .25, .72), .4, .4), ((1.02, .62, .34), .29, .29), ((1.02, .5, .12), .4, .14), ((1.02, .2, .03), 0)], n=7)
for nm, (fx, fy) in (('claws_fl', (1.0, -1.18)), ('claws_bl', (1.02, .36))):
    c = P.part(nm, 'bone', BONE, parent='leg_' + nm[-2:], pivot=(fx, fy, .06), island=(8, 8), cracks=0)
    for dx in (-.24, 0, .24): tube(c, [((fx + dx, fy, .1), .085), ((fx + dx * 1.15, fy - .26, .06), .05), ((fx + dx * 1.25, fy - .46, 0), 0)], n=4)
P.mirror('leg_fl', 'leg_fr'); P.mirror('leg_bl', 'leg_br')
P.mirror('claws_fl', 'claws_fr', 'leg_fr'); P.mirror('claws_bl', 'claws_br', 'leg_br')

# ---- wings: laid out flat in (x, y), five fingers and deep scallops, then raised 35 degrees about the shoulder line
A = Vector((.6, -.8, 2.3)); UP = math.radians(35)
def raise_(v): d = v - A; return Vector((A.x + d.x * math.cos(UP) - d.z * math.sin(UP), v.y, A.z + d.x * math.sin(UP) + d.z * math.cos(UP)))
o = lambda x, y, z=0: A + Vector((x * 1.15, y * 1.15, z))   # wings 1.15x: try 2 read small from below
E, W = o(1.25, -.32), o(2.25, -.12); F = [o(3.75, .25), o(3.6, 1.08), o(3.05, 1.8), o(2.25, 2.25), o(1.35, 2.3)]; R = o(0, 1.6, -.25)
sc_ = lambda a, b, k=.27, c=W: (a + b) / 2 + (c - (a + b) / 2) * k   # scallop: the middle of each edge pulled in toward the wrist
M = [sc_(F[i], F[i + 1]) for i in range(4)]; m5r = sc_(F[4], R, .3, A)
WB = (A.x - .1, A.y - .6, A.x + 4.5, A.y + 2.8)
S = Sheet(WB, grad=.25, noise=.1)
for f_ in F: S.line(W.x, W.y, f_.x, f_.y, -.32, 2.2)
S.line(A.x, A.y, W.x, W.y, -.32, 2.6)
for m_ in M: S.line(m_.x, m_.y, W.x, W.y, .1, 1)
wm = P.part('wing_l', S, MEMB, parent='body', pivot=A, island=(70, 54))
def mem(p, pts):
    a, b_, c = pts; up = (b_ - a).cross(c - a).z > 0
    for q, off in ((pts, .02 if up else -.02), ([a, c, b_], -.02 if up else .02)):
        p.face([raise_(v + Vector((0, 0, off))) for v in q], [uvmap(FULL, (v.x - WB[0]) / (WB[2] - WB[0]), (v.y - WB[1]) / (WB[3] - WB[1])) for v in q])
tris = [(W, F[0], M[0]), (W, M[0], F[1]), (W, F[1], M[1]), (W, M[1], F[2]), (W, F[2], M[2]), (W, M[2], F[3]), (W, F[3], M[3]), (W, M[3], F[4]),
        (A, E, W), (A, W, F[4]), (A, F[4], m5r), (A, m5r, R)]
for t3 in tris: mem(wm, t3)
wb = P.part('wingbone_l', Sheet(grad=.3, noise=.08, round_=.3), WBONE, parent='wing_l', pivot=A, island=(16, 48))
tube(wb, [(A, .22), (raise_(E), .17), (raise_(W), .13), (raise_(F[0] + (F[0] - W) * .04), 0)], n=5)
for f_ in F[1:]: tube(wb, [(raise_(W), .09), (raise_((W + f_) / 2), .06), (raise_(f_), 0)], n=4)
tube(wb, [(raise_(W), .06), (raise_(W + Vector((-.05, -.36, .08))), 0)], n=4)   # thumb claw
P.mirror('wing_l', 'wing_r'); P.mirror('wingbone_l', 'wingbone_r', 'wing_r')

pts = [v for p in P.K.parts.values() for v in p.verts]
shift(P, (0, -(min(v.y for v in pts) + max(v.y for v in pts)) / 2, 0))
P.finish(describe='dragon boss, heavy four-legged western dragon about 6.5 m nose to tail with a 7 m wingspan, wide deep barrel body with bulging shoulders and haunches on short thick legs with big clawed feet, thick upright S-curved neck, big horned wedge head with a heavy brow, long swept-back horns and cheek horns, glowing eyes and an open toothed jaw, two huge raised bat wings with thick arm and five finger bones and a scalloped membrane, row of back spines, long tail with spines and a big arrow-spade tip, broad banded belly plates from throat to tail',
         tags=['dragon', 'red dragon', 'ashwing', 'drake', 'boss', 'final boss', 'beast', 'reptile', 'winged', 'flying', 'fire', 'sky', 'mountain', 'castle', 'fantasy', 'monster', 'enemy'],
         solid=[2.6, 3.0, 5.0], made_for='block sandbox: the ashwing, the final boss circling and diving from the night sky', rig='rigid_parts')
KEY = {RED: 'RED', BELLY: 'BELLY', MEMB: 'MEMB', BONE: 'BONE', DARK: 'DARK', WBONE: 'WBONE', EYE: 'EYE'}
TINTS_RED = {n: RED_SET[KEY[t]] for n, t in P.tints.items() if P.K.parts[n].faces}
sidecar(P, anim='flyer', tints_red=TINTS_RED)
import bpy; bpy.context.scene.render.resolution_x = bpy.context.scene.render.resolution_y = 900   # judging renders big enough to fill a cell
ref_views(P, [('j_side', 90, .08), ('j_front', 0, .08), ('below_q', -35, -.6), ('below', 0, -1.45), ('j_hero', -35, .45)])

# one more judging render in the red set: re-tint the grey texture with tints_red (as RProp.views does) and shoot 3/4 from below
import numpy as np
tn = next(n for n in bpy.data.materials[P.name + '_mat'].node_tree.nodes if n.type == 'TEX_IMAGE')
g = bpy.data.images.load(os.path.join(P.out, 'texture.png')); Wt, Ht = g.size; a = np.array(g.pixels[:], dtype=np.float32).reshape(Ht, Wt, 4)
for n, p in P.K.parts.items():
    if p.share or not p.faces: continue
    x0, y0, w, h = p.rect; c = [int(TINTS_RED[n][i:i + 2], 16) / 255 for i in (1, 3, 5)]
    a[Ht - y0 - h:Ht - y0, x0:x0 + w, :3] = np.clip(a[Ht - y0 - h:Ht - y0, x0:x0 + w, :3] * 255 / 188 * np.array(c), 0, 1)
ti = bpy.data.images.new('tinted_red', Wt, Ht, alpha=False); ti.pixels = a.ravel().tolist(); tn.image = ti
ref_views(P, [('below_q_red', -35, -.6)])
