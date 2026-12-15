"""Estimate mechanic authoring effort and show where the audit suggests shared logic."""
import argparse
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import re

from plan_mechanic_reuse import DEFAULT_GROUPED, ROOT, collect, load_rows


def exact_signature(row, include_archetype=True):
    requirement = row["requirement"]
    purpose = " ".join((requirement.get("purpose") or "").casefold().split())
    if not purpose:
        return None
    return json.dumps([
        row["topology"] if include_archetype else None, requirement["group"], purpose,
        *(requirement.get(key) for key in ("player_input", "parameters", "ai_uses", "needs")),
    ], sort_keys=True, ensure_ascii=False)


def identity(row):
    requirement = row.get("requirement", row)
    return row["title"], requirement["id"], row["occurrence"]


def hours(bounds):
    return [round(minutes / 60, 3) for minutes in bounds]


def effort(row, candidates):
    requirement = row["requirement"]
    description = f'{requirement["id"]} {requirement.get("purpose") or ""}'.lower()
    has_ai = str(requirement.get("ai_uses")).lower() == "yes"
    has_dependencies = bool(requirement.get("needs"))
    multi_system = bool(re.search(
        r"\b(?:network|multiplayer|rewind|rollback|procedural|phase transition|persistent world|"
        r"across (?:levels|missions)|pathfind|state machine|physics simulation)\w*\b", description))
    if requirement.get("catalogue_id") and requirement.get("implementation_evidence"):
        band, code = "Mapped runtime with evidence", (3, 15)
    elif candidates or requirement.get("implementation_evidence"):
        band, code = "Possible runtime reuse or adapter", (5, 30)
    elif multi_system or (has_ai and has_dependencies):
        band, code = "Multiple systems or AI dependencies", (30, 120)
    elif has_ai or has_dependencies or requirement.get("parameters"):
        band, code = "Behavior with integration work", (15, 55)
    else:
        band, code = "Behavior with limited implementation evidence", (8, 35)
    setup = (2, 8) if has_dependencies or requirement.get("parameters") else (1, 4)
    verify = (4, 15) if has_ai or has_dependencies or multi_system else (2, 8)
    return band, code, setup, verify


def estimates(rows, catalogue):
    matched = {identity(row): row["candidates"] for row in collect(rows, catalogue)}
    signatures = Counter(filter(None, map(exact_signature, rows)))
    archetypes = defaultdict(set)
    for row in rows:
        if row["topology"] and (signature := exact_signature(row, include_archetype=False)):
            archetypes[signature].add(row["topology"])
    for row in rows:
        title, ident, occurrence = identity(row)
        candidates = matched.get((title, ident, occurrence), {})
        signature = exact_signature(row)
        repeated = signature is not None and signatures[signature] > 1
        cross_archetype = exact_signature(row, include_archetype=False)
        band, code, setup, verify = effort(row, candidates)
        requirement = row["requirement"]
        yield {
            "title": title, "id": ident, "occurrence": occurrence, "title_archetype": row["topology"],
            "purpose": requirement.get("purpose"), "player_input": requirement.get("player_input"),
            "ai_uses": requirement.get("ai_uses"), "parameters": requirement.get("parameters"),
            "needs": requirement.get("needs"), "audit_state": requirement["state"],
            "family": row["family"], "batch": row["batch"], "classification_basis": row["assignment_basis"],
            "runtime_candidates": candidates, "repeated_signature": (
                hashlib.sha256(signature.encode("utf-8")).hexdigest() if repeated else None),
            "cross_archetype_signature": (hashlib.sha256(cross_archetype.encode("utf-8")).hexdigest()
                                          if len(archetypes.get(cross_archetype, ())) > 1 else None),
            "estimate_band": band, "coding_minutes_if_needed": code, "profile_minutes": setup,
            "verification_minutes": verify,
            "estimated_engineering_hours": {
                "coding_if_needed": hours(code), "profile": hours(setup), "verification": hours(verify),
            },
        }


