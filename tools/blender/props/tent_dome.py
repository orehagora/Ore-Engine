# Dome tent: low rounded dome on an oval floor, two flexible poles crossing over the top in an X, a rain fly over the
# upper half, a D-shaped zipped door with its flap rolled up, a short porch awning over the door.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('tent_dome', 'level_piece', tex=(64, 64), budget=(90, 200))
RX, RY, H, n = 1.15, 1.3, 1.15, 8
ang = [0, 28, 55, 90]
ring = lambda a: hring((0, 0, H * math.sin(math.radians(a))), RX * math.cos(math.radians(a)), RY * math.cos(math.radians(a)), n, phase=0)
inner = P.part('inner', Sheet(grad=.2, noise=.12).line(0, .5, 1, .5, -.2, 1), '#d8c890', island=(60, 22))
skin(inner, [ring(0), ring(28)])
fly = P.part('fly', Sheet(grad=.4, noise=.12).grid(0, 0, 1, 1, 8, 1, -.1, .9, 1), '#3a7a5a', island=(60, 40))
skin(fly, [ring(27), ring(55), ring(80), [Vector((0, 0, H + .02))]])
d = P.part('door', Sheet(grad=.2, noise=.06).rect(.12, .05, .88, .85, -.55).line(.5, .05, .5, .85, .2, 1).rect(.1, .85, .9, 1, .15), '#2a2420', island=(20, 20), edge=0)
door = [Vector((x, -RY * .99 - .02, z)) for x, z in ((-.45, 0), (.45, 0), (.42, .45), (.28, .68), (0, .76), (-.28, .68), (-.42, .45))]
d.face(door, [(.5 + q.x / .95, q.z / .8) for q in door])
po = P.part('pole', 'metal', '#3a3c40', island=(12, 50), streak=.1)
for sg in (-1, 1):
    # the pole hugs the dome along a diagonal: elevation 0 -> 180 degrees from one foot over the top to the other
    pts = [(math.cos(e) * RX * 1.03 / math.sqrt(2), sg * math.cos(e) * RY * 1.03 / math.sqrt(2), H * 1.03 * math.sin(e)) for e in (math.pi * k / 6 for k in range(7))]
    tube(po, [(q, .025) for q in pts], n=3)
aw = P.part('awning', Sheet(grad=.3, noise=.1), '#3a7a5a', island=(20, 14))
quad(aw, [(-.6, -RY - .55, .62), (.6, -RY - .55, .62), (.55, -RY * .86, .9), (-.55, -RY * .86, .9)])
quad(aw, [(.6, -RY - .55, .62), (-.6, -RY - .55, .62), (-.55, -RY * .86, .9), (.55, -RY * .86, .9)])
for x in (-.6, .6): tube(po, [((x, -RY - .55, 0), .02), ((x, -RY - .55, .64), .02)], n=3)
P.finish(describe='dome tent, low rounded dome on an oval floor, two poles crossing over the top in an X, rain fly over the upper half, D-shaped zipped door, small porch awning on two poles',
         tags=['tent', 'dome tent', 'camping', 'camp', 'survival', 'shelter', 'wilderness', 'hiking', 'outdoor'], solid=[2.3, 1.2, 2.6],
         made_for='survival and camping levels: the player camp, a save or rest point')
