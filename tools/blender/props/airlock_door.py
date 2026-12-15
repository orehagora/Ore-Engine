# Airlock door: a heavy round-cornered frame with hazard-striped jambs, two thick door leaves meeting in the middle (each
# its own part, slide them apart along X), a round viewport in each, a warning light above.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('airlock_door', 'level_piece', tex=(64, 64), budget=(90, 220))
f = P.part('frame', Sheet(grad=.3, noise=.05).poly([(0, 0), (.15, 0), (.6, 1), (.45, 1)], -.4).poly([(.3, 0), (.45, 0), (.9, 1), (.75, 1)], -.4), '#d8b030', island=(40, 40))
pbox(f, (-1.5, -.3, 0), (-1.1, .3, 3.0)); pbox(f, (1.1, -.3, 0), (1.5, .3, 3.0))
t = P.part('lintel', 'sheet', '#5a626c', island=(30, 14), grad=.2)
pbox(t, (-1.5, -.3, 2.6), (1.5, .3, 3.2))
for sg, nm in ((-1, 'door_L'), (1, 'door_R')):
    d = P.part(nm, Sheet(grad=.3, noise=.05).outline(.05, .03, .95, .97, -.25, 1).ell(.3, .55, .7, .8, -.5).line(.1, .3, .9, .3, -.2, 1) if sg < 0 else None, '#9aa2ac', pivot=(sg * .55, 0, 0), island=(30, 40), share=None if sg < 0 else 'door_L')
    pbox(d, (min(0, sg * 1.1), -.12, 0), (max(0, sg * 1.1), .12, 2.6), skip='t')
g = P.part('glow_warning', 'plain', '#ff4020', island=(10, 10), edge=0)
ball(g, (0, -.32, 3.0), .1, n=5, rows=2)
P.finish(describe='airlock door, heavy frame with hazard-striped jambs, two thick door leaves meeting in the middle, warning light above',
         tags=['airlock', 'door', 'sci-fi', 'spaceship', 'station', 'hatch', 'blast door', 'sliding door'], solid=None, made_for='sci-fi ships and stations: slide door_L and door_R apart along X')
