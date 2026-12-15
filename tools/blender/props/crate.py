# Crate: a cube whose four walls and top are board frames round a sunken plank panel.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('crate', tex=(32, 32), budget=(30, 170))
w = P.part('wood', 'crate', '#8a6238', island=(40, 40), f=.16)
H, F, IN = .45, .16 * .9, .04       # half size, frame width, how far the panel sits in
def face(o, ux, uy, n):  # o = centre of the face, ux / uy = its right and up directions, n = outward normal
    o, ux, uy, n = Vector(o), Vector(ux), Vector(uy), Vector(n)
    c = lambda sx, sy, k, d: o + ux * sx * (H - k) + uy * sy * (H - k) - n * d
    cs = ((-1, -1), (1, -1), (1, 1), (-1, 1)); A = [c(sx, sy, 0, 0) for sx, sy in cs]; B = [c(sx, sy, F, 0) for sx, sy in cs]; C = [c(sx, sy, F, IN) for sx, sy in cs]
    uvA = [(0, 0), (1, 0), (1, 1), (0, 1)]; f = .16; uvB = [(f, f), (1 - f, f), (1 - f, 1 - f), (f, 1 - f)]
    for i in range(4):
        j = (i + 1) % 4
        w.face([A[i], A[j], B[j], B[i]], [uvA[i], uvA[j], uvB[j], uvB[i]])       # the frame
        w.face([B[i], B[j], C[j], C[i]], [uvB[i], uvB[j], uvB[j], uvB[i]])       # the step down to the panel
    w.face(C, uvB)                                                               # the panel
face((0, -H, H), (1, 0, 0), (0, 0, 1), (0, -1, 0)); face((0, H, H), (-1, 0, 0), (0, 0, 1), (0, 1, 0))
face((H, 0, H), (0, 1, 0), (0, 0, 1), (1, 0, 0)); face((-H, 0, H), (0, -1, 0), (0, 0, 1), (-1, 0, 0))
face((0, 0, 2 * H), (1, 0, 0), (0, 1, 0), (0, 0, 1))
quad(w, [(-H, -H, 0), (H, -H, 0), (H, H, 0), (-H, H, 0)])
P.finish(describe='wooden shipping crate box, cube with board frames round sunken plank panels and diagonal braces', tags=['crate', 'box', 'wood', 'cargo', 'storage', 'breakable', 'pushable', 'warehouse', 'dock'],
         solid=True, made_for='any level: cover, puzzle block, loot')
