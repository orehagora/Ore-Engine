"""Generate Signal Cistern's fixed Ore level from its room and socket rules."""

import argparse
from collections import deque
from itertools import product
import json
from pathlib import Path
from random import Random


ROOT = Path(__file__).resolve().parents[1]
LEVEL = ROOT / "library/layouts/levels/signal_cistern.json"
BRIEF = "res://library/build_plans/games/signal_cistern.md"
CELLS = tuple(product(range(3), repeat=2))
DIRECTIONS = ((0, -1), (1, 0), (0, 1), (-1, 0))
ENTRY, KEY, HUB, RELAY, RELEASE = (1, 2), (2, 2), (1, 1), (0, 1), (1, 0)
HEIGHT = {RELAY: 1}
ANCHORS = {
    ENTRY: "Entry", KEY: "Amber bay", HUB: "Intake gallery",
    RELAY: "Raised relay", RELEASE: "Release chamber",
}
REQUIRED = (
    (ENTRY, KEY, "wide"), (ENTRY, HUB, "intake"),
    (HUB, RELAY, "ramp"), (HUB, RELEASE, "release"),
)
OPTIONAL = ((ENTRY, (0, 2)), (HUB, (2, 1)), (RELEASE, (2, 0)))
WIDTH = {"cap": 0, "wide": 3, "niche": 2, "intake": 2, "release": 2, "ramp": 2}
WALL_THICKNESS = 0.48  # Keeps walls visible to Ore's 1 m navigation sampling at grid boundaries.


def neighbour(cell, direction):
    dx, dz = DIRECTIONS[direction]
    return cell[0] + dx, cell[1] + dz


def solve(seed):
    """Collapse compatible signed-off room variants. Equal sockets share an edge."""
    options = {cell: [{"cap"} for _ in DIRECTIONS] for cell in CELLS}
    for a, b, socket in REQUIRED + tuple((a, b, "niche") for a, b in OPTIONAL):
        direction = DIRECTIONS.index((b[0] - a[0], b[1] - a[1]))
        choices = {"cap", socket} if socket == "niche" else {socket}
        options[a][direction] = options[b][(direction + 2) % 4] = choices
    return collapse(options, seed)


def collapse(options, seed):
    """Collapse ordered directional socket options to one compatible variant per occupied cell."""
    cells = sorted(options)
    domains = {cell: list(product(*(sorted(edge) for edge in edges))) for cell, edges in options.items()}
    rng = Random(seed)
    open_cells = [cell for cell in cells if len(domains[cell]) > 1]
    while open_cells:
        fewest = min(len(domains[cell]) for cell in open_cells)
        cell = rng.choice([cell for cell in open_cells if len(domains[cell]) == fewest])
        choices = domains[cell]
        weights = [2 ** variant.count("niche") for variant in choices]
        domains[cell] = rng.choices(choices, weights=weights)[0:1]
        queue = deque([cell])
        while queue:
            here = queue.popleft()
            for direction in range(4):
                there = neighbour(here, direction)
                if there not in domains:
                    continue
                allowed = {variant[direction] for variant in domains[here]}
                compatible = [variant for variant in domains[there] if variant[(direction + 2) % 4] in allowed]
                if not compatible:
                    raise ValueError(f"Seed {seed}: incompatible socket at {here} → {there}")
                if compatible != domains[there]:
                    domains[there] = compatible
                    queue.append(there)
        open_cells = [cell for cell in open_cells if len(domains[cell]) > 1]
    return {cell: variants[0] for cell, variants in domains.items() if any(edge != "cap" for edge in variants[0])}


def reachable(rooms, blocked):
    seen = {ENTRY}
    queue = deque(seen)
    while queue:
        cell = queue.popleft()
        for direction, socket in enumerate(rooms[cell]):
            next_cell = neighbour(cell, direction)
            if socket != "cap" and socket not in blocked and next_cell not in seen:
                seen.add(next_cell)
                queue.append(next_cell)
    return seen


def validate(rooms):
    for cell, edges in rooms.items():
        for direction, socket in enumerate(edges):
            other = neighbour(cell, direction)
            if socket != "cap" and (other not in rooms or rooms[other][(direction + 2) % 4] != socket):
                raise ValueError(f"Unmatched socket at {cell} facing {direction}")
    before_key = reachable(rooms, {"intake", "release"})
    before_relay = reachable(rooms, {"release"})
    if KEY not in before_key or HUB in before_key or RELAY not in before_relay or RELEASE in before_relay:
        raise ValueError("A prerequisite is missing or a gate can be bypassed")
    if reachable(rooms, set()) != rooms.keys():
        raise ValueError("A room is disconnected")


def box(position, size, color, **extra):
    return {"p": position, "s": size, "c": color, **extra}


def model(name, position, **extra):
    return {"glb": f"res://assets/level/{name}/{name}.glb", "p": position, **extra}


