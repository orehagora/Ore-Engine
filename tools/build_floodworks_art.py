"""Draw original Floodworks artwork and inspect its native raster dimensions."""

import json
import math
import random
from pathlib import Path

from PIL import Image, ImageDraw


OUT = Path(__file__).resolve().parents[1] / "assets/games/hollow_knight"
INK = "#102538"
BONE = "#e7e0bf"
PALE = "#9ebfbc"
BLUE = "#366480"
TEAL = "#67cdc2"
GOLD = "#ffcc55"
COPPER = "#c98555"
RED = "#f46c54"
CELL = (128, 112)
PIVOT = (64, 100)


def tint(a, b, fraction):
    return tuple(round(x + (y - x) * fraction) for x, y in zip(a, b))


class Drawing:
    def __init__(self, size):
        self.image = Image.new("RGBA", size)
        self.draw = ImageDraw.Draw(self.image)

    def contour(self, vertices, color, edge=INK, thick=2):
        self.draw.polygon(vertices, fill=color)
        if edge:
            self.draw.line([*vertices, vertices[0]], fill=edge, width=thick, joint="curve")

    def seam(self, vertices, color, width=1):
        self.draw.line(vertices, fill=color, width=width, joint="curve")


def reed(state, frame):
    art = Drawing(CELL)
    phase = 2 * math.pi * frame / 8
    stride = round(math.sin(phase) * (15 if state == "run" else 10)) if state in ("walk", "run") else 0
    lift = round(abs(math.cos(phase)) * 5) if stride else 0
    impact_recovery = (9, 8, 6, 4, 2, 1, 0, 0)[frame]
    crouch = {"land": impact_recovery, "brace": 6, "hit": impact_recovery, "defeat": 13}.get(state, 0)
    breathe = round(math.cos(phase)) if state in ("idle", "clamp", "brace") else 0
    y = 55 + crouch - lift + breathe
    x = 62 + {"pull": 6, "brace": 5, "hit": -5, "defeat": -8}.get(state, 0)
    for side, fill in ((-1, "#273f62"), (1, "#426783")):
        boot_x = x + stride * side + side * 7
        boot_y = 99 - max(0, lift * side)
        if state in ("jump", "fall", "pull", "clamp", "glide"):
            boot_y -= 4 + (side + 1) * 4 + round(2 * math.sin(phase) * side)
            boot_x += 6 * side
        art.contour([(x + side * 7 - 4, y + 17), (x + side * 7 + 6, y + 17),
                     (boot_x + 4, boot_y - 7), (boot_x + 10, boot_y - 5),
                     (boot_x + 11, boot_y), (boot_x - 5, boot_y)], fill)
        art.seam([(boot_x - 3, boot_y - 4), (boot_x + 8, boot_y - 4)], BONE if state == "brace" else BLUE, 2)
    drag = round(3 * math.sin(phase)) + abs(stride) // 2
    art.contour([(x - 10, y - 14), (x + 9, y - 12), (x + 15, y + 15),
                 (x + 8, y + 26), (x - 13, y + 18)], "#587889")
    art.contour([(x - 13, y - 12), (x + 6, y - 11), (x - 3, y + 5),
                 (x - 10, y + 24), (x - 27 - drag, y + 34), (x - 20 - drag, y + 9)],
                GOLD, thick=3)
    art.contour([(x - 21 - drag, y + 30), (x - 13, y + 9), (x + 2, y - 8),
                 (x - 8, y + 15), (x - 11, y + 25)], "#cb873d", edge=None)
    art.seam([(x - 24 - drag, y + 31), (x - 12, y + 25), (x - 8, y + 13)], "#ffe39d", 1)
    art.contour([(x - 6, y - 26), (x + 10, y - 27), (x + 14, y - 18),
                 (x + 11, y - 9), (x + 3, y - 7), (x - 6, y - 13)], "#c88e65")
    art.contour([(x - 11, y - 21), (x - 9, y - 31), (x - 1, y - 36),
                 (x + 9, y - 33), (x + 13, y - 26), (x + 21, y - 24),
                 (x + 19, y - 20)], "#396477", thick=2)
    art.seam([(x - 6, y - 30), (x, y - 33), (x + 8, y - 31)], PALE, 2)
    art.seam([(x + 8, y - 19), (x + 11, y - 19)], INK, 2)
    hand = (x + 17, y + 13)
    if state == "crank":
        hand = (x + 21 + min(frame, 7 - frame) * 5, y - 13 + frame * 5)
    elif state == "recovery":
        hand = (x + 23 - frame, y + 17 - frame // 2)
    elif state in ("pull", "clamp", "glide"):
        hand = (x + 22, y - 20)
    art.seam([(x + 10, y - 5), (x + 12, y + 4), hand], INK, 8)
    art.seam([(x + 10, y - 5), (x + 12, y + 4), hand], "#6f8d90", 4)
    hx, hy = hand
    art.seam([(hx - 2, hy + 4), (hx + 6, hy - 15), (hx + 12, hy - 17), (hx + 15, hy - 12)],
             INK, 6)
    art.seam([(hx - 2, hy + 3), (hx + 6, hy - 15), (hx + 12, hy - 17), (hx + 15, hy - 12)],
             BONE, 2)
    if state == "glide":
        art.contour([(x + 17, y - 26), (x - 5, y - 51), (x - 31, y - 40), (x - 43, y - 20),
                     (x - 20, y - 26), (x - 8, y - 20)], PALE)
        art.seam([(x - 26, y - 37), (x - 5, y - 34), (x + 17, y - 26)], BONE, 2)
    if state == "pull":
        art.seam([(hx, hy - 10), (119, 22 - frame * 2)], TEAL, 2)
    if state == "crank":
        art.seam([(x + 36, y - 24 + frame * 3), (x + 47, y - 10 + frame * 2),
                  (x + 47, y + 3 + frame * 3)], GOLD, 2)
    if state == "defeat":
        motion = Image.new("RGBA", (128, 160))
        motion.alpha_composite(art.image, (0, 0))
        motion = motion.rotate(min(53, frame * 8), center=(64, 83))
        baseline = motion.getbbox()[3] - 100
        art.image = motion.crop((0, baseline, 128, baseline + 112))
    return art.image


NPC = {
    "vale": ("#985c4f", "#4a5272", "#d19368", "rest", "write", "speak", "alert"),
    "hollis": ("#537d77", "#465365", "#93694e", "idle", "show", "glide", "land", "record"),
    "daro": ("#aa7750", "#4c6d66", "#af765d", "idle", "point", "walk", "acknowledge"),
    "neri": ("#47728e", "#6a616c", "#dc9d72", "idle", "annotate", "point", "speak", "acknowledge"),
}


def npc(name, state, frame):
    art = Drawing(CELL)
    coat, pants, skin, *_ = NPC[name]
    bob = frame % 2
    p = 5 if state in ("point", "show", "alert", "acknowledge") else 0
    run = (1 if frame % 2 else -1) * 6 if state == "walk" else 0
    sea = 10 if state == "glide" else 0
    art.contour([(50, 68), (77, 68), (77 - run, 92 - sea), (85 - run, 99 - sea),
                 (63 - run, 99 - sea), (58, 78), (53 + run, 99 - sea), (41 + run, 99 - sea)], pants)
    art.contour([(51, 40 - bob - sea), (71, 41 - bob - sea), (82, 60 - sea), (76, 83 - sea),
                 (53, 85 - sea), (45, 78 - sea), (46, 52 - sea)], coat, thick=3)
    art.seam([(60, 51 - sea), (63, 77 - sea)], BONE)
    art.contour([(53, 23 - sea), (68, 22 - sea), (75, 31 - sea), (73, 40 - sea),
                 (66, 48 - sea), (57, 44 - sea), (50, 38 - sea)], skin, thick=2)
    hats = {
        "vale": [(47, 30), (48, 23), (58, 18), (72, 20), (80, 28), (76, 32)],
        "hollis": [(48, 34), (48, 21), (55, 17), (62, 19), (66, 13), (73, 18), (76, 32)],
        "daro": [(44, 32), (49, 27), (52, 19), (67, 18), (75, 26), (84, 28), (82, 32)],
        "neri": [(47, 31), (50, 19), (60, 14), (71, 17), (76, 25), (72, 31)],
    }
    art.contour([(x, y - sea) for x, y in hats[name]], coat)
    art.seam([(66, 33 - sea), (71, 33 - sea)], INK, 2)
    if state == "speak":
        art.seam([(69, 40 - sea), (72, 39 - sea + frame % 2)], INK, 2)
    art.seam([(76, 55 - sea), (84, 64 - p), (87 + p * 2, 64 - p - frame)], INK, 9)
    art.seam([(76, 55 - sea), (84, 64 - p), (87 + p * 2, 64 - p - frame)], coat, 5)
    if state in ("write", "record", "annotate"):
        art.contour([(77, 57), (94, 55), (100, 74), (83, 77)], BONE)
        art.seam([(82, 65), (94, 62)], BLUE)
    if state == "glide":
        art.contour([(87, 49), (78, 7), (49, 12), (34, 29), (30, 46),
                     (57, 37), (65, 45)], PALE)
        art.seam([(49, 13), (66, 27), (87, 49)], BONE, 2)
    return art.image


THREATS = {
    "crawler": ([(24, 75), (34, 53), (55, 44), (76, 44), (98, 61), (107, 83), (96, 95),
                 (43, 95), (21, 86)], "#7a8a80"),
    "fan": ([(34, 96), (22, 87), (52, 76), (56, 59), (42, 34), (63, 19), (88, 27),
             (98, 52), (83, 69), (76, 84), (107, 93), (98, 100)], "#758f9e"),
    "warden": ([(26, 67), (40, 42), (55, 34), (83, 35), (102, 52), (109, 73),
                (94, 93), (71, 92), (47, 97), (27, 85)], "#a59267"),
    "beetle": ([(15, 67), (39, 45), (50, 36), (77, 36), (99, 49), (111, 65),
                (97, 79), (83, 76), (69, 91), (49, 77), (31, 81)], "#647b93"),
    "jack": ([(37, 99), (31, 94), (44, 86), (49, 67), (39, 54), (57, 34), (74, 37),
              (89, 58), (78, 67), (81, 85), (97, 96), (92, 100)], "#a78670"),
    "drum": ([(5, 80), (11, 50), (32, 29), (71, 22), (106, 34), (120, 54), (118, 88),
              (103, 100), (31, 100)], "#8f7058"),
    "meter": ([(15, 96), (33, 82), (42, 52), (51, 24), (60, 11), (78, 13), (92, 27),
               (102, 63), (98, 81), (114, 92), (108, 100)], "#7a9093"),
    "latch": ([(10, 80), (29, 74), (35, 43), (51, 35), (54, 21), (68, 26), (83, 42),
               (102, 44), (109, 55), (113, 81), (120, 92), (113, 99), (22, 99)], "#77927f"),
    "actuator": ([(13, 90), (25, 76), (23, 60), (44, 53), (59, 18), (77, 20), (83, 35),
                  (109, 43), (115, 63), (102, 71), (96, 90), (110, 99), (17, 99)], "#b68377"),
}


def threat(name, state):
    art = Drawing(CELL)
    contour, finish = THREATS[name]
    offset = {"travel": 3, "tell": -2, "attack": 5, "recover": -3, "hit": -3}.get(state, 0)
    top = min(y for _, y in contour)
    anchor = (67 + offset, (top + 100) // 2)
    mapped = [(x + offset if y < 95 else x, y if state != "failure" else 99 - (99 - y) // 2)
              for x, y in contour]
    art.contour(mapped, RED if state == "hit" else finish, thick=3)
    left = mapped[0]
    if state != "failure":
        art.seam([left, mapped[1], mapped[2], mapped[3]], BONE, 2)
        art.seam([mapped[2], anchor, mapped[-2]], INK, 3)
    x, y = anchor if state != "failure" else (60, 84)
    art.contour([(x - 15, y - 6), (x + 15, y - 6), (x + 10, y + 8), (x - 10, y + 8)], INK)
    status = RED if state == "attack" else GOLD if state == "tell" else BLUE if state == "failure" else TEAL
    art.seam([(x - 7, y), (x + 9, y)], status, 4)
    if name in ("fan", "warden", "meter"):
        art.contour([(x, y - 2), (x + 17, y - 20), (x + 23, y - 16),
                     (x + 19, y - 6), (x + 5, y + 2)], finish)
    if state == "attack":
        art.seam([(101, y - 15), (114, y - 7), (120, y + 7)], RED, 4)
    if state == "tell":
        art.seam([(106, y - 25), (111, y - 31), (115, y - 27)], GOLD, 2)
    return art.image


ICONS = {
    "line": [(12, 51), (35, 39), (43, 29), (42, 18), (53, 12), (48, 22), (54, 28),
             (48, 39), (35, 45), (19, 55)],
    "clamp": [(11, 44), (13, 24), (22, 14), (33, 11), (37, 17), (28, 24), (24, 34),
              (33, 39), (46, 26), (51, 33), (43, 48), (29, 55)],
    "sail": [(8, 48), (18, 24), (46, 12), (56, 49), (44, 41), (32, 46), (22, 42)],
    "boots": [(17, 13), (34, 14), (33, 35), (51, 42), (56, 52), (47, 55), (14, 52), (11, 42)],
    "fork": [(29, 55), (27, 34), (15, 24), (16, 11), (23, 12), (24, 23), (31, 28),
             (39, 21), (41, 11), (47, 11), (49, 24), (39, 34), (37, 55)],
    "checkpoint": [(18, 51), (22, 42), (24, 18), (29, 11), (41, 11), (45, 22), (44, 44), (50, 51)],
    "vent": [(13, 46), (20, 29), (12, 16), (20, 11), (33, 23), (42, 12), (52, 18),
             (46, 33), (53, 46), (45, 53), (32, 46), (20, 52)],
    "rail": [(18, 51), (18, 16), (24, 10), (29, 16), (29, 41), (36, 41), (36, 16),
             (42, 10), (48, 16), (48, 51)],
    "lever": [(13, 51), (18, 41), (28, 38), (35, 20), (40, 13), (48, 16), (48, 25),
              (39, 40), (49, 44), (52, 51)],
    "flag": [(15, 55), (15, 12), (20, 12), (25, 16), (49, 16), (45, 26), (54, 34), (23, 34), (21, 55)],
    "gate": [(11, 52), (12, 20), (23, 13), (44, 13), (52, 23), (52, 52), (44, 52), (44, 24),
             (21, 24), (21, 52)],
    "pressure": [(9, 37), (16, 17), (32, 12), (50, 20), (56, 37), (48, 51), (16, 51)],
}


def mechanism(key, phase):
    art = Drawing((64, 64))
    status = (BLUE, GOLD, TEAL, RED)[phase]
    art.contour(ICONS[key], status, thick=2)
    x0, y0 = ICONS[key][0]
    art.seam([(x0, y0), *ICONS[key][1:3]], BONE, 2)
    if key in ("pressure", "checkpoint", "lever", "vent", "gate"):
        art.seam([(23, 45), (43, 45)], INK, 4)
        art.seam([(25, 45), (30 + phase * 4, 45)], BONE, 2)
    return art.image


def atlas(file, rows, render, size, pivot):
    art = Drawing((8 * size[0], len(rows) * size[1]))
    frames = {}
    for r, (name, states) in enumerate(rows):
        for i, state in enumerate(states):
            pixels = render(name, state, i)
            left = i * size[0]
            top = r * size[1]
            art.image.alpha_composite(pixels, (left, top))
            frames[f"{name}.{state}.{i}"] = [left, top, *size]
    art.image.save(OUT / file)
    return {"path": file, "tile": size, "pivot": pivot, "frames": frames}


def draw_atlases():
    reed_states = ("idle", "walk", "run", "jump", "fall", "land", "crank",
                   "recovery", "pull", "clamp", "glide", "brace", "hit", "defeat")
    sheets = {
        "reed": atlas("reed.png", [(state, [state] * 8) for state in reed_states],
                      lambda name, _, i: reed(name, i), CELL, PIVOT),
        "npcs": atlas("npcs.png", [(name, data[3:]) for name, data in NPC.items()],
                      lambda name, state, i: npc(name, state, i), CELL, PIVOT),
        "enemies": atlas("enemies.png", [(name, ("idle", "travel", "tell", "attack", "recover", "hit", "failure"))
                                        for name in THREATS], lambda name, state, _: threat(name, state),
                         CELL, PIVOT),
        "mechanisms": atlas("mechanisms.png", [(key, ("inactive", "ready", "active", "warning"))
                                               for key in ICONS], lambda key, _, i: mechanism(key, i),
                            (64, 64), (32, 55)),
    }
    (OUT / "atlases.json").write_text(json.dumps(sheets, indent=2) + "\n", encoding="utf-8")


DISTRICTS = (
    ("fins", (68, 104, 127), (163, 142, 113), 19),
    ("rail", (27, 62, 82), (132, 113, 86), 32),
    ("drums", (49, 59, 72), (153, 104, 74), 29),
    ("terrace", (73, 120, 146), (198, 156, 118), 40),
    ("fans", (56, 91, 118), (158, 135, 98), 21),
    ("tile", (20, 46, 77), (85, 122, 152), 48),
    ("baffle", (82, 112, 142), (170, 142, 118), 38),
    ("heat", (59, 42, 58), (165, 91, 63), 32),
    ("orchard", (43, 84, 88), (118, 143, 92), 28),
    ("glass", (34, 67, 94), (106, 162, 166), 40),
    ("siphon", (18, 42, 62), (73, 109, 113), 19),
    ("basin", (25, 60, 81), (88, 147, 142), 51),
    ("loom", (52, 55, 79), (124, 108, 143), 24),
    ("split", (31, 61, 83), (138, 146, 118), 46),
    ("pivot", (57, 62, 98), (159, 118, 116), 25),
    ("drop", (64, 44, 69), (164, 93, 76), 50),
    ("flags", (76, 120, 148), (210, 153, 105), 58),
)


LANDMARKS = (
    # Receiving Deck, Carriage Spine, Sorting Drums
    ((236, 286), (213, 178), (268, 157), (304, 189), (323, 145), (365, 134),
     (403, 172), (453, 127), (481, 147), (440, 272), (379, 293)),
    ((115, 282), (121, 220), (168, 190), (262, 177), (284, 197), (289, 250),
     (255, 266), (221, 270), (205, 300), (143, 298)),
    ((95, 253), (126, 203), (189, 189), (259, 196), (279, 221), (367, 215),
     (416, 231), (457, 273), (428, 302), (161, 300)),
    # Tension Terrace, Wind Index, Blue Ledger
    ((125, 310), (177, 260), (224, 261), (228, 222), (291, 224), (298, 180),
     (360, 183), (366, 150), (455, 151), (461, 218), (428, 313)),
    ((338, 350), (352, 207), (317, 185), (327, 152), (366, 153), (372, 94),
     (405, 82), (428, 106), (432, 180), (468, 168), (483, 209), (438, 236),
     (447, 350)),
    ((136, 253), (142, 160), (185, 141), (267, 148), (288, 171), (372, 166),
     (395, 149), (490, 148), (522, 195), (521, 261), (428, 274), (381, 240),
     (335, 251), (295, 283)),
    # Upper Baffle, Thermal Gallery, Dry Orchard
    ((79, 307), (130, 228), (172, 227), (173, 185), (212, 179), (224, 205),
     (273, 200), (301, 137), (327, 133), (358, 174), (391, 159), (425, 111),
     (461, 117), (505, 91), (523, 126), (551, 322)),
    ((89, 294), (125, 243), (266, 213), (337, 225), (356, 197), (474, 169),
     (528, 171), (572, 191), (535, 214), (428, 227), (407, 257), (265, 278),
     (269, 307), (146, 334)),
    ((128, 314), (166, 228), (185, 225), (179, 296), (206, 241), (232, 217),
     (221, 192), (237, 170), (268, 174), (278, 193), (307, 180), (342, 149),
     (369, 167), (358, 191), (319, 203), (297, 233), (275, 316), (258, 325)),
    # Glass Lift, Lower Siphon, Bell Basin
    ((133, 318), (172, 116), (217, 90), (253, 106), (247, 325), (225, 338),
     (231, 153), (206, 148), (190, 177), (165, 319)),
    ((127, 162), (174, 129), (220, 139), (225, 163), (322, 165), (355, 201),
     (373, 272), (399, 293), (447, 295), (478, 278), (502, 292), (495, 335),
     (380, 351), (324, 324), (295, 267), (275, 227), (186, 222), (128, 238)),
    ((133, 227), (214, 244), (251, 236), (271, 179), (297, 153), (342, 142),
     (386, 151), (405, 180), (426, 235), (509, 223), (513, 263), (459, 309),
     (225, 324), (164, 292)),
    # Service Loom, Split Reservoir, Pivot Crown
    ((90, 234), (154, 155), (210, 150), (249, 195), (316, 198), (355, 157),
     (419, 156), (483, 224), (453, 244), (410, 203), (367, 206), (339, 260),
     (230, 255), (179, 194), (143, 237)),
    ((130, 173), (248, 195), (302, 213), (318, 284), (346, 288), (351, 207),
     (423, 171), (552, 161), (538, 257), (446, 297), (356, 335), (303, 331),
     (187, 260)),
    ((114, 265), (184, 251), (215, 216), (279, 213), (309, 169), (358, 163),
     (389, 101), (443, 109), (474, 147), (445, 188), (397, 209), (358, 276),
     (283, 313), (181, 311)),
    # Dropwork Court, Field of Flags
    ((124, 136), (254, 154), (301, 180), (278, 221), (356, 233), (383, 267),
     (346, 298), (458, 313), (482, 340), (343, 343), (306, 317), (330, 280),
     (263, 258), (239, 222), (264, 190), (173, 179)),
    ((181, 315), (224, 288), (304, 286), (344, 243), (459, 237), (483, 203),
     (562, 200), (568, 237), (522, 262), (511, 291), (393, 310), (333, 348),
     (189, 349)),
)


def backdrop(index, variant=None):
    key, sky, edge, spread = DISTRICTS[index - 1]
    randomizer = random.Random(index * 110)
    art = Drawing((640, 480))
    for y in range(480):
        ratio = y / 479
        color = tint(sky, (13, 27, 46), ratio)
        art.seam([(0, y), (639, y)], color)
    for _ in range(1600):
        px = randomizer.randrange(640)
        py = randomizer.randrange(480)
        color = tint(sky, (13, 27, 46), py / 479)
        art.draw.point((px, py), fill=tint(color, edge, .16))
    for z in range(3):
        starts = range(-24, 704, 37 + z * 19)
        top = [(x, 184 + z * 61 + randomizer.randint(-spread, spread) + int(x * (.05 - z * .045)))
               for x in starts]
        band = tint(sky, (12, 23, 41), .31 + z * .17)
        art.contour([*top, (680, 480), (-24, 480)], band, edge=None)
        art.seam(top, tint(band, edge, .22), z + 1)
        for (x0, y0), (x1, y1) in zip(top, top[1:]):
            art.seam([(x0, y0), (x0 + (x1 - x0) * .35, y0 + 35 + 19 * z),
                      (x1 + 28, y1 + 83)], tint(band, edge, .10))
    beam = tint(sky, (11, 24, 43), .73)
    line = tint(beam, edge, .54)
    bone = tint(beam, edge, .69)
    if key == "rail":
        for j in range(3):
            yy = 97 + j * 38
            r = [(0, yy), (247, yy + 28), (387, yy + 104), (639, yy + 143)]
            art.seam(r, beam, 13)
            art.seam(r, line, 2)
        for j in range(9):
            x = 35 + j * 79
            y = 111 + j * 19
            art.contour([(x - 4, y), (x + 4, y), (x + 18, y + 122), (x + 3, y + 122)], beam, line)
    elif key == "drums":
        for j in range(3):
            x = 140 + j * 180
            y = 108 + (j % 2) * 68
            art.contour([(x - 105, y + 26), (x - 60, y - 18), (x + 55, y - 23), (x + 87, y + 3),
                         (x + 98, y + 61), (x + 62, y + 86), (x - 64, y + 76)], beam, line, 2)
            for v in range(6):
                x0 = x - 58 + v * 25
                art.seam([(x0 - 6, y - 9), (x0 + 8, y + 35), (x0, y + 73)], line)
            art.seam([(x - 63, y + 74), (x + 61, y + 84), (x + 94, y + 60)], bone, 2)
    elif key in ("orchard", "flags", "fins", "baffle"):
        for j in range(8):
            x = 40 + j * 80
            y = randomizer.randrange(91, 229)
            bend = randomizer.randrange(17, 39)
            art.contour([(x, 418), (x - 3, y + bend), (x + bend, y), (x + bend + 18, y + 6),
                         (x + 14, y + bend + 21), (x + 17, 418)], beam, line)
            if key in ("flags", "orchard"):
                art.contour([(x + bend, y), (x + bend + 35, y + 3), (x + bend + 69, y + 17),
                             (x + bend + 35, y + 19), (x + bend + 34, y + 24), (x + bend - 5, y + 11)], bone)
    elif key in ("terrace", "tile", "heat", "split", "siphon"):
        for j in range(10):
            x = -49 + j * 76
            y = randomizer.randrange(92, 231)
            art.contour([(x, y - 30), (x + 78, y - 43), (x + 83, y + 26),
                         (x + 65, y + 53), (x + 10, y + 58)], beam, line)
            art.seam([(x + 13, y + 52), (x + 66, y + 48), (x + 79, y + 23)], bone, 2)
            if key in ("tile", "heat", "split", "siphon"):
                art.seam([(x + 39, y - 34), (x + 35, y + 55)], line, 2)
                art.seam([(x + 5, y - 2), (x + 77, y - 5)], line, 2)
    contour = LANDMARKS[index - 1]
    landmark = tint(beam, edge, .22)
    trim = tint(beam, edge, .51)
    art.contour(contour, landmark, trim, 2)
    for i in range(0, len(contour), 2):
        x, y = contour[i]
        xx, yy = contour[(i + 1) % len(contour)]
        art.seam([(x + 2, y + 3), (xx + 2, yy + 3)], tint(landmark, edge, .26), 2)
    for i in range(4):
        lx = 183 + i * 67
        art.seam([(lx, 51), (lx + 18, 160 + i * 11)], tint(beam, edge, .29))
    if key == "fans":
        # The two airflow heads sit vertically on opposite faces of the slender mast.
        for x, y in ((334, 152), (459, 242)):
            art.contour([(x-39,y-11),(x-15,y-34),(x+19,y-30),(x+39,y-12),(x+26,y+20),
                         (x+2,y+34),(x-28,y+24)], beam, bone, 2)
            for sign in (-1, 1):
                art.contour([(x,y),(x+sign*18,y-sign*20),(x+sign*27,y-sign*9),
                             (x+sign*9,y+sign*5)], trim, line)
    elif key == "basin":
        # A stepped fan of still water collects around the hanging basin shell.
        for i in range(5):
            y = 285 + i * 13
            art.seam([(100-i*14,y), (247-i*13,y-7), (450+i*13,y-5),
                      (538+i*17,y-12)], tint(landmark, edge, .29 + i*.045), 2)
        for x, y in ((192, 231), (278, 205), (409, 214), (483, 235)):
            art.seam([(x, 109), (x+4,y)], bone, 2)
    elif key == "pivot":
        # All three ribs turn about the same cantilevered bearing.
        for reach, end in ((217, (100, 157)), (177, (146, 203)), (137, (180, 236))):
            x,y = end
            art.contour([(359, 169), (359-reach//2, y+3), (x,y), (x+5,y+12),
                         (359-reach//2,y+14), (374,185)], landmark, trim, 2)
        art.seam([(352, 164), (371, 158), (385, 183), (374, 194)], bone, 3)
    elif key == "glass":
        # Behind the playable lift, twin glazed shafts occupy dissimilar elevations.
        for x,y,skew in ((149,72,7),(447,148,-19)):
            art.contour([(x,y),(x+63,y),(x+83+skew,y+151),(x+27+skew,y+156)],
                        tint(landmark, edge, .18), trim, 2)
            for n in range(1,6):
                vy = y + n * 25
                art.seam([(x+8+n*4,vy),(x+59+n*2,vy-3)], bone)
            art.seam([(x+27,y+1),(x+41+skew,y+156)], line, 3)
    elif key == "loom":
        # Alternating lines weave through separated banks of asymmetric relay teeth.
        for i in range(6):
            y = 175 + i * 15
            x = 102 + i * 17
            art.seam([(x,y),(x+61,y-13),(x+168,y+35),(x+247,y-17),(x+359,y+8)],
                     tint(landmark, edge, .28+i*.055), 2)
        for x,y in ((177,177),(409,206),(452,181)):
            art.contour([(x-7,y-28),(x+9,y-32),(x+15,y-19),(x+8,y+37),(x-9,y+27)], beam, trim)
    elif key == "drop":
        for i in range(5):
            y = 134 + i*40
            x = 569 - i*50
            art.seam([(x,y),(x-81,y+5),(x-101,y+26),(x-128,y+29)], bone, 3)
            art.seam([(x-7,y+7),(x-4,y+47),(x-17,y+67)], trim, 2)
    if variant:
        flood = (56, 135, 142) if variant == "east" else (56, 100, 162)
        for j in range(9):
            x = 10 + j * 70
            y = (363 - j * 10) if variant == "east" else (274 + j * 8)
            art.contour([(x, y), (x + 114, y - 10), (x + 145, y + 18), (x - 11, y + 22)],
                        tint(beam, flood, .75), tint(beam, flood, .95))
    for j in range(18):
        x = randomizer.randrange(12, 630)
        y = randomizer.randrange(105, 377)
        if j % 3 != 0:
            art.seam([(x, y), (x + 6, y)], tint(beam, edge, .65), 2)
    return art.image.convert("RGB")


def title_fallback():
    scene = backdrop(4).convert("RGBA")
    art = Drawing((640, 480))
    art.contour([(0, 0), (640, 0), (640, 47), (518, 64), (336, 36), (304, 213),
                 (315, 480), (0, 480)], "#122638", "#314c5f", 3)
    art.contour([(0, 402), (265, 405), (351, 383), (605, 387), (640, 434), (640, 480), (0, 480)],
                "#192e40", "#4d6675", 2)
    art.seam([(52, 0), (62, 38), (53, 60)], COPPER, 4)
    art.contour([(36, 61), (73, 53), (85, 61), (79, 76), (45, 81)], INK, COPPER)
    art.seam([(45, 80), (78, 74)], GOLD, 3)
    scene.alpha_composite(art.image)
    scene.alpha_composite(reed("idle", 0), (458, 303))
    return scene.convert("RGB")


def screen_chrome():
    specs = {
        "panel": (404, 370, "#162d42", "#537985"),
        "subtitle": (500, 46, "#162737", "#78908b"),
        "hud": (171, 48, "#162737", "#78908b"),
        "toast": (233, 66, "#162737", COPPER),
        "control_normal": (244, 40, "#21374a", "#658088"),
        "control_focus": (244, 40, "#364555", GOLD),
        "control_hover": (244, 40, "#365269", TEAL),
        "control_disabled": (244, 40, "#282d42", "#646d7e"),
    }
    for name, (w, h, back, edge) in specs.items():
        art = Drawing((w, h))
        art.contour([(0, 7), (7, 0), (w - 12, 0), (w - 1, 11), (w - 1, h - 7),
                     (w - 8, h - 1), (9, h - 1), (0, h - 10)], back, edge, 2)
        art.seam([(7, 5), (7, h - 12), (15, h - 5), (w - 17, h - 5)], "#30495a")
        if name == "control_focus":
            art.contour([(9, 13), (17, 20), (9, 27)], GOLD, edge=None)
        if name == "control_disabled":
            art.seam([(14, 13), (9, 26)], edge, 2)
        art.image.save(OUT / f"{name}.png")


def material_tiles():
    for key, major, minor, seed in (
        ("alabaster", (171, 167, 149), (111, 119, 111), 12),
        ("cobalt", (55, 87, 125), (34, 55, 87), 14),
        ("copper", (158, 109, 78), (101, 70, 58), 15),
        ("ceramic", (87, 147, 152), (51, 101, 118), 16),
        ("soil", (133, 115, 94), (77, 72, 64), 17),
        ("glass", (123, 165, 169), (63, 109, 132), 18),
        ("cloth", (164, 131, 90), (102, 84, 73), 19),
    ):
        art = Image.new("RGB", (64, 64))
        rnd = random.Random(seed)
        for y in range(64):
            for x in range(64):
                noise = rnd.uniform(.03, .32) + .11 * math.cos((x + y) * math.tau / 16)
                if y % 32 in (0, 1) or (x + (y // 32) * 24) % 64 in (0, 1):
                    noise += .43
                art.putpixel((x, y), tint(major, minor, max(0, min(1, noise))))
        art.save(OUT / f"material_{key}.png")


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    draw_atlases()
    screen_chrome()
    material_tiles()
    for district in range(1, 18):
        backdrop(district).save(OUT / f"district_{district:02}.png")
    for choice in ("east", "west"):
        if not (OUT / f"{choice}.png").is_file():
            backdrop(17, choice).save(OUT / f"{choice}.png")
    if not (OUT / "title.png").is_file():
        title_fallback().save(OUT / "title.png")


if __name__ == "__main__":
    main()
