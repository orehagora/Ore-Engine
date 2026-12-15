"""Close the shrub's canopy gaps with staggered leaves using its existing atlas."""

import json
import sys
from pathlib import Path
from time import perf_counter

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from model_editor import register
from model_editor_bush_leaf_tiers import make_leaves
from model_editor_chest_ironwork import LEVEL
from model_editor_splash_demo import select

SOURCE = LEVEL / "na_bush_leaf_tiers/na_bush_leaf_tiers.blend"
NAME = "na_bush_dense_canopy"
FILL = (
    (21, 0.61, 0.63, 0.18, 0.22, 0.24, 0.308),
    (20, 0.53, 0.85, 0.24, 0.24, 0.24, 0.241),
    (14, 0.34, 1.00, 0.25, 0.23, 0.18, 0.156),
)


if __name__ == "__main__":
    started = perf_counter()
    bpy.ops.wm.open_mainfile(filepath=str(SOURCE))
    register()
    core = bpy.data.objects["leaf"]
    blades = bpy.data.objects["leaf_blades"]
    fill = make_leaves(blades.parent, blades.data.materials[0], FILL, first_level=1, name="leaf_fill")
    parts = [core, blades, fill]
    out = LEVEL / NAME
    out.mkdir(exist_ok=True)
    select(parts, core)
    assert bpy.ops.ore_model.export_variant(filepath=str(out / f"{NAME}.glb")) == {"FINISHED"}
    bpy.context.preferences.filepaths.save_version = 0
    bpy.ops.wm.save_as_mainfile(filepath=str(out / f"{NAME}.blend"))
    meta = json.loads(SOURCE.with_suffix(".json").read_text())
    points = [obj.matrix_world @ vertex.co for obj in parts for vertex in obj.data.vertices]
    size = [round(max(v[i] for v in points) - min(v[i] for v in points), 4) for i in (0, 2, 1)]
    meta.update(name=NAME, path=f"res://assets/level/{NAME}/{NAME}.glb", size=size, score=0,
                triangles=sum(len(obj.data.polygons) for obj in parts), variant_of=meta["path"],
                describe="Rounded shrub with overlapping folded leaves and a full middle canopy")
    meta["parts"]["leaf_fill"] = meta["parts"]["leaf_blades"]
    (out / f"{NAME}.json").write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
    print(f"Automated edit and export: {perf_counter() - started:.2f} seconds")
