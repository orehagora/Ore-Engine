import json, os, sys, math, heapq
from collections import deque
import tactical_record as tr

ROOT = tr.ROOT
OUT = os.path.join(ROOT, "library", "layouts", "levels", "counter_strike")
WORK = os.path.join(ROOT, "work", "counter_strike", "maps")
SHEETS = os.path.join(ROOT, "assets", "games", "counter_strike", "match", "maps")
C = 4
HCH = "0123456789abcdefghijklmnopqrstuv"
DIRS = {"^": (0, -1), "v": (0, 1), "<": (-1, 0), ">": (1, 0)}
THIN = {"w": ("wood", 0.2, "#8a6a40"), "m": ("metal", 0.2, "#7a828c"), "k": ("brick", 0.3, "#9a5a3e")}
COVER = {
    "x": ("level", "crate", 1.6), "b": ("props", "crate_stack", 2.6), "o": ("level", "barrel", 1.1), "r": ("props", "barrel_rack", 2.6),
    "p": ("level", "pillar", 1.4), "P": ("level", "pillar_toppled", 3.6), "q": ("level", "broken_pillar", 2.4),
    "s": ("level", "stone_wall_segment", 3.2), "S": ("level", "sandstone_wall", 3.2), "f": ("level", "fence_segment", 3.2),
    "l": ("level", "log", 2.8), "e": ("level", "bench", 2.6), "h": ("level", "well", 2.6), "F": ("level", "fountain", 3.4),
    "M": ("level", "market_stall", 3.4), "t": ("level", "cart", 3.0), "H": ("level", "hay_wagon", 3.6),
    "C": ("level", "cargo_container", 3.8), "Z": ("level", "stairs_block", 3.0), "T": ("level", "statue_plinth", 2.0),
    "G": ("level", "stone_arch_gate", 3.8), "K": ("level", "rock_large", 3.4), "z": ("level", "rock_small", 1.6),
    "i": ("level", "signpost", 2.4), "Y": ("level", "floodlight_tower", 3.4), "n": ("level", "tent", 3.4),
    "R": ("level", "reactor_core", 3.4), "y": ("level", "bush", 2.8), "Q": ("level", "kit_platform_stone", 4.0),
}
ENGINE = {"j": "k", "_": "w", "-": "W", "w": "#", "m": "#", "k": "#", "g": "#", "c": "x", "N": "D", "L": "R"}
FLOORISH = set(".,ABadj_-^v<>NLc")
SOLID = set(" #wmkg")


def draw(w, h, rects, marks=(), walls=True):
    g = [[" "] * w for _ in range(h)]
    hg = [[0.0] * w for _ in range(h)]
    for c0, r0, c1, r1, ch, y in rects:
        for r in range(r0, r1 + 1):
            for c in range(c0, c1 + 1): g[r][c], hg[r][c] = ch, y
    for c, r, text in marks:
        for i, ch in enumerate(text):
            assert g[r][c + i] != " ", "mark %r at %d,%d off the floor" % (ch, c + i, r)
            g[r][c + i] = ch
    out = [row[:] for row in g]
    for r in range(h):
        for c in range(w):
            if walls and g[r][c] == " " and any(0 <= r + dr < h and 0 <= c + dc < w and g[r + dr][c + dc] != " " for dr in (-1, 0, 1) for dc in (-1, 0, 1)):
                out[r][c] = "#"
    return ["".join(row) for row in out], hg


def text(rows, base, zones=()):
    hg = [[base] * len(rows[0]) for _ in rows]
    for c0, r0, c1, r1, y in zones:
        for r in range(r0, r1 + 1): hg[r][c0:c1 + 1] = [y] * (c1 - c0 + 1)
    assert all(len(r) == len(rows[0]) for r in rows), [len(r) for r in rows]
    return draw(len(rows[0]), len(rows), [(c, r, c, r, ch, hg[r][c]) for r, row in enumerate(rows) for c, ch in enumerate(row) if ch != " "])


def M(slug, name, theme, size, drawing, regions, need, targets, **kw):
    rows, hg = drawing
    for c, r in kw.pop("void", ()): rows[r] = rows[r][:c] + " " + rows[r][c + 1:]
    assert (len(rows[0]), len(rows)) == size, "%s drawn %dx%d, brief %s" % (name, len(rows[0]), len(rows), size)
    m = {"slug": slug, "name": name, "skin": theme[0], "wall": theme[1], "floor": theme[2], "ledge": theme[3], "door": theme[4],
         "sky": theme[5], "ambient": theme[6], "rows": rows, "hg": hg, "regions": regions, "need": need, "targets": targets}
    m.update(kw)
    return m


class Grid:
    def __init__(self, m):
        self.m, self.rows, self.hg = m, m["rows"], m["hg"]
        self.w, self.h = len(self.rows[0]), len(self.rows)
        self.ramp = {}
        for r in range(self.h):
            for c in range(self.w):
                ch = self.rows[r][c]
                if ch not in DIRS: continue
                dc, dr = DIRS[ch]
                s = (c, r)
                while self.at(s[0] - dc, s[1] - dr) == ch: s = (s[0] - dc, s[1] - dr)
                e, n = s, 1
                while self.at(e[0] + dc, e[1] + dr) == ch: e, n = (e[0] + dc, e[1] + dr), n + 1
                lo_c, hi_c = (s[0] - dc, s[1] - dr), (e[0] + dc, e[1] + dr)
                assert self.at(*lo_c) in FLOORISH - set(DIRS) and self.at(*hi_c) in FLOORISH - set(DIRS), "%s ramp %d,%d ends off the floor" % (m["name"], c, r)
                lo, hi = self.hg[lo_c[1]][lo_c[0]], self.hg[hi_c[1]][hi_c[0]]
                rise = (hi - lo) / n
                assert 0 < rise <= 2.0 + 1e-6, "%s ramp %d,%d rises %.2f a cell" % (m["name"], c, r, rise)
                i = abs(c - s[0]) + abs(r - s[1])
                self.ramp[(c, r)] = ((dc, dr), round(lo + i * rise, 3), round(rise, 3))
                self.hg[r][c] = round(lo + i * rise, 3)
        self.cover = {(c, r) for r in range(self.h) for c in range(self.w) if self.rows[r][c] in COVER}
        self.ladders = {}
        for r in range(self.h):
            for c in range(self.w):
                if self.rows[r][c] == "L":
                    top = max(((c + dc, r + dr) for dc, dr in DIRS.values() if self.walkable(c + dc, r + dr)), key=lambda n: self.hg[n[1]][n[0]])
                    assert self.hg[top[1]][top[0]] > self.hg[r][c] + 1, "%s ladder %d,%d has no higher floor beside it" % (m["name"], c, r)
                    self.ladders[(c, r)] = top

    def at(self, c, r):
        return self.rows[r][c] if 0 <= r < self.h and 0 <= c < self.w else " "

    def walkable(self, c, r, cover=False):
        ch = self.at(c, r)
        return ch not in SOLID and not (cover and (ch in COVER or ch == "c"))

    def edge(self, cell, d):
        if cell in self.ramp:
            u, b, rise = self.ramp[cell]
            return b + rise if d == u else b if d == (-u[0], -u[1]) else None
        return self.hg[cell[1]][cell[0]]

    def moves(self, cell, cover, drop):
        c, r = cell
        for d in DIRS.values():
            n = (c + d[0], r + d[1])
            if not self.walkable(*n, cover): continue
            ea, eb = self.edge(cell, d), self.edge(n, (-d[0], -d[1]))
            if ea is None or eb is None:
                ra, rb = self.ramp.get(cell), self.ramp.get(n)
                if ra and rb and ra[0] == rb[0] and abs(ra[1] - rb[1]) < 0.01 and abs(ra[2] - rb[2]) < 0.01: yield n, C
                elif ea is None and eb is not None and eb <= ra[1] + 0.01: yield n, C
                continue
            if eb <= ea + 0.1 and ea - eb <= drop: yield n, C
        if cell not in self.ramp and self.m.get("diagonal", True):
            for dc in (-1, 1):
                for dr in (-1, 1):
                    n, a, b = (c + dc, r + dr), (c + dc, r), (c, r + dr)
                    if all(self.walkable(*x, cover) and x not in self.ramp and abs(self.hg[x[1]][x[0]] - self.hg[r][c]) < 0.05 for x in (n, a, b)):
                        yield n, C * math.sqrt(2)
        for foot, top in self.ladders.items():
            rise = self.hg[top[1]][top[0]] - self.hg[foot[1]][foot[0]]
            if cell == foot: yield top, C + rise * 1.8
            if cell == top: yield foot, C + rise * 1.8

    def dist(self, start, cover=False):
        drop = self.m.get("max_drop", 4.6)
        d, prev, q = {start: 0.0}, {}, [(0.0, start)]
        while q:
            k, cell = heapq.heappop(q)
            if k > d[cell]: continue
            for n, cost in self.moves(cell, cover, drop):
                if k + cost < d.get(n, 1e18): d[n], prev[n] = k + cost, cell; heapq.heappush(q, (k + cost, n))
        return d, prev

    def find(self, ch):
        return [(c, r) for r in range(self.h) for c in range(self.w) if self.rows[r][c] == ch]

    def xz(self, cell):
        return [cell[0] * C + C / 2, cell[1] * C + C / 2]

    def at3(self, cell, dy=0.0):
        x, z = self.xz(cell)
        return [x, round(self.hg[cell[1]][cell[0]] + dy, 3), z]


