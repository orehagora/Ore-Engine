"""Cut the agent court's raw sprite sheets into the shell's sheets (assets/menus/court/).

Raw sheets are 4x4 grids on flat #00FF00 in work/court_sprites/raw/: agent_a rows = walk, sleep, wait, react;
agent_b = makeup, build, squash, type; agent_c = hologram, checklist, magnifier, write; agent_d (4x2) = draw on a tablet, admire/add a stroke; judge = idle, approve,
deny, hand-out; props = pile sizes, flying scroll, bug (walk0, walk1, splat0, splat1), stamp/X/Zzz/sparkle.
A missing raw sheet gives a clearly-placeholder sheet (flat robot blocks) so the court runs before the art lands.
Usage: python tools/court_sheets.py [--agent_a PATH] [--agent_b PATH] [--agent_c PATH] [--judge PATH] [--props PATH]
"""
import argparse
import colorsys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[1]
RAW = ROOT / "work/court_sprites/raw"
OUT = ROOT / "assets/menus/court"
ORANGE, BLUE_HUE = (240, 140, 40), 213 / 360  # #2f8cff
ROBOT = 30  # standing robot height in the 48px agent cell, antenna to feet


def key_green(im):
    """Alpha from a flat-ish green background (#03F906, #0DF216 ...) with the green fringe despilled."""
    a = np.asarray(im.convert("RGB")).astype(np.int16)
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    bg = (g > 120) & (g > r + 60) & (g > b + 60)
    g2 = np.where(~bg & (g > np.maximum(r, b)), np.maximum(r, b), g)  # despill
    out = np.dstack([r, g2, b, np.where(bg, 0, 255)]).astype(np.uint8)
    return Image.fromarray(out)


