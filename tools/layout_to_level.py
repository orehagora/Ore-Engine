"""Turn a level LAYOUT json (library/layouts/README.md) into a walking-sim LEVEL record fragment for Ore Engine.

    python tools/layout_to_level.py <layout.json> [out.json]     write {"level": {...record keys...}, "notes", "item_count"}
    python tools/layout_to_level.py --check <level.json>         one line per problem, exit 1 if any

The "level" object holds only keys the engine reads today (lists below); copy them into a game record by hand.
Nothing here loads the engine: the format is taken from the code named beside each key list.
"""
import json
import math
import os
import sys

from level_layout import MODEL, covered  # prop kinds -> existing models (tools/ is on the path when run as a script)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# Record keys the engine reads, with where.
RECORD_KEYS = {
    "items",   # engine/core/world.cpp world_build; engine/game/pieces.cpp Pieces::fill / setup
    "start",   # engine/game/pieces.cpp (fill, knocked); engine/core/level_edit.cpp ed_objects
    "goal",    # engine/game/pieces.cpp fill / tick (an exit sets it); level_edit.cpp
    "combat",  # engine/game/combat.cpp Arena::prepare / setup ("place": [{"kind", "at"}]); pieces.cpp fill writes it too
    "saves",   # engine/game/progress.h (on only with this object: checkpoints, "take" pickups)
    "triggers",  # engine/game/triggers.h (a level's rules: creatures that wake when the player comes near)
    "traverse",  # engine/game/traverse.h (open air: jumps, glide, kill height, checkpoints, rails)
}
# Item keys the engine reads, with where.
ITEM_KEYS = {
    "p", "s", "c", "glb", "yaw", "scale", "ghost", "glow",                     # engine/core/world.cpp world_build
    "kind", "id", "key", "flag", "sets", "toggle", "hold", "to", "speed",       # engine/game/pieces.h / pieces.cpp
    "wait", "mode", "damage", "every", "reach", "next", "creature", "push",     # (an item's own fields win over the
    "time", "open", "turn", "part", "size", "solid", "name", "tint",            #  kind's in game/level_parts.json)
    "checkpoint", "save", "spawn", "take",                                      # engine/game/progress.h fixed-level items
}
COMBAT_KEYS = {"place", "health", "respawn"}  # engine/game/combat.cpp Arena::setup
SAVES_KEYS = {"slots", "rule", "radius", "keep", "at_gates"}  # engine/game/progress.h

# A ramp sits this much above the floor at its foot, so its top ends that much over the upper floor: the player's 0.3 m
# round body meets the upper floor's edge while still on the ramp, and the mover steps only 0.09 m (engine/game/game.cpp
# STEP), so a ramp ending flush leaves a ledge the body cannot get over. The lip at the foot is within the step.
RAMP_LIFT = 0.1
KEY_COLOUR = {"A": "red", "B": "blue", "C": "yellow", "D": "green"}  # README; game/level_parts.json "colours"
# Generic zone kinds -> creatures in game/sandbox/creatures.json that the walking sim spawns (not dragon / villager).
CREATURE = {
    "ranged": "skeleton_warrior", "gunner": "skeleton_warrior", "soldier": "skeleton_warrior", "guard": "skeleton_warrior",
    "skeleton": "skeleton_warrior", "undead": "skeleton_warrior", "bot squad": "skeleton_warrior", "ai army": "skeleton_warrior",
    "bot team": "skeleton_warrior", "hunter": "skeleton_warrior", "police": "skeleton_warrior", "gunship": "skeleton_warrior",
    "elite": "giant_beetle", "big beast": "giant_beetle", "boss": "giant_beetle", "mech": "giant_beetle", "beast": "giant_beetle",
    "hound": "shadow_hound", "chaser": "shadow_hound", "stalker": "shadow_hound", "wild": "wolf", "fast": "shadow_hound",
    "slime": "slime", "swarm": "voidling_small", "bug swarm": "voidling_small", "horde": "zombie", "infected": "zombie",
    "ghost": "voidling_small", "demon": "voidling_small", "alien": "voidling_small", "critter": "slime",
}  # everything else -> zombie (melee)
BOSS_CREATURE = "giant_beetle"
MAX_CREATURES = 40
MAX_WALL_PIECES = 1200   # above this the walls become merged boxes (one per straight run)
WALL_H, WALL_T = 2.6, 0.3  # assets/level/kit_wall_*/ sidecar "solid"
FLOOR_T = 0.2              # assets/level/kit_floor_*/ sidecar "solid" [2, 0.2, 2]
SKINS = ("stone", "metal", "wood", "snow")  # kit_floor_ and kit_wall_ both exist for these


