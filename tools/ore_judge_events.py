"""Write Ore progress journals and decode historical usage records."""
from datetime import datetime, timezone
import json
import threading
from ore_usage import COUNTS


_journal_append_lock = threading.Lock()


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
        with _journal_append_lock, journal.open("a", encoding="utf-8") as stream:
            stream.write(json.dumps(row, ensure_ascii=False) + "\n")
