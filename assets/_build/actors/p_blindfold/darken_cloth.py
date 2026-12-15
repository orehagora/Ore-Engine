# Judge round 1: the blindfold's default must be dark cloth (#2a2a2e), not light grey. Re-bases the four acc_blindfold*
# islands of Worker's paint (texture_pre_dark.png) on that colour, keeping and strengthening the folds/hems (x1.6
# around the mean) so they still read on a dark base. Every other pixel stays.
import json, os
import numpy as np
from PIL import Image
D = os.path.dirname(os.path.abspath(__file__))
img = np.asarray(Image.open(os.path.join(D, 'texture_pre_dark.png')).convert('RGB'), dtype=np.float64)
BASE = np.array([0x2a, 0x2a, 0x2e], dtype=np.float64)
for i in json.load(open(os.path.join(D, 'islands.json')))['islands']:
    if not i['part'].startswith('acc_blindfold') or i.get('shares'): continue
    x, y, w, h = i['rect']
    r = img[y:y + h, x:x + w]
    lum = r.mean(2, keepdims=True); m = lum.mean()
    rel = 1 + (lum / m - 1) * 1.6                       # folds and hems, a little stronger
    img[y:y + h, x:x + w] = BASE * rel * (1.08 if i['part'] == 'acc_blindfold' else 1.0)
Image.fromarray(img.clip(0, 255).round().astype(np.uint8)).save(os.path.join(D, 'texture.png'))
print('ok')