def res(path):  # res://x -> <repo>/x
    return os.path.join(ROOT, path[6:] if path.startswith("res://") else path)


def kit(part, skin):
    return "res://assets/level/kit_%s_%s/kit_%s_%s.glb" % (part, skin, part, skin)


def r1(v):
    return round(v, 3) + 0.0


# ---------- cells: each room is the set of 2 m cells whose centre lies inside it ----------
def inside_poly(x, z, poly):
    hit = False
    for i in range(len(poly)):
        (ax, az), (bx, bz) = poly[i], poly[i - 1]
        if (az > z) != (bz > z) and x < (bx - ax) * (z - az) / (bz - az) + ax:
            hit = not hit
    return hit


def room_cells(room):  # {(cx, cz)}: cell min corners, even metres
    if "rect" in room:
        x, z, w, d = room["rect"]
        return {(cx, cz) for cx in range(int(x), int(x + w), 2) for cz in range(int(z), int(z + d), 2)}
    poly = room["poly"]
    xs, zs = [p[0] for p in poly], [p[1] for p in poly]
    x0, z0 = int(math.floor(min(xs) / 2)) * 2, int(math.floor(min(zs) / 2)) * 2  # a 1 m corner: cells stay on the 2 m grid
    return {(cx, cz) for cx in range(x0, int(max(xs)), 2) for cz in range(z0, int(max(zs)), 2)
            if inside_poly(cx + 1, cz + 1, poly)}


def room_faces(cells):
    """Boundary faces of a room: (centre x, centre z, along) with along 'x' (face runs along x) or 'z'."""
    out = []
    for cx, cz in cells:
        if (cx, cz - 2) not in cells: out.append((cx + 1, cz, "x"))
        if (cx, cz + 2) not in cells: out.append((cx + 1, cz + 2, "x"))
        if (cx - 2, cz) not in cells: out.append((cx, cz + 1, "z"))
        if (cx + 2, cz) not in cells: out.append((cx + 2, cz + 1, "z"))
    return out


def nearest_face(faces, at, within=2.01):
    best, bd = None, within
    for f in faces:
        d = math.hypot(f[0] - at[0], f[1] - at[1])
        if d < bd: best, bd = f, d
    return best


def squares(cells, nmax):
    """Greedy cover of the cells by squares of n x n cells (a scaled floor tile each): [(cx, cz, n)]."""
    left, out = set(cells), []
    for cx, cz in sorted(cells, key=lambda c: (c[1], c[0])):
        if (cx, cz) not in left: continue
        n = 1
        while n < nmax and all((cx + 2 * i, cz + 2 * j) in left for i in range(n + 1) for j in range(n + 1)
                               if i == n or j == n):
            n += 1
        for i in range(n):
            for j in range(n):
                left.discard((cx + 2 * i, cz + 2 * j))
        out.append((cx, cz, n))
    return out


