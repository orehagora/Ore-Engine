"""Compare two completed Ore Engine trace runs and locate the first difference."""
import argparse
import json
import sys
from itertools import zip_longest
from pathlib import Path


def compare(before, after):
    case = "trace header"
    with (before / "trace.jsonl").open("rb") as left, (after / "trace.jsonl").open("rb") as right:
        for line_number, (old, new) in enumerate(zip_longest(left, right), 1):
            if old == new:
                row = json.loads(old)
                case = row.get("case", case)
                continue
            old_row = json.loads(old) if old is not None else {}
            new_row = json.loads(new) if new is not None else {}
            case = old_row.get("case", new_row.get("case", case))
            tick = old_row.get("tick", new_row.get("tick"))
            fields = sorted(key for key in old_row.keys() | new_row.keys()
                            if old_row.get(key) != new_row.get(key))
            details = ", ".join(fields) if fields else "bytes"
            location = f"{case}, tick {tick}" if tick is not None else case
            print(f"RESULT FAIL ({location}, line {line_number}, changed {details})")
            return 1
    print("RESULT PASS (traces are byte-identical)")
    return 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    args = parser.parse_args()
    try:
        return compare(args.before, args.after)
    except (OSError, ValueError) as error:
        print(f"RESULT FAIL ({error})", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
