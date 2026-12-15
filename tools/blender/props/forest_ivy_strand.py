# Forest treehouse room: a hanging ivy strand (the ivy of room_forest.png that hangs down the trunks and off the
# bookshelf). A thin wavy stem 1.45 m long with ten big five-lobed (lobes 15-23 cm) (maple-like) leaves alternating left and right,
# all lying nearly flat in one plane so it sits against a trunk or drapes from a branch. Pivot at the TOP: the stem's
# hanging point is (0, 0, 0) and the strand hangs down to z = -1.45 (place p.y at the hanging height).
import sys, os, random; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_common import *

LEN = 1.45
LOBES = ((0, 1.0), (-48, .78), (48, .78), (-100, .5), (100, .5))   # (angle from the leaf's axis, length) of each lobe


def lobed_leaf(pt, c, axis_deg, L, rnd, name):
    """A five-lobed leaf round centre c in the XZ plane (facing -Y): each lobe a kite from the centre, its tip
    lifted 1.5-3 cm towards the viewer so the leaf is cupped, never a flat card."""
    c = Vector(c)
    for k, (a, f) in enumerate(LOBES):
        t = math.radians(axis_deg + a + rnd.uniform(-6, 6)); d = Vector((math.sin(t), 0, -math.cos(t)))
        sd = Vector((d.z, 0, -d.x)); r = L * f; w = r * .38
        tip = c + d * r + Vector((0, -rnd.uniform(.015, .03), 0)); mid = c + d * (r * .42)
        pt.poly([c, mid + sd * w + Vector((0, -.006, 0)), tip, mid - sd * w + Vector((0, -.006, 0))], name, out=(0, -1, 0))


def build(R):
    rnd = random.Random(41)
    s = R.part('stem', '#4a4426', mat='wood')
    path = [Vector((.05 * math.sin(k * 1.3) + .02 * k / 8, .0, -LEN * k / 9)) for k in range(10)]
    path[0] = Vector((0, 0, 0))
    s.loft([ucontour(p, .011, .011, 3, rnd, .1, t=(path[min(i + 1, 9)] - path[max(i - 1, 0)])) for i, p in enumerate(path)], 'stem', caps=(False, True))
    lf = R.part('leaf', '#3e4a1c')
    for i in range(10):
        p = path[i] + (path[min(i + 1, 9)] - path[i]) * .5; side = -1 if i % 2 else 1
        L = .23 - .08 * i / 9                           # big leaves at the top, smaller towards the tip
        c = p + Vector((side * L * .5, -.02 - .006 * i, -.03))
        s.loft([ucontour(p, .006, .006, 3, rnd, .1, t=(c - p)), ucontour(c, .005, .005, 3, rnd, .1, t=(c - p))], 'petiole', caps=(False, False))
        lobed_leaf(lf, c, side * rnd.uniform(35, 60), L, rnd, 'lf')


def paint(T):
    T('leaf', 'lf').grad(1.1, .85).vline(.5, .8)          # a darker vein down the middle of every lobe


def _top_pivot(R):
    """Footprint centre in x and y as usual, but the TOP of the strand at z = 0 (a hanging piece)."""
    R._centre_kit(); top = max(v.z for pt in R.pts.values() for v in pt.p.verts)
    for pt in R.pts.values():
        for v in pt.p.verts: v.z -= top
        pt.p.pivot.z -= top; pt.p._key = {}
if IN_BLENDER: Room._centre_kit, Room._centre = Room._centre, _top_pivot

prop('forest_ivy_strand', build, paint, tex=(128, 128), budget=(100, 260),
     describe='hanging ivy strand, a thin wavy stem about 1.45 m long with ten big five-lobed (lobes 15-23 cm) maple-like leaves alternating left and right, flat enough to hang against a trunk, pivot at the top',
     tags=['ivy', 'vine', 'hanging plant', 'leaves', 'creeper', 'forest', 'treehouse', 'nature'], mount='ceiling')

if IN_BLENDER:  # this prop belongs to the forest room, not the template
    f = os.path.join(PROJ, 'assets', 'props', 'forest_ivy_strand', 'forest_ivy_strand.json'); d = json.load(open(f)); d['made_for'] = 'forest treehouse room'
    d['pivot'] = 'top centre (hangs down to -%.2f m)' % d['size'][1]; json.dump(d, open(f, 'w'), indent=1)
    # the kit's export lifts the root node so the bottom sits at 0; drop that lift so the pivot stays at the top
    import struct
    for g in (os.path.join(PROJ, 'assets', 'props', 'forest_ivy_strand', 'forest_ivy_strand.glb'), os.path.join(PROJ, 'assets', '_build', 'forest_ivy_strand', 'forest_ivy_strand.glb')):
        b = open(g, 'rb').read(); n = struct.unpack('<I', b[12:16])[0]; js = json.loads(b[20:20 + n]); rest = b[20 + n:]
        for nd in js['nodes']:
            if nd.get('name') == 'forest_ivy_strand': nd['translation'] = [0, 0, 0]
        t = json.dumps(js, separators=(',', ':')).encode(); t += b' ' * (-len(t) % 4)
        out = struct.pack('<4sII', b'glTF', 2, 12 + 8 + len(t) + len(rest)) + struct.pack('<I4s', len(t), b'JSON') + t + rest
        open(g, 'wb').write(out)
    print('PIVOT top: root lift removed')
