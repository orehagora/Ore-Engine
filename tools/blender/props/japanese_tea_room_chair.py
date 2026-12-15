# Japanese tea room armchair (the sitter faces -Y): low square timber frame, flat board arms on the front legs, a back
# slab with cut top corners carrying a proud wave-pattern cushion panel, a puffed seat cushion. Seat top about 0.52 m.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

X0, X1 = .305, .365   # leg x range (each side)
BY = (.215, .275)     # back slab depth (y)


def build(R):
    w = R.part('wood', '#6a3a1c')
    for s in (-1, 1):
        xa, xb = sorted((s * X0, s * X1))
        w.box((xa, BY[0] + .005, 0), (xb, BY[1] - .005, .485), 'bleg', faces='lfrb')          # top hidden in the slab
        w.box((xa, -.27, 0), (xb, -.21, .64), 'fleg', faces='lfrbt')
        xa2, xb2 = sorted((s * (X0 - .015), s * (X1 + .025)))
        w.box((xa2, -.33, .64), (xb2, .23, .685), 'arm')                                        # flat board arm, front overhang
        w.box((xa + .005, -.21, .36), (xb - .005, BY[0] + .005, .43), 'srail', faces='lrtu')
    w.box((-X0, -.27, .36), (X0, -.215, .43), 'frail', faces='fbtu')
    w.box((-X0, BY[0] + .005, .36), (X0, BY[1] - .005, .43), 'brail', faces='fbu')
    outer = [(-.37, .48), (.37, .48), (.37, .99), (.30, 1.07), (-.30, 1.07), (-.37, .99)]          # back slab: cut top corners
    w.loft([contour((0, y, 0), outer, 'y') for y in BY], 'slab', caps=('slab_f', 'slab_b'))

    c = R.part('cushion', '#4a5578')
    inner = [(-.29, .55), (.29, .55), (.29, .955), (.245, 1.005), (-.245, 1.005), (-.29, .955)]
    c.loft([contour((0, y, 0), inner, 'y') for y in (BY[0] - .035, BY[0] + .01)], 'back', caps=('wave', False))
    sec = pillow(.50, .10)                                             # seat: depth (y) x thickness (z)
    c.loft([contour((x, -.01, .47), [(a * k, b * k) for a, b in sec], 'x') for x, k in ((-.30, .86), (-.285, 1), (.285, 1), (.30, .86))], 'seat', caps=('seat_c', 'seat_c'))


def paint(T):
    for n in ('bleg', 'fleg', 'arm', 'srail', 'frail', 'brail', 'slab', 'slab_f'):
        if T.has('wood', n):
            p = T('wood', n); p.vline(.5, .9)
    sf = T('wood', 'slab_f'); sf.frame(.06, .06, .94, .94, m=.7)                                 # shadow round the panel
    for n in ('wave', 'seat'):                                                                  # seigaiha-style overlapping arcs
        q = T('cushion', n); q.mat('fabric', seed=4, level=.95)
        rr = max(3.0, q.w / 7.0); ny = int(q.h / (rr * .55)) + 2; nx = int(q.w / (rr * 2)) + 2
        for j in range(ny):
            for i in range(nx):
                x = (i * 2 * rr + (rr if j % 2 else 0)) / max(q.w - 1, 1); y = (j * rr * .55) / max(q.h - 1, 1)
                q.ring(x, y, rr * .95, .62, 1.2); q.ring(x, y, rr * .5, .78, 1.0)
        q.grad(1.08, .9)
    T('cushion', 'seat').grad(1.05, .88)


prop('japanese_tea_room_chair', build, paint, tex=(128, 128), budget=(120, 320),
     describe='low wooden armchair, square timber legs and rails, flat board arms on the front legs, back slab with cut top corners holding a framed cushion panel, puffed seat cushion',
     tags=['chair', 'armchair', 'wooden chair', 'japanese', 'tea room', 'cushion', 'seat', 'streamer', 'desk'])
made_for('japanese_tea_room_chair', 'japanese tea room streaming room')
