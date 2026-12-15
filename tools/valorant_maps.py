"""Run A's maps for the "valorant" record (job C3 of run valorant-match-71207), each traced by hand from its layout sheet
assets/games/valorant/match/maps/<name>.png onto the 4 m grid, written as an editable level record
library/layouts/levels/valorant/<name>.json and spliced into the record's tactical "maps" rotation (as text).

The drawing is tools/tactical_record.py's (its legend, its route checks), plus the map features (tactical.h):
    'X' a breakable door (shots and hits open it for the round)   'G' a door on a switch   'S' its switch (the nearest G)
    'O' a rotating door leaf (two per map, paired; the nearest 'S' turns both, 2 s, loud; the second starts open)
    'T' 'Y' a teleporter pad, 't' 'y' its exit (one way)   'Z' 'z' a zip line's two ends   'q' a quiet-drop landing
Map keys: "chasm" (no filler: the open edge drops to a kill height), "split_spawn" (the attackers start in two groups).
Usage: python tools/valorant_maps.py [--write]   (without --write: the checks and the route numbers only)
"""
import json, os, sys
import tactical_record as tr

ROOT = tr.ROOT
OUT = os.path.join(ROOT, "library", "layouts", "levels", "valorant")
LV, PR = tr.LV, tr.PR
tr.cell_xz = lambda col, row, rows, cell=2: [col * cell + cell / 2, row * cell + cell / 2]  # level records sit at 0..size
tr.PASS |= set("STYtyZzq")
FEATURE_CH = "XGOSTYtyZzq"

PROPS = {"x": {"glb": LV % ("crate", "crate"), "scale": 1.25}, "b": {"glb": PR % ("crate_stack", "crate_stack"), "scale": 1.3},
         "o": {"glb": LV % ("barrel", "barrel")}}


def M(name, features, theme, rows, regions, **kw):
    m = {"name": name, "features": features, "skin": theme[0], "wall_c": theme[1], "floor": theme[2], "pad": theme[3],
         "filler": theme[4], "ledge": theme[5], "sky": theme[6], "ambient": theme[7], "sun": [-40, 60], "fog_range": [80, 160],
         "props": PROPS, "door": {"hp": 40, "c": theme[8]}, "high": 4.0, "cell": 4, "rows": rows, "regions": regions}
    m.update(kw)
    return m


def draw(w, h, rects, marks=(), walls=True):
    """The drawing from floor boxes (c0, r0, c1, r1, ch) and marks (c, r, text): every empty cell beside a drawn one is a
    smooth wall, so outlines need no hand-drawn walls."""
    g = [[" "] * w for _ in range(h)]
    for c0, r0, c1, r1, ch in rects:
        for r in range(r0, r1 + 1):
            for c in range(c0, c1 + 1): g[r][c] = ch
    for c, r, text in marks:
        for i, ch in enumerate(text): g[r][c + i] = ch
    out = [row[:] for row in g]
    for r in range(h):
        for c in range(w):
            if walls and g[r][c] == " " and any(0 <= r + dr < h and 0 <= c + dc < w and g[r + dr][c + dc] not in " #" for dr in (-1, 0, 1) for dc in (-1, 0, 1)):
                out[r][c] = "#"
    return ["".join(row) for row in out]


def turn_cw(rows, regions):
    """A drawing and its regions a quarter turn clockwise (north becomes east): cell (c, r) -> (H-1-r, c)."""
    H = len(rows)
    out = ["".join(rows[H - 1 - r][c] for r in range(H)) for c in range(len(rows[0]))]
    return out, [[n, H - 1 - r1, c0, H - 1 - r0, c1] for n, c0, r0, c1, r1 in regions]


