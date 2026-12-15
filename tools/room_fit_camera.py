"""Fit a room record's camera to its reference picture, without taking engine pictures.

Give world points (Ore room coordinates) and where each sits in the reference picture as fractions (0,0 = top-left,
1,1 = bottom-right of the 4:3 picture area); random search finds the camera p, look and fov that put them there.
Projection matches engine/room/judge.cpp: glm::lookAt(p, look, up y) and a vertical fov over the 120 x 82 webcam frame.

  python tools/room_fit_camera.py targets.json                 # fit, print the camera and every point's error
  python tools/room_fit_camera.py targets.json --check rec.json  # only project the points with the record's camera

targets.json: {"points": {"chair_top_l": [[-0.29, 1.2, -0.24], [0.38, 0.36]], ...},
               "ranges": {"p": [[-0.5, -0.3], [1.25, 1.6], [1.5, 2.2]], "look": [[-0.2, 0.3], [0.7, 1.1], [-0.5, 0.3]],
                          "fov": [58, 70]}, "tries": 60000}
Lesson (volcano lair, 8 Dec 2026): fitting this way took the judge's score from 45 to 58 in one round, after three
rounds of guessing the camera by eye. Also put background landmarks in the targets (fence ends, doorway top and foot):
the fit shows where they must move inside the shell.
"""
import json, sys
import numpy as np

ASPECT = 120 / 82


def project(p, look, fov, pts):
    """{name: (x, y, z)} -> {name: (u, v)} picture fractions."""
    p = np.array(p, float); f = np.array(look, float) - p; f /= np.linalg.norm(f)
    r = np.cross(f, [0, 1, 0]); r /= np.linalg.norm(r); u = np.cross(r, f); t = np.tan(np.radians(fov) / 2); out = {}
    for k, q in pts.items():
        d = np.array(q, float) - p; z = d @ f
        out[k] = (float((d @ r) / (z * t * ASPECT) + 1) / 2, float(1 - (d @ u) / (z * t)) / 2)
    return out


def fit(points, ranges, tries=60000, seed=0):
    rs = np.random.RandomState(seed); world = {k: v[0] for k, v in points.items()}; best = (1e9, None)
    for _ in range(tries):
        p = [rs.uniform(*a) for a in ranges['p']]; look = [rs.uniform(*a) for a in ranges['look']]; fov = rs.uniform(*ranges['fov'])
        o = project(p, look, fov, world)
        e = sum((o[k][0] - v[1][0]) ** 2 + (o[k][1] - v[1][1]) ** 2 for k, v in points.items())
        if e < best[0]: best = (e, (p, look, fov, o))
    return best


def _show(points, o):
    for k, v in points.items(): print('%-14s at (%.2f, %.2f)  want (%.2f, %.2f)' % (k, o[k][0], o[k][1], v[1][0], v[1][1]))


if __name__ == '__main__':
    T = json.load(open(sys.argv[1], encoding='utf-8')); pts = T['points']
    if '--check' in sys.argv:
        cam = json.load(open(sys.argv[sys.argv.index('--check') + 1], encoding='utf-8'))['cam']
        _show(pts, project(cam['p'], cam['look'], cam.get('fov', 50), {k: v[0] for k, v in pts.items()})); sys.exit(0)
    e, (p, look, fov, o) = fit(pts, T['ranges'], T.get('tries', 60000))
    assert e < 1e9, 'no camera tried'
    print('"cam": {"p": %s, "look": %s, "fov": %.1f}   error %.3f' % ([round(x, 2) for x in p], [round(x, 2) for x in look], fov, e))
    _show(pts, o)
