"""Build the original articulated Floodworks insects as native Ore GLBs."""
import json
import math
import struct
from pathlib import Path

OUTPUT = Path(__file__).resolve().parents[1] / "assets/games/hollow_knight/models"

# Hand drafted side profiles. The numbers run around the shell, clockwise from
# the rear shoulder. Every profile has separately tapered front and rear faces.
CARAPACE = [(-.48, .23), (-.32, .45), (.02, .5), (.37, .39), (.49, .16),
            (.40, -.17), (.22, -.37), (-.12, -.45), (-.39, -.29), (-.51, -.02)]
WEEVIL = [(-.51, .17), (-.28, .45), (.1, .48), (.38, .33), (.38, .12),
          (.64, .02), (.73, -.16), (.53, -.24), (.23, -.17), (.11, -.37),
          (-.29, -.34), (-.46, -.17)]
MOTH = [(-.48, .18), (-.28, .37), (.11, .48), (.40, .30), (.47, .08),
        (.26, -.24), (.03, -.43), (-.22, -.37), (-.44, -.16)]
MANTIS = [(-.48, .32), (-.29, .48), (.24, .47), (.53, .30), (.45, .05),
          (.16, -.16), (.05, -.50), (-.16, -.37), (-.31, -.08)]
ROACH = [(-.65, .05), (-.51, .30), (-.22, .43), (.27, .39), (.54, .17),
         (.60, -.01), (.43, -.27), (.05, -.39), (-.35, -.32), (-.54, -.16)]
FIREFLY = [(-.43, .24), (-.24, .49), (.17, .47), (.46, .25), (.48, -.02),
           (.27, -.28), (.06, -.46), (-.16, -.37), (-.41, -.13)]
WING = [(.06, .08), (-.15, .18), (-.42, .12), (-.73, -.03), (-.92, -.30),
        (-.74, -.43), (-.52, -.41), (-.26, -.29), (-.08, -.12)]
CAPE = [(.12, .04), (-.04, .06), (-.19, -.09), (-.29, -.32), (-.49, -.59),
        (-.39, -.65), (-.24, -.64), (-.14, -.55), (-.04, -.62), (.15, -.49),
        (.13, -.25)]
CLAW = [(-.13, -.08), (-.12, .11), (.08, .19), (.33, .15), (.44, .02),
        (.32, -.08), (.19, -.04), (.24, -.18), (.07, -.20)]
BLADE = [(-.11, -.10), (-.15, .06), (-.02, .14), (.24, .13), (.48, .02),
         (.39, -.12), (.28, -.07), (.18, -.22), (-.02, -.22)]
BLACK = "#17232c"
IVORY = "#e9dec0"
GOLD = "#f5b42b"


def normal(a, b, c):
    u = [b[k] - a[k] for k in range(3)]
    v = [c[k] - a[k] for k in range(3)]
    cross = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2],
             u[0] * v[1] - u[1] * v[0])
    magnitude = math.sqrt(sum(s * s for s in cross))
    if magnitude < 1e-8:
        raise ValueError("Degenerate triangle")
    return [s / magnitude for s in cross]


def loft(profile, width, height, depth, sculpt):
    """Close an asymmetric beveled silhouette using four drafted depth sections."""
    cx = sum(x for x, _ in profile) / len(profile)
    cy = sum(y for _, y in profile) / len(profile)
    rings = []
    for z, span, drift in [(-.5, .55, -.04), (-.32, .88, -.025),
                           (.16, 1.0, 0), (.5, .64, .035)]:
        rings.append([((cx + (x - cx) * span + drift) * width,
                       (cy + (y - cy) * span - drift * .55) * height,
                       depth * (z + sculpt * x)) for x, y in profile])
    result = []
    count = len(profile)
    for near, far in zip(rings, rings[1:]):
        for i in range(count):
            nxt = (i + 1) % count
            result.extend([(near[i], far[i], far[nxt]), (near[i], far[nxt], near[nxt])])
    for ring, front in [(rings[0], False), (rings[-1], True)]:
        hub = tuple(sum(v[k] for v in ring) / count for k in range(3))
        for i in range(count):
            a, b = ring[i], ring[(i + 1) % count]
            result.append((hub, b, a) if front else (hub, a, b))
    return result