SAND = ("stone", {"body": "#d8b48a"}, "#c8a47a", "stone", "#a8805a", "#e0c8a0", "#9cc8ec", "#f4e4cc", "#6a6e74")
MAPS = [
    # Asc3nt: A north west, B north east, defenders north, attackers south; a wide mid courtyard with the raised market
    # hall; each site's mid door on a wall switch (shootable too); breakable doors on the outer links
    M("Asc3nt", ["door-open", "switches", "destructible-props"], SAND, draw(36, 23, [
        (14, 1, 21, 3, "."), (3, 2, 13, 3, "."), (22, 2, 32, 3, "."), (4, 4, 11, 11, ","), (24, 4, 31, 11, ","),
        (13, 5, 22, 12, "."), (17, 4, 18, 4, "k"), (16, 7, 19, 7, "="), (5, 13, 9, 17, "."), (6, 12, 8, 12, "k"),
        (26, 13, 30, 17, "."), (27, 12, 29, 12, "k"), (16, 14, 19, 17, "."), (16, 13, 19, 13, "k"), (2, 18, 33, 18, "."),
        (2, 3, 2, 17, "."), (33, 3, 33, 17, "."), (14, 20, 21, 21, "."), (16, 19, 19, 19, "w")],
        [(12, 7, "G"), (23, 7, "G"), (13, 8, "S"), (22, 8, "S"), (17, 8, "^^"), (15, 10, "u"), (20, 10, "u"), (2, 10, "X"), (33, 10, "X"),
         (7, 7, "A"), (9, 9, "x"), (5, 6, "b"), (28, 7, "B"), (26, 9, "x"), (30, 6, "b"), (15, 2, "d.d.d"), (16, 3, "d.d"),
         (15, 20, "a.a.a"), (16, 21, "a.a")]),
      [["DEFENDER SPAWN", 14, 1, 21, 3], ["A HEAVEN", 3, 2, 13, 3], ["B HEAVEN", 22, 2, 32, 3], ["A SITE", 4, 4, 11, 11],
       ["MID MARKET", 13, 4, 22, 12], ["B SITE", 24, 4, 31, 11], ["A MAIN", 5, 12, 9, 17], ["MID BOTTOM", 16, 13, 19, 17],
       ["B MAIN", 26, 12, 30, 17], ["A LINK", 2, 3, 2, 17], ["B LINK", 33, 3, 33, 17], ["COURTYARD ROAD", 2, 18, 33, 18],
       ["ATTACKER SPAWN", 14, 19, 21, 21]]),
    # B1nd: B west, A east, no mid (the centre is solid); a short and a long lane to each site; two one-way pads: from A
    # short out to B long, from B short out to A long
    M("B1nd", ["map-teleporter"], ("stone", {"body": "#d6c08e"}, "#cdb284", "stone", "#9a7a52", "#c8a070", "#e8d8a8", "#f8ecd0", "#3a8a9a"),
      draw(36, 23, [
        (15, 1, 20, 3, "."), (4, 2, 14, 3, "."), (21, 2, 31, 3, "."), (4, 4, 11, 10, ","), (24, 4, 31, 10, ","),
        (2, 3, 2, 17, "."), (33, 3, 33, 17, "."), (3, 7, 3, 7, "k"), (32, 7, 32, 7, "k"),
        (8, 12, 12, 17, "."), (8, 11, 10, 11, "k"), (23, 12, 27, 17, "."), (25, 11, 27, 11, "k"),
        (2, 18, 33, 18, "."), (14, 20, 21, 21, "."), (16, 19, 19, 19, "w"), (12, 9, 23, 9, ".")],
        [(6, 6, "B"), (8, 8, "x"), (10, 5, "b"), (28, 6, "A"), (26, 8, "x"), (25, 5, "b"), (23, 14, "T"), (2, 12, "t"),
         (11, 15, "Y"), (33, 14, "y"), (17, 9, "u"), (6, 18, "u"), (15, 2, "d.d.d"), (16, 3, "d.d"), (15, 20, "a.a.a"), (16, 21, "a.a")]),
      [["DEFENDER SPAWN", 15, 1, 20, 3], ["B GARDEN", 4, 2, 14, 3], ["A LOBBY", 21, 2, 31, 3], ["B SITE", 4, 4, 11, 10],
       ["A SITE", 24, 4, 31, 10], ["B LONG", 2, 3, 3, 17], ["A LONG", 32, 3, 33, 17], ["B SHORT", 8, 11, 12, 17],
       ["A SHORT", 23, 11, 27, 17], ["HOOKAH HALL", 12, 9, 23, 9], ["MARKET ROW", 2, 18, 33, 18], ["ATTACKER SPAWN", 14, 19, 21, 21]]),
    # Hav3n: three sites in a row (A, B, C) behind the defenders' long corridor; a garage over the middle site; long
    # curving lanes to A and C from the attackers' yard; links from the garage to both lanes
    M("Hav3n", [], ("stone", {"body": "#b8a890"}, "#a89880", "stone", "#6a5a48", "#c0b098", "#a8c4e0", "#ece4d8", "#5a4a3a"),
      draw(40, 24, [
        (17, 1, 22, 2, "."), (4, 3, 35, 3, "."), (7, 4, 7, 4, "."), (19, 4, 20, 4, "."), (32, 4, 32, 4, "."),
        (4, 5, 11, 10, ","), (15, 5, 24, 10, ","), (28, 5, 35, 10, ","), (6, 11, 8, 11, "k"), (31, 11, 33, 11, "k"), (19, 11, 20, 12, "k"),
        (4, 12, 9, 18, "."), (30, 12, 35, 18, "."), (16, 13, 23, 17, "."), (19, 18, 20, 18, "."), (10, 15, 15, 15, "."), (24, 15, 29, 15, "."),
        (4, 19, 35, 19, "."), (16, 21, 23, 22, "."), (18, 20, 21, 20, "w")],
        [(7, 7, "A"), (5, 9, "x"), (10, 6, "b"), (19, 7, "B"), (16, 9, "x"), (23, 6, "b"), (31, 7, "C"), (29, 9, "x"), (34, 6, "b"),
         (17, 16, "o"), (22, 16, "o"), (19, 15, "u"), (6, 19, "u"), (17, 1, "d.d.d"), (18, 2, "d.d"), (17, 21, "a.a.a"), (18, 22, "a.a")]),
      [["DEFENDER SPAWN", 17, 1, 22, 2], ["BACK HALL", 4, 3, 35, 4], ["A SITE", 4, 5, 11, 10], ["B SITE", 15, 5, 24, 10],
       ["C SITE", 28, 5, 35, 10], ["A LONG", 4, 11, 9, 18], ["GARAGE", 16, 11, 23, 18], ["C LONG", 30, 11, 35, 18],
       ["A LINK", 10, 15, 15, 15], ["C LINK", 24, 15, 29, 15], ["ATTACKER YARD", 4, 19, 35, 19], ["ATTACKER SPAWN", 16, 20, 23, 22]]),
    # Spl1t: A west, B east, a narrow vertical mid; at each site a rope from the site floor up to the high ground above it
    M("Spl1t", ["ladder-climb"], ("metal", {}, "#8a8e96", "metal", "#3a3e48", "#9aa0aa", "#c0ccdc", "#e0e4ec", "#4a5260"),
      draw(36, 24, [
        (15, 1, 20, 3, "."), (6, 3, 14, 3, "."), (21, 3, 29, 3, "."), (6, 4, 6, 5, "."), (29, 4, 29, 5, "."),
        (4, 6, 12, 12, ","), (9, 5, 12, 5, "H"), (23, 6, 31, 12, ","), (23, 5, 26, 5, "H"),
        (17, 4, 18, 16, "."), (17, 13, 18, 13, "k"), (13, 9, 16, 9, "."), (19, 9, 22, 9, "."),
        (5, 14, 9, 18, "."), (6, 13, 8, 13, "k"), (26, 14, 30, 18, "."), (27, 13, 29, 13, "k"),
        (5, 19, 30, 19, "."), (17, 17, 18, 18, "."), (14, 21, 21, 22, "."), (16, 20, 19, 20, "w")],
        [(12, 6, "R"), (23, 6, "R"), (7, 9, "A"), (5, 11, "x"), (10, 11, "b"), (28, 9, "B"), (30, 11, "x"), (25, 11, "b"),
         (17, 7, "u"), (8, 19, "u"), (16, 2, "d.d.d"), (17, 1, "d.d"), (15, 21, "a.a.a"), (16, 22, "a.a")]),
      [["DEFENDER SPAWN", 15, 1, 20, 3], ["A BACK", 6, 3, 14, 5], ["B BACK", 21, 3, 29, 5], ["A HEAVEN", 9, 5, 12, 5],
       ["B HEAVEN", 23, 5, 26, 5], ["A SITE", 4, 6, 12, 12], ["B SITE", 23, 6, 31, 12], ["MID VENTS", 17, 4, 18, 18],
       ["A RAMPS", 5, 13, 9, 18], ["B ALLEY", 26, 13, 30, 18], ["A LINK", 13, 9, 16, 9], ["B LINK", 19, 9, 22, 9],
       ["ATTACKER YARD", 5, 19, 30, 19], ["ATTACKER SPAWN", 14, 20, 21, 22]]),
    # 1cebox: A west with a zip line across it, B east with ropes up two container stacks, mid kitchen between, the
    # container tube lane beside A
    M("1cebox", ["zip-lines", "ladder-climb"], ("snow", {}, "#c8d4dc", "metal", "#7a8a9c", "#a8b8c8", "#a8c0d8", "#d8e4f0", "#c8a030"),
      draw(38, 24, [
        (4, 1, 33, 3, "."), (7, 4, 9, 4, "."), (13, 4, 13, 4, "."), (17, 4, 20, 4, "."), (29, 4, 31, 4, "."),
        (2, 5, 11, 12, ","), (26, 5, 35, 12, ","), (13, 5, 13, 15, "."), (12, 8, 12, 8, "."), (14, 11, 14, 11, "."), (15, 5, 23, 15, "."),
        (24, 10, 25, 10, "."), (5, 13, 8, 13, "k"), (29, 13, 32, 13, "k"), (13, 12, 13, 12, "k"), (18, 16, 19, 16, "k"),
        (4, 14, 9, 17, "."), (28, 14, 33, 17, "."), (13, 17, 13, 17, "."), (18, 17, 19, 17, "."),
        (3, 18, 34, 18, "."), (13, 20, 24, 22, "."), (16, 19, 21, 19, "w"), (27, 7, 28, 7, "H"), (27, 11, 28, 11, "H")],
        [(3, 9, "Z"), (11, 9, "z"), (29, 7, "R"), (29, 11, "R"), (7, 6, "A"), (4, 11, "b"), (9, 11, "x"), (33, 9, "B"), (34, 6, "x"),
         (17, 8, "x"), (21, 12, "b"), (19, 7, "u"), (25, 18, "u"), (16, 2, "d.d.d"), (17, 3, "d.d"), (16, 21, "a.a.a"), (17, 22, "a.a")]),
      [["DEFENDER SPAWN", 4, 1, 33, 3], ["A SITE", 2, 5, 11, 12], ["TUBE", 12, 5, 14, 17], ["MID KITCHEN", 15, 4, 23, 17],
       ["YELLOW", 24, 10, 25, 10], ["B SITE", 26, 5, 35, 12], ["A MAIN", 4, 13, 9, 17], ["B MAIN", 28, 13, 33, 17],
       ["ATTACKER YARD", 3, 18, 34, 18], ["ATTACKER SPAWN", 13, 19, 24, 22]]),
    # Breez3: two very wide sites (B west, A east with the big pyramid), wide courtyards; the mid wood door on a switch cuts
    # the mid lane from the attackers' side
    M("Breez3", ["door-open", "switches"], ("stone", {"body": "#e8dcc0"}, "#e0d0b0", "stone", "#c8b490", "#d8c8a0", "#7cc8e8", "#fff4e0", "#8a5a2a"),
      draw(40, 24, [
        (17, 1, 22, 3, "."), (6, 3, 16, 3, "."), (23, 3, 33, 3, "."), (6, 4, 6, 4, "."), (29, 4, 29, 4, "."), (19, 4, 20, 5, "."),
        (3, 5, 12, 12, ","), (28, 5, 37, 12, ","), (31, 5, 35, 7, "H"), (14, 6, 25, 12, "."), (13, 9, 13, 9, "."), (26, 10, 27, 10, "."),
        (19, 14, 19, 18, "."), (5, 13, 8, 13, "k"), (31, 13, 32, 13, "k"), (5, 14, 8, 18, "."), (30, 14, 33, 18, "."),
        (4, 19, 36, 19, "."), (16, 21, 23, 22, "."), (18, 20, 21, 20, "w")],
        [(19, 13, "G"), (18, 12, "S"), (7, 8, "B"), (4, 6, "b"), (10, 11, "x"), (32, 10, "A"), (29, 11, "x"), (36, 11, "b"),
         (16, 8, "x"), (23, 8, "x"), (21, 10, "u"), (10, 19, "u"), (17, 2, "d.d.d"), (18, 1, "d.d"), (17, 21, "a.a.a"), (18, 22, "a.a")]),
      [["DEFENDER SPAWN", 17, 1, 22, 3], ["B BACK", 6, 3, 16, 4], ["A BACK", 23, 3, 33, 4], ["B SITE", 3, 5, 12, 12],
       ["A PYRAMID", 31, 5, 35, 7], ["A SITE", 28, 5, 37, 12], ["MID", 13, 4, 27, 12], ["MID WOOD", 19, 13, 19, 18],
       ["B HALL", 5, 13, 8, 18], ["A CAVE", 30, 13, 33, 18], ["ATTACKER YARD", 4, 19, 36, 19], ["ATTACKER SPAWN", 16, 20, 23, 22]]),
    # Fractur3: A north and B south of the defenders' middle; the attackers start split, west and east, joined by the
    # zip line tunnel along the south edge; every site is reached from both halves
    M("Fractur3", ["zip-lines", "split-attacker-spawn"], ("metal", {}, "#6e747c", "metal", "#2a2e36", "#8a9098", "#202838", "#c8ccd8", "#c84a20"),
      draw(40, 24, [
        (15, 1, 24, 5, ","), (7, 3, 13, 3, "."), (14, 3, 14, 3, "k"), (26, 3, 32, 3, "."), (25, 3, 25, 3, "k"),
        (2, 3, 6, 12, "."), (33, 3, 37, 12, "."), (7, 10, 32, 11, "."), (17, 7, 22, 8, "."), (19, 9, 20, 9, "."),
        (9, 12, 10, 16, "."), (9, 17, 13, 17, "."), (14, 17, 14, 17, "k"), (29, 12, 30, 16, "."), (26, 17, 30, 17, "."), (25, 17, 25, 17, "k"),
        (15, 15, 24, 19, ","), (3, 13, 5, 13, "w"), (34, 13, 36, 13, "w"), (2, 14, 6, 16, "."), (33, 14, 37, 16, "."),
        (4, 17, 4, 20, "."), (35, 17, 35, 20, "."), (4, 21, 35, 21, ".")],
        [(5, 21, "Z"), (34, 21, "z"), (19, 3, "A"), (16, 2, "x"), (23, 4, "b"), (19, 17, "B"), (16, 18, "b"), (23, 16, "x"),
         (12, 10, "u"), (27, 11, "u"), (17, 7, "d.d.d"), (18, 8, "d.d"), (2, 15, "a.a.a"), (34, 15, "a.a")]),
      [["A SITE", 15, 1, 24, 5], ["A WEST DOOR", 7, 3, 14, 3], ["A EAST DOOR", 25, 3, 32, 3], ["WEST HALF", 2, 3, 6, 12],
       ["EAST HALF", 33, 3, 37, 12], ["MID BRIDGE", 7, 9, 32, 11], ["DEFENDER SPAWN", 17, 7, 22, 8], ["B WEST ARCADE", 9, 12, 14, 17],
       ["B EAST ARCADE", 25, 12, 30, 17], ["B SITE", 15, 15, 24, 19], ["WEST SPAWN", 2, 13, 6, 16], ["EAST SPAWN", 33, 13, 37, 16],
       ["ZIP TUNNEL", 4, 17, 35, 21]], split_spawn=True),
    # Pear1: attackers west, defenders east along the long mid street; A north and B south of the central plaza; art
    # street lanes round each side. The attackers' room opens east straight onto the street (its sheet; a column barrier).
    M("Pear1", [], ("stone", {"body": "#d0b8a0"}, "#b89c84", "stone", "#7a5e4a", "#c8a890", "#88b8e0", "#f0e0d0", "#5a3a2a"),
      draw(40, 23, [
        (7, 10, 33, 11, "."), (34, 7, 38, 14, "."), (16, 1, 23, 5, ","), (16, 16, 23, 20, ","),
        (19, 7, 20, 9, "."), (19, 6, 20, 6, "k"), (19, 12, 20, 14, "."), (19, 15, 20, 15, "k"),
        (7, 3, 8, 9, "."), (9, 3, 14, 3, "."), (15, 3, 15, 3, "k"), (7, 13, 8, 18, "."), (9, 18, 14, 18, "."), (15, 18, 15, 18, "k"),
        (31, 3, 32, 9, "."), (24, 3, 30, 3, "."), (31, 12, 32, 18, "."), (24, 18, 30, 18, "."),
        (1, 8, 5, 13, "."), (6, 10, 6, 11, "w")],
        [(19, 3, "A"), (17, 2, "x"), (22, 4, "b"), (19, 18, "B"), (17, 17, "b"), (22, 19, "x"), (12, 10, "o"), (26, 11, "o"),
         (14, 11, "u"), (28, 10, "u"), (34, 9, "d.d.d"), (35, 12, "d.d"), (1, 9, "a.a.a"), (2, 12, "a.a")]),
      [["ATTACKER SPAWN", 1, 8, 5, 13], ["MID STREET", 6, 10, 33, 11], ["DEFENDER SPAWN", 34, 7, 38, 14], ["A SITE", 16, 1, 23, 5],
       ["B SITE", 16, 16, 23, 20], ["MID PLAZA", 19, 6, 20, 15], ["A ART", 7, 3, 15, 9], ["B ART", 7, 12, 15, 18],
       ["A LINK", 24, 3, 32, 9], ["B LINK", 24, 12, 32, 18]]),
    # L0tus: three sites (A, B, C) behind the defenders' hall; two rotating stone doors, each turning between the mid link
    # and a flank shortcut on its side; a breakable wall seals A's west entrance; a marked ledge drops silently into B
    M("L0tus", ["rotating-door", "destructible-props", "silent-drop"], ("stone", {"body": "#9aa890"}, "#8a9478", "stone", "#4a5a40", "#a0a888", "#8cc0b0", "#e0ecd8", "#6a6458"),
      draw(40, 24, [
        (16, 1, 23, 2, "."), (1, 3, 38, 3, "."), (6, 4, 6, 4, "."), (19, 4, 20, 4, "."), (33, 4, 33, 4, "."), (26, 4, 26, 5, "."),
        (3, 5, 10, 12, ","), (16, 5, 23, 11, ","), (29, 5, 36, 12, ","), (19, 12, 20, 12, "k"), (5, 13, 7, 13, "k"), (32, 13, 34, 13, "k"),
        (14, 13, 25, 17, "."), (11, 13, 13, 13, "."), (26, 13, 28, 13, "."), (9, 17, 13, 17, "."), (26, 17, 30, 17, "."),
        (4, 14, 8, 18, "."), (31, 14, 35, 18, "."), (1, 4, 1, 18, "."), (1, 18, 38, 18, "."), (38, 4, 38, 17, "."),
        (16, 20, 23, 22, "."), (18, 19, 21, 19, "w")],
        [(12, 13, "O"), (11, 17, "O"), (27, 13, "O"), (28, 17, "O"), (13, 14, "S"), (26, 14, "S"), (2, 8, "X"), (25, 5, "<"), (24, 5, "="),
         (23, 5, "q"), (6, 8, "A"), (4, 10, "x"), (9, 6, "b"), (19, 8, "B"), (17, 10, "x"), (22, 7, "b"), (32, 8, "C"), (30, 10, "x"), (35, 6, "b"),
         (16, 15, "u"), (23, 15, "u"), (17, 1, "d.d.d"), (18, 2, "d.d"), (17, 21, "a.a.a"), (18, 22, "a.a")]),
      [["DEFENDER SPAWN", 16, 1, 23, 2], ["TEMPLE HALL", 1, 3, 38, 4], ["A SITE", 3, 5, 10, 12], ["B SITE", 16, 5, 23, 11],
       ["B DROP", 24, 4, 26, 5], ["C SITE", 29, 5, 36, 12], ["MID", 11, 12, 28, 17], ["A MAIN", 4, 13, 10, 18], ["C MAIN", 29, 13, 35, 18],
       ["A WALL", 1, 4, 2, 17], ["C WATERFALL", 38, 4, 38, 17], ["ATTACKER ROAD", 1, 18, 38, 18], ["ATTACKER SPAWN", 16, 19, 23, 22]]),
    # Sunse7: A west, B east, the mid market between; the mid door on its switch at the defenders' corridor; a breakable
    # door between mid and A; street lanes and B's long elbow from the attackers' road
    M("Sunse7", ["door-open", "switches", "destructible-props"], ("stone", {"body": "#e0b890"}, "#c89870", "stone", "#8a5a40", "#d8a880", "#f0a870", "#ffe0c8", "#4a6a8a"),
      draw(40, 24, [
        (17, 1, 22, 2, "."), (6, 3, 33, 3, "."), (19, 4, 19, 6, "."), (20, 5, 20, 6, "."), (6, 4, 6, 7, "."), (34, 3, 34, 6, "."),
        (3, 8, 10, 13, ","), (31, 7, 37, 13, ","), (14, 8, 25, 14, "."), (11, 11, 11, 11, "."), (13, 11, 13, 11, "."), (26, 12, 30, 12, "."),
        (5, 14, 7, 14, "k"), (4, 15, 8, 18, "."), (33, 14, 35, 14, "k"), (32, 15, 36, 18, "."), (19, 15, 20, 18, "."), (19, 15, 20, 15, "k"),
        (4, 19, 36, 19, "."), (16, 21, 23, 22, "."), (18, 20, 21, 20, "w")],
        [(19, 7, "G"), (20, 6, "S"), (12, 11, "X"), (6, 10, "A"), (4, 12, "x"), (9, 9, "b"), (34, 10, "B"), (32, 12, "x"), (36, 8, "b"),
         (16, 10, "x"), (23, 12, "b"), (17, 13, "u"), (27, 19, "u"), (17, 1, "d.d.d"), (18, 2, "d.d"), (17, 21, "a.a.a"), (18, 22, "a.a")]),
      [["DEFENDER SPAWN", 17, 1, 22, 2], ["TOP STREET", 6, 3, 34, 7], ["A SITE", 3, 8, 10, 13], ["MID MARKET", 11, 8, 25, 14],
       ["B ELBOW", 26, 12, 30, 12], ["B SITE", 31, 7, 37, 13], ["A LOBBY", 4, 14, 8, 18], ["MID TOURS", 19, 15, 20, 18],
       ["B MAIN", 32, 14, 36, 18], ["ATTACKER ROAD", 4, 19, 36, 19], ["ATTACKER SPAWN", 16, 20, 23, 22]]),
    # Abys: no outer walls: every edge drops into the chasm (below it a seat dies); a narrow bridge with a door on a switch
    # to A, an open bridge to B, the mid catwalk sealed by a breakable door. Drawn with the spawns south and north, then
    # turned a quarter clockwise to its sheet (attackers west, defenders east, A north, B south; C7: column buy barriers)
    M("Abys", ["fall-off-map-death", "door-open", "destructible-props"], ("metal", {}, "#4a4e58", "metal", "#101218", "#5a5e68", "#1a1e2a", "#a8b0c8", "#7a8aa0"),
      *turn_cw(draw(38, 24, [
        (16, 1, 21, 2, "."), (5, 3, 32, 3, "."), (7, 4, 7, 4, "."), (30, 4, 30, 4, "."),
        (3, 5, 11, 11, ","), (26, 5, 34, 11, ","), (18, 4, 18, 17, "."), (12, 8, 17, 8, "."), (19, 8, 25, 8, "."), (15, 9, 15, 9, "."),
        (6, 12, 8, 12, "k"), (29, 12, 31, 12, "k"), (5, 13, 9, 17, "."), (28, 13, 32, 17, "."), (18, 14, 18, 14, "k"), (24, 8, 24, 8, "k"),
        (5, 18, 32, 18, "."), (15, 20, 22, 22, "."), (17, 19, 20, 19, "w")],
        [(14, 8, "G"), (15, 9, "S"), (18, 12, "X"), (7, 8, "A"), (4, 10, "x"), (10, 6, "b"), (30, 8, "B"), (27, 10, "x"), (33, 6, "b"),
         (12, 18, "u"), (25, 18, "u"), (16, 1, "d.d.d"), (17, 2, "d.d"), (16, 21, "a.a.a"), (17, 22, "a.a")], walls=False),
      [["DEFENDER SPAWN", 16, 1, 21, 2], ["EAST LEDGE", 5, 3, 32, 4], ["A SITE", 3, 5, 11, 11], ["B SITE", 26, 5, 34, 11],
       ["A BRIDGE", 12, 8, 17, 9], ["B BRIDGE", 19, 8, 25, 8], ["MID CATWALK", 18, 4, 18, 17], ["A MAIN", 5, 12, 9, 17],
       ["B MAIN", 28, 12, 32, 17], ["WEST LEDGE", 5, 18, 32, 18], ["ATTACKER SPAWN", 15, 19, 22, 22]]), chasm=True),
    # C0rrode: a ruined coastal fortress: A west, B east, a big mid courtyard between; the wide main lane to A and the
    # narrow pipe corridor to B from the attackers' yard
    M("C0rrode", [], ("stone", {"body": "#8a8478"}, "#7a7468", "metal", "#4a4038", "#9a8a70", "#90b0c0", "#e0dcd0", "#7a4a2a"),
      draw(38, 24, [
        (16, 1, 21, 3, "."), (7, 4, 30, 5, "."), (7, 6, 8, 6, "."), (29, 6, 30, 6, "."), (17, 6, 20, 6, "."),
        (3, 7, 10, 12, ","), (28, 7, 35, 12, ","), (13, 7, 24, 14, "."), (11, 10, 11, 10, "."), (12, 10, 12, 10, "k"),
        (25, 10, 25, 10, "k"), (26, 10, 27, 10, "."), (5, 13, 8, 13, "k"), (4, 14, 9, 18, "."), (33, 13, 33, 13, "k"), (33, 14, 33, 18, "."),
        (18, 15, 19, 15, "k"), (18, 16, 19, 18, "."), (4, 19, 33, 19, "."), (15, 21, 22, 22, "."), (17, 20, 20, 20, "w")],
        [(6, 9, "A"), (4, 11, "x"), (9, 8, "b"), (31, 9, "B"), (29, 11, "x"), (34, 8, "b"), (15, 9, "x"), (22, 12, "b"),
         (16, 13, "u"), (25, 19, "u"), (16, 2, "d.d.d"), (17, 1, "d.d"), (16, 21, "a.a.a"), (17, 22, "a.a")]),
      [["DEFENDER SPAWN", 16, 1, 21, 3], ["RAMPARTS", 7, 4, 30, 6], ["A SITE", 3, 7, 10, 12], ["MID COURTYARD", 11, 7, 27, 15],
       ["B SITE", 28, 7, 35, 12], ["A MAIN", 4, 13, 9, 18], ["PIPES", 33, 13, 33, 18], ["MID GATE", 18, 15, 19, 18],
       ["ATTACKER YARD", 4, 19, 33, 19], ["ATTACKER SPAWN", 15, 20, 22, 22]]),
]


