"""Draws the "ore" shell theme (assets/menus/themes/ore/) and the engine icon (engine/shell/ore-engine.ico) from the
owner's Ore Engine logo (ore/reference/ore-engine-logo.png): flat charcoal bodies with chamfered, hexagon-cut corners,
a slate edge, and a glowing pink for the chosen button, like the cracked rock in the logo. Silent, deterministic.

    python tools/make_ore_theme.py
"""
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "assets" / "menus" / "themes" / "ore"
LOGO = OUT / "reference" / "ore-engine-logo.png"
CHARCOAL = (0x2a, 0x2e, 0x36)
SLATE = (0x55, 0x5b, 0x68)
PANEL = (0x1a, 0x1d, 0x23)  # theme.json "panel"
PINK = (0xff, 0x2f, 0xb4)


def chamfer(x, y, x0, y0, x1, y1, cut):
    """Distance-like field of a rectangle with 45-degree cut corners (negative inside)."""
    cx, cy, hx, hy = (x0 + x1) / 2, (y0 + y1) / 2, (x1 - x0) / 2, (y1 - y0) / 2
    qx, qy = np.abs(x - cx) - hx, np.abs(y - cy) - hy
    return np.maximum(np.maximum(qx, qy), (qx + qy + cut) / np.sqrt(2))


class Sheet:
    def __init__(self, w, h):
        self.y, self.x = np.mgrid[0:h, 0:w].astype(np.float32) + 0.5
        self.rgb = np.zeros((h, w, 3), np.float32)  # premultiplied
        self.a = np.zeros((h, w), np.float32)

    def over(self, colour, alpha):
        alpha = np.clip(alpha, 0, 1)[..., None]
        self.rgb = self.rgb * (1 - alpha) + np.array(colour, np.float32) / 255 * alpha
        self.a = self.a * (1 - alpha[..., 0]) + alpha[..., 0]

    def fill(self, d, colour):
        self.over(colour, 0.5 - d)

    def line(self, d, colour, width):
        self.over(colour, 0.5 - (np.abs(d) - width / 2))

    def save(self, name):
        a = self.a[..., None]
        rgb = np.where(a > 1e-4, self.rgb / np.maximum(a, 1e-4), 0)
        Image.fromarray((np.dstack([np.clip(rgb, 0, 1), self.a]) * 255 + 0.5).astype(np.uint8)).save(OUT / name, optimize=True)


def strip(name, kind):
    # The body fills the whole sheet, so the drawn shape is the widget's rect (no inset margin to misalign).
    s = Sheet(360, 80)
    body = chamfer(s.x, s.y, 0.5, 0.5, 359.5, 79.5, 30)  # the slants stay inside the 50 px caps
    s.fill(body, CHARCOAL)
    if kind == "active":  # pink glow rising from the foot, edged in pink
        glow = np.clip((s.y - 14) / 58, 0, 1) ** 1.4
        s.over(PINK, np.clip(0.5 - body, 0, 1) * glow * 0.85)
        s.line(body + 4, PINK, 8)
    elif kind == "header":  # title strips: a pink edge, no seam through the middle (controls sit on it)
        s.line(body + 3, PINK, 6)
    else:
        s.line(body + 4, SLATE, 8)
    s.save(name)


def frame():
    # Everything within the 24 px rail band (theme.json "frame_corner": 24), so corners and rails share one scale:
    # a panel-coloured band with a slate rim and a cut corner outside, a straight pink line on the opening's edge.
    s = Sheet(960, 540)
    outer = chamfer(s.x, s.y, 0, 0, 960, 540, 10)
    s.fill(outer, PANEL)
    s.line(outer + 1.5, SLATE, 3)
    opening = chamfer(s.x, s.y, 24, 24, 936, 516, 0)
    s.line(opening - 1, PINK, 2)
    s.save("frame.png")


def emblem():
    """The logo's hexagon and rock with the white page keyed out, cropped square."""
    px = np.asarray(Image.open(LOGO).convert("RGB")).astype(np.float32)
    px = px[: int(px.shape[0] * 0.66)]  # above the "ORE Engine" words
    alpha = np.clip((245 - px.min(axis=2)) / 35, 0, 1)
    ys, xs = np.nonzero(alpha > 0.5)
    side = max(np.ptp(ys), np.ptp(xs)) + 16
    cy, cx = (ys.min() + ys.max()) // 2, (xs.min() + xs.max()) // 2
    y0, x0 = cy - side // 2, cx - side // 2
    rgba = np.dstack([px, alpha * 255])[y0:y0 + side, x0:x0 + side]
    return Image.fromarray(rgba.astype(np.uint8))


if __name__ == "__main__":
    strip("button.png", "button")
    strip("active.png", "active")
    strip("header.png", "header")
    frame()
    mark = emblem()
    mark.resize((64, 64), Image.LANCZOS).save(OUT / "pick.png", optimize=True)  # Open Studio shows the logo
    mark.resize((256, 256), Image.LANCZOS).save(ROOT / "engine" / "shell" / "ore-engine.ico",
                                                sizes=[(16, 16), (24, 24), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)])