def bend(path, depth):
    """Draft a taper with a broad inset section and distinct elbow and tip."""
    right, left = [], []
    for i, (x, y, radius) in enumerate(path):
        start, end = path[max(0, i - 1)], path[min(i + 1, len(path) - 1)]
        dx, dy = end[0] - start[0], end[1] - start[1]
        span = math.hypot(dx, dy)
        right.append((x - dy * radius / span, y + dx * radius / span))
        left.append((x + dy * radius / span, y - dx * radius / span))
    profile = right + left[::-1]
    area = sum(x * ny - nx * y for (x, y), (nx, ny) in zip(profile, profile[1:] + profile[:1]))
    return loft(profile if area < 0 else profile[::-1], 1, 1, depth, .12)


class Asset:
    def __init__(self, name):
        self.name = name
        self.nodes = []
        self.meshes = []
        self.accessors = []
        self.views = []
        self.parts = {}
        self.joints = set()
        self.buffer = bytearray()
        self.joint("root", None)
        self.joint("body", "root")

    def node(self, name, parent, pos):
        entry = {"name": name, "translation": pos}
        if parent is not None:
            link = next(n for n in self.nodes if n["name"] == parent)
            link.setdefault("children", []).append(len(self.nodes))
        self.nodes.append(entry)
        return entry

    def joint(self, name, parent, pos=(0, 0, 0)):
        self.node(name, parent, pos)
        self.joints.add(name)

    def data(self, values, fmt, kind, extrema=False):
        flat = [x for row in values for x in row]
        payload = struct.pack("<" + fmt * len(flat), *flat)
        view = len(self.views)
        self.views.append({"buffer": 0, "byteOffset": len(self.buffer), "byteLength": len(payload)})
        self.buffer.extend(payload)
        entry = {"bufferView": view, "componentType": 5126 if fmt == "f" else 5125,
                 "count": len(values), "type": kind}
        if extrema:
            entry["min"] = [min(row[k] for row in values) for k in range(len(values[0]))]
            entry["max"] = [max(row[k] for row in values) for k in range(len(values[0]))]
        self.accessors.append(entry)
        return len(self.accessors) - 1

    def mesh(self, name, parent, pos, color, triangles):
        node = self.node(name, parent, pos)
        positions, normals, uvs = [], [], []
        for tri in triangles:
            positions.extend(tri)
            normals.extend([normal(*tri)] * 3)
            uvs.extend([(x * 2 + z, y * 2 - z) for x, y, z in tri])
        channels = {"POSITION": self.data(positions, "f", "VEC3", True),
                    "NORMAL": self.data(normals, "f", "VEC3"),
                    "TEXCOORD_0": self.data(uvs, "f", "VEC2")}
        index = self.data([(i,) for i in range(len(positions))], "I", "SCALAR")
        material = len(self.parts)
        self.meshes.append({"primitives": [{"attributes": channels, "indices": index,
                                            "material": material}]})
        node["mesh"] = len(self.meshes) - 1
        self.parts[name] = color

    def plate(self, name, parent, pos, color, profile, width, height, depth, sculpt=.14):
        self.mesh(name, parent, pos, color, loft(profile, width, height, depth, sculpt))

    def branch(self, name, parent, pos, color, path, depth):
        self.mesh(name, parent, pos, color, bend(path, depth))

    def save(self, clips):
        materials = []
        for color in self.parts.values():
            rgb = [int(color[i:i+2], 16) / 255 for i in (1, 3, 5)]
            linear = [(c / 12.92) if c <= .04045 else ((c + .055) / 1.055) ** 2.4 for c in rgb]
            materials.append({"pbrMetallicRoughness": {"baseColorFactor": [*linear, 1],
                                                        "metallicFactor": 0}})
        gltf = {"asset": {"version": "2.0"}, "scene": 0, "scenes": [{"nodes": [0]}],
                "nodes": self.nodes, "meshes": self.meshes, "materials": materials,
                "accessors": self.accessors, "bufferViews": self.views,
                "buffers": [{"byteLength": len(self.buffer)}]}
        definition = json.dumps(gltf, separators=(",", ":")).encode()
        definition += b" " * (-len(definition) % 4)
        size = 28 + len(definition) + len(self.buffer)
        header = struct.pack("<4sIII4s", b"glTF", 2, size, len(definition), b"JSON")
        bin_header = struct.pack("<I4s", len(self.buffer), b"BIN\0")
        (OUTPUT / (self.name + ".glb")).write_bytes(header + definition + bin_header + self.buffer)
        (OUTPUT / (self.name + ".json")).write_text(json.dumps(
            {"parts": self.parts, "clips": clips}, indent=2) + "\n", encoding="utf-8")


