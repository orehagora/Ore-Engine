"""Offline queue tests. Never launch Worker or write to a real game."""
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
import studio_mechanic_jobs as jobs


class QueueTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        base = Path(tmp.name)
        engine = base / "engine"
        self.source = engine / "game/sim.cpp"
        jobs.atomic(self.source, b"old")
        (engine / "core").mkdir()
        self.queue = base / "queue"
        self.request = self.queue / "inbox/1.json"
        jobs.save(self.request, {"id": "test"})
        self.trace = []
        self.enabled = True
        self.reject = ""
        self.fail = False
        self.change = False
        def ask(folder, stage, prompt, fields):
            self.trace.append(stage)
            if stage == "sol":
                jobs.save(folder / "draft/binding.json", {"test": True})
                jobs.atomic(folder / "draft/engine/game/sim.cpp", b"fixed")
                return {"complete": True, "summary": "implemented", "check": "test_checks"}
            if stage == "judge" and self.change=="unrelated":
                jobs.atomic(self.source.with_name("other.cpp"), b"another edit")
            elif stage == "judge" and self.change:
                jobs.atomic(self.source, b"external")
            return {"approved": self.reject != stage, "reason": stage}

        def build(folder, candidate):
            self.trace.append("build")
            exe = folder / "worker"
            jobs.atomic(exe, candidate["sim.cpp"])
            return exe

        def verify(*args):
            self.trace.append("test")
            if self.fail:
                raise ValueError("check failed")

        mock = patch.multiple(jobs, ROOT=base, ENGINE=engine, WORKER=base / "worker",
                              QUEUE=self.queue, LIVE=base / "approved.json", STATE=base / "status.json",
                              lookup=lambda: {"test": {"id": "test", "status": "unverified"}},
                              running=lambda: self.enabled, ask=ask, build=build, verify=verify)
        mock.start()
        self.addCleanup(mock.stop)
        jobs.atomic(jobs.WORKER, b"old")

    def test_pause_dedup_and_publish(self):
        self.enabled = False
        jobs.drain()
        self.assertTrue(self.request.exists())
        self.assertEqual(self.trace, [])
        self.enabled = True
        jobs.save(self.queue / "inbox/2.json", {"id": "test"})
        jobs.drain()
        self.assertEqual(self.trace, ["sol", "review", "build", "test", "judge"])
        self.assertEqual(jobs.read(jobs.LIVE)["test"]["binding"], {"test": True})
        self.assertEqual(self.source.read_bytes(), b"fixed")
        self.assertEqual(jobs.WORKER.read_bytes(), b"fixed")

    def check_block(self, phase):
        jobs.drain()
        self.assertFalse(jobs.LIVE.exists())
        self.assertEqual(jobs.read(jobs.STATE)["test"]["phase"], phase)
        self.assertEqual(self.source.read_bytes(), b"external" if self.change else b"old")
        self.assertEqual(jobs.WORKER.read_bytes(), b"old")

    def test_preflight(self):
        self.reject = "review"
        self.check_block("Rejected")
        self.assertNotIn("build", self.trace)

    def test_judgment(self):
        self.reject = "judge"
        self.check_block("Rejected")

    def test_failed_check(self):
        self.fail = True
        self.check_block("Blocked")

    def test_failed_build_feedback_and_re_review(self):
        self.fail = True
        self.check_block("Blocked")
        job = next((self.queue / "jobs" / jobs.digest(b"test")).iterdir())
        (job / "build.log").write_text("warning\nerror C3861: missing helper\n")
        jobs.save(job / "sol-result.json", {"complete": True, "check": "test_checks"})
        jobs.save(job / "review-result.json", {"approved": True})
        self.fail = False
        self.trace.clear()
        jobs.save(self.request, {"id": "test"})
        jobs.drain()
        new = next(path for path in job.parent.iterdir() if path != job)
        feedback = jobs.read(new / "draft/feedback.json")
        self.assertEqual(feedback["build.log"], ["error C3861: missing helper"])
        self.assertTrue((new / "recovered.json").is_file())
        self.assertEqual(self.trace, ["sol", "review", "build", "test", "judge"])
        self.assertEqual(jobs.read(jobs.STATE)["test"]["phase"], "Ready")

    def test_unrelated_edit_retested(self):
        self.change = "unrelated"
        jobs.drain()
        self.assertEqual(self.trace, ["sol", "review", "build", "test", "judge", "build", "test"])
        self.assertEqual(self.source.with_name("other.cpp").read_bytes(), b"another edit")
        self.assertEqual(self.source.read_bytes(), b"fixed")
        self.assertEqual(jobs.read(jobs.STATE)["test"]["phase"], "Ready")

    def test_concurrent_edit(self):
        self.change = True
        self.check_block("Blocked")


if __name__ == "__main__":
    unittest.main()
