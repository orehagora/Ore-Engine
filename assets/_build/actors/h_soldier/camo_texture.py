"""Makes the fatigues' camouflage read at PS1 size: the blotches Worker painted were too faint (an olive smear in game).
Stretches each fatigue island's colour away from its mean (x STRETCH), so the same blotches become clear dark-green,
brown and khaki patches. Run once on texture.png (the original is kept as texture_soft_camo.png), then
python tools/make_actors.py --grey h_soldier."""
import json, os, shutil
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
FATIGUES = ("torso", "thigh_L", "shin_L", "helmet", "uparm_L", "hips", "forearm_L")
STRETCH = 2.6
src = os.path.join(HERE, "texture_soft_camo.png")
if not os.path.exists(src):
    shutil.copy(os.path.join(HERE, "texture.png"), src)
img = np.asarray(Image.open(src).convert("RGB"), dtype=np.float64)
for i in json.load(open(os.path.join(HERE, "islands.json")))["islands"]:
    if i["part"] in FATIGUES:
        x, y, w, h = [int(v) for v in i["rect"]]
        a = img[y:y + h, x:x + w]
        img[y:y + h, x:x + w] = a.reshape(-1, 3).mean(0) + (a - a.reshape(-1, 3).mean(0)) * STRETCH
Image.fromarray(img.round().clip(0, 255).astype(np.uint8)).save(os.path.join(HERE, "texture.png"))
