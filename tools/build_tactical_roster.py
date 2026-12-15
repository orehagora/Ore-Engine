"""Export the authored tactical roster as editable Ore blocks, guides and PNGs."""

from copy import deepcopy
from dataclasses import dataclass
import json
from math import atan2, cos, degrees, dist, hypot, pi, radians, sin
from pathlib import Path

from time import perf_counter

from PIL import Image, ImageColor, ImageDraw

from build_title_achievements import lookup as title_achievements
from build_title_rosters import lookup as title_roster
from grid_map_document import font
from tactical_roster_drafts import DRAFTS, GROUND_OBSTACLES, HALLWAY_JOGS
from title_playtime import load as load_playtimes, map_timing

ROOT = Path(__file__).resolve().parents[1]
LIB = ROOT / "library"
PLANS = LIB / "build_plans/games"
LEVELS = LIB / "layouts/levels"
ASSETS = {item["name"]: item for item in json.loads((ROOT / "assets/index.json").read_text(encoding="utf-8-sig"))
          if all(key in item for key in ("name", "path", "size"))}
EPS = 1e-6
MAX_HALLWAY_RUN = 40
MIN_HALLWAY_FLOOR = 4.2
TEAMS = {"ATT": "#ff786e", "DEF": "#69bfff"}
SITE_SURFACES = {
    "Bind": "brick", "Split": "metal_plate", "Ascent": "flagstone", "Icebox": "concrete",
    "Breeze": "sand", "Fracture": "gravel", "Pearl": "flagstone", "Lotus": "cobblestone",
    "Sunset": "brick", "Abyss": "metal_plate", "Corrode": "metal_plate",
    "Haven": "asphalt", "Summit": "concrete",
}
RIOT_NOTES = {
    "Bind": ("Riot’s Bind design discussion", "en-gb/news/dev/the-creation-of-split/"),
    "Split": ("Riot’s Split design notes", "en-gb/news/dev/the-creation-of-split/"),
    "Fracture": ("Riot’s Fracture design notes", "en-gb/news/dev/controlled-ruptures-making-valorant-s-fracture/"),
    "Lotus": ("Riot’s Lotus design notes", "en-us/news/dev/lotus-unearthing-valorant-s-lost-city/"),
    "Sunset": ("Riot’s Sunset B revisions", "en-us/news/game-updates/valorant-patch-notes-9-08/"),
    "Summit": ("Riot’s Summit launch notes", "en-gb/news/game-updates/valorant-patch-notes-13-00/"),
}


def add(a, b):
    return a[0] + b[0], a[1] + b[1]


def sub(a, b):
    return a[0] - b[0], a[1] - b[1]


def mul(a, n):
    return a[0] * n, a[1] * n


def cross(a, b):
    return a[0] * b[1] - a[1] * b[0]


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1]


def edges(poly):
    return zip(poly, poly[1:] + poly[:1])


def unit(a):
    return mul(a, 1 / hypot(*a))


def normal(a):
    return -a[1], a[0]


def rectangle(a, b, width, extension=0):
    direction = unit(sub(b, a))
    n = mul(normal(direction), width / 2)
    a, b = sub(a, mul(direction, extension)), add(b, mul(direction, extension))
    return [sub(a, n), sub(b, n), add(b, n), add(a, n)]


@dataclass(frozen=True)
class HallwayRun:
    start: tuple
    end: tuple
    width: float
    source: int

    @property
    def join(self):
        return min(self.width / 2, 3)

    @property
    def length(self):
        return dist(self.start, self.end)

    @property
    def built_length(self):
        return self.length + 2 * self.join


def hallway_routes(draft, centres):
    jogs = HALLWAY_JOGS[draft.reference]
    routes = []
    for route_index, (name, width, nodes) in enumerate(draft.routes):
        points = [centres[node] if isinstance(node, str) else node for node in nodes]
        runs = []
        for source, (a, b) in enumerate(zip(points, points[1:])):
            bends = [a, *jogs.get((route_index, source), ()), b]
            for start, end in zip(bends, bends[1:]):
                # Alternate passing stretches and tighter links. Keep very narrow catwalks
                # traversable and leave the existing moving divider seated in its jambs.
                offset = (-1.1, .4, 1.6, -.5)[(route_index + len(runs)) % 4]
                section_width = max(MIN_HALLWAY_FLOOR, round(width + offset, 1))
                if draft.door:
                    direction = sub(end, start)
                    to_door = sub(draft.door[0], start)
                    if abs(cross(to_door, unit(direction))) < .05 and 0 <= dot(to_door, direction) <= dot(direction, direction):
                        section_width = width
                run = HallwayRun(start, end, section_width, source)
                if run.built_length > MAX_HALLWAY_RUN + EPS:
                    raise ValueError(f"{draft.name}: {name} run {len(runs) + 1} measures {run.built_length:.2f} m")
                runs.append(run)
        # A seam between parallel floor blocks does not break a hallway.
        rooms = {centres[node] for node in nodes if isinstance(node, str)}
        first = 0
        longest = 0
        for index, run in enumerate(runs):
            if index and (run.start in rooms or
                          dot(unit(sub(run.end, run.start)), unit(sub(runs[index - 1].end, runs[index - 1].start))) < .995):
                first = index
            length = sum(part.length for part in runs[first:index + 1]) + runs[first].join + run.join
            if length > MAX_HALLWAY_RUN + EPS:
                raise ValueError(f"{draft.name}: {name} uninterrupted runs {first + 1}–{index + 1} measure {length:.2f} m")
            longest = max(longest, length)
        routes.append((name, runs, longest))
    return routes


