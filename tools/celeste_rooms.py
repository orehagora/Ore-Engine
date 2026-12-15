import json
import sys

SOLID = "#"
KEY_DEFAULT = {"#": "ground", "=": "thin platform", "^": "spikes", "o": "refill crystal", "B": "bumper", "F": "feather", "J": "spring", "k": "key", " ": "air", ".": "air"}
PIECES = {"dream_block", "crush_block", "platform", "wind_zone", "state_switch", "state_block", "switch", "key", "locked_door", "door",
          "spring", "bumper", "feather", "refill_crystal", "hazard", "creature", "berry", "crumble"}
VERBS = {"walk", "jump", "dash", "climb"}
OPPOSITE = {"right": "left", "left": "right", "up": "down", "down": "up"}


def load(path):
    with open(path, encoding="utf-8") as f:
        doc = json.load(f)
    ch = doc.get("level", {}).get("chapter") or doc.get("chapter")
    if not isinstance(ch, dict):
        raise SystemExit(f"{path}: no level.chapter object")
    return ch


def cell(room, size, col, row):
    return room["at"][0] + col, room["at"][1] + size[1] - 1 - row


def opening(room, size, edge, span):
    w, h = size
    cells = []
    for k in range(span[0], span[1] + 1):
        if edge in ("left", "right"):
            cells.append((0 if edge == "left" else w - 1, k))
        else:
            cells.append((k, 0 if edge == "up" else h - 1))
    return cells


def free(room, col, row):
    line = room["rows"][row]
    return col >= len(line) or line[col] in " ."


def check(ch):
    errs = []
    size = ch.get("room_size", [32, 24])
    w, h = size
    key = dict(KEY_DEFAULT)
    key.update({k: v.get("kind", "custom") for k, v in ch.get("key", {}).items()})
    rooms = ch.get("rooms", [])
    if not rooms:
        errs.append("chapter has no rooms")
    ids = set()
    for i, r in enumerate(rooms):
        rid = r.get("id", f"#{i}")
        where = f"room {rid}"
        if rid in ids:
            errs.append(f"{where}: id used twice")
        ids.add(rid)
        at = r.get("at")
        if not (isinstance(at, list) and len(at) == 2 and all(isinstance(v, int) for v in at)):
            errs.append(f"{where}: at must be [x, y] whole tiles")
            continue
        if at[1] < 0:
            errs.append(f"{where}: at y below 0 (the world's fall line is y -8)")
        rows = r.get("rows", [])
        if len(rows) != h:
            errs.append(f"{where}: {len(rows)} rows, needs {h}")
        for n, line in enumerate(rows):
            if len(line) != w:
                errs.append(f"{where}: row {n} is {len(line)} wide, needs {w}")
            for c in set(line):
                if c not in key:
                    errs.append(f"{where}: row {n} has '{c}', not in the key")
        if len(rows) != h or any(len(x) != w for x in rows):
            continue
        entry = r.get("entry", {})
        ea = entry.get("at")
        if not (isinstance(ea, list) and len(ea) == 2):
            errs.append(f"{where}: entry.at missing")
        else:
            c, rr = ea
            if not (0 <= c < w and 0 <= rr < h - 1):
                errs.append(f"{where}: entry {ea} outside the room")
            elif not (free(r, c, rr) and free(r, c, rr - 1)):
                errs.append(f"{where}: entry {ea} is not two free cells high")
            elif free(r, c, rr + 1) and not r.get("entry", {}).get("air"):
                errs.append(f"{where}: entry {ea} has no floor under it (set entry.air to allow)")
        for n, p in enumerate(r.get("pieces", [])):
            kind = p.get("kind")
            if kind not in PIECES:
                errs.append(f"{where}: piece {n} kind '{kind}' unknown")
            pa, ps = p.get("at"), p.get("size", [1, 1])
            if not (isinstance(pa, list) and len(pa) == 2 and 0 <= pa[0] < w and 0 <= pa[1] < h):
                errs.append(f"{where}: piece {n} ({kind}) at {pa} outside the room")
            elif pa[0] + ps[0] > w or pa[1] + ps[1] > h:
                errs.append(f"{where}: piece {n} ({kind}) runs past the room edge")
            if kind in ("crush_block", "platform") and not (isinstance(p.get("to"), list) and len(p["to"]) == 2):
                errs.append(f"{where}: piece {n} ({kind}) needs to [dx, dy]")
            if kind == "wind_zone" and not (isinstance(p.get("push"), list) and len(p["push"]) == 2):
                errs.append(f"{where}: piece {n} wind_zone needs push [x, y]")
        for n, leg in enumerate(r.get("route", [])):
            if leg.get("do", "walk") not in VERBS:
                errs.append(f"{where}: route step {n} do '{leg.get('do')}' unknown")
            t = leg.get("to")
            if not (isinstance(t, list) and len(t) == 2 and 0 <= t[0] < w and 0 <= t[1] < h):
                errs.append(f"{where}: route step {n} to {t} outside the room")
        ex = r.get("exit", {})
        last = i == len(rooms) - 1
        if last:
            fl = r.get("flag")
            if not (isinstance(fl, list) and len(fl) == 2):
                errs.append(f"{where}: the last room needs a flag [col, row]")
            continue
        edge, span = ex.get("edge"), ex.get("span")
        if edge not in OPPOSITE or not (isinstance(span, list) and len(span) == 2 and span[0] <= span[1]):
            errs.append(f"{where}: exit needs edge left/right/up/down and span [first, last]")
            continue
        nxt = rooms[i + 1]
        nat = nxt.get("at", [0, 0])
        want = {"right": (at[0] + w, None), "left": (at[0] - w, None), "up": (None, at[1] + h), "down": (None, at[1] - h)}[edge]
        if (want[0] is not None and nat[0] != want[0]) or (want[1] is not None and nat[1] != want[1]):
            errs.append(f"{where}: exit {edge} but room {nxt.get('id')} is at {nat}, not beside it")
            continue
        if nxt.get("entry", {}).get("edge") != OPPOSITE[edge]:
            errs.append(f"room {nxt.get('id')}: entry edge should be {OPPOSITE[edge]} to match {rid}'s exit")
        mine = opening(r, size, edge, span)
        blocked = [x for x in mine if not free(r, *x)]
        if blocked:
            errs.append(f"{where}: exit {edge} cells {blocked} are not free")
        shared = 0
        for col, row in mine:
            wx, wy = cell(r, size, col, row)
            if edge in ("left", "right"):
                ncol, nrow = (w - 1 if edge == "left" else 0), nxt["at"][1] + h - 1 - wy
            else:
                ncol, nrow = wx - nxt["at"][0], (h - 1 if edge == "up" else 0)
            if 0 <= ncol < w and 0 <= nrow < h and len(nxt.get("rows", [])) == h and free(nxt, ncol, nrow):
                shared += 1
        if shared < 2:
            errs.append(f"{where}: exit {edge} does not line up with an opening in {nxt.get('id')} ({shared} shared free cells, needs 2)")
    return errs


