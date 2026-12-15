# Wraith (reaper): a tall floating figure in a long hooded robe with no legs, the hem hanging in ragged points above the
# ground, a tall pointed hood over a black void with two glowing eyes, narrow shoulders, long wide sleeves ending in
# bony clawed hands, a long scythe held upright in the right hand with a curved blade over its head.
# Faces -Y; sleeves, hands and scythe pivot at their joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('wraith', 'enemy', tex=(256, 128), budget=(300, 900))
ROBE, VOID, BONE, WOOD, STEEL = '#2c2834', '#08060a', '#cfc6b2', '#4a3a2a', '#a8b0b8'
folds = Sheet(grad=.35, noise=.1).line(.1, 0, .12, 1, -.2, 1.5).line(.3, 0, .28, 1, -.25, 1.5).line(.5, 0, .52, 1, -.2, 1.5).line(.7, 0, .7, 1, -.25, 1.5).line(.9, 0, .88, 1, -.2, 1.5).rect(0, 0, 1, .12, -.2)
r = P.part('robe', folds, ROBE, pivot=(0, 0, 1.0), island=(64, 64))
Z0 = .2; jag = [1.08, .94] * 6
lathe(r, [(Z0, .38, .32), (.55, .31, .26), (1.0, .23, .18), (1.3, .25, .17), (1.45, .2, .14), (1.5, .1, .1)], n=12, mul=lambda j: jag if j == 0 else None)
for k in range(12):   # ragged points hanging below the hem, both faces
    a0, a1 = 2 * math.pi * (k + .5) / 12, 2 * math.pi * (k + 1.5) / 12; m0, m1 = jag[k % 12], jag[(k + 1) % 12]
    A = Vector((.38 * m0 * math.sin(a0), -.32 * m0 * math.cos(a0), Z0)); B = Vector((.38 * m1 * math.sin(a1), -.32 * m1 * math.cos(a1), Z0))
    C = (A + B) / 2 * 1.06 + Vector((0, 0, -(.12 if k % 2 else .2)))
    tri(r, [A, B, C]); tri(r, [B, A, C])
h = P.part('hood', folds, ROBE, parent='robe', pivot=(0, 0, 1.45), island=(40, 40))
lathe(h, [(1.42, .17, .17, (0, .02)), (1.6, .17, .18, (0, 0)), (1.74, .13, .14, (0, .03)), (1.84, .06, .07, (0, .08)), (1.9, 0, 0, (0, .14))], n=8)
v = P.part('void', Sheet(grad=.1, noise=.03), VOID, parent='hood', pivot=(0, 0, 1.6), island=(10, 12))
disc(v, (0, -.175, 1.6), .11, (0, -1, .1), n=8, ry=.14)
eyes(P, 'hood', [(sg * .045, -.19, 1.63) for sg in (-1, 1)], .022, normal=(.2, -1, .1), tint='#7affe0', n=5, ry=.014)
sl = P.part('sleeve_L', folds, ROBE, parent='robe', pivot=(.2, 0, 1.4), island=(30, 36))
tube(sl, [((.18, 0, 1.42), .07), ((.28, -.04, 1.2), .08), ((.35, -.1, 1.0), .12, .11), ((.36, -.11, .97), .1, .09)], n=7)
hd = P.part('hand_L', 'bone', BONE, parent='sleeve_L', pivot=(.36, -.11, .98), island=(16, 20), cracks=1)
tube(hd, [((.36, -.11, 1.0), .03, .025), ((.37, -.13, .92), .04, .02)], n=5, up=(0, -1, 0))
for k in range(4):   # long clawed fingers
    x = .345 + k * .012; tube(hd, [((x, -.13 - k * .006, .92), .008), ((x + .005, -.15 - k * .01, .83), .006), ((x - .005, -.18 - k * .01, .78), 0)], n=3)
P.mirror('sleeve_L', 'sleeve_R'); P.mirror('hand_L', 'hand_R', 'sleeve_R')
G = Vector((-.37, -.16, .9))
sc = P.part('scythe', Sheet(grad=.3, noise=.1).line(.5, 0, .5, 1, -.2, 1), WOOD, parent='hand_R', pivot=G, island=(10, 60))
tube(sc, [((-.37, -.16, .15), .02), ((-.37, -.16, 2.05), .022), ((-.37, -.16, 2.08), 0)], n=5)
bl = P.part('blade', Sheet(grad=.4, noise=.05).line(0, .8, 1, .8, .3, 1).rect(0, 0, 1, .3, -.15), STEEL, parent='scythe', pivot=(-.37, -.16, 2.0), island=(16, 40))
tube(bl, [((-.37, -.12, 2.0), .012, .06), ((-.37, -.35, 2.03), .01, .065), ((-.37, -.58, 1.96), .008, .045), ((-.37, -.74, 1.82), .005, .02), ((-.37, -.8, 1.7), 0)], n=4, up=(0, 0, 1))
P.finish(describe='wraith reaper, tall floating figure in a long hooded robe with no legs and a ragged pointed hem, tall pointed hood over a black void with two glowing eyes, long wide sleeves with bony clawed hands, long scythe held upright with a curved blade',
         tags=['wraith', 'reaper', 'grim reaper', 'specter', 'undead', 'phantom', 'hooded', 'robe', 'scythe', 'floating', 'graveyard', 'crypt', 'haunted', 'horror', 'monster', 'enemy'],
         solid=[.8, 2.0, .7], made_for='graveyard, crypt and haunted levels: a drifting scythe wielder', rig='rigid_parts', offcentre=True)