def shell(rooms):
    items = []
    joints = {}
    half_wall = WALL_THICKNESS / 2
    for cell, edges in sorted(rooms.items()):
        x, z = ((index - 1) * 8 for index in cell)
        floor = HEIGHT.get(cell, 0)
        items.append(box([x, (floor - 0.4) / 2, z], [8, floor + 0.4, 8],
                         "#527475" if cell in (RELAY, RELEASE) else "#50626c"))
        for direction, socket in enumerate(edges):
            other = neighbour(cell, direction)
            if other in rooms and cell > other:
                continue
            dx, dz = DIRECTIONS[direction]
            edge_x, edge_z = x + dx * 4, z + dz * 4
            opening = WIDTH[socket]
            end = 4 - half_wall
            panels = [(-end, end)] if not opening else [(-end, -opening / 2), (opening / 2, end)]
            top = 2.8 + max(floor, HEIGHT.get(other, 0))
            for side in (-4, 4):
                joint = (edge_x + abs(dz) * side, edge_z + abs(dx) * side)
                joints[joint] = max(top, joints.get(joint, 0))
            for lo, hi in panels:
                middle, length = (lo + hi) / 2, hi - lo
                position = [edge_x + abs(dz) * middle, (top - 0.4) / 2, edge_z + abs(dx) * middle]
                size = [WALL_THICKNESS, top + 0.4, length] if dx else [length, top + 0.4, WALL_THICKNESS]
                items.append(box(position, size, "#688486" if opening else "#45595f"))
            if socket in ("intake", "release"):
                # The lintel covers the seam above and behind the arch without obstructing headroom.
                items.append(box([edge_x, 2.53, edge_z], [2, 0.54, WALL_THICKNESS], "#688486"))
    for (x, z), top in sorted(joints.items()):
        items.append(box([x, (top - 0.4) / 2, z], [WALL_THICKNESS, top + 0.4, WALL_THICKNESS], "#45595f"))
    return items


def level_record(seed):
    rooms = solve(seed)
    validate(rooms)
    items = shell(rooms)
    items.extend([
        model("kit_ramp_stone", [-3, 0.1, 0], yaw=90, c={"body": "#9bb0a2"}),
        model("crate", [9.5, 0, 10.5], c={"wood": "#99744b"}),
        model("pipe_run", [2.5, 0, 3.56], yaw=180,
              c={"pipe": "#7b939e", "bracket": "#48535f", "flange": "#516875", "valve": "#d39c62"}),
        {"kind": "key", "id": "amber_key", "p": [9, 0.15, 7], "key": "amber", "c": {"key": "#edb740"}},
        {"kind": "locked_door", "id": "intake_gate", "p": [0, 0, 4], "key": "amber",
         "open": [0, -2.5, 0], "c": {"stone": "#8d8973", "door": "#bd7f2f"}},
        model("signal_arch_infill", [0, 0, 4], ghost=1, c={"infill": "#688486"}),
        {"kind": "switch", "id": "west_relay", "p": [-9, 1, 0], "sets": "relay_live",
         "c": {"base": "#707d83", "knob": "#64d3ac"}},
        {"kind": "door", "id": "release_gate", "p": [0, 0, -4], "flag": "relay_live",
         "open": [0, -2.5, 0], "c": {"stone": "#769096", "door": "#36796d"}},
        model("signal_arch_infill", [0, 0, -4], ghost=1, c={"infill": "#688486"}),
        model("sg_pad", [0, 0, -11], ghost=1, c={"red": "#296b60", "white": "#e5d8a2"}),
    ])
    # A five-pixel-wide X drapes over the three-pipe stand-in. It is purely visual.
    for x, y in product(range(-2, 3), repeat=2):
        if abs(x) == abs(y):
            items.append(box([round(2.5 + x * 0.08, 2), round(0.42 + y * 0.08, 2), 3.38],
                             [0.075, 0.075, 0.025], "#ff55ab", ghost=1, glow=1))

    return {
        "from": BRIEF,
        "generation": {
            "algorithm": "seeded socket WFC",
            "seed": seed,
            "cell_m": 8,
            "achievement_route_target_min": [3, 5],
            "wall_openings": {
                "centers_xz": [[0, 4], [0, -4]],
                "wall_cutout_width_m": 2,
                "outer_arch_radius_m": 0.98,
                "springline_m": 1.45,
                "original_frame": "door_dungeon",
                "profile_infill": "signal_arch_infill",
            },
            "rooms": [
                {"cell": cell, "name": ANCHORS.get(cell, "Side alcove"),
                 "height_m": HEIGHT.get(cell, 0), "sockets_nesw": rooms[cell]}
                for cell in sorted(rooms)
            ],
        },
        "level": {
            "start": [0, 0.05, 9.5],
            "goal": [0, 0, -11],
            "items": items,
            "triggers": [
                {"id": "starting_note", "bot": False, "when": {"enter": [0, 0, 9.5], "r": 1.5},
                 "do": [{"say": "FIND THE AMBER KEY\nRAISE THE RELAY\nREACH THE RELEASE PAD", "for": 7}]},
                {"id": "reached_release", "when": [{"flag": "relay_live"},
                    {"enter": [0, 0, -7], "size": [8, 1.5, 5.5]}],
                 "do": [{"set": "entered_release"}]},
            ],
        },
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--seed", type=int, default=47)
    parser.add_argument("--out", type=Path, default=LEVEL)
    args = parser.parse_args()
    if args.out.exists() and json.loads(args.out.read_text(encoding="utf-8")).get("hand"):
        parser.error(f"{args.out} contains hand edits. Generate to a separate file to review and merge.")
    record = level_record(args.seed)
    args.out.write_text(json.dumps(record, indent=2) + "\n", encoding="utf-8")
    print(f"Seed {args.seed} produced {len(record['generation']['rooms'])} rooms and "
          f"{len(record['level']['items'])} placed items in {args.out}")


if __name__ == "__main__":
    main()
