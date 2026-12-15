import json
from concurrent.futures import ThreadPoolExecutor
from contextlib import redirect_stderr
from io import StringIO
from pathlib import Path
import sqlite3
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from ore_judge_events import SessionUsage
from ore_usage import refresh_display, track_call


class LedgerTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)

    def view(self, provider):
        return json.loads((self.root / "work/auto-generation/usage-display.json").read_text())[provider]

    def test_subscription_claude_shows_no_tokens_or_dollars(self):
        with track_call("claude", "ore-judge", root=self.root) as meter:
            meter.subscription = True
            meter.set_totals(input_tokens=100, output_tokens=5, cost_usd=1.5, estimated=True)
        got = self.view("claude")
        self.assertEqual((got["tokens"], got["cost_usd"], got["unknown_cost"], got["estimated"]), (0, 0., False, False))

    def test_overlapping_workers_share_one_clock(self):
        first = track_call("codex", "gpt-6.2-sol", root=self.root)
        second = track_call("codex", "unpriced", root=self.root)
        now = [10.]
        with patch("ore_usage.time.time", side_effect=lambda: now[0]):
            with first:
                first.set_totals(input_tokens=200, cache_read_tokens=30)
                now[0] = 13.
                with second:
                    self.assertEqual(self.view("codex")["active_since"], 10.)
                    second.record(output_tokens=2)
                    now[0] = 15.
                now[0] = 20.
        got = self.view("codex")
        self.assertEqual((got["seconds"], got["last_seconds"], got["tokens"]), (10., 10., 0))
        self.assertEqual(got["cost_usd"], 0)
        self.assertTrue(got["known_cost"])
        self.assertFalse(got["unknown_cost"] or got["estimated"])
        self.assertFalse(got["active"])

    def test_locked_snapshot_preserves_spend_and_finished_clock(self):
        with track_call("openai", "unknown", root=self.root) as call:
            call.set_model("gpt-6.2-sol")
            with patch("ore_usage._publish", side_effect=PermissionError()), redirect_stderr(StringIO()):
                call.set_totals(output_tokens=999)
        got = self.view("codex")
        self.assertEqual(got["tokens"], 999)
        self.assertAlmostEqual(got["last_cost_usd"], .00999)
        self.assertTrue(got["last_estimated"])

    def test_codex_spend_only_includes_api_calls(self):
        with track_call("openai", "gpt-6.2-sol", root=self.root) as api:
            api.record(output_tokens=1000)
        with track_call("codex", "gpt-6.2-sol", root=self.root) as subscription:
            subscription.record(output_tokens=2000, cost_usd=.50)
        path = self.root / "work/auto-generation/usage.sqlite3"
        db = sqlite3.connect(path)
        try:
            with db:
                db.execute("UPDATE calls SET cost=1.00, estimated=1 WHERE id=?", (subscription.id,))
        finally:
            db.close()
        refresh_display(self.root)
        got = self.view("codex")
        self.assertEqual(got["tokens"], 1000)
        self.assertEqual(got["cost_usd"], .01)
        self.assertEqual(got["last_cost_usd"], 0)
        self.assertFalse(got["last_estimated"] or got["unknown_cost"])

    def test_claude_deduplicates_stream_and_prefers_final_usage(self):
        with track_call("claude", "ore-judge", root=self.root) as call:
            stream = SessionUsage(call)
            msg = {"type": "assistant", "message": {"id": "msg1", "model": "claude-fable-5-2",
                   "usage": {"input_tokens": 12, "cache_read_input_tokens": 32, "output_tokens": 10}}}
            stream.observe(msg)
            stream.observe(msg)
            self.assertTrue(self.view("claude")["estimated"])
            self.assertEqual(self.view("claude")["usage_sequence"], 1)
            result = {"type": "result", "duration_api_ms": 18099, "total_cost_usd": .2442114,
                      "usage": {"input_tokens": 12, "output_tokens": 1687, "cache_read_input_tokens": 96577,
                                "cache_creation_input_tokens": 15732}}
            stream.observe(result)
            stream.observe(result)
        got = self.view("claude")
        self.assertEqual((got["tokens"], got["usage_sequence"], got["last_api_seconds"]),
                         (114008, 2, 18.099))
        self.assertAlmostEqual(got["cost_usd"], .2442114)
        self.assertFalse(got["estimated"] or got["unknown_cost"])

    def test_atomic_parallel_writers_and_no_report(self):
        def worker(i):
            with track_call("openai", "gpt-6.2-sol", root=self.root) as call:
                if i:
                    call.record(output_tokens=100)
        with ThreadPoolExecutor(max_workers=4) as pool:
            list(pool.map(worker, range(9)))
        got = self.view("codex")
        self.assertEqual((got["tokens"], got["unreported_calls"], got["usage_sequence"]), (800, 1, 8))
        self.assertTrue(got["unknown_cost"])
        self.assertAlmostEqual(got["cost_usd"], .008)


if __name__ == "__main__":
    unittest.main()
