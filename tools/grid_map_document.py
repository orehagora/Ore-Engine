"""Editable square-cell floor plans and orthographic image rendering."""

import json
import math
import tempfile
from dataclasses import dataclass, field
from functools import lru_cache
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont


SQUARE = ((0, 0), (1, 0), (1, 1), (0, 1))
FULL_CELL = (SQUARE,)
MAX_CELLS = 128
MAX_FLOORS = 12
EPSILON = 1e-8
PAPER = "#101b24"
BACKGROUND = "#0a121a"
LINE = "#233743"
TEXT = "#eaf6f8"
MUTED = "#9bb4c0"
COLORS = ("#58c7bd", "#f1b678", "#a1a9fb", "#b9d67d", "#f68fa7", "#82c3f3")


def clip_polygon(polygon, a, b, keep_left=True):
    """Keep one side of a directed line in cell-local x/z coordinates."""
    direction = 1 if keep_left else -1

    def distance(point):
        value = direction * ((b[0] - a[0]) * (point[1] - a[1]) -
                             (b[1] - a[1]) * (point[0] - a[0]))
        return 0 if abs(value) <= EPSILON else value

    if all(distance(point) >= 0 for point in polygon):
        return polygon
    output = []
    for start, end in zip(polygon, polygon[1:] + polygon[:1]):
        ds, de = distance(start), distance(end)
        inside_start, inside_end = ds >= 0, de >= 0
        if inside_start != inside_end:
            fraction = ds / (ds - de)
            output.append(tuple(round(s + fraction * (e - s), 8) for s, e in zip(start, end)))
        if inside_end:
            output.append(end)
    unique = tuple(dict.fromkeys(output))
    return unique if len(unique) >= 3 and polygon_area(unique) > EPSILON else ()


def signed_area(points):
    return sum(a[0] * b[1] - b[0] * a[1] for a, b in zip(points, points[1:] + points[:1])) / 2


def polygon_area(points):
    return abs(signed_area(points))


def dimension_cells(width, depth, cell):
    if not all(math.isfinite(value) and value > 0 for value in (width, depth, cell)):
        raise ValueError("Width, depth and square size must be positive numbers.")
    if not 0.001 <= cell <= 10_000:
        raise ValueError("Square size must be between 0.001 and 10,000 m.")
    counts = width / cell, depth / cell
    if any(not 1 <= round(count) <= MAX_CELLS or
           not math.isclose(count, round(count), abs_tol=EPSILON) for count in counts):
        raise ValueError(f"Use whole squares along both axes, with 1–{MAX_CELLS} cells per axis.")
    return tuple(round(count) for count in counts)


@dataclass
class Floor:
    name: str
    gap: float = 0.0
    cells: dict = field(default_factory=dict)
    labels: dict = field(default_factory=dict)


@dataclass
class GridMap:
    title: str = "Untitled map"
    columns: int = 24
    rows: int = 18
    cell: float = 2.0
    floors: list = field(default_factory=lambda: [Floor("Ground")])

    def levels(self):
        elevation = 0.0
        for floor in self.floors:
            elevation += floor.gap
            yield elevation, floor

    def save(self, path):
        def cell_row(x, z, parts):
            if parts == FULL_CELL:
                return [x, z]
            return [x, z, parts[0] if len(parts) == 1 else {"parts": parts}]

        data = {
            "version": 2, "title": self.title,
            "columns": self.columns, "rows": self.rows, "cell_m": self.cell,
            "floors": [{
                "name": floor.name, "gap_m": floor.gap,
                "cells": [cell_row(x, z, parts)
                          for (x, z), parts in sorted(floor.cells.items(), key=lambda pair: pair[0][::-1])],
                "labels": [[x, z, label] for (x, z), label in sorted(floor.labels.items())],
            } for floor in self.floors],
        }
        # Keep each cell on one line so edits and version-control diffs stay readable.
        def encode(value, depth=0):
            prefix = "  " * depth
            indent = prefix + "  "
            if isinstance(value, dict) and value:
                return "{\n" + ",\n".join(f"{indent}{json.dumps(key)}: {encode(item, depth + 1)}"
                                            for key, item in value.items()) + f"\n{prefix}}}"
            if isinstance(value, list) and value and depth <= 3:
                return "[\n" + ",\n".join(indent + encode(item, depth + 1) for item in value) + f"\n{prefix}]"
            return json.dumps(value, ensure_ascii=False)

        path = Path(path)
        with tempfile.NamedTemporaryFile(mode="w", encoding="utf-8", dir=path.parent,
                                         suffix=".tmp", delete=False) as stream:
            temporary = Path(stream.name)
            try:
                stream.write(encode(data) + "\n")
                stream.close()
                temporary.replace(path)
            finally:
                stream.close()
                temporary.unlink(missing_ok=True)

    @classmethod
    def load(cls, path):
        try:
            data = json.loads(Path(path).read_text(encoding="utf-8-sig"))
            if data["version"] not in (1, 2):
                raise ValueError("Unsupported grid-map version.")
            columns, rows, cell = data["columns"], data["rows"], float(data["cell_m"])
            if type(columns) is not int or type(rows) is not int:
                raise ValueError("Grid dimensions must use whole cells.")
            dimension_cells(columns * cell, rows * cell, cell)
            if not 1 <= len(data["floors"]) <= MAX_FLOORS:
                raise ValueError(f"A map must have 1–{MAX_FLOORS} floors.")
            floors = []
            for item in data["floors"]:
                gap = float(item["gap_m"])
                if (floors and not 0.001 <= gap <= 10_000) or (not floors and gap != 0):
                    raise ValueError("Invalid floor spacing.")
                floor = Floor(str(item["name"])[:40], gap)
                for x, z, *shape in item["cells"]:
                    if type(x) is not int or type(z) is not int or not (0 <= x < columns and 0 <= z < rows):
                        raise ValueError("A cell is outside the grid.")
                    if len(shape) > 1:
                        raise ValueError("Invalid cell record.")
                    raw = shape[0] if shape else SQUARE
                    polygons = raw["parts"] if isinstance(raw, dict) else [raw]
                    parts = tuple(tuple(tuple(point) for point in poly) for poly in polygons)
                    if not parts or any(
                        len(poly) < 3
                        or any(len(point) != 2 or not all(0 <= value <= 1 for value in point) for point in poly)
                        or polygon_area(poly) <= EPSILON for poly in parts
                    ):
                        raise ValueError("Invalid cell polygon.")
                    floor.cells[x, z] = parts
                for x, z, label in item.get("labels", []):
                    if type(x) is not int or type(z) is not int or not (0 <= x < columns and 0 <= z < rows):
                        raise ValueError("A label is outside the grid.")
                    floor.labels[x, z] = str(label)[:40]
                floors.append(floor)
            return cls(str(data["title"])[:80], columns, rows, cell, floors)
        except (KeyError, TypeError, IndexError, OverflowError) as error:
            raise ValueError("Invalid grid-map document.") from error


