"""Calibrate an isolated OreEngine/ore_room pair using native room boxes."""

import argparse
import copy
import json
from pathlib import Path
import subprocess

from PIL import Image, ImageChops


PPM = 300
POSES = {
    "front": ([0, .95, 4], [0, .95, 0], [0, 1, 0]),
    "profile": ([4, .95, 0], [0, .95, 0], [0, 1, 0]),
    "overhead": ([0, 4, 0], [0, 0, 0], [0, 0, -1]),
}


def fixture(view):
    eye, target, up = POSES[view]
    scene = {
        "cam": {"mode": "registered_raw", "projection": "orthographic", "eye": eye,
                "target": target, "up": up, "frame_px": [724, 724], "px_per_m": PPM},
        "sky": "#101820", "ambient": "#ffffff", "sun_strength": 0, "items": [],
    }
    controls = []

    def box(point, size):
        scene["items"].append({"p": point, "s": size, "c": "#f0c080", "ghost": 1})

    def marker(name, point, x, y):
        box(point, [2 / PPM] * 3)
        controls.append((name, (x - 1, y - 1, x + 1, y + 1)))

    def ruler(name, x, y, width, height, depth, visible=True):
        # Deliberately signed, independent world-space fixture placement for each pose.
        u, v = (x - 362) / PPM, (362 - y) / PPM
        sw, sh, thin = width / PPM, height / PPM, .02
        if view == "front":
            box([u, .95 + v, depth], [sw, sh, thin])
        elif view == "profile":
            box([depth, .95 + v, -u], [thin, sh, sw])
        else:
            box([u, depth, -v], [sw, thin, sh])
        expected = (int(x - width / 2), int(y - height / 2),
                    round(x + width / 2), round(y + height / 2))
        controls.append((name, expected if visible else None))

    if view == "overhead":
        marker("root", [0, 0, 0], 362, 362)
        marker("+Z forward is down", [0, 0, .45], 362, 497)
        marker("+X is right", [.45, 0, 0], 497, 362)
    else:
        marker("deck root", [0, 0, 0], 362, 647)
        marker("crown", [0, 1.90, 0], 362, 77)
        if view == "front":
            marker("sole A", [-.3, 0, 0], 272, 647)
            marker("sole B", [.3, 0, 0], 452, 647)
        else:
            marker("+Z forward is left", [0, .95, .45], 227, 362)

    for depth, y, x in ((.60, 242, 122), (-.60, 272, 602)):
        ruler(f"1 m horizontal, depth offset {depth:+.2f} m", 362, y, 300, 4, depth)
        ruler(f"1 m vertical, depth offset {depth:+.2f} m", x, 362, 4, 300, depth)
    ruler("subpixel marker at sample centre", 433.5, 519.5, .6, .6, .3)
    ruler("subpixel marker between sample centres", 437.0, 519.5, .6, .6, .3, visible=False)
    return scene, controls


def measure(mask, region):
    left, top, right, bottom = region
    bounds = mask.crop((left - 1, top - 1, right + 1, bottom + 1)).getbbox()
    return tuple(n + offset for n, offset in zip(bounds, (left - 1, top - 1) * 2)) if bounds else None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("shell", type=Path, help="Isolated OreEngine.exe with the test ore_room.exe beside it")
    parser.add_argument("output", type=Path, help="New evidence directory")
    args = parser.parse_args()
    output = args.output.resolve()
    (output / "data" / "library").mkdir(parents=True)
    failures = []

    def check(name, actual, expected):
        ok = actual == expected
        print(f"{'PASS' if ok else 'FAIL'} {name}: {actual!s} (expected {expected!s})", flush=True)
        if not ok:
            failures.append(name)

    def capture(name, scene, command="room-registered", flags=(), code=0):
        record, image = [output / (name + extension) for extension in (".json", ".png")]
        record.write_text(json.dumps(scene, indent=2) + "\n", encoding="utf-8")
        invocation = [str(args.shell.resolve()), "--data", str(output / "data"),
                      "--judge", command, str(record), "--out", str(image), *flags]
        result = subprocess.run(invocation, capture_output=True, text=True, timeout=60,
                                creationflags=subprocess.CREATE_NO_WINDOW)
        print(f"{subprocess.list2cmdline(invocation)}\n{result.stdout}{result.stderr}", end="", flush=True)
        check(f"{name} exit", result.returncode, code)
        check(f"{name} PNG present", image.is_file(), code == 0)
        return image if image.is_file() and code == 0 else None

    for view in POSES:
        scene, controls = fixture(view)
        path = capture(view, scene)
        if not path:
            continue
        with Image.open(path) as image:
            check(f"{view} native format", (image.format, image.mode, image.size), ("PNG", "RGBA", (724, 724)))
            rgb = image.convert("RGB")
        mask = ImageChops.difference(rgb, Image.new("RGB", rgb.size, (16, 24, 32)))
        for name, expected in controls:
            region = expected if expected else (437, 519, 438, 520)
            check(f"{view} {name}", measure(mask, region), expected)

    overhead, _ = fixture("overhead")
    flipped = copy.deepcopy(overhead)
    flipped["cam"]["up"] = [0, 0, 1]
    path = capture("overhead-up-reversed", flipped)
    if path:
        with Image.open(path) as image:
            reversed_mask = ImageChops.difference(image.convert("RGB"), Image.new("RGB", image.size, (16, 24, 32)))
        check("reversed up rotates +Z to image-up", measure(reversed_mask, (361, 226, 363, 228)), (361, 226, 363, 228))
        check("reversed up rotates +X to image-left", measure(reversed_mask, (226, 361, 228, 363)), (226, 361, 228, 363))

    perspective, _ = fixture("front")
    perspective["cam"] = {"p": [0, .95, 4], "look": [0, .95, 0]}
    path = capture("ordinary-perspective", perspective, command="room")
    if path:
        with Image.open(path) as image:
            check("ordinary captioned preview size", image.size, (480, 356))
            check("ordinary caption strip", image.getpixel((479, 355)), (21, 22, 26, 255))

    capture("reject-perspective", perspective, code=1)
    capture("reject-panel-path", overhead, command="room", code=1)
    capture("reject-preview-flags", overhead, flags=("--view", "side"), code=2)
    for name, updates in (
        ("missing-up", {"up": None}),
        ("parallel-up", {"up": [0, 1, 0]}),
        ("coincident-eye", {"eye": [0, 0, 0]}),
        ("unsupported-size", {"frame_px": [1000000, 724]}),
        ("fractional-size", {"frame_px": [724.5, 724]}),
        ("invalid-scale", {"px_per_m": 0}),
        ("wrong-projection", {"projection": "perspective"}),
    ):
        invalid = copy.deepcopy(overhead)
        invalid["cam"].update(updates)
        capture(f"reject-{name}", invalid, code=1)

    print(f"RESULT {'FAIL' if failures else 'PASS'} ({len(failures)} failures)")
    return bool(failures)


if __name__ == "__main__":
    raise SystemExit(main())