def head(asset, height, profile, color, size, eyes, antenna, x=.08):
    w, h, d = size
    asset.joint("head", "body", (x, height, 0))
    asset.plate("cranial_shell", "head", (0, 0, 0), color, profile, w, h, d)
    for side, sign in [("l", -1), ("r", 1)]:
        z = sign * d * .35
        asset.plate("eye_" + side, "head", (w * .31, h * .03, z), eyes, MANTIS,
                    .27 * w, .34 * h, .26 * d)
        name = "antenna_" + side
        asset.joint(name, "head", (w * (.12 if sign > 0 else -.11), h * .32, z * .70))
        a, b = antenna
        sweep = 1 if sign > 0 else -.74
        asset.branch(name + "_shell", name, (0, 0, 0), color,
                     [(0, 0, .018), (a * sweep, b * .58, .013),
                      (a * sweep * .45 + .03, b, .006)], .04)


def limbs(asset, hip, length, color, count=2, spread=.25):
    for side, sign in [("l", -1), ("r", 1)]:
        for i in range(count):
            name = ("leg_" + side) if i == 0 else f"leg_{side}_{i + 1}"
            x = (i - (count - 1) / 2) * spread
            bend_x = (.07 if i % 2 else -.075) + sign * .055
            asset.joint(name, "body", (x, hip, sign * .115))
            asset.branch(name + "_shell", name, (0, 0, 0), color,
                         [(0, .02, .047), (bend_x, -length * .47, .043),
                          (bend_x * .40 + .05, -length * .91, .029),
                          (bend_x * .40 + .09, -length + .01, .017)], .075)


def arms(asset, height, armor, claw=CLAW, tool=False):
    for side, sign in [("l", -1), ("r", 1)]:
        name = "arm_" + side
        asset.joint(name, "body", (.09, height, sign * .15))
        asset.branch(name + "_shell", name, (0, 0, 0), armor,
                     [(0, 0, .041), (.025, -.13, .038), (.10, -.21, .032)], .076)
        asset.joint("claw_" + side, name, (.10, -.21, 0))
        asset.plate(name + "_grip", "claw_" + side, (0, 0, 0), armor, claw, .30, .27, .085)
    if tool:
        asset.joint("tool", "claw_r", (.07, 0, .032))
        asset.branch("offset_crank", "tool", (0, 0, 0), "#b37b4e",
                     [(-.03, 0, .022), (.12, -.03, .025), (.26, .14, .033), (.40, .14, .024)], .065)
        asset.plate("wooden_crank_grip", "tool", (.38, .14, 0), "#4d2e22", BLADE, .14, .15, .096)


def wings(asset, y, width, color, second_color):
    for side, sign in [("l", -1), ("r", 1)]:
        name = "wing_" + side
        asset.joint(name, "body", (-.08, y, sign * .15))
        asset.plate(name + "_membrane", name, (0, 0, 0), color if sign > 0 else second_color,
                    WING, width, width * 1.1, .077, sign * .32)
        asset.branch(name + "_vein", name, (0, 0, sign * .026), second_color,
                     [(0, .04, .026), (-width * .36, -.02, .015),
                      (-width * .82, -width * .25, .008)], .03)


def humanoid(name, profile, shell, band, eye, dimensions, antenna, cape=None, wing=None):
    asset = Asset(name)
    head_y, body_y, w, d = dimensions
    asset.plate("thorax", "body", (-.06, body_y, 0), band, profile, w, .42, d)
    asset.plate("abdomen", "body", (-.30, body_y - .08, -.028), shell, ROACH, w * .82, .34, d * .86)
    head(asset, head_y, profile, shell, (w * .83, .31, d * .81), eye, antenna)
    limbs(asset, body_y - .17, body_y - .17, shell, count=2, spread=.18)
    arms(asset, body_y + .10, shell, tool=name == "reed")
    if cape:
        asset.joint("cape", "body", (-.08, body_y + .19, .13))
        asset.plate("draped_mantle", "cape", (0, 0, 0), cape, CAPE, .95, .92, .16, -.47)
        asset.branch("mantle_binding", "cape", (0, 0, .032), "#ffdc79",
                     [(.08, .012, .018), (-.05, -.04, .013), (-.21, -.28, .012),
                      (-.36, -.48, .009)], .04)
    if wing:
        wings(asset, body_y + .14, *wing)
    return asset


