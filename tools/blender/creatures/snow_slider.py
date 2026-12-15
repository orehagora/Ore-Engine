# Snow slider: a stout flightless snow bird that toboggans on its belly, an upright egg-shaped body flowing into a
# round head with a spiky crest of three feathers, a pale belly patch, a long hooked beak, small glowing eyes, two
# stiff flipper wings, short legs with broad webbed feet, a short pointed tail. Faces -Y; parts pivot at joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('snow_slider', 'enemy', tex=(128, 128), budget=(300, 900))
DARK, BELLY, BEAK = '#2e3a4a', '#e8ecf0', '#e0a030'
b = P.part('body', 'fur', DARK, island=(56, 56), length=1.2, round_=.35, grad=.1, dense=1.0, pivot=(0, 0, .4))
lathe(b, [(.05, .0), (.08, .16, .15), (.22, .25, .23), (.42, .26, .24), (.62, .2, .19), (.74, .15, .15), (.86, .16, .16), (.98, .12, .12), (1.04, 0)], n=10)
bl = P.part('belly', Sheet(grad=.2, noise=.08, round_=.3).line(0, .5, 1, .5, -.08, 1), BELLY, parent='body', pivot=(0, -.2, .4), island=(30, 40))
pts = lambda z, r, ry: [Vector((r * math.sin(a), -ry * math.cos(a) - .012, z)) for a in [math.radians(x) for x in range(-60, 61, 30)]]
skin(bl, [pts(.1, .16, .15), pts(.22, .25, .23), pts(.42, .26, .24), pts(.62, .2, .19), pts(.74, .15, .15), pts(.84, .155, .155)], FULL, closed=False)
bk = P.part('beak', Sheet(grad=.3, noise=.06, round_=.3).line(0, .5, 1, .5, -.3, 1), BEAK, parent='body', pivot=(0, -.15, .86), island=(14, 16))
tube(bk, [((0, -.14, .88), .05, .04), ((0, -.24, .86), .035, .028), ((0, -.33, .83), .015, .012), ((0, -.35, .8), 0)], n=5, up=(0, 0, 1))
eyes(P, 'body', [(sg * .075, -.135, .93) for sg in (-1, 1)], .022, normal=(.5, -1, .2), tint='#ffd23a', n=5)
cr = P.part('crest', Sheet(grad=.3, noise=.08), BEAK, parent='body', pivot=(0, 0, 1.0), island=(12, 16))
for x, y in ((0, -.02), (.04, .03), (-.04, .03)):
    tube(cr, [((x, y, .99), .02, .012), ((x * 2, y + .06, 1.12), .012, .008), ((x * 2.5, y + .12, 1.16), 0)], n=4)
fl = P.part('flipper_L', 'fur', DARK, parent='body', pivot=(.24, 0, .6), island=(16, 26), length=1.0, round_=.3)
tube(fl, [((.24, 0, .62), .025, .07), ((.32, .0, .4), .02, .055), ((.36, .02, .22), 0)], n=4)
P.mirror('flipper_L', 'flipper_R')
ft = P.part('foot_L', Sheet(grad=.3, noise=.06, round_=.2), BEAK, parent='body', pivot=(.09, 0, .1), island=(16, 14))
tube(ft, [((.09, 0, .1), .035), ((.1, -.02, .03), .03)], n=5)
for k in (-1, 0, 1): tube(ft, [((.1, -.02, .02), .03, .012), ((.1 + k * .05, -.16, .01), 0)], n=4, up=(0, 0, 1))
P.mirror('foot_L', 'foot_R')
tl = P.part('tail', 'fur', DARK, parent='body', pivot=(0, .2, .18), island=(10, 12), length=1.0)
tube(tl, [((0, .2, .2), .06, .02), ((0, .32, .1), 0)], n=4, up=(0, 0, 1))
P.finish(describe='snow slider, stout flightless snow bird that slides on its belly, upright egg-shaped body with a round head, spiky three-feather crest, pale belly patch, long hooked beak, small glowing eyes, stiff flipper wings, broad webbed feet, short pointed tail',
         tags=['penguin', 'bird', 'snow bird', 'slider', 'animal', 'snow', 'ice', 'winter', 'arctic', 'monster', 'enemy'], solid=[.5, 1.1, .5],
         made_for='snow and ice levels: a belly-sliding rammer', rig='rigid_parts')
