# Hanging ship's lantern for the "pirate ship captain's cabin" room: a square glowing pane box between four iron
# corner posts, a flared pyramid cap with a ring, a square base plate, hung on a 0.45 m chain. Origin = footprint
# centre, bottom at 0: hang it by its top (the chain end) from a ceiling beam.
#   blender -b --factory-startup --python tools\blender\props\pirate_ship_captain_s_cabin_lantern.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *
from _forest_rough import made_for

NAME = 'pirate_ship_captain_s_cabin_lantern'


def build(R): lantern(R, 1.5, rope=.25, sides=4)


def paint(T):
    for n in T.parts['wood']: T('wood', n).grad(1.1, .85)
    g = T('glow_light', 'panes'); g.mat('glow', seed=3, level=1.08)
    for k in range(4): g.vline(min((k + .5) / 4, .99), .8)    # the cross bar on each pane
    g.hline(.5, .85)
    for n in T.parts['rope']:
        q = T('rope', n)
        for k in range(8): q.hline(min(k / 8, .99), .7)          # chain links


prop(NAME, build, paint, tex=(64, 64), budget=(60, 200),
     describe="hanging ship's lantern, square glowing pane box between four corner posts, flared pyramid cap with a ring, square base plate, hung on a chain",
     tags=['lantern', 'lamp', 'light', 'hanging', 'ship', 'pirate', 'cabin', 'ceiling'], mount='ceiling')
made_for(NAME, "pirate ship captain's cabin streaming room")