def projected_intervals(floor, axis):
    intervals = []
    for cell, parts in floor.cells.items():
        for polygon in parts:
            values = [point[axis] + cell[axis] for point in polygon]
            intervals.append((min(values), max(values)))
    merged = []
    for start, end in sorted(intervals):
        if merged and start <= merged[-1][1] + EPSILON:
            merged[-1] = merged[-1][0], max(merged[-1][1], end)
        else:
            merged.append((start, end))
    return merged


@lru_cache(maxsize=64)
def font(size, bold=False):
    names = ("bahnschrift.ttf", "segoeuib.ttf", "DejaVuSans-Bold.ttf") if bold else (
        "segoeui.ttf", "DejaVuSans.ttf")
    for name in names:
        try:
            return ImageFont.truetype(name, size)
        except OSError:
            pass
    return ImageFont.load_default(size=size)


def fit_text(draw, position, value, color, face, limit, anchor=None):
    if draw.textlength(value, font=face) > limit:
        while value and draw.textlength(value + "…", font=face) > limit:
            value = value[:-1]
        value += "…"
    draw.text(position, value, fill=color, font=face, anchor=anchor)


def plan_bounds(size, document):
    width, height = size
    cell = min(max(1, width - 90) / document.columns, max(1, height - 80) / document.rows)
    x = (width - cell * document.columns) / 2
    z = (height - cell * document.rows) / 2
    return x, z, cell