def show(ch):
    w, h = ch.get("room_size", [32, 24])
    for r in ch.get("rooms", []):
        g = [list(x) for x in r.get("rows", [])]
        marks = []
        if isinstance(r.get("entry", {}).get("at"), list):
            marks.append((r["entry"]["at"], "S"))
        if isinstance(r.get("flag"), list):
            marks.append((r["flag"], "P"))
        for p in r.get("pieces", []):
            pa, ps = p.get("at", [0, 0]), p.get("size", [1, 1])
            ch_ = {"dream_block": "D", "crush_block": "C", "wind_zone": "~", "platform": "M", "berry": "b", "creature": "e"}.get(p.get("kind"), "?")
            for dy in range(ps[1]):
                for dx in range(ps[0]):
                    marks.append(([pa[0] + dx, pa[1] + dy], ch_))
        for n, leg in enumerate(r.get("route", [])):
            marks.append((leg.get("to", [0, 0]), str((n + 1) % 10)))
        for (c, rr), m in marks:
            if 0 <= rr < len(g) and 0 <= c < len(g[rr]):
                g[rr][c] = m
        print(f"room {r.get('id')} at {r.get('at')} (S entry, P flag, D dream, C crush, ~ wind, M moving, b berry, e enemy, digits route)")
        print("+" + "-" * w + "+")
        for line in g:
            print("|" + "".join(line).ljust(w) + "|")
        print("+" + "-" * w + "+")


def main():
    if len(sys.argv) != 2:
        raise SystemExit("usage: python tools/celeste_rooms.py <chapter file>")
    ch = load(sys.argv[1])
    show(ch)
    errs = check(ch)
    for e in errs:
        print("ERROR " + e)
    print(f"RESULT {'FAIL' if errs else 'PASS'} {len(ch.get('rooms', []))} rooms, {len(errs)} problems")
    sys.exit(1 if errs else 0)


assert not check({"room_size": [3, 3], "rooms": [{"id": "x", "at": [0, 0], "rows": ["   ", "   ", "###"], "entry": {"edge": "start", "at": [1, 1]}, "flag": [2, 1]}]})
assert check({"room_size": [3, 3], "rooms": [{"id": "x", "at": [0, 0], "rows": ["   ", "###"], "entry": {"at": [1, 1]}}]})

if __name__ == "__main__":
    main()
