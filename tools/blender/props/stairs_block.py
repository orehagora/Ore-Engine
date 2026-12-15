# Stairs block: four stone steps, 2 m wide, rising 1 m over 1.6 m towards the back (+Y). You walk up from the front.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('stairs_block', tex=(64, 64), budget=(30, 170))
s = P.part('stone', 'blocks', '#8a8780', island=(60, 60), rows=4, cols=3)
WALL = (0, 0, 1, .7); TREAD = P.area('stone', (0, .7, 1, 1), 'blocks', rows=1, cols=3, bevel=.2)
N, RISE, RUN, X = 4, .25, .4, 1.0; Y0 = -N * RUN / 2
for i in range(N):
    y0, y1, z0, z1 = Y0 + i * RUN, Y0 + (i + 1) * RUN, i * RISE, (i + 1) * RISE
    quad(s, [(-X, y0, z1), (X, y0, z1), (X, y1, z1), (-X, y1, z1)], TREAD)                                        # tread
    proj(s, [(-X, y0, z0), (X, y0, z0), (X, y0, z1), (-X, y0, z1)], WALL, (-X, 0, X, 1))                           # riser
    for x in (-X, X): proj(s, [(x, y0, 0), (x, y1, 0), (x, y1, z1), (x, y0, z1)], WALL, (Y0, 0, -Y0, 1), axes=(1, 2))   # cheek
proj(s, [(-X, -Y0, 0), (X, -Y0, 0), (X, -Y0, 1), (-X, -Y0, 1)], WALL, (-X, 0, X, 1))
P.finish(describe='block of four stone steps, solid staircase two metres wide rising one metre toward the back', tags=['stairs', 'steps', 'staircase', 'stone', 'ramp', 'climb', 'dungeon', 'castle', 'temple', 'modular'],
         solid=[2, 1, 1.6], made_for='any level with height changes')
