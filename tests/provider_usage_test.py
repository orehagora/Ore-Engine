"""Usage instrumentation tests. Provider requests and the Worker event stream are simulated."""

from contextlib import contextmanager, redirect_stdout
from io import StringIO
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import Mock, patch


sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import ai_ask
import ore_worker
import ore_judge


class ProviderUsageTest(unittest.TestCase):
    def setUp(self):
        self.tracked = []

    @contextmanager
    def track(self, provider, model):
        call = Mock()
        self.tracked.append((provider, model, call))
        yield call

    def worker_process(self, rows, tail):
        source = "\n".join(json.dumps(row) if isinstance(row, dict) else row for row in rows)
        return [sys.executable, "-c", f"print({source!r}, flush=True)\n{tail}"]

    def test_worker_preserves_return_code_and_last_answer(self):
        valid_usage = {"input_tokens": 300, "cached_input_tokens": 125, "cache_write_input_tokens": 25,
                       "output_tokens": 70, "reasoning_output_tokens": 11}
        command = self.worker_process([
            {"type": "turn.completed", "usage": {"input_tokens": 200, "cached_input_tokens": 100,
                                                  "output_tokens": 50}},
            {"type": "item.completed", "item": {"type": "agent_message", "text": "Working"}},
            {"type": "item.completed", "item": {"type": "command_execution", "aggregated_output":
                '{"type":"turn.completed","usage":{"input_tokens":9000}}'}},
            {"type": "turn.completed", "usage": {**valid_usage, "cost_usd": 0.004}},
            {"type": "item.completed", "item": {"type": "agent_message", "text": "Final result"}},
            "truncated {",
            {"type": "turn.failed", "error": {"message": "usage limit"}},
        ], "raise SystemExit(7)")
        with tempfile.TemporaryFile(mode="w+", encoding="utf-8") as log:
            with patch.object(ore_worker, "track_call", side_effect=self.track):
                self.assertEqual(ore_worker.run_worker(command, model="sol-test", log=log, timeout=5), 7)
            log.seek(0)
            log_text = log.read()
        self.assertIn("usage limit", log_text)
        self.assertIn("truncated {", log_text)
        self.assertTrue(log_text.rstrip().endswith("Final result"))
        self.assertNotIn("Working", log_text)
        provider, model, usage = self.tracked[0]
        self.assertEqual((provider, model), ("codex", "sol-test"))
        self.assertEqual(usage.set_totals.call_count, 2)
        self.assertEqual(usage.set_totals.call_args.kwargs, {
            "input_tokens": 150, "output_tokens": 70, "cache_read_tokens": 125, "cache_write_tokens": 25,
            "cost_usd": 0.004,
        })

    def test_worker_publishes_usage_while_child_is_running(self):
        with tempfile.TemporaryDirectory() as scratch:
            marker = Path(scratch) / "reported.txt"
            usage = Mock()
            usage.set_totals.side_effect = lambda **_: marker.touch()

            @contextmanager
            def tracked(*_):
                yield usage

            tail = ("import time\nfrom pathlib import Path\n"
                    f"path=Path({str(marker)!r})\n"
                    "for _ in range(100):\n if path.exists(): break\n time.sleep(0.02)\n"
                    "raise SystemExit(0 if path.exists() else 7)")
            command = self.worker_process([
                {"type": "turn.completed", "usage": {"input_tokens": 1, "output_tokens": 2}},
            ], tail)
            with patch.object(ore_worker, "track_call", side_effect=tracked):
                self.assertEqual(ore_worker.run_worker(command, timeout=5), 0)
            usage.set_totals.assert_called_once()

    def test_worker_model_metadata_and_mixed_usage(self):
        events = [
            {"type": "thread.started", "metadata": {"model": "gpt-6.2-sol"}},
            {"type": "turn.completed", "usage": {"input_tokens": 1, "output_tokens": 2}},
            {"type": "turn.completed", "usage": {"model": "gpt-6.2-astra", "input_tokens": 3, "output_tokens": 4}},
        ]
        usage = Mock()
        rows = (json.dumps(row).encode() for row in events)
        ore_worker._worker_events(rows, StringIO(), StringIO(), usage, "unknown")
        self.assertEqual([record.args[0] for record in usage.set_model.call_args_list],
                         ["gpt-6.2-sol", "gpt-6.2-sol", "unknown"])

    def test_legacy_config_model_only_when_unambiguous(self):
        with tempfile.TemporaryDirectory(dir=ore_worker.ROOT / "work") as scratch, patch.dict(os.environ, CODEX_HOME=scratch):
            directory = Path(scratch) / "pictures"
            directory.mkdir()
            (Path(scratch) / "config.toml").write_text('model = "gpt-6.2-sol"\n', encoding="utf-8")
            self.assertEqual(ore_worker.configured_cli_model(directory), "gpt-6.2-sol")
            (directory / ".codex").mkdir()
            (directory / ".codex/config.toml").write_text('model = "other"\n', encoding="utf-8")
            self.assertEqual(ore_worker.configured_cli_model(directory), "unknown")

    def test_worker_timeout_keeps_emitted_usage(self):
        command = self.worker_process([
            {"type": "turn.completed", "usage": {"input_tokens": 5, "output_tokens": 6}},
        ], "import time\ntime.sleep(9)")
        with patch.object(ore_worker, "track_call", side_effect=self.track):
            with self.assertRaises(subprocess.TimeoutExpired):
                ore_worker.run_worker(command, timeout=1)
        self.tracked[0][2].set_totals.assert_called_once_with(input_tokens=5, output_tokens=6,
                                                              cache_read_tokens=None, cache_write_tokens=None,
                                                              cost_usd=None)

    def test_credit_exhaustion_does_not_replay_started_work(self):
        exhausted = {"type": "turn.failed", "error": {"message": "credit_balance_exhausted"}}
        command = self.worker_process([exhausted], "raise SystemExit(1)")
        with patch.object(ore_worker, "track_call", side_effect=self.track):
            with self.assertRaises(ore_worker.CreditBalanceExhausted):
                ore_worker.run_worker(command, timeout=5, fallback_on_exhaustion=True)
            started = {"type": "item.started", "item": {"type": "command_execution"}}
            command = self.worker_process([started, exhausted], "raise SystemExit(1)")
            self.assertEqual(ore_worker.run_worker(command, timeout=5, fallback_on_exhaustion=True), 1)

    def test_worker_uses_picture_maker_at_zero(self):
        auth = SimpleNamespace(returncode=0, stdout="Logged in using ChatGPT", stderr="")
        with (patch.dict(os.environ, CODEX_API_KEY="old-key"),
              patch.object(ore_worker.shutil, "which", return_value="codex"),
              patch.object(ore_worker, "key") as key,
              patch.object(ore_worker.subprocess, "run", return_value=auth) as probe,
              patch.object(ore_worker, "run_worker", return_value=0) as run):
            self.assertEqual(ore_worker.dispatch("research", "test", None), 0)
            key.assert_not_called()
            self.assertNotIn("CODEX_API_KEY", probe.call_args.kwargs["env"])
            self.assertNotIn("CODEX_API_KEY", run.call_args.kwargs["env"])
            self.assertIn("--ephemeral", run.call_args.args[0])

    def test_worker_limit_does_not_retry_with_key(self):
        auth = SimpleNamespace(returncode=0, stdout="Logged in using ChatGPT", stderr="")
        with (patch.object(ore_worker.shutil, "which", return_value="codex"),
              patch.object(ore_worker, "key") as key,
              patch.object(ore_worker.subprocess, "run", return_value=auth),
              patch.object(ore_worker, "run_worker", return_value=1) as run):
            self.assertEqual(ore_worker.dispatch("research", "test", None), 1)
            run.assert_called_once()
            key.assert_not_called()

    def test_judge_prefers_subscription_then_uses_tokens(self):
        status = {"loggedIn": True, "authMethod": "claude.ai", "apiProvider": "firstParty"}
        auth = SimpleNamespace(returncode=0, stdout=json.dumps(status).encode())
        with (patch.dict(os.environ, ANTHROPIC_API_KEY="api-key", CLAUDE_CODE_EFFORT_LEVEL="high"),
              patch.object(ore_judge.shutil, "which", return_value="claude"),
              patch.object(ore_judge.subprocess, "run", return_value=auth),
              patch.object(ore_judge, "run_session", return_value=0) as run):
            for repair in (False, True):
                self.assertEqual(ore_judge.launch("test", log=StringIO(), repair=repair), 0)
                self.assertNotIn("ANTHROPIC_API_KEY", run.call_args.args[2])
                self.assertNotIn("CLAUDE_CODE_EFFORT_LEVEL", run.call_args.args[2])
                self.assertIn("medium", run.call_args.args[0])
            auth.stdout = b'{"loggedIn": false}'
            run.reset_mock()
            with patch.object(ore_judge, "coordinate", return_value=0) as paid:
                self.assertEqual(ore_judge.launch("test", log=StringIO()), 0)
                run.assert_not_called()
                self.assertEqual(paid.call_args.args[2]["ANTHROPIC_API_KEY"], "api-key")
                auth.stdout = json.dumps(status).encode()
                run.return_value = ore_judge.JUDGE_START_UNAVAILABLE
                self.assertEqual(ore_judge.launch("test", log=StringIO()), 0)
                self.assertNotIn("ANTHROPIC_API_KEY", run.call_args.args[2])
                self.assertEqual(paid.call_count, 2)

    def test_paid_judge_has_no_tools_and_delegates_to_separate_sol(self):
        import ore_judge_dispatch as broker
        decisions = [
            {"status": "delegate", "assignments": [{"description": "Review part", "prompt": "Review"}]},
            {"status": "complete", "summary": "Reviewed"},
        ]
        def fable(command, root, env, prompt, log, journal, report_out):
            self.assertEqual(command[command.index("--model") + 1], "judge-model")
            self.assertEqual(command[command.index("--tools") + 1], "")
            self.assertIn("--strict-mcp-config", command)
            self.assertIn("--bare", command)
            report_out["result"] = json.dumps(decisions.pop(0))
            return 0
        with patch.object(broker, "run_session", side_effect=fable), patch.object(broker, "dispatch", return_value=0) as sol, \
                patch.dict(os.environ, {"ORE_ROLE_JUDGE": "judge-model"}):
            self.assertEqual(broker.coordinate("claude", ore_judge.ROOT, {"ANTHROPIC_API_KEY": "test"},
                                               "test", StringIO(), None), 0)
            self.assertEqual(sol.call_count, 1)
            self.assertNotIn("env", sol.call_args.kwargs)

    def test_legacy_image_entry_uses_local_picture(self):
        with tempfile.TemporaryDirectory() as scratch:
            path = Path(scratch) / "image.png"
            with patch.object(ore_worker, "generate") as flux, redirect_stdout(StringIO()):
                ore_worker.image("fixture", path)
            flux.assert_called_once_with("fixture", path, None, width=1536, height=1024)

    def test_ai_usage_survives_refusal_and_skips_local_mock(self):
        response = SimpleNamespace(stop_reason="refusal", content=[], usage=SimpleNamespace(
            input_tokens=50, output_tokens=150, cache_read_input_tokens=227, cache_creation_input_tokens=400,
        ))
        create = Mock(return_value=response)
        sdk = SimpleNamespace(Anthropic=Mock(return_value=SimpleNamespace(messages=SimpleNamespace(create=create))))
        with patch.dict(sys.modules, anthropic=sdk), patch.dict(os.environ, STREAM_ASK_LIVE="1"), \
                patch.object(ai_ask, "track_call", side_effect=self.track), patch.object(ai_ask, "_record"):
            for url in ("https://api.anthropic.com", "http://127.0.0.1:8000"):
                with patch.dict(os.environ, ANTHROPIC_BASE_URL=url):
                    with self.assertRaises(ai_ask.NoAnswer):
                        ai_ask._create("talk", "system", "prompt", {}, kind="talk")
        self.assertEqual(create.call_count, 2)
        self.assertEqual(len(self.tracked), 1)
        provider, model, usage = self.tracked[0]
        self.assertEqual((provider, model), ("claude", ai_ask.MODEL))
        logged = usage.record.call_args.kwargs
        cost = logged.pop("cost_usd")
        self.assertAlmostEqual(cost, (50 * 4 + 150 * 20 + 227 * 0.2 + 400 * 5) / 1_000_000)
        self.assertEqual(logged, {"input_tokens": 50, "output_tokens": 150, "cache_read_tokens": 227,
                                  "cache_write_tokens": 400, "estimated": True})


if __name__ == "__main__":
    unittest.main()
