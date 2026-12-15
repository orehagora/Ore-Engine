# p_headphones: part donor, big over-ear gamer headphones (part 'hat' = a thick padded band over the crown, child
# 'hat_cups' = two big round ear cups standing out from the sides, child 'mic' = a short boom mic from the left cup,
# keeps its black), on the shared plain body with a man's head and short hair.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_headphones', out('p_headphones'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SET, MIC = '#c8916c', '#3a2a1e', '#2a2a30', '#1a1a1e'
body(K, skin=SKIN, top='#7a3a3a')
head(K, skin=SKIN)
short_hair(K, color=HAIR)
hp = lambda y, t, o=0.0: Vector(K.hair_point(y, t, o))
# the band: over the crown from cup to cup, standing a little off the hair
path = [hp(90, .5, .03), hp(90, .7, .014), hp(90, .88, .01), hp(45, .98, .01), hp(-45, .98, .01), hp(-90, .88, .01), hp(-90, .7, .014), hp(-90, .5, .03)]
band = K.part('hat', 'head', tuple(hp(0, 1.0)), uv='tube', color=SET)
band.tube([(tuple(p), .013, .02) for p in path], n=4, caps=(False, False))
# the cups: short fat cylinders over the ears, axis sideways
cups = K.part('hat_cups', 'hat', tuple(hp(90, .45)), uv='tube', color=SET)
C = hp(90, .44, .006) + Vector((0, .004, 0))
cups.tube([(tuple(C - Vector((.008, 0, 0))), .05, .05), (tuple(C + Vector((.022, 0, 0))), .052, .052), (tuple(C + Vector((.034, 0, 0))), .042, .042),
           (tuple(C + Vector((.036, 0, 0))), 0, 0)], n=8, caps=(False, False), up=(0, 0, 1))
cups.mirror_x()
# the boom mic: from the left cup forward towards the mouth corner
m = Vector(K.marks['mouth'])
mic = K.part('mic', 'hat_cups', tuple(C), uv='tube', color=MIC, island=(6, 4))
mic.tube([(tuple(C + Vector((.03, -.03, -.03))), .005, .005), (tuple(C + Vector((.03, -.08, -.06))), .005, .005), (tuple(Vector((m.x + .045, m.y - .012, m.z + .004))), .009, .009),
          (tuple(Vector((m.x + .03, m.y - .016, m.z + .004))), 0, 0)], n=4, caps=(True, False))
finish(K)
