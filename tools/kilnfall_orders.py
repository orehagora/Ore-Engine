"""Kilnfall orders: writes assets/games/kilnfall/orders.json from the order tables below
(they came from the old build brief, deleted 7 Dec 2026). Run: python tools/kilnfall_orders.py
It asserts what the brief asks: every mould's cell count and no full row, the mirror rule (odd n), the slot map, every
order's numbers equal to the 7.3 table, the ember positions of 7.2, and a Plank in the first 3 pieces of a Chimney order
(seed bumped if not, with the engine's own deal: gridboard.cpp make/refill; gridboard_checks GB08 checks one deal)."""
import json, math, os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "assets", "games", "kilnfall", "orders.json")
MOULDS = [  # index order of 7.1; top row first, '#' tile, '.' empty, unmirrored
    ("seams", ["..########", "########..", "..########", "########.."], 32),
    ("chimney", ["####.#####"] * 6, 54),
    ("flat_rubble", ["##.#######", "######.###", "####.#####"], 27),
    ("staircase", ["##........", "####......", "######....", "########..", "#########."], 29),
    ("bowl", ["#........#", "##......##", "###....###", "####..####"], 20),
    ("pillars", ["..#..#..#."] * 6, 18)]
# 7.3 as written: order -> (limit, 2 stars, 3 stars, pmin or None); timer orders in seconds, flash orders in rows
TABLE = {"1.1": (17, 13, 8, 6), "1.2": (17, 13, 8, 6), "1.3": (22, 17, 11, 1), "1.4": (45, 33, 22, 8), "1.5": (24, 18, 12, 10),
         "2.1": (23, 19, 14, 11), "2.2": (23, 17, 11, 2), "2.3": (56, 42, 28, 13), "2.4": (3, 4, 5, None), "2.5": (21, 16, 10, 4),
         "3.1": (27, 25, 22, 18), "3.2": (24, 18, 12, 7), "3.3": (63, 47, 31, 15), "3.4": (4, 5, 6, None), "3.5": (27, 22, 17, 14),
         "4.1": (31, 30, 28, 23), "4.2": (25, 19, 12, 2), "4.3": (66, 49, 33, 14), "4.4": (4, 5, 6, None), "4.5": (33, 27, 20, 16),
         "5.1": (34, 32, 30, 25), "5.2": (27, 20, 13, 1), "5.3": (65, 48, 32, 26), "5.4": (5, 6, 7, None), "5.5": (39, 33, 26, 21),
         "6.1": (36, 33, 29, 24), "6.2": (28, 21, 14, 1), "6.3": (60, 49, 38, 31), "6.4": (5, 6, 7, None), "6.5": (45, 37, 29, 24)}
EMBERS = {"1.3": {1: [0, 2, 6, 8]}, "2.2": {1: [0, 2, 6, 8], 2: [8]}, "3.2": {1: [5], 2: [2, 8], 3: [5], 4: [2, 8]},
          "4.2": {1: [2, 4, 6, 8], 2: [2, 4, 6]}, "5.2": {1: [1, 3, 6, 8], 2: [0, 2, 5, 7]}, "6.2": {1: [1, 3, 6, 8], 2: [0, 2, 5, 7, 9]}}
KINDS = sorted(["plank", "brick", "hook", "back_hook", "step", "back_step", "prong"])  # the record's pieces in key order (json map)


def first_pieces(seed, n=3):  # the engine's deal: xorshift32 from seed * 2654435761 + 1, a shuffled bag of the 7, preview 3
    r = (seed * 2654435761 + 1) & 0xFFFFFFFF or 1
    def roll(m):
        nonlocal r
        r ^= (r << 13) & 0xFFFFFFFF; r ^= r >> 17; r ^= (r << 5) & 0xFFFFFFFF
        return r % m
    bag = list(range(7))
    for i in range(6, 0, -1):
        j = roll(i + 1); bag[i], bag[j] = bag[j], bag[i]
    return [KINDS[k] for k in bag[:n]]


def pmin_embers(rows, embers):  # cells missing from the rows that must fire: ember rows plus every row covering a gap in them
    need = {len(rows) - rb for rb in embers}
    while True:
        more = {u for y in need for c in range(10) if rows[y][c] == "." for u in range(y) if rows[u][c] == "#"} - need
        if not more: break
        need |= more
    return math.ceil(sum(rows[y].count(".") for y in need) / 4)


