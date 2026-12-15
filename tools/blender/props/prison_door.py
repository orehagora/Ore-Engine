# Prison bars door: a stone doorway frame, an iron-barred cell door with cross bands and a lock box (the door is its own
# part with its pivot on the hinge side).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('prison_door', 'level_piece', tex=(64, 64), budget=(90, 220))
s = P.part('frame', 'blocks', '#7a7670', island=(50, 40), rows=5, cols=3)
pbox(s, (-1.0, -.2, 0), (-.6, .2, 2.6)); pbox(s, (.6, -.2, 0), (1.0, .2, 2.6)); pbox(s, (-1.0, -.2, 2.2), (1.0, .2, 2.6))
d = P.part('door', 'metal', '#3a3634', pivot=(-.58, 0, 0), island=(40, 40), streak=.3)
for k in range(7): x = -.55 + k * .183; tube(d, [((x, 0, .02), .025), ((x, 0, 2.18), .025)], n=4)
for z in (.15, 1.1, 2.08): beam(d, (-.58, 0, z), (.58, 0, z), .1, .03)
l = P.part('lock', Sheet(grad=.2).ell(.4, .35, .6, .6, -.5).rect(.47, .2, .53, .45, -.5), '#5a5048', pivot=(-.58, 0, 0), island=(14, 14))
pbox(l, (.35, -.06, 1.0), (.55, .06, 1.25))
P.finish(describe='prison cell door, stone doorway frame with an iron-barred door, three cross bands, a lock box on the latch side',
         tags=['prison', 'cell', 'jail', 'bars', 'door', 'dungeon', 'gate', 'horror', 'castle'], solid=[2.0, 2.6, .4], made_for='dungeons and prisons; swing the door and lock parts about Z')
