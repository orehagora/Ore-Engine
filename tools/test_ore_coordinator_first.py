"""Offline dispatch checks. No live generation or changes to the active library."""
import io
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import ore_judge_dispatch as coordinator


class CoordinatorFirst(unittest.TestCase):
    def test_separate_assignments(self):
        calls = []
        jobs = [dict(kind=k, description=k, prompt=k) for k in ("worker", "game_art", "model")]
        jobs[-1]["reference"] = "approved.png"

        def fake(mode, prompt, reference, model, *, output, **kwargs):
            calls.append((mode, prompt, reference, output))
            if mode == "review":
                decision = (dict(status="delegate", assignments=jobs) if len(calls) == 1
                            else dict(status="complete"))
                output.write_text(json.dumps(decision), encoding="utf-8")
            else:
                output.write_text(mode + " evidence", encoding="utf-8")
            return 0

        with tempfile.TemporaryDirectory() as tmp, patch.object(coordinator, "dispatch", fake):
            root = Path(tmp).resolve()
            reference = root / "approved.png"
            reference.touch()
            journal = root / "events.jsonl"
            self.assertEqual(coordinator.coordinate(root, "Test game", io.StringIO(), journal), 0)
            events = [json.loads(line) for line in journal.read_text().splitlines()]
        self.assertEqual(calls[0][0], "review")
        self.assertIn("Test game", calls[0][1])
        self.assertEqual(calls[-1][0], "review")
        self.assertIn("model evidence", calls[-1][1])
        self.assertCountEqual([c[0] for c in calls[1:-1]], ["worker", "worker", "model"])
        self.assertEqual(len({c[3] for c in calls[1:-1]}), 3)
        self.assertEqual(sum(coordinator.GAME_ART in c[1] for c in calls), 1)
        self.assertEqual(next(c[2] for c in calls if c[0] == "model"), reference)
        self.assertCountEqual([e["worker"] for e in events if e["event"] == "worker_dispatched"],
                              ["ore-game-programmer", "ore-game-art", "ore-local_modeller"])

    def test_blocked_before_dispatch(self):
        def blocked(*args, output, **kwargs):
            output.write_text('{"status":"blocked"}', encoding="utf-8")
            return 0

        with patch.object(coordinator, "dispatch", side_effect=blocked) as dispatch:
            self.assertEqual(coordinator.coordinate(Path.cwd(), "Test", io.StringIO(), None), 1)
            dispatch.assert_called_once()


if __name__ == "__main__":
    unittest.main()
