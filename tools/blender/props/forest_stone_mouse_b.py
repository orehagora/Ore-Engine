# Forest stone mouse, version b (palm at -Y, buttons and cable at +Y, as forest_stone_mouse): a pale chiselled stone
# body with uneven hard facets (no smooth shading), two button plates split by a real groove and a cross seam, a moss
# skin over the palm end and lower rear flanks (proud of the stone, so it reads in grey too), and a thick black wire
# that leaves the groove and arcs off to one side on the desk. Built from hand-written cross-sections only.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

# y, half width, height, groove depth: rear cap .. hump a little behind the middle .. blunt, wide front
ST = [(-.055, .020, .014, 0), (-.047, .029, .026, 0), (-.031, .034, .035, 0), (-.010, .035, .039, 0),
      (.012, .034, .036, .004), (.033, .033, .030, .005), (.049, .029, .021, .004), (.056, .023, .012, 0)]
SEAM = 4      # ring where the buttons end (cross seam)


def sec(w, h, g, rnd):
    """Chiselled section, 13 points: foot pair, then round the side, a 3-point groove at the top centre."""
    P = [(-.86 * w, 0), (.86 * w, 0), (w, .30 * h), (.95 * w, .63 * h), (.73 * w, .89 * h), (.36 * w, .99 * h),
         (.0035, h), (0, h - g), (-.0035, h), (-.36 * w, .99 * h), (-.73 * w, .89 * h), (-.95 * w, .63 * h), (-w, .30 * h)]
    J = lambda i: i in (2, 3, 4, 5, 9, 10, 11, 12)   # chipped stone: the side and shoulder corners wander a little
    return [(a * (1 + rnd.uniform(-.07, .05)), b * (1 + rnd.uniform(-.07, .04))) if J(i) else (a, b) for i, (a, b) in enumerate(P)]


def build(R):
    rnd = random.Random(23)
    secs = [(y, h, sec(w, h, g, rnd)) for y, w, h, g in ST]
    s = R.part('stone', '#927a6c', mat='rubber')   # plain grain base: the stone look is painted (no plastic sheen)
    s.loft([contour((0, y, 0), p, 'y') for y, h, p in secs], 'body', caps=(True, True), skip=(0,), dens=1.6)
    s.panels['body']['soft'] = False   # hard facets: chiselled rock, not a moulded shell

    m = R.part('moss', '#58521f')
    # moss skin: sections pushed 3 mm out from their own middle. Rear: palm cap, lower flanks and shoulders; then the
    # lowest flank facets on to the button seam (the facecam sees the front and flanks, not the palm end). The front
    # ring of each run tucks back into the stone with a ragged (alternating) edge.
    def skin(k, off, dy=0.0, rag=0.0):
        y, h, p = secs[k]; out = []
        for i, (a, b) in enumerate(p):
            d = Vector((a, 0, b - .4 * h)); d = d.normalized() if d.length > 1e-6 else Vector((0, 0, 1))
            q = Vector((a, 0, b)) + d * off; q.z = max(q.z, .0008)
            out.append(Vector((q.x, y + dy + (rag if i % 2 else -rag * .5), q.z)))
        return out
    m.loft([skin(0, .0032, -.0030), skin(1, .0034), skin(2, .0032)], 'pad', caps=(True, False), skip=(0, 4, 5, 6, 7, 8, 9), dens=1.3)
    m.loft([skin(2, .0032), skin(3, .0030), skin(4, .0008, -.002, .006)], 'flank', caps=(False, False), skip=tuple(i for i in range(13) if i not in (1, 2, 3, 10, 11, 12)), dens=1.3)

    c = R.part('cable', '#2a2a2c', mat='rubber')
    path = [(0, .046, .0165), (0, .060, .0135), (.001, .072, .008), (.006, .088, .004), (.018, .106, .0035),
            (.034, .120, .0035), (.052, .130, .0035), (.068, .134, .0035)]
    c.tube([(q, .0038, .0030) for q in path], 'wire', n=3, face=(0, 0, 1), caps=(False, True))


def paint(T):
    np = T.np; r = np.random.RandomState(11)

    def stone(cv, blk=3, lo=.86, hi=1.12):
        H, W = cv.h, cv.w; ys, xs = np.arange(H) // blk, np.arange(W) // blk
        B = r.uniform(lo, hi, (ys.max() + 1, xs.max() + 1)); cv.a[...] *= B[ys][:, xs]     # chunky mottle like the reference
        for _ in range(cv.a.size // 70): y, x = r.randint(0, H), r.randint(0, W); cv.a[y, x] *= r.choice([.74, .82, 1.14])  # pits and grains

    b = T('stone', 'body'); stone(b)
    c, rows = b.info['cols'], b.info['rows']; rs, rf = rows[SEAM], rows[-1]
    b.col(1).mul(.80); b.col(12).mul(.80)                       # the lowest facets in the stone's own shadow
    b.col(5, 8).mul(1.05)                                       # broad top catches the light
    b.sub(c[6], min(rs, rf), c[8], max(rs, rf)).mul(.38)        # the groove between the buttons: a dark slot
    b.hline(rs, .45, x0=c[1], x1=c[13], hi=1.15, px=1)          # cross seam where the buttons end, down both flanks
    for _ in range(7):                                          # a few chips: short dark cracks with a lit lip
        x0, y0 = r.uniform(.05, .95), r.uniform(.05, .95); dx, dy = r.uniform(-.08, .08), r.uniform(-.12, .12)
        b.line(x0, y0, x0 + dx, y0 + dy, .66); b.line(x0 + .01, y0, x0 + dx + .01, y0 + dy, 1.12)
    stone(T('stone', 'body_c'))

    for name in ('pad', 'pad_c', 'flank'):
        mv = T('moss', name).mat('fur', seed=8)
        for _ in range(mv.a.size // 9):                          # clumps: dark hollows and bright tips
            y, x = r.randint(0, mv.h), r.randint(0, mv.w); mv.a[y, x] *= r.choice([.72, .8, 1.18, 1.25])
    T('cable', 'wire').grad(1.1, .8)


prop('forest_stone_mouse_b', build, paint, tex=(128, 128), budget=(60, 300),
     describe='computer mouse chiselled from pale stone, faceted arched body with a flat foot, two buttons split by a groove and a cross seam, moss grown over the palm end and lower flanks, thick black wire arcing off the front, no mouse pad',
     tags=['mouse', 'computer', 'stone', 'rustic', 'forest', 'mossy', 'wired', 'desk', 'peripheral'], mount='surface')
made_for('forest_stone_mouse_b')
