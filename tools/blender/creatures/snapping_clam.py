# Snapping clam: a giant clam lying on the sea floor, two heavy thick domed ribbed shells with scalloped rims hinged at the
# back, the top shell (its own part, pivot on the hinge) gaping open, rows of jagged pale teeth along both rims, a
# fleshy frilled mantle inside with a glowing pearl, two small eyes on stalks peeking over the lower rim.
# Faces -Y. The open lid can snap shut by turning on its hinge.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('snapping_clam', 'enemy', tex=(128, 128), budget=(300, 900))
SHELL, FLESH, TOOTH = '#8a7a9a', '#c86a7a', '#ece6d4'
H = Vector((0, .38, .3))   # hinge at the back
ridges = Sheet(grad=.3, noise=.08, round_=.1)
for k in range(1, 10): ridges.line(k / 10, 0, k / 10, 1, -.35, 1.5)
ridges.line(0, .97, 1, .97, .2, 1.5)
N = 10
def shell(p, z0, sgn, lift=0.0, depth=.26, th=.035):
    """a thick cup: domed ribbed outer surface, inner surface a shell-thickness inside, a rim strip joining them at
    the scalloped edge; zero depth at the rim so the two shells close on each other"""
    def ring(t, k_r, k_d):
        out = []
        for k in range(N + 1):
            a = math.radians(-75 + 150 * k / N); rib = 1.04 if k % 2 else 1.0; sc = (1.07 if k % 2 else .97) if t == 1.0 else 1.0
            r = (.04 + .5 * t) * k_r * rib * sc; dep = depth * math.sin(math.pi * (.12 + .88 * t)) * (1 - .35 * abs(math.sin(a))) * k_d
            out.append(Vector((math.sin(a) * r * 1.1, H.y - math.cos(a) * r, z0 + sgn * dep)))
        return out
    T = (0, .2, .4, .6, .8, 1.0)
    outer = [ring(t, 1, 1) for t in T]
    inner = [[q + Vector((0, 0, -sgn * th)) for q in r_] for r_ in [ring(t, .94, .78) for t in T]]
    inner[-1] = [o + (Vector((0, H.y, z0)) - o).normalized() * th * .8 * Vector((1, 1, 0)).length for o in outer[-1]]
    if sgn > 0: skin(p, outer, FULL, closed=False); skin(p, [r_[::-1] for r_ in inner], FULL, closed=False); skin(p, [outer[-1][::-1], inner[-1][::-1]], FULL, closed=False)
    else: skin(p, [r_[::-1] for r_ in outer], FULL, closed=False); skin(p, inner, FULL, closed=False); skin(p, [outer[-1], inner[-1]], FULL, closed=False)
    for e in (0, N):   # close the two side ends between outer and inner
        skin(p, [[r_[e] for r_ in outer], [r_[e] for r_ in inner]], FULL, closed=False); skin(p, [[r_[e] for r_ in inner], [r_[e] for r_ in outer]], FULL, closed=False)
    return outer[-1]
lo = P.part('shell_bottom', ridges, SHELL, pivot=H, island=(50, 40))
rim_lo = shell(lo, .3, -1, depth=.28)
lid = P.part('lid', ridges, SHELL, parent='shell_bottom', pivot=H, island=(50, 40))
rim_hi = shell(lid, .3, 1, depth=.22)
fl = P.part('flesh', Sheet(grad=.3, noise=.12, round_=.3).line(0, .5, 1, .5, -.2, 1).line(0, .75, 1, .75, -.2, 1), FLESH, parent='shell_bottom', pivot=(0, .1, .22), island=(30, 24))
ball(fl, (0, .07, .27), .3, .28, .09, n=10, rows=3, a0=-20, a1=90, mul=lambda j: [1.0, .9] * 5)
pr = P.part('glow_pearl', Sheet(grad=.3, noise=.04).ell(.2, .5, .5, .85, .3), '#f0f0ff', parent='flesh', pivot=(0, .1, .3), island=(10, 10), edge=0)
ball(pr, (0, .05, .41), .07, n=7, rows=4)
for nm, par, rim, dz in (('teeth', 'shell_bottom', rim_lo, 1), ('teeth_lid', 'lid', rim_hi, -1)):
    t = P.part(nm, 'bone', TOOTH, parent=par, pivot=H, island=(10, 8), cracks=0, share=('teeth' if nm == 'teeth_lid' else None))
    P.tints[nm] = TOOTH
    for q in rim[1:-1]:
        tube(t, [(q + Vector((0, .02, 0)), .018), (q + Vector((0, .0, dz * .08)), 0)], n=3)
es = P.part('eyestalks', Sheet(grad=.3, noise=.08, round_=.3), FLESH, parent='flesh', pivot=(0, -.2, .25), island=(10, 12))
ey = P.part('eyes', Sheet(grad=.4, noise=.04).ell(.25, .55, .5, .8, .35), '#1c1614', parent='eyestalks', pivot=(0, -.2, .25), island=(8, 8))
for sg in (-1, 1):
    tube(es, [((sg * .12, -.18, .3), .025), ((sg * .14, -.26, .44), .018)], n=4)
    ball(ey, (sg * .14, -.27, .47), .035, n=6, rows=3)
P.K.pose_part('lid', -24)
P.finish(describe='snapping clam, giant clam with two heavy thick domed ribbed shells with scalloped rims hinged at the back, the top shell gaping open, rows of jagged teeth along both rims, fleshy frilled mantle with a glowing pearl, two small eyes on stalks',
         tags=['clam', 'snapping clam', 'shell', 'mimic', 'shellfish', 'sea', 'ocean', 'beach', 'underwater', 'stationary', 'trap', 'monster', 'enemy'], solid=[1.1, .7, 1.0],
         made_for='beach, sea-floor and underwater levels: a snapping trap that guards a pearl', rig='rigid_parts', offcentre=True)
