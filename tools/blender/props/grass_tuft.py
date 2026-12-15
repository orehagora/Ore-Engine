# Grass tuft: fourteen pointed blades fanning out from one root, each bent once.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('grass_tuft', tex=(32, 32), budget=(30, 170))
rnd = random.Random(9)
g = P.part('blade', 'blade', '#4f8a3a')
for k in range(14):
    a = 2 * math.pi * k / 14 + rnd.uniform(-.2, .2); lean = rnd.uniform(.05, .32) if k % 3 else rnd.uniform(0, .08); h = rnd.uniform(.3, .55) * (1.25 if k % 3 == 0 else 1)
    out = Vector((math.sin(a), math.cos(a), 0)); side = Vector((out.y, -out.x, 0)); w = rnd.uniform(.022, .034)
    b = out * rnd.uniform(.02, .07); m = b + out * lean * .35 + Vector((0, 0, h * .55)); t = b + out * lean + Vector((0, 0, h))
    R = (k % 4 / 4, 0, k % 4 / 4 + .25, 1)
    quad(g, [b - side * w, b + side * w, m + side * w * .8, m - side * w * .8], sub(R, 0, 0, 1, .55)); tri(g, [m - side * w * .8, m + side * w * .8, t], sub(R, 0, .55, 1, 1))
P.finish(describe='tuft of tall grass, pointed bent blades fanning out from one root', tags=['grass', 'tuft', 'weeds', 'blades', 'plant', 'meadow', 'ground cover', 'nature'],
         solid=None, made_for='walled garden template')
