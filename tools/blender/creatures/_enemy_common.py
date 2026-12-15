# Helpers for the ENEMY pack (24 Nov 2026): the rebuild-pack builder (props/_rebuild_common.py, not changed) with its
# scores read from creatures/_enemy_scores.json instead of props/_rebuild_scores.json.
#   from _enemy_common import *
#   P = RProp('beetle', 'enemy', tex=(128, 128), budget=(300, 900)) ... P.finish(...)
# Build one at a time and make the strip: bash _enemy_run.sh <strip> name ...
# After scoring: python _enemy_scores.py (writes the scores into the sidecars).
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
import _rebuild_common as _R
_R.RSCORES = os.path.join(os.path.dirname(os.path.abspath(__file__)), '_enemy_scores.json')


def shift(P, d):
    """move every part (verts and pivots) by d, so a long creature built from its head back ends up footprint-centred"""
    d = Vector(d)
    for p in P.K.parts.values(): p.verts = [v + d for v in p.verts]; p.pivot = p.pivot + d; p._key = {}


def arcs(p, stations, a0=90, a1=-20, n=5, rect=FULL, x0=0.0, side=1):
    """an open shell (beetle wing case, crab carapace half, hood): at each (y, w, h, zc) an arc from the top (a0 deg)
    down the side to a1, x = x0 + side * w * cos, z = zc + h * sin; skinned open along the arc"""
    rings = [[(x0 + side * w * math.cos(math.radians(a0 + (a1 - a0) * k / n)), y, zc + h * math.sin(math.radians(a0 + (a1 - a0) * k / n)))
              for k in range(n + 1)] for y, w, h, zc in stations]
    return skin(p, rings, rect, closed=False)
