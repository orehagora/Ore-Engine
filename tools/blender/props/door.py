import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *

HINGE = (-.44, 0, 0)


def build(R):
    f = R.part('frame', '#5a3a22', mat='wood')
    for sx in (-1, 1): f.box((sx * .51, -.06, 0), (sx * .44, .06, 2.09), 'jamb', faces='lfrbt')
    f.box((-.44, -.06, 2.02), (.44, .06, 2.09), 'header', faces='fbtu')
    R.part('wood', '#7a4a28', pivot=HINGE).box((-.435, -.02, .005), (.435, .02, 2.015), 'leaf')          # the leaf swings about its hinge edge
    k = R.part('metal', '#c0a040', pivot=HINGE, parent='wood')
    for sy in (-1, 1):                                           # a round knob on each side
        t = (0, sy, 0)
        k.loft([ring((.36, sy * .02, 1.0), .014, n=5, t=t), ring((.36, sy * .05, 1.0), .014, n=5, t=t), ring((.36, sy * .06, 1.0), .032, n=5, t=t), ring((.36, sy * .082, 1.0), .02, n=5, t=t)], 'knob', caps=(False, True))


def paint(T):
    s = T('wood', 'leaf')
    for k in 'fb':
        c = s.col(k)
        for x0, x1 in ((.1, .46), (.54, .9)):
            c.frame(x0, .05, x1, .42, m=.72, hi=1.12); c.frame(x0, .5, x1, .92, m=.72, hi=1.12)        # four sunk panels
    for k in 'fb': T('frame', 'jamb').col(k).vline(.5, .82, hi=1.08)


prop('door', build, paint, tex=(128, 128), budget=(40, 170),
     describe='hinged interior door in its frame, tall four-panel door leaf, round knob on both sides, two jambs and a header',
     tags=['door', 'doorway', 'frame', 'entrance', 'wall', 'room'])