def totals(entries):
    """Count repeated, identical audit signatures once for conditional code reuse."""
    shared = {}
    solo = [0, 0]
    title_work = [0, 0]
    for row in entries:
        code = row["coding_minutes_if_needed"]
        signature = row["repeated_signature"]
        if signature:
            prior = shared.get(signature, (0, 0))
            shared[signature] = [max(a, b) for a, b in zip(prior, code)]
        for i in range(2):
            solo[i] += code[i]
            title_work[i] += row["profile_minutes"][i] + row["verification_minutes"][i]
    coding = [sum(row["coding_minutes_if_needed"][i] for row in entries if not row["repeated_signature"]) +
              sum(bounds[i] for bounds in shared.values()) for i in range(2)]
    result = {
        "requirements": len(entries), "coding_each_independently_minutes": solo,
        "coding_if_matching_signatures_share_minutes": coding, "profile_and_verification_minutes": title_work,
        "total_if_matching_signatures_share_minutes": [sum(pair) for pair in zip(coding, title_work)],
    }
    result["estimated_engineering_hours"] = {
        key.removesuffix("_minutes"): hours(bounds) for key, bounds in result.items() if key.endswith("_minutes")
    }
    return result


def write_json(path, data):
    path.write_text(json.dumps(data, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--grouped", type=Path, default=DEFAULT_GROUPED)
    selection = parser.add_mutually_exclusive_group()
    selection.add_argument("--title", help="estimate one existing title slug")
    selection.add_argument("--selection", type=Path, help="JSON array of title, id and occurrence for a proposed game")
    args = parser.parse_args()
    catalogue = {row["id"]: row for row in json.loads((ROOT / "library/mechanics.json").read_text(encoding="utf-8"))["mechanics"]
                 if row["status"] == "done"}
    entries = list(estimates(load_rows(args.grouped), catalogue))
    by_title = defaultdict(list)
    for row in entries:
        by_title[row["title"]].append(row)
    if args.title or args.selection:
        if args.title:
            if args.title not in by_title:
                parser.error("title has no rows in the open requirements index")
            selected = by_title[args.title]
        else:
            indexed = {identity(row): row for row in entries}
            references = dict.fromkeys(map(identity, json.loads(args.selection.read_text(encoding="utf-8"))))
            if missing := set(references) - indexed.keys():
                parser.error(f"{len(missing)} selected requirements are missing from the index")
            selected = [indexed[key] for key in references]
        print(json.dumps(totals(selected), indent=2))
        return
    with args.grouped.with_name("mechanic-estimates.jsonl").open("w", encoding="utf-8") as output:
        for row in entries:
            output.write(json.dumps(row, ensure_ascii=False) + "\n")
    bands = Counter(row["estimate_band"] for row in entries)
    signatures = {row["repeated_signature"] for row in entries if row["repeated_signature"]}
    cross_archetype = {row["cross_archetype_signature"] for row in entries if row["cross_archetype_signature"]}
    write_json(args.grouped.with_name("mechanic-estimates-by-title.json"), {
        "basis": "Uncalibrated engineering-effort ranges. Live game startup and generation latency are separate.",
        "signature_scope": "Same archetype, group, normalized requirement description, input, parameters, AI flag, and dependencies.",
        "portfolio": totals(entries), "repeated_signature_groups": len(signatures),
        "rows_in_repeated_signature_groups": sum(bool(r["repeated_signature"]) for r in entries),
        "cross_archetype_candidate_groups": len(cross_archetype),
        "rows_in_cross_archetype_candidate_groups": sum(bool(r["cross_archetype_signature"]) for r in entries),
        "rows_with_runtime_candidates": sum(bool(r["runtime_candidates"]) for r in entries), "estimate_bands": bands,
        "titles": {title: totals(rows) for title, rows in sorted(by_title.items())},
    })
    print(f"Estimated {len(entries):,} open requirements across {len(by_title):,} titles. Found {len(signatures):,} repeated behavior signatures.")


if __name__ == "__main__":
    main()