def threat(name, profile, color, trim, body_y, size, antenna, attachments):
    asset = Asset(name)
    w, h, d = size
    asset.plate("armored_thorax", "body", (-.09, body_y, 0), color, profile, w, h, d)
    head(asset, body_y + h * .19, profile, trim, (w * .43, h * .62, d * .64),
         "#f6db83", antenna, x=w * .32)
    hip = max(.12, body_y - h * .24)
    limbs(asset, hip, hip, color, count=3, spread=w * .30)
    for i in range(3):
        asset.plate(f"elytron_seam_{i}", "body", (-w * (.34 - i * .12), body_y + h * .11,
                                                  d * (.29 + i * .021)),
                    trim, MANTIS, w * .19, h * .62, d * .20, -.13)
    if "wing" in attachments:
        wings(asset, body_y + h * .14, w * .82, trim, color)
    if "claw" in attachments:
        arms(asset, body_y + h * .25, trim, claw=BLADE)
    if "tail" in attachments:
        asset.joint("tail", "body", (-w * .42, body_y, 0))
        for i in range(3):
            asset.plate(f"tail_carapace_{i}", "tail", (-w * (i * .135 + .07), h * i * .09, 0),
                        trim if i == 2 else color, profile, w * (.27 - i * .025),
                        h * (.74 - i * .13), d * (.81 - i * .16))
        asset.plate("glow_tail", "tail", (-w * .38, h * .21, d * .23),
                    "#ffb541", FIREFLY, w * .21, h * .41, d * .46)
    return asset


def motion(asset):
    def clip(duration, loop, poses):
        return {"duration": duration, "loop": loop,
                "channels": {joint: keys for joint, keys in poses.items() if joint in asset.joints}}

    def arc(start, peak, end=0):
        return [[0, 0, 0, start], [.44, 0, 0, peak], [1, 0, 0, end]]

    def flap(amount):
        return [[0, 0, 0, 0], [.25, amount, 0, 12], [.75, -amount, 0, -12], [1, 0, 0, 0]]

    legs = {joint: arc(23 * (-1 if joint.endswith("l") or joint.endswith("_2") else 1),
                       -23 * (-1 if joint.endswith("l") or joint.endswith("_2") else 1),
                       23 * (-1 if joint.endswith("l") or joint.endswith("_2") else 1))
            for joint in sorted(asset.joints) if joint.startswith("leg_")}
    idle = {"head": arc(0, 5), "antenna_l": arc(0, -8), "antenna_r": arc(3, 13, 3),
            "cape": arc(0, -7), "tail": arc(0, 6), "wing_r": flap(8), "wing_l": flap(-8)}
    attack = {"arm_r": arc(40, -104), "arm_l": arc(-28, 65), "tool": arc(0, -56),
              "claw_r": arc(-12, 38), "body": arc(-8, 18), "tail": arc(10, 38),
              "head": arc(-12, -26), "wing_r": flap(40), "wing_l": flap(-40)}
    clips = {
        "idle": clip(1.7, True, idle),
        "walk": clip(.60, True, {**idle, **legs, "arm_l": arc(18, -18, 18),
                                "arm_r": arc(-16, 16, -16), "cape": arc(-9, -18, -9)}),
        "tell": clip(.52, False, {"head": arc(0, 22, 14), "arm_r": arc(0, 60, 45),
                                  "body": arc(0, -19, -12), "tail": arc(0, 32, 40),
                                  "wing_r": flap(30), "wing_l": flap(-30)}),
        "attack": clip(.45, False, attack),
        "recover": clip(.41, False, {"body": arc(13, -5), "arm_r": arc(-30, 10),
                                     "head": arc(-17, 8), "tail": arc(26, -6)}),
        "hit": clip(.27, False, {"body": arc(0, -23), "head": arc(0, -24),
                                 "antenna_r": arc(0, 25), "cape": arc(0, 26)}),
        "defeat": clip(.56, False, {"root": arc(0, -32, -68), "head": arc(0, -21, -28),
                                    "tail": arc(0, 19, 10), "cape": arc(0, 28, -5)}),
        "jump": clip(.32, False, {"body": arc(0, 14, 8), "leg_l": arc(0, -36, -23),
                                  "leg_r": arc(0, 36, 24), "cape": arc(0, 27, 15)}),
        "fall": clip(.48, True, {"cape": arc(-30, -51, -30), "arm_r": arc(0, 28),
                                 "leg_r": arc(-14, 13, -14), "leg_l": arc(15, -9, 15)}),
        "land": clip(.24, False, {"body": arc(12, -23), "leg_r": arc(9, 37),
                                   "leg_l": arc(-9, -28), "cape": arc(4, 20)}),
        "pull": clip(.50, False, {"body": arc(0, 17), "arm_r": arc(45, 105),
                                  "arm_l": arc(20, 60), "cape": arc(0, -37)}),
        "clamp": clip(.40, True, {"body": arc(-18, -24, -18), "arm_r": arc(40, 55, 40),
                                  "leg_l": arc(10, 19, 10), "leg_r": arc(-9, -16, -9)}),
        "glide": clip(.62, True, {"cape": arc(-79, -96, -79), "arm_r": arc(38, 59, 38),
                                  "leg_r": arc(-22, -31, -22), "wing_r": flap(32), "wing_l": flap(-32)}),
        "brace": clip(.75, True, {**legs, "body": arc(-17, -23, -17), "cape": arc(-31, -49, -31)}),
        "speak": clip(.72, True, {"head": arc(0, -9), "arm_r": arc(6, 54, 6),
                                  "antenna_l": arc(0, -21)}),
        "point": clip(.71, False, {"head": arc(0, -14), "arm_r": arc(0, 80, 75),
                                   "claw_r": arc(0, -36, -35)}),
        "write": clip(.91, True, {"head": arc(-16, -22, -16), "arm_r": arc(32, 44, 32),
                                  "claw_r": arc(-7, -28, -7)}),
    }
    return {name: data for name, data in clips.items() if data["channels"]}


