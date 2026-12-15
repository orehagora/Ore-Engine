# Ice throne for the "ice cave" room: a chair cut from ice blocks. A seat block, a tall back slab (0.8 m wide, 2 m high)
# rising to a pointed, chipped top, two separate block armrests lower than the back with a gap to the seat, and a
# brown fur draped over the seat, hanging over its front edge in a ragged fringe. Seat 0.47 m, faces +z (Ore).
#   blender -b --factory-startup --python tools\blender\props\ice_cave_throne.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _ice_cave_common import *


def build(R):
    from mathutils import Vector
    ice = R.part('ice', '#4a6070'); fur = R.part('fur', '#7a5530')
    rnd = random.Random(3)

    def block(name, cx, cz, stations, seed, corners=None, tip=None):
        """Rings of a cut block: stations (y, half width, half depth, dx, dz); corners: front chamfer;
        tip: (x, y, z) offset of a chipped point that closes the top instead of a flat cap."""
        r = random.Random(seed); rings = []
        for y, hw, hd, dx, dz in stations:
            j = lambda: r.uniform(-.01, .01)
            pts = [(-hw, -hd), (-hw, hd), (hw, hd), (hw, -hd)] if not corners else \
                  [(-hw, -hd), (-hw, hd * corners), (-hw * corners, hd), (hw * corners, hd), (hw, hd * corners), (hw, -hd)]
            rings.append([Vector(O(cx + dx + x + j(), y + (j() if y > 0 else 0), cz + dz + z + j())) for x, z in pts])
        for a, b in zip(rings, rings[1:]): facets(ice, a, b, name, rnd)
        if tip:
            t = Vector(O(cx + tip[0], tip[1], cz + tip[2])); n = len(rings[-1])
            for i in range(n): ice.poly([rings[-1][i], rings[-1][(i + 1) % n], t], '%s%d' % (name, rnd.randrange(4)))
        else:
            ice.poly(rings[-1], name + '_top', out=(0, 0, 1))

    # seat block (the fur covers its top and front)
    block('seat', 0, .02, [(0, .31, .32, 0, 0), (.44, .32, .33, 0, 0)], 1, corners=.85)
    # back: 0.55 m wide, a little swell, chipped shoulders stepping in to an off-centre pointed top
    block('back', 0, -.28, [(.3, .385, .12, 0, 0), (1.35, .4, .13, 0, -.02), (1.6, .33, .12, .02, -.03), (1.82, .18, .1, -.025, -.035)], 2,
          corners=.7, tip=(.04, 2.06, -.04))
    # armrests: separate blocks, lower than the back, 7 cm clear of the seat so the seat shows between
    for s in (-1, 1):
        block('arm', s * .57, .0, [(0, .13, .32, 0, 0), (.62, .145, .34, s * .01, .01), (.72, .16, .35, s * .015, .02)], 7 + s)

    # fur: a sheet 2.5 cm over the seat, a band down the front and a ragged fringe of points below the seat edge
    y0, zf = .47, .375
    xs = [-.34, -.2, -.07, .07, .2, .34]
    top = [Vector(O(x, y0 + (.006 if 0 < i < 5 else 0), zf)) for i, x in enumerate(xs)]
    back = [Vector(O(x, y0, -.17 + (.025 if i % 2 else 0))) for i, x in enumerate(xs)]
    for i in range(5):
        fur.quad([top[i], top[i + 1], back[i + 1], back[i]], 'fur_top', out=(0, 0, 1))
    band = [Vector(O(x * 1.03, .36, zf + .01)) for x in xs]
    for i in range(5):
        fur.quad([band[i], band[i + 1], top[i + 1], top[i]], 'fur_band', out=(0, -1, 0))
        m = (band[i] + band[i + 1]) / 2; tip = Vector((m.x + rnd.uniform(-.03, .03), m.y - .008, .36 - rnd.uniform(.1, .17)))
        fur.poly([band[i], band[i + 1], tip], 'fur_tuft', uvs=[(0, 1), (1, 1), (.5, 0)], out=(0, -1, 0))
    for s in (-1, 1):   # the fur's sides hang over the seat's edges
        x = s * .34; a, b = Vector(O(x, y0, zf)), Vector(O(x, y0, -.17))
        fur.poly([a, b, Vector(O(x + s * .03, .32, -.08)), Vector(O(x + s * .03, .3, zf - .02))], 'fur_side', out=(s, 0, 0))


def paint(T):
    paint_ice(T, 'ice', .95)
    for n in T.parts['ice']:
        if n.endswith('_top'): T('ice', n).mul(1.08)
    r = T.np.random.RandomState(2)
    for n in T.parts['fur']:
        c = T('fur', n); c.a[...] = RC.material('fur', c.w, c.h, 5) * (1.0 if n == 'fur_top' else .85)
        for _ in range(max(4, c.w // 3)):   # hair strokes running down the fur
            x = r.rand(); c.vline(x, r.uniform(.75, .9), y0=r.uniform(0, .5), y1=1)
        if n == 'fur_tuft': c.grad(1.0, .7)


prop('ice_cave_throne', build, paint, tex=(128, 128), budget=(100, 300),
     describe='ice throne chair cut from blocks: seat block, tall narrow back slab rising to a pointed chipped top, two separate block armrests lower than the back, animal fur draped over the seat with a ragged fringe over the front',
     tags=['throne', 'chair', 'seat', 'ice', 'frozen', 'fur', 'armchair', 'block', 'cave', 'streamer'], mount='floor')
made_for('ice_cave_throne')
