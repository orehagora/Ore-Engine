import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import match, within_one

assert within_one("tetris", "tetirs") and within_one("tetris", "tetrs") and within_one("tetris", "tetrisx")
assert not within_one("tetris", "tennis") and not within_one("cat", "cut")

for prompt in ("tetris", "Tetrsi", "Super Smash Bros. Ultimate", "cats that build castles"):
    out = match(prompt)
    assert set(out) >= {"known", "route", "closest_keys", "mechanics", "closest_titles"}, out.keys()
    assert len(out["closest_keys"]) == 3 and len(out["closest_titles"]) == 5
    assert all(set(m) >= {"id", "weight"} and m["weight"] in (1, 2, 3) for m in out["mechanics"])
    assert out["route"] == ("known" if out["known"] else "unseen")

assert match("tetris")["known"] and match("Tetrsi")["known_title"] == "tetris"
assert match("Super Smash Bros. Ultimate")["known_title"] == "smash_bros_ultimate"
assert not match("cats that build castles")["known"]
assert match("tetris")["closest_keys"][0]["title"] == "tetris"
assert match("falling gem puzzle")["closest_keys"][0]["title"] in ("tetris", "puyo_puyo")
print("ore matcher check ok")