def render_plan(document, floor_index, size, guide=None, contour=None):
    width, height = size
    image = Image.new("RGB", size, PAPER)
    draw = ImageDraw.Draw(image)
    origin_x, origin_z, cell = plan_bounds(size, document)
    end_x = origin_x + document.columns * cell
    end_z = origin_z + document.rows * cell
    draw.rectangle((origin_x, origin_z, end_x, end_z), fill=BACKGROUND)
    grid_lines = [(origin_x + x * cell, origin_z, origin_x + x * cell, end_z)
                  for x in range(document.columns + 1)]
    grid_lines.extend((origin_x, origin_z + z * cell, end_x, origin_z + z * cell)
                      for z in range(document.rows + 1))
    for line in grid_lines:
        draw.line(line, fill=LINE)

    elevation, floor = list(document.levels())[floor_index]
    color = COLORS[floor_index % len(COLORS)]
    if floor.cells:
        scale = 3 if width * height <= 900_000 else 1
        mask = Image.new("L", (width * scale, height * scale))
        geometry = ImageDraw.Draw(mask)
        for (x, z), parts in floor.cells.items():
            for polygon in parts:
                geometry.polygon([((origin_x + (x + a) * cell) * scale,
                                   (origin_z + (z + b) * cell) * scale) for a, b in polygon], fill=255)
        if scale > 1:
            mask = mask.resize(size, Image.Resampling.LANCZOS)
        fill = Image.new("RGB", size, color)
        tiles = ImageDraw.Draw(fill)
        for line in grid_lines:
            tiles.line(line, fill="#45636c")
        image.paste(fill, (0, 0), mask)
    for (x, z), label in floor.labels.items():
        cx, cz = origin_x + (x + 0.5) * cell, origin_z + (z + 0.5) * cell
        face = font(14 if cell < 14 else 16, True)
        span = draw.textlength(label, font=face)
        cx = min(max(cx, span / 2 + 9), width - span / 2 - 9)
        draw.rounded_rectangle((cx - span / 2 - 7, cz - 12, cx + span / 2 + 7, cz + 12),
                               radius=5, fill=BACKGROUND, outline=color)
        draw.text((cx, cz), label, font=face, fill=TEXT, anchor="mm")

    if guide:
        x, z, end, preview = guide
        x0, z0 = math.floor(x), math.floor(z)
        bounds = (origin_x + x0 * cell, origin_z + z0 * cell,
                  origin_x + (x0 + 1) * cell, origin_z + (z0 + 1) * cell)
        draw.rectangle(bounds, outline="#ffffff", width=2)
        if end is not None:
            for part in preview:
                points = [(origin_x + (x0 + a) * cell, origin_z + (z0 + b) * cell) for a, b in part]
                draw.polygon(points, fill="#e7fcba")
            draw.line((origin_x + x * cell, origin_z + z * cell,
                       origin_x + end[0] * cell, origin_z + end[1] * cell), fill="#ffffff", width=2)

    if contour and len(contour) > 1:
        points = [(origin_x + x * cell, origin_z + z * cell) for x, z in contour]
        draw.line(points + points[:1], fill="#ffd486", width=2, joint="curve")

    fit_text(draw, (18, 12), f"TOP  /  {floor.name}  ·  {elevation:g} m", TEXT, font(16, True), width - 36)
    draw.text((width - 17, height - 10), "+X →   +Z ↓", fill=MUTED, font=font(13), anchor="rs")
    return image


def render_elevation(document, axis, size, active=None):
    width, height = size
    image = Image.new("RGB", size, PAPER)
    draw = ImageDraw.Draw(image)
    levels = list(document.levels())
    total = document.columns if axis == 0 else document.rows
    ceiling = max(levels[-1][0] + document.cell, document.cell * 3)
    horizontal = (width - 112) / total
    vertical = (height - 82) / ceiling
    left = 78
    base = height - 33
    top = base - ceiling * vertical
    right = left + horizontal * total
    axis_name = "X" if axis == 0 else "Z"
    view = "FRONT" if axis == 0 else "SIDE"
    draw.rectangle((left, top, right, base), fill=BACKGROUND, outline=LINE)
    for tick in range(total + 1):
        x = left + tick * horizontal
        draw.line((x, top, x, base), fill=LINE)
    draw.text((16, 12), f"{view}  /  {axis_name}, Y", font=font(16, True), fill=TEXT)
    draw.text((left, height - 10), "0 m", fill=MUTED, font=font(13), anchor="ls")
    draw.text((right, height - 10), f"{total * document.cell:g} m  {axis_name} →",
              fill=MUTED, font=font(13), anchor="rs")
    for index, (elevation, floor) in enumerate(levels):
        y = base - elevation * vertical
        color = COLORS[index % len(COLORS)]
        draw.line((left, y, right, y), fill=LINE)
        if (index == 0 or (elevation - levels[index - 1][0]) * vertical >= 16):
            fit_text(draw, (left - 8, y), f"{elevation:g} m", color, font(13), left - 15, anchor="rm")
        for start, end in projected_intervals(floor, axis):
            draw.line((left + start * horizontal, y, left + end * horizontal, y),
                      fill=color, width=5 if active == index else 3)
    return image


def render_sheet(document):
    panel_width, panel_height = 640, 425
    gap, margin = 18, 30
    width = 2 * (panel_width + margin) + gap
    top_rows = (len(document.floors) + 1) // 2
    projection_height = 305
    header = 114
    height = header + top_rows * (panel_height + gap) + projection_height + 52
    image = Image.new("RGB", (width, height), BACKGROUND)
    draw = ImageDraw.Draw(image)
    fit_text(draw, (margin, 19), document.title, TEXT, font(40, True), width - margin * 2)
    draw.text((margin, 74), f"{document.columns * document.cell:g} × {document.rows * document.cell:g} m"
              f"    /    {document.columns} × {document.rows} cells    /    "
              f"{document.cell:g} m per cell    /    {len(document.floors)} floors",
              fill=MUTED, font=font(17))
    for index in range(len(document.floors)):
        x = margin + index % 2 * (panel_width + gap)
        y = header + index // 2 * (panel_height + gap)
        image.paste(render_plan(document, index, (panel_width, panel_height)), (x, y))
    for axis in (0, 1):
        image.paste(render_elevation(document, axis, (panel_width, projection_height)),
                    (margin + axis * (panel_width + gap), header + top_rows * (panel_height + gap)))
    draw.text((margin, height - 31), "Elevation lines show projected floor footprints.",
              font=font(15), fill=MUTED)
    return image
