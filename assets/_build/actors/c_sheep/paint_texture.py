"""Paint c_sheep (cute sheep) in the exported UV layout: cream lumpy wool (body and head cap), dark plum-grey face and
ears, tall dark eyes with one white highlight and a thin upper lid, round pink blush, a small nose mark and a smile;
thin dark arms, hoof mittens with a dark cleft, dark legs, hooves with a cleft; red ribbon collar, gold bell.
Lighting is BAKED from the exported mesh (mesh.json: every triangle's world position + texture pixel): each pixel gets
the smooth normal of its triangle, a key light from the upper front (the picture's light, from the viewer's upper left)
and a convexity term (vertex minus the mean of its neighbours, along the normal) so every wool lump reads lit on top
and shaded in its valleys. Front-facing triangles are drawn last, so front-projected islands show the front.
Colours are the picture's measured colours times a calibration in linear light (Ore shows paint ~1.45x brighter).
python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)"""
import json
from collections import defaultdict
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageDraw

ROOT = Path(__file__).resolve().parent
S = 4
# measured off library/refs/streamer_cute_sheep_ref.png
EAR = '#5d4d50'
WOOL, WOOLD, FACE, LIMB, HAND, LEG, HOOF = '#ecdcc0', '#c9b392', '#665456', '#54494b', '#53413c', '#3a3133', '#3f3639'
RED, GOLD, EYE, BLUSH = '#b4241e', '#e2b158', '#241914', '#a8676c'
CAL = {WOOL: .30, WOOLD: .30, FACE: .37, EAR: .26, LIMB: .42, HAND: .4, LEG: .75, HOOF: .7,  # try 2: Ore shot vs picture
       RED: .44, GOLD: .44, EYE: .8, BLUSH: .5}
KEY = np.array([-.35, -.8, .5]); KEY = KEY / np.linalg.norm(KEY)


def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): c = np.clip(c, 0, 1); return np.where(c <= .0031308, c * 12.92, 1.055 * c ** (1 / 2.4) - .055)
def col(h, k=1.0): return srgb(lin(np.array(ImageColor.getrgb(h), float) / 255) * CAL.get(h, .5) * k) * 255
def fade(a): t = np.clip(a, 0, 1); return t * t * (3 - 2 * t)


def smooth_normals(tris):
    """per triangle corner: smooth normal (area-weighted over equal positions) and convexity along it"""
    key = lambda p: (round(p[0], 4), round(p[1], 4), round(p[2], 4))
    nsum, nbr = defaultdict(lambda: np.zeros(3)), defaultdict(set)
    for t in tris:
        P = [np.array(c[:3]) for c in t]
        fn = np.cross(P[1] - P[0], P[2] - P[0])
        for i in range(3):
            nsum[key(t[i])] += fn
            for j in range(3):
                if j != i: nbr[key(t[i])].add(key(t[j]))
    out = []
    for t in tris:
        cs = []
        for c in t:
            k = key(c); n = nsum[k]; n = n / (np.linalg.norm(n) or 1)
            nb = np.mean([np.array(q) for q in nbr[k]], 0)
            cs.append((n, float(np.dot(np.array(k) - nb, n))))
        out.append(cs)
    return out


def bake(atlas, mask, tris, info, colour):
    """rasterise each triangle at its texture pixels; colour(p, n, bump) -> rgb for one pixel"""
    order = sorted(range(len(tris)), key=lambda i: -np.mean([info[i][k][0][1] for k in range(3)]))  # back-facing first
    for i in order:
        t = tris[i]; uv = np.array([c[3:5] for c in t]); P = np.array([c[:3] for c in t])
        x0, y0 = np.floor(uv.min(0)).astype(int); x1, y1 = np.ceil(uv.max(0)).astype(int)
        (ax, ay), (bx, by), (cx, cy) = uv
        den = (by - cy) * (ax - cx) + (cx - bx) * (ay - cy)
        if abs(den) < 1e-9: continue
        for py in range(max(y0 - 1, 0), min(y1 + 1, atlas.shape[0])):
            for px in range(max(x0 - 1, 0), min(x1 + 1, atlas.shape[1])):
                X, Y = px + .5, py + .5
                w0 = ((by - cy) * (X - cx) + (cx - bx) * (Y - cy)) / den
                w1 = ((cy - ay) * (X - cx) + (ax - cx) * (Y - cy)) / den
                w2 = 1 - w0 - w1
                if min(w0, w1, w2) < -.08: continue
                w = np.clip([w0, w1, w2], 0, 1); w = w / w.sum()
                p = w @ P
                n = sum(w[k] * info[i][k][0] for k in range(3)); n = n / (np.linalg.norm(n) or 1)
                bump = sum(w[k] * info[i][k][1] for k in range(3))
                atlas[py, px] = colour(p, n, bump); mask[py, px] = True


