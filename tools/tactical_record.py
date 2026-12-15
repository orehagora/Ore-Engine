"""Writes the round-based tactical ability shooter record (engine/game/tactical.h) into library/prompts.json "game".

Maps are OUR OWN layouts drawn as text on the 2 m grid (north, row 0, is the engine's -z), following the design rules
of a two- or three-site attack/defence map: spawns at opposite ends, a lane to each site plus a middle that links to
them, a narrow choke before every site entrance, a rotation alley behind the sites, cover on each pad, a couple of
height changes and an outline of angled walls and jogs. They copy no existing game's map.
    ' ' solid filler (the brick or ice mass round the playable space)   '#' wall (two crossed kit walls)
    '/' '\\' angled wall (one kit wall turned 45 degrees)    '.' floor    ',' site pad (floor tiles)
    'A' 'B' 'C' site centres    'a' attack spawn    'd' defence spawn    'k' choke (the bots smoke it before crossing)
    '=' deck 1 m up    'H' overlook 2 m up    '^' 'v' '<' '>' a ramp rising that way (onto a deck)
    'R' a rope's foot (hold the use key: up to the 'H' beside it, or down)    'D' a breakable door (shot or hit open
    for the round's rest, shut again each round)    any key of the map's "props": a model from the library
Rows may be ragged: they are padded with filler. Each map's "regions" names its zones (the map's area names); its
"rows" stay in the record so the checks (tactical_checks.cpp) can walk the routes. Everything the game reads stays
editable in the record afterwards. Usage: python tools/tactical_record.py [prompt] (default "valorant");
python tools/tactical_record.py --layout writes the Kiln Yard planning layout; --kiln-yard exports the reusable level.
A breadth-first walk checks the routes and the travel times before anything is written.
"""
import json, sys, os
from collections import deque

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
KIT = "res://assets/level/kit_%s_%s/kit_%s_%s.glb"
LV = "res://assets/level/%s/%s.glb"
PR = "res://assets/props/%s/%s.glb"
BRICK = "#8a4632"