def gate_run(runs, source, fraction):
    candidates = [run for run in runs if run.source == source]
    if len(candidates) == 1:
        return candidates[0], fraction
    along = fraction * sum(run.length for run in candidates)
    for run in candidates:
        if along <= run.length:
            # Set a gate back from the widening and wall joint at a new turn.
            inset = min(3, run.length * .22)
            return run, max(inset, min(run.length - inset, along)) / run.length
        along -= run.length
    raise ValueError("Gate position falls outside its hallway")


def clipped_room(centre, w, d, cut):
    nw, ne, se, sw = cut if isinstance(cut, tuple) else (cut,) * 4
    return list(dict.fromkeys(add(centre, p) for p in [
        (-w + nw, -d), (w - ne, -d), (w, -d + ne), (w, d - se),
        (w - se, d), (-w + sw, d), (-w, d - sw), (-w, -d + nw),
    ]))


def inside(poly, p):
    return all(cross(sub(b, a), sub(p, a)) >= -EPS for a, b in edges(poly))


def overlap(a, b, clearance):
    for polygon in (a, b):
        for start, end in edges(polygon):
            axis = unit(normal(sub(end, start)))
            a_projection = [dot(axis, p) for p in a]
            b_projection = [dot(axis, p) for p in b]
            if max(a_projection) + clearance < min(b_projection) or max(b_projection) + clearance < min(a_projection):
                return False
    return True


def rotated_footprint(at, width, depth, yaw):
    angle = radians(yaw)
    return [add(at, (x * cos(angle) + z * sin(angle), -x * sin(angle) + z * cos(angle)))
            for x, z in clipped_room((0, 0), width / 2, depth / 2, 0)]


@dataclass(frozen=True)
class ObstacleReference:
    name: str
    footprint: list
    model: dict
    envelope: tuple
    sidecar: str
    role: str


def ground_obstacle(entry, routes):
    name, asset, placement, yaw, scale, role = entry
    model = ASSETS[asset]
    asset_path = ROOT / model["path"].removeprefix("res://")
    sidecar = json.loads(asset_path.with_suffix(".json").read_text(encoding="utf-8-sig"))
    collision = tuple(v * scale for v in sidecar["solid"])
    envelope = tuple(v * scale for v in model["size"])
    passing = None
    if len(placement) == 4:
        route, run_index, fraction, side = placement
        run = routes[route][1][run_index]
        angle = radians(yaw)
        cross_width = collision[0] * abs(sin(angle)) + collision[2] * abs(cos(angle))
        free = run.width - 2 - cross_width - .32
        if free < 2:
            raise ValueError(f"{name}: leaves only {free:.2f} m of passing room")
        step = unit(sub(run.end, run.start))
        centre = add(run.start, mul(sub(run.end, run.start), fraction))
        across = mul(normal(step), side)
        inset = run.width / 2 - 1 - .32 - cross_width / 2
        at = add(centre, mul(across, inset))
        passing = point3(add(centre, mul(across, 1 + free / 2 - run.width / 2)), .99)
        yaw += degrees(atan2(-step[1], step[0]))
        floor = .99
    else:
        at, floor = placement, 1
    pos = point3(at, floor)
    props = {"glb": model["path"], "p": pos, "yaw": round(yaw, 6), "scale": scale}
    footprint = rotated_footprint(at, collision[0], collision[2], yaw)
    return ObstacleReference(name, footprint, props, envelope, "Solid box " + fmt(collision) + " m", role), collision, passing


def boundary(polygons):
    """Split convex input edges at intersections and keep the union contour."""
    segments = [edge for poly in polygons for edge in edges(poly)]
    output = {}
    for a, b in segments:
        d = sub(b, a)
        length = dot(d, d)
        splits = [0., 1.]
        for c, e in segments:
            v, offset = sub(e, c), sub(c, a)
            det = cross(d, v)
            if abs(det) > EPS:
                t, u = cross(offset, v) / det, cross(offset, d) / det
                if EPS < t < 1 - EPS and -EPS <= u <= 1 + EPS:
                    splits.append(t)
            elif abs(cross(d, offset)) < EPS:
                for endpoint in (c, e):
                    t = dot(sub(endpoint, a), d) / length
                    if EPS < t < 1 - EPS:
                        splits.append(t)
        splits.sort()
        outside = mul(unit(normal(d)), -.002)
        for t, u in zip(splits, splits[1:]):
            if (u - t) * hypot(*d) < .003:
                continue
            p = add(add(a, mul(d, (t + u) / 2)), outside)
            if not any(inside(poly, p) for poly in polygons):
                start, end = (tuple(round(v, 5) for v in add(a, mul(d, f))) for f in (t, u))
                output[start, end] = None
    return list(output)


def point3(xz, y=1):
    return [round(xz[0], 5), y, round(xz[1], 5)]


