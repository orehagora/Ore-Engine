"""Generate the catalogue-wide mechanic overlay inventory."""
import argparse
from collections import Counter
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CATALOGUE = ROOT / "library/mechanics.json"
REPORT = ROOT / "library/mechanic_needs/MECHANIC_OVERLAYS.md"


def inventory(catalogue):
    ids = [entry["id"] for entry in catalogue]
    if len(ids) != len(set(ids)):
        raise ValueError("duplicate mechanic IDs")
    known = set(ids)
    roots = Counter()
    for entry in catalogue:
        presets = entry.get("record", {})
        if not isinstance(presets, dict) or any(not isinstance(p, dict) for p in presets.values()):
            raise ValueError(f"{entry['id']}: each record preset must be an object")
        roots.update({key for preset in presets.values() for key in preset})
        unknown = [need for need in entry.get("needs", []) if need not in known and ":" not in need]
        if unknown:
            raise ValueError(f"{entry['id']}: unknown mechanic dependencies {unknown}")

    rows = []
    counts = Counter()
    for entry in catalogue:
        presets = entry.get("record", {})
        keys = sorted({key for preset in presets.values() for key in preset})
        route = "Neutral preset" if presets.get("any") else "Named preset" if keys else "Explicit patch or runtime adapter"
        counts[route] += 1
        shared = [key for key in keys if roots[key] > 1]
        dependencies = entry.get("needs", [])
        cells = [entry["id"], route, ", ".join(presets), ", ".join(keys), ", ".join(shared),
                 ", ".join(dependencies), entry.get("group", "")]
        rows.append("| " + " | ".join(str(cell).replace("|", r"\|") or "—" for cell in cells) + " |")
    return counts, rows


def render(catalogue):
    counts, rows = inventory(catalogue)
    lines = [
        "# Mechanic overlay inventory",
        "",
        f"Generated from all {len(catalogue)} mechanics in `library/mechanics.json`.",
        "",
        *[f"- {route} — {count}" for route, count in counts.items()],
        "",
        "Read each row as a record-configuration audit. A preset describes fields the catalogue can supply.",
        "Runtime support still depends on which systems the scenario implements. A shared root is a field",
        "written by multiple mechanics. Inspect the nested fields before migrating a mechanic out of a base",
        "record. A missing preset can indicate an inherent rule, a custom-configured mechanic, or a runtime",
        "hook that needs to be exposed.",
        "",
        "| Mechanic | Activation | Presets | Record keys | Shared roots | Declared needs | Clash group |",
        "|---|---|---|---|---|---|---|",
        *rows,
        "",
    ]
    return "\n".join(lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="compare the existing report with the catalogue")
    args = parser.parse_args()
    mechanics = json.loads(CATALOGUE.read_text(encoding="utf-8"))["mechanics"]
    report = render(mechanics)
    if args.check:
        if not REPORT.exists() or REPORT.read_text(encoding="utf-8") != report:
            parser.exit(1, "Regenerate the report with python tools/audit_mechanic_overlays.py\n")
    else:
        REPORT.write_bytes(report.encode("utf-8"))
    print(f"{len(mechanics)} mechanics audited")


if __name__ == "__main__":
    main()
