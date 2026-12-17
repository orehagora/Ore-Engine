"""Report wall time and ten-minute checkpoints from an Ore trial journal."""
import argparse
from datetime import datetime, timedelta, timezone
import json
from pathlib import Path


def report(rows, now):
    start = datetime.fromisoformat(rows[0]["time"])
    previous = start
    boundary = start + timedelta(minutes=10)
    output = []
    for row in rows + [{"time": now.isoformat(), "phase": "now"}]:
        stamp = datetime.fromisoformat(row["time"])
        if stamp < previous:
            raise ValueError("Milestones must be chronological")
        while boundary <= stamp:
            output.append(f'{(boundary-start).total_seconds():.0f}s CHECK {active["phase"]} — {active["detail"]}')
            boundary += timedelta(minutes=10)
        output.append(f'{(stamp-start).total_seconds():.1f}s (+{(stamp-previous).total_seconds():.1f}) '
                      f'{row["phase"]} {row.get("detail", "")}')
        if row["phase"] == "verified":
            output.append("Under 10 minutes" if stamp-start < timedelta(minutes=10) else "Target missed")
            break
        previous, active = stamp, row
    return "\n".join(output)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("journal", type=Path)
    parser.add_argument("phase", nargs="?")
    parser.add_argument("detail", nargs="?")
    args = parser.parse_args()
    rows = [json.loads(line) for line in args.journal.read_text(encoding="utf-8-sig").splitlines()] if args.journal.exists() else []
    now = datetime.now(timezone.utc)
    if args.phase:
        if not args.detail or (not rows and args.phase != "start") or (rows and
                (args.phase == "start" or rows[-1]["phase"] == "verified")):
            parser.error("Use start once, supply evidence for each milestone and use a fresh file after verification.")
        row = dict(time=now.isoformat(), phase=args.phase, detail=args.detail)
        rows.append(row)
        report(rows, now)
        with args.journal.open("a", encoding="utf-8") as journal:
            print(json.dumps(row), file=journal)
    if not rows:
        parser.error("Start a trial first.")
    print(report(rows, now))
