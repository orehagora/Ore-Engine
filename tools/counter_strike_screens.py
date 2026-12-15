"""Fits the six counter-strike screen pictures (assets/games/counter_strike/match/raw/*.png) to the 640 x 480 view
(4:3, every frame kept, stretched to 1280 x 960), makes the hud's black transparent, and measures every frame's inside
from the picture into assets/games/counter_strike/match/boxes.json (pixels of the 1280 x 960 picture).
Usage: python tools/counter_strike_screens.py [--dump]
"""
import json, os, sys
from collections import deque
import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DIR = os.path.join(ROOT, "assets", "games", "counter_strike", "match")
W, H, S = 1280, 960, 2
SCREENS = ["menu", "stage_select", "hud", "buy_menu", "round_end", "game_over"]


def parts(img, cut, grow=0):
    small = np.asarray(img.convert("RGB")).astype(int)
    frame = small.max(axis=2) > cut
    for _ in range(grow):
        f = frame.copy()
        f[1:] |= frame[:-1]; f[:-1] |= frame[1:]; f[:, 1:] |= frame[:, :-1]; f[:, :-1] |= frame[:, 1:]
        frame = f
    h, w = frame.shape
    seen = np.zeros(frame.shape, bool)
    out = []
    for y0 in range(h):
        for x0 in range(w):
            if frame[y0, x0] or seen[y0, x0]:
                continue
            q = deque([(y0, x0)])
            seen[y0, x0] = True
            xs, ys, n, edge = [x0, x0], [y0, y0], 0, False
            while q:
                y, x = q.popleft()
                n += 1
                xs[0], xs[1], ys[0], ys[1] = min(xs[0], x), max(xs[1], x), min(ys[0], y), max(ys[1], y)
                edge = edge or x in (0, w - 1) or y in (0, h - 1)
                for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    yy, xx = y + dy, x + dx
                    if 0 <= yy < h and 0 <= xx < w and not seen[yy, xx] and not frame[yy, xx]:
                        seen[yy, xx] = True
                        q.append((yy, xx))
            if not edge and n > 480 and xs[1] - xs[0] > 28 and ys[1] - ys[0] > 28:
                out.append([xs[0] // S, ys[0] // S, (xs[1] + 1) // S, (ys[1] + 1) // S])
    inner = lambda a, b: a is not b and b[0] >= a[0] and b[1] >= a[1] and b[2] <= a[2] and b[3] <= a[3] and area(b) > 0.7 * area(a)
    return [a for a in out if not any(inner(a, b) for b in out)]


def area(b): return (b[2] - b[0]) * (b[3] - b[1])
def cx(b): return (b[0] + b[2]) / 2
def cy(b): return (b[1] + b[3]) / 2
def union(bs): return [min(b[0] for b in bs), min(b[1] for b in bs), max(b[2] for b in bs), max(b[3] for b in bs)]
def near(bs, x, y): return min(bs, key=lambda b: (cx(b) - x) ** 2 + (cy(b) - y) ** 2)


def label(name, comps):
    c = sorted(comps, key=area, reverse=True)
    if name == "menu":
        return [("TITLE PLATE", c[0]), ("PLAY", max(comps, key=cy))]
    if name == "hud":
        want = [("RADAR", 67, 107), ("TIMER", 320, 44), ("ROUND SCORE", 320, 97), ("KILL FEED", 546, 80), ("TEAM STATUS", 67, 266),
                ("CHAT BOX", 100, 400), ("HEALTH BAR", 260, 435), ("CURRENCY", 576, 328), ("AMMO", 576, 426)]
        return [(n, near(comps, x, y)) for n, x, y in want]
    if name == "buy_menu":
        left = [b for b in comps if cx(b) < 420 and area(b) < 30000 and b[3] - b[1] > 30]
        grid = union([b for b in left if cy(b) < 310])
        row = union([b for b in left if cy(b) > 310])
        cells = [[grid[0] + (grid[2] - grid[0]) * i // 3, grid[1] + (grid[3] - grid[1]) * j // 4, grid[0] + (grid[2] - grid[0]) * (i + 1) // 3,
                  grid[1] + (grid[3] - grid[1]) * (j + 1) // 4] for j in range(4) for i in range(3)]
        slots = [[row[0] + (row[2] - row[0]) * i // 9, row[1], row[0] + (row[2] - row[0]) * (i + 1) // 9, row[3]] for i in range(9)]
        right = [b for b in comps if cx(b) > 420]
        return [("WEAPON GRID", grid), ("ARMOUR ROW", row), ("CURRENCY", min(right, key=cy)), ("TEAM LOADOUTS", max(right, key=cy))] + \
               [("CELL", b) for b in cells] + [("SLOT", b) for b in slots]
    if name == "stage_select":
        tiles = sorted([b for b in comps if 4000 < area(b) < 20000 and cx(b) < 420], key=lambda b: (round(cy(b) / 40), cx(b)))
        right = sorted([b for b in comps if cx(b) > 420], key=cy)
        grid = [b for b in comps if cx(b) < 420 and area(b) >= 20000]
        return [("GRID FRAME", union(grid + tiles))] + [("TILE", b) for b in tiles] + [("PREVIEW", right[0]), ("STAGE NAME", right[-1])]
    if name == "round_end":
        top = sorted(comps, key=cy)
        low = sorted([b for b in comps if cy(b) > 280], key=cx)
        return [("ROUND RESULT BANNER", top[0]), ("ROUND SCORE", top[1]), ("ROUND REASON", low[0]), ("ROUND CALLOUT", low[-1])]
    if name == "game_over":
        top = sorted(comps, key=cy)
        rows = sorted([b for b in comps if cx(b) < 420 and cy(b) > 200], key=cy)
        right = sorted([b for b in comps if cx(b) > 420 and cy(b) > 200], key=lambda b: (round(cy(b) / 40), cx(b)))
        big = max(right, key=area)
        buttons = sorted([b for b in right if b is not big], key=cx)
        return [("MATCH RESULT BANNER", top[0]), ("FINAL SCORE", top[1]), ("SCOREBOARD TABLE", union(rows)), ("MVP HIGHLIGHT", big),
                ("PLAY AGAIN", buttons[0]), ("MENU", buttons[-1]), ("HEADER", rows[0])] + [("ROW", b) for b in rows[1:]]
    raise SystemExit(name)


def main():
    out = {"_note": "Pixels of the 1280 x 960 picture (each raw fitted to 4:3 with every frame kept), [x0, y0, x1, y1], x1 and y1 exclusive. "
                    "inside = the frame's measured inside; write_area = inside inset 3 px. Made by tools/counter_strike_screens.py.", "screens": {}}
    for name in SCREENS:
        raw = Image.open(os.path.join(DIR, "raw", name + ".png")).convert("RGB")
        fit = raw.resize((W, H), Image.LANCZOS)
        if name == "hud":
            a = np.asarray(fit).astype(np.uint8)
            alpha = np.where(a.astype(int).sum(axis=2) < 36, 0, 255).astype(np.uint8)
            Image.fromarray(np.dstack([a, alpha])).save(os.path.join(DIR, name + ".png"))
        else:
            fit.save(os.path.join(DIR, name + ".png"))
        comps = parts(fit, 22 if name == "hud" else 55, 3 if name == "game_over" else 0)
        if "--dump" in sys.argv:
            print(name, sorted(comps, key=lambda b: (b[1], b[0])))
            continue
        boxes = []
        for lb, b in label(name, comps):
            ins = [v * S for v in b]
            boxes.append({"label": lb, "inside": ins, "write_area": [ins[0] + 3, ins[1] + 3, ins[2] - 3, ins[3] - 3]})
        out["screens"][name] = {"image": name + ".png", "size": [W, H], "boxes": boxes}
        print(name, len(comps), "parts;", ", ".join("%s %s" % (b["label"], [v // S for v in b["inside"]]) for b in boxes if b["label"] not in ("CELL", "SLOT", "ROW", "TILE")),
              "| cells %d slots %d rows %d tiles %d" % tuple(sum(b["label"] == k for b in boxes) for k in ("CELL", "SLOT", "ROW", "TILE")))
    if "--dump" in sys.argv: return
    with open(os.path.join(DIR, "boxes.json"), "w", encoding="utf-8") as f:
        json.dump(out, f, indent=1)
    print("wrote", os.path.join(DIR, "boxes.json"))


if __name__ == "__main__":
    main()