def remap(m):
    """The feature cells read as floor for tactical_record (its 'D' for every kind of door), then the features listed."""
    rows = tr.pad(m["rows"])
    cells = {ch: [(c, r) for r, row in enumerate(rows) for c, x in enumerate(row) if x == ch] for ch in FEATURE_CH}
    doors = [(c, r, rows[r][c]) for r, row in enumerate(rows) for c, x in enumerate(row) if x in "XGO"]  # build_map's door order
    plain = [row.translate(str.maketrans({"X": "D", "G": "D", "O": "D", **{ch: "." for ch in "STYtyZzq"}})) for row in rows]
    return dict(m, rows=plain), rows, cells, doors


def build(m):
    mm, rows, cells, doors = remap(m)
    out = tr.build_map(mm)
    W, H = out["size"]
    C = m["cell"]
    out["rows"] = rows  # the drawing as traced (features included)
    xz = lambda cr: tr.cell_xz(cr[0], cr[1], rows, C)
    at3 = lambda cr, y=0.1: [xz(cr)[0], y, xz(cr)[1]]
    if m.get("chasm"):  # no filler and no full ground: one floor slab per run of drawn cells; below fall_y a seat dies
        items = [it for it in out["items"] if not (("s" in it) and "glb" not in it and it["c"] in (m["filler"], m["floor"]) and it["p"][1] <= 3.2)]
        for r, row in enumerate(rows):
            c = 0
            while c < len(row):
                if row[c] == " ": c += 1; continue
                e = c
                while e < len(row) and row[e] != " ": e += 1
                x0, z = xz((c, r))
                items.insert(0, {"p": [x0 - C / 2 + (e - c) * C / 2, -0.25, z], "s": [(e - c) * C, 0.5, C], "c": m["floor"]})
                c = e
        out["items"], out["fall_y"] = items, -6
    else:
        out["items"][0]["p"] = [W / 2, -0.25, H / 2]  # the ground under the whole drawing
    sw = cells["S"]
    for d, (c, r, ch) in zip(out.get("doors", []), doors):
        if ch == "X": continue
        s = min(sw, key=lambda p: abs(p[0] - c) + abs(p[1] - r))
        d["switch"] = at3(s, 0)
        if ch == "O": d["turn_s"] = 2
    leaves = [i for i, (_, _, ch) in enumerate(doors) if ch == "O"]
    while len(leaves) > 1:  # each leaf with its nearest other leaf; the second of a pair starts open
        a = leaves.pop(0)
        b = min(leaves, key=lambda j: abs(doors[j][0] - doors[a][0]) + abs(doors[j][1] - doors[a][1]))
        leaves.remove(b)
        out["doors"][a]["pair"], out["doors"][b]["pair"], out["doors"][b]["open"] = b, a, True
    pads = [{"from": at3(f), "to": at3(t)} for k, e in (("T", "t"), ("Y", "y")) for f, t in zip(cells[k], cells[e])]
    if pads: out["pads"] = pads
    if cells["Z"] and cells["z"]:
        out.setdefault("ropes", []).append({"zip": True, "foot": at3(cells["Z"][0], 0), "top": at3(cells["z"][0], 0), "speed": 8,
                                            "at": xz(cells["Z"][0])})
    if cells["q"]: out["quiet_drops"] = [{"at": at3(q, 0), "r": 3} for q in cells["q"]]
    if m.get("split_spawn"): out["split_spawn"] = True
    out["features"] = m["features"]
    return out


