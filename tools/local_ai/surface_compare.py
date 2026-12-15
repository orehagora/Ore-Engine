"""Compare corresponding textured surface interiors in the reference and a native Ore capture."""
import argparse
import json
from pathlib import Path

import cv2
import numpy as np
from PIL import Image


def sample(image, corners, width, height):
    uv = np.float32([[0, 0], [width - 1, 0], [width - 1, height - 1], [0, height - 1]])
    matrix = cv2.getPerspectiveTransform(uv, np.float32(corners))
    return cv2.warpPerspective(image, matrix, (width, height), flags=cv2.INTER_LINEAR | cv2.WARP_INVERSE_MAP)


def compare(reference, capture, regions):
    measurements = {}
    for name, region in regions.items():
        width, height = region["size"]
        if width < 12 or height < 8:
            raise ValueError("Choose a surface patch large enough to measure: " + name)
        signals = []
        for image, key in ((reference, "reference"), (capture, "capture")):
            patch = sample(image, region[key], width, height).astype(np.float32)
            y = patch @ np.float32([0.2126, 0.7152, 0.0722])
            signals.append((y - cv2.GaussianBlur(y, (0, 0), 1.7))[2:-2, 4:-4])
        target, actual = signals
        correlation = None
        if np.std(target) > 1e-6 and np.std(actual) > 1e-6:
            correlation = float(np.corrcoef(target.ravel(), actual.ravel())[0, 1])
        measurements[name] = dict(correlation=correlation, mean_absolute_detail_error=float(np.abs(target-actual).mean()),
                                  reference_rms=float(np.sqrt(np.mean(target**2))), render_rms=float(np.sqrt(np.mean(actual**2))))
    return measurements


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path)
    parser.add_argument("capture", type=Path)
    parser.add_argument("regions", type=Path, help="JSON by surface name with size [w,h] and reference/capture quadrilaterals in TL,TR,BR,BL order")
    args = parser.parse_args()
    with Image.open(args.reference) as ref, Image.open(args.capture) as cap:
        print(json.dumps(compare(np.array(ref.convert("RGB")), np.array(cap.convert("RGB")), json.loads(args.regions.read_text("utf-8"))),indent=2))