MAPS = [
    {"name": "KILN YARD", "skin": "stone", "wall_c": {"body": BRICK}, "floor": "#7a6250", "pad": "stone", "filler": "#5a3a2e",
     "ledge": "#9a5a3e", "sky": "#d8a878", "ambient": "#e8d0b8", "sun": [-40, 60], "fog_range": [70, 150],
     "props": {"K": {"glb": PR % ("furnace_stone", "furnace_stone"), "scale": 1.4},  # a beehive kiln
               "b": {"glb": PR % ("crate_stack", "crate_stack"), "scale": 1.3, "c": {"crate": "#a4503a"}},  # a brick stack
               "m": {"glb": LV % ("cart", "cart"), "yaw": 90},  # a clay cart
               "x": {"glb": LV % ("crate", "crate"), "scale": 1.25},
               "h": {"glb": LV % ("pillar", "pillar"), "scale": 1.6, "c": {"stone": BRICK}},  # a chimney
               "o": {"glb": LV % ("barrel", "barrel")},
               "p": {"glb": PR % ("log_pile", "log_pile")}},  # kiln fuel
     "door": {"hp": 40, "c": "#6a4a2a"}, "high": 3.0, "cell": 4,
     "rows": [
         "",
         "               /########\\",
         "     /#########.dd.dd.d..#########\\",
         "    /..p........WWWWWWWWWW..K......\\",
         "   /...........##k....k##...........\\",
         "   ######kk#######......#######kk#####",
         "   #=v...,,,,,,###......###,,,,,,..HH#",
         "   #==...,,,K,,,##......##,,,,b,,..HH#",
         "   #=....,b,,,,,##......##,,,,,,,..RH#",
         "   #h...,,,A,,x,kk..h...kk,,B,,,,,..o#",
         "   #.....,,,,,,,##......##,m,,,,,x...#",
         "   \\...o.,,,,b,,##......##,,,,,,,,...#",
         "    ######kk########kk########kk#####",
         "     #......#  #...ux.....#  #.....#",
         "     #..b...#  ##........##  #.....#",
         "     #......#   ###.kk.###   #..m..#",
         "     #......#     #....#     #..u..#",
         "     #......#     #....#     #.....#",
         "     #..o...#     #....#     #.....#",
         "     #.....x#     #....#######.....#",
         "     #......\\    /.....D..........#",
         "     \\.......\\  /..o...#######.....#",
         "      \\wwwwwww\\/wwwwwww#    /wwwwwx/",
         "       \\..x......................./",
         "        \\........a.a.a.a.a......./",
         "         \\#####################/",
         "",
     ],
     "regions": [["KILN HOUSE", 16, 2, 25, 2], ["BACK ALLEY", 5, 3, 35, 4], ["A DECK", 5, 6, 6, 8], ["A SITE", 7, 6, 16, 11],
                 ["UPPER MID", 19, 5, 24, 11], ["B SITE", 27, 6, 33, 11], ["B OVERLOOK", 34, 6, 35, 8],
                 ["A MAIN", 7, 12, 14, 22], ["CHIMNEY SQUARE", 17, 12, 26, 14], ["MID TUNNEL", 17, 15, 23, 22],
                 ["KILN DOOR", 24, 20, 29, 20], ["B MAIN", 30, 12, 35, 22], ["CLAY YARD", 8, 23, 34, 24]]},
    {"name": "FROST PIER", "skin": "snow", "wall_c": {}, "floor": "#c8d4dc", "pad": "metal", "filler": "#7a8a9c",
     "ledge": "#a8b8c8", "sky": "#a8c0d8", "ambient": "#d8e4f0", "sun": [-30, 140], "fog_range": [64, 140], "cell": 4,
     "props": {"x": {"glb": LV % ("crate", "crate"), "scale": 1.25},
               "b": {"glb": PR % ("crate_stack", "crate_stack"), "scale": 1.3},
               "m": {"glb": PR % ("barrel_rack", "barrel_rack")},
               "o": {"glb": PR % ("oil_drum", "oil_drum"), "scale": 1.2}},
     "rows": [
         "",
         "                    /########\\",
         "      /#############.d.ddd.d..##############\\",
         "     /..o...........WWWWWWWWWWW....x........\\",
         "    /...........##k............k##...........\\",
         "    #####kk#######.####kk####.######kk########",
         "    #.....,,,,,,.#.#,,,,,,,,,#.#.,,,,,,.....#",
         "    #x....,,,A,,..k.,,,x,,,,,#.#.,,,C,,..o..#",
         "    #.....,,,,b,,.#.,,,,B,,,b,#.#.,,m,,,....#",
         "    #..m..,,,,,,,.#.,,x,,,,,,,#.#,,,,,,,....#",
         "    \\.....,,,,,,..#.,,,,,,,,,.#..,,,,,,,..../",
         "     ######kk#######.###kk###.####kk#######",
         "      #..u......#   #........#   #.......#",
         "      #..x......#   #..o..x..#   #...x...#",
         "      #.........#   #........#   #.......#",
         "      #.........#   #........#   #.......#",
         "      #......k.........kk.........k......#",
         "      #......#..........b..u.....#.......#",
         "      #..o...#   #............#   #..m...#",
         "      \\......\\   /............\\  /....../",
         "       \\......\\ /..............\\/....../",
         "        \\wwwwwwwwwwwwwwwwwwwwwwwxwwwww/",
         "         \\..x......a.a.a.a.a.........#",
         "          \\##########################/",
         "",
     ],
     "regions": [["PIER HOUSE", 21, 2, 30, 2], ["NET ALLEY", 5, 3, 44, 4], ["A SITE", 5, 6, 17, 10], ["B SITE", 19, 6, 29, 10],
                 ["C SITE", 31, 6, 43, 10], ["A MAIN", 7, 11, 15, 19], ["MID DOCK", 17, 11, 29, 19], ["C MAIN", 32, 11, 40, 19],
                 ["LOADING YARD", 8, 20, 38, 22]]},
]
PASS = set(".,ABCadkR^v<>uwW")  # walkable at ground level for the route checks ('D' while open)
RUN = 4.4  # m/s: the record's "mover" speed


def pad(rows):
    w = max(len(r) for r in rows) + 1
    return [r.ljust(w) for r in rows]


def cell_xz(col, row, rows, cell=2):
    w, h = len(rows[0]), len(rows)
    return [round((col - w / 2) * cell + cell / 2, 2), round((row - h / 2) * cell + cell / 2, 2)]


