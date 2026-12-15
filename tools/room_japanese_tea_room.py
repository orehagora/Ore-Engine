# Writes the pre-generated room record for "japanese tea room" (library/pregen/rooms/japanese_tea_room.json).
# Seat at the origin facing +z; image-left is -x. Run from the repo root: python tools/room_japanese_tea_room.py
# Pass 2 (8 Dec 2026): camera fitted with tools/room_fit_camera.py-style search on the chair and keyboard, then every wall
# and landmark placed by casting the reference's pixels through that camera onto the floor / wall planes (see CHECK below).
import json, os, sys

sys.path.insert(0, os.path.dirname(__file__))
from room_fit_camera import project

P = 'res://assets/props/%s/%s.glb'
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), '..', 'library', 'pregen', 'rooms', 'japanese_tea_room.json')
CAM = {"p": [-0.2, 1.45, 1.7], "look": [-0.285, 0.93, -0.746], "fov": 64}


def g(n, p, yaw=0, scale=1, c=None):
    d = {"glb": P % (n, n), "p": p, "yaw": yaw, "scale": scale}
    if c: d["c"] = c
    return d


def b(p, s, c, **k):
    d = {"p": p, "s": s, "c": c}; d.update(k); return d


# shell x XL .. XR, z ZA (alcove back) / ZR (right section back) .. ZF, y 0 .. H. Pass 3: camera pitched only 12 degrees,
# so the room was re-placed deeper and taller by casting the reference pixels through the new camera.
SB, KX = 0.72, -0.24              # scroll bottom, keyboard centre x
MIC, MYAW = [0.85, 0.64, 0.75], -120
import math
MHEAD = [MIC[0] + 0.45 * math.sin(math.radians(MYAW)), MIC[1] + 0.42, MIC[2] + 0.45 * math.cos(math.radians(MYAW))]
XL, XR, ZA, ZB, ZR, ZF, H = -2.1, 4.4, -4.2, -3.7, -3.75, 2.6, 2.75
LB, PH, XP = 2.3, 0.4, 2.55          # alcove lintel bottom, platform height, big post x
WALL, TIM, DARK, DESK, BEAM, BOARD = "#806a46", "#8a4424", "#5a2814", "#a06a3c", "#4a2412", "#9a6236"
PAPER = {"glow_paper": "#7e7058", "wood": "#2e160a"}
CX, CW, CZ, CD = (XL + XR) / 2, XR - XL + 0.2, (ZA + ZF) / 2, ZF - ZA + 0.2
items = [
    b([CX, -0.05, CZ], [CW, 0.1, CD], "#8a7a48"),                  # floor under the mats
    b([CX, H + 0.05, CZ], [CW, 0.1, CD], BOARD),                   # ceiling boards
    b([(XL + XP) / 2, H / 2, ZA - 0.05], [XP - XL + 0.1, H, 0.1], WALL),       # alcove back wall
    b([(XP + XR) / 2, H / 2, ZR - 0.05], [XR - XP + 0.1, H, 0.1], WALL),       # wall right of the post
    b([(XL + XP) / 2, (LB + H) / 2, ZB - 0.05], [XP - XL, H - LB, 0.1], WALL),  # plaster band above the alcove lintel
    b([XL - 0.05, H / 2, CZ], [0.1, H, CD], WALL),                 # left wall
    b([XR + 0.05, H / 2, CZ], [0.1, H, CD], WALL),                 # right wall
    b([CX, H / 2, ZF + 0.05], [CW, H, 0.1], WALL),                 # front wall (0.9 m behind the camera)
    b([XP, H / 2, (ZA + ZR) / 2], [0.1, H, ZR - ZA], WALL),        # alcove right side
    b([(XP + XR) / 2, LB + 0.05, ZR + 0.06], [XR - XP, 0.1, 0.1], TIM),  # beam over the right section
    # left wall: sill, lintel over the screens, corner post
    b([XL + 0.06, 0.03, CZ], [0.12, 0.06, CD - 0.2], TIM), b([XL + 0.06, 2.22, CZ], [0.12, 0.1, CD - 0.2], TIM),
    b([XL + 0.08, H / 2, ZB], [0.16, H, 0.16], TIM),
    # alcove: low dark platform, lintel, the big post
    b([(XL + XP) / 2, PH / 2, (ZA + ZB) / 2], [XP - XL, PH, ZB - ZA], DARK),
    b([(XL + XP) / 2, LB + 0.07, ZB], [XP - XL, 0.14, 0.1], TIM),
    b([XP, H / 2, ZB - 0.05], [0.34, H, 0.34], "#8a3e1c"),
    # right section: sliding door in its frame, wood rail at the floor
    b([3.98, 1.05, ZR + 0.03], [0.76, 2.1, 0.03], "#cfc4a6"),
    b([3.58, 1.07, ZR + 0.05], [0.07, 2.14, 0.06], TIM), b([3.98, 2.16, ZR + 0.05], [0.88, 0.08, 0.06], TIM),
    b([3.7, 1.05, ZR + 0.06], [0.05, 0.08, 0.02], "#2a2018"),
    b([3.5, 0.05, ZR + 0.04], [1.8, 0.1, 0.06], TIM),
    # desk top: mid-brown band over the bottom quarter (back edge at z 0.3 projects to the reference desk line)
    b([0.0, 0.615, 0.8], [3.0, 0.05, 1.0], DESK),
]
# ceiling: dark beams over lighter boards (two depths so crossings never share a face)
for z in (-3.0, -1.8, -0.6, 0.6, 1.8):
    items.append(b([CX, H - 0.05, z], [CW - 0.2, 0.1, 0.12], BEAM))