def rects_of(cells):
    left, out = set(cells), []
    for cell in sorted(cells, key=lambda p: (p[1], p[0])):
        if cell not in left: continue
        c0, r0 = cell
        c1 = c0
        while (c1 + 1, r0) in left: c1 += 1
        r1 = r0
        while all((c, r1 + 1) in left for c in range(c0, c1 + 1)): r1 += 1
        for r in range(r0, r1 + 1):
            for c in range(c0, c1 + 1): left.discard((c, r))
        out.append((c0, r0, c1, r1))
    return out


def donor(ch):
    kind, n, _ = COVER[ch]
    return os.path.join(ROOT, "assets", kind, n, n + ".glb")


def donor_size(ch):
    kind, n, _ = COVER[ch]
    with open(os.path.join(ROOT, "assets", kind, n, n + ".json"), encoding="utf-8") as f: return json.load(f)["size"]


def build(m):
    g = Grid(m)
    W, H = g.w * C, g.h * C
    maxh = max(max(row) for row in g.hg)
    top = maxh + 4.0
    chasm = m.get("chasm", False)
    items = [{"p": [W / 2, -0.25, H / 2], "s": [W, 0.5, H], "c": m["floor"]}] if not chasm else []
    if chasm:
        for c0, r0, c1, r1 in rects_of({(c, r) for r in range(g.h) for c in range(g.w) if g.at(c, r) not in " "}):
            items.append({"p": [(c0 + c1 + 1) * C / 2, -0.25, (r0 + r1 + 1) * C / 2], "s": [(c1 - c0 + 1) * C, 0.5, (r1 - r0 + 1) * C], "c": m["floor"]})
    solid = {(c, r) for r in range(g.h) for c in range(g.w) if g.at(c, r) == "#" or (g.at(c, r) == " " and not chasm)}
    for c0, r0, c1, r1 in rects_of(solid):
        sx, sz = (c1 - c0 + 1) * C + 0.8, (r1 - r0 + 1) * C + 0.8
        items.append({"p": [(c0 + c1 + 1) * C / 2, top / 2, (r0 + r1 + 1) * C / 2], "s": [sx, top, sz], "c": m["wall"]})
    by_h = {}
    for r in range(g.h):
        for c in range(g.w):
            if g.at(c, r) not in SOLID | set(DIRS) and g.hg[r][c] > 0: by_h.setdefault(g.hg[r][c], set()).add((c, r))
            if (c, r) in g.ramp and g.ramp[(c, r)][1] > 0: by_h.setdefault(g.ramp[(c, r)][1], set()).add((c, r))
            if g.at(c, r) in "wmkg" and g.hg[r][c] > 0: by_h.setdefault(g.hg[r][c], set()).add((c, r))
    for y, cells in sorted(by_h.items()):
        for c0, r0, c1, r1 in rects_of(cells):
            items.append({"p": [(c0 + c1 + 1) * C / 2, y / 2, (r0 + r1 + 1) * C / 2], "s": [(c1 - c0 + 1) * C, y, (r1 - r0 + 1) * C], "c": m["ledge"]})
    kit = "res://assets/level/kit_ramp_%s/kit_ramp_%s.glb" % (m["skin"], m["skin"])
    yaw = {(0, -1): 0, (0, 1): 180, (-1, 0): 90, (1, 0): -90}
    for (c, r), (u, b, rise) in sorted(g.ramp.items()):
        cx, cz = g.xz((c, r))
        v = (-u[1], u[0])
        n = max(1, math.ceil(4 / (2 * rise) - 1e-6))
        along = 2 - rise
        for i in range(n):
            off = 0 if n == 1 else -(2 - rise) + i * (4 - 2 * rise) / (n - 1)
            items.append({"glb": kit, "p": [round(cx - u[0] * along + v[0] * off, 3), b, round(cz - u[1] * along + v[1] * off, 3)], "yaw": yaw[u], "scale": round(rise, 3)})
        L = 4 - 2 * rise
        if L > 0.01:
            px, pz = cx + u[0] * (2 - L / 2), cz + u[1] * (2 - L / 2)
            sx, sz = (L, 4) if u[0] else (4, L)
            items.append({"p": [round(px, 3), (b + rise) / 2, round(pz, 3)], "s": [sx, round(b + rise, 3), sz], "c": m["ledge"]})
    thin = []
    def along_x(c, r):
        if (c, r) in m.get("thin_dir", {}): return m["thin_dir"][(c, r)] == "x"
        ud = g.walkable(c, r - 1) + g.walkable(c, r + 1)
        lr = g.walkable(c - 1, r) + g.walkable(c + 1, r)
        return ud >= lr
    seen = set()
    for r in range(g.h):
        for c in range(g.w):
            ch = g.at(c, r)
            if ch not in THIN or (c, r) in seen: continue
            ax = along_x(c, r)
            run = [(c, r)]
            while True:
                n = (run[-1][0] + 1, run[-1][1]) if ax else (run[-1][0], run[-1][1] + 1)
                if g.at(*n) == ch and along_x(*n) == ax and abs(g.hg[n[1]][n[0]] - g.hg[r][c]) < 0.01: run.append(n)
                else: break
            seen.update(run)
            mat, t, col = THIN[ch]
            x0, z0 = g.xz(run[0])
            x1, z1 = g.xz(run[-1])
            ln = len(run) * C + 0.8
            y = g.hg[r][c]
            items.append({"p": [(x0 + x1) / 2, round(y + 1.5, 3), (z0 + z1) / 2], "s": [ln, 3.0, t] if ax else [t, 3.0, ln], "c": col, "thin": {"mat": mat, "t": t}})
            thin.append({"mat": mat, "cells": run, "len_m": len(run) * C, "ax": ax})
    pad = "res://assets/level/kit_floor_%s/kit_floor_%s.glb" % (m.get("pad", "stone"), m.get("pad", "stone"))
    cover_list = []
    for r in range(g.h):
        for c in range(g.w):
            ch = g.at(c, r)
            if ch in ",AB":
                items.append({"glb": pad, "p": g.at3((c, r), 0.01), "ghost": 1, "scale": 2})
            if ch in COVER:
                kind, n, target = COVER[ch]
                sx, _, sz = donor_size(ch)
                s = round(target / max(sx, sz), 3)
                ax = along_x(c, r) if ch in "sSfPCHG" else True
                it = {"glb": "res://assets/%s/%s/%s.glb" % (kind, n, n), "p": g.at3((c, r)), "scale": s}
                if not ax or (sz > sx) != (ch in "CH"): it["yaw"] = 90 if not ax else 0
                items.append(it)
                cover_list.append({"char": ch, "donor": "assets/%s/%s" % (kind, n), "cell": [c, r], "at": g.at3((c, r)),
                                   "footprint_m": [round(sx * s, 2), round(sz * s, 2)], "height_m": round(donor_size(ch)[1] * s, 2)})
    for (c, r), topc in g.ladders.items():
        tx, tz = g.xz(topc)
        x, z = g.xz((c, r))
        ax_, az_ = x + (tx - x) * 0.425, z + (tz - z) * 0.425
        lo, hi = g.hg[r][c], g.hg[topc[1]][topc[0]]
        items.append({"glb": "res://assets/level/ladder/ladder.glb", "p": [round(ax_, 2), lo, round(az_, 2)], "ghost": 1,
                      "scale": round((hi - lo + 1) / 3.0, 3), "yaw": 0 if tx == x else 90})
    rows_engine = ["".join("x" if ch in COVER else ENGINE.get(ch, ch) for ch in row) for row in g.rows]
    tm = {"name": m["name"], "rows": tr.pad(rows_engine), "cell": C}
    try:
        numbers, times = tr.check(tm)
    except StopIteration:
        rows = tm["rows"]
        da_ = tr.walk(rows, [(c, r) for r, row in enumerate(rows) for c, x in enumerate(row) if x == "a"])
        bad = []
        for s in "AB":
            here = next((c, r) for r, row in enumerate(rows) for c, x in enumerate(row) if x == s)
            path = [here]
            while da_[here] > 0:
                here = min(((here[0] + dc, here[1] + dr) for dc, dr in ((1, 0), (-1, 0), (0, 1), (0, -1))), key=lambda n: da_.get(n, 1e9))
                path.append(here)
            if not any(rows[p[1]][p[0]] == "k" for p in path): bad.append("%s via %s" % (s, path[::-1]))
        raise AssertionError("no choke on the attackers' shortest way to " + "; ".join(bad))
    spawns = [[g.at3(cell) for cell in g.find("a")], [g.at3(cell) for cell in g.find("d")]]
    sites = []
    for s, _, _, _, _, hold in numbers:
        sites.append({"name": s, "at": g.at3(g.find(s)[0]), "radius": 8, "hold": g.at3(hold)})
    sites.sort(key=lambda s: s["name"])
    da = g.dist(g.find("a")[0])[0]
    doors = []
    for r in range(g.h):
        for c in range(g.w):
            ch = g.at(c, r)
            if ch not in "Ngc": continue
            ax = along_x(c, r)
            near = min(((c, r - 1), (c, r + 1)) if ax else ((c - 1, r), (c + 1, r)), key=lambda n: da.get(n, 1e9))
            y = g.hg[r][c]
            if ch == "N":
                d = {"at": g.at3((c, r), 1.6), "size": [C, 3.2, 0.5] if ax else [0.5, 3.2, C], "hp": 40, "c": m["door"], "front": g.at3(near),
                     "use": True, "open_s": 0.8, "switch": g.at3((c, r)), "thin": {"mat": m.get("door_mat", "wood"), "t": 0.1}}
            elif ch == "g":
                d = {"at": g.at3((c, r), 1.2), "size": [C, 2.4, 0.1] if ax else [0.1, 2.4, C], "hp": 20, "c": "#a8d0e0", "front": g.at3(near), "kind": "glass"}
            else:
                d = {"at": g.at3((c, r), 0.8), "size": [1.6, 1.6, 1.6], "hp": 30, "c": "#8a6a40", "front": g.at3(near), "kind": "crate"}
            doors.append(d)
    ropes = []
    for (c, r), topc in g.ladders.items():
        x, z = g.xz((c, r))
        tx, tz = g.xz(topc)
        ax_, az_ = round(x + (tx - x) * 0.425, 2), round(z + (tz - z) * 0.425, 2)
        lo, hi = g.hg[r][c], g.hg[topc[1]][topc[0]]
        ropes.append({"ladder": True, "at": [ax_, az_], "low": lo, "high": hi, "foot": [ax_, lo, az_], "top": [tx, hi, tz], "speed": 3.0})
    barriers = []
    for ch, side in (("_", 0), ("-", 1)):
        cells = set(g.find(ch))
        while cells:
            grp, q = set(), [cells.pop()]
            while q:
                p = q.pop()
                grp.add(p)
                for d in DIRS.values():
                    n = (p[0] + d[0], p[1] + d[1])
                    if n in cells: cells.remove(n), q.append(n)
            cs, rs = sorted({p[0] for p in grp}), sorted({p[1] for p in grp})
            vertical = len(rs) > 1 or (len(cs) == 1 and g.walkable(cs[0] - 1, rs[0]) and g.walkable(cs[0] + 1, rs[0]) and not (g.walkable(cs[0], rs[0] - 1) and g.walkable(cs[0], rs[0] + 1)))
            if vertical: barriers.append({"side": side, "a": [cs[0] * C + C / 2, rs[0] * C], "b": [cs[0] * C + C / 2, (rs[-1] + 1) * C]})
            else: barriers.append({"side": side, "a": [cs[0] * C, rs[0] * C + C / 2], "b": [(cs[-1] + 1) * C, rs[0] * C + C / 2]})
    features = ["wall-penetration"] if thin else []
    if any(ch == "N" for row in g.rows for ch in row): features.append("door-open")
    if any(ch in "gc" for row in g.rows for ch in row): features.append("destructible-props")
    if g.ladders: features.append("ladder-climb")
    if chasm or m.get("fall_damage"): features.append("fall-damage")
    slug = m["slug"]
    tex = "res://assets/games/counter_strike/match/tex/%s/%%s.png" % slug
    out = {"name": m["name"], "skin": m["skin"], "size": [W, H], "cell": C, "rows": tm["rows"], "draw": g.rows,
           "heights": ["".join(HCH[int(round(g.hg[r][c] * 2))] for c in range(g.w)) for r in range(g.h)],
           "spawns": spawns, "sites": sites, "chokes": [g.at3(p) for p in g.find("j")],
           "regions": [{"name": n, "box": [[c0 * C, r0 * C], [(c1 + 1) * C, (r1 + 1) * C]]} for n, c0, r0, c1, r1 in m["regions"]],
           "barriers": barriers, "orbs": [], "sky": m["sky"], "ambient": m["ambient"], "sun": [-40, 60], "fog_range": [80, 160],
           "box_tex": {"floor": tex % "floor", "walls": tex % "walls", "trim": tex % "trim", "tile_m": 3, "raised_floor": True, "thin_m": 0.5, "top_shade": 0.45}, "features": features}
    if doors: out["doors"] = doors
    if ropes: out["ropes"] = ropes
    if chasm: out["chasm"], out["fall_y"] = True, round(min(min(row) for row in g.hg) - 8, 2)
    return g, out, items, {"numbers": numbers, "times": times, "thin": thin, "cover": cover_list}


