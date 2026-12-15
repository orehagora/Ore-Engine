# Forest treehouse room: a clump of three red spotted toadstools on a low moss mound (the red spotted mushrooms of
# room_forest.png, grown big on the floor), a few ivy leaves round the foot.
import sys, os, random; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_common import *


def build(R):
    rnd = random.Random(23)
    m = R.part('moss', '#3e5a22', mat='leaf')
    m.loft([ucontour((0, -.02, 0), .42, .3, 9, rnd, .12), ucontour((0, -.02, .05), .32, .22, 9, rnd, .12), ucontour((0, -.02, .09), .14, .1, 9, rnd, .1)], 'mound', caps=(False, True))
    st = R.part('stem', '#ddd4c2', mat='ceramic'); cap = R.part('cap', '#b02c24', mat='ceramic'); sp = R.part('spots', '#efe6d2', mat='ceramic')
    toadstool(st, cap, sp, (-.04, .04, .05), .48, .25, rnd, lean=(-.03, .02), n=8, name='big')
    toadstool(st, cap, sp, (.24, -.1, .03), .3, .15, rnd, lean=(.07, -.02), n=7, name='mid')
    toadstool(st, cap, sp, (-.26, -.16, .02), .17, .09, rnd, lean=(-.04, -.03), n=6, name='small')
    lf = R.part('leaf', '#3e6e26')
    for x, y, dx, dy in ((.1, -.22, .5, -1), (-.08, -.24, -.4, -1), (.36, .02, 1, -.2), (-.36, .05, -1, .1), (.05, .25, .2, 1)):
        leaf(lf, (x, y, .05), (dx, dy, 0), .16, .13, 'lf', lift=.35, tip_drop=.3)


def paint(T):
    for n in ('big', 'mid', 'small'): T('cap', n + '_cap').grad(1.14, .84); T('stem', n + '_stem').grad(1.05, .9)
    T('moss', 'mound').mul(.95)


prop('forest_toadstools', build, paint, tex=(128, 128), budget=(100, 340),
     describe='clump of three toadstool mushrooms of different heights, thick pale stems under domed spotted caps, on a low moss mound with leaves round the foot',
     tags=['mushroom', 'toadstool', 'fungus', 'forest', 'treehouse', 'nature', 'decoration'])

if IN_BLENDER:  # this prop belongs to the forest room, not the template
    f = os.path.join(PROJ, 'assets', 'props', 'forest_toadstools', 'forest_toadstools.json'); d = json.load(open(f)); d['made_for'] = 'forest treehouse room'
    json.dump(d, open(f, 'w'), indent=1)
