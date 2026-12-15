"""Paints Ore's texture (no Worker: his look is computable). Shaded smooth (owner, 26 Nov 2026).
python tools/blender/actors/paint_o_ore.py   (after build_o_ore.py; writes assets/_build/actors/o_ore/texture.png and
mouth_anim.json, which build_o_ore.py merges into islands.json after every build)
Every texel of the body knows its 3D point and its smooth normal (interpolated from mesh.json's triangles), and is
painted from a soft dim magenta light at the upper left as the viewer sees it (his right, -x), fading into
near-black: no flat tone per triangle, no seams. The eye island is a glossy magenta disc,
the highlight island pale pink. The mouth is found by 3D position on the face: a pink dash (closed), a small rounded
pink shape (half, open), in the strip of mouth pictures."""
import json, os
import numpy as np
from PIL import Image
OUT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'assets', '_build', 'actors', 'o_ore'))
isl = json.load(open(os.path.join(OUT, 'islands.json')))
mesh = json.load(open(os.path.join(OUT, 'mesh.json')))
W, H = isl['texture']
rect = {i['part']: i['rect'] for i in isl['islands']}
shared = {i['part'] for i in isl['islands'] if i['shares']}
def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): return np.where(c <= .0031308, c * 12.92, 1.055 * np.clip(c, 0, 1) ** (1 / 2.4) - .055)
def L(*c): return lin(np.array(c, float) / 255)
DARK, LIT = L(5, 1, 4), L(62, 14, 50)  # near-black to a dim magenta (the picture: 10% (8,2,5), 90% (70,17,53))
LIGHT = np.array([-.62, -.3, .72]); LIGHT /= np.linalg.norm(LIGHT)
MZ = .858  # the mouth's height on the face (build_o_ore.py)

col = np.zeros((H, W, 3)); best = np.full((H, W), -1e9); pos = np.zeros((H, W, 3)); nrm = np.zeros((H, W, 3)); owner = np.full((H, W), '', object)
by_part = {}
for t, part in zip(mesh['tris'], mesh['parts']):
    if part not in shared and part != 'mouth': by_part.setdefault(part, []).append(np.array(t, float))
for part, tris in by_part.items():
    vn = {}  # smooth normals: every face round a point, weighted by area
    key = lambda p: tuple(np.round(p, 4))
    for t in tris:
        n = np.cross(t[1, :3] - t[0, :3], t[2, :3] - t[0, :3])
        for v in t: vn[key(v[:3])] = vn.get(key(v[:3]), 0) + n
    for t in tris:
        P, U = t[:, :3], t[:, 3:5]
        N = np.array([vn[key(v)] / (np.linalg.norm(vn[key(v)]) or 1) for v in P])
        x0, y0 = int(np.floor(U[:, 0].min() - 1)), int(np.floor(U[:, 1].min() - 1))
        x1, y1 = int(np.ceil(U[:, 0].max() + 1)), int(np.ceil(U[:, 1].max() + 1))
        T = np.array([[U[0, 0] - U[2, 0], U[1, 0] - U[2, 0]], [U[0, 1] - U[2, 1], U[1, 1] - U[2, 1]]])
        if abs(np.linalg.det(T)) < 1e-9: continue
        Ti = np.linalg.inv(T)
        for j in range(max(y0, 0), min(y1, H)):
            for i in range(max(x0, 0), min(x1, W)):
                a, b = Ti @ (np.array([i + .5, j + .5]) - U[2]); c = 1 - a - b; m = min(a, b, c)
                if m < -.35 or m <= best[j, i]: continue  # a little past the edges too, so no seam shows
                w = np.clip([a, b, c], 0, None); w /= w.sum()
                best[j, i] = m; owner[j, i] = part; pos[j, i] = w @ P
                n = w @ N; nrm[j, i] = n / (np.linalg.norm(n) or 1)
lit = np.clip(nrm @ LIGHT, 0, 1) ** 2.6  # only the planes turned to the light catch it
lit = np.where(owner == 'torso', lit * np.clip((pos[..., 2] - .43) / .1, .3, 1), lit)  # the trunk's lower edge fades into the legs: no line
col = DARK + (LIT - DARK) * lit[..., None]
col[best < -1e8] = DARK
for part in ('glow_eye_L', 'glow_hl_L'):  # flat-projected glow parts are painted by island position, not by light
    owner[rect[part][1]:rect[part][1] + rect[part][3], rect[part][0]:rect[part][0] + rect[part][2]] = part

# eyes: a glossy magenta disc, softly lighter at the upper left, deeper magenta towards the lower right rim
x0, y0, w, h = rect['glow_eye_L']
for yy in range(h):
    for xx in range(w):
        u, v = (xx + .5) / w * 2 - 1, (yy + .5) / h * 2 - 1
        d = min(1.0, (u * u + v * v) ** .5)
        lift = max(0.0, 1 - ((u + .3) ** 2 + (v + .3) ** 2) ** .5 / 1.1) ** 1.5
        rim = max(0.0, d - .35) / .65 * max(.25, (u + v + 1.4) / 2.8)
        col[y0 + yy, x0 + xx] = L(230, 20, 190) * (1 + .55 * lift) * (1 - .55 * rim ** 1.3)
x0, y0, w, h = rect['glow_hl_L']
col[y0:y0 + h, x0:x0 + w] = L(250, 200, 240)  # pale pink, as drawn

# the mouth, found by 3D position on the front of the face
face = (owner == 'head') & (nrm[..., 1] < -.2)
X, Z = pos[..., 0], pos[..., 2] - MZ
def shape(hx, hz, dz=0.0, k=2.0):  # a rounded rectangle (superellipse) on the face
    return face & ((np.abs(X) / hx) ** (2 * k) + (np.abs(Z - dz) / hz) ** (2 * k) <= 1)
PINK, DEEP = L(247, 168, 224), L(196, 82, 150)
area = face & (np.abs(X) < .045) & (np.abs(Z) < .026)
ys, xs = np.nonzero(area)
tx, ty, tw, th = int(xs.min()) - 1, int(ys.min()) - 1, int(xs.max() - xs.min()) + 3, int(ys.max() - ys.min()) + 3
mx, my, mw, mh = rect['mouth']; fw = mw // 3
assert tw <= fw and th <= mh, 'mouth target %dx%d does not fit the %dx%d frames' % (tw, th, fw, mh)
bare = col.copy()
col[shape(.033, .009, k=4)] = PINK  # the closed dash, painted on the face itself
frames = {}
for i, (name, outer, inner) in enumerate((('closed', None, None), ('half', (.03, .013), (.022, .006)), ('open', (.026, .021), (.019, .014)))):
    fx = mx + i * fw; frames[name] = [fx, my, tw, th]
    patch = (bare if outer else col)[ty:ty + th, tx:tx + tw].copy()
    if outer:
        patch = np.where(shape(*outer, k=1.6)[ty:ty + th, tx:tx + tw, None], PINK, patch)
        patch = np.where(shape(*inner, k=1.6)[ty:ty + th, tx:tx + tw, None], DEEP, patch)
    col[my:my + th, fx:fx + tw] = patch
Image.fromarray((srgb(col) * 255).round().clip(0, 255).astype(np.uint8)).save(os.path.join(OUT, 'texture.png'))
ma = {'target': [tx, ty, tw, th], 'frames': frames}
json.dump(ma, open(os.path.join(OUT, 'mouth_anim.json'), 'w'))
isl['mouth_anim'] = ma; json.dump(isl, open(os.path.join(OUT, 'islands.json'), 'w'))
print('painted', OUT, 'mouth target', ma['target'])
