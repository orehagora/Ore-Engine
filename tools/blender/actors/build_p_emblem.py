# p_emblem: accessory donor (slot 'acc', sidecar acc_tags), 26 Nov 2026: the owner's own chest emblem for ctho in a
# simple form: a small white diamond in the middle (acc_emblem_gem), three swept spikes fanning out on each side like
# wings and a short pointed tail hanging below (acc_emblem, orange), lying 1.4 cm off the chest (it is fitted to other chests by box, so it needs the room). Both are children of
# the TORSO (ps1_actor.gd grafts a donor torso's acc_* parts onto the wearer's torso, fitted by the torso's size), so
# the emblem can be tinted or left off. On the shared plain body (_p_body.py).
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
K = Kit('p_emblem', out('p_emblem'), tex=(256, 128), tri_budget=(700, 1000))
body(K, skin='#a8754f', top='#1c1c1e')
head(K, skin='#a8754f')
short_hair(K, color='#3b2514')


def on_chest(x, z, off=.014):
    """A point on the donor's chest front (between the torso rings at z 1.2 and 1.4), `off` metres out."""
    y = -.142 + (z - 1.2) / .2 * .028 + 1.2 * x * x
    return (x, y - off, z)


# try 2 (judge: "a big six-point star covering the chest"): half the size and high on the chest: a white diamond, on
# each side a wing of three curved feathers spreading up and out, and a narrow pendant hanging straight down
Z = 1.37
em = K.part('acc_emblem', 'torso', on_chest(0, Z), uv='front', color='#e07010', island=(20, 16))
FEATHERS = (((.012, .006), (.017, .016), (.04, .034), (.05, .062)),   # root low, root high, outer bulge, tip
            ((.014, -.001), (.019, .009), (.046, .02), (.066, .046)),
            ((.014, -.008), (.019, .001), (.048, .002), (.072, .022)))
for sx in (1, -1):
    for (a, b, m, t) in FEATHERS:
        pts = [on_chest(sx * a[0], Z + a[1]), on_chest(sx * m[0], Z + m[1] - .008), on_chest(sx * t[0], Z + t[1]), on_chest(sx * b[0], Z + b[1])]
        em.face(pts if sx > 0 else pts[::-1])
em.face([on_chest(-.006, Z - .018), on_chest(.006, Z - .018), on_chest(.005, Z - .058), on_chest(0, Z - .075), on_chest(-.005, Z - .058)])
gem = K.part('acc_emblem_gem', 'torso', on_chest(0, Z, .017), uv='front', color='#e8e8f0', island=(8, 8))
gem.face([on_chest(0, Z + .022, .017), on_chest(-.013, Z, .017), on_chest(0, Z - .019, .017), on_chest(.013, Z, .017)])
finish(K)
