# Small voidling: a child-sized insect-like creature. A long low armoured front segment sloping down to a small low head
# with two big hooked mandibles curling down and in, a raised egg-shaped rear abdomen of overlapping plates ending in a
# point, six long thin legs bent high at the knee and splayed wide on small pointed feet, a glowing joint where each
# leg meets the body (glow part). Started from giant_beetle.py. Faces -Y; legs and mandibles pivot at their joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
from _refview import ref_views, sidecar
P = RProp('voidling_small', 'enemy', tex=(128, 128), budget=(300, 1100))
SHELL, LEGC, SHINE, GLOW = '#1e1824', '#2c2436', '#9888b4', '#c050ff'   # near-black shell; the gloss is the separate light 'shine' part


def plates(k, gloss=(.3, .55, .7, .9)):
    """glossy carapace plates: each plate a dark face with a light rim along its front edge and a black gap behind
    it, plus a soft highlight, so the separate plates read (not stripes)"""
    S = Sheet(grad=.45, noise=.03, round_=.5).rect(0, 0, 1, 1, -.32).ell(*gloss, .7)
    for i in range(1, k + 1):
        v = i / (k + 1); S.line(0, v - .035, 1, v - .035, .9, 3).line(0, v, 1, v, -.55, 1.5)
    return S


RIDGE = [1, 1, 1, 1.05, 1.22, 1.05, 1, 1]   # the top corner pushed out: a keel along the shield and the abdomen
SHIELD = [((0, -.64, .36), .06, .05), ((0, -.54, .42), .14, .11), ((0, -.38, .53), .2, .17), ((0, -.2, .60), .22, .2), ((0, -.07, .60), .2, .17),
          ((0, .0, .55), .11, .09), ((0, .02, .53), 0)]
ABDO = [((0, -.01, .51), .05, .045), ((0, .06, .53), .08, .07), ((0, .12, .60), .21, .18), ((0, .22, .68), .27, .23), ((0, .35, .72), .27, .22),
        ((0, .47, .72), .2, .17), ((0, .57, .72), .1, .09), ((0, .65, .72), 0)]
b = P.part('body', plates(0), SHELL, pivot=(0, -.2, .5), island=(56, 44))
# head-thorax shield: a helmet from over the head up to a ridged crest, closing at the waist
tube(b, SHIELD, n=8, up=(0, 0, 1), mul=RIDGE)
ab = P.part('abdomen', plates(0), SHELL, parent='body', pivot=(0, .03, .52), island=(60, 50))
# separate humped abdomen behind a narrow waist, riding higher than the shield
tube(ab, ABDO, n=8, up=(0, 0, 1), mul=RIDGE)


def ring_at(path, y):
    """centre z, half width, half height of a tube path at y (linear between its rings)"""
    for (p0, *r0), (p1, *r1) in zip(path, path[1:]):
        if p0[1] <= y <= p1[1] and len(r0) == 2 and len(r1) == 2:
            t = (y - p0[1]) / (p1[1] - p0[1]); return p0[2] + (p1[2] - p0[2]) * t, r0[0] + (r1[0] - r0[0]) * t, r0[1] + (r1[1] - r0[1]) * t


# shine: the gloss lives in its own light part, a thin band 1.5 cm proud along every plate edge, over a near-black
# shell (the grey sheet cannot lift a highlight far above a dark part's own tint)
SH = Sheet(grad=.3, noise=.03, round_=.3).line(0, .5, 1, .5, .25, 2)
for nm, parent, path, ys in (('shine', 'body', SHIELD, (-.50, -.36, -.22, -.08)), ('shine_abdomen', 'abdomen', ABDO, (.13, .25, .37, .49))):
    sp = P.part(nm, SH, SHINE, parent=parent, pivot=(0, ys[0], .55), island=(30, 8))
    for y in ys:   # an arc over the top and down both sides, slanting back towards the top like an overlapping plate edge
        zc, rx, ry = ring_at(path, y)
        arc = [(math.sin(a), math.cos(a)) for a in (math.radians(d) for d in range(-75, 76, 25))]
        rings = [[(sx * (rx * 1.1 + .02), y + dy + .05 * cz, zc + cz * (ry * 1.1 + .02) * (1 + .1 * cz ** 8)) for sx, cz in arc] for dy in (-.018, .018)]
        skin(sp, rings, FULL, closed=False)
    for y0, y1 in zip(ys, ys[1:]):   # a broad sheen across the top of each plate, offset towards the light
        pts = [(y, ring_at(path, y)) for y in (y0 + .05, (y0 + y1) / 2 + .03, y1)]
        tube(sp, [((-.05, y, zc + ry * 1.13 + .02), .06, .006) for y, (zc, rx, ry) in pts], n=4, up=(0, 0, 1))