def polygon_block(label, poly, low, high, texture, color):
    # Ore has exact box collision for rotated runs and passage panels.
    if len(poly) == 4:
        a, b, c, d = poly
        edge, other = sub(b, a), sub(d, a)
        if abs(dot(edge, other)) < EPS and dist(c, add(b, other)) < EPS:
            centre = mul(add(a, c), .5)
            yaw = (degrees(atan2(-edge[1], edge[0])) + 180) % 360 - 180
            item = {"block": True, "label": label, "p": point3(centre, (low + high) / 2),
                    "s": [round(hypot(*edge), 5), high - low, round(hypot(*other), 5)],
                    "texture": texture, "c": color}
            if abs(yaw) > EPS:
                item["yaw"] = round(yaw, 6)
            return item
    x, z = map(min, zip(*poly))
    w, d = max(p[0] for p in poly) - x, max(p[1] for p in poly) - z
    local = [((a - x) / w, (b - z) / d) for a, b in poly]
    cuts = []
    for a, b in edges(local):
        n = mul(unit(normal(sub(b, a))), -1)
        offset = dot(n, a)
        if any(dot(n, corner) > offset + EPS for corner in [(0, 0), (0, 1), (1, 0), (1, 1)]):
            cuts.append([round(n[0], 9), 0, round(n[1], 9), round(offset, 9)])
    item = {"block": True, "label": label, "p": point3((x + w / 2, z + d / 2), (low + high) / 2),
            "s": [round(w, 5), high - low, round(d, 5)], "texture": texture, "c": color}
    if cuts:
        item["cuts"] = cuts
    return item


def preview(draft, pieces, gates, sites, spawns, grid, obstacles, path):
    width, height = 1700, 1018
    canvas = Image.new("RGB", (width, height), "#111b24")
    draw = ImageDraw.Draw(canvas)
    draw.text((38, 24), draft.name.upper(), fill="#f2f6f5", font=font(42, True))
    draw.text((40, 83), "ORE TACTICAL MAP   /   " + draft.reference.upper() + " GAMEPLAY STUDY",
              fill="#aebfc8", font=font(17, True))
    draw.rectangle((40, 130, 852, 890), fill="#0c141d")
    draw.rectangle((874, 130, 1660, 890), fill="#0b141d")
    gx, _, gz = grid

    def projector(stereo):
        if stereo:
            def raw(x, y, z):
                depth = (x + z) / (gx + gz)
                factor = 1 / (0.76 + depth * .56)
                return ((x - z) * .92 - (gx - gz) * .35) * factor, ((x + z) * .43 - 36 - y * 1.8) * factor
            left, top, right, bottom = 895, 193, 1639, 854
        else:
            def raw(x, y, z):
                return x, z
            left, top, right, bottom = 61, 194, 830, 855
        corners = [raw(x, 0, z) for x in (0, gx) for z in (0, gz)]
        min_x, min_z = map(min, zip(*corners))
        max_x, max_z = map(max, zip(*corners))
        scale = min((right - left) / (max_x - min_x), (bottom - top) / (max_z - min_z))
        return lambda x, y, z: ((left + right) / 2 + (raw(x, y, z)[0] - (min_x + max_x) / 2) * scale,
                                (top + bottom) / 2 + (raw(x, y, z)[1] - (min_z + max_z) / 2) * scale)

    def fill_shade(color, scale):
        return tuple(int(c * scale) for c in ImageColor.getrgb(color))

    def disk(p, text, color, r=12, text_color="#101820"):
        x, z = p
        draw.ellipse((x - r, z - r, x + r, z + r), fill=color, outline="#101820", width=2)
        draw.text((x, z), text, fill=text_color, anchor="mm", font=font(14, True))

    for stereo, heading, x in [(False, "OVERHEAD  /  4 M GRID", 60), (True, "PERSPECTIVE  /  FROM SOUTH-EAST", 894)]:
        draw.text((x, 150), heading, fill="#d4e0e8", font=font(20, True))
        p = projector(stereo)
        for layer in (0, 1, 2):
            if layer == 1 and not stereo:
                for x in range(0, gx + 1, 4):
                    draw.line((p(x, 1, 0), p(x, 1, gz)), fill="#34434d" if x % 16 == 0 else "#2a353d")
                    if x % 16 == 0:
                        draw.text(p(x, 1, 0), str(x), fill="#a3b3bd", font=font(12), anchor="mb")
                for z in range(0, gz + 1, 4):
                    draw.line((p(0, 1, z), p(gx, 1, z)), fill="#34434d" if z % 16 == 0 else "#2a353d")
                    if z % 16 == 0:
                        draw.text(p(0, 1, z), str(z), fill="#a3b3bd", font=font(12), anchor="rm")
            subset = [piece for piece in pieces if piece[0] == layer]
            if stereo and layer == 2:
                subset.sort(key=lambda item: sum(x + z for x, z in item[1]) / len(item[1]))
            for _, poly, lo, hi, color in subset:
                top = [p(x, hi, z) for x, z in poly]
                if stereo:
                    for a, b in edges(poly):
                        if cross(sub(b, a), (1, 1)) < 0:
                            side = [p(*v) for v in [(a[0], lo, a[1]), (b[0], lo, b[1]),
                                                    (b[0], hi, b[1]), (a[0], hi, a[1])]]
                            draw.polygon(side, fill=fill_shade(color, .59))
                draw.polygon(top, fill=color)
        if draft.door:
            at, size, _, _ = draft.door
            poly = rectangle(add(at, (0, -size[2] / 2)), add(at, (0, size[2] / 2)), size[0])
            draw.polygon([p(x, 5, z) for x, z in poly], fill="#e4a061")
        for gate in gates:
            pts = [p(x, 3 if stereo else 1, z) for x, z in (gate["a"], gate["b"])]
            draw.line(pts, fill=TEAMS[gate["team"]], width=5)
        for site in sites:
            x, _, z = site["at"]
            radius = site["radius"]
            circle = [p(x + radius * cos(i / 12 * pi), 1.03, z + radius * sin(i / 12 * pi)) for i in range(24)]
            draw.line(circle + circle[:1], fill="#ebf4e4", width=2)
            disk(p(x, 1, z), site["name"], "#d6eed8")
        for team, starts in zip(TEAMS, spawns):
            x, y, z = starts[0]
            disk(p(x, y, z), team, TEAMS[team], 18)
        for i, (at, _) in enumerate(draft.marks, 1):
            a = p(at[0], 2.4 if stereo else 1, at[1])
            b = a[0] + 20, a[1] - 24
            draw.line((a, b), fill="#ffe18d", width=2)
            disk(b, str(i), "#ffe18d")
        if not stereo:
            for i, obstacle in enumerate(obstacles, 1):
                x, _, z = obstacle.model["p"]
                x, z = p(x, 1, z)
                draw.text((x, z), f"C{i:02}", fill="#101820", stroke_width=2, stroke_fill="#dce8de",
                          anchor="mm", font=font(12, True))

    draw.text((40, 913), "SETUP GATES", fill="#aebfc8", font=font(17, True))
    for i, (color, label) in enumerate([(TEAMS["ATT"], "Attack staging"), (TEAMS["DEF"], "Defence approaches"),
                                         ("#d6eed8", "Plant area"), ("#ffe18d", "Reference comparison mark"),
                                         ("#e4a061", "Breakable divider")]):
        if i == 4 and not draft.door:
            break
        x = 40 + i * 277
        draw.rounded_rectangle((x, 944, x + 18, 957), 3, fill=color)
        draw.text((x + 27, 940), label, fill="#e2ebef", font=font(17))
    draw.text((40, 974), "C01, C02 …  Obstacle IDs match the obstacle sheet and placement guide.",
              fill="#aebfc8", font=font(17))
    canvas.save(path, optimize=True)


