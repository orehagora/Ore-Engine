"""Builds layout JSONs from a few numbers per game (the breakdown's section 4 counts), one builder per archetype.

    python library/layouts/build_layouts.py archetypes          one example per archetype into archetypes/
    python library/layouts/build_layouts.py games <stem> ...    games/<stem>.json from SPECS (games.py next to this)
Then `tools/level_layout.py check` and `render` each file. Every layout is generated from counts and our generic labels;
nothing is traced from a real map. Seeded by the stem, so a rebuild gives the same layout.
"""
import hashlib
import json
import os
import random
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
G = 2


def even(v):
    return int(round(v / 2.0)) * 2


class B:
    def __init__(self, key, archetype, title, seed=None):
        self.d = {"key": key, "title": title, "archetype": archetype, "grid": 2, "speed": 4,
                  "floors": [{"id": "f0", "y": 0, "label": "ground"}], "rooms": [], "links": [], "points": [],
                  "zones": [], "route": [], "optional": [], "notes": [], "mechanics": [], "kit": {}}
        self.rnd = random.Random(int(hashlib.md5((seed or key).encode()).hexdigest()[:8], 16))
        self.n = 0

    def room(self, x, z, w, d, kind="room", label=None, floor="f0"):
        self.n += 1
        rid = "r%d" % self.n
        self.d["rooms"].append({"id": rid, "floor": floor, "kind": kind, "label": label if label is not None else "",
                                "rect": [even(x), even(z), max(2, even(w)), max(2, even(d))]})
        return rid

    def R(self, rid):
        return next(r for r in self.d["rooms"] if r["id"] == rid)

    def link(self, a, b, kind="door", **kw):
        """A link on the shared edge of two touching rects (or, across floors, in their overlap)."""
        ra, rb = self.R(a)["rect"], self.R(b)["rect"]
        ln = {"from": a, "to": b, "kind": kind}
        ln.update(kw)
        if kind != "warp":
            ax0, az0, ax1, az1 = ra[0], ra[1], ra[0] + ra[2], ra[1] + ra[3]
            bx0, bz0, bx1, bz1 = rb[0], rb[1], rb[0] + rb[2], rb[1] + rb[3]
            ox0, ox1, oz0, oz1 = max(ax0, bx0), min(ax1, bx1), max(az0, bz0), min(az1, bz1)
            mid = lambda lo, hi: even((lo + hi) / 2.0) + (1 if (hi - lo) >= 2 and even((lo + hi) / 2.0) + 1 < hi else 0)
            if ox0 <= ox1 and oz0 <= oz1:
                ln["at"] = [mid(ox0, ox1) if ox1 > ox0 else ox0, mid(oz0, oz1) if oz1 > oz0 else oz0]
            else:
                raise ValueError("rooms %s %s do not touch" % (a, b))
        self.d["links"].append(ln)
        return ln

    def centre(self, rid, dx=0, dz=0):
        x, z, w, d = self.R(rid)["rect"]
        return [even(x + w / 2.0) + dx + 1 if w >= 4 else x + w / 2.0, even(z + d / 2.0) + dz + 1 if d >= 4 else z + d / 2.0]

    def spot(self, rid, used=None):
        """A free 1 m spot inside a room, not on its edge."""
        x, z, w, d = self.R(rid)["rect"]
        used = used if used is not None else self.used
        for _ in range(60):
            p = [x + 1 + 2 * self.rnd.randrange(max(1, int(w / 2))), z + 1 + 2 * self.rnd.randrange(max(1, int(d / 2)))]
            if all(abs(p[0] - q[0]) + abs(p[1] - q[1]) >= 4 for q in used.get(rid, [])):
                used.setdefault(rid, []).append(p)
                return p
        p = [x + 1, z + 1]
        used.setdefault(rid, []).append(p)
        return p

    used = None

    def pt(self, kind, rid, label=None, **kw):
        if self.used is None:
            self.used = {}
        p = {"kind": kind, "at": self.spot(rid), "floor": self.R(rid)["floor"]}
        if label:
            p["label"] = label
        p.update(kw)
        self.d["points"].append(p)
        return p

    def zone(self, rid, kind, count):
        for z in self.d["zones"]:
            if z["room"] == rid:
                z["enemies"].append({"kind": kind, "count": count})
                return
        self.d["zones"].append({"room": rid, "enemies": [{"kind": kind, "count": count}]})

    def save(self, path):
        json.dump(self.d, open(path, "w", encoding="utf-8"), indent=1)


# ---------- builders ----------

def snake(b, sizes, kinds=None, labels=None, gap=4, maxw=150, floor="f0", corridor="corridor"):
    """chain(), but every row's first room is placed under the previous row's last room."""
    kinds = kinds or ["room"] * len(sizes)
    labels = labels or [""] * len(sizes)
    ids, prev, x, z, ltr, rowH = [], None, 0, 0, True, 0
    for i, (w, d) in enumerate(sizes):
        if prev is not None:
            pr = b.R(prev)["rect"]
            nx = (x + gap) if ltr else (x - gap - w)
            if (ltr and nx + w > maxw) or (not ltr and nx < 0):  # wrap: go down, turn round
                z0 = max(r["rect"][1] + r["rect"][3] for r in b.d["rooms"] if r["floor"] == floor) + 8
                rx = pr[0] + pr[2] - w if ltr else pr[0]
                if w < 8 or pr[2] < 8:
                    rx = pr[0]
                rid = b.room(rx, z0, w, d, kinds[i], labels[i], floor)
                ox0, ox1 = max(rx, pr[0]), min(rx + w, pr[0] + pr[2])
                cx = even((ox0 + ox1) / 2.0) - 2 if ox1 - ox0 >= 4 else ox0
                c = b.room(cx, pr[1] + pr[3], min(4, max(2, ox1 - ox0)), z0 - pr[1] - pr[3], corridor, "", floor)
                b.link(prev, c)
                b.link(c, rid)
                ltr = not ltr
                x = rx if not ltr else rx + w
                ids.append(rid)
                prev = rid
                continue
            rz = pr[1] + even(pr[3] / 2.0) - even(d / 2.0)
            rid = b.room(nx, rz, w, d, kinds[i], labels[i], floor)
            if gap:
                band = max(rz, pr[1]) + even((min(rz + d, pr[1] + pr[3]) - max(rz, pr[1])) / 2.0) - 2
                cx = (pr[0] + pr[2]) if ltr else (nx + w)
                c = b.room(cx, band, gap, 4, corridor, "", floor)
                b.link(prev, c)
                b.link(c, rid)
            else:
                b.link(prev, rid)
            x = (nx + w) if ltr else nx
        else:
            rid = b.room(0, 0, w, d, kinds[i], labels[i], floor)
            x = w
        ids.append(rid)
        prev = rid
    return ids