h = P.part('head', Sheet(grad=.45, noise=.04, round_=.45).rect(0, 0, 1, 1, -.3).line(0, .5, 1, .5, .4, 1), SHELL, parent='body', pivot=(0, -.45, .36), island=(28, 24))
tube(h, [((0, -.46, .40), .1, .09), ((0, -.55, .36), .1, .085), ((0, -.63, .31), .07, .06), ((0, -.68, .28), .035, .03), ((0, -.70, .27), 0)], n=7, up=(0, 0, 1))
for sg in (-1, 1):   # ridges instead of eyes: two dark ellipses would read as a face
    tube(h, [((sg * .05, -.47, .43), .02, .015), ((sg * .07, -.56, .38), .014, .01), ((sg * .07, -.62, .33), 0)], n=3, up=(0, 0, 1))
j = P.part('jaw_L', Sheet(grad=.3, noise=.05, round_=.3).rect(0, 0, 1, 1, -.3).line(.5, 0, .5, 1, .45, 1.5), SHELL, parent='head', pivot=(.06, -.6, .3), island=(16, 30))
tube(j, [((.06, -.60, .30), .058, .048), ((.12, -.70, .22), .05, .042), ((.145, -.76, .10), .04, .034), ((.12, -.74, -.0), .028, .024),
         ((.07, -.68, -.04), .015, .013), ((.03, -.62, -.02), 0)], n=5)
P.mirror('jaw_L', 'jaw_R')
LIFT = -.1   # legs reach .1 below the body's build frame; the whole model is lifted back by .1 at the end
HIPS = {'leg_FL': (.17, -.32, .42), 'leg_ML': (.19, -.14, .44), 'leg_RL': (.18, .08, .48)}
LEGS = {'leg_FL': [(.32, -.64, .36), (.38, -.78, 0)],
        'leg_ML': [(.42, -.10, .38), (.52, -.26, 0)],
        'leg_RL': [(.40, .40, .40), (.48, .70, 0)]}
for nm, (knee, foot) in LEGS.items():
    hp = HIPS[nm]
    lg = P.part(nm, Sheet(grad=.45, noise=.04, round_=.45).rect(0, 0, 1, 1, -.3).line(0, .45, 1, .45, .45, 1.5), LEGC, parent='body', pivot=hp, island=(12, 40))
    k = Vector(knee); f = Vector(foot) + Vector((0, 0, LIFT)); a = k.lerp(f, .85)
    u = Vector(hp).lerp(k, .8); d = k.lerp(f, .12)   # a swollen knee knuckle with thin segments on both sides: a sharp joint
    tube(lg, [(hp, .045, .045), (tuple(u), .036, .036), (knee, .062, .062), (tuple(d), .032, .032), (tuple(a), .022, .02), ((f.x + .02, f.y - .02 if f.y < 0 else f.y + .02, LIFT + .02), .035, .012),
              ((f.x + .05, f.y - .05 if f.y < 0 else f.y + .05, LIFT), 0)], n=5)
    P.mirror(nm, nm[:-1] + 'R')
g = P.part('glow_joints', Sheet(grad=.5, noise=.03, round_=.6).ell(.3, .3, .7, .7, .3), GLOW, parent='body', pivot=(0, -.1, .46), island=(10, 10), edge=0)
for x, y, z in HIPS.values():
    for sg in (-1, 1): ball(g, (sg * (x + .045), y, z + .015), .036, n=6, rows=3)
shift(P, (0, 0, -LIFT))
P.finish(describe='small insect-like crawler, child-sized, long low armoured front segment sloping to a low head with two big hooked mandibles, a head-thorax shield with a ridged crest and a separate raised humped plated abdomen behind a narrow waist ending in a point, six long thin legs bent high at the knee and splayed wide, glowing joints where the legs meet the body',
         tags=['insect', 'bug', 'crawler', 'alien', 'void', 'mandibles', 'six legs', 'glowing', 'swarm', 'cave', 'desert', 'monster', 'enemy'],
         solid=[1.0, .7, 1.2], made_for='desert, cave and alien levels: a small fast swarming crawler', rig='rigid_parts')
sidecar(P, anim='quadruped')
ref_views(P, [('ref_q', 62, .2)])
