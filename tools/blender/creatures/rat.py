# Giant rat: low pear-shaped body with a hunched back and heavy haunches, long pointed head with a pink nose tip,
# two big round ears standing out, glowing red bead eyes, two pale front teeth, short legs with long hind feet,
# a long bare tail tapering to a point and curling up at the end. Rigid parts with origins at the joints; faces -Y.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('rat', 'enemy', tex=(128, 64), budget=(300, 600))
FUR, PINK = '#6c5a4a', '#d89890'
b = P.part('body', 'fur', FUR, island=(56, 40), length=1.6, round_=.4, grad=0, dense=1.1,
           ops=Sheet().ell(.38, .1, .62, .9, -.16).rect(0, 0, .13, 1, .18).rect(.87, 0, 1, 1, .18).ops)
tube(b, [((0, .23, .14), .05, .05), ((0, .19, .15), .115, .115), ((0, .10, .17), .135, .14), ((0, -.02, .165), .12, .125),
         ((0, -.12, .15), .09, .095), ((0, -.19, .16), .06, .065)], n=8, up=(0, 0, 1), cap0=FULL)
NK = Vector((0, -.19, .165))
h = P.part('head', 'fur', FUR, pivot=NK, parent='body', island=(30, 22), length=1.0, round_=.35, grad=0,
           ops=Sheet().rect(0, 0, .2, 1, .18).rect(.8, 0, 1, 1, .18).ops)
tube(h, [((0, -.17, .17), .055, .06), ((0, -.22, .18), .07, .065), ((0, -.29, .165), .05, .045), ((0, -.35, .145), .026, .024), ((0, -.37, .14), 0)],
     n=6, up=(0, 0, 1), cap0=FULL)
e = P.part('ears', Sheet(grad=.2, noise=.06).ell(.2, .2, .8, .8, -.2), PINK, parent='head', pivot=NK, island=(14, 14))
for sg in (-1, 1):
    ball(e, (sg * .06, -.205, .235), .042, .014, .042, n=6, rows=2, rect=FULL)
nz_ = P.part('nose', Sheet(grad=.3, noise=.05).ell(.3, .5, .6, .8, .3), PINK, parent='head', pivot=NK, island=(8, 8), edge=0)
ball(nz_, (0, -.365, .143), .018, .016, .016, n=5, rows=2)
eyes(P, 'head', [(sg * .053, -.255, .2) for sg in (-1, 1)], .021, normal=(1, -1, .45), tint='#ff3a24', n=5)
t = P.part('teeth', 'bone', '#f0e8cc', parent='head', pivot=NK, island=(8, 8), cracks=0)
for sg in (-1, 1): beam(t, (sg * .008, -.352, .128), (sg * .008, -.356, .098), .014, .006)
fl = P.part('leg_FL', 'fur', FUR, pivot=(.07, -.11, .12), parent='body', island=(10, 16), length=.8, round_=.4)
tube(fl, [((.07, -.11, .14), .04, .042), ((.075, -.125, .06), .022, .024), ((.075, -.13, .015), .02, .02), ((.075, -.165, .01), .022, .008), ((.075, -.18, .008), 0)], n=5)
rl = P.part('leg_RL', 'fur', FUR, pivot=(.085, .13, .13), parent='body', island=(12, 18), length=.8, round_=.4)
tube(rl, [((.085, .14, .17), .055, .07), ((.095, .13, .09), .045, .05), ((.095, .12, .03), .022, .024), ((.095, .09, .012), .024, .012),
          ((.095, .02, .008), .018, .006), ((.095, .0, .008), 0)], n=5)
P.mirror('leg_FL', 'leg_FR'); P.mirror('leg_RL', 'leg_RR')
tl = P.part('tail', Sheet(grad=.2, noise=.08).grid(0, 0, 1, 1, 1, 14, -.12, 1, .5), PINK, pivot=(0, .22, .13), parent='body', island=(8, 40))
tube(tl, [((0, .22, .13), .022, .022), ((0, .34, .07), .018, .018), ((0, .48, .035), .014, .014), ((0, .62, .04), .01, .01),
          ((0, .72, .08), .007, .007), ((0, .76, .13), 0)], n=4, up=(0, -1, 0))
P.finish(describe='giant rat, low pear-shaped body with a hunched back and heavy haunches, long pointed head with big round ears, glowing bead eyes, two front teeth, short legs with long hind feet, long bare tail curling up at the end',
         tags=['rat', 'mouse', 'rodent', 'vermin', 'animal', 'sewer', 'dungeon', 'monster', 'enemy'], solid=[.3, .3, .6],
         made_for='any level: a small fast swarming pest', rig='rigid_parts', offcentre=True)   # the long tail trails behind: the origin stays under the body
