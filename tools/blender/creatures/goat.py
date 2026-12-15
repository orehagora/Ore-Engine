# Goat (critter): a barrel body with a level back and a deep chest, slim neck rising forward to a long narrow head with
# a pale muzzle, short curved horns sweeping back, small ears sticking out sideways, a pointed beard under the chin,
# thin straight legs with small dark hooves (hind legs with a backward hock), a short tail cocked up.
# Faces -Y; legs, jaw and tail pivot at their joints. Built from the side picture at 1 m to the horn tops.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
from _refview import ref_views, sidecar
P = RProp('goat', 'enemy', tex=(128, 128), budget=(300, 900))
HAIR, HORN, HOOF = '#a8683a', '#5a4a40', '#2a2220'
rnd = [((k * 7919) % 997) / 997 for k in range(1, 400)]


def coat(strokes=30, seed=0):
    """short coat: painted light and shade plus short dark and light hair strokes running along the body"""
    S = Sheet(grad=.15, noise=.04, round_=.35)
    for k in range(strokes):
        u, v = rnd[(seed + 2 * k) % 399], rnd[(seed + 2 * k + 1) % 399]
        S.line(u, v, u + .025, v + .09, (-.22 if k % 2 else .16), 1)
    return S


def soft_u(S, w, val, centre=None, steps=6):
    """a soft band across u: many thin rects stacked so the value fades out over the width (the sheet only has hard
    rects): the belly (u 0 and 1 are the underside of a tube) or, with centre, a stripe along the spine"""
    for k in range(1, steps + 1):
        x = w * k / steps
        if centre is None: S.rect(0, 0, x, 1, val / steps).rect(1 - x, 0, 1, 1, val / steps)
        else: S.rect(centre - x / 2, 0, centre + x / 2, 1, val / steps)
    return S


def soft_v(S, v0, v1, val, steps=6):
    """a soft band along v that fades in from v0 to full at v1 (pale lower legs, pale muzzle)"""
    for k in range(steps): S.rect(0, v0 + (v1 - v0) * k / steps, 1, 1, val / steps)
    return S


HO = Vector((0, .02, -.04))   # the head sits lower and closer to the body than the first build: a short thick neck
o = lambda x, y, z: tuple(Vector((x, y, z)) + HO)
# body: a rounded barrel with a level back (top at .71 all along), paler belly band underneath, darker stripe along the spine
b = P.part('body', soft_u(soft_u(coat(90, 3), .24, .32), .16, -.24, centre=.5), HAIR, island=(70, 60), pivot=(0, 0, .5))
tube(b, [((0, -.27, .49), .08, .12), ((0, -.23, .50), .13, .2), ((0, -.14, .50), .145, .215), ((0, .0, .50), .15, .21),
         ((0, .16, .50), .15, .21), ((0, .30, .505), .14, .2), ((0, .39, .51), .115, .165), ((0, .44, .52), .06, .1), ((0, .455, .52), 0)],
     n=10, up=(0, 0, 1), cap0=FULL)
nk = P.part('neck', coat(20, 50).rect(0, 0, .25, 1, .3).rect(.75, 0, 1, 1, .3), HAIR, parent='body', pivot=(0, -.2, .55), island=(30, 30))
tube(nk, [((0, -.19, .52), .1, .15), ((0, -.27, .64), .095, .13), (o(0, -.275, .76), .085, .11), (o(0, -.26, .83), .075, .09)], n=6, up=(0, -1, .3))
NK = Vector(o(0, -.25, .80))
h = P.part('head', soft_v(coat(16, 90), .74, .88, .26), HAIR, parent='neck', pivot=NK, island=(44, 36))   # pale muzzle at the far end
tube(h, [(o(0, -.21, .845), .072, .085), (o(0, -.27, .865), .09, .105), (o(0, -.35, .84), .084, .105), (o(0, -.43, .785), .066, .084),
         (o(0, -.49, .755), .052, .064), (o(0, -.52, .745), .04, .048), (o(0, -.535, .735), 0)], n=7, up=(0, 0, 1), cap0=FULL)
for sg in (-1, 1):   # ears straight out to the sides, drooping a little
    tube(h, [(o(sg * .06, -.27, .87), .045, .016), (o(sg * .14, -.265, .86), .04, .014), (o(sg * .2, -.26, .83), 0)], n=3, up=(0, 0, 1), phase=0)
