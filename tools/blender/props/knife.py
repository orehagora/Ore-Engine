# Knife pickup: a small curved desert knife lying along X, edge down: a wide blade sweeping up to a raised point, a
# flat brass guard with flared ends, a cord-wrapped handle swelling in the middle and an eight-sided brass pommel cap.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('knife', 'pickup', tex=(64, 64), budget=(90, 170))
# blade: diamond section (edge below, spine above), centre line curving up to the point
# steel: dark to light along the blade, one bright line down the cutting edge (the edge corner is u = 0 / 1 of the
# diamond tube, the spine u = .5)
bl = P.part('blade', Sheet(grad=.1, noise=.04, streak=.04).rect(.33, 0, .67, 1, -.3).rect(0, 0, .09, 1, .5).rect(.91, 0, 1, 1, .5), '#a2a29e', island=(40, 20))
tube(bl, [((.0, 0, .0), .03, .007), ((.055, 0, .002), .034, .007), ((.11, 0, .014), .032, .006), ((.155, 0, .036), .025, .005),
          ((.195, 0, .066), .014, .004), ((.225, 0, .1), 0)], n=4, phase=0, up=(0, -1, 0), cap0=FULL)   # short broad curve: belly widest a third along
# guard: a flat upright bar across the blade root, its ends bending forward toward the blade
gd = P.part('guard', Sheet(grad=.3, noise=.05, round_=.3).rect(0, .45, 1, .55, .2), '#c8a040', island=(10, 24))
tube(gd, [((.018, 0, -.078), .009, .006), ((.008, 0, -.062), .015, .009), ((-.004, 0, -.03), .024, .016), ((-.006, 0, 0), .028, .018),
          ((-.004, 0, .03), .024, .016), ((.008, 0, .062), .015, .009), ((.018, 0, .078), .009, .006)], n=4, up=(1, 0, 0), cap0=FULL, cap1=FULL)
# handle: cord wrapping painted as crossing diagonal bands
S = Sheet(grad=.1, noise=.05)
for k in range(-2, 6):   # cord wrap: wide diagonal bands with a dark gap and a light top edge between them
    y = k * .2; S.poly([(0, y), (1, y + .3), (1, y + .36), (0, y + .06)], -.38).poly([(0, y + .06), (1, y + .36), (1, y + .39), (0, y + .09)], .18)
h = P.part('grip', S, '#8a3a24', island=(16, 24))
tube(h, [((-.012, 0, 0), .019, .017), ((-.06, 0, -.002), .026, .023), ((-.12, 0, -.004), .025, .022), ((-.16, 0, -.004), .019, .017)], n=6, up=(0, 0, 1))
pm = P.part('pommel', Sheet(grad=.4, noise=.05, round_=.3).ell(.25, .55, .5, .8, .25), '#c8a040', island=(12, 12))
ball(pm, (-.183, 0, -.004), .028, .028, .028, n=6, rows=4)
P.finish(describe='curved knife, short dagger with a short broad blade curving up to a fine point, crossguard with tapered curled ends, cord-wrapped handle, round ball pommel',
         tags=['knife', 'dagger', 'blade', 'weapon', 'melee', 'curved', 'desert', 'nomad', 'bandit', 'tool', 'collectible'], solid=None,
         made_for='any game: a small melee weapon or tool pickup; desert and nomad levels', rig='rigid_parts')
