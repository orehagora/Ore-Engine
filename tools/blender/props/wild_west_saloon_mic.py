# Wild west saloon desk microphone: a round weighted foot on the desk, an upright post, a jointed arm reaching left and
# down to a dark mic body with a light grille head pointing at the seat. Drawn in Ore ROOM coordinates (foot on the
# desk top at the right), so placement() prints where the item goes; bottom = desk top.
#   blender -b --factory-startup --python tools\blender\props\wild_west_saloon_mic.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *


def build(R):
    iron = R.part('metal', '#3a3230'); body = R.part('mic', '#2a2626'); grille = R.part('mesh', '#b8b0a8')
    bx, by, bz = .95, .74, .55
    iron.tube([(O(bx, by, bz), .1, .1), (O(bx, by + .035, bz), .1, .1), (O(bx, by + .05, bz), .04, .04)], 'foot', n=4, caps=(False, True))
    iron.tube([(O(bx, by + .05, bz), .018, .018), (O(bx, by + .44, bz), .018, .018)], 'post', n=4, caps=(False, True))
    iron.tube([(O(bx, by + .44, bz), .02, .02), (O(.74, by + .34, .45), .016, .016), (O(.6, by + .17, .39), .016, .016)], 'arm', n=4, caps=(True, True))
    # mic body pointing in toward the seat (to -x, -z), grille head at its front
    a, b, c = O(.63, by + .15, .4), O(.5, by + .14, .33), O(.42, by + .135, .29)
    body.tube([(a, .03, .03), (O(.6, by + .148, .385), .042, .042), (b, .045, .045)], 'body', n=6, caps=(True, False))
    grille.tube([(b, .05, .05), (O(.46, by + .137, .31), .052, .052), (c, .04, .04)], 'grille', n=6, caps=(False, True))
    placement(R)


def paint(T):
    for n in T.parts['metal']: T('metal', n).grad(1.15, .8)
    T('mic', 'body').grad(1.1, .8)
    g = T('mesh', 'grille'); g.grid(6, 4, .6, 1.15)
    if T.has('mesh', 'grille_c'): T('mesh', 'grille_c').grid(4, 4, .6, 1.15)
    a = T('metal', 'arm')
    for k in range(10): a.vline(min(k / 10, .99), .7)   # spring coils along the arm


prop('wild_west_saloon_mic', build, paint, tex=(64, 64), budget=(50, 120),
     describe='desk microphone on a boom: round weighted foot, upright post, jointed arm reaching sideways and down to a dark mic body with a light round grille head',
     tags=['microphone', 'mic', 'boom', 'arm', 'desk', 'stand', 'saloon', 'western'], mount='surface')
