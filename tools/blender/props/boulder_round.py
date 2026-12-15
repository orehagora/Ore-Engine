# Rolling boulder: a big near-round rock ball, faceted and a little lumpy, with a few deep cracks, for rolling down a
# slope at the player (its origin is at the bottom; roll it about its centre at half its height).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('boulder_round', 'prop', tex=(64, 64), budget=(90, 170))
rk = P.part('rock', 'ramp', '#8a8478', island=(50, 26), edge=0); rnd = random.Random(17)
R = .9; C = (0, 0, R); rings = [[Vector((0, 0, 0))]]
for j in range(1, 6):
    a = math.radians(-90 + 180 * j / 6)
    rings.append(jring((0, 0, R + R * math.sin(a)), R * math.cos(a), R * math.cos(a), 9, rnd, .09, .04, phase=j * .5))
rings.append([Vector((0, 0, 2 * R))])
lskin(rk, rings, C, 5, jit=1)
P.finish(describe='rolling boulder, big near-round faceted rock ball, a little lumpy, for rolling down slopes',
         tags=['boulder', 'rock', 'ball', 'rolling', 'trap', 'platformer', 'hazard', 'adventure', 'temple'], solid=[1.8, 1.8, 1.8],
         made_for='platformer and adventure levels: a hazard that rolls down a slope')
