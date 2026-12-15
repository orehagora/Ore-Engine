# Microphone stand: a tripod of three splayed legs with rubber feet, a tall two-section pole with a clutch collar, a
# boom arm angled up and forward from a knob joint with a counterweight on its back end, a handheld microphone in a
# clip at the front end, its round grille ball on top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('microphone_stand', 'prop', tex=(64, 64), budget=(150, 250))
m = P.part('metal', Sheet(grad=.2, noise=.05, round_=.35, streak=.2), '#26262a', island=(16, 60))
HUB = Vector((0, 0, .32))
for k in range(3):   # tripod legs
    a = 2 * math.pi * k / 3 + math.pi; d = Vector((math.sin(a), math.cos(a), 0))
    beam(m, HUB, d * .3 + Vector((0, 0, .012)), .024, .024, caps=(False, True))
lathe(m, [(.26, .026), (.36, .026), (.37, .017), (.95, .017), (1.0, .024), (1.01, .013), (1.38, .013)], n=6)
P0 = Vector((0, 0, 1.38)); D = Vector((0, -math.cos(math.radians(30)), math.sin(math.radians(30))))
tube(m, [(P0 + Vector((-.03, 0, 0)), .025), (P0 + Vector((.03, 0, 0)), .025)], n=6, up=(0, 1, 0), cap0=FULL, cap1=FULL)   # knob joint
tube(m, [(P0 - D * .2, .012), (P0 + D * .5, .012)], n=4)
ball(m, P0 - D * .24, .04, .04, .045, n=5, rows=3)                                                                    # counterweight
E = P0 + D * .5
mk = P.part('mic', Sheet(grad=.3, noise=.06, round_=.35).rect(0, .82, 1, .88, .25), '#1a1a1e', island=(14, 20))
tube(mk, [(E - D * .03, .018), (E + D * .1, .024), (E + D * .16, .03)], n=6, cap0=FULL)
gr = P.part('mesh', Sheet(grad=.2, noise=.04).grid(0, 0, 1, 1, 8, 5, .2, .5, .5), '#b0b4ba', island=(14, 14))
ball(gr, E + D * .185, .036, n=7, rows=4)
P.finish(describe='microphone stand, tripod of three splayed legs, tall two-section pole with a clutch collar, boom arm angled up and forward with a counterweight, handheld microphone in a clip with a round grille ball',
         tags=['microphone stand', 'mic stand', 'microphone', 'mic', 'boom', 'singing', 'karaoke', 'studio', 'streamer', 'floor'], solid=None, made_for='streamer room template', offcentre=True)
