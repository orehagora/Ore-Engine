# p_catears: part donor, furry triangular cat ears on a thin headband (part 'hat' = the band, child 'hat_ears' = both
# ears, child 'pink_inner' = the pink inner faces, which keep their colour when the ears are recoloured), on the shared
# plain body with a young woman's head and short hair. The ears are flat wedges (not cones), set wide on top of the
# head, tilted a little outwards, standing in the hair.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_catears', out('p_catears'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, FUR, BAND, PINK = '#e0a88a', '#6a3a22', '#6a3a22', '#26262b', '#d88a96'
body(K, skin=SKIN, top='#6a7488')
head(K, skin=SKIN, woman=True)
short_hair(K, color=HAIR, front=.72, fringe=.18, side=.36, back=.16, side_len=.12, crop=0, thick=.16)
hp = lambda y, t, o=0.0: Vector(K.hair_point(y, t, o))
# the band: a thin strip over the crown from one side of the head to the other, a little in front of the top
path = [hp(90, .52, .004), hp(90, .72, .004), hp(90, .88, .004), hp(45, .97, .004), hp(-45, .97, .004), hp(-90, .88, .004), hp(-90, .72, .004), hp(-90, .52, .004)]
path = [p + Vector((0, -.012, 0)) for p in path]
band = K.part('hat', 'head', tuple(hp(0, 1.0)), uv='tube', color=BAND)
band.tube([(tuple(p), .007, .004) for p in path], n=4, caps=(False, False))
# the ears: flat triangular wedges rooted in the hair on the band, wide apart, tipped outwards
ears = K.part('hat_ears', 'hat', tuple(hp(55, .9)), uv='front', color=FUR)
inner = K.part('pink_inner', 'hat_ears', tuple(hp(55, .9)), uv='front', color=PINK)
B = hp(50, .88, -.016) + Vector((0, -.006, 0))
up = Vector((.38, .08, 1)).normalized()  # tipped outwards and a little back
ears.tube([(tuple(B), .055, .018), (tuple(B + up * .07), .034, .012), (tuple(B + up * .135), 0, 0)], n=4, caps=(True, False))
ears.mirror_x()
# the pink inner face: a smaller triangle just in front of each ear's front face
side = up.cross(Vector((0, 1, 0))).normalized()  # across the ear
F = B + Vector((0, -.02, 0)) + up * .016
inner.face([tuple(F - side * .033), tuple(F + side * .033), tuple(F + up * .095 + Vector((0, .008, 0)))])
inner.mirror_x()
finish(K)
