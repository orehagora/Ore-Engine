# Dead tree: gnarled leaning trunk, three clawing roots, four bare forked boughs that end in points, a snapped top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('tree_dead', 'level_piece', tex=(64, 64), budget=(150, 250))
t = P.part('trunk', 'bark', '#5a4a3c', island=(50, 50), round_=.3)
TR, BR = (0, 0, .5, 1), (.5, 0, 1, 1)
tube(t, [((0, 0, 0), .3), ((0, 0, .18), .2), ((.06, 0, .9), .17), ((-.06, .05, 1.6), .15), ((.08, 0, 2.2), .11), ((.02, 0, 2.65), .07), ((.12, -.03, 2.85), 0)], n=6, rect=TR, up=(0, -1, 0))
for a in (20, 140, 255): d = Vector((math.sin(math.radians(a)), math.cos(math.radians(a)), 0)); tube(t, [(d * .12 + Vector((0, 0, .3)), .1), (d * .42 + Vector((0, 0, .08)), .07), (d * .66, 0)], n=4, rect=BR)
for path in ([((-.03, .03, 1.45), .09), ((-.55, .1, 1.95), .065), ((-.85, 0, 2.5), .04), ((-.8, -.12, 3.0), 0)],
             [((-.55, .1, 1.95), .045), ((-1.0, .2, 2.0), .03), ((-1.3, .15, 2.3), 0)],
             [((.07, 0, 2.05), .08), ((.55, -.1, 2.35), .055), ((.85, -.15, 2.85), .03), ((1.05, -.05, 3.2), 0)],
             [((.55, -.1, 2.35), .04), ((.95, 0, 2.3), .025), ((1.2, .1, 2.05), 0)],
             [((0, .05, 1.15), .075), ((.1, .5, 1.6), .05), ((.02, .8, 2.2), .03), ((.15, .9, 2.6), 0)],
             [((0, -.05, 1.8), .065), ((-.15, -.5, 2.15), .04), ((-.05, -.72, 2.7), 0)]):
    tube(t, path, n=4, rect=BR)
P.finish(describe='dead bare tree, gnarled leaning trunk with a snapped top, three clawing roots, four forked leafless boughs ending in points',
         tags=['tree', 'dead tree', 'bare', 'leafless', 'spooky', 'graveyard', 'swamp', 'winter', 'nature'], solid=[.6, 2.0, .6], made_for='graveyard, swamp, haunted or winter levels', offcentre=True)
