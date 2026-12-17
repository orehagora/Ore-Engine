"""Usage: python tools/ore_map_review.py PATH_TO_JSON

Generate a local HTML report and refresh the report catalog. Image paths
are relative to the UTF-8 manifest. Keep the source images available.
"""

import argparse
import html
import json
import os
from pathlib import Path
import re
from urllib.parse import quote


REPORTS = Path(__file__).resolve().parents[1] / "work" / "map-reviews"
SAFE_ID = re.compile(r"[A-Za-z0-9][A-Za-z0-9_-]*")
IMAGE_FIELDS = ("reference", "game", "visit")
ROOT_FIELDS = set("id title revision rows cols overview cells".split())
CELL_FIELDS = set("id row col reference game visit camera status bounds edges".split())


def check(condition, message):
    if not condition:
        raise ValueError(message)


def image_url(value, source, output):
    check(isinstance(value, str), "Image paths must be strings")
    if not value:
        return None
    path = Path(value)
    check(not path.anchor, f"Image path must be relative: {value}")
    path = (source / path).resolve()
    if not path.is_file():
        return None
    return quote(Path(os.path.relpath(path, output)).as_posix(), safe="/")


def load_manifest(path):
    data = json.loads(path.read_text(encoding="utf-8"))
    check(isinstance(data, dict) and data.keys() == ROOT_FIELDS, "Invalid manifest fields")
    for key in ("id", "title", "revision"):
        check(isinstance(data[key], str), f"{key} must be a string")
    report_id = data["id"]
    check(bool(SAFE_ID.fullmatch(report_id)), "Invalid report id")
    reserved = {"con", "prn", "aux", "nul", *(f"{p}{i}" for p in ("com", "lpt") for i in range(1, 10))}
    check(report_id.lower() not in reserved, "Reserved report id")
    output = REPORTS / report_id
    check(output.resolve() == REPORTS.resolve() / report_id, "Unsafe report directory")
    rows, cols = data["rows"], data["cols"]
    check(type(rows) is int and rows > 0 and type(cols) is int and cols > 0, "Invalid grid dimensions")
    check(isinstance(data["cells"], list), "cells must be an array")
    ids, positions = set(), set()
    data["overview"] = image_url(data["overview"], path.parent, output)
    for cell in data["cells"]:
        check(isinstance(cell, dict) and CELL_FIELDS - {"visit"} <= cell.keys() <= CELL_FIELDS,
              "Invalid cell fields")
        cell_id, row, col = cell["id"], cell["row"], cell["col"]
        check(isinstance(cell_id, str) and SAFE_ID.fullmatch(cell_id), "Invalid cell id")
        check(type(row) is int and 0 <= row < rows and type(col) is int and 0 <= col < cols,
              f"Cell {cell_id} is outside the grid")
        check(cell_id.casefold() not in ids and (row, col) not in positions,
              f"Duplicate cell id or position: {cell_id}")
        ids.add(cell_id.casefold())
        positions.add((row, col))
        for field in ("camera", "status", "bounds"):
            check(isinstance(cell[field], str), f"{cell_id}.{field} must be a string")
        check(isinstance(cell["edges"], list) and all(
            isinstance(edge, str) and SAFE_ID.fullmatch(edge) for edge in cell["edges"]
        ), f"Invalid edges for {cell_id}")
        for field in IMAGE_FIELDS:
            cell[field] = image_url(cell.get(field, ""), path.parent, output)
    return data, output


def rebuild_catalog():
    links = []
    for directory in sorted(REPORTS.iterdir(), key=lambda path: path.name.casefold()):
        if SAFE_ID.fullmatch(directory.name) and (directory / "index.html").is_file():
            name = html.escape(directory.name)
            links.append(f'<li><a href="{name}/index.html">{name}</a></li>')
    (REPORTS / "index.html").write_text(
        '<!doctype html><html lang="en"><meta charset="utf-8">'
        '<meta name="viewport" content="width=device-width,initial-scale=1">'
        '<title>Ore map reviews</title><style>body{color-scheme:dark;background:#10151f;'
        'color:#eef2fa;font:1rem system-ui;max-width:50rem;margin:3rem auto;padding:0 1rem}'
        'a{color:#8ee5d2}li{padding:.4rem}</style><h1>Ore map reviews</h1><ul>'
        + "".join(links) + "</ul></html>", encoding="utf-8"
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("manifest", type=Path)
    args = parser.parse_args()
    try:
        data, output = load_manifest(args.manifest.resolve())
        template = Path(__file__).with_suffix(".html").read_text(encoding="utf-8")
        payload = json.dumps(data, ensure_ascii=True).replace("<", r"\u003c")
        output.mkdir(parents=True, exist_ok=True)
        (output / "index.html").write_text(template.replace("__ORE_MANIFEST__", payload, 1), encoding="utf-8")
        rebuild_catalog()
    except (OSError, ValueError, RuntimeError) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
