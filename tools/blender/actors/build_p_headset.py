# p_headset: part donor (26 Nov 2026), copied from build_p_headphones.py without the boom mic: a chunky over-ear
# headset with a WIDE flat band over the crown (part 'hat') and two big ANGULAR ear cups (child 'hat_cups': 8-sided
# blocks with a bevelled outer face and a raised plate), on the shared plain body with a man's head and short hair.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_headset', out('p_headset'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SET = '#c8916c', '#3a2a1e', '#d8d8dc'
body(K, skin=SKIN, top='#5a6a7a')
head(K, skin=SKIN)
short_hair(K, color=HAIR)
hp = lambda y, t, o=0.0: Vector(K.hair_point(y, t, o))
# the band: a wide flat strip over the crown from cup to cup, standing a little off the hair (wide across the head)
path = [hp(90, .55, .02), hp(90, .72, .016), hp(90, .88, .016), hp(45, .98, .018), hp(-45, .98, .018), hp(-90, .88, .016), hp(-90, .72, .016), hp(-90, .55, .02)]
band = K.part('hat', 'head', tuple(hp(0, 1.0)), uv='tube', color=SET)
band.tube([(tuple(p), .006, .015) for p in path], n=4, caps=(False, False))  # try 2: a 3 cm band resting on the hair (was a hood)
# the cups: big octagonal blocks over the ears, axis sideways: a ring on the head, the wide body, a bevel, the plate
cups = K.part('hat_cups', 'hat', tuple(hp(90, .45)), uv='tube', color=SET)
C = hp(90, .44, .004) + Vector((0, .006, 0))
cups.tube([(tuple(C - Vector((.01, 0, 0))), .042, .048), (tuple(C + Vector((.02, 0, 0))), .046, .052),
           (tuple(C + Vector((.03, 0, 0))), .034, .038), (tuple(C + Vector((.034, 0, 0))), .03, .034),
           (tuple(C + Vector((.036, 0, 0))), 0, 0)], n=8, caps=(False, False), up=(0, 0, 1))
cups.mirror_x()
finish(K)
