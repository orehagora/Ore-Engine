# Shared helpers for the "forest" treehouse room pieces (forest_treehouse, forest_vista, forest_lantern, ...).
# Same pipeline as _room_common (one file per prop, run by Blender, painted by system Python with --paint), plus:
#   * O(x, y, z): a point given in Ore room coordinates (x right, y up, z toward the camera) -> Blender (Z up, front -Y)
#   * jring / lump: irregular rings and lumpy blobs built from our own jittered rings (no ready-made shapes)
#   * colour paint: C(part, panel) returns a canvas whose .rgb(...) / .field(...) set colour; the texture is saved in
#     colour (tint #bcbcbc keeps it as painted). Grey light and grain still come from Tex.auto().
import sys, os, math, random, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import _room_common as RC
from _room_common import *  # noqa


def O(x, y, z):
    """Ore room point -> Blender point."""
    return (x, -z, y)


if RC.IN_BLENDER:
    from mathutils import Vector

    def jring(c, rx, ry=None, n=7, seed=0, amp=.12, t=(0, 0, 1), phase=.5, face=None, bias=None):
        """A ring like RC.ring but every corner pushed in or out at random by up to amp (fraction of the radius).
        bias(k, point) -> extra factor per corner (a flat back, a buttress)."""
        rnd = random.Random(seed); c = Vector(c); pts = RC.ring(c, rx, ry, n, t, 1.0, phase, face); out = []
        for k, p in enumerate(pts):
            f = 1 + rnd.uniform(-amp, amp)
            if bias: f *= bias(k, p)
            out.append(c + (p - c) * f)
        return out

    def lump(pt, c, rx, ry, rz, name, n=6, lats=3, seed=0, amp=.18, droop=0.0):
        """A lumpy closed blob (a leaf clump, a bush, a rock): rings at even latitude ANGLES (not heights, see kit
        rules) between a top tip and a bottom tip, each corner jittered. droop pulls the underside down in the middle."""
        rnd = random.Random(seed); c = Vector(c); rings = [[c + Vector((rnd.uniform(-.15, .15) * rx, rnd.uniform(-.15, .15) * ry, rz * (1 + rnd.uniform(-amp, amp) * .5)))]]
        for j in range(1, lats + 1):
            a = math.pi * j / (lats + 1); z = math.cos(a); r = math.sin(a)
            ring_ = []
            for k in range(n):
                b = 2 * math.pi * (k + .5 * (j % 2)) / n; f = 1 + rnd.uniform(-amp, amp)
                ring_.append(c + Vector((math.cos(b) * rx * r * f, math.sin(b) * ry * r * f, rz * z * (1 + rnd.uniform(-amp, amp) * .6) - droop * r)))
            rings.append(ring_)
        rings.append([c + Vector((0, 0, -rz * (1 - droop)))])
        pt.loft(rings, name, caps=(False, False)); return pt

    def leafcard(pt, base, tip, width, name, out=(0, -1, 0), bend=0.0):
        """One pointed leaf card (5 corners, a maple-ish lobed outline): base point, tip point, width across."""
        b, t = Vector(base), Vector(tip); ax = t - b; L = ax.length; ax.normalize(); o = Vector(out); side = ax.cross(o).normalized(); face_ = side.cross(ax).normalized()
        p = [b, b + ax * L * .35 + side * width * .5 + face_ * bend, b + ax * L * .62 + side * width * .22, t, b + ax * L * .62 - side * width * .22 + face_ * 0,
             b + ax * L * .35 - side * width * .5 + face_ * bend]
        pt.poly(p, name, uvs=[(.5, 0), (1, .35), (.72, .62), (.5, 1), (.28, .62), (0, .35)], out=out); return pt

    def lantern(R, k=1.0, rope=.32, sides=6, handle=False):
        """The treehouse's hanging wooden lantern: rope and iron ring on top, a flared wooden cap, corner posts round a
        glowing pane prism, a wide base plate with a knob under it. k scales the lantern body; rope is its length."""
        wood = R.part('wood', '#bcbcbc'); glow = R.part('glow_light', '#bcbcbc'); rp = R.part('rope', '#bcbcbc')
        z0 = 0.0; zb = z0 + .035 * k; zt = zb + .25 * k; rr = .118 * k
        wood.tube([((0, 0, z0 - .025 * k), 0, 0), ((0, 0, z0), .03 * k, .03 * k), ((0, 0, z0 + .004), .14 * k, .14 * k), ((0, 0, zb), .14 * k, .14 * k), ((0, 0, zb + .01 * k), .12 * k, .12 * k)],
                  'base', n=sides, caps=(False, True))
        glow.tube([((0, 0, zb), rr * .9, rr * .9), ((0, 0, (zb + zt) / 2), rr * .96, rr * .96), ((0, 0, zt), rr * .9, rr * .9)], 'panes', n=sides, caps=(False, False))
        for i in range(sides):
            a = 2 * math.pi * (i + .5) / sides + math.pi / 2; x, y = math.cos(a) * rr, math.sin(a) * rr
            wood.tube([((x, y, zb), .013 * k, .013 * k), ((x, y, zt), .013 * k, .013 * k)], 'post', n=4, caps=(False, False), grain='v')
        wood.tube([((0, 0, zt - .01 * k), .13 * k, .13 * k), ((0, 0, zt + .012 * k), .165 * k, .165 * k), ((0, 0, zt + .035 * k), .15 * k, .15 * k),
                   ((0, 0, zt + .1 * k), .055 * k, .055 * k), ((0, 0, zt + .13 * k), .03 * k, .03 * k), ((0, 0, zt + .16 * k), 0, 0)], 'cap', n=sides, caps=(True, False))
        top = zt + .15 * k
        if handle:   # a bent carry loop over the cap
            pts = [(-.07 * k, 0, top - .02 * k), (-.06 * k, 0, top + .06 * k), (0, 0, top + .09 * k), (.06 * k, 0, top + .06 * k), (.07 * k, 0, top - .02 * k)]
            rp.tube([(p, .008, .008) for p in pts], 'loop', n=3, caps=(False, False))
            top += .09 * k
        else:        # iron ring
            rp.tube([((0, 0, top), .018 * k, .018 * k), ((0, 0, top + .03 * k), .018 * k, .018 * k)], 'ring', n=4, caps=(True, True))
            top += .03 * k
        rp.tube([((0, 0, top), .009, .009), ((.004, 0, top + rope * .5), .009, .009), ((0, 0, top + rope), .009, .009)], 'rope', n=3, caps=(False, True), grain='v')
        return wood, glow, rp

    def placement(R):
        """Print where the item must stand in Ore so the model sits where it was drawn (call at the end of build)."""
        vs = [v for p in R.pts.values() for v in p.p.verts]
        lo = [min(v[i] for v in vs) for i in range(3)]; hi = [max(v[i] for v in vs) for i in range(3)]
        cx, cy, bz = (lo[0] + hi[0]) / 2, (lo[1] + hi[1]) / 2, lo[2]
        print('PLACE p = [%.3f, %.3f, %.3f]  (Ore; model origin = footprint centre, bottom)' % (cx, bz, -cy), flush=True)
        json.dump(dict(p=[round(cx, 3), round(bz, 3), round(-cy, 3)]), open(os.path.join(R.out, 'place.json'), 'w'))