def convert(lay, src=None):
    notes, items = [], []
    props = lay.get("props", [])
    skin = (lay.get("kit") or {}).get("skin") or "stone"
    if skin not in SKINS:
        notes.append("skin '%s' has no kit floor and wall: stone used" % skin)
        skin = "stone"
    floor_y = {f["id"]: float(f.get("y", 0)) for f in lay.get("floors", [])} or {"f0": 0.0}
    first_floor = next(iter(floor_y))
    rooms = {r["id"]: r for r in lay["rooms"]}
    cells = {rid: room_cells(r) for rid, r in rooms.items()}
    faces = {rid: room_faces(c) for rid, c in cells.items()}
    y_of = {rid: floor_y.get(r.get("floor", first_floor), 0.0) + float(r.get("y", 0)) for rid, r in rooms.items()}
    edge = {rid: r.get("edge", lay.get("edge", "wall")) for rid, r in rooms.items()}
    level_of = lambda rid: (rooms[rid].get("floor", first_floor), y_of[rid])  # a floor and a plateau height
    if len(floor_y) > 1:
        notes.append("stacked floors (%d): each room sits at its floor's y; the layout does not say where they overlap, "
                     "so upper rooms may float beside, not above, the lower ones" % len(floor_y))

    def room_at(at, floor=None):
        c = (int(at[0] // 2 * 2), int(at[1] // 2 * 2))
        for rid in rooms:
            if c in cells[rid] and (floor is None or rooms[rid].get("floor", first_floor) == floor): return rid
        return None

    # floors: per floor, the union of its rooms' cells, as scaled kit tiles (uniform scale: n x n cells, 0.2 n thick)
    nmax = 16 if len(floor_y) == 1 else 8
    holes = {(i * 2, k * 2, rooms[p["room"]].get("floor", first_floor)) for p in props if p.get("kind") == "gap"
             for i, k in covered(p, 2.0)}  # a jump gap: no floor there
    look = lay.get("look", {})  # the level's colours and model swaps (see LOOK_ABOUT)
    for fid, y in sorted({level_of(rid) for rid in rooms}):
        tint_of = {}  # cell -> its floor colour key: ground wins over bridge where two rooms share a cell (one tile a cell)
        for rid in rooms:
            if level_of(rid) == (fid, y) and rooms[rid].get("kind") != "water":
                k = "bridge" if rooms[rid].get("kind") == "bridge" else "ground"
                for c in cells[rid]:
                    if (c[0], c[1], fid) not in holes and tint_of.get(c) != "ground": tint_of[c] = k
        for k in ("ground", "bridge"):
            for cx, cz, n in squares({c for c, t in tint_of.items() if t == k}, nmax):
                items.append(dict({"glb": kit("floor", skin), "p": [cx + n, r1(y - FLOOR_T * n), cz + n], "scale": n},
                                  **({"c": {"body": look[k]}} if k in look else {})))
                bottom, top = look.get("cliff_y", -9.0), y - FLOOR_T * n
                if k == "ground" and "cliff" in look and top - bottom > 0.1:  # the rock under a plateau down to the island's foot
                    items.append({"p": [cx + n, r1((top + bottom) / 2), cz + n], "s": [2 * n, r1(top - bottom), 2 * n], "c": look["cliff"], "ghost": 1})
    floors_n = len(items)
    for rid, r in rooms.items():  # water: a flat tinted sheet well under the plateaus (drawn only; a fall goes through)
        if r.get("kind") == "water" and "water" in look:
            for cx, cz, n in squares(cells[rid], nmax):
                items.append({"glb": kit("floor", skin), "p": [cx + n, r1(y_of[rid] + look.get("water_y", -3.0) - FLOOR_T * n), cz + n],
                              "scale": n, "c": {"body": look["water"]}, "ghost": 1})
    for s in look.get("sky", []):  # far dressing (a moon): drawn only
        items.append(dict(s, ghost=1))

    # links: open a face in each linked room (shared when the rooms touch), put the door piece in it
    open_faces = set()
    doors = []
    links_out = ramps = 0
    for ln in lay.get("links", []):
        kind, at = ln.get("kind", "opening"), ln.get("at")
        a, b = ln.get("from"), ln.get("to")
        if kind == "warp":
            notes.append("link %s->%s warp: no warp piece in the engine, left out" % (a, b)); continue
        if at is None or a not in rooms or b not in rooms: continue
        ya, yb = y_of[a], y_of[b]
        got = None
        for rid in (a, b):
            f = nearest_face(faces[rid], at)
            if f:
                open_faces.add((f[0], f[1], f[2], y_of[rid]))
                got = got or (f, y_of[rid])
        if got is None:
            notes.append("link %s->%s at %s is on neither room's edge: no gap" % (a, b, at)); continue
        (fx, fz, along), y = got
        yaw = 0 if along == "x" else 90
        same = rooms[a].get("floor", first_floor) == rooms[b].get("floor", first_floor)
        if ya != yb and same:  # plateaus of one floor: a kit ramp in the lower room, its high end at the link
            lo = a if ya < yb else b
            c = min(cells[lo], key=lambda c: (c[0] + 1 - at[0]) ** 2 + (c[1] + 1 - at[1]) ** 2)
            dx, dz = c[0] + 1 - at[0], c[1] + 1 - at[1]
            dx, dz = (math.copysign(1, dx), 0) if abs(dx) >= abs(dz) else (0, math.copysign(1, dz))
            dy = abs(ya - yb)
            hi = b if lo == a else a
            # the high end goes where the floor steps up on the ramp's centre line (the 2 m cells), not at the drawn
            # link point, which can sit up to a cell off it (a ramp half on the upper floor leaves a step at its top)
            cell_of = lambda x, z: (int(x // 2 * 2), int(z // 2 * 2))
            edge_s = 0.0
            for s in [k * 0.5 for k in range(-8, 9)]:
                if cell_of(at[0] + dx * s, at[1] + dz * s) in cells[lo] and cell_of(at[0] + dx * (s - 0.5), at[1] + dz * (s - 0.5)) in cells[hi]:
                    edge_s = s; break
            at = [at[0] + dx * edge_s, at[1] + dz * edge_s]
            items.append({"glb": kit("ramp", skin), "p": [round(at[0] + dx * dy), r1(y_of[lo] + RAMP_LIFT), round(at[1] + dz * dy)],
                          "yaw": int(round(math.degrees(math.atan2(dx, dz)))) % 360, "scale": r1(dy)})
            ramps += 1
            links_out += 1
            continue
        if ya != yb or kind in ("lift", "stairs", "ramp"):
            if ya != yb:
                lo, hi = (a, b) if ya < yb else (b, a)
                items.append({"kind": "lift", "id": "lift_%s_%s" % (a, b), "p": [at[0], r1(y_of[lo] - 1.5), at[1]],
                              "to": [0, r1(y_of[hi] - y_of[lo]), 0]})  # platform solid is 1.5 tall: its top at the floor
                notes.append("link %s->%s %s between floors: a lift (kit ramps have no solid yet)" % (a, b, kind))
            continue
        if kind == "gap":
            notes.append("link %s->%s gap: no jump gap in the floor yet, a plain opening" % (a, b))
        if ln.get("needs"):
            notes.append("link %s->%s needs '%s': no ability gate in the engine, left ungated" % (a, b, ln["needs"]))
        door = None
        if ln.get("key"):
            door = {"kind": "locked_door", "key": KEY_COLOUR.get(ln["key"], "red")}
        elif ln.get("flag"):
            door = {"kind": "door", "flag": ln["flag"]}
        elif ln.get("oneway") or kind == "one_way":
            door = {"kind": "one_way"}
        elif kind == "door":
            door = {"kind": "door"}
        if door:
            door.update({"id": "door_%s_%s" % (a, b), "p": [fx, y, fz], "yaw": yaw})
            doors.append(door)
        links_out += 1
    if any(ln.get("oneway") for ln in lay.get("links", [])):
        notes.append("one-way links: a one_way gate facing yaw 0/90 only; which side it lets through is not set from the layout")

    # walls: every room's boundary faces once, less the opened ones
    wall_faces = {}
    for rid in rooms:
        if edge[rid] != "wall": continue  # a cliff drop or a shore: open, no wall pieces
        for f in faces[rid]:
            k = (f[0], f[1], f[2], y_of[rid])
            if k not in open_faces: wall_faces[k] = True
    if len(wall_faces) <= MAX_WALL_PIECES:
        for fx, fz, along, y in sorted(wall_faces):
            items.append({"glb": kit("wall", skin), "p": [fx, y, fz], "yaw": 0 if along == "x" else 90})
    else:
        colour = "#6e6670"
        try:
            side = json.load(open(res(kit("wall", skin))[:-4] + ".json"))
            colour = next(iter(side.get("parts", {}).values()), colour)
        except (OSError, ValueError):
            pass
        runs = {}
        for fx, fz, along, y in wall_faces:  # group collinear faces, then split at holes
            line = (fz, along, y) if along == "x" else (fx, along, y)
            runs.setdefault(line, []).append(fx if along == "x" else fz)
        nbox = 0
        for (c, along, y), xs in runs.items():
            xs.sort()
            start = prev = xs[0]
            for v in xs[1:] + [None]:
                if v is not None and v == prev + 2:
                    prev = v; continue
                mid, ln_ = (start + prev) / 2.0, prev - start + 2
                p = [mid, r1(y + WALL_H / 2), c] if along == "x" else [c, r1(y + WALL_H / 2), mid]
                s = [ln_, WALL_H, WALL_T] if along == "x" else [WALL_T, WALL_H, ln_]
                items.append({"p": p, "s": s, "c": colour}); nbox += 1
                if v is not None: start = prev = v
        notes.append("%d wall faces is over %d: walls are %d merged boxes in the skin colour, not kit pieces"
                     % (len(wall_faces), MAX_WALL_PIECES, nbox))
    items.extend(doors)
    rails = 0
    ramp_boxes = [(it["p"][0], it["p"][2], it.get("scale", 1) + 0.6) for it in items if it.get("glb") == kit("ramp", skin)]
    for rid, r in rooms.items():  # a bridge's long sides: fence segments every 2 m
        if r.get("kind") != "bridge" or "poly" not in r: continue
        pts = r["poly"]
        for j in range(len(pts)):
            (ax, az), (bx, bz) = pts[j], pts[(j + 1) % len(pts)]
            n = int(math.hypot(bx - ax, bz - az) // 2)
            if n < 3: continue
            yaw = int(round(math.degrees(math.atan2(-(bz - az), bx - ax)))) % 360
            for t in range(n):
                f = (t + 0.5) / n
                px, pz = ax + (bx - ax) * f, az + (bz - az) * f
                if any(abs(px - rx) < h and abs(pz - rz) < h for rx, rz, h in ramp_boxes): continue  # the rail stops at a ramp's foot
                items.append({"glb": "res://assets/level/fence_segment/fence_segment.glb", "yaw": yaw,
                              "p": [round(ax + (bx - ax) * f), y_of[rid], round(az + (bz - az) * f)]})
                rails += 1
    if ramps:
        notes.append("%d kit ramps between plateaus (scale = the height step; which way the model rises is unverified)" % ramps)
    if rails:
        notes.append("bridge rails: %d fence segments, positions rounded to the 1 m grid" % rails)
    if any(e != "wall" for e in edge.values()):
        notes.append("drop edges: no walls; the record has no kill-height key: the engine respawns a fall 8 m under y 0 "
                     "(engine/game/game.cpp, the fell-out-of-the-world test) at the last checkpoint")
    if any(r.get("kind") == "water" for r in rooms.values()):
        notes.append("water rooms: no floor and no water piece yet (a fall)")

    # points
    level = {}
    saves = False
    counts = {}
    for i, pt in enumerate(lay.get("points", [])):
        k, at = pt["kind"], pt["at"]
        rid = room_at(at, pt.get("floor"))
        y = y_of[rid] if rid else floor_y.get(pt.get("floor", first_floor), 0.0)
        p = [at[0], y, at[1]]
        counts[k] = counts.get(k, 0) + 1
        pid = pt.get("id") or "%s%d" % (k, counts[k])
        if k == "start":
            pad = max([q.get("h", 0) for q in props if q.get("kind") == "pad" and abs(q["at"][0] - at[0]) <= q["size"][0] / 2
                       and abs(q["at"][1] - at[1]) <= q["size"][1] / 2] or [0])  # standing on a landing pad
            level["start"] = [at[0], r1(y + pad + 0.1), at[1]]
        elif k == "goal":
            if pt.get("completion") == "game_rule":
                notes.append("goal %s: completion is handled by the game's own rules" % pid)
                continue
            items.append({"kind": "exit", "id": pid, "p": p})
            level.setdefault("goal", p)
        elif k == "key":
            items.append({"kind": "key", "id": "key_" + pid, "key": KEY_COLOUR.get(pt.get("key", "A"), "red"),
                          "p": [at[0], r1(y + 0.2), at[1]]})
        elif k == "switch":
            items.append({"kind": "switch", "id": pid, "sets": pt.get("id") or pt.get("gives") or pid, "p": p})
        elif k == "hazard":
            items.append({"kind": "hazard", "id": pid, "p": p})
        elif k == "checkpoint" and any(q.get("kind") == "checkpoint" for q in props):
            continue  # its flag is a prop
        elif k == "checkpoint":
            items.append({"glb": "res://assets/level/checkpoint_flag/checkpoint_flag.glb", "id": pid, "p": p,
                          "checkpoint": pid, "ghost": 1}); saves = True
        elif k == "pickup":
            items.append({"glb": "res://assets/pickups/pk_coin/pk_coin.glb", "id": pid, "p": p, "take": True, "ghost": 1})
            saves = True
            if pt.get("count", 1) > 1: notes.append("pickup %s count %d: one coin placed" % (pid, pt["count"]))
        elif k == "boss":
            items.append({"kind": "creature", "id": pid, "creature": BOSS_CREATURE, "p": [at[0], r1(y + 0.1), at[1]]})
        else:
            counts.setdefault("_left", []).append(k)
    left = sorted(set(counts.get("_left", [])))
    if left:
        notes.append("points left out (no piece for them yet): " + ", ".join(left))
    if counts.get("boss"):
        notes.append("boss points: a plain %s creature; no \"bosses\" phases wired" % BOSS_CREATURE)
    if counts.get("pickup"):
        notes.append("pickups: pk_coin models with \"take\" (Progress picks them up; nothing counts them as score)")
    if saves:
        level["saves"] = {"slots": 1, "rule": "checkpoint"}

    # enemy zones -> creature pieces (pieces.cpp puts each into "combat" "place"), spread over the room's cells
    used = {}
    start_at = level.get("start", [1e9, 0, 1e9])
    placed = add_props(props, rooms, y_of, skin, items, notes, used)
    if any(q.get("kind") in ("checkpoint", "pickup") for q in props):
        level["saves"] = {"slots": 1, "rule": "checkpoint"}
    for zn in ([] if placed else lay.get("zones", [])):  # spawn props replace the spread-out zone enemies
        rid = zn.get("room")
        if rid not in rooms: continue
        spots = sorted(c for c in cells[rid] if math.hypot(c[0] + 1 - start_at[0], c[1] + 1 - start_at[2]) > 4)
        for e_i, en in enumerate(zn.get("enemies", [])):
            name = CREATURE.get(en.get("kind"), "zombie")
            used.setdefault(en.get("kind"), name)
            for j in range(int(en.get("count", 1))):
                if placed >= MAX_CREATURES or not spots: break
                n = max(1, int(en.get("count", 1)))
                cx, cz = spots[((2 * j + 1) * len(spots) // (2 * n) + e_i * 3) % len(spots)]  # evenly through the room
                items.append({"kind": "creature", "id": "c%d" % placed, "creature": name, "p": [cx + 1, r1(y_of[rid] + 0.1), cz + 1]})
                placed += 1
    total_enemies = sum(int(e.get("count", 1)) for z in lay.get("zones", []) for e in z.get("enemies", []))
    if total_enemies > placed:
        notes.append("enemies capped: %d of %d placed (cap %d)" % (placed, total_enemies, MAX_CREATURES))
    if used:
        notes.append("enemy kinds: " + ", ".join("%s -> %s" % (k, v) for k, v in sorted(used.items(), key=str)))
    for extra in ("route", "optional", "mechanics"):
        if lay.get(extra):
            notes.append("layout '%s' not carried (no engine key)" % extra); break
    dress(items, look, notes)
    level["items"] = items
    if "start" not in level:
        notes.append("no start point: start at the first room's middle")
        c = sorted(cells[lay["rooms"][0]["id"]])[len(cells[lay["rooms"][0]["id"]]) // 2]
        level["start"] = [c[0] + 1, r1(y_of[lay["rooms"][0]["id"]] + 0.1), c[1] + 1]
    if src:
        src = os.path.abspath(src)
        inrepo = os.path.splitdrive(src)[0].lower() == os.path.splitdrive(ROOT)[0].lower()
        src = (os.path.relpath(src, ROOT) if inrepo else src).replace(os.sep, "/")
    pic = src[:-5] + ".png" if src and os.path.isfile(res(src[:-5] + ".png")) else None
    return {"from": lay.get("key"), "layout": src, "layout_picture": pic, "games": [lay.get("key")] if lay.get("key") else [],
            "skin": skin, "item_count": len(items),
            "counts": {"floor_tiles": floors_n, "doors": len(doors), "links": links_out, "creatures": placed},
            "level": {k: level[k] for k in ("start", "goal", "saves", "items") if k in level}, "notes": notes}


# A layout's "look" (all optional; data, so each level and the owner set their own):
#   "ground": "#rrggbb", "bridge": "#rrggbb"  the floor tiles' colour (kit "body"); bridge rooms keep their own
#   "water": "#rrggbb", "water_y": -3           water rooms get a flat sheet of that colour this far under their floor
#   "swap": {"<model>": {"model": "level/<other>", "scale": 1.3}}   a placed model replaced by another existing one
#   "tints": {"<model>": {"<part>": "#rrggbb"}}  part colours (the sidecar's "parts" names) per model, after any swap
#   "cliff": "#rrggbb", "cliff_y": -9           plain rock boxes under every ground tile down to the island's foot (drawn only)
#   "sky": [{"glb": ..., "p": [...], "scale": ..., "c": {...}}]  far dressing such as a moon (drawn only)
LOOK_ABOUT = "see the comment above dress()"


def dress(items, look, notes):
    """Apply a layout's look to the items: model swaps, then part tints (an item's own "c" is kept)."""
    if not look: return
    name = lambda g: g.rsplit("/", 1)[-1][:-4]
    swaps = 0
    for it in items:
        g = it.get("glb")
        if not g or it.get("kind") == "creature": continue
        sw = look.get("swap", {}).get(name(g))
        if sw:
            it["glb"] = "res://assets/%s/%s.glb" % (sw["model"], sw["model"].rsplit("/", 1)[-1])
            if sw.get("scale", 1) != 1: it["scale"] = r1(it.get("scale", 1) * sw["scale"]) if it.get("scale", 1) != 1 else sw["scale"]
            swaps += 1
        t = look.get("tints", {}).get(name(it["glb"]))
        if t and "c" not in it: it["c"] = dict(t)
    if swaps:
        notes.append("look: %d models swapped (%s)" % (swaps, ", ".join("%s -> %s" % (k, v["model"]) for k, v in sorted(look.get("swap", {}).items()))))


def add_props(props, rooms, y_of, skin, items, notes, used):
    """Layout props -> record items on existing models; returns how many creatures (spawn spots) it placed."""
    n_spawn, lips = 0, 0
    for i, p in enumerate(props):
        k, t, rid = p.get("kind"), p.get("type"), p.get("room")
        if rid not in rooms: continue
        y, (x, z), yaw = y_of[rid], p["at"], p.get("yaw", 0)
        key = "%s:%s" % (k, t) if "%s:%s" % (k, t) in MODEL else k
        glb = ("res://assets/%s/%s.glb" % (MODEL[key], MODEL[key].split("/")[-1])).replace("<skin>", skin) if key in MODEL else None
        pid = "%s%d" % (k, i)
        if k == "spawn":
            name = CREATURE.get(t, "zombie")
            used.setdefault(t, name)
            items.append({"kind": "creature", "id": pid, "creature": name, "p": [x, r1(y + 0.1), z], "yaw": yaw})
            n_spawn += 1
        elif k == "platform":  # 2 x 2 m kit tiles, 0.6 m high each, stacked to h
            w = int(round(p["size"][0] / 2))
            for a in range(w):
                for b in range(w):
                    for lay_ in range(max(1, int(round(p["h"] / 0.6)))):
                        items.append({"glb": glb, "p": [x - w + 1 + 2 * a, r1(y + 0.6 * lay_), z - w + 1 + 2 * b]})
        elif k == "ramp":  # kit ramp rises 1 m over 2 m: scaled to the platform's height
            items.append({"glb": glb, "p": [x, r1(y + RAMP_LIFT), z], "yaw": yaw, "scale": r1(min(1.0, p["h"]))})
        elif k == "stairs":
            items.append({"glb": glb, "p": [x, y, z], "yaw": yaw})
            lips += p["h"] > 1.0
        elif k == "gap":
            pass  # the floor tiles are left out
        elif k == "hazard":
            items.append({"kind": "hazard", "id": pid, "glb": glb, "p": [x, y, z], "yaw": yaw})
        elif k == "pickup":
            items.append({"glb": glb, "id": pid, "p": [x, r1(y + 0.3), z], "take": True, "ghost": 1})
        elif k == "checkpoint":
            items.append({"glb": glb, "id": pid, "p": [x, y, z], "checkpoint": pid, "ghost": 1})
        elif k == "crate_stack":
            for lay_ in range(2):
                items.append({"glb": glb, "p": [x, r1(y + 0.84 * lay_), z], "yaw": yaw})
        elif glb:
            items.append({"glb": glb, "p": [x, y, z], "yaw": yaw})
    if any(p.get("kind") in ("crate", "crate_stack") for p in props):
        notes.append("crates: c_crate models, solid; no breakable kind in game/level_parts.json yet")
    if any(p.get("kind") == "gap" for p in props):
        notes.append("gaps: floor tiles left out (a fall); nothing below them yet")
    if lips:
        notes.append("%d stairs rise 1.0 m to a 1.2 m platform: a 0.2 m lip left" % lips)
    if n_spawn:
        notes.append("enemies from %d spawn props (zones not spread again); yaw as the layout's, model facing unverified" % n_spawn)
    return n_spawn


# ---------- the check ----------
def piece_glb(it, kinds):
    if "glb" in it: return it["glb"]
    k = kinds.get(it.get("kind", ""), {})
    if "base" in k: k = dict(kinds.get(k["base"], {}), **k)
    if it.get("kind") == "creature" or k.get("creature"):
        c = it.get("creature", k.get("creature", "zombie"))
        return "res://assets/enemies/%s/%s.glb" % (c, c)
    return k.get("glb")


def check(rec):
    probs = []
    lv = rec.get("level", rec)
    parts = json.load(open(os.path.join(ROOT, "game", "level_parts.json")))
    kinds = parts.get("kinds", {})
    creatures = json.load(open(os.path.join(ROOT, "game", "sandbox", "creatures.json"))).get("creatures", {})
    for k in lv:
        if k not in RECORD_KEYS: probs.append("record key '%s' is not one the engine reads" % k)
    for k in lv.get("saves", {}):
        if k not in SAVES_KEYS: probs.append("saves key '%s' unknown" % k)
    for k in lv.get("combat", {}):
        if k not in COMBAT_KEYS: probs.append("combat key '%s' unknown" % k)
    seen = set()
    floors = []
    for i, it in enumerate(lv.get("items", [])):
        for k in it:
            if k not in ITEM_KEYS: probs.append("item %d key '%s' is not one the engine reads" % (i, k))
        if "kind" in it and it["kind"] not in kinds: probs.append("item %d kind '%s' not in game/level_parts.json" % (i, it["kind"]))
        if it.get("kind") == "creature":
            c = it.get("creature", "zombie")
            if c not in creatures or creatures[c].get("behaviour") in ("dragon", "villager"):
                probs.append("item %d creature '%s' is not a walking-sim creature (game/sandbox/creatures.json)" % (i, c))
        g = piece_glb(it, kinds)
        if g:
            if g not in seen and not os.path.isfile(res(g)): probs.append("item %d model %s missing" % (i, g))
            seen.add(g)
        elif "s" not in it and it.get("kind") != "exit":
            probs.append("item %d has neither a model nor a box size" % i)
        p = it.get("p")
        if not (isinstance(p, list) and len(p) == 3):
            probs.append("item %d has no p" % i); continue
        if abs(p[0] - round(p[0])) > 1e-6 or abs(p[2] - round(p[2])) > 1e-6:
            probs.append("item %d at %s is off the 1 m grid" % (i, p))
        if g and "/kit_floor_" in g:
            sc = it.get("scale", 1)
            floors.append((p[0] - sc, p[0] + sc, p[2] - sc, p[2] + sc, p[1] + FLOOR_T * sc))
            if (p[0] - sc) % 2 or (p[2] - sc) % 2: probs.append("item %d floor tile off the 2 m grid" % i)
        if g and "/kit_wall_" in g and (p[0] % 1 or p[2] % 1 or (p[0] % 2 and p[2] % 2)):
            probs.append("item %d wall off the 2 m grid edges" % i)
    for name, pt in (("start", lv.get("start")), ("goal", lv.get("goal"))):
        if pt is None:
            if name == "start": probs.append("no start")
            continue
        if not any(a <= pt[0] <= b and c <= pt[2] <= d and abs(pt[1] - top) < 0.6 for a, b, c, d, top in floors):
            probs.append("%s %s is not on a floor" % (name, pt))
    return probs


def main(argv):
    if len(argv) >= 2 and argv[0] == "--check":
        probs = check(json.load(open(argv[1])))
        for p in probs: print(p)
        print("CHECK %s %s" % ("PASS" if not probs else "FAIL", argv[1]))
        return 1 if probs else 0
    if not argv:
        print(__doc__); return 2
    out = convert(json.load(open(argv[0])), argv[0])
    dst = argv[1] if len(argv) > 1 else os.path.join(ROOT, "library", "layouts", "levels", os.path.basename(argv[0]))
    os.makedirs(os.path.dirname(os.path.abspath(dst)), exist_ok=True)
    try:
        if json.load(open(dst)).get("hand"):  # levels.md: hand edits are kept; write elsewhere and merge
            print("%s is marked \"hand\": not overwritten; give another output path and merge" % dst); return 1
    except (OSError, ValueError):
        pass
    with open(dst, "w") as f:
        json.dump(out, f, indent=1)
    print("%s: %d items -> %s" % (argv[0], out["item_count"], dst))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