def main():
    OUTPUT.mkdir(parents=True, exist_ok=True)
    cast = [
        humanoid("reed", CARAPACE, IVORY, "#364851", "#18343d", (.86, .53, .55, .35),
                 (.08, .18), cape=GOLD),
        humanoid("vale", WEEVIL, "#c8824e", "#414c37", "#1c2526", (.81, .52, .65, .40), (.17, .14)),
        humanoid("hollis", MOTH, "#e1cabe", "#754156", "#382139", (.85, .52, .48, .33),
                 (.13, .22), wing=(.67, "#c58e78", "#f1d9a6")),
        humanoid("daro", MANTIS, "#aed3a3", "#47674d", "#242d1b", (.94, .60, .44, .30), (.16, .21)),
        humanoid("neri", FIREFLY, "#7dadbf", "#2f5366", "#254344", (.79, .51, .51, .34),
                 (.08, .26), cape="#44888d"),
        threat("haul_crawler", ROACH, "#ad733e", "#e29349", .36, (1.12, .52, .54), (.13, .14), "tail"),
        threat("skid_fan", MOTH, "#7d6c86", "#c29cb7", .44, (.69, .43, .39), (.18, .18), "wing"),
        threat("ring_warden", MANTIS, "#527074", "#bf8561", .63, (.73, .65, .49), (.08, .24), "claw"),
        threat("lock_beetle", CARAPACE, "#2c4a58", "#82a6ad", .43, (.91, .60, .56), (.13, .12), "claw"),
        threat("flash_jack", FIREFLY, "#614a43", "#d27b38", .35, (.69, .46, .42), (.07, .19), "tail"),
        threat("drum_tender", ROACH, "#66332b", "#d7954a", .60, (1.12, .78, .69), (.07, .15), "claw tail"),
        threat("wind_meter", MOTH, "#4a5577", "#afa1b6", .62, (.82, .65, .58), (.18, .19), "wing claw"),
        threat("basin_latch", WEEVIL, "#47707a", "#82a69e", .49, (1.22, .67, .72), (.14, .13), "claw"),
        threat("release_actuator", MANTIS, "#613c37", "#ce583c", .65, (1.07, .72, .64), (.13, .18),
               "wing claw tail"),
    ]
    for asset in cast:
        asset.save(motion(asset))
    print(f"Wrote {len(cast)} articulated Floodworks models to {OUTPUT}")


if __name__ == "__main__":
    main()
