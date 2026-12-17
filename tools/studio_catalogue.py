"""Build the lightweight, offline research catalogue for Ore Studio."""
import csv
import json
from pathlib import Path
from ore_rag import LIB, ROOT, mechanic_chunks, mechanic_files

def export():
    source = LIB / "mechanics.json"
    base = {m["id"]: m for m in json.loads(source.read_text(encoding="utf-8-sig"))["mechanics"]}
    rows = mechanic_chunks([source, LIB / "title_mechanic_requirements.json", *mechanic_files()], studio=True)
    target = LIB / "catalog" / "studio_mechanics.json"
    report = ROOT / "docs" / "STUDIO_MECHANICS.csv"
    registry = LIB / "catalog" / "studio_approved.json"
    approved = json.loads(registry.read_text(encoding="utf-8-sig")) if registry.exists() else {}
    extra = []
    with report.open("w", newline="", encoding="utf-8-sig") as stream:
        writer = csv.writer(stream)
        writer.writerow(["ID", "Code status", "Category", "Code references", "Related IDs", "Games", "Description"])
        for row in rows:
            mid = row["id"]
            core = base.get(mid, {})
            status = core.get("status", "done" if row["coded"] else "unverified")
            group = core.get("category") or next(iter(row["groups"]), "Other")
            sources = ", ".join(row["sources"]) or core.get("where", "")
            if not core:
                extra.append([mid, group, status, row["notes"], sources, row["aliases"], ", ".join(row["games"])])
            if mid in approved:
                status = "done"
                sources = ", ".join("engine/game/" + name for name in approved[mid]["sources"]) or "Approved Studio binding"
            writer.writerow([mid, status, group, sources, ", ".join(row["aliases"]), ", ".join(row["games"]), row["notes"]])
    assert len(base) + len(extra) == len(rows)
    temp = target.with_suffix(".tmp")
    temp.write_text(json.dumps(extra, ensure_ascii=False, separators=(",", ":")), encoding="utf-8")
    temp.replace(target)
    print(len(rows), "unique mechanics,", len(extra), "research entries")

if __name__ == "__main__":
    export()
