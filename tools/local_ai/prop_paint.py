"""Transfer reference colour to fitted UV surfaces while preserving the source grain."""
import json
from pathlib import Path

import cv2
import numpy as np
from PIL import Image


def bake(folder, reference, mappings, detail_gain=None):
    """Map TL, TR, BR, BL source coordinates to flat x/y/z surface patches."""
    mapping = {}
    with Image.open(reference) as source:
        rgb = np.asarray(source.convert("RGB"))
    h, w = rgb.shape[:2]
    layouts = {}
    for index, (name, faces) in enumerate(mappings.items()):
        tiles = {}
        rects = {}
        left = 0
        for axis in ("x", "y", "z"):
            quad = np.float32(faces.get(axis) or next(iter(faces.values())))
            if (quad.shape != (4, 2) or not np.isfinite(quad).all() or np.any(quad < 0)
                    or np.any(quad[:, 0] >= w) or np.any(quad[:, 1] >= h)
                    or abs(cv2.contourArea(quad)) < 1):
                raise ValueError("Invalid reference surface for " + name)
            edges = np.linalg.norm(quad - np.roll(quad, -1, axis=0), axis=1)
            width, height = (int(v) for v in np.clip(np.rint((edges[:2] + edges[2:]) / 2), 6, 320))
            uv = np.float32([[0, 0], [width-1, 0], [width-1, height-1], [0, height-1]])
            matrix = cv2.getPerspectiveTransform(uv, quad)
            tiles[axis] = cv2.warpPerspective(rgb, matrix, (width, height), flags=cv2.INTER_LINEAR | cv2.WARP_INVERSE_MAP)
            gain = float((detail_gain or {}).get(name, 0))
            if not 0 <= gain <= 0.5:
                raise ValueError("Reference grain gain must be between 0 and 0.5")
            if gain:
                patch = tiles[axis].astype(np.float32)
                tiles[axis] = np.rint(patch + gain * (patch - cv2.GaussianBlur(patch, (0, 0), 1.25))).clip(0,255).astype(np.uint8)
            rects[axis] = [left + 4, 4, width, height]
            left += width + 8
        height = max(tile.shape[0] for tile in tiles.values()) + 8
        atlas = np.zeros((height, left, 3), dtype=np.uint8)
        for axis,tile in tiles.items():
            x,y,w0,h0 = rects[axis]
            atlas[:,x-4:x+w0+4] = cv2.copyMakeBorder(tile, y, height-h0-y, 4, 4, cv2.BORDER_REPLICATE)
        filename = f"material-{index}.png"
        Image.fromarray(atlas).save(folder / filename)
        layouts[name] = {"size":[left,height], "rects":rects}
        mapping[name] = filename
    # Ore doubles the albedo of GLB colour swatches. Cancel that gain for full-colour reference pixels.
    (folder / "paint-tint.json").write_text(json.dumps("#808080"))
    (folder / "paint-layout.json").write_text(json.dumps(layouts))
    (folder / "paint.json").write_text(json.dumps(mapping))
    (folder / "surface-map.json").write_text(json.dumps({"reference": str(reference), "patches": mappings, "detail_gain": detail_gain or {}}, indent=2))
