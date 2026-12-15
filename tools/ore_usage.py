"""Process-safe accounting for Ore's AI and Worker workers."""
import ctypes
import json
import math
import os
from pathlib import Path
import sqlite3
import sys
import time
import uuid


COUNTS = ("input_tokens", "output_tokens", "cache_read_tokens", "cache_write_tokens")
# Standard short-context USD per million, in COUNTS order. Session totals can span many requests.
# https://developers.openai.com/api/docs/pricing?context-length=short
WORKER_RATES = {
    "gpt-6.2-sol": (2, 10, .10, 2.50),
    "gpt-6.2-astra": (8, 40, .40, 10),
    "gpt-6-astra": (10, 50, .50, 12.50),
    "gpt-6.1-sol": (2, 10, .10, 2.50),
    "gpt-6.1-terra": (1, 5, .05, 1.25),
    "gpt-6-sol": (2, 10, .20, 2.50),
    "gpt-6-luna": (.10, .50, .01, .125),
    "gpt-5.6-luna": (.20, 1.20, .02, .25),
}
SCHEMA = """CREATE TABLE IF NOT EXISTS calls (
    id TEXT PRIMARY KEY, provider TEXT NOT NULL, model TEXT NOT NULL, pid INTEGER NOT NULL,
    start REAL NOT NULL, seen REAL NOT NULL, end REAL,
    input_tokens INTEGER DEFAULT 0, output_tokens INTEGER DEFAULT 0,
    cache_read_tokens INTEGER DEFAULT 0, cache_write_tokens INTEGER DEFAULT 0,
    cost REAL, unknown_cost INTEGER DEFAULT 0, estimated INTEGER DEFAULT 0,
    api_seconds REAL, sequence INTEGER DEFAULT 0, reported INTEGER DEFAULT 0,
    api_call INTEGER NOT NULL DEFAULT 0
)"""


def _alive(pid):
    if pid == os.getpid():
        return True
    if os.name == "nt":
        import ctypes.wintypes as win
        kernel = ctypes.WinDLL("kernel32", use_last_error=True)
        kernel.OpenProcess.argtypes = (win.DWORD, win.BOOL, win.DWORD)
        kernel.OpenProcess.restype = win.HANDLE
        kernel.WaitForSingleObject.argtypes = (win.HANDLE, win.DWORD)
        kernel.WaitForSingleObject.restype = win.DWORD
        kernel.CloseHandle.argtypes = (win.HANDLE,)
        handle = kernel.OpenProcess(0x100000, False, pid)
        if not handle:
            return ctypes.get_last_error() == 5
        try:
            return kernel.WaitForSingleObject(handle, 0) == 258
        finally:
            kernel.CloseHandle(handle)
    try:
        os.kill(pid, 0)
        return True
    except ProcessLookupError:
        return False
    except PermissionError:
        return True


def data_root():
    if os.environ.get("ORE_DATA"):
        return Path(os.environ["ORE_DATA"]).resolve()
    return Path(__file__).resolve().parents[1]


def _snapshot(db):
    result = {}
    for provider in ("claude", "codex"):
        row = db.execute("""SELECT sum(CASE WHEN provider='claude' OR api_call THEN input_tokens END),
            sum(CASE WHEN provider='claude' OR api_call THEN output_tokens END),
            sum(CASE WHEN provider='claude' OR api_call THEN cache_read_tokens END),
            sum(CASE WHEN provider='claude' OR api_call THEN cache_write_tokens END),
            sum(CASE WHEN provider='claude' OR api_call THEN cost END),
            max((provider='claude' OR api_call) AND (unknown_cost OR (end IS NOT NULL AND reported=0))),
            max((provider='claude' OR api_call) AND estimated), sum(api_seconds),
            sum(CASE WHEN provider='claude' OR api_call THEN sequence END),max(seen),sum((provider='claude' OR api_call) AND end IS NOT NULL AND reported=0),max(api_call)
            FROM calls WHERE provider=?""", (provider,)).fetchone()
        fields = dict(zip(COUNTS, (int(n or 0) for n in row[:4])))
        seconds, start, end, pids = 0., None, 0., set()
        for left, right, pid in db.execute(
                "SELECT start,end,pid FROM calls WHERE provider=? ORDER BY start", (provider,)):
            if right is None:
                pids.add(pid)
            if start is None or left > end:
                if start is not None:
                    seconds += end - start
                start = left
            end = max(end, right if right is not None else math.inf)
        if start is not None and not pids:
            seconds += end - start
        latest = db.execute("""SELECT end-start,api_seconds,
            CASE WHEN provider='claude' OR api_call THEN cost ELSE 0 END,
            (provider='claude' OR api_call) AND estimated,
            (provider='claude' OR api_call) AND (unknown_cost OR reported=0)
            FROM calls WHERE provider=?
            AND end IS NOT NULL ORDER BY end DESC LIMIT 1""", (provider,)).fetchone()
        result[provider] = dict(fields, tokens=sum(fields.values()), cost_usd=row[4] or 0.,
            known_cost=row[4] is not None or (provider == "codex" and row[11] == 0),
            unknown_cost=bool(row[5]), estimated=bool(row[6]),
            unreported_calls=int(row[10] or 0),
            api_seconds=row[7], usage_sequence=int(row[8] or 0), seconds=seconds,
            last_seconds=latest[0] if latest else None, last_api_seconds=latest[1] if latest else None,
            last_cost_usd=latest[2] if latest else None, last_estimated=bool(latest and latest[3]),
            last_unknown_cost=bool(latest and latest[4]),
            active_since=start if pids else None, active=bool(pids), active_pids=sorted(pids), last_seen=row[9])
    return result


