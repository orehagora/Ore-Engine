"""Native offline smoke test. Run with work/local-ai/venv/Scripts/python.exe."""
import json
from pathlib import Path
import sys
import tempfile
import shutil

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"tools/local_ai"))
from character_hull import VIEWS, build, np, Image

with tempfile.TemporaryDirectory(dir=ROOT/"work") as tmp:
    folder=Path(tmp)
    for view in VIEWS:
        shutil.copyfile(ROOT/"assets/_build/cactus_creature/renders"/(view+".png"),folder/(view+".png"))
    size=np.array([1.24,1.52,.72])
    # This checks mesh/UV transport only. Grey reference fixtures are not production assets.
    build(folder,"solid",size,1400)
    before=(folder/"locked.npz").read_bytes()
    build(folder,"model",size,1400)
    assert before==(folder/"locked.npz").read_bytes()
    for stage in ("solid","model"):
        assert 0<json.loads((folder/(stage+".json")).read_text())["triangles"]<=1400
        for view in (*VIEWS,"turn"):
            with Image.open(folder/(stage+"-"+view+".png")) as shot:
                assert shot.size==(360,246)
                assert len(shot.getcolors(360*246))>1
    print("PASS native GLB round trip, locked geometry, atlas and eight Ore captures")