def level(out, m):
    items = out.pop("items")
    W, H = out["size"]
    for team in out["spawns"]:  # standing on the ground's top (the checks' walkable: the floor within 4 cm)
        for p in team: p[1] = 0
    for o in out["orbs"]: o[1] = 0
    return {"source": {"image": "assets/games/valorant/match/maps/%s.png" % m["name"].lower(), "traced_by": "tools/valorant_maps.py",
                       "games": ["valorant"]},
            "level": {"title": out["name"], "start": out["spawns"][0][0], "edit_grid": {"size": [W, 8, H], "step": 1},
                      "items": items, "tactical": {"maps": [out]}}}


def splice(names):
    """The record's rotation: Layout k+1 replaced by traced map k, as text (no re-dump of prompts.json); Layout 01 stays
    first (the C1 and C2 checks' fixture map)."""
    path = os.path.join(ROOT, "library", "prompts.json")
    with open(path, encoding="utf-8", newline="") as f: text = f.read()  # its own line ends kept
    lib = json.loads(text)
    maps = lib["game"]["valorant"]["tactical"]["maps"]
    for i, n in enumerate(names):
        old = maps[i + 1]
        new = {"level_file": "res://library/layouts/levels/valorant/%s.json" % n.lower(), "name": n}
        a = '"name": "%s"' % old["name"]
        assert text.count('"level_file": "%s"' % old["level_file"]) == 1, old
        text = text.replace('"level_file": "%s"' % old["level_file"], '"level_file": "%s"' % new["level_file"], 1)
        k = text.index('"level_file": "%s"' % new["level_file"])
        j = text.index(a, k)
        text = text[:j] + '"name": "%s"' % n + text[j + len(a):]
    json.loads(text)  # still one json
    with open(path, "w", encoding="utf-8", newline="") as f: f.write(text)


if __name__ == "__main__":
    done = []
    for m in MAPS:
        out = build(m)
        numbers, times = out.pop("_numbers")
        for s, cell, a, d, ratio, _ in numbers:
            print("%s site %s: choke %s, attackers %d steps, defenders %d (ratio %.2f)" % (m["name"], s, cell, a, d, ratio))
        print("%s: %d x %d m, %d items, doors %d, ropes %d, pads %d, seconds %s" % (m["name"], out["size"][0], out["size"][1], len(out["items"]),
              len(out.get("doors", [])), len(out.get("ropes", [])), len(out.get("pads", [])), times))
        assert len(out["spawns"][0]) == 5 and len(out["spawns"][1]) == 5 and out["barriers"] and out["orbs"], "5 + 5 spawns, barriers, orbs"
        if "--write" in sys.argv:
            os.makedirs(OUT, exist_ok=True)
            with open(os.path.join(OUT, m["name"].lower() + ".json"), "w", encoding="utf-8") as f:
                json.dump(level(out, m), f, indent="\t", ensure_ascii=False)
                f.write("\n")
        done.append(m["name"])
    if "--write" in sys.argv:
        splice(done)
        print("rotation:", done)