def straight_runs(g):
    best = (0, None)
    for horiz in (True, False):
        for a in range(g.h if horiz else g.w):
            n, start = 0, None
            for b in range((g.w if horiz else g.h) + 1):
                cell = (b, a) if horiz else (a, b)
                ok = b < (g.w if horiz else g.h) and g.walkable(*cell, cover=True) and g.at(*cell) != "N"
                if ok:
                    if n == 0: start = cell
                    n += 1
                if not ok or b == (g.w if horiz else g.h):
                    if n > best[0]: best = (n, (start, "row" if horiz else "column"))
                    n = 0
    return best[0] * C, best[1]


def path_of(prev, start, goal):
    p = [goal]
    while p[-1] != start: p.append(prev[p[-1]])
    return p[::-1]


def checks(m, g, out, info):
    lines, ok = [], True
    def line(passed, text):
        nonlocal ok
        ok &= bool(passed)
        lines.append("%s %s" % ("PASS" if passed else "FAIL", text))
    mid = lambda cells: min(cells, key=lambda p: sum((p[0] - q[0]) ** 2 + (p[1] - q[1]) ** 2 for q in cells))
    sa, sd = mid(g.find("a")), mid(g.find("d"))
    A, B = g.find("A")[0], g.find("B")[0]
    routes = {}
    for cover in (False, True):
        da, pa = g.dist(sa, cover)
        dd, pd = g.dist(sd, cover)
        tag = " with cover as obstacles" if cover else ""
        line(all(t in da for t in (A, B, sd)) and all(t in dd for t in (A, B, sa)),
             "reach%s: attackers reach A, B and the defender spawn; defenders reach A, B and the attacker spawn" % tag)
        if not cover:
            routes = {"atk": (sa, pa, da), "def": (sd, pd, dd)}
    sa_, pa, da = routes["atk"]
    sd_, pd, dd = routes["def"]
    t = m["targets"]
    for s, cell in (("A", A), ("B", B)):
        a, d = da.get(cell, 1e9), dd.get(cell, 1e9)
        line(66 <= a <= 98, "attackers to %s: %.0f m (%.1f s at 5.46 m/s, 8-way path; brief %d m, band 66-98)" % (s, a, a / 5.46, t["a" + s]))
        line(33 <= d <= 55, "defenders to %s: %.0f m (%.1f s; brief %d m, band 33-55)" % (s, d, d / 5.46, t["d" + s]))
    for extra, cellch in t.get("extra", {}).items():
        cell = g.find(cellch)[0] if isinstance(cellch, str) else tuple(cellch)
        lines.append("INFO attackers to %s: %.0f m, defenders %.0f m (brief %s)" % (extra, da.get(cell, -1), dd.get(cell, -1), t.get("x_" + extra, "-")))
    for s, cell, a, d, ratio, _ in info["numbers"]:
        line(ratio <= 1.5, "tracer choke check site %s: choke %s, attackers %d steps, defenders %d, ratio %.2f (<= 1.5); two ways in with any choke shut" % (s, cell, a, d, ratio))
    run, where = straight_runs(g)
    line(run <= 40, "longest straight run %d m (<= 40), at %s" % (run, where))
    for side, ch in (("attackers", "a"), ("defenders", "d")):
        pts = [g.xz(p) for p in g.find(ch)]
        mx, mz = sum(p[0] for p in pts) / len(pts), sum(p[1] for p in pts) / len(pts)
        far = max(math.hypot(p[0] - mx, p[1] - mz) for p in pts)
        line(len(pts) == 5 and far <= 8, "%s: %d spawn spots, farthest %.1f m from their middle (<= 8)" % (side, len(pts), far))
    for s in ("A", "B"):
        c0 = g.find(s)[0]
        ring = [(c, r) for r in range(g.h) for c in range(g.w) if math.hypot((c - c0[0]) * C, (r - c0[1]) * C) <= 8.01]
        floor = [p for p in ring if g.walkable(*p) and abs(g.hg[p[1]][p[0]] - g.hg[c0[1]][c0[0]]) <= 1.01]
        blocked = [p for p in ring if p in g.cover or g.at(*p) == "c"]
        line(len(floor) == len(ring) and len(blocked) <= 4, "site %s radius 8 m: %d of %d cells floor within 1 m of the site, %d with cover" % (s, len(floor), len(ring), len(blocked)))
    mats = {}
    for t_ in info["thin"]: mats[t_["mat"]] = mats.get(t_["mat"], 0) + 1
    need = m["need"]
    line(all(mats.get(k, 0) >= v for k, v in need.get("thin", {}).items()), "thin walls %s (brief %s)" % (mats, need.get("thin", {})))
    line(all(f in out["features"] for f in need.get("features", [])), "features %s (required %s)" % (out["features"], need.get("features", [])))
    n = len(info["cover"])
    line(10 <= n <= 13, "cover pieces %d (10-13): %s" % (n, ", ".join(sorted({c["donor"].split("/")[-1] + " x%d" % sum(1 for d in info["cover"] if d["donor"] == c["donor"]) for c in info["cover"]}))))
    line(all(os.path.exists(donor(c)) for c in {c["char"] for c in info["cover"]}), "every cover donor model exists")
    line(all(g.walkable(*c["cell"]) for c in info["cover"]), "every cover piece stands on a floor cell")
    heights = sorted({h for row in g.hg for h in row})
    lines.append("INFO floor heights used (m): %s" % heights)
    lines.append("INFO %d items, %d doors (%d use, %d glass, %d crate), %d ladders, %d barriers" % (
        0, len(out.get("doors", [])), sum(1 for d in out.get("doors", []) if d.get("use")), sum(1 for d in out.get("doors", []) if d.get("kind") == "glass"),
        sum(1 for d in out.get("doors", []) if d.get("kind") == "crate"), len(out.get("ropes", [])), len(out["barriers"])))
    paths = {"atk_A": path_of(pa, sa_, A), "atk_B": path_of(pa, sa_, B), "def_A": path_of(pd, sd_, A), "def_B": path_of(pd, sd_, B)}
    return ok, lines, paths, run