def dilate(atlas, mask, rect):
    x, y, w, h = rect
    a, m = atlas[y:y + h, x:x + w], mask[y:y + h, x:x + w]
    for _ in range(6):
        if m.all(): break
        acc = np.zeros_like(a); cnt = np.zeros(m.shape)
        for dy, dx in ((0, 1), (0, -1), (1, 0), (-1, 0)):
            sm = np.roll(m, (dy, dx), (0, 1)); sa = np.roll(a, (dy, dx), (0, 1))
            acc += sa * sm[..., None]; cnt += sm
        fill = (~m) & (cnt > 0)
        a[fill] = acc[fill] / cnt[fill][..., None]; m = m | fill
    a[~m] = a[m].mean(0) if m.any() else a[~m]


def light(n, lo=.58, k=.5):
    return lo + k * max(0.0, float(n @ KEY)) + .1 * n[2]


rng = np.random.RandomState(3)
def grain(): return 1 + .06 * (rng.rand() - .5) * 2


PUFF = .13  # wool puff size (picture: 9-12 cm puffs on the body)
_g = np.mgrid[-.5:.5:PUFF, -.4:.4:PUFF, 0:1.25:PUFF].reshape(3, -1).T
CENTRES = _g + (np.random.RandomState(7).rand(*_g.shape) - .5) * PUFF * .8


def wool(p, n, bump):  # cloud puffs (3D cells): each puff a lit dome, dark creases where two puffs meet
    q = p - CENTRES; d = np.einsum('ij,ij->i', q, q); i1, i2 = np.argsort(d)[:2]
    f1, f2 = np.sqrt(d[i1]), np.sqrt(d[i2])
    qt = q[i1] - (q[i1] @ n) * n
    pn = n + qt / (PUFF * .55); pn = pn / np.linalg.norm(pn)
    crease = fade(1 - (f2 - f1) / .014)
    l = (.62 + .5 * max(0.0, float(pn @ KEY)) + .1 * pn[2]) * (1 - .1 * crease) * (1 + np.clip(bump * 6, -.15, .1)) * grain()
    valley = .25 * crease
    return np.clip((col(WOOL) * (1 - valley) + col(WOOLD) * valley) * l, 0, 255)


def plain(h, lo=.62, k=.48):
    return lambda p, n, bump: col(h) * light(n, lo, k) * grain()


def hand(p, n, bump):  # hoof mitten: a dark cleft up the front of the lower half
    c = col(HAND) * light(n, .62, .5) * grain()
    x = abs(p[0]) - (.378 + (.41 - p[2]) * .93)          # distance from the hand's centre line (it hangs along the forearm)
    cleft = np.exp(-(x / .006) ** 2) * fade((.36 - p[2]) / .015) * (n[1] < -.2)
    return c * (1 - .55 * cleft)


def foot(p, n, bump):  # hoof: darker sole rim, a cleft at the front
    c = col(HOOF) * light(n, .62, .5) * grain()
    cleft = np.exp(-((abs(p[0]) - .136) / .006) ** 2) * (p[1] < -.03)
    return c * (1 - .5 * cleft) * (1 - .25 * fade((.012 - p[2]) / .012))


def leg(p, n, bump): return col(LEG) * light(n, .6, .45) * (1 - .25 * fade((.16 - p[2]) / .05))


def bell(p, n, bump):  # gold with a bright rim and a dark mouth slot at the bottom front
    c = col(GOLD) * light(n, .55, .75) * (1 + .25 * max(0.0, float(n @ KEY)) ** 8)
    slot = np.exp(-(p[0] / .012) ** 2) * fade((.565 - p[2]) / .01)
    return c * (1 - .6 * slot)


def ribbon(p, n, bump):
    edge = np.exp(-((p[2] - .64 + .02 * max(0.0, -(p[1] + .035) / .15)) / .004) ** 2) + np.exp(-((p[2] - .668 + .02 * max(0.0, -(p[1] + .035) / .15)) / .004) ** 2)
    return col(RED) * light(n, .6, .5) * (1 - .3 * min(1, edge))