def ember_cells(rows, e, mirror):  # bottom row first, left to right, every second tile (index 1, 3, 5 ...) until e; then mirrored
    tiles = [(len(rows) - y, c) for y in range(len(rows) - 1, -1, -1) for c in range(10) if rows[y][c] == "#"]
    return [[rb, 9 - c if mirror else c] for rb, c in tiles[1::2][:e]]


orders = []
for t in range(1, 7):
    for s in range(1, 6):
        oid, n = f"{t}.{s}", 5 * (t - 1) + s
        g = (1, 1, 2, 3, 1)[s - 1] if t == 1 else s
        name, rows, cells = MOULDS[(s + t) % 6]
        mirror = n % 2 == 1
        N = 3 + 2 * t + (2 if t == 1 and s == 5 else 0)  # Book 1 slot 5: the capstone, N + 2
        embers, seed = [], 7000 + n
        if g == 1: params, limit, pmin = {"n": N, "pieces": round(2.5 * N * (1.45 - 0.08 * t) + 1e-9)}, None, math.ceil((10 * N - cells) / 4)
        if g == 2:
            E = 3 + t
            embers = sorted(ember_cells(rows, E, mirror))
            params, pmin = {"e": E, "pieces": round(2.2 * E + 14 - t + 1e-9)}, pmin_embers(rows, {rb for rb, _ in embers})
        if g == 3: N = 3 + 2 * t; params, pmin = {"n": N, "seconds": N * (10 - t)}, math.ceil((10 * N - cells) / 4)
        if g == 4: params, pmin = {"k": 2 + math.ceil(t / 2), "pieces": 12 + 2 * t}, None
        if g == 5:  # the piece budget is 7.3's B = 3 N (the text's round(2.8 N) gives 20, 25, 31, 36, 42; the table wins)
            N, M = 3 + 2 * t, 12 - t
            params = {"n": N, "cold_every": M, "pieces": 3 * N}
            pmin = next(u for u in range(1, 99) if 4 * u + 9 * (u // M) >= 10 * N - cells)
        if g == 4: stars = [params["k"], params["k"] + 1, params["k"] + 2]
        else:
            limit = params["seconds" if g == 3 else "pieces"]
            floor3 = math.ceil(1.2 * pmin - 1e-9)  # timers: 1.2 s a Pmin piece; pieces: 1.2 x Pmin
            three = max(limit // 2, floor3)
            two = max(math.floor(0.75 * limit), (three + limit) // 2 if g == 3 else math.ceil((three + limit) / 2))  # 7.3 rounds seconds down
            stars = [limit, two, three]
        if name == "chimney":  # its shaft needs a Plank early: the brief bumps +1..+9; 6.1 needs +11, so up to +20
            seed += next(bump for bump in range(21) if "plank" in first_pieces(seed + bump))
        assert stars[0] == TABLE[oid][0] and stars[1:] == list(TABLE[oid][1:3]) and pmin == TABLE[oid][3], (oid, stars, pmin, TABLE[oid])
        if g == 2:
            want = sorted([rb, c] for rb, cs in EMBERS[oid].items() for c in cs)
            assert sorted(embers) == want, (oid, embers, want)
        goal = ["rows", "embers", "timer", "flash", "cold"][g - 1]
        orders.append({"id": oid, "n": n, "goal": goal, "mould": name, "mirror": mirror, "params": params, "stars": stars, "pmin": pmin, "seed": seed, "embers": embers})

for name, rows, cells in MOULDS:
    assert all(len(r) == 10 for r in rows) and sum(r.count("#") for r in rows) == cells, name
    assert all("." in r for r in rows), f"{name}: a full row"
assert [o["n"] for o in orders] == list(range(1, 31)) and all(o["mirror"] == (o["n"] % 2 == 1) for o in orders)
assert [sum(o["goal"] == g for o in orders) for g in ["rows", "embers", "timer", "flash", "cold"]] == [8, 6, 6, 5, 5]
assert [o["mould"] for o in orders[:5]] == ["flat_rubble", "staircase", "bowl", "pillars", "seams"] and orders[8]["mould"] == "seams"
os.makedirs(os.path.dirname(OUT), exist_ok=True)
with open(OUT, "w", encoding="utf-8", newline="\n") as f:
    json.dump({"moulds": {n: {"rows": r, "cells": c} for n, r, c in MOULDS}, "orders": orders}, f, indent=1)
    f.write("\n")
print(f"orders.json: 6 moulds, {len(orders)} orders, seeds {[o['seed'] for o in orders if o['mould'] == 'chimney']} for the chimney orders -> {OUT}")
