"""Shirt front and tie for s_gent (25 Nov 2026): the shirt V was painted into the jacket's torso island, so a suit
colour tinted the shirt and it read as a noise smear. The build now has `shirt_front` and `tie` plates (and the collar
is `shirt_collar`); this puts their islands into free space of the painted sheet (so the kit keeps the layout) and
paints them: clean off-white shirt with a placket and shadow under the lapels, a striped tie with a knot.
Run once before `python tools/make_actors.py s_gent` (backups: texture_pre_shirt.png, islands_pre_shirt.json)."""
import json, os, shutil
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
SHIRT, TIE = [216, 36, 24, 34], [242, 36, 12, 34]
for f, b in (("texture.png", "texture_pre_shirt.png"), ("islands.json", "islands_pre_shirt.json")):
    if not os.path.exists(os.path.join(HERE, b)):
        shutil.copy(os.path.join(HERE, f), os.path.join(HERE, b))
isl = json.load(open(os.path.join(HERE, "islands_pre_shirt.json")))
for i in isl["islands"]:
    if i["part"] == "collar":
        i["part"] = "shirt_collar"
isl["islands"] += [{"part": "shirt_front", "rect": SHIRT, "shares": None}, {"part": "tie", "rect": TIE, "shares": None}]
json.dump(isl, open(os.path.join(HERE, "islands.json"), "w"))

img = np.asarray(Image.open(os.path.join(HERE, "texture_pre_shirt.png")).convert("RGB"), dtype=np.float64)
x0, y0, w, h = SHIRT
u = (np.arange(w) + .5) / w - .5            # -.5 .. .5 across
v = (np.arange(h) + .5) / h                 # 0 top .. 1 bottom
U, V = np.meshgrid(u, v)
half = .5 - .32 * V                         # the V narrows downwards: lapel shadow follows its edge
edge = np.clip((half - np.abs(U)) / .14, 0, 1)
shade = .72 + .28 * edge                    # shadow under the lapels
shade *= 1 - .08 * V                        # a little darker towards the waist
shade[:, w // 2 - 1:w // 2 + 1] *= .9       # placket
shirt = np.array([168, 165, 158])[None, None] * shade[..., None]
for by in range(6, h, 7):                   # buttons on the placket
    shirt[by, w // 2 - 1:w // 2 + 1] = [120, 118, 112]
img[y0:y0 + h, x0:x0 + w] = shirt
x0, y0, w, h = TIE
tie = np.zeros((h, w, 3)) + [112, 30, 36]
uu = np.arange(w) - (w - 1) / 2
tie *= (1 - .25 * (np.abs(uu) / (w / 2)) ** 2)[None, :, None]   # rounded: lighter down the middle
for y in range(h):
    for x in range(w):
        if (x + y) % 6 == 0 and y > 7:                            # diagonal stripes below the knot
            tie[y, x] = [150, 120, 96]
tie[:7] *= .82                                                    # the knot
tie[6, :] *= .7
tie[:, [0, -1]] *= .7                                             # edges
img[y0:y0 + h, x0:x0 + w] = tie
Image.fromarray(img.round().clip(0, 255).astype(np.uint8)).save(os.path.join(HERE, "texture.png"))
