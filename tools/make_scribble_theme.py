"""Draws the scribble shell theme's eight PNGs (assets/menus/themes/scribble/), drawn over the theme's black panels:
black charcoal bodies outlined in grainy white chalk with a grey smudge either side, pink details with a pale rim. Style source: the owner's
drawings in that folder's reference/ (never used as pixels). Deterministic (fixed seed) and silent.

    python tools/make_scribble_theme.py
"""
from pathlib import Path

import numpy as np
from PIL import Image

OUT = Path(__file__).resolve().parent.parent / "assets" / "menus" / "themes" / "scribble"
BLACK = (0.04, 0.04, 0.045)
PINK = (0xF0 / 255, 0x7F / 255, 0xD6 / 255)
PALE_PINK = (0xF2 / 255, 0xB3 / 255, 0xE0 / 255)
RIM = (0.86, 0.85, 0.86)
CHALK = (0.95, 0.94, 0.95)
DEEP_PINK = (0xCC / 255, 0x4C / 255, 0xA3 / 255)  # the chosen button's fill: strong pink still, dark enough for white words
rng = np.random.default_rng(20261208)


def noise(h, w, cell):
    """Smooth value noise in about [-1, 1], one random value per cell."""
    gh, gw = h // cell + 3, w // cell + 3
    grid = Image.fromarray(rng.uniform(-1, 1, (gh, gw)).astype(np.float32))
    return np.asarray(grid.resize((gw * cell, gh * cell), Image.BICUBIC))[:h, :w]


def grain(h, w):
    """Per-pixel charcoal tooth, lightly softened."""
    g = rng.uniform(-1, 1, (h, w)).astype(np.float32)
    p = np.pad(g, 1, mode="edge")
    return (p[:-2, 1:-1] + p[2:, 1:-1] + p[1:-1, :-2] + p[1:-1, 2:] + 2 * g) / 6 * 1.6


def rounded_box(x, y, x0, y0, x1, y1, r):
    """Signed distance to a rounded rectangle (negative inside)."""
    cx, cy, hx, hy = (x0 + x1) / 2, (y0 + y1) / 2, (x1 - x0) / 2 - r, (y1 - y0) / 2 - r
    qx, qy = np.abs(x - cx) - hx, np.abs(y - cy) - hy
    return np.hypot(np.maximum(qx, 0), np.maximum(qy, 0)) + np.minimum(np.maximum(qx, qy), 0) - r


def ellipse(x, y, cx, cy, rx, ry):
    k = np.hypot((x - cx) / rx, (y - cy) / ry)
    return (k - 1) * min(rx, ry)


class Sheet:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.y, self.x = np.mgrid[0:h, 0:w].astype(np.float32) + 0.5
        self.rgb = np.zeros((h, w, 3), np.float32)  # premultiplied
        self.a = np.zeros((h, w), np.float32)

    def over(self, colour, alpha):
        alpha = np.clip(alpha, 0, 1)
        self.rgb = self.rgb * (1 - alpha[..., None]) + np.array(colour, np.float32) * alpha[..., None]
        self.a = self.a * (1 - alpha) + alpha

    def wobble(self, amount, cell=16):
        """Edge drift: amount (scalar or per pixel) times smooth noise, plus a little fine shake."""
        return amount * noise(self.h, self.w, cell) + 0.5 * noise(self.h, self.w, 4)

    def chalk(self, d, line=3.0, smudge=4.0, fill=BLACK, wobble=1.5):
        """A body filled with `fill` (None: left see-through) and outlined by a grainy white chalk stroke centred on
        its edge, with a grey smudge fading out on both sides of the stroke into the black."""
        d = d + self.wobble(wobble)
        if fill is not None:
            self.over(fill, 0.5 - d / 1.2)
            speck = np.clip(grain(self.h, self.w) * 1.3 - 0.6, 0, 1)  # the stick's tooth in the fill
            self.over((0.2,) * 3 if fill == BLACK else RIM, np.clip(-d / 3, 0, 1) * speck * 0.5)
        ring = np.abs(d) - line / 2
        if smudge > 0:
            haze = np.clip(1 - ring / smudge, 0, 1) ** 1.6 * np.clip(0.55 + 0.5 * grain(self.h, self.w), 0, 1)
            self.over((0.5,) * 3, np.where(ring > 0, haze * 0.75, 0))
        tooth = grain(self.h, self.w)
        body = np.clip(0.5 - ring / 1.3 + tooth * 0.7 * np.exp(-(ring / 1.6) ** 2), 0, 1)
        self.over(CHALK, body * np.clip(0.75 + 0.35 * grain(self.h, self.w), 0, 1))

    def pink(self, d, colour=PINK, wobble=1.2, rim=2.4):
        """A pink patch with the pale grey-white rim the reference eyes have."""
        d = d + self.wobble(wobble, 10)
        tooth = grain(self.h, self.w)
        self.over(RIM, 0.5 - (d - rim) / 1.2 + tooth * 0.5 * np.exp(-((d - rim) / 2) ** 2))
        self.over(colour, 0.5 - d / 1.2 + tooth * 0.5 * np.exp(-(d / 2) ** 2))

    def save(self, name):
        a = np.clip(self.a, 0, 1)
        rgb = np.where(a[..., None] > 1e-4, self.rgb / np.maximum(a[..., None], 1e-4), 0)
        px = np.dstack([np.clip(rgb, 0, 1), a]) * 255 + 0.5
        Image.fromarray(px.astype(np.uint8)).save(OUT / name, optimize=True)