def bands(profile, n=4):
    """Split a projection into n bands at its n-1 widest empty gaps (the grid sits anywhere, unevenly spaced)."""
    on = np.nonzero(profile)[0]
    lo, hi = int(on[0]), int(on[-1]) + 1
    gaps, run = [], None
    for i in range(lo, hi):
        if not profile[i]:
            run = i if run is None else run
        elif run is not None:
            gaps.append((i - run, run, i))
            run = None
    cuts = sorted((g[1] + g[2]) // 2 for g in sorted(gaps, reverse=True)[:n - 1])
    edges = [lo] + cuts + [hi]
    return list(zip(edges[:-1], edges[1:]))


def cells(im, nrows=4):
    """The sprites of the 4-column grid, each cropped to its own bounding box."""
    alpha = np.asarray(im.getchannel("A")) > 0
    rows, cols = bands(alpha.sum(1), nrows), bands(alpha.sum(0))
    out = []
    for y0, y1 in rows:
        row = []
        for x0, x1 in cols:
            c = im.crop((x0, y0, x1, y1))
            row.append(c.crop(c.getchannel("A").getbbox()))
        out.append(row)
    return out


def main_piece(im):
    """Only the pieces touching the biggest connected one's box (drops a detached flying scroll)."""
    alpha = np.asarray(im.getchannel("A")) > 0
    h, w = alpha.shape
    label = np.zeros((h, w), np.int32)
    boxes = []
    for y, x in zip(*np.nonzero(alpha)):
        if label[y, x]:
            continue
        n = len(boxes) + 1
        stack, box, size = [(y, x)], [x, y, x, y], 0
        label[y, x] = n
        while stack:
            cy, cx = stack.pop()
            size += 1
            box = [min(box[0], cx), min(box[1], cy), max(box[2], cx), max(box[3], cy)]
            for ny, nx in ((cy + 1, cx), (cy - 1, cx), (cy, cx + 1), (cy, cx - 1)):
                if 0 <= ny < h and 0 <= nx < w and alpha[ny, nx] and not label[ny, nx]:
                    label[ny, nx] = n
                    stack.append((ny, nx))
        boxes.append((size, box))
    big = max(boxes)[1]
    keep = [i + 1 for i, (_, b) in enumerate(boxes) if b[0] <= big[2] and b[2] >= big[0] and b[1] <= big[3] and b[3] >= big[1]]
    a = np.asarray(im).copy()
    a[~np.isin(label, keep)] = 0
    im = Image.fromarray(a)
    return im.crop(im.getchannel("A").getbbox())


def shrink(t, scale):
    small = t.resize((max(1, round(t.width * scale)), max(1, round(t.height * scale))), Image.BOX)
    small.putalpha(small.getchannel("A").point(lambda a: 255 if a >= 128 else 0))
    return small


def place(frames, cell, scale, anchor):
    """Feet on the shared baseline; anchor "left" keeps the robot's (or throne's) left edge still, "centre" centres."""
    small = [shrink(t, scale) for t in frames]
    left = (cell - max(s.width for s in small)) // 2
    out = []
    for s in small:
        c = Image.new("RGBA", (cell, cell))
        x = max(0, left) if anchor == "left" else (cell - s.width) // 2
        c.paste(s, (x, cell - 1 - s.height), s)
        out.append(c)
    return out


def sheet_rows(path, kind, cell, scale=None, nrows=4):
    grid = cells(key_green(Image.open(path)), nrows)
    if kind == "judge":
        grid[3][2:] = [main_piece(t) for t in grid[3][2:]]
    rows = []
    for row in grid:
        s = scale or min((cell - 2) / max(t.width for t in row), (cell - 2) / max(t.height for t in row))
        rows.append(place(row, cell, s, "centre" if kind == "props" else "left"))
    return rows, grid


def placeholder_rows(kind, cell, colour=ORANGE, nrows=4, first=0):
    """Flat robot blocks: obviously not final art, but every row and frame differs so animation reads."""
    rows = []
    for r in range(first, first + nrows):
        row = []
        for f in range(4):
            im = Image.new("RGBA", (cell, cell))
            d = ImageDraw.Draw(im)
            s, b = cell / 48, cell - 2
            if kind == "props":
                if r == 0:
                    for i in range(f + 1):
                        d.rectangle((8 * s, b - (i + 1) * 9 * s, 40 * s, b - i * 9 * s - 1), fill=(225, 214, 170), outline=(90, 70, 40))
                elif r == 1:
                    w = (24, 10, 24, 10)[f] * s
                    d.rectangle((24 * s - w / 2, 18 * s, 24 * s + w / 2, 30 * s), fill=(235, 220, 170), outline=(120, 80, 40))
                elif r == 2:
                    if f < 2:
                        d.ellipse((16 * s, 26 * s, 32 * s, 38 * s), fill=(70, 160, 60), outline=(20, 40, 20))
                        d.line((14 * s, (30 + 4 * f) * s, 34 * s, (34 - 4 * f) * s), fill=(20, 40, 20), width=2)
                    else:
                        d.ellipse(((10 - 4 * (f - 2)) * s, 36 * s, (38 + 4 * (f - 2)) * s, 44 * s), fill=(110, 200, 70))
                else:
                    if f == 0:
                        d.ellipse((6 * s, 6 * s, 42 * s, 42 * s), outline=(80, 220, 110), width=max(2, int(4 * s)))
                        d.line((14 * s, 24 * s, 22 * s, 32 * s, 34 * s, 16 * s), fill=(80, 220, 110), width=max(2, int(4 * s)))
                    elif f == 1:
                        d.line((8 * s, 8 * s, 40 * s, 40 * s), fill=(235, 60, 60), width=max(3, int(6 * s)))
                        d.line((40 * s, 8 * s, 8 * s, 40 * s), fill=(235, 60, 60), width=max(3, int(6 * s)))
                    elif f == 2:
                        d.line((14 * s, 14 * s, 34 * s, 14 * s, 14 * s, 34 * s, 34 * s, 34 * s), fill=(220, 230, 255), width=max(2, int(4 * s)))
                    else:
                        d.polygon([(24 * s, 6 * s), (28 * s, 20 * s), (42 * s, 24 * s), (28 * s, 28 * s), (24 * s, 42 * s),
                                   (20 * s, 28 * s), (6 * s, 24 * s), (20 * s, 20 * s)], fill=(255, 250, 170))
                row.append(im)
                continue
            if kind == "judge":
                d.rectangle((6 * s, 10 * s, 42 * s, b), fill=(90, 40, 110), outline=(40, 10, 50))  # throne
                d.rectangle((16 * s, 18 * s, 32 * s, 38 * s), fill=(170, 60, 160))  # robe
                d.rectangle((18 * s, 8 * s, 30 * s, 18 * s), fill=(240, 200, 230))  # head
                arm = (0, -8, 6, 8)[r] * s + (f % 2) * 2 * s
                d.rectangle((32 * s, 24 * s - arm, 40 * s, 28 * s - arm), fill=(240, 200, 230))
                row.append(im)
                continue
            bob = (f % 2) * 2 * s
            if r == 1:  # sleep: lying down
                d.rectangle((6 * s, b - 12 * s, 38 * s, b), fill=colour, outline=(40, 20, 10))
                d.rectangle((30 * s, b - 16 * s - bob / 2, 44 * s, b - 4 * s), fill=colour, outline=(40, 20, 10))
            else:
                y0 = b - 34 * s + (bob if r != 0 else 0) - (6 * s if r == 3 and f < 2 and f == 1 else 0)
                d.rectangle((14 * s, y0 + 14 * s, 34 * s, y0 + 30 * s), fill=colour, outline=(40, 20, 10))  # body
                d.rectangle((12 * s, y0, 36 * s, y0 + 14 * s), fill=colour, outline=(40, 20, 10))  # head
                d.rectangle((20 * s, y0 + 4 * s, 32 * s, y0 + 9 * s), fill=(30, 20, 30))  # visor
                leg = (4 * s if f % 2 else -4 * s) if r == 0 else 0
                d.rectangle((16 * s + leg, y0 + 30 * s, 22 * s + leg, b), fill=colour)
                d.rectangle((26 * s - leg, y0 + 30 * s, 32 * s - leg, b), fill=colour)
                tool = r * 37 % 255
                d.rectangle((34 * s, y0 + 16 * s + bob, 42 * s, y0 + 22 * s + bob), fill=(tool, 255 - tool, 200))
            d.text((1, 1), "%d" % (r + 1), fill=(255, 0, 255))
            row.append(im)
        rows.append(row)
    return rows


def write(rows, cell, path):
    sheet = Image.new("RGBA", (cell * 4, cell * len(rows)))
    for r, row in enumerate(rows):
        for f, im in enumerate(row):
            sheet.paste(im, (f * cell, r * cell))
    path.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(path)
    return sheet


def to_codex(sheet):
    """Orange-range pixels only become blue; the visor, skin and props of other colours stay."""
    px = sheet.load()
    for y in range(sheet.height):
        for x in range(sheet.width):
            r, g, b, a = px[x, y]
            if not a:
                continue
            h, s, v = colorsys.rgb_to_hsv(r / 255, g / 255, b / 255)
            if 12 / 360 <= h <= 45 / 360 and s > 0.75 and v > 0.72:  # bright orange body only, not brown wood
                r2, g2, b2 = colorsys.hsv_to_rgb(BLUE_HUE, s, v)
                px[x, y] = (round(r2 * 255), round(g2 * 255), round(b2 * 255), a)
    return sheet


def preview(path):
    sheets = [Image.open(OUT / n) for n in ("agent_claude.png", "agent_codex.png", "judge.png", "props.png")]
    w, h = sum(i.width for i in sheets) * 4 + 50, max(i.height for i in sheets) * 4 + 20
    im, x = Image.new("RGBA", (w, h), (14, 8, 17, 255)), 10
    for i in sheets:
        big = i.resize((i.width * 4, i.height * 4), Image.NEAREST)
        im.paste(big, (x, 10), big)
        x += big.width + 10
    path.parent.mkdir(parents=True, exist_ok=True)
    im.save(path)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for name in ("agent_a", "agent_b", "agent_c", "agent_d", "judge", "props"):
        p.add_argument("--" + name, type=Path, default=RAW / (name + ".png"))
    # robot height in the 48px cell is ROBOT px; each agent sheet's scale comes from one standing robot in it
    for name in ("scale_a", "scale_b", "scale_c", "scale_d"):
        p.add_argument("--" + name, type=float, help="override the measured scale of that agent sheet")
    a = p.parse_args()
    agent, scales = [], []
    # (sheet, row, col) of a frame whose box is the robot alone, top of antenna to feet
    # agent_d: row 1 draw on a tablet, row 2 admire/add a stroke (Codex agents only; rows 13 and 14 of the sheet)
    for path, scale, (r, c), n in ((a.agent_a, a.scale_a, (0, 0), 4), (a.agent_b, a.scale_b, (3, 0), 4),
                                   (a.agent_c, a.scale_c, (1, 0), 4), (a.agent_d, a.scale_d, (0, 0), 2)):
        if not path.is_file():
            print("placeholder for missing", path)
            agent += placeholder_rows("agent", 48, nrows=n, first=len(agent))
            continue
        grid = cells(key_green(Image.open(path)), n)
        if path == a.agent_d and not scale and scales:
            # seated at an easel, so match agent_a's head, not body height: antenna-to-chin is ~120px in agent_a
            # and ~200px in agent_d (measured on the raw sheets)
            scale = scales[0] * 120 / 200
        scale = scale or ROBOT / grid[r][c].height
        scales.append(scale)
        print("cut %s, robot %dpx tall, scale %.4f" % (path.name, grid[r][c].height, scale))
        agent += sheet_rows(path, "agent", 48, scale, n)[0]
    claude = write(agent, 48, OUT / "agent_claude.png")
    to_codex(claude.copy()).save(OUT / "agent_codex.png")
    if a.judge.is_file():
        grid = cells(key_green(Image.open(a.judge)))
        scale = 62 / grid[0][0].height  # one scale for the whole judge sheet: the throne fills the cell
        print("cut %s, scale %.4f" % (a.judge.name, scale))
        write(sheet_rows(a.judge, "judge", 64, scale)[0], 64, OUT / "judge.png")
    else:
        print("placeholder for missing", a.judge)
        write(placeholder_rows("judge", 64), 64, OUT / "judge.png")
    if a.props.is_file():
        print("cut", a.props.name)
        write(sheet_rows(a.props, "props", 48)[0], 48, OUT / "props.png")
    else:
        print("placeholder for missing", a.props)
        write(placeholder_rows("props", 48), 48, OUT / "props.png")
    preview(ROOT / "work/court_sprites/shots/sheets_preview.png")
    print("wrote", OUT, "and work/court_sprites/shots/sheets_preview.png")


if __name__ == "__main__":
    main()
