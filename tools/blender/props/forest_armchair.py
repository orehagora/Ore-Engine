# Forest armchair (the sitter faces -Y): rough-hewn square posts and rails, the two back posts leaning back a little
# and standing above a tall moss cushion, flat arms on the front legs reaching past them, a thick puffed seat
# cushion over the front rail, a pale leaf emblem standing proud of the back cushion. Seat top about 0.51 m.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

X = .335          # post centre lines
LEAN = -4.0       # back posts and back cushion lean back (degrees about X through the back feet)


def build(R):
    w = R.part('wood', '#6a4321')
    back = rot('x', LEAN, about=(0, .25, 0))
    for k, s in enumerate((-1, 1)):
        beam(w, (s * X, .25, 0), back((s * X, .25, 1.13)), .085, .08, 'post', 11 + k, stations=3, taper=.88)
        beam(w, (s * X, -.27, 0), (s * X, -.27, .64), .078, .075, 'leg', 21 + k, stations=2, caps=(False, True))
        beam(w, (s * (X + .01), -.35, .665), (s * (X + .01), .31, .665), .10, .05, 'arm', 31 + k, stations=3)
        beam(w, (s * X, -.27, .36), (s * X, .26, .36), .05, .065, 'rail', 41 + k, stations=2, caps=(False, False), corners=4)
    beam(w, (-X, -.27, .37), (X, -.27, .37), .05, .075, 'rail', 61, stations=2, caps=(False, False))
    beam(w, (-X, .26, .36), (X, .26, .36), .05, .065, 'rail', 62, stations=2, caps=(False, False), corners=4)
    beam(w, (-X, -.27, .13), (X, -.27, .13), .04, .045, 'low', 63, stations=2, caps=(False, False), corners=4)

    c = R.part('cushion', '#374b1b')
    sec = pillow(.60, .11)                                            # seat: depth (y) x thickness (z)
    c.loft([contour((x, -.03, .455), [(a * k, b * k) for a, b in sec], 'x') for x, k in ((-.30, .84), (-.275, 1), (.275, 1), (.30, .84))], 'seat')
    sec = pillow(.11, .56, r=.35)                                     # back: thickness (y) x height (z)
    rings = [[back(q) for q in contour((x, .27, .80), [(a * k, b * (.93 + .07 * k)) for a, b in sec], 'x')] for x, k in ((-.293, .8), (-.27, 1), (.27, 1), (.293, .8))]
    c.loft(rings, 'back')

    lf = R.part('leaf', '#737a4a')                                    # emblem 1.4 cm proud of the cushion front (y .215)
    L, Wd, a = .33, .2, math.radians(36)
    def lp(u, v):  # u along the leaf (base -> tip), v across; turned so the tip points up and to the viewer's right
        return back((u * math.sin(a) + v * math.cos(a), .201, .80 + u * math.cos(a) - v * math.sin(a)))
    side = [(-L / 2 + L * t, Wd / 2 * math.sin(math.pi * t) ** .75) for t in (0, .14, .3, .5, .7, .86)]
    pts = [lp(u, v) for u, v in side] + [lp(L / 2, 0)] + [lp(u, -v) for u, v in reversed(side[1:])]
    lf.poly(pts, 'blade', out=(0, -1, 0), dens=3)
    lf.poly([lp(-L / 2 - .045, -.008), lp(-L / 2 + .01, -.006), lp(-L / 2 + .01, .006), lp(-L / 2 - .045, .008)], 'stem', out=(0, -1, 0))


def paint(T):
    np = T.np
    for n in ('post', 'leg', 'arm', 'rail', 'low'):
        p = T('wood', n)
        for k, x in enumerate((.17, .43, .71, .9)): p.vline(x, .8 if k % 2 else .86)          # hewn facet edges and cracks
        p.dot(.3, .35, 1.6, .7); p.dot(.75, .7, 1.2, .74)                                      # knots
    for n in ('seat', 'back'):
        q = T('cushion', n); q.mat('fur', seed=5 + len(n), level=1.0)
        r = np.random.RandomState(len(n)); a = q.a
        for _ in range(a.size // 40):                                                          # moss speckle
            y, x = r.randint(0, a.shape[0]), r.randint(0, a.shape[1]); a[y, x] *= r.choice([.9, 1.07])
        q.grad(1.06, .9)
    b = T('leaf', 'blade'); b.mat('glow', seed=2, level=1.05)                                 # an even pale fill, light middle
    b.line(.08, .92, .92, .08, .45); b.line(.1, .92, .92, .1, .55)   # 2 px midrib                                                             # midrib, stem corner to tip
    for t in (.3, .5, .7): b.line(t, 1 - t, t - .1, .62 - t + .3, .72); b.line(t, 1 - t, t + .2, 1 - t + .1, .72)


prop('forest_armchair', build, paint, tex=(128, 128), budget=(150, 420),
     describe='rustic armchair, rough-hewn square posts and rails, back posts rising above a tall padded back cushion, flat arms on the front legs, thick puffed seat cushion, leaf emblem on the back',
     tags=['chair', 'armchair', 'wooden chair', 'rustic', 'forest', 'treehouse', 'cushion', 'seat', 'streamer', 'desk'])
made_for('forest_armchair')