def _publish(directory, data):
    target = directory / "usage-display.json"
    temporary = target.with_suffix(".tmp")
    temporary.write_text(json.dumps(data, allow_nan=False), encoding="utf-8")
    for attempt in range(6):
        try:
            os.replace(temporary, target)
            return
        except PermissionError:
            if attempt == 5:
                raise
            time.sleep(.02)


def _update(root, operation):
    directory = root / "work" / "auto-generation"
    directory.mkdir(parents=True, exist_ok=True)
    db = sqlite3.connect(directory / "usage.sqlite3", timeout=8)
    try:
        db.execute("BEGIN IMMEDIATE")
        db.execute(SCHEMA)
        if "api_call" not in {column[1] for column in db.execute("PRAGMA table_info(calls)")}:
            # Older Worker rows don't identify how the request was authenticated.
            db.execute("ALTER TABLE calls ADD COLUMN api_call INTEGER NOT NULL DEFAULT 0")
        for pid, in db.execute("SELECT DISTINCT pid FROM calls WHERE end IS NULL").fetchall():
            if not _alive(pid):
                db.execute("UPDATE calls SET end=seen WHERE pid=? AND end IS NULL", (pid,))
        operation(db)
        # Publish under the writer lock to prevent a slower worker overwriting newer totals.
        try:
            _publish(directory, _snapshot(db))
        finally:
            # A reader locking the display file must never discard a provider's accounting.
            # The next update republishes all persisted totals.
            db.commit()
    finally:
        db.close()


class UsageCall:
    def __init__(self, provider, model, root):
        self.api_call = provider == "openai"
        self.subscription = False  # set for the AI sign-in sessions: activity only, no tokens or dollars
        self.provider = {"anthropic": "claude", "openai": "codex"}.get(provider, provider)
        if self.provider not in ("claude", "codex"):
            raise ValueError("Unexpected Ore usage provider")
        self.model = model or "unknown"
        self.root = Path(root) if root is not None else data_root()
        self.id = uuid.uuid4().hex

    def _write(self, operation):
        try:
            _update(self.root, operation)
        except (OSError, sqlite3.Error) as exc:
            print("Ore usage meter:", exc, file=sys.stderr)

    def __enter__(self):
        now = time.time()
        self._write(lambda db: db.execute(
            "INSERT INTO calls(id,provider,model,pid,start,seen,api_call) VALUES (?,?,?,?,?,?,?)",
            (self.id, self.provider, self.model, os.getpid(), now, now, self.api_call)))
        return self

    def __exit__(self, *_):
        now = time.time()
        self._write(lambda db: db.execute("UPDATE calls SET end=max(start,?),seen=?,reported=max(reported,?) WHERE id=?",
                                         (now, now, self.subscription, self.id)))

    def record(self, **fields):
        """Add a new event. Input, cache reads, cache writes and output are disjoint."""
        self._report(False, **fields)

    def set_model(self, model):
        if isinstance(model, str) and model and model != self.model:
            self.model = model
            self._write(lambda db: db.execute("UPDATE calls SET model=? WHERE id=?", (model, self.id)))

    def set_totals(self, **fields):
        """Replace this invocation's totals with the provider's cumulative or final report."""
        self._report(True, **fields)

    def _report(self, replace, *, input_tokens=0, output_tokens=0, cache_read_tokens=0,
                cache_write_tokens=0, cost_usd=None, estimated=False, api_seconds=None):
        counts = [max(0, int(n or 0)) for n in (input_tokens, output_tokens, cache_read_tokens,
                                                cache_write_tokens)]
        if self.subscription or (self.provider == "codex" and not self.api_call):
            return  # Subscription calls record activity only: coins and dollars show API use.
        if cost_usd is None and any(counts) and self.api_call and self.model in WORKER_RATES:
            cost_usd = sum(n * rate for n, rate in zip(counts, WORKER_RATES[self.model])) / 1_000_000
            estimated = True
        if cost_usd is not None and (not math.isfinite(cost_usd) or cost_usd < 0):
            cost_usd = None
        unknown = cost_usd is None and any(counts) and (self.provider == "claude" or self.api_call)

        def write(db):
            db.row_factory = sqlite3.Row
            old = db.execute("SELECT * FROM calls WHERE id=?", (self.id,)).fetchone()
            if old is None:
                return
            totals = counts if replace else [old[k] + n for k, n in zip(COUNTS, counts)]

            def metric(key, new):
                if replace or old[key] is None:
                    return new
                return old[key] + (new or 0)

            db.execute("""UPDATE calls SET input_tokens=?,output_tokens=?,cache_read_tokens=?,
                cache_write_tokens=?,cost=?,unknown_cost=?,estimated=?,api_seconds=?,seen=?,
                reported=1, sequence=sequence+? WHERE id=?""", (*totals, metric("cost", cost_usd),
                unknown or (not replace and old["unknown_cost"]), estimated or (not replace and old["estimated"]),
                metric("api_seconds", api_seconds), time.time(),
                int(sum(totals) > sum(old[k] for k in COUNTS)), self.id))
        self._write(write)


def track_call(provider, model=None, *, root=None):
    return UsageCall(provider, model, root)


def refresh_display(root=None):
    _update(Path(root) if root is not None else data_root(), lambda db: None)
