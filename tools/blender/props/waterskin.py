# Waterskin pickup: a sagging leather bag, round belly low on one side and a neck rising to the other, the neck tied
# off with cord (two dangling ends) under a flared mouth, a flat strap arching from the neck over to the belly's side.
# Stitched seam and a patched tear are painted.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('waterskin', 'pickup', tex=(128, 128), budget=(90, 260))
# worn leather: darker toward the silhouette (u 0 = underside, .5 = top seen from the front), a lighter belly (front, u .25)
S = Sheet(grad=0, noise=.12).rect(0, 0, .12, 1, -.3).rect(.12, 0, .16, 1, -.15).rect(.34, 0, .38, 1, -.15).rect(.38, 0, .62, 1, -.3)
S.rect(.62, 0, 1, 1, -.15).rect(0, 0, 1, .1, -.25).rect(0, .82, 1, 1, -.15)                       # front u .25 lit, edges and ends darker
for e in ((.16, .12, .34, .52, .08), (.19, .18, .31, .44, .1), (.215, .24, .285, .36, .1)): S.ell(*e)   # small worn light patch on the belly
S.line(.095, .06, .105, .78, -.45, 1.6)                                       # shadow under the seam
S.line(.11, .06, .12, .78, -.32, 1)                                          # the seam along the lower edge
for k in range(9): S.line(.08, .08 + k * .085, .15, .11 + k * .085, .25, 1)   # its cross stitches
T_ = [(.2, .46), (.25, .43), (.28, .49), (.34, .45), (.31, .55), (.36, .62), (.29, .61), (.26, .7), (.23, .6), (.17, .58), (.22, .53)]
S.poly(T_, -.45)                                                               # a torn hole with a hard edge
for (x0, y0), (x1, y1) in zip(T_, T_[1:] + T_[:1]): S.line(x0, y0, x1, y1, .22, 1)   # the frayed lighter lip
for (x0, y0), (x1, y1) in zip(T_, T_[1:] + T_[:1]):                            # stitches pulling it shut
    mx, my = (x0 + x1) / 2, (y0 + y1) / 2; S.line(mx - .035, my - .03, mx + .035, my + .03, .32, 1.2)
b = P.part('hide', S, '#6a3e22', island=(70, 56))
rnd = random.Random(7); m = [1 + rnd.uniform(-.07, .07) for _ in range(7)]
class _Rec:   # collects the body's faces so the lit belly ones can go to their own lighter-tinted part
    faces = []
    def face(s, pts, uvs): s.faces.append(([Vector(q) for q in pts], uvs))


rec = _Rec()
tube(rec, [((-.23, 0, .05), 0), ((-.222, 0, .068), .085, .075), ((-.175, 0, .095), .155, .14), ((-.085, 0, .145), .195, .17), ((.005, 0, .215), .155, .135),
         ((.075, 0, .29), .075, .07), ((.11, 0, .35), .038, .036), ((.135, 0, .42), .032, .032), ((.15, 0, .46), .047, .044)], n=7, up=(0, 0, 1), mul=m, cap1=FULL)
def _nrm(q): return (q[1] - q[0]).cross(q[2] - q[0]).normalized()


pick = [f for f in rec.faces if len(f[0]) == 4 and sum((q.y for q in f[0]), 0) / 4 < -.09 and sum((q.z for q in f[0]), 0) / 4 < .22 and sum((q.x for q in f[0]), 0) / 4 < .02]
us = [uv[0] for _, u in pick for uv in u]; vs = [uv[1] for _, u in pick for uv in u]
U = lambda a: (a - min(us)) / (max(us) - min(us)); Vv = lambda a: (a - min(vs)) / (max(vs) - min(vs))


def _remap(op):   # the hide's seam, stitches, patch and shading redrawn in the belly island's own coordinates
    t = op[0]
    if t == 'p': return ['p', [[U(a), Vv(b)] for a, b in op[1]], op[2]]
    return [t, U(op[1]), Vv(op[2]), U(op[3]), Vv(op[4])] + list(op[5:])


SB = Sheet(grad=0, noise=.12); SB.ops = [_remap(o) for o in S.ops]
bly = P.part('belly', SB, '#7e4e2c', island=(40, 32))
for pts, uvs in rec.faces:
    if any(pts is f[0] for f in pick): bly.face(pts, [((u - min(us)) / (max(us) - min(us)), (v - min(vs)) / (max(vs) - min(vs))) for u, v in uvs])
    else: b.face(pts, uvs)
print('BELLY faces', len(pick), flush=True)
t = P.part('cord', 'rope', '#c8a070', island=(16, 10))
tube(t, [((.115, 0, .365), .04, .04), ((.123, 0, .39), .033, .033), ((.132, 0, .415), .04, .04)], n=7, up=(0, 0, 1))   # two wraps
tube(t, [((.135, -.035, .39), .007), ((.14, -.045, .35), .006), ((.146, -.05, .325), 0)], n=3)   # short hanging ends
tube(t, [((.152, -.03, .395), .007), ((.163, -.04, .36), .005), ((.17, -.045, .335), 0)], n=3)
st = P.part('strap', Sheet(grad=.1, noise=.1).rect(0, 0, .12, 1, -.2).rect(.88, 0, 1, 1, -.2), '#8a5a30', island=(10, 50))
A, C, E = Vector((.1, 0, .39)), Vector((-.1, 0, .64)), Vector((-.21, -.07, .19))   # a smooth sagging loop: a curve through 9 points
tube(st, [(A * (1 - t) ** 2 + C * 2 * t * (1 - t) + E * t * t, .021, .006) for t in (i / 8 for i in range(9))], n=4, up=(0, 1, 0))
rg = P.part('ring', 'metal', '#6a5a44', island=(10, 6))   # the small ring the strap is tied through on the body
nr = (E - Vector((-.085, 0, .145))).normalized(); ua = nr.cross(Vector((0, 0, 1))).normalized(); va = nr.cross(ua)   # flat against the body
tube(rg, [(E + nr * .01 + (ua * math.cos(a) + va * math.sin(a)) * .036, .008) for a in (2 * math.pi * i / 6 for i in range(7))], n=3)
P.finish(describe='waterskin, ragged sagging leather bag with a round belly, narrow neck tied off with cord under a flared mouth, flat carrying strap in a smooth loop, stitched seam along the lower edge, a stitched torn patch, a small ring where the strap meets the bag',
         tags=['waterskin', 'water', 'flask', 'canteen', 'bag', 'leather', 'drink', 'desert', 'nomad', 'survival', 'health', 'pickup'], solid=None,
         made_for='desert and survival levels: a water or stamina pickup', rig='none')
