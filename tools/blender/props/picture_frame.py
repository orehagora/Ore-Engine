import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *

CZ = .20
Q = lambda hw, hh, y: [(-hw, y, CZ - hh), (-hw, y, CZ + hh), (hw, y, CZ + hh), (hw, y, CZ - hh)]     # a rectangle facing the room


def build(R):                                                    # hangs on a wall: the back (+Y) is the wall side
    R.part('wood', '#6a4426').loft([Q(.25, .20, .02), Q(.25, .20, -.015), Q(.215, .165, -.024), Q(.195, .145, -.004)], 'moulding', caps=(True, False))   # stepped moulding
    R.part('mount', '#e8e0d0', mat='card').loft([Q(.195, .145, -.004), Q(.15, .10, -.004)], 'mount', caps=(False, False))
    R.part('picture', '#6a70c0', mat='card').quad([(-.15, -.0038, CZ - .10), (.15, -.0038, CZ - .10), (.15, -.0038, CZ + .10), (-.15, -.0038, CZ + .10)], 'picture', out=(0, -1, 0), dens=2)
    w = R.part('metal', '#3a3a40')                              # hanging wire up to a nail
    for sx in (-1, 1): w.poly([(sx * .18, .018, CZ + .20), (sx * .17, .018, CZ + .20), (0, .018, CZ + .27), (0, .018, CZ + .262)], 'wire', out=(0, -1, 0))


def paint(T):
    p = T('picture', 'picture'); p.grad(1.2, .8)                 # a landscape: bright sky, hills, a sun
    p.rect(0, .62, 1, 1, .72); p.rect(.1, .5, .45, .62, .8); p.rect(.55, .54, .95, .62, .78); p.dot(.72, .28, max(1.5, p.h * .1), 1.25)
    T('mount', 'mount').mul(1.05)
    T('wood', 'moulding').row(1).mul(1.08)


prop('picture_frame', build, paint, tex=(64, 64), budget=(40, 170),
     describe='framed picture for a wall, rectangular landscape-format frame with a stepped moulding, pale mount and a painting inside, hanging wire',
     tags=['picture', 'frame', 'painting', 'art', 'wall', 'decoration'], mount='wall')