def slice_wobble(s, cut_x, cut_y=None, big=3.0, small=0.7):
    """Big wobble deep in the corner/cap zones only, easing to small at the cut: the stretched middles stay
    near-straight and nothing steps where the slices meet."""
    k = np.clip((cut_x - np.minimum(s.x, s.w - s.x)) / cut_x, 0, 1)
    if cut_y is not None:
        k = np.minimum(k, np.clip((cut_y - np.minimum(s.y, s.h - s.y)) / cut_y, 0, 1))
    return small + (big - small) * k * k


def strip(name, inner=None):
    s = Sheet(360, 80)
    wob = slice_wobble(s, 50)
    body = rounded_box(s.x, s.y, 10, 10, 350, 70, 22)
    s.chalk(body, line=9, smudge=6, fill=DEEP_PINK if inner == "pink" else BLACK, wobble=wob)  # 80 -> 16 px: the line stays 2 px
    if inner == "underline":  # the header: a pale-pink smudge along its foot
        s.pink(rounded_box(s.x, s.y, 34, 54, 326, 59, 2.5), PALE_PINK, wobble=wob * 0.4, rim=0)
    s.save(name)


def frame():
    s = Sheet(960, 540)
    wob = slice_wobble(s, 52, 52, big=1.6, small=0.7)
    # one thick chalk stroke inside the 24 px the rails are sampled from; a tight corner so the 38 px corner piece
    # over the TV's top edge reads as the same line, not a curl
    s.chalk(rounded_box(s.x, s.y, 11, 11, 949, 529, 8), line=12, smudge=6, fill=None, wobble=wob)
    s.save("frame.png")


def icon(name, draw):
    s = Sheet(64, 64)
    draw(s)
    s.save(name)


def eye(s):
    s.chalk(ellipse(s.x, s.y, 32, 32, 26, 26), line=3.5, smudge=2.5)
    s.pink(ellipse(s.x, s.y, 31, 31, 12, 17))


def segment(x, y, ax, ay, bx, by, r):
    dx, dy = bx - ax, by - ay
    t = np.clip(((x - ax) * dx + (y - ay) * dy) / (dx * dx + dy * dy), 0, 1)
    return np.hypot(x - ax - t * dx, y - ay - t * dy) - r


def pick(s):
    # a thick handle up to the right, and a chunky crescent head across its top, inside a 7 px margin
    handle = segment(s.x, s.y, 17, 51, 37, 28, 4.5)
    ux, uy = 0.655, -0.756  # the handle's direction
    cx, cy = 28, 39
    along = (s.x - cx) * ux + (s.y - cy) * uy
    head = np.maximum(np.abs(np.hypot(s.x - cx, s.y - cy) - 21) - 4.5, 13 - along)
    s.chalk(np.minimum(handle, head), line=3, smudge=2, wobble=0.8)
    s.pink(ellipse(s.x, s.y, 49, 33, 2.6, 2.6), rim=1.0)
    s.pink(ellipse(s.x, s.y, 24, 15, 2.6, 2.6), rim=1.0)


def triangle(x, y, points):
    """Distance-like field for a triangle: the largest signed distance to its three edges (negative inside)."""
    (x0, y0), (x1, y1), (x2, y2) = points
    turn = np.sign((x1 - x0) * (y2 - y0) - (y1 - y0) * (x2 - x0))
    edges = []
    for (ax, ay), (bx, by) in (((x0, y0), (x1, y1)), ((x1, y1), (x2, y2)), ((x2, y2), (x0, y0))):
        length = np.hypot(bx - ax, by - ay)
        edges.append(-turn * ((bx - ax) * (y - ay) - (by - ay) * (x - ax)) / length)
    return np.maximum.reduce(edges)


def refresh(s):
    angle = np.arctan2(s.y - 33, s.x - 32)
    ring = np.abs(np.hypot(s.x - 32, s.y - 33) - 18) - 5.5
    ring = np.maximum(ring, np.where((angle < -1.05) & (angle > -2.3), 6.0, -6.0))  # the gap the arrow points across
    end = -1.05
    px, py = 32 + 18 * np.cos(end), 33 + 18 * np.sin(end)  # the ring's end, where the arrowhead sits
    rx, ry = np.cos(end), np.sin(end)  # outward
    tx, ty = np.sin(end), -np.cos(end)  # along the ring, into the gap
    head = triangle(s.x, s.y, [(px + rx * 12, py + ry * 12), (px - rx * 12, py - ry * 12), (px + tx * 13, py + ty * 13)])
    s.chalk(np.minimum(ring, head), line=3, smudge=2, wobble=0.8)
    s.pink(ellipse(s.x, s.y, 32, 33, 4, 4), rim=1.2)


def person(s):
    head = ellipse(s.x, s.y, 32, 25, 17, 16)
    body = np.maximum(ellipse(s.x, s.y, 32, 62, 22, 19), s.y - 58)
    s.chalk(np.minimum(head, body), line=3.2, smudge=2.5, wobble=1.0)
    s.pink(ellipse(s.x, s.y, 25, 24, 4, 6), rim=1.2)
    s.pink(ellipse(s.x, s.y, 39, 24, 4, 6), rim=1.2)


if __name__ == "__main__":
    OUT.mkdir(parents=True, exist_ok=True)
    strip("button.png")
    strip("active.png", "pink")
    strip("header.png", "underline")
    frame()
    icon("eye.png", eye)
    icon("pick.png", pick)
    icon("refresh.png", refresh)
    icon("person.png", person)