def walk(rows, start, shut=(), door_open=False):
    """Breadth-first steps from a cell (or a list of cells) over the walkable cells; `shut`: cells treated as walls."""
    h, w = len(rows), len(rows[0])
    starts = start if isinstance(start, list) else [start]
    d, q = {s: 0 for s in starts}, deque(starts)
    while q:
        c, r = q.popleft()
        for dc, dr in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (c + dc, r + dr)
            if 0 <= n[0] < w and 0 <= n[1] < h and n not in d and n not in shut and (rows[n[1]][n[0]] in PASS or (door_open and rows[n[1]][n[0]] == "D")):
                d[n] = d[(c, r)] + 1
                q.append(n)
    return d


def chokes_of(rows):
    """The chokes as groups of touching 'k' cells (one group = one narrow way in)."""
    left, out = {(c, r) for r, row in enumerate(rows) for c, ch in enumerate(row) if ch == "k"}, []
    while left:
        g, q = set(), [left.pop()]
        while q:
            c, r = q.pop()
            g.add((c, r))
            for n in ((c + 1, r), (c - 1, r), (c, r + 1), (c, r - 1)):
                if n in left: left.remove(n), q.append(n)
        out.append(g)
    return out


def check(m):
    """Both spawns reach every site by two or more routes (shutting any one choke leaves a way); each site's main choke
    (the first on the attackers' shortest way) is reached by both sides at about the same time. Returns the numbers."""
    rows = m["rows"]
    find = lambda ch: [(c, r) for r, row in enumerate(rows) for c, x in enumerate(row) if x == ch]
    assert all(rows[r][c] not in PASS for r in (0, len(rows) - 1) for c in range(len(rows[0]))), "open edge row"
    sites, groups, out = [s for s in "ABC" if find(s)], chokes_of(rows), []
    for sp in "ad":
        start = find(sp)[0]
        for s in sites:
            at = find(s)[0]
            assert at in walk(rows, start), "spawn %s cannot reach site %s" % (sp, s)
            for g in groups:
                assert at in walk(rows, start, g), "spawn %s reaches site %s only through the choke at %s" % (sp, s, sorted(g)[0])
    da, dd = walk(rows, find("a")), walk(rows, find("d"))  # from the nearest spot of each spawn
    for s in sites:  # the attackers' shortest way to the site, walked back from it: its last choke cell before the site
        at, best = find(s)[0], None
        path, here = [at], at
        while da[here] > 0:
            here = min(((here[0] + dc, here[1] + dr) for dc, dr in ((1, 0), (-1, 0), (0, 1), (0, -1))), key=lambda n: da.get(n, 1e9))
            path.append(here)
        best = next(p for p in path if rows[p[1]][p[0]] == "k")
        ratio = max(da[best], dd[best]) / max(1, min(da[best], dd[best]))
        out.append((s, best, da[best], dd[best], ratio, path[path.index(best) - 1]))  # last: the cell behind the choke
        assert ratio <= 1.5, "site %s: attackers reach its choke in %d steps, defenders in %d" % (s, da[best], dd[best])
    sec = m.get("cell", 2) / RUN  # seconds a cell at the player's run
    times = {"attack to %s choke" % s: round(a * sec, 1) for s, _, a, _, _, _ in out}
    times.update({"defence to %s" % s: round(dd[find(s)[0]] * sec, 1) for s in sites})
    times.update({"%s to %s" % (x, y): round(walk(rows, find(x)[0])[find(y)[0]] * sec, 1) for i, x in enumerate(sites) for y in sites[i + 1:]})
    return out, times


