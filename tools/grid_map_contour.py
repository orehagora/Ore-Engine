"""Freehand contour cuts for square-cell floor plans."""

import math

from grid_map_document import EPSILON, clip_polygon, signed_area


def smooth_contour(points):
    """Round a closed freehand outline while retaining a common curve across cell edges."""
    if len(points) < 3:
        return points
    result = points
    for _ in range(2):
        result = [(a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t)
                  for a, b in zip(result, result[1:] + result[:1]) for t in (0.25, 0.75)]
    return result


def turn(a, b, c):
    return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])


def segments_intersect(a, b, c, d):
    for axis in (0, 1):
        if (max(a[axis], b[axis]) < min(c[axis], d[axis]) - EPSILON
                or max(c[axis], d[axis]) < min(a[axis], b[axis]) - EPSILON):
            return False
    for p, q, r, s in ((a, b, c, d), (c, d, a, b)):
        first, second = turn(p, q, r), turn(p, q, s)
        if min(first, second) > EPSILON or max(first, second) < -EPSILON:
            return False
    return True


def contour_triangles(points):
    """Partition a simple contour into counterclockwise triangles."""
    if len(points) < 3 or abs(signed_area(points)) <= EPSILON:
        raise ValueError("Draw a loop around an area to remove.")
    edges = list(zip(points, points[1:] + points[:1]))
    for index, (a, b) in enumerate(edges):
        stop = len(edges) - (1 if index == 0 else 0)
        if any(segments_intersect(a, b, c, d) for c, d in edges[index + 2:stop]):
            raise ValueError("Draw a contour that doesn't cross itself.")

    remaining = list(points if signed_area(points) > 0 else reversed(points))
    triangles = []
    while len(remaining) > 3:
        for index, b in enumerate(remaining):
            a, c = remaining[index - 1], remaining[(index + 1) % len(remaining)]
            if abs(turn(a, b, c)) <= EPSILON:
                del remaining[index]
                break
            if turn(a, b, c) < 0:
                continue
            if any(min(turn(a, b, point), turn(b, c, point), turn(c, a, point)) >= -EPSILON
                   for point in remaining if point not in (a, b, c)):
                continue
            triangles.append((a, b, c))
            del remaining[index]
            break
        else:
            raise ValueError("The contour overlaps itself. Try a simpler loop.")
    if signed_area(remaining) > EPSILON:
        triangles.append(tuple(remaining))
    return triangles


def subtract_triangle(polygon, triangle):
    edges = tuple(zip(triangle, triangle[1:] + triangle[:1]))
    # First check for an area of overlap. A mere shared edge leaves the cell intact.
    intersection = polygon
    for a, b in edges:
        intersection = clip_polygon(intersection, a, b)
        if not intersection:
            return (polygon,)

    # Each outside piece is final. Only the inside remainder can meet the next edge.
    remainder, pieces = polygon, []
    for a, b in edges:
        outside = clip_polygon(remainder, a, b, keep_left=False)
        if outside:
            pieces.append(outside)
        remainder = clip_polygon(remainder, a, b)
        if not remainder:
            break
    return tuple(pieces)


def cut_contour(cells, contour, columns, rows):
    """Subtract one closed contour from all intersected cells in place."""
    for triangle in contour_triangles(contour):
        min_x, min_z = (max(0, math.floor(min(point[axis] for point in triangle))) for axis in (0, 1))
        max_x = min(columns, math.ceil(max(point[0] for point in triangle)))
        max_z = min(rows, math.ceil(max(point[1] for point in triangle)))
        for z in range(min_z, max_z):
            for x in range(min_x, max_x):
                parts = cells.get((x, z))
                if not parts:
                    continue
                local = tuple((px - x, pz - z) for px, pz in triangle)
                kept = tuple(piece for polygon in parts for piece in subtract_triangle(polygon, local))
                if kept:
                    cells[x, z] = kept
                else:
                    del cells[x, z]
