# Wall vent: a square steel frame with angled louvre slats over a dark duct.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('wall_vent', 'prop', tex=(64, 64), budget=(40, 170))
f = P.part('frame', 'metal', '#8a8e92', island=(30, 30), streak=.2)
for z in (.04, .76): beam(f, (-.4, -.04, z), (.4, -.04, z), .08, .08)
for x in (-.36, .36): beam(f, (x, -.04, .08), (x, -.04, .72), .08, .08, caps=(False, False))
l = P.part('louvres', 'metal', '#6a6e72', island=(30, 30), streak=.1)
d = P.part('dark', Sheet(grad=-.4, noise=.05), '#1a1c20', island=(10, 10), edge=0)
quad(d, [(-.32, .0, .08), (.32, .0, .08), (.32, .0, .72), (-.32, .0, .72)])
for k in range(6):
    z = .12 + k * .1
    quad(l, [(-.32, -.07, z), (.32, -.07, z), (.32, -.01, z + .08), (-.32, -.01, z + .08)])
P.finish(describe='wall vent, square steel frame with angled louvre slats over a dark duct',
         tags=['vent', 'air vent', 'duct', 'grille', 'wall', 'sci-fi', 'stealth', 'horror', 'industrial'], solid=None, made_for='walls of sci-fi, industrial and horror interiors: crawlspace entries')
