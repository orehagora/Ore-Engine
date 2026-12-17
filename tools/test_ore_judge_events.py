"""Offline regression test for concurrent progress journal appends."""
from concurrent.futures import ThreadPoolExecutor
from contextlib import contextmanager
import json
from pathlib import Path
from tempfile import TemporaryDirectory
from threading import Barrier, Lock
from time import sleep
import unittest

from ore_judge_events import record_event


class OreFableEventsTest(unittest.TestCase):
    def test_concurrent_appends_are_serialized_through_close(self):
        workers = 8
        start = Barrier(workers, timeout=5)
        open_stream = Lock()
        description = "Départ " * 2048

        with TemporaryDirectory() as tmp:
            path = Path(tmp) / "events.jsonl"

            class Journal:
                @contextmanager
                def open(self, *args, **kwargs):
                    if not open_stream.acquire(blocking=False):
                        raise AssertionError("Journal streams overlapped")
                    try:
                        with path.open(*args, **kwargs) as stream:
                            yield stream
                            # Expose overlap while the writer is still closing.
                            sleep(0.01)
                    finally:
                        open_stream.release()

            journal = Journal()

            def append(worker_id):
                start.wait()
                record_event(journal, "worker_dispatched", id=worker_id, description=description)

            with ThreadPoolExecutor(max_workers=workers) as pool:
                list(pool.map(append, range(workers)))

            contents = path.read_text(encoding="utf-8")

        self.assertTrue(contents.endswith("\n"))
        rows = [json.loads(line) for line in contents.splitlines()]
        self.assertCountEqual([row["id"] for row in rows], range(workers))
        for row in rows:
            self.assertEqual(row["event"], "worker_dispatched")
            self.assertEqual(row["description"], description)


if __name__ == "__main__":
    unittest.main()