def build_map(m):
    m = dict(m, rows=pad(m["rows"]))
    rows, C = m["rows"], m["cell"]  # C: metres a cell; kit pieces (2 m) are scaled up to it
    k = C / 2
    numbers = check(m)
    w, h = len(rows[0]), len(rows)
    W, H = w * C, h * C
    xz = lambda c, r: cell_xz(c, r, rows, C)
    wall = lambda x, z, yaw, scale=1.0: dict({"glb": KIT % ("wall", m["skin"], "wall", m["skin"]), "p": [x, 0, z], "yaw": yaw},
                                             **({"scale": round(scale * k, 3)} if scale * k != 1 else {}), **({"c": m["wall_c"]} if m["wall_c"] else {}))
    items = [{"p": [0, -0.25, 0], "s": [W, 0.5, H], "c": m["floor"]}]  # the ground
    for r, row in enumerate(rows):  # the filler: one block per run of spaces in a row
        c = 0
        while c < w:
            if row[c] != " ":
                c += 1
                continue
            e = c
            while e < w and row[e] == " ": e += 1
            x0, z = xz(c, r)
            items.append({"p": [x0 - C / 2 + (e - c) * C / 2, 3.2 * k / 2, z], "s": [(e - c) * C, 3.2 * k, C], "c": m["filler"]})
            c = e
    spawns, sites, chokes, doors, ropes, orbs, bars = {"a": [], "d": []}, [], [], [], [], [], {"w": set(), "W": set()}
    da = walk(rows, next((c, r) for r, row in enumerate(rows) for c, x in enumerate(row) if x == "a"), door_open=True)  # the doors' front sides
    for r in range(h):
        for c in range(w):
            ch = rows[r][c]
            x, z = xz(c, r)
            if ch == "#":
                solid = lambda cc, rr: 0 <= rr < h and 0 <= cc < w and rows[rr][cc] in "#/\\"
                along_x, along_z = solid(c - 1, r) or solid(c + 1, r), solid(c, r - 1) or solid(c, r + 1)
                if along_x or not along_z: items.append(wall(x, z, 0))  # one piece along the run (two at a corner or alone)
                if along_z or not along_x: items.append(wall(x, z, 90))
            elif ch in "/\\":
                items.append(wall(x, z, 45 if ch == "/" else -45, 1.42))
            elif ch in m["props"]:
                pr = dict(m["props"][ch], p=[x, 0, z])
                pr["scale"] = round(pr.get("scale", 1) * k, 3)  # cover sized for the bigger cells
                items.append(pr)
            elif ch in "ad":
                spawns[ch].append([x, 0.1, z])
            elif ch in "ABC,":
                items.append({"glb": KIT % ("floor", m["pad"], "floor", m["pad"]), "p": [x, 0, z], "ghost": 1, "scale": k})
                if ch != ",":
                    sites.append({"name": ch, "at": [x, 0, z], "radius": 6})
            elif ch == "u":  # an ult orb spot (neutral ground)
                orbs.append([x, 0.5, z])
            elif ch in "wW":  # a buy-phase barrier cell (attack w, defence W): walkable once the round starts
                bars[ch].add((c, r))
            elif ch == "k":
                chokes.append([x, 0, z])
            elif ch in "=H":
                top = k if ch == "=" else m["high"]  # a deck as high as a ramp reaches
                items.append({"p": [x, top / 2, z], "s": [C, top, C], "c": m["ledge"]})
            elif ch in "^v<>":
                items.append({"glb": KIT % ("ramp", m["skin"], "ramp", m["skin"]), "p": [x, 0, z], "yaw": {"^": 0, "v": 180, "<": 90, ">": -90}[ch], "scale": k})
            elif ch == "D":  # across the way it closes; its front: the side the attackers come from
                along_x = rows[r][c - 1] in PASS and rows[r][c + 1] in PASS
                near = min(((c - 1, r), (c + 1, r)) if along_x else ((c, r - 1), (c, r + 1)), key=lambda n: da.get(n, 1e9))
                fx, fz = xz(near[0], near[1])
                doors.append({"at": [x, 1.6, z], "size": [0.5, 3.2, C] if along_x else [C, 3.2, 0.5], "hp": m["door"]["hp"], "c": m["door"]["c"], "front": [fx, 0, fz]})
            elif ch == "R":  # the rope hangs at the overlook's face; its top: a step onto the overlook
                hc, hr = next(n for n in ((c + 1, r), (c - 1, r), (c, r + 1), (c, r - 1)) if rows[n[1]][n[0]] == "H")
                hx, hz = xz(hc, hr)
                ax, az = x + (hx - x) * 0.3, z + (hz - z) * 0.3
                ropes.append({"at": [round(ax, 2), round(az, 2)], "low": 0, "high": m["high"], "top": [hx, m["high"], hz], "foot": [round(ax, 2), 0, round(az, 2)]})
                items.append({"p": [round(ax, 2), m["high"] / 2 + 0.5, round(az, 2)], "s": [0.08, m["high"] + 1, 0.08], "c": "#c8a870", "ghost": 1})
    sites.sort(key=lambda s: s["name"])
    for st, (name, _, _, _, _, (hc, hr)) in zip(sites, numbers[0]):  # where its defenders hold: just behind its main choke
        hx, hz = xz(hc, hr)
        st["hold"] = [hx, 0, hz]
    regions = [{"name": n, "box": [xz(c0, r0), xz(c1, r1)]} for n, c0, r0, c1, r1 in m["regions"]]
    for b in regions:  # the boxes run edge to edge of their cells
        b["box"] = [[b["box"][0][0] - C / 2, b["box"][0][1] - C / 2], [b["box"][1][0] + C / 2, b["box"][1][1] + C / 2]]
    barriers = []  # one wall line per run of barrier cells in a row (or, for cells alone in their row, in a column): {"side": 0 attack / 1 defence, "a": [x, z], "b": [x, z]}
    for ch, side in (("w", 0), ("W", 1)):
        alone = lambda p: (p[0] - 1, p[1]) not in bars[ch] and (p[0] + 1, p[1]) not in bars[ch]
        for (c, r) in sorted(bars[ch], key=lambda p: (p[1], p[0])):
            if (c - 1, r) in bars[ch]: continue
            e = c
            while (e + 1, r) in bars[ch]: e += 1
            if e == c and ((c, r - 1) in bars[ch] or (c, r + 1) in bars[ch]):  # a column of single cells: one wall along it
                if (c, r - 1) in bars[ch] and alone((c, r - 1)): continue
                b = r
                while (c, b + 1) in bars[ch] and alone((c, b + 1)): b += 1
                (x, z0), (_, z1) = xz(c, r), xz(c, b)
                barriers.append({"side": side, "a": [x, z0 - C / 2], "b": [x, z1 + C / 2]})
                continue
            (x0, z), (x1, _) = xz(c, r), xz(e, r)
            barriers.append({"side": side, "a": [x0 - C / 2, z], "b": [x1 + C / 2, z]})  # the match flow's wall line (tactical.cpp setup)
    out = {"name": m["name"], "skin": m["skin"], "size": [W, H], "cell": C, "rows": rows, "items": items,
           "spawns": [spawns["a"], spawns["d"]], "sites": sites, "chokes": chokes, "regions": regions,
           "barriers": barriers, "orbs": orbs,
           "sky": m["sky"], "ambient": m["ambient"], "sun": m["sun"], "fog_range": m["fog_range"]}
    if doors: out["doors"] = doors
    if ropes: out["ropes"] = ropes
    out["_numbers"] = numbers
    return out


