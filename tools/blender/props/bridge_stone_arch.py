# Stone arch bridge: a single round arch of voussoir stones over a stream, spandrel walls up to a level deck, low
# parapet walls with capping along both sides, abutment ends on the banks.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('bridge_stone_arch', 'level_piece', tex=(128, 64), budget=(120, 320))
L, HW, ZD, RA = 4.0, 1.3, 2.2, 2.4      # half length, half width, deck height, arch radius (springs at z = 0)
arc = [(-math.cos(t) * RA, math.sin(t) * RA * .75) for t in (math.pi * k / 8 for k in range(9))]
s = P.part('wall', 'blocks', '#8a8478', island=(110, 50), rows=5, cols=8)
for y, sg in ((-HW, -1), (HW, 1)):
    for (x0, z0), (x1, z1) in zip(arc, arc[1:]):          # spandrel: from each arch edge up to the deck
        pts = [(x0, y, z0), (x1, y, z1), (x1, y, ZD), (x0, y, ZD)]
        proj(s, pts if sg < 0 else pts[::-1], FULL, (-L, 0, L, ZD), (0, 2))
    for xa, xb in ((-L, -RA), (RA, L)):
        pts = [(xa, y, 0), (xb, y, 0), (xb, y, ZD), (xa, y, ZD)]; proj(s, pts if sg < 0 else pts[::-1], FULL, (-L, 0, L, ZD), (0, 2))
v = P.part('arch', 'blocks', '#9a948a', island=(60, 20), rows=1, cols=14)
for (x0, z0), (x1, z1) in zip(arc, arc[1:]): quad(v, [(x0, -HW, z0), (x1, -HW, z1), (x1, HW, z1), (x0, HW, z0)][::-1])
for sg in (-1, 1):   # voussoir ring standing proud on both faces
    for (x0, z0), (x1, z1) in zip(arc, arc[1:]):
        y = sg * (HW + .04); k0, k1 = 1.18, 1.18
        pts = [(x0, y, z0), (x1, y, z1), (x1 * k1, y, z1 * k1 + .05), (x0 * k0, y, z0 * k0 + .05)]; quad(v, pts if sg < 0 else pts[::-1])
d = P.part('deck', 'blocks', '#7a7670', island=(60, 20), rows=2, cols=8)
quad(d, [(-L, -HW, ZD), (L, -HW, ZD), (L, HW, ZD), (-L, HW, ZD)])
pp = P.part('parapet', 'blocks', '#9a948a', island=(80, 16), rows=1, cols=10)
for y in (-HW, HW - .25): pbox(pp, (-L, y, ZD), (L, y + .25, ZD + .7))
P.finish(describe='stone arch bridge, a single round arch of wedge stones over a stream, spandrel walls up to a level deck, low parapet walls on both sides, abutment ends on the banks',
         tags=['bridge', 'stone bridge', 'arch', 'river', 'crossing', 'town', 'village', 'rpg', 'medieval'], solid=None,
         made_for='RPG towns and countryside: crossing a stream or moat')
