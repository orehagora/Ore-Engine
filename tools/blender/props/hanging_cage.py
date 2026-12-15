# Hanging cage (gibbet): a round iron bird-cage shape of eight bars from a flat floor plate up to a domed top, two hoop
# bands, a small hinged door frame, hanging from a ring and a short chain. Bottom at 0 like every prop; tags: ceiling.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('hanging_cage', 'prop', tex=(64, 64), budget=(90, 170))
R, H = .45, 1.5
m = P.part('iron', 'metal', '#3a3634', island=(50, 50), streak=.3)
lathe(m, [(0, R * .9), (.07, R)], n=8, cap0=FULL)
for k in range(8):
    a = 2 * math.pi * (k + .5) / 8; d = Vector((math.cos(a), math.sin(a), 0))
    tube(m, [(d * R + Vector((0, 0, .06)), .018), (d * R + Vector((0, 0, H * .72)), .018), (Vector((0, 0, H + .02)), .018)], n=3)
for z in (.75,): lathe(m, [(z - .025, R * 1.02), (z + .025, R * 1.02)], n=8)
ch = P.part('chain', 'metal', '#5a5654', island=(14, 40), streak=.2)
for k in range(5):   # links as flat crossed plates, a quarter turn apart (round wire loops cost 36 triangles each)
    z = H + .04 + k * .14; a = (k % 2) * math.pi / 2; d = Vector((math.cos(a), math.sin(a), 0)) * .035
    flat(ch, [Vector((0, 0, z)) - d, Vector((0, 0, z)) + d, Vector((0, 0, z + .15)) + d, Vector((0, 0, z + .15)) - d])
P.finish(describe='hanging cage gibbet, round iron bird-cage of eight bars from a flat floor plate to a domed top, two hoop bands, hanging from a short chain',
         tags=['cage', 'gibbet', 'hanging', 'prison', 'horror', 'dungeon', 'dark fantasy', 'torture', 'ceiling'], solid=[.92, 2.2, .92],
         made_for='dungeons, gallows hills and dark fantasy towns: hang from a beam or ceiling by the chain top')