def render(m, g, out, info, paths, path):
    from PIL import Image, ImageDraw, ImageFont
    cs = max(30, 1100 // g.w)
    Wp, Hp = g.w * cs, g.h * cs + 40
    im = Image.new("RGB", (Wp, Hp), (250, 246, 238))
    d = ImageDraw.Draw(im)
    try:
        font = ImageFont.truetype("arialbd.ttf", max(10, cs // 4))
        big = ImageFont.truetype("arialbd.ttf", cs * 2 // 3)
    except OSError:
        font = big = ImageFont.load_default()
    maxh = max(1.0, max(max(row) for row in g.hg))
    for r in range(g.h):
        for c in range(g.w):
            ch = g.at(c, r)
            x, y = c * cs, r * cs
            if ch == " ":
                col = (20, 24, 34) if m.get("chasm") else (90, 86, 82)
            elif ch == "#":
                col = (52, 50, 50)
            else:
                k = g.hg[r][c] / maxh
                col = (int(232 - 110 * k), int(222 - 90 * k), int(200 - 40 * k))
                if ch in ",AB": col = (col[0], int(col[1] * 0.85), int(col[2] * 0.75))
            d.rectangle([x, y, x + cs - 1, y + cs - 1], fill=col)
            if (c, r) in g.ramp:
                u = g.ramp[(c, r)][0]
                cx, cy = x + cs / 2, y + cs / 2
                d.line([cx - u[0] * cs * 0.35, cy - u[1] * cs * 0.35, cx + u[0] * cs * 0.35, cy + u[1] * cs * 0.35], fill=(60, 60, 140), width=3)
                d.polygon([(cx + u[0] * cs * 0.4, cy + u[1] * cs * 0.4), (cx + u[0] * cs * 0.15 - u[1] * cs * 0.15, cy + u[1] * cs * 0.15 + u[0] * cs * 0.15),
                           (cx + u[0] * cs * 0.15 + u[1] * cs * 0.15, cy + u[1] * cs * 0.15 - u[0] * cs * 0.15)], fill=(60, 60, 140))
    comp, seen = [], set()
    for r in range(g.h):
        for c in range(g.w):
            if (c, r) in seen or not g.walkable(c, r) or (c, r) in g.ramp: continue
            grp, q = [], [(c, r)]
            seen.add((c, r))
            while q:
                p = q.pop()
                grp.append(p)
                for dd in DIRS.values():
                    n = (p[0] + dd[0], p[1] + dd[1])
                    if n not in seen and g.walkable(*n) and n not in g.ramp and abs(g.hg[n[1]][n[0]] - g.hg[r][c]) < 0.01: seen.add(n), q.append(n)
            free = [p for p in grp if g.at(*p) in ".," and len(grp) > 1] or grp
            p = min(free, key=lambda p: (p[0] - sum(a[0] for a in grp) / len(grp)) ** 2 + (p[1] - sum(a[1] for a in grp) / len(grp)) ** 2)
            d.text((p[0] * cs + 3, p[1] * cs + cs - cs // 3 - 2), "%.1f" % g.hg[r][c], fill=(90, 60, 30), font=font)
    for t_ in info["thin"]:
        a, b = t_["cells"][0], t_["cells"][-1]
        col = {"wood": (200, 120, 30), "metal": (40, 150, 200), "brick": (190, 40, 40)}[t_["mat"]]
        if t_["ax"]:
            y = a[1] * cs + cs // 2
            d.rectangle([a[0] * cs, y - 3, (b[0] + 1) * cs, y + 3], fill=col)
        else:
            x = a[0] * cs + cs // 2
            d.rectangle([x - 3, a[1] * cs, x + 3, (b[1] + 1) * cs], fill=col)
    routes = {"atk_A": (200, 40, 40), "atk_B": (230, 110, 40), "def_A": (40, 70, 200), "def_B": (40, 160, 200)}
    for k, col in routes.items():
        pts = [(p[0] * cs + cs / 2 + (3 if "B" in k else -3), p[1] * cs + cs / 2 + (3 if "def" in k else -3)) for p in paths[k]]
        d.line(pts, fill=col, width=3)
    for r in range(g.h):
        for c in range(g.w):
            ch = g.at(c, r)
            x, y = c * cs, r * cs
            if ch in COVER or ch == "c":
                d.rectangle([x + cs * 0.2, y + cs * 0.2, x + cs * 0.8, y + cs * 0.8], fill=(110, 80, 50) if ch != "c" else (170, 120, 60), outline=(30, 20, 10))
                d.text((x + cs * 0.32, y + cs * 0.25), ch, fill=(255, 255, 255), font=font)
            elif ch in "ad":
                d.ellipse([x + cs * 0.25, y + cs * 0.25, x + cs * 0.75, y + cs * 0.75], fill=(200, 40, 40) if ch == "a" else (40, 70, 200))
            elif ch in "AB":
                d.ellipse([x + cs / 2 - 2 * cs, y + cs / 2 - 2 * cs, x + cs / 2 + 2 * cs, y + cs / 2 + 2 * cs], outline=(180, 40, 120), width=3)
                d.text((x + cs * 0.2, y), ch, fill=(150, 20, 90), font=big)
            elif ch == "j":
                d.rectangle([x + 2, y + 2, x + cs - 3, y + cs - 3], outline=(230, 160, 0), width=3)
            elif ch in "_-":
                d.rectangle([x + 2, y + cs * 0.4, x + cs - 3, y + cs * 0.6], fill=(220, 160, 30) if ch == "_" else (90, 140, 230))
            elif ch == "N":
                d.rectangle([x + cs * 0.1, y + cs * 0.35, x + cs * 0.9, y + cs * 0.65], fill=(120, 70, 30), outline=(0, 0, 0))
                d.text((x + cs * 0.38, y + cs * 0.3), "N", fill=(255, 255, 255), font=font)
            elif ch == "g":
                d.rectangle([x + 2, y + cs * 0.42, x + cs - 3, y + cs * 0.58], fill=(120, 200, 230))
            elif ch == "L":
                d.rectangle([x + cs * 0.3, y + 4, x + cs * 0.7, y + cs - 4], outline=(30, 140, 60), width=3)
                d.text((x + cs * 0.38, y + cs * 0.3), "L", fill=(30, 140, 60), font=font)
    d.text((6, g.h * cs + 8), "%s  %d x %d m  4 m cells  red/orange: attacker routes to A/B, blue/cyan: defender routes; heights in m; orange wood, blue metal, red brick thin walls" % (
        m["name"], g.w * C, g.h * C), fill=(20, 20, 20), font=font)
    im.save(path)


def guide(m, g, out, info, lines, run):
    hs = sorted({h for row in g.hg for h in row})
    ramps = {}
    for cell, (u, b, rise) in g.ramp.items(): ramps.setdefault((u, rise), []).append(cell)
    t = ["# %s build guide (traced by tools/counter_strike_maps.py)" % m["name"], "",
         "Sheet `assets/games/counter_strike/match/maps/%s.png`; level `library/layouts/levels/counter_strike/%s.json`; %d x %d m, 4 m cells, origin at the drawing's top left, y up." % (
             m["slug"], m["slug"], g.w * C, g.h * C), "",
         "## Floors and transitions",
         "Heights used (m above the lowest floor): %s. Ramps (%d cells): kit ramps scaled to their rise, the rest of the cell a deck; rises per cell %s." % (
             ", ".join("%.1f" % h for h in hs), len(g.ramp), sorted({r for (_, r) in ramps})), ""]
    t += ["Regions: " + "; ".join("%s cols %d-%d rows %d-%d" % (n, c0, c1, r0, r1) for n, c0, r0, c1, r1 in m["regions"]), "",
          "## Runs and widths", "Longest straight run %d m. Clear widths: one cell 3.2 m, two cells 7.2 m (walls stand 0.4 m into each cell)." % run, "",
          "## Cover", "| cell | donor | footprint m | height m |", "|---|---|---|---|"]
    t += ["| %d,%d | %s | %.1f x %.1f | %.1f |" % (c["cell"][0], c["cell"][1], c["donor"], c["footprint_m"][0], c["footprint_m"][1], c["height_m"]) for c in info["cover"]]
    t += ["", "## Thin walls"] + ["- %s, %d m, cells %s" % (x["mat"], x["len_m"], x["cells"]) for x in info["thin"]]
    if out.get("doors"): t += ["", "## Doors and breakables"] + ["- %s at %s" % ("use-key door" if d.get("use") else d.get("kind"), d["at"]) for d in out["doors"]]
    if out.get("ropes"): t += ["", "## Ladders"] + ["- %s m to %s m at %s" % (r["low"], r["high"], r["at"]) for r in out["ropes"]]
    t += ["", "## Checks", ""] + ["    " + x for x in lines]
    if m.get("notes"): t += ["", "## Differences from the sheet or the brief"] + ["- " + x for x in m["notes"]]
    return "\n".join(t) + "\n"


STONE = ("stone", "#cbbfa6", "#d8ccb0", "#b8a888", "#4a7a7a")
MAPS = [
    M("dusk_ii", "Dusk II", STONE[:5] + ("#9cc8ec", "#f4e4cc"), (22, 20), draw(22, 20, [
        (8, 1, 11, 2, ".", 2.0), (12, 1, 13, 1, ".", 2.0), (14, 1, 14, 1, ">", 2.0), (15, 1, 20, 5, ",", 3.5),
        (7, 2, 7, 2, ".", 1.0), (8, 2, 8, 2, ">", 1.0), (2, 3, 7, 7, ",", 1.0),
        (10, 3, 11, 3, ".", 2.0), (10, 4, 11, 5, "^", 2.0), (8, 6, 12, 8, ".", 1.0),
        (13, 7, 13, 8, ">", 1.0), (14, 7, 17, 8, ".", 2.0), (18, 8, 18, 8, ".", 2.0), (18, 6, 18, 7, "^", 2.0),
        (14, 9, 14, 10, ".", 2.0), (14, 11, 18, 11, ".", 2.0),
        (9, 9, 10, 9, "^", 0.0), (4, 9, 7, 9, ".", 0.0), (4, 10, 12, 12, ".", 0.0), (9, 10, 10, 10, "^", 0.0),
        (11, 13, 12, 15, "v", 0.0), (11, 16, 12, 16, "_", 2.0), (7, 17, 13, 18, ".", 2.0),
        (1, 8, 1, 8, ".", 2.0), (2, 8, 2, 8, "v", 2.0), (1, 9, 2, 13, ".", 2.0), (2, 14, 4, 15, ".", 2.0), (4, 16, 6, 16, ".", 2.0), (6, 17, 6, 17, ".", 2.0),
        (19, 8, 20, 15, ".", 2.0), (15, 16, 20, 16, ".", 2.0), (14, 17, 15, 17, ".", 2.0),
        (5, 8, 5, 8, ".", 1.0), (4, 8, 4, 8, "^", 0.0), (8, 9, 8, 9, ".", 1.0), (11, 9, 11, 9, ".", 1.0), (15, 6, 15, 6, ".", 2.0), (17, 6, 17, 6, ".", 2.0)],
        [(9, 1, "ddd"), (9, 2, "d"), (11, 2, "d"), (12, 1, "-"), (7, 2, "-"), (10, 3, "--"), (9, 17, "aaa"), (9, 18, "a"), (11, 18, "a"),
         (6, 17, "_"), (14, 17, "_"), (18, 4, "A"), (4, 6, "B"), (18, 8, "j"), (2, 11, "j"), (4, 9, "j"), (8, 8, "j"),
         (7, 6, "w"), (7, 7, "w"), (7, 4, "w"), (5, 8, "w"), (8, 9, "m"), (11, 9, "m"), (15, 6, "k"), (17, 6, "k"),
         (16, 1, "b"), (20, 3, "b"), (16, 4, "b"), (20, 1, "Q"), (5, 6, "x"), (3, 4, "x"), (6, 4, "x"), (10, 7, "r"), (15, 8, "p"), (16, 7, "p"),
         (2, 12, "r"), (20, 12, "i"), (6, 11, "b")]),
      [["DEFENDER CAMP", 8, 1, 11, 2], ["REAR LINK EAST", 12, 1, 14, 1], ["REAR LINK WEST", 7, 2, 8, 2], ["A SITE", 15, 1, 20, 5],
       ["B SHEDS", 2, 3, 7, 7], ["CAMP STAIR", 10, 3, 11, 5], ["LANDING", 8, 6, 12, 8], ["COLONNADE", 13, 7, 18, 8], ["A STAIR", 18, 6, 18, 7],
       ["BRIDGE", 14, 9, 18, 11], ["DITCH", 4, 9, 12, 12], ["SOUTH STAIR", 11, 13, 12, 16], ["ATTACKER CAMP", 7, 17, 13, 18],
       ["WEST RING", 1, 8, 6, 17], ["EAST RING", 14, 7, 20, 17]],
      {"thin": {"wood": 3, "metal": 2, "brick": 2}, "features": ["wall-penetration"]},
      {"aA": 78, "aB": 84, "dA": 40, "dB": 44, "extra": {"landing": (8, 8)}, "x_landing": "attackers 70, defenders 36"},
      notes=["Heights follow the brief (ditch 0, yard 2.0, landing and B 1.0, colonnade and bridge 2.0, A 3.5), not the sheet's -2 / 0 / +2 / +4.",
             "Rear links from the defender camp to A (east) and B (west) are added: the brief asks for a rear rotation link and 40/44 m defender times; the sheet shows only the camp corridor.",
             "The landing sits 8 m west of the sheet's so the two stairs into the ditch are offset by a cell; that jog keeps the camp-to-camp line under 40 m.",
             "Colonnade is 24 m of pillared walk plus the 4 m ramp from the landing (brief 36 m): a longer straight colonnade breaks the 40 m run rule.",
             "Cover trimmed to 13 of the brief's 17 listed pieces (rule 10-13): crate_stack x5, crate x3, barrel_rack x2, pillar x2, signpost, kit platform."]),
    M("mirrage", "Mirrage", ("stone", "#c89a74", "#e0c4a0", "#c4a07c", "#6a4a2a", "#f0c8a0", "#f4dcc0"), (19, 18), draw(19, 18, [
        (7, 1, 11, 2, ".", 0.0), (9, 3, 9, 3, ".", 0.0), (9, 4, 11, 4, ".", 0.0), (8, 4, 8, 4, "<", 0.0), (7, 4, 7, 4, ".", 1.5), (6, 4, 6, 4, "<", 1.5),
        (1, 3, 5, 7, ",", 3.0), (3, 8, 4, 9, "^", 1.5), (1, 10, 4, 10, ".", 1.5), (1, 11, 2, 13, "^", 0.0), (1, 14, 2, 16, ".", 0.0),
        (3, 15, 6, 16, ".", 0.0), (7, 15, 11, 16, ".", 0.0), (8, 11, 9, 14, ".", 0.0), (7, 6, 10, 10, ".", 0.0), (9, 5, 10, 5, ".", 0.0),
        (7, 5, 7, 5, ".", 1.5), (6, 6, 6, 6, ".", 3.0), (12, 2, 15, 2, ".", 0.0), (15, 3, 15, 3, "v", 0.0), (13, 3, 13, 3, ".", 0.0),
        (13, 4, 17, 8, ",", 0.5), (17, 9, 17, 9, "^", 0.0), (13, 9, 13, 9, ".", 0.0), (15, 9, 15, 9, ".", 0.0), (11, 10, 17, 11, ".", 0.0),
        (11, 12, 11, 14, ".", 0.0), (10, 11, 10, 14, ".", 0.0), (3, 14, 6, 14, ".", 0.0)],
        [(8, 1, "ddd"), (8, 2, "d"), (10, 2, "d"), (9, 3, "-"), (12, 2, "-"), (9, 5, "N"), (9, 15, "aaa"), (9, 16, "a"), (11, 16, "a"),
         (6, 15, "_"), (6, 16, "_"), (8, 14, "__"), (11, 14, "_"), (3, 5, "A"), (15, 5, "B"), (3, 10, "jj"), (16, 10, "jj"),
         (13, 3, "w"), (13, 9, "w"), (15, 9, "w"), (10, 5, "w"), (7, 5, "k"), (6, 6, "k"), (10, 14, "k"), (3, 14, "k"), (10, 11, "g"), (10, 12, "g"), (10, 13, "g"),
         (13, 10, "c"), (15, 11, "c"), (2, 4, "x"), (4, 6, "x"), (3, 15, "s"), (12, 10, "s"), (16, 11, "s"), (7, 16, "s"), (14, 5, "o"), (9, 12, "o"),
         (9, 7, "M"), (16, 7, "M"), (7, 9, "M"), (8, 7, "F"), (17, 4, "G")]),
      [["DEFENDER COURT", 7, 1, 11, 2], ["BACK HALL", 6, 3, 11, 5], ["EAST WALK", 12, 2, 15, 3], ["A TERRACE", 1, 3, 5, 7],
       ["TERRACE STAIR", 1, 8, 4, 13], ["WEST LANE", 1, 14, 6, 16], ["ATTACKER STREET", 7, 15, 11, 16], ["SPAWN STREET", 8, 11, 9, 14],
       ["SQUARE", 7, 6, 10, 10], ["SHOP PASSAGE", 10, 11, 11, 14], ["ARCADE", 11, 10, 17, 11], ["B GARDEN", 13, 4, 17, 9]],
      {"thin": {"wood": 4, "brick": 4}, "features": ["wall-penetration", "destructible-props"]},
      {"aA": 72, "aB": 80, "dA": 38, "dB": 36, "extra": {"square": (8, 10)}, "x_square": "-"},
      notes=["A wooden use-key door (N) closes the passage between the square and the rear corridor, so the defenders' swap behind the square is a choice and the tracer sees the attackers' short way through it as shut.", "The terrace stair to A is two flights (three 0.5 m ramps to a 1.5 m landing, then two 0.75 m ramps) for the brief's six 0.5 m steps; the sheet's +1.5 m back hall is kept on its west arm so defenders walk up to A.",
             "The whole B garden is the 0.5 m pergola dais (ramps from the arcade), not a small dais in its middle: a 0.5 m step anywhere else would be a wall for the player.",
             "The attacker lane to A starts from a west exit of the spawn street rather than a fork half-way up it, and the arcade runs along the south of B into its east side: both stretch the routes to the 66 m floor on a 76 x 72 m map.",
             "The east defender walk enters B from the north (sheet: via the +1.5 m east arm); it is level, with a 0.5 m ramp into the garden.",
             "Three shop shutters and the back-hall wall are wood thin walls; four brick partitions (two facing the square, two at the spawn exits); the brief's crates and glass are placed in the arcade and between the street and the passage."]),
    M("infermo", "Infermo", ("stone", "#9a8a78", "#b4a68c", "#8c7c66", "#5a3a22", "#7aa4d0", "#c8d4dc"), (22, 21), draw(22, 21, [
        (7, 1, 13, 3, ".", 6.5), (14, 3, 14, 3, ".", 6.5), (14, 4, 14, 5, "^", 4.0), (14, 6, 19, 7, ".", 4.0), (15, 4, 19, 5, ".", 4.0),
        (8, 4, 9, 4, "^", 5.0), (7, 5, 11, 9, ".", 5.0), (6, 6, 6, 7, "<", 5.0), (1, 4, 5, 8, ",", 6.5),
        (12, 7, 12, 7, ".", 5.0), (13, 7, 13, 7, "<", 4.0), (7, 10, 7, 10, ".", 5.0), (8, 10, 8, 10, ".", 5.0), (10, 10, 10, 10, ".", 5.0),
        (5, 11, 11, 14, ".", 4.0), (8, 11, 8, 11, "^", 4.0), (8, 15, 9, 16, "^", 3.0), (6, 17, 15, 19, ".", 3.0),
        (1, 17, 5, 17, ".", 3.0), (1, 15, 1, 16, "^", 3.0), (1, 14, 3, 14, ".", 4.0), (3, 12, 3, 13, "^", 4.0), (1, 11, 3, 11, ".", 5.0), (1, 9, 1, 10, "^", 5.0),
        (17, 8, 17, 9, "^", 0.0), (14, 8, 14, 9, "^", 0.0), (13, 10, 17, 14, ",", 0.0),
        (16, 18, 16, 18, ".", 3.0), (17, 18, 17, 18, ">", 3.0), (18, 17, 20, 19, ".", 4.0), (19, 8, 20, 16, ".", 4.0)],
        [(11, 1, "ddd"), (11, 2, "dd"), (8, 3, "--"), (14, 3, "-"), (10, 18, "aaa"), (10, 19, "a"), (12, 19, "a"),
         (5, 17, "_"), (8, 17, "__"), (16, 18, "_"), (3, 6, "A"), (15, 12, "B"), (2, 11, "j"), (8, 12, "j"), (19, 12, "j"), (12, 7, "j"),
         (8, 10, "N"), (7, 10, "w"), (10, 10, "w"), (17, 5, "w"), (7, 18, "w"),
         (2, 6, "s"), (4, 7, "s"), (9, 7, "h"), (10, 17, "h"), (10, 6, "Z"), (6, 13, "H"), (10, 13, "l"), (14, 18, "l"), (17, 11, "l"),
         (15, 5, "K"), (14, 12, "K"), (19, 10, "K"), (20, 15, "K")]),
      [["DEFENDER HALL", 7, 1, 13, 3], ["HALL STAIR", 8, 4, 9, 4], ["PLAZA", 6, 5, 11, 9], ["A SHELF", 1, 4, 5, 8], ["WEST SWITCHBACK", 1, 9, 5, 17],
       ["GATEHOUSE", 7, 10, 10, 10], ["CENTRE TERRACE", 5, 11, 11, 14], ["BASE STAIR", 8, 15, 9, 16], ["ATTACKER BASE", 6, 17, 16, 19],
       ["FOOTBRIDGE", 12, 7, 13, 7], ["QUARRY RIM", 14, 3, 19, 7], ["B QUARRY", 13, 8, 17, 14], ["EAST TERRACE", 17, 8, 20, 19]],
      {"thin": {"wood": 4}, "features": ["wall-penetration", "door-open"]},
      {"aA": 94, "aB": 90, "dA": 46, "dB": 50, "extra": {"centre": (8, 12)}, "x_centre": "attackers 78"},
      notes=["Heights follow the brief (quarry B 0, base 3.0, centre 4.0, gatehouse and plaza 5.0, A shelf and defender hall 6.5, rim and east terrace 4.0), not the sheet's 0 / +4 / +8 / +12.",
             "The quarry rim sits at 4.0 with the terrace; the 5.0 m footbridge ramps down onto it. The ravine under the bridge is solid rock in the level (the sheet leaves it off-map), so nobody falls to its 1.5 m floor.",
             "B and the rim are drawn 8-12 m further north than on the sheet and the defender hall has its own ramp down to the rim, so defenders reach B in the brief's 50 m band; attackers reach B only round the east terrace and down the rim stair.",
             "The east terrace does not slope into B directly (a 4 m drop needs two ramp cells there is no room for); it joins the rim, which steps down into the quarry.",
             "The gatehouse door is a use-key wood door; the four hamlet-shed walls are wood partitions (two beside the gatehouse, one on the rim, one in the base)."]),
    M("nuka", "Nuka", ("metal", "#8c9094", "#a8acae", "#7c8288", "#4a5258", "#b8bcc0", "#d8dcd8"), (18, 20), draw(18, 20, [
        (5, 1, 11, 2, ".", 4.0), (12, 1, 12, 1, ".", 4.0), (12, 2, 12, 3, "v", 4.0), (10, 4, 14, 8, ",", 8.0), (9, 6, 9, 7, ".", 8.0),
        (1, 3, 7, 4, ".", 4.0), (1, 5, 2, 14, ".", 4.0), (6, 5, 6, 5, ".", 0.0), (4, 5, 4, 5, ".", 4.0), (8, 5, 8, 5, ".", 4.0),
        (4, 6, 8, 11, ",", 0.0), (3, 8, 3, 8, ".", 4.0), (3, 10, 3, 10, ".", 4.0),
        (9, 11, 12, 11, ">", 0.0), (13, 11, 13, 13, ".", 4.0), (14, 11, 14, 11, ".", 4.0), (13, 9, 13, 10, "^", 4.0),
        (5, 13, 12, 13, ".", 4.0), (5, 14, 5, 14, ".", 4.0), (7, 14, 7, 14, ".", 4.0), (9, 14, 9, 14, ".", 4.0),
        (1, 15, 9, 18, ".", 4.0), (10, 16, 14, 18, ".", 4.0), (15, 11, 15, 17, ".", 4.0)],
        [(6, 1, "ddd"), (6, 2, "d"), (8, 2, "d"), (5, 3, "---"), (12, 1, "-"), (2, 17, "aaa"), (2, 18, "a"), (4, 18, "a"),
         (1, 14, "__"), (5, 14, "_"), (10, 16, "_"), (10, 17, "_"), (10, 18, "_"), (12, 6, "A"), (6, 9, "B"),
         (13, 11, "j"), (13, 12, "j"), (1, 12, "j"), (6, 5, "L"), (14, 11, "N"),
         (4, 5, "m"), (8, 5, "m"), (3, 8, "m"), (3, 10, "m"), (7, 14, "m"), (9, 14, "m"),
         (10, 6, "R"), (14, 8, "Z"), (11, 5, "x"), (7, 8, "x"), (8, 18, "x"), (6, 7, "x"), (6, 17, "o"), (13, 17, "o"),
         (6, 16, "C"), (12, 17, "C"), (4, 7, "C"), (1, 9, "C"), (2, 13, "o")]),
      [["DEFENDER OFFICE", 5, 1, 12, 2], ["DECK RAMP", 12, 2, 12, 3], ["NORTH HALL", 1, 3, 8, 5], ["A ROOF DECK", 9, 4, 14, 8],
       ["LOADING DOCK", 1, 5, 2, 14], ["B PIT", 3, 6, 8, 11], ["FREIGHT RAMP", 9, 11, 12, 11], ["SERVICE STAIR", 13, 9, 13, 10],
       ["STAIR LANDING", 13, 11, 14, 12], ["SOUTH HALL", 5, 13, 13, 14], ["CONVEYOR GALLERY", 15, 11, 15, 17],
       ["ATTACKER YARD", 1, 15, 9, 18], ["TRUCK YARD", 10, 16, 14, 18]],
      {"thin": {"metal": 6}, "features": ["wall-penetration", "door-open", "ladder-climb"]},
      {"aA": 76, "aB": 84, "dA": 40, "dB": 36, "extra": {"landing": (13, 11)}, "x_landing": "-"},
      door_mat="metal", max_drop=4.6,
      notes=["Stacked sites cannot be expressed: LEVEL_FORMAT gives one floor height per cell (no rows_upper), so the brief's fallback is used: the A deck (8.0) sits east of the B pit (0) and overlaps it only at the 8 m shaft edge (cells 9,6-9,7), where the deck looks straight down into the pit.",
             "Attackers start in the south-west yard (not the whole south edge as on the sheet) so their walks to the north-east deck and the pit reach the 66 m floor; the sheet's right-hand truck yard stays as their east yard.",
             "The freight ramp is four 1 m ramp cells (16 m, 1:4 on average) from the stair landing west into the pit; the centre service stair (two 2 m ramp cells) climbs from the same landing to the deck, so the landing is the shared choke.",
             "The ladder well (4 m) drops from the north hall into the pit, the defenders' 12 m way to B; four control-room partitions and two pit pipe screens are sheet-metal thin walls; the gallery-end blast door is a metal use-key door.",
             "A crate stands in for the console (Wanted list) and a well-sized reactor core marks the shaft rim."]),
    M("0verpass", "0verpass", ("stone", "#9aa0a6", "#c4c8c8", "#a4a8ac", "#5a4a3a", "#b8d4ec", "#dce4e8"), (23, 19), draw(23, 19, [
        (15, 1, 21, 2, ".", 4.0), (2, 1, 14, 2, ".", 4.0), (2, 3, 3, 5, ".", 4.0), (2, 6, 3, 7, "^", 0.0), (1, 8, 3, 12, ".", 0.0),
        (1, 13, 5, 17, ",", 0.0), (4, 12, 5, 12, ">", 0.0), (6, 12, 6, 12, ".", 2.0), (8, 3, 8, 3, "^", 2.0), (5, 4, 8, 9, ".", 2.0),
        (7, 10, 16, 14, ".", 2.0), (17, 12, 18, 12, ".", 2.0), (10, 4, 17, 8, ",", 3.0), (12, 9, 12, 9, "^", 2.0), (16, 9, 16, 9, "^", 2.0),
        (10, 9, 10, 9, ".", 2.0), (14, 9, 14, 9, ".", 2.0), (9, 7, 9, 7, ">", 2.0), (21, 3, 21, 7, ".", 4.0), (20, 7, 20, 12, ".", 4.0), (19, 12, 19, 12, ">", 2.0),
        (9, 15, 9, 15, "v", 2.0), (12, 15, 13, 15, "v", 2.0), (8, 16, 15, 17, ".", 3.0)],
        [(9, 17, "ddddd"), (9, 16, "-"), (12, 16, "--"), (15, 1, "aaa"), (15, 2, "a"), (17, 2, "a"),
         (14, 1, "_"), (14, 2, "_"), (21, 3, "_"), (13, 6, "A"), (3, 14, "B"), (2, 4, "jj"), (7, 5, "jj"), (20, 12, "j"),
         (1, 13, "w"), (5, 13, "w"), (5, 16, "w"), (10, 9, "k"), (14, 9, "k"), (16, 11, "g"), (16, 13, "g"),
         (2, 11, "c"), (3, 9, "c"), (2, 17, "c"), (4, 13, "c"),
         (11, 10, "p"), (14, 10, "p"), (9, 12, "p"), (15, 12, "p"), (10, 14, "p"), (14, 14, "p"), (12, 12, "F"),
         (8, 6, "e"), (7, 7, "e"), (8, 1, "Y"), (11, 2, "z"), (13, 1, "o"), (16, 5, "o")]),
      [["ATTACKER ROAD", 17, 1, 21, 3], ["RAISED ROAD", 2, 1, 16, 2], ["ROAD BEND", 2, 3, 3, 7], ["DRY CANAL", 1, 8, 3, 12], ["B BOAT SHED", 1, 13, 5, 17],
       ["WEST YARD", 5, 3, 7, 9], ["FOUNTAIN PLAZA", 4, 10, 18, 14], ["A TERRACE", 10, 4, 17, 9], ["EAST FOOTPATH", 19, 4, 21, 12], ["DEFENDER STEPS", 8, 15, 15, 17]],
      {"thin": {"wood": 3, "brick": 2}, "features": ["wall-penetration", "destructible-props"]},
      {"aA": 82, "aB": 98, "dA": 42, "dB": 52, "extra": {"plaza": (12, 11)}, "x_plaza": "attackers 66"},
      thin_dir={(5, 13): "z", (5, 16): "z", (1, 13): "x"},
      notes=["Heights follow the brief (canal and B 0, plaza 2.0, A terrace 3.0, road and footpath 4.0, defender steps 3.0), not the sheet's 0 / +4 / +6 / +8 / +12.",
             "The flyover roof (6.0) over A is not built: the level has no roofs and the sheet's stair from the road straight down into A is left out, because with it attackers reach A in 36 m (brief 82 m).",
             "The east open area between A and the footpath is walled off; the footpath (36 m) jogs one cell west half-way and comes down to the plaza by a 2 m ramp.",
             "A west yard (sheet: the 0 m crate yard by the bend) drops from the road by a 2 m ramp to the plaza: the third attacker lane.",
             "Thin walls: the boat shed front and east wall are wood (one shoots from the plaza into B), the two planter walls between the plaza and A are brick; crates stand at the shed and in the canal, two glass panes make the plaza kiosk."]),
    M("anc1ent", "Anc1ent", ("stone", "#8a9a78", "#b8b890", "#94a080", "#5a4a2a", "#a8c8a0", "#d8e0b8"), (20, 20), text([
        "                    ",
        " ,,,,,  .d.d. ,,,,, ",
        " ,,,y,  .ddd. ,,,y, ",
        " ,,A,,    -   ,,B,, ",
        " ,,,,,  .s...w,,,,, ",
        " ,,,,,<<...s..,,,,, ",
        "    j ....^...  q.  ",
        " .>>. .........  .j ",
        " ^  . ..T...P.. ..  ",
        " ^  . ..>jT....w.q  ",
        " ^  . ...j.j<.. ..  ",
        " ^ .. ..P......w.q. ",
        " ^    ...T.....  N  ",
        " ^    ....v.... ..q ",
        " ^   .......... ..  ",
        " .<<<.  ..... ....  ",
        "          _         ",
        "        .aaa.       ",
        "        .a.a.       ",
        "                    "], 3.0, [
        (1, 1, 5, 5, 7.0), (4, 6, 4, 11, 7.0), (3, 11, 3, 11, 7.0), (1, 7, 1, 7, 6.0), (1, 15, 1, 15, 4.5),
        (9, 6, 11, 6, 0.0), (8, 7, 12, 7, 0.0), (7, 8, 13, 12, 0.0), (9, 13, 11, 13, 0.0), (10, 7, 10, 12, 1.5), (9, 9, 11, 10, 1.5)]),
      [["DEFENDER COURT", 8, 1, 12, 3], ["A ROOF TERRACE", 1, 1, 5, 5], ["A RAMP", 6, 5, 7, 5], ["SPIRAL RAMP", 1, 6, 5, 15], ["RING WALK", 6, 4, 14, 15],
       ["SHRINE PIT", 8, 6, 12, 13], ["CAUSEWAY", 10, 6, 10, 13], ["B FALLEN HALL", 14, 1, 18, 5], ["PILLAR CORRIDOR", 15, 6, 18, 15], ["ATTACKER COURT", 8, 16, 12, 18]],
      {"thin": {"wood": 3}, "features": ["wall-penetration", "door-open"]},
      {"aA": 90, "aB": 86, "dA": 48, "dB": 40, "extra": {"shrine stair": (10, 13)}, "x_shrine stair": "attackers 62"},
      notes=["Radial plan: an octagonal shrine pit (0 m, 20 x 32 m, corners stepped on the 4 m grid) is enclosed by a closed ring walkway (3.0 m) that touches both spawns, the A ramp, the spiral, B and the pillar corridor.",
             "The causeway runs straight north-south through the pit at 1.5 m with a shrine stair at each end up to the ring; the central dais (12 x 8 m) carries a statue that splits the line, and two side stairs lead down into the pit (the only ways out of it; the ring edge is a 3 m drop).",
             "The spiral on the west turns the same way four times: east-to-west foot (3 ramp cells), up the west wall (7 cells), east along the top (2 cells) to A, and an inner coil that ends in a 7 m lookout; 48 m of ramp from 3.0 to 7.0, longer than the brief's 28 m so the legs read as a spiral.",
             "Defenders reach A by a two-cell ramp from the ring's north-west corner (the sheet draws none; without it their only way is the spiral).",
             "The pillar corridor leaves the ring's south-east corner, runs east, then winds north in three offsets past four broken pillars to B; its wooden gate (use key) stands in the lower corridor where the sheet draws it.",
             "Vine walls: two wood partitions between the ring and the corridor, one between the ring and B. Sandstone walls (no collision in their model) are left out: broken_pillar x4, statue_plinth x3, pillar_toppled x2, stone_wall_segment x2, bush x2."]),
    M("anubls", "Anubls", ("stone", "#c8a878", "#e0c898", "#b89868", "#6a4a2a", "#58b8d0", "#f8ecd0"), (21, 21), text([
        "                     ",
        "        .dd.-..>,,b, ",
        " ,,,,,  .dd. ^ ,,,,, ",
        " ,,,,,, ..d. . ,,B,, ",
        " ,,A,,^  --  . ,,,,, ",
        " ,,,, ......w.  ,,,  ",
        " ,,,,,       .>...^  ",
        "  ^    .>..j<....e.. ",
        " .j... ^...... ..... ",
        " jjjp.........k.k^k  ",
        "  ^G  ^.......  ...  ",
        " ...w .......b  jjj  ",
        " .M.  ...h..<.  .F.  ",
        " ...w ........  ...  ",
        " M..  ....p.p.  ...  ",
        " .M.w ........  ...  ",
        " .....   __ __  ...  ",
        "  ..p._.....v   ...  ",
        "       ..aaa..  ...  ",
        "       ...a.a._..    ",
        "                     "], 1.0, [
        (1, 2, 5, 6, 3.0), (6, 3, 6, 3, 3.0), (15, 1, 19, 5, 3.0), (1, 8, 6, 9, 2.0), (14, 6, 19, 9, 2.0), (13, 7, 13, 7, 2.0),
        (13, 2, 13, 6, 0.0), (12, 8, 13, 16, 0.0), (9, 7, 11, 7, 4.0), (7, 7, 7, 7, 2.5)]),
      [["DEFENDER YARD", 8, 1, 11, 3], ["REAR LANE", 12, 1, 15, 1], ["A HIGH COURT", 1, 2, 6, 6], ["NORTH STREET", 6, 4, 12, 5],
       ["A LOWER TERRACE", 1, 7, 6, 9], ["MARKET STREET", 1, 10, 5, 17], ["WELL PLAZA", 6, 8, 11, 15], ["ROOF WALK", 7, 7, 12, 7],
       ["CANAL", 12, 2, 13, 17], ["B GARDEN", 15, 1, 19, 5], ["B LOWER TERRACE", 14, 6, 19, 9], ["EAST LANE", 16, 10, 18, 19], ["ATTACKER COURT", 6, 17, 15, 19]],
      {"thin": {"wood": 4, "brick": 3}, "features": ["wall-penetration"]},
      {"aA": 80, "aB": 88, "dA": 42, "dB": 46, "extra": {"plaza": (9, 11)}, "x_plaza": "attackers 58"},
      thin_dir={(4, 11): "z", (4, 13): "z", (4, 15): "z", (12, 5): "z", (14, 9): "z", (16, 9): "z", (18, 9): "x"},
      notes=["Heights follow the brief (canal bed 0, streets, plaza and courtyard 1.0, A lower terrace 2.0, A 3.0, B lower terrace 2.0, B 3.0, bridge 2.0, roof walk 4.0), not the sheet's 0 / +2 / +4.",
             "Figure-eight: the west loop runs courtyard - market street - arch stair - A lower terrace - plaza stair - plaza; the east loop runs courtyard - east lane - garden staircase - B lower terrace - bridge - roof walk - plaza. Both loops close on the well plaza.",
             "The canal is a walkable 0 m channel down the middle-right, 4 m wide north of the bridge (16 m, from a stair off the rear lane to a stair into B's lower terrace) and 8 m wide south of it (36 m, a stair up into the plaza and one up into the attacker courtyard). The bridge is a solid 2 m deck across it: the format has one floor per cell, so nobody walks under it.",
             "The roof walk (4.0) is reached from the plaza by two 1.5 m flights with a landing, looks down into the plaza and crosses to B over the bridge by a 2 m ramp.",
             "The raised well stands in the plaza as the well model (cover), not as a 2 m floor.",
             "Thin walls: three market stall screens (wood) on the market side of the west block and one on the canal bank of the north street; three brick partitions between the canal and B's lower terrace and between the terrace and the east lane beside the staircase."]),
    M("vertiga", "Vertiga", ("stone", "#9a9a98", "#b4b2ac", "#8c8c8a", "#5a5a5a", "#a8d0ec", "#e8e8ec"), (18, 18), draw(18, 18, [
        (13, 1, 16, 2, ".", 8.0), (10, 1, 12, 1, ".", 8.0), (10, 2, 10, 5, ".", 8.0), (6, 6, 10, 8, ",", 8.0), (5, 9, 10, 10, ",", 8.0), (11, 8, 11, 8, ".", 8.0),
        (1, 1, 5, 5, ",", 4.0), (6, 3, 6, 3, ">", 4.0), (7, 3, 8, 3, ".", 6.0), (9, 3, 9, 3, ">", 6.0),
        (1, 6, 4, 8, ".", 0.0), (1, 9, 1, 9, ".", 0.0), (2, 9, 2, 9, ".", 0.0), (4, 9, 4, 9, ".", 0.0),
        (1, 11, 1, 15, "^", 0.0), (1, 10, 1, 10, ".", 5.0), (2, 10, 4, 10, ">", 5.0), (1, 16, 5, 16, ".", 0.0), (3, 15, 3, 15, ".", 0.0),
        (3, 12, 16, 14, ".", 0.0), (6, 15, 10, 16, ".", 0.0), (13, 5, 16, 9, ".", 4.0), (14, 10, 14, 11, "^", 0.0), (11, 5, 12, 5, "<", 4.0)],
        [(13, 2, "ddd"), (13, 1, "d"), (15, 1, "d"), (12, 1, "-"), (6, 16, "aaaaa"), (6, 15, "_____"),
         (8, 8, "A"), (3, 3, "B"), (5, 10, "j"), (2, 7, "j"), (14, 9, "j"), (2, 6, "L"),
         (8, 12, "w"), (12, 13, "w"), (15, 7, "w"), (6, 7, "w"), (16, 12, "w"), (2, 9, "m"), (4, 9, "m"), (11, 8, "m"),
         (10, 14, "C"), (5, 13, "C"), (8, 6, "b"), (2, 1, "b"), (14, 7, "b"), (4, 12, "r"), (16, 6, "r"), (12, 12, "Z"), (16, 14, "Y"),
         (1, 6, "p"), (14, 13, "p")]),
      [["DEFENDER DECK", 13, 1, 16, 2], ["TOP CORRIDOR", 10, 1, 12, 5], ["A TOP DECK", 5, 6, 11, 10], ["B PLATFORM", 1, 1, 5, 5], ["CRANE GANTRY", 6, 3, 9, 3],
       ["SCAFFOLD BAY", 1, 6, 4, 9], ["FREIGHT RAMP", 1, 10, 4, 15], ["LOWER FLOOR", 1, 12, 16, 14], ["ATTACKER LOBBY", 6, 15, 10, 16], ["MEZZANINE", 13, 5, 16, 11]],
      {"thin": {"wood": 5, "metal": 3}, "features": ["wall-penetration", "ladder-climb", "fall-damage"]},
      {"aA": 88, "aB": 76, "dA": 40, "dB": 38, "extra": {"mezzanine": (14, 8)}, "x_mezzanine": "attackers 54"},
      thin_dir={(8, 12): "z", (12, 13): "z", (15, 7): "x", (6, 7): "z", (16, 12): "x", (2, 9): "x", (4, 9): "x", (11, 8): "z"},
      void=[(0, 2), (0, 3), (0, 4), (17, 6), (17, 7), (17, 8), (5, 0), (6, 2), (7, 2), (8, 2), (7, 4), (8, 4)],
      chasm=True, fall_damage=True, max_drop=8.5,
      notes=["The sheet's three floor plans are folded into one plan with heights (format has one floor): lower floor 0, mezzanine 4.0, B platform 4.0, gantry 6.0, A deck and the defender deck 8.0.",
             "The freight ramp is 36 m as the brief says but bends once (five cells up the west wall to a 5 m landing, three cells east onto the A deck), so no straight run passes 40 m.",
             "The 4.0 m scaffold ladder climbs from the bay under B to the B platform (the brief's 4 m climb); the gantry (6.0, 16 m with its ramps) joins the top corridor to B, shorter than the brief's 28 m to fit 72 m.",
             "Open edges: the ramp landing drops 5 m into the scaffold bay (fall damage), and the gantry, B's west side and the mezzanine's east side open onto the void (fall_y -8). The bay is walled from the A deck so the deck is reached only by the ramp head and the corridor.",
             "Thin walls: plywood partitions (wood) in the lower floor, mezzanine and on the A deck; scaffold panels (metal) at the bay edge and the A deck's east rail."]),
]


def main():
    want = [a for a in sys.argv[1:] if not a.startswith("-")]
    os.makedirs(WORK, exist_ok=True)
    allok = True
    for m in MAPS:
        if want and m["slug"] not in want: continue
        try:
            g, out, items, info = build(m)
        except AssertionError as e:
            print("FAIL %s: %s" % (m["name"], e))
            allok = False
            continue
        ok, lines, paths, run = checks(m, g, out, info)
        lines = [l.replace("INFO 0 items", "INFO %d items" % len(items)) for l in lines]
        allok &= ok
        print("== %s %s" % (m["name"], "PASS" if ok else "FAIL"))
        for l in lines:
            if not l.startswith("PASS") or "-v" in sys.argv: print("  " + l)
        with open(os.path.join(WORK, m["slug"] + "_checks.txt"), "w", encoding="utf-8") as f:
            f.write("%s (%s) checks by tools/counter_strike_maps.py: %s\n" % (m["name"], m["slug"], "ALL PASS" if ok else "FAILS"))
            f.write("\n".join(lines) + "\n\nDrawing:\n" + "\n".join(g.rows) + "\n\nHeights (x 0.5 m):\n" + "\n".join(out["heights"]) + "\n")
        render(m, g, out, info, paths, os.path.join(WORK, m["slug"] + "_overhead.png"))
        with open(os.path.join(WORK, m["slug"] + ".md"), "w", encoding="utf-8") as f: f.write(guide(m, g, out, info, lines, run))
        if "--write" in sys.argv:
            os.makedirs(OUT, exist_ok=True)
            spawns = out["spawns"]
            rec = {"source": {"image": "assets/games/counter_strike/match/maps/%s.png" % m["slug"], "traced_by": "tools/counter_strike_maps.py",
                              "games": ["counter-strike"]},
                   "level": {"title": m["name"], "start": spawns[0][0], "edit_grid": {"size": [out["size"][0], 8, out["size"][1]], "step": 1},
                             "items": items, "tactical": {"maps": [out]}}}
            with open(os.path.join(OUT, m["slug"] + ".json"), "w", encoding="utf-8") as f:
                json.dump(rec, f, indent="\t", ensure_ascii=False)
                f.write("\n")
    if "--write" in sys.argv and not want:
        rot = [{"name": m["name"], "level_file": "library/layouts/levels/counter_strike/%s.json" % m["slug"], "sky": m["sky"], "ambient": m["ambient"],
                "box_tex": {k: "res://assets/games/counter_strike/match/tex/%s/%s.png" % (m["slug"], k) for k in ("floor", "walls", "trim")}} for m in MAPS]
        for e in rot: e["box_tex"]["tile_m"] = 3
        with open(os.path.join(WORK, "rotation.json"), "w", encoding="utf-8") as f: json.dump(rot, f, indent="\t")
    if not want: contact()
    print("ALL PASS" if allok else "SOME FAIL")


def contact():
    from PIL import Image, ImageDraw
    tile, pad = 520, 12
    sheet = Image.new("RGB", (2 * (2 * tile + pad) + 3 * pad, 4 * (tile + 30) + pad), (246, 242, 234))
    d = ImageDraw.Draw(sheet)
    for i, m in enumerate(MAPS):
        x, y = pad + (i % 2) * (2 * tile + 2 * pad), pad + (i // 2) * (tile + 30)
        for j, path in enumerate((os.path.join(ROOT, "assets/games/counter_strike/match/maps/%s.png" % m["slug"]), os.path.join(WORK, m["slug"] + "_overhead.png"))):
            if not os.path.exists(path): continue
            im = Image.open(path).convert("RGB")
            im.thumbnail((tile, tile))
            sheet.paste(im, (x + j * (tile + pad // 2), y))
        d.text((x, y + tile + 6), "%s: sheet (left), trace (right)" % m["name"], fill=(30, 30, 30))
    sheet.save(os.path.join(WORK, "contact.png"))


if __name__ == "__main__":
    main()
