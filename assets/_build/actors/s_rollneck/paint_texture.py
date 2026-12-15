"""s_rollneck paint (tools/_paint_actor.py): a pale knitted jumper with ribbed roll neck, cuffs and hem; slim young face."""
import os, sys
sys.path.insert(0, r'tools')
from _paint_actor import paint, hair_crop
d = os.path.dirname(os.path.abspath(__file__))
import json
rows = {i['part']: i['rect'][3] for i in json.load(open(os.path.join(d, 'islands.json')))['islands']}
import numpy as np
from PIL import Image


def knit(img, parts):
    """Try 3: the reference jumper is a chunky cable knit, vertical columns all over. Ribs 4 px apart (2-3 px
    vanished in the judging shot) with a chevron stitch every 3 rows, on the torso and both sleeve parts."""
    a = np.asarray(img, float).copy()
    for name in ('torso', 'uparm_L', 'forearm_L'):
        x, y, w, h = parts[name]['rect']
        yy, xx = np.mgrid[:h, :w].astype(float)
        col = (xx % 4)
        chev = ((yy + np.abs(col - 1.5)) % 3) < 1
        v = np.where(col < 1, .74, 1.0) * np.where(chev & (col >= 1), .9, 1.0)
        a[y:y + h, x:x + w] *= v[..., None]
    # pvstelblu try 3: the neck now runs up into the head (so a lifted grafted head meets it), which slid the painted
    # shadow under the jaw out of sight; the rows that show between chin and roll neck (about 0-9) are put in shade again
    x, y, w, h = parts['neck']['rect']
    for r in range(min(10, h)):
        a[y + r, x:x + w] *= (.5 if r < 6 else .5 + .25 * (r - 5) / 4) * 214 / max(a[y + r, x:x + w, 0].mean(), 1)
    return Image.fromarray(np.uint8(np.clip(a, 0, 255)))


paint(d, skin='#d6a882', hair='#4a3a2a', iris='#4a6a9a', face=dict(smile=0, brow_weight=1.2), hair_style=hair_crop,
      ribs={'collar': (rows.get('collar', 20), 0), 'torso': (0, 4), 'forearm_L': (0, 5)}, extra=knit)
