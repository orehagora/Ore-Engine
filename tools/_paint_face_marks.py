"""Face marks painted over ps1face's face for the head donors of 26 Nov 2026 (used by their paint_texture.py):
ring_eyes (large round irises with a dark ring, a pupil and a glint) and beard_line (chinstrap along the jaw joined to
a goatee, plus a thin moustache). All in the head island's own texture pixels, drawn at 4x and scaled down."""
import numpy as np
from PIL import Image, ImageDraw, ImageColor


def _mask(head, w, h, S, below):
    m = Image.new('L', (w * S, h * S), 0)
    d = ImageDraw.Draw(m)
    x0, y0 = head['rect'][:2]
    for poly in head['polys']:
        if sum(p[1] for p in poly) / len(poly) - y0 >= below:
            d.polygon([((p[0] - x0) * S, (p[1] - y0) * S) for p in poly], fill=255)
    return np.asarray(m, float) / 255


def _blend(img, rect, over, alpha):
    x, y, w, h = rect
    base = np.asarray(img.crop((x, y, x + w, y + h)).resize((w * 4, h * 4), Image.NEAREST), float)
    out = base * (1 - alpha[..., None]) + over * alpha[..., None]
    img.paste(Image.fromarray(np.uint8(np.clip(out, 0, 255))).resize((w, h), Image.LANCZOS), (x, y))


def ring_eyes(img, head, iris='#f2c21a', ring='#2a160c', r=2.3):
    S = 4
    x0, y0, w, h = head['rect']
    fm = head['face_marks']
    yy, xx = np.mgrid[:h * S, :w * S].astype(float) / S
    col = np.zeros((h * S, w * S, 3)); a = np.zeros((h * S, w * S))
    for key in ('eye_on_image_left', 'eye_on_image_right'):
        ex, ey, ew, eh = fm[key]
        cx, cy = ex - x0 + ew / 2, ey - y0 + eh / 2 + .2
        d = np.hypot(xx - cx, (yy - cy) * 1.05)
        a = np.maximum(a, (d < r + .6).astype(float))
        c = np.where((d < r + .6)[..., None], np.array(ImageColor.getrgb(ring), float), 0)
        c = np.where((d < r - .2)[..., None], np.array(ImageColor.getrgb(iris), float) * (1.05 - .25 * np.clip((yy - cy + r) / (2 * r), 0, 1))[..., None], c)
        c = np.where(((d > r * .5) & (d < r * .7))[..., None], np.array(ImageColor.getrgb(ring), float) * 1.4, c)  # the inner ring
        c = np.where((d < r * .32)[..., None], np.array([20, 12, 8], float), c)
        c = np.where((np.hypot(xx - cx + r * .45, yy - cy + r * .45) < .55)[..., None], np.array([255, 250, 230], float), c)
        col = np.where((d < r + .6)[..., None], c, col)
    _blend(img, head['rect'], col, a)
    return img


