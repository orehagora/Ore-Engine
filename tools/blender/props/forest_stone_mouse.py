# Forest stone mouse (palm at -Y, buttons and cable at +Y): a chunky grey arched body with a flat foot, two buttons
# split by a groove down the front half, a moss pad on the back, the wire snaking off the front. No pad under it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

ST = [(-.062, .021, .012), (-.044, .030, .028), (-.012, .035, .038), (.022, .032, .033), (.048, .026, .022), (.062, .017, .011)]  # y, half width, height


def sec(w, h, dip):
    return [(-.85 * w, 0), (.85 * w, 0), (w, .35 * h), (.72 * w, .82 * h), (.3 * w, .97 * h), (0, h - dip), (-.3 * w, .97 * h), (-.72 * w, .82 * h), (-w, .35 * h)]


def build(R):
    s = R.part('stone', '#6e675e')
    s.loft([contour((0, y, 0), sec(w, h, .006 if 0 < y < .06 else 0), 'y') for y, w, h in ST], 'body', caps=(True, True), dens=1.4)
    c = R.part('cable', '#2a2a2c')
    c.tube([((0, .058, .007), .0035, .0035), ((-.006, .1, .004), .0035, .0035), ((.018, .15, .004), .0035, .0035), ((.004, .21, .004), .0035, .0035)], 'wire', n=3, caps=(False, True))
    m = R.part('moss', '#4a5228')
    # moss grown over the palm end: the upper arc of the back sections, 2-3 mm proud, ragged front edge
    arc = lambda y, w, h, k, sh: [Vector((x * k, y + (sh if i % 2 else 0), z * k)) for i, (x, z) in enumerate(sec(w, h, 0)[2:])]
    m.loft([arc(-.0635, .0225, .013, 1.12, 0), arc(-.05, .029, .025, 1.07, 0), arc(-.036, .033, .033, 1.05, .007)], 'pad', caps=(False, False), skip=(6,))   # rear third only


def paint(T):
    b = T('stone', 'body'); r = T.np.random.RandomState(5)
    for _ in range(b.a.size // 22): y, x = r.randint(0, b.h), r.randint(0, b.w); b.a[y, x] *= r.choice([.84, 1.08])
    c = b.info['cols']; top_first = b.info['rows'][0] < b.info['rows'][-1]   # rows run from the first (palm) ring
    f0, f1 = (.5, 1) if top_first else (0, .5)            # the button half of the panel
    b.vline(c[5] - .01, .38, y0=f0, y1=f1, px=2)           # centre seam between the two buttons, over the groove
    b.hline(.5, .42, x0=c[2], x1=c[8], px=2)               # cross seam where the buttons end
    b.col(0).mul(.75)                                     # flat foot in shadow
    T('moss', 'pad').mat('fur', seed=8)


prop('forest_stone_mouse', build, paint, tex=(64, 64), budget=(60, 170),
     describe='computer mouse shaped from stone, chunky arched body with a flat foot, two buttons split by a groove, moss pad on the back, wire snaking off the front, no mouse pad',
     tags=['mouse', 'computer', 'stone', 'rustic', 'forest', 'mossy', 'wired', 'desk', 'peripheral'], mount='surface')
made_for('forest_stone_mouse')
