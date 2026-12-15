# Forest wooden mug: a stave tankard turned slightly barrel-shaped, two dark bark bands proud of the wall, a hollow
# inside with tea below the rim and a thick carved ear handle.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

N = 8


def rg(r, z, k=1.0, ph=.5):
    return [Vector((math.cos(2 * math.pi * (i + ph) / N) * r * k, math.sin(2 * math.pi * (i + ph) / N) * r * k, z)) for i in range(N)]


def build(R):
    w = R.part('wood', '#9a6638')
    w.loft([rg(.037, 0), rg(.041, .008), rg(.044, .05), rg(.041, .094), rg(.042, .102)], 'wall', caps=(True, False), dens=1.4)
    w.loft([rg(.042, .102), rg(.035, .102), rg(.034, .088)], 'lip', caps=(False, False))
    w.tube([((.04, 0, .082), .008, .01), ((.066, 0, .084), .009, .011), ((.078, 0, .056), .009, .011), ((.07, 0, .028), .009, .011), ((.04, 0, .022), .008, .01)], 'handle', n=4, face=(0, 1, 0))
    b = R.part('bark', '#4e3420')
    for n, (z, r) in enumerate(((.016, .0425), (.078, .0435))):
        b.loft([rg(r, z - .006), rg(r + .003, z), rg(r, z + .006)], 'band', caps=(False, False))
    d = R.part('drink', '#5a3a1c')
    d.poly(rg(.034, .088), 'tea', out=(0, 0, 1))


def paint(T):
    wl = T('wood', 'wall')
    for i in range(N): wl.vline((i + .02) / N, .74)                     # stave joints
    T('wood', 'wall_c').mul(.8); T('wood', 'lip').grad(1.05, .7)
    T('drink', 'tea').grad(1.08, .9).dot(.35, .35, 1.2, 1.15)


prop('forest_wood_mug', build, paint, tex=(64, 64), budget=(80, 200),
     describe='wooden stave tankard mug, slightly barrel-shaped wall, two raised bands, hollow with tea inside, thick carved ear handle',
     tags=['mug', 'cup', 'tankard', 'wooden', 'rustic', 'forest', 'drink', 'tea', 'desk', 'kitchen'], mount='surface')
made_for('forest_wood_mug')
