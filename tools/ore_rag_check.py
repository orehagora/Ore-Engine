import io
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ore_rag

index = ore_rag.load_index()
kinds = {c["kind"] for c in index["chunks"]}
assert {"research", "mechanic", "requirements", "answer key", "passed match", "built game"} <= kinds, kinds
mechs = {c["mechanic"] for c in index["chunks"] if c["kind"] == "mechanic"}
assert {m["id"] for m in json.loads((ore_rag.LIB / "mechanics.json").read_text(encoding="utf-8"))["mechanics"]} <= mechs
need = set()
for f in ore_rag.NEEDS.glob("new_ids_*.json"):
    need |= set(json.loads(f.read_text(encoding="utf-8")))
assert need <= mechs and len(mechs) == index["mechanic_total"] > 20000, len(mechs)

stub = {"route": "known", "known_title": "tetris", "closest_titles": [], "closest_keys": [],
        "mechanics": [{"id": "line-clear", "weight": 3}]}
r = ore_rag.retrieve("tetris", matcher=stub)
assert r["research"][0]["title"] == "tetris", r["research"][0]
assert any(c["source"].endswith("titles/games/tetris.md") for c in r["research"])
assert any(c["mechanic"] == "line-clear" for c in r["mechanics"])
assert any(c["kind"] == "answer key" and c["title"] == "tetris" for c in r["research"])
blind = ore_rag.retrieve("tetris", blind=True, matcher=stub)
assert not any(c["title"] == "tetris" and c["kind"] in ("answer key", "passed match") for c in blind["research"])

sys.stdin = io.StringIO(json.dumps({"prompt": "no game here"}))
out = io.StringIO()
sys.stdout, real = out, sys.stdout
ore_rag.hook()
sys.stdout = real
assert out.getvalue() == ""
assert ore_rag.GAME_PROMPT.search('game_prompt: "falling gem puzzle"').group(1) == "falling gem puzzle"
print("ore rag check ok")
