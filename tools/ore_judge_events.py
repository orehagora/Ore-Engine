"""Read the coding agent's streaming output and keep a compact, live Ore progress journal."""
from datetime import datetime, timezone
import json
import subprocess
from ore_usage import COUNTS, track_call
from ore_background import background_console


JUDGE_START_UNAVAILABLE = 78


def message_counts(usage):
    fields = {"input_tokens": "input_tokens", "output_tokens": "output_tokens",
              "cache_read_tokens": "cache_read_input_tokens", "cache_write_tokens": "cache_creation_input_tokens"}
    return {target: value for target, source in fields.items()
            if type(value := usage.get(source)) is int and value >= 0}


def interim_cost(model, counts, usage):
    # Standard global list prices, USD per million. The CLI's final USD value supersedes this.
    # https://platform.claude.com/docs/en/about-claude/pricing
    rates = {"claude-fable-5-2": (8, 40, .20), "claude-opus-5-5": (4, 20, .20),
             "claude-sonnet-5-5": (2, 10, .10), "claude-haiku-5-5": (.10, .50, .01)}
    if model not in rates:
        return None
    inp, out, read = rates[model]
    cache = usage.get("cache_creation") or {}
    hour = cache.get("ephemeral_1h_input_tokens", 0) if isinstance(cache, dict) else 0
    if type(hour) is not int:
        return None
    return (counts["input_tokens"] * inp + counts["output_tokens"] * out +
            counts["cache_read_tokens"] * read + counts["cache_write_tokens"] * inp * 1.25 +
            hour * inp * .75) / 1_000_000


class SessionUsage:
    """Assistant events may repeat one message. The terminal report also includes delegated work."""
    def __init__(self, meter):
        self.meter = meter
        self.messages = {}
        self.costs = {}

    def observe(self, event):
        if event.get("type") == "result" or ("type" not in event and "is_error" in event):
            raw = event.get("usage")
            counts = message_counts(raw) if isinstance(raw, dict) else {}
            ms, usd = event.get("duration_api_ms"), event.get("total_cost_usd")
            by_model = event.get("modelUsage")
            if usd is None and isinstance(by_model, dict) and by_model:
                prices = [row.get("costUSD") if isinstance(row, dict) else None for row in by_model.values()]
                if all(type(v) in (int, float) and v >= 0 for v in prices):
                    usd = sum(prices)
            final = {}
            if type(ms) in (int, float) and ms >= 0:
                final["api_seconds"] = ms / 1000
            if type(usd) in (int, float) and usd >= 0:
                final["cost_usd"] = usd
            elif self.costs and all(v is not None for v in self.costs.values()):
                if not counts or all(counts.get(k, 0) == v for k, v in self.totals().items()):
                    final.update(cost_usd=sum(self.costs.values()), estimated=True)
            if counts or "cost_usd" in final:
                self.meter.set_totals(**(counts or self.totals()), **final)
            return
        if event.get("type") != "assistant":
            return
        message = event.get("message") or {}
        if not isinstance(message, dict):
            return
        mid, usage = message.get("id"), message.get("usage")
        if not isinstance(mid, str) or not mid or not isinstance(usage, dict):
            return
        counts = message_counts(usage)
        if not counts:
            return
        previous = self.messages.get(mid, {})
        counts = {k: max(counts.get(k, 0), previous.get(k, 0)) for k in COUNTS}
        if counts == self.messages.get(mid):
            return
        self.messages[mid] = counts
        self.costs[mid] = interim_cost(message.get("model"), counts, usage)
        priced = all(v is not None for v in self.costs.values())
        self.meter.set_totals(**self.totals(),
                              cost_usd=sum(self.costs.values()) if priced else None, estimated=priced)

    def totals(self):
        return {k: sum(m[k] for m in self.messages.values()) for k in COUNTS}


def record_event(journal, event, **fields):
    if journal:
        row = {"time": datetime.now(timezone.utc).isoformat(timespec="seconds"), "event": event, **fields}
        with journal.open("a", encoding="utf-8") as stream:
            stream.write(json.dumps(row, ensure_ascii=False) + "\n")


def run_session(command, directory, env, prompt, log, journal, agent="ore-judge", report_out=None):
    with track_call("claude", agent, root=directory) as meter:
        meter.subscription = "ANTHROPIC_API_KEY" not in env
        return _run(command, directory, env, prompt, log, journal, SessionUsage(meter), report_out)


def _run(command, directory, env, prompt, log, journal, usage, report_out=None):
    workers = {}
    report = None
    acted = False
    unavailable = False

    def record(event, **fields):
        record_event(journal, event, **fields)

    record("launch")
    with subprocess.Popen(command, cwd=directory, env=env, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                          stderr=log, **background_console()) as process:
        try:
            process.stdin.write(prompt.encode("utf-8"))
        except BrokenPipeError:
            pass
        finally:
            try:
                process.stdin.close()
            except BrokenPipeError:
                pass
        for line in process.stdout:
            try:
                data = json.loads(line)
            except ValueError:
                print(line.decode("utf-8", "replace").strip(), file=log, flush=True)
                continue
            if not isinstance(data, dict):
                continue
            usage.observe(data)
            kind = data.get("type")
            if kind == "assistant":
                error = data.get("error")
                unavailable |= error in ("authentication_failed", "rate_limit", "billing_error")
                acted |= not error and any(b.get("type") in ("text", "tool_use") for b in (data.get("message") or {}).get("content", []) if isinstance(b, dict))
            if kind == "rate_limit_event":
                unavailable |= (data.get("rate_limit_info") or {}).get("status") == "rejected"
            if kind == "system" and data.get("subtype") == "init":
                record("coordinator_started", model=data.get("model"))
            elif kind == "system" and data.get("subtype") in ("task_started", "task_notification"):
                record(data["subtype"], task=data.get("task_id"), tool=data.get("tool_use_id"),
                       status=data.get("status"))
            elif kind == "result" or (kind is None and "is_error" in data):
                report = data
                if report_out is not None:
                    report_out.update(data)
                print(json.dumps(data, ensure_ascii=False), file=log, flush=True)
            elif kind in ("assistant", "user"):
                content = data.get("message", {}).get("content", [])
                for block in content if isinstance(content, list) else ():
                    if not isinstance(block, dict):
                        continue
                    if block.get("type") == "tool_use" and block.get("name") in ("Agent", "Task"):
                        assignment = block.get("input") or {}
                        worker = assignment.get("subagent_type", "agent")
                        workers[block.get("id")] = worker
                        record("worker_dispatched", worker=worker, id=block.get("id"),
                               description=assignment.get("description") or worker,
                               background=bool(assignment.get("run_in_background")))
                    elif block.get("type") == "tool_result" and block.get("tool_use_id") in workers:
                        worker = workers.pop(block["tool_use_id"])
                        record("worker_tool_returned", worker=worker, id=block["tool_use_id"],
                               error=bool(block.get("is_error")))
        code = process.wait()
    failed = report is None or report.get("is_error", True) or bool(report.get("permission_denials"))
    status = code or int(bool(failed))
    if status and unavailable and not acted:
        status = JUDGE_START_UNAVAILABLE
    record("coordinator_exited", code=status)
    return status