def layout(maps):
    """The first map as a level layout (tools/level_layout.py's json): its regions as rooms, spawns, sites, the route."""
    m = maps[0]
    W, H = m["size"]
    to = lambda x, z: [round(x + W / 2), round(z + H / 2)]
    rooms = []
    for i, r in enumerate(m["regions"]):
        (x0, z0), (x1, z1) = r["box"]
        n = r["name"]
        kind = "safe" if n in ("KILN HOUSE", "CLAY YARD") else "arena" if "SITE" in n else "corridor" if n in ("BACK ALLEY", "KILN DOOR", "MID TUNNEL") else "area"
        rooms.append({"id": "r%d" % (i + 1), "floor": "f0", "kind": kind, "label": n, "rect": to(x0, z0) + [round(x1 - x0), round(z1 - z0)]})
    ids = {r["label"]: r["id"] for r in rooms}
    rows, links, C = m["rows"], {}, m["cell"]  # a link wherever two zones' walkable cells touch (one per pair: the first edge found)
    zone = {}
    for i, (n, c0, r0, c1, r1) in enumerate(MAPS[0]["regions"]):
        for r in range(r0, r1 + 1):
            for c in range(c0, c1 + 1): zone[(c, r)] = "r%d" % (i + 1)
    for (c, r), a in sorted(zone.items()):
        for n in ((c + 1, r), (c, r + 1)):
            b = zone.get(n)
            ok = lambda p: rows[p[1]][p[0]] in PASS or rows[p[1]][p[0]] in "D=H"
            if b and b != a and ok((c, r)) and ok(n) and (a, b) not in links and (b, a) not in links:
                door = "D" in (rows[r][c], rows[n[1]][n[0]])
                links[(a, b)] = {"from": a, "to": b, "kind": "door" if door else "opening", "at": [C * c + C, C * r + C // 2] if n[0] > c else [C * c + C // 2, C * r + C]}
    pts = [{"kind": "start", "at": to(*m["spawns"][0][0][::2]), "label": "ATTACK"}, {"kind": "spawn", "at": to(*m["spawns"][1][0][::2]), "label": "DEFENCE"}]
    pts += [{"kind": "goal", "at": to(s["at"][0], s["at"][2]), "label": "SITE " + s["name"]} for s in m["sites"]]
    return {"key": "kiln_yard", "title": "KILN YARD: our own two-site attack/defence map (lanes, a middle, chokes, rotation)",
            "archetype": "team_objective_map", "grid": 2, "speed": 4, "floors": [{"id": "f0", "y": 0, "label": "ground"}],
            "rooms": rooms, "links": list(links.values()), "points": pts, "zones": [{"room": ids["CHIMNEY SQUARE"], "enemies": [{"kind": "bot team", "count": 5}]}],
            "route": [ids[n] for n in ("CLAY YARD", "A MAIN", "A SITE")], "optional": [[ids[n] for n in ("CLAY YARD", "MID TUNNEL", "CHIMNEY SQUARE", "UPPER MID", "B SITE")],
                                                                                      [ids[n] for n in ("CLAY YARD", "B MAIN", "B SITE")]],
            "notes": ["built from tools/tactical_record.py; this is the separate Kiln Yard layout",
                      "A DECK: a ramp up 1 m behind site A; B OVERLOOK: a rope up 2 m beside site B; KILN DOOR: a breakable door from the mid tunnel to B main"],
            "mechanics": ["team-match", "shooting", "special-abilities"], "kit": {"skin": "stone", "pieces": ["kit_floor_stone", "kit_wall_stone", "kit_ramp_stone"]}}


# Six agents: our own names, looks from existing actor parts by tint, kits from generic archetypes.
AGENTS = [
    {"id": "sable", "name": "Sable", "role": "controller", "model": "h_hunter",
     "c": {"cloak": "#2e2a34", "faceplate": "#3aa8a0", "helmet": "#3a3644", "torso": "#46404e"}, "kit": ["fog_shell", "murk_step", "veil_line"]},
    {"id": "kestrel", "name": "Kestrel", "role": "scout", "model": "h_agent",
     "c": {"torso": "#c8902a", "collar": "#a8701a", "goggles": "#ffcc40", "backpack": "#6a4a2a"}, "kit": ["glare_pop", "echo_ping", "sky_sweep"]},
    {"id": "rook", "name": "Rook", "role": "duelist", "model": "h_fighter",
     "c": {"torso": "#b8302c", "lapels": "#e8e0d0", "gi_skirt": "#8a2020", "hair": "#f0f0f0", "belt": "#1a1a1a"}, "kit": ["slip_step", "spark_flare", "full_rush"]},
    {"id": "wren", "name": "Wren", "role": "sentinel", "model": "h_soldier",
     "c": {"vest": "#5a6a3a", "helmet": "#c8b888", "torso": "#6a7048"}, "kit": ["snare_wire", "tell_wire", "hold_ward"]},
    {"id": "juno", "name": "Juno", "role": "healer", "model": "h_healer",
     "c": {"mantle": "#6ac8a0", "hood": "#4aa880", "apron": "#f4f4ec", "satchel": "#8a6a4a"}, "kit": ["patch_kit", "quick_patch", "rally"]},
    {"id": "bram", "name": "Bram", "role": "anchor", "model": "h_marine",
     "c": {"pauldron_L": "#4a5a8a", "pauldron_R": "#4a5a8a", "gorget": "#3a4870", "visor": "#ff8a30", "torso": "#5a6478"}, "kit": ["brace", "mire_field", "bulwark"]},
]
ABILITIES = {
    "fog_shell": {"name": "fog shell", "cool": 12, "charges": 2, "bot": "choke", "do": [{"smoke": 3, "secs": 10, "ahead": 6}]},
    "murk_step": {"name": "murk step", "cool": 14, "charges": 1, "bot": "seen", "do": [{"smoke": 2.5, "secs": 6, "ahead": 0}, {"dash": 3}]},
    "veil_line": {"name": "veil line", "cool": 60, "charges": 1, "bot": "entry", "do": [{"smoke": 3, "secs": 14, "ahead": 5}, {"smoke": 3, "secs": 14, "ahead": 10}, {"smoke": 3, "secs": 14, "ahead": 15}]},
    "glare_pop": {"name": "glare pop", "cool": 10, "charges": 2, "bot": "entry", "do": [{"blind": 2.5, "range": 14}]},
    "echo_ping": {"name": "echo ping", "cool": 18, "charges": 1, "bot": "choke", "do": [{"reveal": 18}]},
    "sky_sweep": {"name": "sky sweep", "cool": 60, "charges": 1, "bot": "hold", "do": [{"reveal": 40}]},
    "slip_step": {"name": "slip step", "cool": 8, "charges": 2, "bot": "seen", "do": [{"dash": 5}]},
    "spark_flare": {"name": "spark flare", "cool": 12, "charges": 1, "bot": "entry", "do": [{"blind": 1.8, "range": 10}]},
    "full_rush": {"name": "full rush", "cool": 60, "charges": 1, "bot": "entry", "do": [{"dash": 8}, {"plate": 6, "range": 0.5}]},
    "snare_wire": {"name": "snare wire", "cool": 10, "charges": 2, "bot": "hold", "do": [{"snare": 2, "secs": 60, "hurt": 4, "ahead": 2}]},
    "tell_wire": {"name": "tell wire", "cool": 15, "charges": 1, "bot": "planted", "do": [{"snare": 2.5, "secs": 40, "hurt": 2, "ahead": 0}]},
    "hold_ward": {"name": "hold ward", "cool": 60, "charges": 1, "bot": "hold", "do": [{"field": 5, "secs": 15, "ahead": 4}, {"reveal": 12}]},
    "patch_kit": {"name": "patch kit", "cool": 10, "charges": 2, "bot": "ally_hurt", "do": [{"mend": 8, "range": 10}]},
    "quick_patch": {"name": "quick patch", "cool": 20, "charges": 1, "bot": "ally_hurt", "do": [{"mend": 4, "range": 10}]},
    "rally": {"name": "rally", "cool": 60, "charges": 1, "bot": "ally_hurt", "do": [{"mend": 12, "range": 12, "all": True}]},
    "brace": {"name": "brace", "cool": 15, "charges": 1, "bot": "seen", "do": [{"plate": 6, "range": 0.5}]},
    "mire_field": {"name": "mire field", "cool": 14, "charges": 2, "bot": "hold", "do": [{"field": 4, "secs": 10, "ahead": 5}]},
    "bulwark": {"name": "bulwark", "cool": 60, "charges": 1, "bot": "entry", "do": [{"plate": 8, "range": 6}, {"field": 5, "secs": 10, "ahead": 6}]},
}
BUY = [{"gun": "burst_rifle", "name": "nail rifle", "cost": 3000}, {"gun": "repeater", "name": "rivet rifle", "cost": 2200},
       {"gun": "scatter", "name": "scatter", "cost": 1600}]


def record(prompt):
    maps = [build_map(m) for m in MAPS if m["name"] != "KILN YARD"]
    kinds = {"crew_" + a["id"]: {"model": a["model"], "called": a["name"].lower(), "behaviour": "hostile", "health": 20, "damage": 2,
                                  "speed": 3.6, "spawn": "none", "h": 1.8, "r": 0.3, "xp": 0, "drops": [], "c": a["c"]} for a in AGENTS}
    agents = [{"id": a["id"], "name": a["name"], "role": a["role"], "kind": "crew_" + a["id"], "kit": a["kit"]} for a in AGENTS]
    m0 = maps[0]
    return {
        "title": "EMBER COURT", "prompt": prompt, "genre": "Walking sim", "by": "claude",
        "mover": {"accel": 30.0, "gravity": 22.0, "jump": 1.0, "lock": "", "speed": 4.4}, "cam": {"offset": [0.0, 4.0, 6.5]},
        "player": "res://assets/actors/h_agent/h_agent.glb", "player_tints": {},
        "music": "music_walk", "ambience": "ambience_garden", "footstep": "footstep_stone",
        "tags": ["tactical", "shooter", "round", "plant", "defuse", "agents", "abilities", "team"],
        "start": m0["spawns"][0][0], "items": m0["items"], "sky": m0["sky"], "ambient": m0["ambient"], "sun": m0["sun"],
        "combat": {"health": 20, "kinds": kinds, "hit": {"damage": 2, "reach": 2.0, "every": 0.5}},
        "guns": {"carry": ["sidearm"], "ammo": {"light": 48, "heavy": 120, "shells": 24}},
        "bots": {"teams": [], "player_team": 0, "skill": "normal"},
        "nav": {"kinds": "all", "bot": True, "radius": 150, "nodes": 16000, "budget": 800},
        "map": {"minimap": {"range": 48}, "fog": False},  # the whole map is known
        "match": {
            "teams": [{"name": "TINDER", "colour": "#e07830", "size": 5, "kind": "crew_rook", "spawns": m0["spawns"][0]},
                      {"name": "HOLLOW", "colour": "#7090d0", "size": 5, "kind": "crew_wren", "spawns": m0["spawns"][1]}],
            "player_team": 0,
            "rounds": {"win": 4, "time": 100, "freeze": 8, "between": 4},
            "respawn": {"mode": "none"},
            "objective": {"kind": "plant", "attack": 0, "plant_s": 3, "fuse": 30, "defuse_s": 5,
                          "blast": {"radius": 8, "damage": 40}, "points": m0["sites"]},
            "lobby": {"size": [3, 4, 5], "win": [3, 4, 7], "time": [80, 100, 120]},
        },
        "tactical": {"map": -1, "maps": maps, "half": 3, "pick": -1, "agents": agents, "abilities": ABILITIES, "gun": "sidearm",
                     "money": {"start": 800, "win": 3000, "loss": 1900, "kill": 200, "plant": 300, "cap": 9000}, "buy": BUY},
    }


if __name__ == "__main__":
    if sys.argv[1:] == ["--kiln-yard"]:
        kiln = build_map(next(m for m in MAPS if m["name"] == "KILN YARD"))
        kiln.pop("_numbers")
        kiln["start"] = kiln["spawns"][0][0]
        path = os.path.join(ROOT, "library", "layouts", "levels", "kiln_yard.json")
        with open(path, "w", encoding="utf-8") as f:
            json.dump({"from": "kiln_yard", "level": kiln}, f, indent="\t", ensure_ascii=False, sort_keys=True)
            f.write("\n")
        print(path)
        sys.exit(0)
    if sys.argv[1:] == ["--layout"]:
        maps = [build_map(m) for m in MAPS]
        path = os.path.join(ROOT, "library", "layouts", "games", "kiln_yard.json")
        with open(path, "w", encoding="utf-8") as f:
            json.dump(layout(maps), f, indent=1)
        print(path)
        sys.exit(0)
    prompt = sys.argv[1] if len(sys.argv) > 1 else "valorant"
    rec = record(prompt)
    for m in rec["tactical"]["maps"]:
        numbers, times = m.pop("_numbers")
        for s, cell, a, d, ratio, _ in numbers:
            print("%s site %s: its choke %s, attackers %d steps, defenders %d (ratio %.2f)" % (m["name"], s, cell, a, d, ratio))
        print("%s: %d x %d m; seconds at %.1f m/s: %s" % (m["name"], m["size"][0], m["size"][1], RUN, times))
    path = os.path.join(ROOT, "library", "prompts.json")
    with open(path, encoding="utf-8") as f:  # read right before writing
        lib = json.load(f)
    old = lib["game"].get(prompt, {})  # the match flow's parts (rules, kits, buy list, ranks, keys) are not this tool's: kept
    mine = rec["match"]
    for k in ("match", "bots", "guns", "combat", "keys", "achievements"):
        if k in old: rec[k] = old[k]
    for i, team in enumerate(rec["match"].get("teams", [])):  # the spawns and sites are the maps' (this tool's)
        if i < len(mine["teams"]): team["spawns"] = mine["teams"][i]["spawns"]
    rec["match"].setdefault("objective", {})["points"] = mine["objective"]["points"]
    for k, v in old.get("tactical", {}).items():
        if k not in ("maps", "map"): rec["tactical"][k] = v
    old_rotation = old.get("tactical", {}).get("maps", [])
    if any("level_file" in entry for entry in old_rotation):
        rec["tactical"]["maps"] = old_rotation  # the current roster is maintained by build_tactical_roster.py
    lib["game"][prompt] = rec
    with open(path, "w", encoding="utf-8", newline="") as f:  # the file's own form: tabs, no newline at the end
        json.dump(lib, f, indent="\t", ensure_ascii=False)
    for m in rec["tactical"]["maps"]:
        if "level_file" in m:
            print("%s: %s" % (m["name"], m["level_file"]))
            continue
        print("%s: %d x %d m, %d items, sites %s, spawns %d/%d, chokes %d" % (m["name"], m["size"][0], m["size"][1], len(m["items"]),
              [s["name"] for s in m["sites"]], len(m["spawns"][0]), len(m["spawns"][1]), len(m["chokes"])))
