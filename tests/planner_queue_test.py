"""Exercise the native Enter, busy retry, planning indicator and start-up title queue in isolated Ore data."""
import json
import subprocess
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SHELL = ROOT / "engine/build/bin/RelWithDebInfo/OreEngine.exe"
LAUNCHER = """# Ore planner queue fixture
from pathlib import Path
import sys
import time

directory = Path(__file__).resolve().parents[1] / 'work/auto-generation'
attempt = directory / 'first-attempt'
if not attempt.exists():
    attempt.touch()
    sys.exit(75)
phase = directory / (sys.argv[sys.argv.index('--run-id') + 1] + '.phase')
phase.write_text('planning')
time.sleep(2)
phase.write_text('production')
time.sleep(2)
"""


class PlannerQueueTest(unittest.TestCase):
    def test_busy_planner_retries_and_reports_phase(self):
        with tempfile.TemporaryDirectory(dir=ROOT / "engine/run") as directory:
            root = Path(directory)
            for folder in ("library", "tools", "work/auto-generation"):
                (root / folder).mkdir(parents=True)
            (root / "tools/ore_judge.py").write_bytes(LAUNCHER.encode())
            subprocess.run([SHELL, "--data", root, "--selftest", "planner-queue"],
                           check=True, timeout=30)

    def test_unbuilt_title_jobs_queue_once_and_built_ones_retire(self):
        with tempfile.TemporaryDirectory(dir=ROOT / "engine/run") as directory:
            root = Path(directory)
            work = root / "library/work/in"
            work.mkdir(parents=True)
            (root / "library/prompts.json").write_text(json.dumps({"game": {"built title": {"genre": "Walking sim"}}}))
            jobs = {"unbuilt": ("zzq unbuilt title", "new"), "built": ("built title", "new"), "part": ("built title", "high")}
            for name, (prompt, prio) in jobs.items():
                (work / (name + ".json")).write_text(json.dumps({"id": name, "area": "game", "prompt": prompt, "part": "level-based", "prio": prio}))
            subprocess.run([SHELL, "--data", root, "--selftest", "title-jobs"], check=True, timeout=30)


if __name__ == "__main__":
    unittest.main()