PAINT = {'hips': wool, 'torso': wool, 'brows': wool, 'neck': plain(FACE, .45, .3), 'ears': plain(EAR, .55, .55), 'head': plain(FACE, .62, .5),
         'uparm_L': plain(LIMB), 'forearm_L': plain(LIMB), 'hand_L': hand, 'thigh_L': leg, 'shin_L': leg, 'foot_L': foot,
         'bell': bell, 'ribbon': ribbon}


def face(img, box, rect, open_=0.0):
    """draw the face on the head island (4x supersampled crop of the baked head)"""
    (x0, _, z0), (x1, _, z1) = box
    hx, hy, w, h = rect
    big = img.crop((hx, hy, hx + w, hy + h)).resize((w * S, h * S), Image.BICUBIC)
    d = ImageDraw.Draw(big, 'RGBA')
    P = lambda X, Z: ((.5 + (X - x0) / (x1 - x0) * (w - 1)) * S, (.5 + (1 - (Z - z0) / (z1 - z0)) * (h - 1)) * S)
    T = lambda c, a=255: tuple(int(v) for v in c) + (a,)
    eye = T(col(EYE))
    for sx in (-1, 1):
        cx, cz = sx * .093, .80
        for k, a in ((1.5, 40), (1.25, 70), (1.0, 140)):  # round soft pink blush
            d.ellipse([*P(sx * .128 - .03 * k, .758 + .02 * k), *P(sx * .128 + .03 * k, .758 - .02 * k)], fill=T(col(BLUSH), a))
        d.ellipse([*P(cx - .026, cz + .042), *P(cx + .026, cz - .042)], fill=eye)                          # tall dark oval
        d.arc([*P(cx - .032, cz + .05), *P(cx + .032, cz - .03)], 200, 340, fill=eye, width=int(S * 1.2))  # thin upper lid
        hx_ = cx - .009
        d.rectangle([*P(hx_ - .009, cz + .028), *P(hx_ + .007, cz + .01)], fill=(238, 234, 226, 255))     # one highlight
    d.ellipse([*P(-.011, .768), *P(.011, .756)], fill=T(col(EYE, 1.6)))                                    # nose mark
    dark = T(col(EYE))
    if open_ <= 0:
        d.arc([*P(-.048, .764), *P(.048, .712)], 15, 165, fill=dark, width=int(S * 2.3))
    else:
        dz = .022 * open_
        d.chord([*P(-.042, .748), *P(.042, .718 - dz)], 0, 180, fill=(38, 14, 14, 255))
        d.ellipse([*P(-.02, .728 - dz * .3), *P(.02, .716 - dz)], fill=T(col('#c8606a', 1.2)))
    return big.resize((w, h), Image.LANCZOS)


def main():
    spec = json.loads((ROOT / 'islands.json').read_text()); marks = json.loads((ROOT / 'marks.json').read_text())
    mesh = json.loads((ROOT / 'mesh.json').read_text())
    W, H = spec['texture']
    atlas = np.zeros((H, W, 3)); atlas[:] = col(WOOL); mask = np.zeros((H, W), bool)
    by = defaultdict(list)
    for t, pn in zip(mesh['tris'], mesh['parts']): by[pn].append(t)
    for e in spec['islands']:
        pn = e['part']
        if e['shares'] or pn == 'mouth': continue
        tris = by[pn]; info = smooth_normals(tris)
        bake(atlas, mask, tris, info, PAINT[pn])
        dilate(atlas, mask, e['rect'])
    img = Image.fromarray(np.uint8(np.clip(atlas, 0, 255)))
    rect = next(e['rect'] for e in spec['islands'] if e['part'] == 'head')
    base = img.copy()
    img.paste(face(base, marks['head_box'], rect), tuple(rect[:2]))
    ma = spec['mouth_anim']; tx, ty, tw, th = ma['target']
    mx, my, mw, mh = next(e['rect'] for e in spec['islands'] if e['part'] == 'mouth')
    ring = np.asarray(base.crop((tx - 2, ty - 2, tx + tw + 2, ty + th + 2)), float).reshape(-1, 3).mean(0)
    img.paste(tuple(int(c) for c in ring), (mx, my, mx + mw, my + mh))   # the face's colour round the frames (mip blending)
    for n, o in (('closed', 0), ('half', .5), ('open', 1)):
        f = face(base, marks['head_box'], rect, o)
        img.paste(f.crop((tx - rect[0], ty - rect[1], tx - rect[0] + tw, ty - rect[1] + th)), tuple(ma['frames'][n][:2]))
    img.save(ROOT / 'texture.png'); print('painted', img.size)


if __name__ == '__main__':
    main()
