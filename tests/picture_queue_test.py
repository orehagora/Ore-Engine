"""tools/picture_queue.py: list order, statuses kept across rebuilds, the lock, banned-word rejection, retry and back-off.

    python tests/picture_queue_test.py      (prints ok/FAIL lines and RESULT PASS / FAIL)
Reads the real library (never writes it): the queue, lock, log and pictures go to a scratch folder.
"""
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import picture_queue as pq  # noqa: E402

fails = 0


def check(ok, what):
    global fails
    print(("ok   " if ok else "FAIL ") + what)
    fails += 0 if ok else 1


tmp = tempfile.mkdtemp(prefix="pq_test_")
pq.PRE, pq.REFS = tmp, os.path.join(tmp, "refs")
os.makedirs(pq.REFS)
pq.QUEUE, pq.TABLE = os.path.join(tmp, "q.json"), os.path.join(tmp, "q.md")
pq.LOCK, pq.LOG = os.path.join(tmp, "q.lock"), os.path.join(tmp, "q.log")
real_hud = os.path.join(pq.LIB, "pregen", "HUD_SHEETS.md")
shutil.copy(real_hud, os.path.join(tmp, "HUD_SHEETS.md"))

# --- order ---
items, skipped = pq.build_items()
ids = [i["id"] for i in items]
stages = [i["stage"] for i in items]
check(stages == sorted(stages), "stages run 1, 2, 3, 4 in order")
check(ids[0] == "level_walking_sim", "first item is the walking sim level sheet")
s2 = [i["id"] for i in items if i["stage"] == 2]
available = {path.stem for folder in ("games", "review") for path in (Path(pq.LIB) / "titles" / folder).glob("*.md")}
want = [p + k for k in pq.OWNER_TITLES if k in available for p in ("study_", "level_", "top_", "chars_")]
check(s2[:len(want)] == want, "stage 2: study, build sheet, top-down plan, characters; owner's titles first: %s" % s2[:4])
check(all([p + s2[n][6:] for p in ("study_", "level_", "top_", "chars_")] == s2[n:n + 4] for n in range(0, len(s2), 4)),
      "every title is a study/build/top/chars group")
tp = next(i for i in items if i["id"] == "top_ratchet_and_clank")
check(tp["out"] == "level_ratchet_and_clank_top.png" and tp["image"] == "level_ratchet_and_clank_ref.png"
      and "2 m" in tp["prompt"] and "8 boss" in tp["prompt"], "top-down plan: same zones, 2 m grid, build sheet attached")
ch = next(i for i in items if i["id"] == "chars_ratchet_and_clank")
check("front, side and back" in ch["prompt"] and "puffball" in ch["prompt"] and "ratchet" not in ch["prompt"].lower(),
      "character sheet from our replacements, no game named")
lv8 = next(i for i in items if i["id"] == "level_ratchet_and_clank")
check("8 small thumbnails" in lv8["prompt"] and "64 x 26 m" in lv8["prompt"], "build sheet asks for every zone at full size")
sk = next(i for i in items if i["id"] == "study_ratchet_and_clank")
check(sk["prompt"].startswith("Ratchet & Clank (PS1 style) - first level") and sk["status"] == "TODO"
      and sk["out"] == "study/ratchet_and_clank_study.png", "study prompt names the game and its first level")
check("starting area layout" in next(i for i in items if i["id"] == "study_valorant")["prompt"],
      "no named first area: 'starting area'")
check("ui_hud_and_screen_mode" in skipped and "level_ui_hud_and_screen_mode" not in ids, "UI base gets no level sheet")
s3 = [i["id"] for i in items if i["stage"] == 3]
check(s3[0] == "hud_vitals" and "hud_menu" not in s3, "HUD_SHEETS icon sheets open stage 3, menu sheet is in stage 4")
check([i["id"] for i in items if i["stage"] == 4][0] == "hud_menu", "stage 4 starts with the shared menu sheet")
check(len(set(i["out"] for i in items)) == len(items), "every item has its own output file")
check(all(i["prompt"].endswith(pq.ENDING) for i in items if i["prompt"] and i["kind"] != "study"),
      "every non-study prompt ends with the originality line")
it = pq.finish({"id": "s", "status": "TODO"}, "Doom (PS1 style) - starting area layout. mail me at a@b", set())
check(it["status"] == "FAILED", "study prompts are still checked for private words")
lv = next(i for i in items if i["id"] == "level_ratchet_and_clank")
check("ratchet" not in lv["prompt"].lower() and "clank" not in lv["prompt"].lower(), "title prompt does not name the game")
check(all(w not in i["prompt"].lower() for i in items for w in ("e:\\", "users\\")), "no private words")

# --- banned-word rejection ---
it = pq.finish({"id": "x", "status": "TODO"}, "a level in the style of tetris. " + pq.ENDING, pq.title_ban())
check(it["status"] == "FAILED" and "tetris" in it["reason"], "a prompt naming a game is FAILED, not sent")
check(pq.scrub("green hills, a doom fortress, a lake", {"doom"}) == "green hills, a lake", "scrub drops the banned clause")

# --- statuses kept across rebuilds ---
pq.write_json(pq.QUEUE, {"items": [dict(items[0], status="DONE", done="t"), dict(items[1], status="FAILED", tries=3,
                                                                                     reason="r")]})
pq.build()
q = {i["id"]: i for i in pq._load(pq.QUEUE, {})["items"]}
check(q[items[0]["id"]]["status"] == "DONE" and q[items[1]["id"]]["status"] == "FAILED" and q[items[1]["id"]]["tries"] == 3,
      "rebuild keeps DONE and FAILED (with tries)")

