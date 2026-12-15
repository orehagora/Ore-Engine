# p_earphones: accessory donor (slot 'acc', sidecar acc_tags), 26 Nov 2026: two small white ear buds in the ears
# with a short cord stub down past the ear lobe (acc_buds, a child of the HEAD, fitted by the bare head), and the two
# thin cords running down the sides of the neck to meet on the chest and go on as one (acc_cord, a child of the
# TORSO: ps1_actor.gd grafts the donor torso's acc_* parts onto the wearer's torso, fitted by the torso's size, so the
# cords lie 1.5 cm off any chest instead of swinging with the head). On the shared plain body (_p_body.py).
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_earphones', out('p_earphones'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, WHITE = '#c8916c', '#3a2a1e', '#e8e8ea'
body(K, skin=SKIN, top='#3a3a40')
head(K, skin=SKIN)
short_hair(K, color=HAIR)
buds = K.part('acc_buds', 'head', tuple(K._hp['c']), uv='tube', color=WHITE, island=(10, 6))
for side in ('L', 'R'):
    e = Vector(K.marks['ear_' + side]); sx = 1 if e.x > 0 else -1
    b = e + Vector((sx * .004, -.008, -.004))
    # the bud: a small round knob sitting in the ear, then its stem and a cord stub down past the lobe
    buds.tube([(tuple(b + Vector((-sx * .006, 0, 0))), .009, .009), (tuple(b + Vector((sx * .006, 0, 0))), .012, .012),
               (tuple(b + Vector((sx * .012, 0, -.004))), .006, .006)], n=6, caps=(True, True), up=(0, 0, 1))
    buds.tube([(tuple(b + Vector((sx * .006, -.004, -.008))), .0045, .0045), (tuple(b + Vector((sx * .002, -.008, -.035))), .004, .004),
               (tuple(b + Vector((-sx * .004, -.012, -.065))), .004, .004)], n=4, caps=(False, False))
cord = K.part('acc_cord', 'torso', (0, -.15, 1.26), uv='tube', color=WHITE, island=(10, 10))
for sx in (1, -1):  # from under the ear, down the side of the neck, in over the collarbone to the middle of the chest
    cord.tube([((sx * .09, -.02, 1.585), .004, .004), ((sx * .075, -.045, 1.52), .004, .004), ((sx * .055, -.075, 1.46), .004, .004),
               ((sx * .035, -.128, 1.37), .004, .004), ((sx * .008, -.153, 1.27), .004, .004)], n=4, caps=(False, False))
# where they meet: a small slider, then one cord on down the chest
cord.tube([((0, -.155, 1.275), .007, .006), ((0, -.157, 1.25), .007, .006)], n=4, caps=(True, True))
cord.tube([((0, -.156, 1.25), .0045, .0045), ((0, -.158, 1.17), .0045, .0045), ((0, -.152, 1.1), .0045, .0045)], n=4, caps=(False, True))
finish(K)
