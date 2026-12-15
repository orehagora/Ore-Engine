"""Publish all audited title mechanic requirements as planning data."""
import argparse
import json

from audit_title_mechanics import LIB, load_implementation_evidence, read, requirement_keys, title_report


OUTPUT = LIB / "title_mechanic_requirements.json"


def generate():
    titles = read(LIB / "titles.json")["titles"]
    games = read(LIB / "prompts.json")["game"]
    catalogue = {entry["id"]: entry for entry in read(LIB / "mechanics.json")["mechanics"]}
    rollout = read(LIB / "catalog/scenario_fixtures.json")
    implementation = load_implementation_evidence()
    for slug, title in titles.items():
        report = title_report(slug, title, games, catalogue, rollout, implementation)
        mechanics = []
        for (_, occurrence), row in zip(requirement_keys(report["mechanics"]), report["mechanics"]):
            entry = {key: row[key] for key in
                     ("id", "catalogue_id", "group", "purpose", "player_input", "ai_uses", "parameters", "needs", "state")
                     if row[key] is not None}
            entry["occurrence"] = occurrence
            entry["configured"] = row["state"] in {"overlay enabled", "engine-provided"}
            mechanics.append(entry)
        yield slug, {"source": report["source"], "mechanics": mechanics}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    titles = dict(generate())
    lines = [f"    {json.dumps(slug)}: {json.dumps(title, ensure_ascii=False, separators=(',', ':'))}"
             for slug, title in titles.items()]
    contents = ('{\n  "schema": 1,\n  "titles": {\n' + ",\n".join(lines) + "\n  }\n}\n").encode("utf-8")
    if args.check:
        if not OUTPUT.is_file() or OUTPUT.read_bytes() != contents:
            parser.exit(1, "Title mechanic planning data needs regeneration.\n")
    else:
        OUTPUT.write_bytes(contents)
    count = sum(len(title["mechanics"]) for title in titles.values())
    print(f"Attached {count:,} mechanic requirements to {len(titles):,} titles.")


if __name__ == "__main__":
    main()
