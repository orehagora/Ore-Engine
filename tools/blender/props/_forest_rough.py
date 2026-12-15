# Helpers for the forest-room props (forest_armchair, forest_plank_desk, forest_stone_keyboard, forest_stone_mouse,
# forest_wood_mug): hand-written cross-sections with seeded jitter, so hewn wood and stone come out uneven.
import math, random
from _room_common import *  # noqa  (prop, Vector in Blender)


def contour(c, pts, axis='z'):
    """A cross-section: 2D points (a, b) placed round centre c in the plane square to `axis` (x: (y, z), y: (x, z), z: (x, y))."""
    out = []
    for a, b in pts:
        if axis == 'x': out.append(Vector((c[0], c[1] + a, c[2] + b)))
        elif axis == 'y': out.append(Vector((c[0] + a, c[1], c[2] + b)))
        else: out.append(Vector((c[0] + a, c[1] + b, c[2])))
    return out


def hewn(w, d, rnd, j=.18, cham=.22, corners=8):
    """Rough-hewn beam section: w x d with uneven chamfers (8 corners) or a skewed 4-corner one, jittered by j."""
    hw, hd = w / 2, d / 2; cw, cd = hw * cham, hd * cham
    if corners == 4: return [(a * hw + rnd.uniform(-j, j) * hw * .4, b * hd + rnd.uniform(-j, j) * hd * .4) for a, b in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
    base = [(-hw, -hd + cd), (-hw + cw, -hd), (hw - cw, -hd), (hw, -hd + cd), (hw, hd - cd), (hw - cw, hd), (-hw + cw, hd), (-hw, hd - cd)]
    return [(a + rnd.uniform(-j, j) * cw, b + rnd.uniform(-j, j) * cd) for a, b in base]


def beam(pt, a, b, w, d, name, seed, stations=3, axis=None, caps=(True, True), taper=1.0, corners=8, **hints):
    """A hewn beam from point a to point b (straight, axis-aligned): `stations` jittered sections."""
    a, b = Vector(a), Vector(b); t = b - a
    ax = axis or ('xyz'[max(range(3), key=lambda i: abs(t[i]))])
    rnd = random.Random(seed); rings = []
    for k in range(stations):
        f = k / (stations - 1); c = a + t * f; s = 1 + (taper - 1) * f
        sec = hewn(w * s, d * s, rnd, corners=corners)
        rings.append(contour(c, sec, ax))  # w runs along the first other axis (z-beam: x, x-beam: y, y-beam: x)
    pt.loft(rings, name, caps=caps, **hints)
    return pt


def pillow(w, h, rnd=None, r=.28, j=0.0):
    """Cushion section w x h (2D), 8 corners with rounded (cut) corners; slightly puffed middle of each side."""
    hw, hh = w / 2, h / 2; cw, ch = hw * r, hh * r * 1.6
    pts = [(-hw, -hh + ch), (-hw + cw, -hh), (hw - cw, -hh), (hw, -hh + ch), (hw, hh - ch), (hw - cw, hh), (-hw + cw, hh), (-hw, hh - ch)]
    if rnd: pts = [(a + rnd.uniform(-j, j) * w, b + rnd.uniform(-j, j) * h) for a, b in pts]
    return pts


def lump(pt, c, rx, ry, h, name, seed, n=6, tilt=None):
    """A low irregular mound (moss pad) on a surface at centre c: a jittered ring and a lifted, smaller top ring."""
    rnd = random.Random(seed); c = Vector(c)
    base = [c + Vector((math.cos(2 * math.pi * k / n) * rx * rnd.uniform(.75, 1.15), math.sin(2 * math.pi * k / n) * ry * rnd.uniform(.75, 1.15), -.002)) for k in range(n)]
    top = [c + (q - c) * .55 + Vector((0, 0, h * rnd.uniform(.8, 1.1))) for q in base]
    if tilt: base, top = [tilt(q) for q in base], [tilt(q) for q in top]
    pt.loft([base, top], name, caps=(False, True))
    return pt


def made_for(name, text='forest treehouse streaming room'):
    """After prop(): the sidecar says which room the model was made for (prop() writes the template's line)."""
    if '--paint' in sys.argv: return
    p = os.path.join(PROJ, 'assets', 'props', name, name + '.json'); d = json.load(open(p)); d['made_for'] = text
    json.dump(d, open(p, 'w'), indent=1)