def obstacle_sheet(draft, obstacles, path):
    width, row_height = 1460, 260
    canvas = Image.new("RGB", (width, 114 + row_height * len(obstacles)), "#101923")
    draw = ImageDraw.Draw(canvas)
    draw.text((36, 24), draft.name.upper(), fill="#f2f6f5", font=font(37, True))
    draw.text((38, 75), "OBSTACLE REFERENCES AND ORE MODEL MATCHES", fill="#b8c9ce", font=font(18, True))
    for index, obstacle in enumerate(obstacles):
        name, poly = obstacle.name, obstacle.footprint
        model, envelope = obstacle.model, obstacle.envelope
        at = model["p"]
        y = 114 + index * row_height
        draw.rectangle((36, y, 1423, y + row_height - 16), fill="#192633")
        draw.text((57, y + 16), name, fill="#edf1ef", font=font(24, True))
        draw.text((58, y + 54), "COLLISION FOOTPRINT / XZ", fill="#b8c9ce", font=font(15, True))
        x, _, z = at
        scale = min(20, 132 / max(abs(px - x) for px, _ in poly), 49 / max(abs(pz - z) for _, pz in poly))
        draw.polygon([(200 + (px - x) * scale, y + 151 + (pz - z) * scale) for px, pz in poly],
                     fill=draft.palette[2], outline="#e7ebe9", width=2)
        draw.text((58, y + 212), fmt(at) + "   " + obstacle.role, fill="#c8d5d8", font=font(15))
        draw.text((369, y + 54), "PROFILE / Y", fill="#b8c9ce", font=font(15, True))
        block_height = max(0, at[1] - 1)
        height_scale = 135 / (block_height + envelope[1])
        shoulder = y + 213 - block_height * height_scale
        if block_height:
            draw.rectangle((374, shoulder, 542, y + 213), fill=draft.palette[2])
        draw.rectangle((412, shoulder - envelope[1] * height_scale, 504, shoulder), outline="#e8edef", width=2)
        draw.text((590, y + 54), "ORE MODEL", fill="#b8c9ce", font=font(15, True))
        draw.text((590, y + 89), Path(model["glb"]).stem.replace("_", " "), fill="#edf1ef", font=font(23, True))
        draw.text((590, y + 131), f"Yaw {model['yaw']:g}°   Scale {model['scale']:g}", fill="#c8d5d8", font=font(17))
        draw.text((590, y + 166), f"Model bounds {fmt(envelope)} m", fill="#c8d5d8", font=font(17))
        draw.text((590, y + 200), obstacle.sidecar, fill="#c8d5d8", font=font(15))
        asset_path = ROOT / model["glb"].removeprefix("res://")
        thumbnail = asset_path.with_name("sheet.png")
        if thumbnail.is_file():
            with Image.open(thumbnail) as source:
                art = source.convert("RGB")
                art.thumbnail((480, 181), Image.Resampling.LANCZOS)
                canvas.paste(art, (1150 - art.width // 2, y + 39))
    canvas.save(path, optimize=True)


def compare_shapes(entries, path):
    """A north-up silhouette sheet with one metre scale and one palette."""
    card_width, card_height = 385, 288
    canvas = Image.new("RGB", (4 * card_width + 36, 4 * card_height + 104), "#111b24")
    draw = ImageDraw.Draw(canvas)
    draw.text((24, 20), "ORE TACTICAL MAP SHAPES", fill="#f4f6f7", font=font(36, True))
    draw.text((25, 69), "NORTH UP  /  SAME METRE SCALE  /  A, B AND C MARK PLANT SITES",
              fill="#a8bac3", font=font(17, True))
    scale = min(1.8, (card_width - 32) / max(max(x for poly in plan for x, _ in poly) -
                                              min(x for poly in plan for x, _ in poly) for _, plan, _ in entries))
    for index, (draft, plan, sites) in enumerate(entries):
        left = 19 + index % 4 * card_width
        top = 110 + index // 4 * card_height
        draw.rectangle((left, top, left + card_width - 9, top + card_height - 8), fill="#0c151d")
        draw.text((left + 12, top + 12), draft.name, fill="#eaf1ee", font=font(21, True))
        draw.text((left + 12, top + 41), draft.reference, fill="#8dafbb", font=font(15))
        points = [p for poly in plan for p in poly]
        centre_x = (min(x for x, _ in points) + max(x for x, _ in points)) / 2
        centre_z = (min(z for _, z in points) + max(z for _, z in points)) / 2

        def project(point):
            return left + (card_width - 9) / 2 + (point[0] - centre_x) * scale, top + 168 + (point[1] - centre_z) * scale

        for poly in plan:
            draw.polygon([project(point) for point in poly], fill="#7c9cab")
        for site in sites:
            point = project(site["at"][::2])
            draw.ellipse((point[0] - 7, point[1] - 7, point[0] + 7, point[1] + 7), fill="#f4f5e8")
            draw.text(point, site["name"], fill="#101820", anchor="mm", font=font(10, True))
        if index == 0:
            draw.line((left + 15, top + 262, left + 15 + 20 * scale, top + 262), fill="#cfdee5", width=2)
            draw.text((left + 20 + 20 * scale, top + 262), "20 m", fill="#cfdee5", anchor="lm", font=font(13))
    canvas.save(path, optimize=True)


def export(draft, base):
    started = perf_counter()
    if not draft.shape.strip() or not draft.style.strip():
        raise ValueError(f"{draft.name}: written shape and style are required")
    key = draft.name.lower().replace(" ", "_")
    playtimes = load_playtimes(LIB)
    target = playtimes["maps"].get(key)
    if target is None:
        raise ValueError(f"{draft.name}: set the match timing before exporting the layout")
    try:
        goals = title_achievements(key, LIB)["achievements"]
        roster = title_roster(key, LIB)
    except KeyError as exc:
        raise ValueError(f"{draft.name}: plan the match achievements and roster before exporting the layout") from exc
    goal_ids = {goal["id"] for goal in goals}
    slot_ids = {slot["id"] for slot in roster["actors"]}
    if any(binding["achievement_id"] not in goal_ids or not set(binding["slot_ids"]) <= slot_ids
           for binding in roster["achievement_bindings"]):
        raise ValueError(f"{draft.name}: resolve the roster's achievement targets before exporting the layout")
    timing = map_timing(target, playtimes["titles"][target["parent"]])
    warm, wall, pale = draft.palette
    centres = {name: spec[0] for name, spec in draft.rooms.items()}
    routes = hallway_routes(draft, centres)
    room_parts = [(name, draft.footprints.get(name) or clipped_room(*spec)) for name, spec in draft.rooms.items()]
    passages = [(name, rectangle(run.start, run.end, run.width, run.join))
                for name, runs, _ in routes for run in runs]
    floor_parts = passages + room_parts
    plan = [poly for _, poly in floor_parts]
    grid = [max(16, (int(max(x for poly in plan for x, _ in poly)) // 4 + 2) * 4), 14,
            max(16, (int(max(z for poly in plan for _, z in poly)) // 4 + 2) * 4)]
    blocks, pieces = [], []
    schedule = {name: [] for name in ("Ground", "Walking surface", "Wall runs and joints", "Cover and elevation")}

    def place(section, label, poly, lo, hi, texture, color, layer):
        blocks.append(polygon_block(label, poly, lo, hi, texture, color))
        pieces.append((layer, poly, lo, hi, color))
        schedule[section].append((poly, blocks[-1], lo, hi))

    x, _, z = grid
    slab = [(2, 2), (x - 2, 2), (x - 2, z - 2), (2, z - 2)]
    place("Ground", "G00 datum slab", slab, 0, .5, "concrete", "#23313a", 0)
    for i, (name, poly) in enumerate(floor_parts, 1):
        is_site = name in ("A", "B", "C")
        named = f"{name} site" if is_site else {"T": "Attack staging", "D": "Defence staging"}.get(name, name)
        wall_rgb = ImageColor.getrgb(wall)
        floor_color = "#" + "".join(f"{min(230, int(channel * .76 + 31)):02x}" for channel in wall_rgb)
        color = warm if is_site else wall if len(name) == 1 else floor_color
        high = 1 if len(name) == 1 else .99
        place("Walking surface", f"F{i:02} {named}", poly, .5, high,
              SITE_SURFACES[draft.reference] if is_site else draft.floor, color, 0)
    outline = boundary(plan)
    for i, (a, b) in enumerate(outline, 1):
        poly = rectangle(a, b, 2, .17)
        place("Wall runs and joints", f"W{i:02} 2 m run", poly, .5, draft.wall_height, draft.substrate, wall, 2)
    for i, point in enumerate(dict.fromkeys(p for seg in outline for p in seg), 1):
        # The octagon overlaps both runs even at an acute vertex.
        poly = [add(point, (cos(n * pi / 4) * .92, sin(n * pi / 4) * .92)) for n in range(8)]
        place("Wall runs and joints", f"J{i:02} sealed join", poly, .5, draft.wall_height, draft.substrate, wall, 2)
    obstacles = []
    for i, (label, at, w, d, height, yaw, asset) in enumerate(draft.cover, 1):
        angle = radians(yaw)
        poly = [add(at, (x * cos(angle) + z * sin(angle), -x * sin(angle) + z * cos(angle)))
                for x, z in clipped_room((0, 0), w / 2, d / 2, min(w, d) * .21)]
        name = f"C{i:02} {label}"
        place("Cover and elevation", name, poly, 1, 1 + height, draft.substrate, pale, 2)
        model = ASSETS[asset]
        asset_path = ROOT / model["path"].removeprefix("res://")
        collision = json.loads(asset_path.with_suffix(".json").read_text(encoding="utf-8-sig"))
        mx, my, mz = model["size"]
        scale = round(min(w * .72 / mx, d * .72 / mz, 1.25 / my), 3)
        envelope = tuple(size * scale for size in (mx, my, mz))
        pos = point3(at, 1 + height)
        props = {"label": name + " model", "glb": model["path"], "p": pos, "yaw": yaw, "scale": scale}
        if collision.get("solid"):
            sidecar = "Solid box " + fmt(v * scale for v in collision["solid"]) + " m"
        else:
            props["ghost"] = 1
            sidecar = "Shaped base supplies collision"
        blocks.append(props)
        obstacles.append(ObstacleReference(name, poly, props, envelope, sidecar, "Authored screen"))
        cap = [add(at, (x * cos(angle) + z * sin(angle), -x * sin(angle) + z * cos(angle)))
               for x, z in clipped_room((0, 0), envelope[0] / 2, envelope[2] / 2, 0)]
        pieces.append((2, cap, pos[1], pos[1] + envelope[1], warm))
    ropes = []
    for i, (label, at, (w, d), foot, top) in enumerate(draft.decks, 1):
        poly = clipped_room(at, w / 2, d / 2, 0)
        # Leave the approach outside the deck so the rope can lift without obstruction.
        place("Cover and elevation", f"H{i:02} {label}", poly, 1, top, "metal_plate", pale, 2)
        ropes.append({"at": list(foot), "foot": point3(foot), "top": point3(at, top), "low": 1, "high": top})
    sites = []
    for label in ("A", "B", "C"):
        if label in centres:
            sites.append({"name": label, "at": point3(centres[label]), "radius": 2.4,
                          "hold": point3(add(centres[label], (3, -3)))})
    obstacle_checks = []
    solids = [poly for _, poly, lo, _, _ in pieces if lo >= 1]
    solids.extend(poly for poly, _, _, _ in schedule["Wall runs and joints"])
    for entry in GROUND_OBSTACLES[draft.reference]:
        ref, collision, passing = ground_obstacle(entry, routes)
        name = f"C{len(obstacles) + 1:02} {ref.name}"
        poly = ref.footprint
        if not all(any(inside(polygon, p) for polygon in plan) for p in poly):
            raise ValueError(f"{draft.name}: {name} extends off the walking floor")
        if any(overlap(poly, polygon, .12) for polygon in solids):
            raise ValueError(f"{draft.name}: {name} overlaps another obstacle or a wall")
        ref.model["label"] = name + " model"
        at = ref.model["p"]
        blocks.append(ref.model)
        solids.append(poly)
        obstacles.append(ObstacleReference(name, poly, ref.model, ref.envelope, ref.sidecar, ref.role))
        check = {"at": at, "height": collision[1]}
        if passing:
            check["passing"] = passing
        obstacle_checks.append(check)
        visual = rotated_footprint(at[::2], ref.envelope[0], ref.envelope[2], ref.model["yaw"])
        pieces.append((2, visual, at[1], at[1] + ref.envelope[1], warm))
    screen_checks = []
    for site in sites:
        plant = centres[site["name"]]
        nearest = min(draft.cover, key=lambda prop: dist(plant, prop[1]))
        cover = nearest[1]
        approach = add(cover, mul(unit(sub(cover, plant)), 3))
        screen_checks.append({"site": site["name"], "cover": point3(cover), "approach": point3(approach, 2.65),
                              "plant": point3(plant, 2.65)})
    offsets = [(0, 0), (-4, -2), (4, -2), (-4, 2), (4, 2)]
    spawns = [[point3(add(centres[key], offset)) for offset in offsets] for key in ("T", "D")]
    gates = []
    walls = [poly for poly, _block, _lo, _hi in schedule["Wall runs and joints"]]
    for route, i, t, team in draft.gates:
        label, runs, _ = routes[route]
        run, fraction = gate_run(runs, i, t)
        a, b = run.start, run.end
        centre = add(a, mul(sub(b, a), fraction))
        n = normal(unit(sub(b, a)))
        ends = []
        for side in (-1, 1):
            for offset in range(1, int((run.width + 6) * 20)):
                point = add(centre, mul(n, offset * .05 * side))
                if any(inside(poly, point) for poly in walls):
                    ends.append(point3(add(point, mul(n, .42 * side)))[::2])
                    break
        if len(ends) != 2:
            raise ValueError(f"{draft.name}: {label} gate has no solid termination")
        gates.append({"a": ends[0], "b": ends[1],
                      "team": team, "route": label})
    doors = []
    if draft.door:
        at, size, front, hp = draft.door
        doors.append({"at": point3(at, 1 + size[1] / 2), "size": list(size),
                      "front": point3(front), "hp": hp, "c": "#e4a061"})
    regions = []
    for label, poly in room_parts:
        name = {"T": "ATTACK STAGING", "D": "DEFENCE STAGING", "M": "MID", "N": "NORTH STAGING",
                "E": "EAST POCKET", "W": "WEST POCKET", "J": "WAITING BAY"}.get(label, f"SITE {label}")
        regions.append({"name": name, "box": [list(map(min, zip(*poly))), list(map(max, zip(*poly)))]})
    for name, runs, _ in routes:
        middle = runs[len(runs) // 2]
        x, z = mul(add(middle.start, middle.end), .5)
        half = middle.width / 2
        regions.append({"name": name.upper(), "box": [[x - half, z - half], [x + half, z + half]]})
    chokes = list(dict.fromkeys(tuple(point3(p)) for _, runs, _ in routes for run in runs for p in (run.start, run.end)))
    spec = {"name": draft.name, "shape": draft.shape, "style": draft.style,
            "sites": sites, "spawns": spawns, "barriers": gates, "chokes": chokes,
            "doors": doors, "ropes": ropes, "regions": regions, "sky": pale, "ambient": "#c1cbd4",
            "sun": [-47, 38], "fog_range": [100, 190], "screen_checks": screen_checks,
            "obstacle_checks": obstacle_checks}
    level = deepcopy(base)
    level["edit_grid"] = {"size": grid, "step": 1}
    level["tactical"].update({"maps": [spec], "title_was": draft.name.upper(), "menu_title": draft.name.upper()})
    level["start"] = spawns[0][0]
    level["items"] = blocks
    (LEVELS / f"{key}.json").write_text(json.dumps({
        "from": f"res://library/build_plans/games/{key}.md", "level": level,
    }, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    preview(draft, pieces, gates, sites, spawns, grid, obstacles, PLANS / f"{key}_preview.png")
    obstacle_sheet(draft, obstacles, PLANS / f"{key}_obstacles.png")
    guide(draft, key, routes, gates, sites, spawns, grid, schedule, doors, ropes, obstacles, timing)
    return key, perf_counter() - started, (draft, plan, sites)


def fmt(values):
    return "(" + ", ".join(f"{v:.3f}".rstrip("0").rstrip(".") for v in values) + ")"


def guide(draft, key, routes, gates, sites, spawns, grid, schedule, doors, ropes, obstacles, timing):
    r = draft.reference
    notes = ""
    if r in RIOT_NOTES:
        title, url = RIOT_NOTES[r]
        notes = f" · [{title}](https://playvalorant.com/{url})"
    lines = [
        f"Generate a set of rules to create a map in 'VALORANT — {r}' using the Ore engine map editor",
        "", f"# {draft.name}", "",
        f"Open **{draft.name}** in Ore’s game prompt. Open **F2 → Level** to edit the placed blocks.",
        "", f"[Riot map guide](https://playvalorant.com/en-us/maps/) · "
        f"[Standard minimaps](https://wiki.playvalorant.com/en-us/Maps#Standard) · "
        f"[{r} map and feature notes](https://wiki.playvalorant.com/en-us/{r}){notes} · "
        "[Ore tactical map rules](../TACTICAL_MAP_RULESET.md)",
        "", "## Play-time target", "", timing,
        "[Match and achievement timing](../../titles/PLAYTIME_TARGETS.md#valorant)", "",
        "## Actor and object roster", "",
        "Place attacker and defender starts and the objective interactions for the shared match roles.",
        "[Roles, animations, mechanics and achievement targets](../../titles/ACTOR_ROSTERS.md#valorant)", "",
        "## Shape and visual style", "", draft.shape, "", draft.style, "",
        "## Reference comparison", "",
    ]
    for i, (at, description) in enumerate(draft.marks, 1):
        lines.append(f"{i}. **{fmt(at)} X/Z.** {description}")
    lines.extend(["", f"![Marked overhead and perspective of {draft.name}]({key}_preview.png)", "",
                  "## Ground-first coordinate guide", "",
                  f"Set grid size to **{fmt(grid)} m**, cell size **1 m**, and select **Top**. "
                  "Coordinates use X east, Y up and Z south. Build the datum slab first, then lay the walking floor. "
                  "Passage panels at Y 0.99 overlap at bends and tuck under the rooms at Y 1. "
                  "Set blocks from the centre and size columns. "
                  "For clipped pieces, the ordered vertices give the final plan in X/Z. Enter each non-box edge "
                  "as a Top (Z / X) cut with the inner side retained. The editable level stores the precise cuts.",
                  ""])
    for heading, entries in schedule.items():
        lines.extend([f"### {heading}", "", "| Piece | Centre XYZ | Size XYZ | Y range | X/Z outline | Material |",
                  "|---|---|---|---|---|---|"])
        for poly, block, lo, hi in entries:
            outline = " → ".join(fmt(p) for p in poly) if "cuts" in block else f"Box, yaw {block.get('yaw', 0):g}°"
            lines.append(f"| {block['label']} | {fmt(block['p'])} | {fmt(block['s'])} | {lo:g}–{hi:g} | "
                         f"{outline} | {block['texture']} |")
        lines.append("")
    all_runs = [run for _, runs, _ in routes for run in runs]
    clear = [run.width - 2 for run in all_runs]
    lines.extend(["## Routes and setup", "",
                  f"Straight hallway runs are capped at **{MAX_HALLWAY_RUN} m** including end joins. "
                  f"The longest run in this plan is **{max(longest for _, _, longest in routes):.2f} m**. "
                  f"Nominal clear widths span **{min(clear):g}–{max(clear):g} m**. "
                  "The clear widths subtract the two inward wall faces from each panel width. Turns and room mouths "
                  "may open wider, and cover or closed barriers can narrow a local crossing.", "",
                  "| Route and run | Centreline X/Z | Length with joins | Nominal clear width |",
                  "|---|---|---:|---:|"])
    for name, runs, _ in routes:
        for index, run in enumerate(runs, 1):
            lines.append(f"| {name} {index} | {fmt(run.start)} → {fmt(run.end)} | "
                         f"{run.built_length:.2f} m | {run.width - 2:g} m |")
    lines.extend(["", "| Buy gate | Side | Endpoints X/Z |", "|---|---|---|"])
    for gate in gates:
        lines.append(f"| {gate['route']} | {gate['team']} | {fmt(gate['a'])} → {fmt(gate['b'])} |")
    lines.extend(["", "| Plant area | Centre XYZ | Radius | Defender hold XYZ |", "|---|---|---:|---|"])
    for site in sites:
        lines.append(f"| {site['name']} | {fmt(site['at'])} | {site['radius']} m | {fmt(site['hold'])} |")
    lines.append("")
    for name, starts in zip(("Attack", "Defence"), spawns):
        lines.append(f"- {name} spawns at " + ", ".join(fmt(p) for p in starts) + ".")
    for door in doors:
        lines.append(f"- The divider at {fmt(door['at'])} measures {fmt(door['size'])} m and resets closed every round.")
    for rope in ropes:
        lines.append(f"- Hold Use at {fmt(rope['foot'])} to climb to {fmt(rope['top'])}. "
                     "The usual floor route is available in both directions.")
    lines.extend(["", "## Obstacle references and placements", "",
                  f"![Obstacle references and Ore model matches]({key}_obstacles.png)", "",
                  "Authored screens use cut bases. Ground-mounted models use their native sidecar collision. "
                  "Passing cover is offset to one side of the lane. The plan and sheet share obstacle IDs.", "",
                  "| ID and purpose | Ore model | Position XYZ | Yaw | Scale | Collision above base |",
                  "|---|---|---|---:|---:|---|"])
    for obstacle in obstacles:
        model = obstacle.model
        lines.append(f"| {obstacle.name} ({obstacle.role}) | `{model['glb']}` | {fmt(model['p'])} | "
                     f"{model['yaw']:g}° | {model['scale']:g} | {obstacle.sidecar} |")
    lines.extend(["", "## Playtest", "",
                  "Use the roster verification results for the setup and open routes. In team rounds, "
                  "measure opening and rear rotation times, test each numbered decision, and compare "
                  "plant-edge sightlines at standing and crouched height.", ""])
    (PLANS / f"{key}.md").write_text("\n".join(lines), encoding="utf-8")


def register(keys):
    path = LIB / "prompts.json"
    raw = path.read_bytes()
    newline = b"\r\n" if b"\r\n" in raw else b"\n"
    data = json.loads(raw)
    marker = b'\t\t"frozen tundra": {'
    blocks = []
    for draft, key in zip(DRAFTS, keys):
        prompt = draft.name.lower()
        expected = {"by": "hand", "genre": "Walking sim", "level_file": f"res://library/layouts/levels/{key}.json",
                    "prompt": prompt, "tags": ["tactical", "shooter", "plant", "defuse"], "title": draft.name.upper()}
        if prompt in data["game"]:
            if data["game"][prompt] != expected:
                raise ValueError(f"Existing prompt differs: {prompt}")
            continue
        entry = json.dumps({prompt: expected}, indent="\t").splitlines()[1:-1]
        blocks.extend(("\t" + line) for line in entry[:-1])
        blocks.append("\t" + entry[-1] + ",")
    if blocks:
        if raw.count(marker) != 1:
            raise ValueError("Could not locate the prompt insertion point")
        raw = raw.replace(marker, newline.join(s.encode() for s in blocks) + newline + marker)

    # Replace only Ember Court's map list. Keep the existing game settings and prompt ordering.
    content = raw.decode("utf-8")
    game_marker = '\t\t"valorant": '
    start = content.index(game_marker) + len(game_marker)
    decoder = json.JSONDecoder()
    _, end = decoder.raw_decode(content, start)
    tactical_start = content.index('\t\t\t"tactical": {', start, end)
    map_marker = '\t\t\t\t"maps": '
    start = content.index(map_marker, tactical_start, end) + len(map_marker)
    _, end = decoder.raw_decode(content, start)
    choices = [{"name": draft.name, "level_file": f"res://library/layouts/levels/{key}.json"}
               for draft, key in zip(DRAFTS, keys)]
    lines = json.dumps(choices, indent="\t", ensure_ascii=False).splitlines()
    rotation = newline.decode().join([lines[0], *["\t" * 4 + line for line in lines[1:]]])
    updated = (content[:start] + rotation + content[end:]).encode("utf-8")
    if updated != path.read_bytes():
        path.write_bytes(updated)


if __name__ == "__main__":
    base = json.loads((LEVELS / "pilot_archive/foundry_row.json").read_text(encoding="utf-8"))["level"]
    keys = []
    shapes = []
    for draft in DRAFTS:
        key, seconds, shape = export(draft, base)
        keys.append(key)
        shapes.append(shape)
        print(f"{draft.name}\t{seconds:.3f} s", flush=True)
    register(keys)
    compare_shapes(shapes, LIB / "build_plans/tactical_map_shapes.png")