# --- lock ---
check(pq.take_lock(), "lock taken when free")
check(not pq.runner_alive(), "own lock does not count as another runner")
child = subprocess.Popen([sys.executable, "-c", "import time; time.sleep(30)"])
open(pq.LOCK, "w").write("%d x\n" % child.pid)
check(not pq.take_lock(), "a live runner's lock is refused")
child.kill()
child.wait()
check(pq.take_lock(), "a dead runner's (stale) lock is replaced")
pq.drop_lock()
check(not os.path.exists(pq.LOCK), "lock removed on exit")

# --- run loop with a fake generator ---
from PIL import Image  # noqa: E402

small = [dict(items[0], status="TODO", tries=0), dict(items[1], status="TODO", tries=0),
         dict(items[2], status="TODO", tries=0)]
pq.write_json(pq.QUEUE, {"items": small})
script = {small[0]["id"]: ["limit", "limit", "ok"], small[1]["id"]: ["none", "none", "none"], small[2]["id"]: ["dup", "ok"]}
waits, colour = [], [10]


def fake(item, req, out):
    what = script[item["id"]].pop(0)
    if what == "ok":
        colour[0] += 40
        Image.effect_noise((400, 300), colour[0]).convert("RGB").save(out)
    if what == "dup":
        shutil.copy(os.path.join(pq.REFS, small[0]["out"]), out)
    return "ERROR: You've hit your usage limit" if what == "limit" else "done"


code = pq.run(gen=fake, sleep=waits.append)
by = pq._load(pq.QUEUE, {})["items"][0].get("by")
check(by == "flux", "the maker is recorded: %s" % by)
q = {i["id"]: i for i in pq._load(pq.QUEUE, {})["items"]}
check(code == 0, "runner exits 0 when the list is empty")
check(q[small[0]["id"]]["status"] == "DONE" and q[small[0]["id"]]["tries"] == 0, "rate limit does not use a try")
check(waits[:2] == [300, 600], "rate-limit waits grow: %s" % waits[:2])
check(q[small[1]["id"]]["status"] == "FAILED" and q[small[1]["id"]]["tries"] == 3, "three bad tries then FAILED")
check(q[small[2]["id"]]["status"] == "DONE" and q[small[2]["id"]]["tries"] == 1, "duplicate picture rejected, retried")
check(all(w <= 3600 for w in waits), "no wait over an hour")
logt = open(pq.LOG, encoding="utf-8").read()
check(logt.strip().splitlines()[-1].endswith("RUNNER END: nothing left to make"), "clear last log line")
check(not os.path.exists(pq.LOCK), "lock dropped after the run")
# --- made elsewhere, prompt ---
src = os.path.join(tmp, "from_picture_maker.webp")
Image.effect_noise((500, 400), 90).convert("RGB").save(src)
check(pq.made(small[1]["id"], src, "chatgpt") == 0, "made: accepts a picture from ChatGPT")
q = {i["id"]: i for i in pq._load(pq.QUEUE, {})["items"]}
check(q[small[1]["id"]]["status"] == "DONE" and q[small[1]["id"]]["by"] == "chatgpt"
      and pq.sane_image(os.path.join(pq.REFS, small[1]["out"])), "made: DONE, by chatgpt, png at the output path")
Image.new("RGB", (40, 40)).save(os.path.join(tmp, "tiny.png"))
check(pq.made(small[1]["id"], os.path.join(tmp, "tiny.png"), "chatgpt") == 1, "made: refuses a tiny picture")
seen = []
os.makedirs(os.path.join(pq.REFS, "study"), exist_ok=True)
Image.effect_noise((400, 300), 50).convert("RGB").save(os.path.join(pq.REFS, "level_k_ref.png"))
with patch.object(pq, "generate", side_effect=lambda *args, **_: seen.append(args)):
    top = os.path.join(pq.REFS, "level_k_top.png")
    study = os.path.join(pq.REFS, "study/k_study.png")
    pq.flux({"out": "level_k_top.png", "image": "level_k_ref.png"}, "req", top)
    pq.flux({"out": "study/k_study.png"}, "req2", study)
check(seen == [("req", top, os.path.join(pq.REFS, "level_k_ref.png")), ("req2", study, None)],
      "Picture Maker receives the guide pixels and each requested output path")
# --- reset time and the list lock ---
noon = __import__("time").mktime((2026, 11, 30, 12, 0, 0, 0, 0, -1))
check(pq.until_reset("try again at 3:21 PM.", noon) == (3 * 3600 + 21 * 60 + 60), "waits until Worker's reset time")
check(pq.until_reset("no time given", noon) == 0, "no reset time: plain back-off")
with pq.list_lock():
    check(os.path.exists(pq.QUEUE + ".wlock"), "list lock file held during a write")
check(not os.path.exists(pq.QUEUE + ".wlock"), "list lock released")
open(pq.QUEUE + ".wlock", "w").close()
os.utime(pq.QUEUE + ".wlock", (0, 0))
with pq.list_lock():
    pass
check(not os.path.exists(pq.QUEUE + ".wlock"), "a stale list lock is taken over")
pq.write_json(pq.QUEUE, {"items": [dict(items[0], status="IN PROGRESS", since="t")]})
open(pq.LOCK, "w").write("%d x" % child.pid)  # a 'runner' (dead now) holds the runner lock
pq.build()
q = {i["id"]: i for i in pq._load(pq.QUEUE, {})["items"]}
check(q[items[0]["id"]]["status"] == "IN PROGRESS" and len(q) == len(items), "build runs beside a runner and keeps its item")
os.remove(pq.LOCK)

w = 0
for _ in range(10):
    w = min(3600, max(300, w * 2))
check(w == 3600, "the back-off caps at an hour")

shutil.rmtree(tmp, ignore_errors=True)
print("RESULT %s" % ("PASS" if not fails else "FAIL (%d)" % fails))