for x in (-1.0, 0.4, 1.8, 3.2):
    items.append(b([x, H - 0.06, CZ], [0.12, 0.12, CD - 0.2], BEAM))
# left wall: paper screens running back (about 3.5 in frame, as the reference)
for z in (-3.18, -2.14, -1.10, -0.06):
    items.append(g("japanese_tea_room_shoji", [XL + 0.04, 0.06, z], 90, 1.1, PAPER))
# straw mats at 1.5 x (1.35 x 2.7 m) so the reference's big mats and their dark borders read; horizontal border at z -2.7
TAT = "japanese_tea_room_tatami"
MAT = {"straw": "#988a54", "trim": "#34402a"}
for z in (-3.375, -2.025, -0.675, 0.675):
    items.append(g(TAT, [0.3, 0.0, z], 90, 1.5, MAT))
for x in (-1.725, 2.325, 3.675):
    for z in (-2.35, 0.35):
        items.append(g(TAT, [x, 0.0, z], 0, 1.5, MAT))
PW = (XP - 0.17 - XL) / 2  # two plaster faces edge to edge across the alcove back
for k in (0, 1):
    items.append(g("japanese_tea_room_plaster", [XL + PW * (k + 0.5), 0.0, ZA + 0.02], 0, round(PW / 2, 3), {"plaster": WALL}))
items += [
    g("japanese_tea_room_plaster", [3.55, 0.0, ZR + 0.02], 0, 0.85, {"plaster": WALL}),
    g("japanese_tea_room_shoji", [2.97, 1.05, ZR + 0.04], 0, 0.42, PAPER),
    g("japanese_tea_room_shoji", [3.35, 1.05, ZR + 0.04], 0, 0.42, PAPER),
    g("japanese_tea_room_scroll", [0.3, SB, ZA + 0.03], 0, 1.75),
    g("japanese_tea_room_teaset", [-1.0, PH, -3.95], 0, 2.6),
    g("japanese_tea_room_vase", [1.45, PH, -3.95], 0, 2.4),
    g("japanese_tea_room_chair", [0, 0, 0], 0, 1.0),
    g("keyboard", [KX, 0.64, 0.6], 180, 1.5, {"plastic": "#7a7466", "keys": "#888270"}),
    g("ice_cave_mouse", [KX - 0.47, 0.64, 0.6], 180, 1.79, "#8a8474"),
    g("boom_mic_arm", MIC, MYAW, 1.0, {"arm": "#9a5428", "mic": "#2a2a2e", "mesh": "#8a8a8e", "spring": "#9a9a9e"}),
]
rec = {"prompt": "japanese tea room", "tags": ["japanese", "tea", "tea room", "tatami", "shoji", "zen", "traditional", "scroll", "wooden"],
       "ref": "res://library/refs/room_japanese_tea_room.png", "by": "claude",
       "sky": "#2a2018", "ambient": "#bca07c", "sun": [-35, 25], "seat": [0, 0, 0], "cam": CAM, "items": items,
       "keyboard": [KX, 0.72, 0.5], "mouse": [KX - 0.47, 0.7, 0.5], "look_chat": [1.0, 1.25, 2.0], "look_screen": [0.0, 1.1, 2.0]}

# CHECK: world anchor -> where it lands vs the reference pixel (x over the 1376-wide picture area starting at 80, y over 1024)
CHECK = {"chair top L": ([-0.3, 1.07, -0.25], (770, 492)), "chair top R": ([0.3, 1.07, -0.25], (1010, 492)),
         "keyboard L": ([KX - 0.33, 0.70, 0.6], (395, 880)), "keyboard R": ([KX + 0.33, 0.70, 0.6], (1180, 880)),
         "platform front L": ([-1.9, 0.0, ZB], (565, 555)), "platform top C": ([0.27, PH, ZB], (857, 505)),
         "lintel bottom C": ([0.27, LB, ZB], (857, 185)), "left screens top far": ([XL, 2.15, ZB], (545, 195)),
         "left wall floor near": ([XL, 0.0, -2.3], (420, 620)), "post foot": ([XP, 0.0, ZB + 0.12], (1183, 560)),
         "door left foot": ([3.6, 0.0, ZR], (1340, 560)), "scroll top": ([0.3, SB + 1.53, ZA], (880, 205)),
         "scroll bottom": ([0.3, SB, ZA], (880, 455)), "teapot": ([-1.0, PH + 0.15, -3.95], (675, 460)),
         "vase": ([1.45, PH + 0.2, -3.95], (1045, 450)), "mic head": (MHEAD, (1240, 600)), "mat border": ([0.3, 0.0, -2.7], (880, 602)),
         "desk back C": ([0.0, 0.64, 0.3], (800, 775)), "shoji win top": ([3.0, 1.05 + 0.8, ZR], (1270, 270))}
if __name__ == '__main__':
    o = project(CAM["p"], CAM["look"], CAM["fov"], {k: v[0] for k, v in CHECK.items()})
    for k, (w, (px, py)) in CHECK.items():
        print('%-22s at (%4d, %4d)  ref (%4d, %4d)' % (k, o[k][0] * 1376 + 80, o[k][1] * 1024, px, py))
    json.dump(rec, open(OUT, 'w', encoding='utf-8'), indent=1)
    print(len(items), 'items ->', os.path.abspath(OUT))
