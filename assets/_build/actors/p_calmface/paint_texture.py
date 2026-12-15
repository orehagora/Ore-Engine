"""p_calmface paint (tools/_paint_actor.py), for the owner's picture library/refs/owner_pvstelblu.png (5 Dec 2026):
pale skin with a faint blush, large blue eyes (white, blue iris, highlight) under dark upper lids, thin dark brows, a
small nose, a small closed smile. Try 2: the anime head (build script), thin light relaxed brows, a smile. Soft shading only (the hard lit/shadow wedge was for the retired Worker picture)."""
import os, sys
sys.path.insert(0, r'tools')
import json
import numpy as np
from PIL import Image
from _paint_actor import paint, hair_crop

D = os.path.dirname(os.path.abspath(__file__))


def smile_line(img, parts):
    """Try 2 (mouth judged 70, 'flat/neutral'): the anime mouth paint vanished at the judging distance, so a small
    upturned dark line is drawn over the closed mouth: a 1 px middle and its two ends one row higher."""
    tx, ty, tw, th = json.load(open(os.path.join(D, 'islands.json')))['mouth_anim']['target']
    a = np.asarray(img, float).copy()
    # try 3 (mouth judged 74, invisible): 2 px thick, wider, both ends raised 2 px
    y = ty + th // 2; x0, x1 = tx + round(tw * .22), tx + round(tw * .78)
    ink = np.array([105, 55, 50.])
    for x in range(x0, x1):
        e = min(x - x0, x1 - 1 - x)
        yy = y - (2 if e == 0 else 1 if e == 1 else 0)
        for r in (yy, yy + 1):
            a[r, x] = a[r, x] * .25 + ink * .75
    return Image.fromarray(np.uint8(np.clip(a, 0, 255)))
paint(D, skin='#ecc6aa', hair='#cfe8ec', iris='#3a82e0',
      face=dict(smile=.8, brow_tilt=-.15, brow_weight=.5, lash=1.7, eye_open=.9, socket_depth=.3, contrast=.85,
                brow='#6a7c88', iris_sheen=.3, sclera='#f4f2ee', blush=.4), hair_style=hair_crop, extra=smile_line)