eyes(P, 'head', [o(sg * .068, -.355, .85) for sg in (-1, 1)], .018, normal=(1, -.4, .3), name='eyes', tint='#2a2018', n=5)
J = Vector(o(0, -.33, .75))
j = P.part('jaw', coat(8, 140).rect(0, 0, 1, 1, .2), HAIR, parent='head', pivot=J, island=(18, 14))
tube(j, [(o(0, -.32, .755), .05, .035), (o(0, -.42, .72), .045, .03), (o(0, -.5, .705), .034, .022), (o(0, -.52, .705), 0)], n=5, up=(0, 0, 1))
bd = P.part('beard', Sheet(grad=.3, noise=.05).line(.3, 0, .35, 1, -.15, 1).line(.65, 0, .6, 1, -.15, 1), '#e8dcc0', parent='jaw', pivot=o(0, -.45, .7), island=(12, 18))
tube(bd, [(o(0, -.45, .71), .03, .03), (o(0, -.46, .64), .026, .022), (o(0, -.47, .58), .014, .012), (o(0, -.47, .54), 0)], n=4, up=(0, -1, 0))
hn = P.part('horns', Sheet(grad=.3, noise=.06).grid(0, 0, 1, 1, 1, 6, -.2, 1, .5), HORN, parent='head', pivot=NK, island=(14, 24))
for sg in (-1, 1):   # short horns curving up and back, ringed
    tube(hn, [(o(sg * .035, -.30, .885), .032, .036), (o(sg * .045, -.26, .935), .027, .028), (o(sg * .06, -.19, .96), .02, .02),
              (o(sg * .075, -.12, .94), .014, .014), (o(sg * .085, -.07, .9), .007, .007), (o(sg * .09, -.05, .87), 0)], n=5, up=(0, 1, 0))
# legs: a paler inner side, pale socks, near-black hooves
LEG = lambda: soft_v(coat(10, 200), .45, .75, .28).rect(0, .87, 1, 1, -1.1)
fl = P.part('leg_FL', LEG(), HAIR, parent='body', pivot=(.085, -.18, .45), island=(14, 36))
tube(fl, [((.08, -.18, .46), .06, .1), ((.08, -.175, .32), .05, .06), ((.08, -.185, .18), .03, .034), ((.08, -.19, .07), .027, .029),
          ((.08, -.195, .035), .032, .036), ((.08, -.2, 0), .034, .04)], n=5, cap1=FULL)
rl = P.part('leg_RL', LEG(), HAIR, parent='body', pivot=(.09, .33, .48), island=(14, 40))
# hind leg: thigh down and forward to the stifle, back to a pointed hock, then the cannon slopes forward to the hoof
tube(rl, [((.085, .32, .50), .07, .16), ((.09, .33, .33), .058, .1), ((.09, .45, .22), .036, .042), ((.09, .42, .08), .026, .028),
          ((.09, .41, .035), .032, .036), ((.09, .405, 0), .034, .04)], n=5, cap1=FULL)
P.mirror('leg_FL', 'leg_FR'); P.mirror('leg_RL', 'leg_RR')
tl = P.part('tail', coat(6, 260), HAIR, parent='body', pivot=(0, .43, .64), island=(10, 16))
tube(tl, [((0, .43, .64), .03, .025), ((0, .445, .70), .026, .02), ((0, .45, .745), .014, .012), ((0, .45, .77), 0)], n=5, up=(0, 1, 0))
P.finish(describe='goat, rounded barrel body with a level back and deep chest, short smooth coat, short thick neck, deep-muzzled head with short curved horns sweeping back, small sideways ears, pointed beard under the chin, thin straight legs with small hooves, short upturned tail',
         tags=['goat', 'billy goat', 'nanny goat', 'animal', 'farm', 'livestock', 'mountain', 'desert', 'village', 'horns', 'beard', 'critter', 'wildlife'],
         solid=[.35, .9, 1.0], made_for='village, farm, desert and mountain worlds: harmless wildlife that wanders slowly', rig='rigid_parts')
sidecar(P, kind='critter', anim='quadruped')
ref_views(P, [('ref_side', 90, .05), ('ref_q', 28, .18)])
