# Helpers for the ENVIRONMENT pack (farm, survival, sci-fi, horror, sports; 24 Nov 2026). Builds on
# _rebuild_common.py (imported, not changed): RProp, Sheet, tube / ball / disc / lskin, painted by _rebuild_paint.py,
# reviewed by _rebuild_review.py (see _env_run.sh). Only the score file is this pack's own: _env_scores.json.
#   from _env_common import *
#   P = EProp('barn', 'level_piece', tex=(128, 128), budget=(150, 320))
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import _rebuild_common as RC
from _rebuild_common import *
ESCORES = os.path.join(HERE, '_env_scores.json')
RC.RSCORES = ESCORES   # RProp.finish reads the score of this pack from here


class EProp(RProp):
    def centre(s):
        """move every part so the footprint's middle is on the origin (a building with a lean-to on one side)"""
        ps = [v for p in s.K.parts.values() for v in p.verts]
        d = Vector(((min(v.x for v in ps) + max(v.x for v in ps)) / 2, (min(v.y for v in ps) + max(v.y for v in ps)) / 2, 0))
        for p in s.K.parts.values(): p.verts = [v - d for v in p.verts]; p.pivot = Vector(p.pivot) - d; p._key = {}

    def finish(s, describe, tags, made_for='any level', **kw):
        if not kw.get('tile'): s.centre()   # every model sits on its footprint centre
        return RProp.finish(s, describe, tags, made_for=made_for, **kw)


def gable(p, x0, x1, y0, y1, z0, z1, rect=FULL, over=0.0):
    """two roof slopes along Y from eaves at x0 / x1 (height z0) to a ridge at x = middle (z1); over = eave overhang"""
    xm = (x0 + x1) / 2; L, R = x0 - over, x1 + over; zl = z0 - over * (z1 - z0) / (xm - x0)
    quad(p, [(L, y0, zl), (L, y1, zl), (xm, y1, z1), (xm, y0, z1)], rect)
    quad(p, [(R, y1, zl), (R, y0, zl), (xm, y0, z1), (xm, y1, z1)], rect)


def bmesh_faces(p, bm, rect=FULL, centre=None, steps=0):
    """feed a bmesh built in the script (extrude / bevel / subdivide) into a kit part: every face goes through
    p.face with UVs from flat() (or lit() bands when steps > 0), so the kit still owns paint, tint and export"""
    for f in bm.faces:
        pts = [Vector(v.co) for v in f.verts]
        if steps: lit(p, pts, centre, steps, rect)
        else: flat(p, pts, rect)


def write_scores():
    """python _env_common.py : write the scores from _env_scores.json into the sidecars"""
    for n, sc in json.load(open(ESCORES)).items():
        for folder in FOLDER.values():
            f = os.path.join(ROOT, 'assets', folder, n, n + '.json')
            if os.path.exists(f): d = json.load(open(f)); d['score'] = sc; json.dump(d, open(f, 'w'), indent=1)


if __name__ == '__main__': write_scores()
