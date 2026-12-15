# Ghost: a hooded sheet floating just off the ground, round domed head flowing down into a wide body that sweeps
# back like a tail, a hem of long hanging points, two stubby arms reaching forward, big dark eye hollows with
# glowing pupils and a round open mouth. Arms pivot at the shoulders; faces -Y.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('ghost', 'enemy', tex=(128, 64), budget=(300, 600))
SH = '#d8e4ee'; N = 12
b = P.part('body', 'fabric', SH, island=(70, 50), flatness=.3, strength=.9, ops=Sheet().rect(0, .9, 1, 1, -.22).ops)
# (z, radius, how far the ring sweeps back): the lower body trails behind like a tail
prof = [(1.2, 0, 0), (1.17, .12, 0), (1.09, .24, 0), (.97, .3, .01), (.84, .32, .03), (.68, .33, .07), (.52, .36, .13), (.38, .39, .2), (.27, .41, .27)]
rings = [[Vector((0, dy, z))] if r == 0 else hring((0, dy, z), r, r * .92, N) for z, r, dy in prof]
hem = [Vector((q.x * 1.12, q.y + .05, .04)) if k % 2 else Vector((q.x, q.y, .2)) for k, q in enumerate(hring((0, .3, 0), .41, .38, N))]   # long points and short notches
skin(b, rings + [hem], FULL)
# inside of the hem: a dark skirt so the open bottom does not show the sky
ins = P.part('inside', Sheet(grad=-.4, noise=.06), '#5a6878', parent='body', island=(30, 10))
skin(ins, [[q + (Vector((0, .27, .27)) - q) * .08 for q in rings[-1]], [Vector((0, .25, .4))]])
eye = P.part('eyes', Sheet(grad=.3, noise=.04).ell(.25, .25, .75, .75, -.15), '#20242e', parent='body', island=(16, 12), edge=0)
for sg in (-1, 1): disc(eye, (sg * .11, -.258, .93), .062, (sg * .32, -1, .12), n=7, ry=.085)
disc(eye, (0, -.252, .72), .055, (0, -1, .05), n=7, ry=.07)          # the round open mouth
g = P.part('glow_eyes', Sheet(grad=.3, noise=.04).ell(.2, .5, .5, .8, .3), '#7ff0ff', parent='body', island=(8, 8), edge=0)
for sg in (-1, 1): disc(g, (sg * .107, -.27, .915), .026, (sg * .32, -1, .12), n=5)
a = P.part('arm_L', 'fabric', SH, pivot=(.27, -.03, .72), parent='body', island=(20, 18), flatness=.4, strength=.8)
tube(a, [((.25, -.02, .74), .085, .08), ((.36, -.14, .66), .07, .065), ((.44, -.27, .63), .055, .05), ((.47, -.34, .64), 0)], n=6, cap0=FULL)
P.mirror('arm_L', 'arm_R')
P.finish(describe='ghost, hooded sheet with a round domed head flowing into a wide body that sweeps back like a tail, hem of long hanging points, stubby arms reaching forward, big dark eye hollows with glowing pupils, round open mouth',
         tags=['ghost', 'spirit', 'phantom', 'spooky', 'haunted', 'undead', 'floating', 'graveyard', 'monster', 'enemy'], solid=[.8, 1.2, .8],
         made_for='any level: a floating haunting enemy', rig='rigid_parts', offcentre=True)   # the tail sweeps back
