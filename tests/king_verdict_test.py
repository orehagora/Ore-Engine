import json, sys, tempfile, subprocess
from pathlib import Path
root = Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as d:
    lib = Path(d)
    (lib/"prompts.json").write_text(json.dumps({"room":{"old":{"a":1}},"streamer":{},"current":{}}), encoding="utf-8")
    def entry(name, verdict):
        e = lib/"verdicts"/name; e.mkdir(parents=True)
        (e/"entry.json").write_text(json.dumps({"area":"room","key":"moon","prompt":"moon","time":"2026-12-10 13:00","score":4,
            "verdict":verdict,"wrong":["no chair"],"library":str(lib),"original":None,"record":{"cam":1}}), encoding="utf-8")
        return e
    run = lambda e, say: subprocess.run([sys.executable, str(root/"tools/refresh_webcam.py"), str(e), "--owner", say]).returncode
    a = entry("a", "denied")
    assert run(a, "undo") == 0
    assert json.loads((lib/"prompts.json").read_text(encoding="utf-8"))["room"]["moon"] == {"cam":1}
    b = entry("b", "approved")
    assert run(b, "undo") == 0
    assert "moon" not in json.loads((lib/"prompts.json").read_text(encoding="utf-8"))["room"]
    c = entry("c", "denied")
    assert run(c, "agree") == 0 and run(c, "undo") == 0
    assert "moon" not in json.loads((lib/"prompts.json").read_text(encoding="utf-8"))["room"]
    book = (lib/"king-lessons.md").read_text(encoding="utf-8")
    assert book.count("\n- ") == 3 and "APPROVED" in book and "DENIED" in book and "agreed" in book
    sys.path.insert(0, str(root/"tools")); import refresh_webcam
    assert "APPROVED" in refresh_webcam.lessons(str(lib))
    print("PASS owner undo, agree and lessons"); print(book)