def linear(b, n, size=(14, 12), arenas=(), boss=True, keys=0, checkpoints=0, enemy="melee", gap=4, maxw=150,
           side=0, kind="room", label="ROOM", floor="f0", start=True, goal=True, vary=0.35):
    sizes, kinds, labels = [], [], []
    for i in range(n):
        w = even(size[0] * (1 + b.rnd.uniform(-vary, vary)))
        d = even(size[1] * (1 + b.rnd.uniform(-vary, vary)))
        k, lab = kind, "%s %d" % (label, i + 1) if label else ""
        if i in arenas:
            w, d, k, lab = even(size[0] * 1.6), even(size[1] * 1.5), "arena", "ARENA"
        if boss and i == n - 1:
            w, d, k, lab = even(size[0] * 1.5), even(size[1] * 1.5), "boss", "BOSS ROOM"
        sizes.append((max(8, w), max(8, d)))
        kinds.append(k)
        labels.append(lab)
    ids = snake(b, sizes, kinds, labels, gap=gap, maxw=maxw, floor=floor)
    if start:
        b.pt("start", ids[0])
        labels[0] = "START"
        b.R(ids[0])["label"] = "START" if b.R(ids[0])["kind"] not in ("boss",) else b.R(ids[0])["label"]
    for k in range(keys):  # key in room i, the lock on the way into a later room
        i = 1 + (k * 2) % max(1, n - 2)
        j = min(n - 1, i + 2)
        letter = "ABCD"[k]
        b.pt("key", ids[i], key=letter)
        for ln in b.d["links"]:
            if ln["to"] == ids[j] or (ln["from"] != ids[j - 1] and ln["to"] in [ids[j]]):
                ln["key"] = letter
                break
        else:
            pass
    for c in range(checkpoints):
        b.pt("checkpoint", ids[max(1, (c + 1) * n // (checkpoints + 1))])
    for i, rid in enumerate(ids):
        r = b.R(rid)
        if r["kind"] == "arena":
            b.zone(rid, enemy, 6)
        elif r["kind"] == "boss":
            b.pt("boss", rid)
        elif i and i % 2 == 0 and enemy:
            b.zone(rid, enemy, 2 + i % 3)
    for s in range(side):  # side rooms above or below a room of the first row
        host = ids[1 + (s * 3) % max(1, n - 2)]
        hr = b.R(host)["rect"]
        sid = b.room(hr[0] + 2, hr[1] - 8, max(6, hr[2] - 4), 8, "safe", "SIDE ROOM")
        if any(o["id"] != sid and o["floor"] == floor and _ov(o["rect"], b.R(sid)["rect"]) for o in b.d["rooms"]):
            b.d["rooms"].pop()
            b.n -= 1
            continue
        b.link(host, sid)
        b.pt("pickup", sid)
        b.d["optional"].append([host, sid])
    if goal:
        b.pt("goal", ids[-1])
    b.d["route"] += ids
    return ids


def _ov(a, c):
    return a[0] < c[0] + c[2] and c[0] < a[0] + a[2] and a[1] < c[1] + c[3] and c[1] < a[1] + a[3]


def grid_world(b, cols, rows, cell, kinds=None, labels=None, floor="f0", tree=True, extra=0.3, label_cells=True, link_kind="opening"):
    """Regions tiling a rectangle; neighbours joined by openings (a spanning tree plus some extra)."""
    ids = {}
    for j in range(rows):
        for i in range(cols):
            k = kinds(i, j) if callable(kinds) else (kinds or "area")
            lab = labels(i, j) if callable(labels) else ""
            ids[i, j] = b.room(i * cell[0], j * cell[1], cell[0], cell[1], k, lab, floor)
    edges = [((i, j), (i + 1, j)) for i in range(cols - 1) for j in range(rows)] + \
            [((i, j), (i, j + 1)) for i in range(cols) for j in range(rows - 1)]
    b.rnd.shuffle(edges)
    parent = {k: k for k in ids}

    def find(k):
        while parent[k] != k:
            k = parent[k]
        return k
    made = set()
    for a, c in edges:
        if find(a) != find(c) or not tree or b.rnd.random() < extra:
            joined = find(a) != find(c)
            if joined:
                parent[find(a)] = find(c)
            ln = b.link(ids[a], ids[c], link_kind)
            if not joined:
                ln["extra"] = 1  # a loop link, not needed to reach anything

            made.add((a, c))
    return ids


def bfs_route(b, src, dst):
    adj = {}
    for ln in b.d["links"]:
        if ln.get("key") or ln.get("needs") or ln.get("flag"):
            pass
        adj.setdefault(ln["from"], []).append(ln["to"])
        if not ln.get("oneway"):
            adj.setdefault(ln["to"], []).append(ln["from"])
    prev, todo = {src: None}, [src]
    while todo:
        x = todo.pop(0)
        for y in adj.get(x, []):
            if y not in prev:
                prev[y] = x
                todo.append(y)
    out, x = [], dst
    while x is not None:
        out.append(x)
        x = prev.get(x)
    return out[::-1]


def open_world(b, cols, rows, cell, landmarks=4, camps=3, towns=1, enemy="wild", biome=None, start=(0, 0), goal=None, cps=2, dungeons=1):
    names = biome or ["FIELD", "FOREST", "HILLS", "LAKE SHORE", "MARSH", "ROCKS", "PLAIN", "COAST", "SNOWFIELD", "DUNES", "RUINS", "CANYON"]
    lab = lambda i, j: names[(i + j * cols) % len(names)] if (i + j) % 2 == 0 or cols * rows <= 6 else ""
    ids = grid_world(b, cols, rows, cell, kinds="area", labels=lab, extra=0.5)
    goal = goal or (cols - 1, rows - 1)
    b.pt("start", ids[start])
    allc = list(ids)
    b.rnd.shuffle(allc)
    for k in range(landmarks):
        b.pt("landmark", ids[allc[k % len(allc)]], "LANDMARK %d" % (k + 1))
    for k in range(camps):
        c = allc[(k + landmarks) % len(allc)]
        b.zone(ids[c], enemy, 3 + k % 3)
    for k in range(towns):
        c = allc[(k + 2) % len(allc)]
        b.R(ids[c])["kind"] = "safe"
        b.R(ids[c])["label"] = "TOWN" if k == 0 else "CAMP %d" % k
        b.pt("npc", ids[c])
    for k in range(cps):
        b.pt("checkpoint", ids[allc[(k * 3 + 1) % len(allc)]], "REST POINT")
    for k in range(dungeons):
        c = allc[(k * 2 + landmarks + 1) % len(allc)]
        b.pt("boss", ids[c], "DUNGEON / BOSS")
    b.pt("goal", ids[goal])
    b.d["route"] = bfs_route(b, ids[start], ids[goal])
    return ids


def arena(b, w, d, kind="arena", label="ARENA", spawns=4, pickups=3, hazards=0, enemy="melee", count=10, cover=0,
          landmark=None):
    a = b.room(0, 0, w, d, kind, label)
    b.pt("start", a)
    for k in range(spawns):
        x, z = [(1, 1), (w - 1, d - 1), (w - 1, 1), (1, d - 1), (w // 2 + 1, 1), (w // 2 + 1, d - 1), (1, d // 2 + 1), (w - 1, d // 2 + 1)][k % 8]
        b.d["points"].append({"kind": "spawn", "at": [x, z]})
    for _ in range(pickups):
        b.pt("pickup", a)
    for _ in range(hazards):
        b.pt("hazard", a)
    for k in range(cover):
        b.pt("landmark", a, "COVER")
    if landmark:
        b.pt("landmark", a, landmark)
    if count:
        b.zone(a, enemy, count)
    return a


def hub(b, spokes, depth=2, hub_size=None, spoke_room=(12, 12), gated=True, hub_label="HUB", spoke_label="WORLD",
        enemy="melee", boss=True, warp=False):
    per = [0, 0, 0, 0]
    for i in range(spokes):
        per[i % 4] += 1
    hs = hub_size or max(20, max(per) * (spoke_room[0] + 6) + 6)
    h = b.room(0, 0, hs, hs, "hub", hub_label)
    b.pt("start", h)
    b.pt("checkpoint", h)
    ends, k_by_side = [], [0, 0, 0, 0]
    for i in range(spokes):
        side = i % 4
        k = k_by_side[side]
        k_by_side[side] += 1
        off = 4 + k * (spoke_room[0] + 6) + (hs - per[side] * (spoke_room[0] + 6)) // 2
        prev, rooms = h, []
        for dd in range(depth):
            w, d = spoke_room
            dist = dd * (spoke_room[1] + 4)
            if side == 0:
                c = b.room(hs + dist, off, 4, 4, "corridor", "")
                r = b.room(hs + dist + 4, off - 4, w, d)
            if side == 1:
                c = b.room(off, hs + dist, 4, 4, "corridor", "")
                r = b.room(off - 4, hs + dist + 4, w, d)
            if side == 2:
                c = b.room(-dist - 4, off, 4, 4, "corridor", "")
                r = b.room(-dist - 4 - w, off - 4, w, d)
            if side == 3:
                c = b.room(off, -dist - 4, 4, 4, "corridor", "")
                r = b.room(off - 4, -dist - 4 - d, w, d)
            lk = b.link(prev, c)
            b.link(c, r)
            if dd == 0 and gated and 0 < i <= 4:
                lk["key"] = "ABCD"[i - 1]
            b.R(r)["label"] = "%s %d" % (spoke_label, i + 1) if dd == 0 else ("%s %d END" % (spoke_label, i + 1) if dd == depth - 1 else "")
            if enemy and dd >= 0:
                b.zone(r, enemy, 2 + dd)
            prev = r
            rooms.append(r)
        ends.append(rooms)
    for i, rooms in enumerate(ends):  # finishing spoke i gives the key to spoke i+1
        if gated and i < 4 and i + 1 < spokes:
            b.pt("key", rooms[-1], key="ABCD"[i])
        b.d["optional"].append([h] + rooms) if i else None
    last = ends[-1][-1] if not boss else ends[min(spokes, 5) - 1][-1]
    if boss:
        b.R(last)["kind"] = "boss"
        b.pt("boss", last)
    b.pt("goal", last)
    route = [h]
    for i in range(min(spokes, 5)):
        route += ends[i] + [h] if i < min(spokes, 5) - 1 else ends[i]
    b.d["route"] = route
    return h, ends


def track_loop(b, W, H, T, checkpoints=3, hazards=3, pickups=4):
    top = b.room(0, 0, W, T, "track", "START / FINISH STRAIGHT")
    right = b.room(W - T, T, T, H - 2 * T, "track", "")
    bot = b.room(0, H - T, W, T, "track", "BACK STRAIGHT")
    left = b.room(0, T, T, H - 2 * T, "track", "")
    infield = b.room(T, T, W - 2 * T, H - 2 * T, "area", "INFIELD (no driving)")
    b.link(top, right, "opening", oneway=True)
    b.link(right, bot, "opening", oneway=True)
    b.link(bot, left, "opening", oneway=True)
    b.link(left, top, "opening", oneway=True)
    b.link(top, infield, "door", flag="pit")
    b.pt("switch", top, "PIT LANE", id="pit")
    b.pt("start", top)
    b.pt("goal", top, "FINISH LINE")
    for r in (right, bot, left)[:checkpoints]:
        b.pt("checkpoint", r)
    for k in range(hazards):
        b.pt("hazard", [right, bot, left][k % 3])
    for k in range(pickups):
        b.pt("pickup", [top, right, bot, left][k % 4], "BOOST")
    b.d["route"] = [top, right, bot, left, top]
    b.d["speed"] = 25
    return top


def lanes(b, W, H, n_lanes=3, towers=2, jungle=True, base="BASE"):
    bw = 24
    a = b.room(0, 0, bw, H, "safe", base + " A")
    z_lanes = [0, even(H / 2.0) - 4, even(H) - 8][:n_lanes] if n_lanes == 3 else [even(H * (k + 0.5) / n_lanes) - 4 for k in range(n_lanes)]
    c = b.room(W - bw, 0, bw, H, "boss", base + " B")
    lane_ids = []
    for k, z in enumerate(z_lanes):
        r = b.room(bw, z, W - 2 * bw, 8, "track", ["TOP LANE", "MID LANE", "BOTTOM LANE"][k] if n_lanes == 3 else "LANE %d" % (k + 1))
        b.link(a, r, "opening")
        b.link(r, c, "opening")
        lane_ids.append(r)
        for t in range(towers):
            b.d["points"].append({"kind": "landmark", "label": "TOWER", "at": [bw + 1 + even((W - 2 * bw) * (t + 1) / (2 * towers + 2)), z + 3]})
            b.d["points"].append({"kind": "landmark", "label": "TOWER", "at": [W - bw - 1 - even((W - 2 * bw) * (t + 1) / (2 * towers + 2)), z + 5]})
        b.zone(r, "minion", 6)
    if jungle:
        for k in range(len(z_lanes) - 1):
            z0, z1 = z_lanes[k] + 8, z_lanes[k + 1]
            half = (W - 2 * bw) // 2
            j1 = b.room(bw, z0, even(half), z1 - z0, "area", "JUNGLE")
            j2 = b.room(bw + even(half), z0, W - 2 * bw - even(half), z1 - z0, "area", "JUNGLE")
            b.link(j1, lane_ids[k], "opening")
            b.link(j1, lane_ids[k + 1], "opening")
            b.link(j2, lane_ids[k], "opening")
            b.link(j1, j2, "opening")
            b.zone(j1, "camp", 3)
            b.zone(j2, "camp", 3)
            b.pt("boss", j2, "BIG CAMP")
    b.pt("start", a)
    b.pt("shop", a)
    b.pt("goal", c, "CORE")
    b.d["route"] = [a, lane_ids[len(lane_ids) // 2], c]
    return a, c


def path_td(b, W, H, turns=4, plots=6):
    """Tower defence: one path snaking from ENTRY to the EXIT, build plots beside it."""
    seg = []
    rows = turns + 1
    rh = even(H / rows)
    prev = None
    ids = []
    for k in range(rows):
        z = k * rh
        r = b.room(0 if k % 2 == 0 else 8, z, W - 8, 6, "track", "PATH" if k == 0 else "")
        if prev:
            pr = b.R(prev)["rect"]
            cx = (W - 8 - 6) if k % 2 == 1 else 8
            if k % 2 == 1:
                cx = W - 8 - 6 + 0
            down = b.room(cx if k % 2 == 1 else 8, pr[1] + 6, 6, rh - 6, "track", "")
            b.link(prev, down, "opening", oneway=True)
            b.link(down, r, "opening", oneway=True)
            ids.append(down)
        ids.append(r)
        prev = r
    for k in range(rows - 1):
        z = k * rh + 6
        r = b.room(14, z, W - 28, rh - 6, "area", "BUILD PLOTS")
        b.link(ids[min(len(ids) - 1, 2 * k)], r, "opening")
        for _ in range(max(1, plots // rows)):
            b.pt("landmark", r, "PLOT")
    b.pt("start", ids[0], "ENTRY (enemies)")
    b.pt("goal", ids[-1], "EXIT (lives lost)")
    b.zone(ids[0], "wave", 10)
    b.d["route"] = ids
    return ids


def maze(b, cols, rows, cell=6, dots=True):
    ids = grid_world(b, cols, rows, (cell, cell), kinds="corridor", labels=lambda i, j: "", extra=0.25)
    b.pt("start", ids[0, rows - 1])
    b.pt("goal", ids[cols - 1, 0], "EXIT")
    for k in range(4):
        b.pt("pickup", ids[[(0, 0), (cols - 1, rows - 1), (cols // 2, rows // 2), (0, rows // 2)][k]], "POWER")
    for k in range(3):
        b.d["zones"].append({"room": ids[cols // 2, k], "enemies": [{"kind": "chaser", "count": 1}]})
    b.d["route"] = bfs_route(b, ids[0, rows - 1], ids[cols - 1, 0])
    return ids


def dungeon(b, cols, rows, cell=(14, 12), keep=0.75, floor="f0", boss=True, shop=True, enemy="melee"):
    ids = {}
    gap = 4
    for j in range(rows):
        for i in range(cols):
            if (i, j) != (0, 0) and b.rnd.random() > keep:
                continue
            w = even(cell[0] * b.rnd.uniform(0.7, 1.0))
            d = even(cell[1] * b.rnd.uniform(0.7, 1.0))
            ids[i, j] = b.room(i * (cell[0] + gap), j * (cell[1] + gap), max(8, w), max(8, d), "room", "", floor)
    # corridors between grid neighbours: spanning tree from the start
    seen, todo = {(0, 0)}, [(0, 0)]
    while todo:
        c = todo.pop(b.rnd.randrange(len(todo)))
        for dx, dz in ((1, 0), (0, 1), (-1, 0), (0, -1)):
            n = (c[0] + dx, c[1] + dz)
            if n in ids and n not in seen:
                seen.add(n)
                todo.append(n)
                ra, rb = b.R(ids[c])["rect"], b.R(ids[n])["rect"]
                if dx:
                    a, bb = (ra, rb) if dx > 0 else (rb, ra)
                    z0 = max(a[1], bb[1])
                    z1 = min(a[1] + a[3], bb[1] + bb[3])
                    cor = b.room(a[0] + a[2], z0 + even((z1 - z0) / 2.0) - 2, bb[0] - a[0] - a[2], 4, "corridor", "", floor)
                else:
                    a, bb = (ra, rb) if dz > 0 else (rb, ra)
                    x0 = max(a[0], bb[0])
                    x1 = min(a[0] + a[2], bb[0] + bb[2])
                    cor = b.room(x0 + even((x1 - x0) / 2.0) - 2, a[1] + a[3], 4, bb[1] - a[1] - a[3], "corridor", "", floor)
                b.link(ids[c], cor)
                b.link(cor, ids[n])
    for k in [k for k in ids if k not in seen]:
        b.d["rooms"] = [r for r in b.d["rooms"] if r["id"] != ids[k]]
        del ids[k]
    start = ids[0, 0]
    far = max(ids, key=lambda c: c[0] + c[1])
    b.R(start)["label"] = "START"
    b.R(ids[far])["kind"] = "boss" if boss else "room"
    b.R(ids[far])["label"] = "BOSS ROOM" if boss else "STAIRS"
    b.pt("start", start)
    others = [k for k in ids if k not in ((0, 0), far)]
    b.rnd.shuffle(others)
    if shop and others:
        b.R(ids[others[0]])["kind"] = "shop"
        b.R(ids[others[0]])["label"] = "SHOP"
        b.pt("shop", ids[others[0]])
    if len(others) > 1:
        b.R(ids[others[1]])["label"] = "TREASURE"
        b.pt("pickup", ids[others[1]], "CHEST")
    for k in others[2:]:
        b.zone(ids[k], enemy, 2 + b.rnd.randrange(4))
    if boss:
        b.pt("boss", ids[far])
    b.pt("goal", ids[far], "STAIRS DOWN")
    b.d["route"] = bfs_route(b, start, ids[far])
    return ids


def nodes(b, layers, width=3, node=(10, 8), labels=("FIGHT", "FIGHT", "EVENT", "ELITE", "REST", "SHOP", "CHEST"),
          last="BOSS", first="START", warp=True):
    grid = []
    for L in range(layers):
        n = 1 if L in (0, layers - 1) else b.rnd.randint(max(2, width - 1), width + 1)
        row = []
        for k in range(n):
            x = even((k + 0.5) * (width + 1) * (node[0] + 8) / n - node[0] / 2)
            lab = first if L == 0 else last if L == layers - 1 else labels[b.rnd.randrange(len(labels))]
            kind = {"FIGHT": "arena", "ELITE": "arena", "REST": "safe", "SHOP": "shop", "BOSS": "boss", "CHEST": "room",
                    "EVENT": "room"}.get(lab, "room")
            r = b.room(x, (layers - 1 - L) * (node[1] + 8), node[0], node[1], kind, lab)
            row.append(r)
        grid.append(row)
    for L in range(layers - 1):
        a, c = grid[L], grid[L + 1]
        for k, r in enumerate(a):
            targets = {min(len(c) - 1, int(k * len(c) / len(a))), min(len(c) - 1, int((k + 1) * len(c) / len(a)))}
            for t in targets:
                b.link(r, c[t], "warp", oneway=True)
        for t in range(len(c)):
            if not any(ln["to"] == c[t] for ln in b.d["links"]):
                b.link(a[-1], c[t], "warp", oneway=True)
    b.pt("start", grid[0][0])
    b.pt("goal", grid[-1][0])
    route = [grid[0][0]]
    for L in range(1, layers):
        nxt = [ln["to"] for ln in b.d["links"] if ln["from"] == route[-1]]
        route.append(nxt[0])
    b.d["route"] = route
    for L in grid:
        for r in L:
            if b.R(r)["kind"] == "arena":
                b.zone(r, "enemy", 2)
    return grid


def city(b, cols, rows, block=(40, 40), street=12, buildings=True, label_blocks=True):
    """Street grid: horizontal streets full width, vertical street pieces between, blocks in the gaps."""
    W = cols * (block[0] + street) + street
    hs, vs, blocks = [], {}, {}
    for j in range(rows + 1):
        hs.append(b.room(0, j * (block[1] + street), W, street, "track", "STREET" if j == 0 else ""))
    for j in range(rows):
        for i in range(cols + 1):
            v = b.room(i * (block[0] + street), j * (block[1] + street) + street, street, block[1], "track", "")
            vs[i, j] = v
            b.link(hs[j], v, "opening")
            b.link(v, hs[j + 1], "opening")
            if i < cols:
                bl = b.room(i * (block[0] + street) + street, j * (block[1] + street) + street, block[0], block[1],
                            "building", "BLOCK" if label_blocks and (i + j) % 3 == 0 else "")
                blocks[i, j] = bl
                b.link(bl, v, "door")
    return hs, vs, blocks


# ---------- one maker per archetype: make(builder, params) ----------

def m_room_chain(b, p):
    linear(b, p.get("n", 8), p.get("size", (12, 10)), arenas=p.get("arenas", ()), boss=p.get("boss", False),
           keys=p.get("keys", 2), checkpoints=p.get("cp", 1), enemy=p.get("enemy", "stalker"), side=p.get("side", 2),
           label=p.get("label", "ROOM"))
    b.d["mechanics"] = ["keys-and-doors", "checkpoints"]


def m_linear_level(b, p):
    linear(b, p.get("n", 7), p.get("size", (16, 14)), arenas=p.get("arenas", (2, 5)), boss=p.get("boss", True),
           keys=p.get("keys", 0), checkpoints=p.get("cp", 2), enemy=p.get("enemy", "soldier"), side=p.get("side", 1),
           label=p.get("label", "AREA"))
    b.d["mechanics"] = ["checkpoints", "enemy-waves"]


def m_side_scroll_stage(b, p):
    ids = linear(b, p.get("n", 8), p.get("size", (24, 12)), arenas=p.get("arenas", ()), boss=p.get("boss", True), keys=0,
                 checkpoints=p.get("cp", 1), enemy=p.get("enemy", "walker"), gap=0, maxw=p.get("maxw", 150),
                 label=p.get("label", "SCREEN"), vary=0.1)
    for rid in ids[1:-1:2]:
        b.pt("hazard", rid, p.get("hazard", "PIT"))
    for rid in ids[1::3]:
        b.pt("pickup", rid)
    b.d["notes"].append("side view: x runs along the stage, each box is one screen; the strip wraps to the next row")
    b.d["mechanics"] = ["jumping", "checkpoints"]


def m_course(b, p):
    ids = linear(b, p.get("n", 8), p.get("size", (40, 20)), boss=False, keys=0, checkpoints=p.get("cp", 2), enemy=None,
                 gap=0, maxw=p.get("maxw", 200), kind="track", label=p.get("label", "SECTION"), vary=0.25)
    for k, rid in enumerate(ids[1:]):
        b.pt("hazard", rid, p.get("hazard", "OBSTACLE"))
        if k % 2 == 0:
            b.pt("pickup", rid, p.get("pickup", "BONUS"))
    b.R(ids[-1])["label"] = "FINISH"
    b.d["speed"] = p.get("speed", 10)
    b.d["mechanics"] = ["reach-goal", "time-limit"]


def m_lane_runner(b, p):
    ids = linear(b, p.get("n", 10), (24, 10), boss=False, keys=0, checkpoints=0, enemy=None, gap=0, maxw=p.get("maxw", 150),
                 kind="track", label="", vary=0.0)
    for rid in ids[1:]:
        for _ in range(p.get("per", 2)):
            b.pt("hazard", rid, p.get("hazard", "OBSTACLE"))
        b.pt("pickup", rid, p.get("pickup", "COIN"))
    b.R(ids[-1])["label"] = "(repeats forever)" if p.get("endless", True) else "END"
    b.d["speed"] = p.get("speed", 8)
    b.d["notes"].append(p.get("lnote", "one straight strip in lanes, built from chunks; speed rises over time"))
    b.d["mechanics"] = ["auto-run", "score"]


def m_single_screen(b, p):
    w, d = p.get("size", (20, 16))
    if p.get("bands") or p.get("cols"):  # the screen split in rows (top first) or columns (left first)
        parts, ids, at = p.get("bands") or p.get("cols"), [], 0
        for lab, kind, size, extra in parts:
            if p.get("bands"):
                ids.append(b.room(0, at, w, size, kind, lab))
            else:
                ids.append(b.room(at, 0, size, d, kind, lab))
            at += size
            for e in extra:
                b.pt(e[0], ids[-1], e[1] if len(e) > 1 else None)
        for x, y in zip(ids, ids[1:]):
            b.link(x, y, "opening")
        first, last = (ids[-1], ids[0]) if p.get("bands") else (ids[0], ids[-1])
        b.pt("start", first, p.get("start"))
        b.pt("goal", last, p.get("goal", "GOAL"))
        if p.get("count"):
            b.zone(ids[len(ids) // 2], p.get("enemy", "enemy"), p["count"])
        b.d["route"] = ids[::-1] if p.get("bands") else ids
        b.d["mechanics"] = ["single-screen", "score"]
        return
    a = arena(b, w, d, kind=p.get("kind", "room"), label=p.get("label", "PLAYFIELD"), spawns=p.get("spawns", 0),
              pickups=p.get("pickups", 3), hazards=p.get("hazards", 1), enemy=p.get("enemy", "enemy"), count=p.get("count", 0))
    b.pt("goal", a, p.get("goal", "GOAL"))
    b.d["route"] = [a]
    b.d["mechanics"] = ["single-screen", "score"]


def m_closed_arena(b, p):
    w, d = p.get("size", (40, 30))
    a = arena(b, w, d, label=p.get("label", "ARENA"), spawns=p.get("spawns", 4), pickups=p.get("pickups", 4),
              hazards=p.get("hazards", 2), enemy=p.get("enemy", "swarm"), count=p.get("count", 20), cover=p.get("cover", 3))
    b.pt("goal", a, p.get("goal", "SURVIVE / WIN"))
    b.d["route"] = [a]
    b.d["mechanics"] = ["arena", "enemy-waves"]


def m_sports_field(b, p):
    w, d = p.get("size", (60, 40))
    e = p.get("end", 6)
    l = b.room(0, 0, e, d, "safe", "")
    f = b.room(e, 0, w, d, "area", p.get("label", "PITCH"))
    r = b.room(e + w, 0, e, d, "boss", "")
    b.link(l, f, "opening")
    b.link(f, r, "opening")
    b.d["points"] += [{"kind": "start", "at": [e + w // 2 - 3, d // 2 + 1], "label": p.get("start", "KICK-OFF")},
                      {"kind": "goal", "at": [e + w + e // 2 + 1, d // 2 + 1], "label": p.get("goal", "THEIR GOAL")},
                      {"kind": "landmark", "at": [e // 2 + 1, d // 2 + 1], "label": p.get("own", "OUR GOAL")}]
    b.zone(f, p.get("enemy", "opponent"), p.get("count", 5))
    b.d["route"] = [f, r]
    b.d["mechanics"] = ["score", "time-limit"]


def m_race_loop(b, p):
    W, H, T = p.get("size", (160, 100, 16))
    track_loop(b, W, H, T)
    b.d["mechanics"] = ["racing-laps", "race-ai", "boost"]


def m_lanes_map(b, p):
    if p.get("td"):
        path_td(b, *p.get("size", (60, 60)), turns=p.get("turns", 4))
        b.d["mechanics"] = ["enemy-waves", "building"]
        return
    lanes(b, *p.get("size", (160, 96)), n_lanes=p.get("lanes", 3), jungle=p.get("jungle", True))
    b.d["mechanics"] = ["enemy-waves", "shops"]


def m_team_objective_map(b, p):
    W, H = p.get("size", (120, 84))
    cw, ch = even((W - 32) / 3), even(H / 3)
    a = b.room(0, ch, 16, ch, "safe", "SPAWN A")
    mids = grid_world(b, 3, 3, (cw, ch), kinds="area",
                      labels=lambda i, j: {(1, 1): "MIDDLE", (1, 0): "OBJECTIVE 1", (1, 2): "OBJECTIVE 2"}.get((i, j), ""), extra=0.6)
    for rid in mids.values():
        b.R(rid)["rect"][0] += 16
    for ln in b.d["links"]:
        ln["at"][0] += 16
    c = b.room(16 + 3 * cw, ch, 16, ch, "boss", "SPAWN B")
    b.link(a, mids[0, 1], "opening")
    b.link(mids[2, 1], c, "opening")
    b.pt("start", a)
    b.pt("goal", mids[1, 0], "OBJECTIVE")
    b.pt("checkpoint", mids[1, 2], "OBJECTIVE 2")
    b.zone(mids[1, 1], "bot team", 5)
    b.d["route"] = bfs_route(b, a, mids[1, 0])
    b.d["mechanics"] = ["factions", "score"]


def m_open_world(b, p):
    c, r = p.get("grid", (4, 3))
    open_world(b, c, r, p.get("cell", (60, 60)), landmarks=p.get("landmarks", 4), camps=p.get("camps", 3),
               towns=p.get("towns", 1), enemy=p.get("enemy", "wild"), biome=p.get("biome"), cps=p.get("cp", 2),
               dungeons=p.get("dungeons", 1 if p.get("enemy", "wild") else 0))
    b.d["mechanics"] = ["open-world", "biomes"]


def m_battle_royale(b, p):
    open_world(b, 4, 4, p.get("cell", (100, 100)), landmarks=6, camps=4, towns=3, enemy="bot squad",
               biome=["TOWN", "FIELDS", "HILLS", "FOREST", "DOCKS", "FACTORY", "LAKE", "RIDGE"])
    b.d["notes"].append("the safe circle shrinks in steps towards a random spot; last squad standing wins")
    b.d["mechanics"] = ["open-world", "loot-containers"]


def m_islands(b, p):
    n = min(8, p.get("n", 6))
    S = p.get("sea", 160)
    sea = b.room(0, 0, S, S, "water", "SEA")
    b.pt("start", sea, "BOAT")
    isl = []
    sides = [("w", 0.15), ("e", 0.2), ("n", 0.2), ("s", 0.15), ("w", 0.6), ("e", 0.65), ("n", 0.65), ("s", 0.6)]
    for k in range(n):
        side, t = sides[k % 8]
        w, d = even(b.rnd.uniform(S * 0.18, S * 0.3)), even(b.rnd.uniform(S * 0.18, S * 0.3))
        x, z = {"w": (-w, even(S * t)), "e": (S, even(S * t)), "n": (even(S * t), -d), "s": (even(S * t), S)}[side]
        r = b.room(x, z, w, d, "area", "ISLAND %d" % (k + 1) if k else "HOME ISLAND")
        b.link(sea, r, "opening")
        isl.append(r)
        if k:
            b.zone(r, p.get("enemy", "wild"), 2 + k % 3)
    b.pt("npc", isl[0], "DOCK")
    b.pt("goal", isl[-1], p.get("goal", "TREASURE"))
    b.d["route"] = [isl[0], sea, isl[-1]]
    b.d["mechanics"] = ["boats", "open-world"]


def m_city_grid(b, p):
    c, r = p.get("grid", (4, 3))
    hs, vs, blocks = city(b, c, r, p.get("block", (40, 40)), p.get("street", 12))
    keys = list(blocks)
    b.pt("start", hs[0])
    for k in range(p.get("landmarks", 3)):
        b.pt("landmark", blocks[keys[(k * 5) % len(keys)]], "LANDMARK %d" % (k + 1))
    b.pt("shop", blocks[keys[1]])
    b.pt("goal", blocks[keys[-1]], "MISSION")
    b.zone(hs[len(hs) // 2], p.get("enemy", "traffic"), 6)
    b.d["route"] = bfs_route(b, hs[0], blocks[keys[-1]])
    b.d["speed"] = p.get("speed", 15)
    b.d["mechanics"] = ["driving", "missions", "traffic"]


def m_hub_and_spokes(b, p):
    """The minimum playable area of a hub game: the hub, its doors to every spoke (the later ones closed for now), and
    the first spoke drawn whole: an open level of areas with tasks, a central landmark and its boss."""
    n = p.get("n", 5)
    if p.get("ring"):  # a ship or station: a central room in a 3 x 3 or wider grid of rooms, vents as warps
        c, r = p.get("grid", (5, 3))
        ids = grid_world(b, c, r, p.get("cell", (16, 14)), kinds="room", labels=lambda i, j: "", extra=0.4, link_kind="door")
        mid = ids[c // 2, r // 2]
        b.R(mid)["kind"], b.R(mid)["label"] = "hub", p.get("hub", "CENTRAL ROOM")
        b.pt("start", mid)
        b.pt("landmark", mid, p.get("button", "ALARM BUTTON"))
        names = p.get("names", ["ENGINES", "STORAGE", "LAB", "OFFICE", "SENSORS", "SHIELDS", "POWER", "CARGO", "MEDBAY", "BRIDGE", "AIR", "COMMS", "REACTOR", "WEAPONS"])
        k = 0
        for key, rid in ids.items():
            if rid != mid:
                b.R(rid)["label"] = names[k % len(names)]
                b.pt("pickup", rid, p.get("task", "CHORE"))
                k += 1
        corners = [ids[0, 0], ids[c - 1, 0], ids[0, r - 1], ids[c - 1, r - 1]]
        b.link(corners[0], corners[3], "warp")
        b.link(corners[1], corners[2], "warp")
        far = corners[3]
        b.pt("goal", far, p.get("goal", "LAST CHORE"))
        b.zone(ids[c - 1, r // 2], p.get("enemy", "impostor bot"), 1)
        b.d["route"] = bfs_route(b, mid, far)
        b.d["notes"].append("purple dashed lines are vents (warps) only the impostor uses")
        b.d["mechanics"] = ["room-graph"]
        return
    order = ["n", "s", "w"]
    per_side = {sd: len([k for k in range(n - 1) if order[k % 3] == sd]) for sd in order}
    HS = max(p.get("hub_size", 32), 12 * (max(per_side.values()) + 1))
    hub = b.room(0, 0, HS, HS, "hub", p.get("hub", "HUB"))
    b.pt("start", hub)
    b.pt("checkpoint", hub)
    wc, wr = p.get("world", (3, 2))
    cell = p.get("cell", (40, 36))
    WH = wr * cell[1]
    oz = even(HS / 2.0) - even(WH / 2.0)
    cor = b.room(HS, even(HS / 2.0) - 2, 8, 4, "corridor", "")
    ids = {}
    for j in range(wr):
        for i in range(wc):
            ids[i, j] = b.room(HS + 8 + i * cell[0], oz + j * cell[1], cell[0], cell[1], "area", "")
    for j in range(wr):
        for i in range(wc):
            if i + 1 < wc:
                b.link(ids[i, j], ids[i + 1, j], "opening")
            if j + 1 < wr and (i == 0 or b.rnd.random() < 0.5):
                b.link(ids[i, j], ids[i, j + 1], "opening")
    entry = min(ids, key=lambda k: (k[0], abs(ids_mid(b, ids[k]) - (HS / 2.0))))
    b.link(hub, cor, "door")
    b.link(cor, ids[entry], "door")
    label = p.get("label", "WORLD")
    b.R(ids[entry])["label"] = "%s 1 ENTRY" % label
    far = (wc - 1, wr - 1 if entry[1] == 0 else 0)
    b.R(ids[far])["kind"], b.R(ids[far])["label"] = "boss", "%s 1 BOSS" % label
    mid = (wc // 2, 0 if far[1] else wr - 1)
    if mid not in (entry, far):
        b.R(ids[mid])["label"] = "%s 1 CENTRE" % label
        b.pt("landmark", ids[mid], "CENTRAL LANDMARK")
    for k, rid in enumerate(ids.values()):
        b.pt("pickup", rid, p.get("task", "TASK"))
        if p.get("enemy", "melee") and rid != ids[entry]:
            b.zone(rid, p.get("enemy", "melee"), 2 + k % 3)
    b.pt("boss", ids[far])
    b.pt("goal", ids[far], p.get("goal", "WORLD 1 PRIZE"))
    # the other spokes: doors round the hub, each to a closed entrance that opens as the count rises
    seen = {sd: 0 for sd in order}
    for k in range(n - 1):
        side = order[k % 3]
        seen[side] += 1
        t = seen[side] / float(per_side[side] + 1)
        at = even(HS * t)
        if side == "n":
            c2 = b.room(at - 2, -6, 4, 6, "corridor", "")
            alc = b.room(at - 5, -16, 10, 10, "room", "%s %d" % (label, k + 2))
        elif side == "s":
            c2 = b.room(at - 2, HS, 4, 6, "corridor", "")
            alc = b.room(at - 5, HS + 6, 10, 10, "room", "%s %d" % (label, k + 2))
        else:
            c2 = b.room(-6, at - 2, 6, 4, "corridor", "")
            alc = b.room(-16, at - 5, 10, 10, "room", "%s %d" % (label, k + 2))
        b.link(hub, c2, "door")
        b.link(c2, alc, "door")
        b.pt("landmark", alc, "OPENS AT %d" % ((k + 1) * p.get("per", 10)))
    b.d["route"] = [hub] + bfs_route(b, ids[entry], ids[far])
    b.d["notes"].append("%d spokes in all; only the first is drawn whole, the others open as the count rises" % n)
    b.d["mechanics"] = ["hub-world", "collectibles"]


def ids_mid(b, rid):
    r = b.R(rid)["rect"]
    return r[1] + r[3] / 2.0


def m_interconnected_gated(b, p):
    """A web of areas round a hub: several ways open from the hub at once (the wrong ones deadly early), one-way
    shortcuts back towards the hub, rest points, one ability or key gate before the far half, a boss at the far end."""
    c, r = p.get("grid", (4, 3))
    cw, ch = p.get("cell", (36, 30))
    n0 = len(b.d["links"])
    ids = grid_world(b, c, r, (cw, ch), kinds="room", labels=lambda i, j: "", extra=0.35)
    hub_c = (c // 2, 0)
    hub = ids[hub_c]
    b.R(hub)["kind"], b.R(hub)["label"] = "hub", p.get("hub", "HUB (rest point)")
    b.pt("checkpoint", hub, "REST POINT")
    if p.get("tutorial", True):  # a closed first area above the hub, left one way
        hx = b.R(hub)["rect"]
        tut = b.room(hx[0] + 4, -20, cw - 8, 20, "safe", p.get("tut", "FIRST AREA (closed)"))
        b.link(tut, hub, "one_way")
        b.pt("start", tut)
        b.zone(tut, p.get("enemy", "melee"), 2)
        b.pt("boss", tut, "FIRST BOSS")
        start = tut
    else:
        start = hub
        b.pt("start", hub)
    far = ids[c - 1, r - 1] if hub_c[0] < c - 1 else ids[0, r - 1]
    b.R(far)["kind"], b.R(far)["label"] = "boss", "BOSS AREA"
    b.pt("boss", far)
    b.pt("goal", far)
    route = bfs_route(b, start, far)
    dist = {rid: k for k, rid in enumerate(bfs_route(b, hub, far))}
    # every area's distance from the hub, to point shortcuts back towards it
    depth, todo = {hub: 0}, [hub]
    while todo:
        x = todo.pop(0)
        for ln in b.d["links"]:
            if ln.get("kind") == "one_way":
                continue
            for a2, b2 in ((ln["from"], ln["to"]), (ln["to"], ln["from"])):
                if a2 == x and b2 not in depth:
                    depth[b2] = depth[x] + 1
                    todo.append(b2)
    route_set = set(route)
    shortcuts = 0
    for ln in b.d["links"][n0:]:  # extra links off the route become one-way shortcuts towards the hub
        a2, b2 = ln["from"], ln["to"]
        if not ln.pop("extra", None) or (a2 in route_set and b2 in route_set):
            continue
        if shortcuts < p.get("shortcuts", 3) and depth.get(a2, 0) != depth.get(b2, 0):
            if depth.get(a2, 0) < depth.get(b2, 0):
                ln["from"], ln["to"] = b2, a2
            ln["kind"], ln["oneway"] = "door", True
            shortcuts += 1
    # the gate: the way into the far half needs the move (or key) found just before it
    if len(route) >= 5:
        k = len(route) // 2 + 1
        gate_from, gate_to = route[k - 1], route[k]
        for ln in b.d["links"]:
            if {ln["from"], ln["to"]} == {gate_from, gate_to}:
                if p.get("gate") == "key":
                    ln["key"] = "A"
                else:
                    ln["needs"] = p.get("move", "move")
        if p.get("gate") == "key":
            b.pt("key", route[k - 1], key="A")
        else:
            b.pt("upgrade", route[k - 1], p.get("move_label", "NEW MOVE"), gives=p.get("move", "move"))
    for k, rid in enumerate(route[1:-1]):
        if rid == hub:
            continue
        b.R(rid)["label"] = b.R(rid)["label"] or "AREA %d" % (k + 1)
        if p.get("enemy", "melee"):
            b.zone(rid, p.get("enemy", "melee"), 2 + k % 3)
        if k % 3 == 2:
            b.pt("checkpoint", rid, "REST POINT")
    for rid in ids.values():  # areas off the main route: open from the start, but deadly early
        if rid not in route_set and b.R(rid)["kind"] == "room":
            b.R(rid)["label"] = p.get("side", "SIDE AREA (hard)")
            if p.get("enemy", "melee"):
                b.zone(rid, p.get("elite", "elite"), 2)
    for ln in b.d["links"]:
        ln.pop("extra", None)
    b.d["route"] = route
    b.d["notes"].append("one-way doors are shortcuts opened from the far side, back towards the hub")
    b.d["mechanics"] = ["interconnected-map", "checkpoints"]


def m_one_building(b, p):
    """Floors stacked on the same footprint; each floor a grid of rooms; stairs join a room to the one above it."""
    floors = p.get("floors", 2)
    per = p.get("n", 6)
    cols = max(2, (per + 1) // 2)
    cell = p.get("size", (12, 10))
    b.d["floors"] = [{"id": "f%d" % k, "y": 4 * k, "label": ["ground", "upper", "top", "attic"][k] if k < 4 else "floor %d" % k} for k in range(floors)]
    names = ["HALL", "KITCHEN", "STUDY", "STORE", "BEDROOM", "BATH", "LIBRARY", "OFFICE", "WARD", "LAB", "GALLERY", "CELLAR"]
    grids, route = [], []
    for k, f in enumerate(b.d["floors"]):
        ids = grid_world(b, cols, 2, cell, kinds="room", labels=lambda i, j, k=k: names[(i + j * cols + k * 4) % len(names)],
                         floor=f["id"], extra=0.3, link_kind="door")
        grids.append(ids)
        a, z = ((0, 0), (cols - 1, 1)) if k % 2 == 0 else ((cols - 1, 1), (0, 0))
        route += bfs_route(b, ids[a], ids[z])
        if k:
            st = b.link(grids[k - 1][a], ids[a], "stairs")
            if k <= 4:
                st["key"] = "ABCD"[k - 1]
                b.pt("key", grids[k - 1][(cols // 2, 1 - a[1])], key="ABCD"[k - 1])
    first = grids[0][0, 0]
    b.R(first)["label"] = "START HALL"
    b.pt("start", first)
    b.pt("checkpoint", first, "SAVE ROOM")
    b.pt("goal", route[-1], p.get("goal", "WAY OUT"))
    for ids in grids:
        b.zone(ids[cols // 2, 0], p.get("enemy", "stalker"), p.get("count", 1))
        b.pt("pickup", ids[cols - 1, 0], p.get("pickup", "NOTE"))
    b.d["route"] = route
    b.d["mechanics"] = ["keys-and-doors", "interiors"]


def m_dungeon_floors(b, p):
    c, r = p.get("grid", (4, 3))
    dungeon(b, c, r, p.get("cell", (14, 12)), keep=p.get("keep", 0.8), boss=p.get("boss", True), shop=p.get("shop", True),
            enemy=p.get("enemy", "melee"))
    b.d["notes"].append("one floor shown; rooms are made again every run from this kind of grid")
    b.d["mechanics"] = ["permadeath", "loot-drops"]


def m_maze(b, p):
    c, r = p.get("grid", (8, 7))
    maze(b, c, r, p.get("cell", 6))
    b.d["mechanics"] = ["single-screen", "score"]


def m_node_map(b, p):
    nodes(b, p.get("layers", 8), p.get("width", 3), labels=p.get("labels", ("FIGHT", "FIGHT", "EVENT", "ELITE", "REST", "SHOP", "CHEST")),
          last=p.get("last", "BOSS"))
    b.d["notes"].append("each box is a stop; the player picks one of the joined stops above")
    b.d["mechanics"] = ["overworld-map"]


def m_star_systems(b, p):
    nodes(b, p.get("layers", 5), p.get("width", 3), node=(20, 16), labels=("SYSTEM", "STATION", "BELT", "OUTPOST", "SYSTEM"),
          last="FAR SYSTEM", first="HOME SYSTEM")
    b.d["notes"].append("each box is a star system; joined boxes are jump lanes or gates")
    b.d["mechanics"] = ["spaceflight", "trading"]


def m_strategy_map(b, p):
    c, r = p.get("grid", (6, 5))
    terr = ["area", "area", "water", "area", "pit"]
    ids = grid_world(b, c, r, p.get("cell", (16, 16)), kinds=lambda i, j: terr[(i * 7 + j * 3) % 5],
                     labels=lambda i, j: {(0, 0): "BASE A", (c - 1, r - 1): "BASE B"}.get((i, j), ""), extra=0.7)
    b.R(ids[0, 0])["kind"] = "safe"
    b.R(ids[c - 1, r - 1])["kind"] = "boss"
    b.pt("start", ids[0, 0], "HQ")
    b.pt("goal", ids[c - 1, r - 1], "ENEMY HQ")
    for k in range(p.get("resources", 6)):
        b.pt("pickup", ids[(k * 3 + 1) % c, (k * 2 + 1) % r], "RESOURCE")
    b.zone(ids[c - 1, r - 1], "ai army", p.get("count", 8))
    b.d["route"] = bfs_route(b, ids[0, 0], ids[c - 1, r - 1])
    b.d["notes"].append("one cell = a group of map tiles; blue is water, dark is mountain")
    b.d["mechanics"] = ["factions", "economy"]


def m_build_plot(b, p):
    w, d = p.get("size", (60, 40))
    road = b.room(0, d, w, 8, "track", p.get("edge", "ROAD / ENTRY"))
    plot = b.room(0, 0, w, d, "area", p.get("label", "PLOT"))
    b.link(road, plot, "opening")
    b.pt("start", road)
    for k in range(p.get("resources", 5)):
        b.pt("pickup", plot, p.get("res", "RESOURCE"))
    for k in range(p.get("buildings", 3)):
        b.pt("landmark", plot, "BUILD SPOT")
    b.pt("goal", plot, p.get("goal", "FIRST GOAL"))
    b.d["route"] = [road, plot]
    b.d["mechanics"] = ["building", "economy"]


def m_mission_field(b, p):
    open_world(b, 3, 3, p.get("cell", (200, 200)), landmarks=3, camps=4, towns=0, enemy=p.get("enemy", "fighter"),
               biome=["COAST", "SEA", "CANYON", "BASE", "CITY", "FLEET", "HILLS", "PLAIN", "MOUNTAIN"])
    b.d["speed"] = p.get("speed", 80)
    b.d["mechanics"] = ["flight-only", "missions"]


def m_overworld_dungeons(b, p):
    open_world(b, 3, 2, p.get("cell", (50, 50)), landmarks=2, camps=2, towns=1, enemy="random encounter",
               biome=["FIELD", "PLAIN", "FOREST", "HILLS", "RIVER", "CAVE COUNTRY"])
    far = b.d["route"][-1]
    fr = b.R(far)["rect"]
    x0 = fr[0] + fr[2]
    prev, ids = far, []
    n = p.get("dungeon", 4)
    for k in range(n):
        c = b.room(x0 + k * 16, fr[1] + 8, 4, 4, "corridor", "")
        r = b.room(x0 + k * 16 + 4, fr[1] + 4, 12, 12, "boss" if k == n - 1 else "room", "DUNGEON %d" % (k + 1) if k < n - 1 else "DUNGEON BOSS")
        b.link(prev, c)
        lk = b.link(c, r)
        if k == n - 1:
            lk["key"] = "A"
        prev = r
        ids.append(r)
        b.zone(r, "monster", 2)
    b.d["points"] = [x for x in b.d["points"] if x["kind"] != "goal"]
    b.pt("key", ids[max(0, n - 3)], key="A")
    b.pt("goal", ids[-1])
    b.pt("boss", ids[-1])
    b.d["route"] = b.d["route"] + ids
    b.d["mechanics"] = ["overworld-map", "random-events", "xp-levels"]


MAKERS = {k[2:]: v for k, v in dict(globals()).items() if k.startswith("m_")}


def build(stem, archetype, title, p, out):
    p = p or {}
    b = B(stem, archetype, title)
    MAKERS[archetype](b, p)
    for ln in b.d["links"]:
        ln.pop("extra", None)
    if p.get("notes"):
        b.d["notes"] = list(p["notes"]) + b.d["notes"]
    skin = p.get("skin", "stone")
    b.d["kit"] = {"skin": skin, "pieces": ["kit_floor_%s" % skin, "kit_wall_%s" % skin]}
    b.save(out)
    return out


if __name__ == "__main__":
    import subprocess
    sys.path.insert(0, HERE)
    from specs import ARCHETYPES, GAMES  # noqa: E402
    tool = os.path.join(os.path.dirname(os.path.dirname(HERE)), "tools", "level_layout.py")
    cmd, names = sys.argv[1], sys.argv[2:]
    todo = ARCHETYPES if cmd == "archetypes" else GAMES
    for name, (arch, title, p) in todo.items():
        if names and name not in names:
            continue
        out = os.path.join(HERE, "archetypes" if cmd == "archetypes" else "games", name + ".json")
        build(name if cmd == "games" else "archetype:" + name, arch, title, p, out)
        r = subprocess.run([sys.executable, tool, "check", out], capture_output=True, text=True)
        print(name, "PASS" if r.returncode == 0 else "FAIL\n  " + r.stdout.strip().replace("\n", "\n  "))
