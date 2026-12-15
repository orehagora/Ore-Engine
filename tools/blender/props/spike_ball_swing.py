# Swinging spike ball: an iron ceiling bracket with a pivot, a chain of flat links, and a heavy iron ball covered in
# pyramid spikes at the bottom (pivot at the bracket: swing it about X). Bottom at 0; tags: ceiling.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('spike_ball_swing', 'prop', tex=(64, 64), budget=(90, 200))
H = 2.4
br = P.part('bracket', 'metal', '#3a3634', island=(20, 16), streak=.2)
pbox(br, (-.2, -.15, H - .1), (.2, .15, H))
ch = P.part('chain', 'metal', '#5a5654', pivot=(0, 0, H - .1), island=(14, 40), streak=.2)
for k in range(10):   # down to the top of the ball
    z = H - .25 - k * .15; a = (k % 2) * math.pi / 2; d = Vector((math.cos(a), math.sin(a), 0)) * .04
    flat(ch, [Vector((0, 0, z)) - d, Vector((0, 0, z)) + d, Vector((0, 0, z + .17)) + d, Vector((0, 0, z + .17)) - d])
b = P.part('ball', 'metal', '#4a4644', pivot=(0, 0, H - .1), island=(30, 30), streak=.3)
C = Vector((0, 0, .45)); ball(b, C, .3, n=6, rows=4)
sp = P.part('spikes', 'metal', '#8a8a8e', pivot=(0, 0, H - .1), island=(20, 20), streak=.1)
dirs = [Vector(v).normalized() for v in ((1, 0, 0), (-1, 0, 0), (0, 1, 0), (0, -1, 0), (0, 0, -1), (1, 1, 1), (-1, 1, 1), (1, -1, 1), (-1, -1, 1), (1, 1, -1), (-1, 1, -1), (1, -1, -1), (-1, -1, -1))]
for d in dirs: tube(sp, [(C + d * .26, .07), (C + d * .45, 0)], n=3)
P.finish(describe='swinging spike ball trap, iron ceiling bracket, chain of links and a heavy iron ball covered in pyramid spikes hanging at the bottom',
         tags=['spike ball', 'trap', 'hazard', 'swinging', 'mace', 'platformer', 'dungeon', 'ceiling', 'pendulum'], solid=[.9, .9, .9],
         made_for='platformer and dungeon levels: a pendulum hazard; swing the chain, ball and spikes parts about X at the bracket')