def beard_line(img, head, colour='#24160e', width=1.6, goatee=(2.2, 6.0), tash=True, inset=0.0, alpha=.88):
    """inset: pixels in from the island's jaw edge (that edge is the side of the jaw, seen edge-on from the front)."""
    S = 4
    x0, y0, w, h = head['rect']
    fm = head['face_marks']
    mx, my = fm['mouth'][0] - x0, fm['mouth'][1] - y0
    nose_y = fm['nose'][1] - y0
    m = _mask(head, w, h, S, 0)
    yy, xx = np.mgrid[:h * S, :w * S].astype(float) / S
    def erode(k):  # towards the inside of the jaw (sides and bottom)
        e = m.copy()
        for dx, dy in ((k, 0), (-k, 0), (0, -k), (k // 2, -k), (-k // 2, -k)):
            e = np.minimum(e, np.roll(np.roll(m, dx, 1), dy, 0))
        return e
    band = np.clip(erode(int(inset * S)) - erode(int((inset + width) * S)), 0, 1) * (yy > nose_y + 1.5)
    gw, gh = goatee
    goat = ((np.abs(xx - mx) < gw * (1 - .25 * np.clip((yy - my - 2) / gh, 0, 1))) & (yy > my + 2.6) & (yy < my + 2.6 + gh)).astype(float) * m
    a = np.clip(band + goat, 0, 1) * alpha
    if tash:
        a = np.maximum(a, ((np.abs(xx - mx) < 4.2) & (np.abs(yy - (my - 2.1)) < .55)).astype(float) * alpha * .9)
    _blend(img, head['rect'], np.array(ImageColor.getrgb(colour), float), a)
    return img


def brows(img, head, colour='#1e120a', lift=2.6, thick=1.3, tilt=1.2):
    """Thick angled brows over the eye boxes: the inner end low (stern), the outer end higher."""
    S = 4
    x0, y0, w, h = head['rect']
    fm = head['face_marks']
    yy, xx = np.mgrid[:h * S, :w * S].astype(float) / S
    a = np.zeros((h * S, w * S))
    mid = (fm['eye_on_image_left'][0] + fm['eye_on_image_right'][0] + fm['eye_on_image_right'][2]) / 2 - x0
    for key in ('eye_on_image_left', 'eye_on_image_right'):
        ex, ey, ew, eh = fm[key]; ex -= x0; ey -= y0
        inner = ex + ew if ex + ew / 2 < mid else ex
        outer = ex if inner == ex + ew else ex + ew
        t = np.clip((xx - inner) / (outer - inner), 0, 1)
        line = ey - lift + tilt * .5 - tilt * t           # inner end lower, outer end higher
        inside = ((xx - min(inner, outer)) >= -.3) & ((xx - max(inner, outer)) <= .3)
        a = np.maximum(a, (inside & (np.abs(yy - line) < thick * (1 - .4 * t))).astype(float))
    _blend(img, head['rect'], np.array(ImageColor.getrgb(colour), float), a * .92)
    return img

def big_eyes(img, head, iris='#f4c418', ring='#1e100a', rx=4.4, ry=3.7, lid=1.1, apart=0.0, flat=False, rim=1.18):
    """Large round anime eyes over the eye boxes (try 2 of ctho: each about a quarter of the face wide): a dark outline
    with a heavy upper lid, a yellow iris filling the eye, a dark inner ring, a pupil and a glint."""
    S = 4
    x0, y0, w, h = head['rect']
    fm = head['face_marks']
    yy, xx = np.mgrid[:h * S, :w * S].astype(float) / S
    col = np.zeros((h * S, w * S, 3)); a = np.zeros((h * S, w * S))
    dark, yel = np.array(ImageColor.getrgb(ring), float), np.array(ImageColor.getrgb(iris), float)
    for key in ('eye_on_image_left', 'eye_on_image_right'):
        ex, ey, ew, eh = fm[key]
        cx, cy = ex - x0 + ew / 2, ey - y0 + eh / 2
        cx += apart if cx > w / 2 else -apart  # set wider apart
        d = np.hypot((xx - cx) / rx, (yy - cy) / ry)
        out = d < rim
        c = np.where(out[..., None], dark, 0)
        c = np.where((d < .92)[..., None], yel * ((np.ones_like(d) if flat else 1.08 - .3 * np.clip((yy - cy + ry) / (2 * ry), 0, 1)))[..., None], c)
        c = np.where(((d > .5) & (d < .66))[..., None], dark * 1.3, c)
        c = np.where((d < .3)[..., None], np.array([16, 10, 6], float), c)
        c = np.where((np.hypot(xx - cx + rx * .4, yy - cy + ry * .4) < .7)[..., None], np.array([255, 250, 235], float), c)
        lidm = (d < rim + .25) & (yy < cy - ry * .45) & (np.abs(xx - cx) < rx * 1.2) & (yy > cy - ry * rim - lid)
        c = np.where(lidm[..., None], dark, c)
        col = np.where((out | lidm)[..., None], c, col); a = np.maximum(a, (out | lidm).astype(float))
    _blend(img, head['rect'], col, a)
    return img