def paint_lantern(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T.cv(part, name)
            if part == 'wood': c.rgb((84, 54, 30)).speckle([(56, 36, 20), (116, 78, 44)], .2, seed=3); c.hline(.5, .8)
            elif part == 'glow_light':   # warm amber panes, hottest in the middle of each pane, darker at the frame
                np = T.np; yy, xx = np.mgrid[0:c.h, 0:c.w]; v = yy / max(c.h - 1, 1); u = (xx / max(c.w - 1, 1) * 6) % 1
                hot = np.clip(1 - ((u - .5) * 1.6) ** 2 - ((v - .5) * 1.3) ** 2, 0, 1)[..., None]
                c.c[...] = np.array((150, 78, 22)) * (1 - hot) + np.array((206, 166, 86)) * hot
            elif part == 'rope': c.rgb((128, 104, 70)).speckle([(92, 74, 50)], .3, seed=4)


# ------------------------------------------------------------------------------------------------- colour paint
class CTex(RC.Tex):
    """Tex with a colour layer: texture = BASE-grey light x grain (auto + paint) x colour (0..255 per channel / 188)."""
    def __init__(s, out):
        super().__init__(out); np = s.np; s.C = np.full((s.H, s.W, 3), float(RC.BASE))
        s.lit = 1.0   # scale for every lit (non-glow) part: the room's sun + ambient light them about 1.5x

    def colour(s, part, panel, rgb):
        """Fill a whole panel's colour."""
        x, y, w, h = s.parts[part][panel]['rect']; s.C[y:y + h, x:x + w] = rgb; return s

    def cv(s, part, panel):
        q = s.parts[part][panel]; x, y, w, h = q['rect']; return CCv(s, x, y, w, h, q)

    def save(s):
        np = s.np; from PIL import Image
        for part, pans in s.parts.items():
            if part.startswith('glow'): continue
            for q in pans.values(): x, y, w, h = q['rect']; s.C[y:y + h, x:x + w] *= s.lit
        g = BASE_LIGHT = np.clip(s.M, .45, 1.35)[:, :, None] * s.C
        rgb = np.clip(g, 8, 250).astype(np.uint8)
        used = np.zeros((s.H, s.W), bool)
        for pans in s.parts.values():
            for q in pans.values(): x, y, w, h = q['rect']; used[y:y + h, x:x + w] = True
        lum = rgb[..., :3].mean(2)
        assert lum[used].std() > 5, 'texture is flat'
        Image.fromarray(rgb, 'RGB').save(os.path.join(s.out, 'texture.png'))
        print('PAINT ok (colour): mean %s, std %.1f' % (rgb[used].mean(0).round(), lum[used].std()))


class CCv(RC.Cv):
    """A canvas that can also set colour. Coordinates are fractions of the panel, (0, 0) = top-left."""
    @property
    def c(s): return s.T.C[s.y:s.y + s.h, s.x:s.x + s.w]

    def sub(s, x0, y0, x1, y1):
        X0, Y0 = s._x(x0), s._y(y0); return CCv(s.T, s.x + X0, s.y + Y0, max(s._x(x1) - X0, 1), max(s._y(y1) - Y0, 1), s.info)

    def rgb(s, col): s.c[...] = col; return s

    def vgrad(s, top, bottom):
        np = s.T.np; t = np.linspace(0, 1, s.h)[:, None, None]; s.c[...] = np.array(top) * (1 - t) + np.array(bottom) * t; return s

    def blotch(s, col, n=6, r=(.08, .2), seed=1, soft=.6, where=None):
        """Soft irregular patches of colour col (moss, lichen, light) mixed over what is there."""
        np = s.T.np; rs = np.random.RandomState(seed); yy, xx = np.mgrid[0:s.h, 0:s.w]; u = xx / max(s.w - 1, 1); v = yy / max(s.h - 1, 1)
        a = np.zeros((s.h, s.w))
        for _ in range(n):
            cx, cy = rs.rand(), rs.rand()
            if where: cx, cy = where(cx, cy)
            rr = rs.uniform(*r); asp = rs.uniform(.6, 1.6)
            d = ((u - cx) / rr) ** 2 * asp + ((v - cy) / rr) ** 2 / asp
            a = np.maximum(a, np.clip(1 - d, 0, 1))
        noise = RC._noise(s.w, s.h, max(2, s.w // 3), max(2, s.h // 3), seed + 9, .5)
        a = np.clip(a * noise * 1.6 - .2, 0, 1) ** soft
        s.c[...] = s.c * (1 - a[..., None]) + np.array(col) * a[..., None]; return s

    def speckle(s, cols, frac=.25, seed=2):
        """Per-texel speckle in a few tones (PS1 dither look)."""
        np = s.T.np; rs = np.random.RandomState(seed); m = rs.rand(s.h, s.w) < frac; k = rs.randint(0, len(cols), (s.h, s.w))
        for i, col in enumerate(cols): s.c[m & (k == i)] = col
        return s


def run(name, build, paint, **kw):
    """RC.prop with the colour texture."""
    if '--paint' in sys.argv:
        out = os.path.join(RC.PROJ, 'assets', '_build', name); T = CTex(out).auto()
        paint(T); T.save(); return
    RC.prop(name, build, None, **kw)
