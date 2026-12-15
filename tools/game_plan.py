"""Game layout plans: one file per game prompt in library/games/, checked against the library before anything is built.

    python tools/game_plan.py path "<prompt>"     the plan file for a prompt
    python tools/game_plan.py resolve-title "<prompt>"   the catalogue slug of a title or alias
    python tools/game_plan.py steam-details "<title or AppID>"  store facts and remaining research
    python tools/game_plan.py check <plan.json>   one line per problem, exit 1 if any
    python tools/game_plan.py requirements <title_slug>   all planning requirements for a title
    python tools/game_plan.py achievements <title_or_map_slug>   full achievement plan
    python tools/game_plan.py roster <title_or_map_slug>   planned actors and objects
    python tools/game_plan.py sweep               every plan by stage, PASS / FAIL of check
STREAM_LIBRARY overrides the library folder (as tools/desk.py). Stdlib only.
"""
import glob
import hashlib
import json
import os
import re
import sys
from pathlib import Path

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from censor import censor  # noqa: E402
from make_titles import tokens as title_tokens  # noqa: E402
from fetch_steam_titles import title_key as steam_title_key  # noqa: E402
from build_title_achievements import lookup as title_achievements  # noqa: E402
from build_title_rosters import lookup as title_roster  # noqa: E402
from steam_preplanning import assess, field, goal_coverage, published_steam_records, scoped_archived_timing  # noqa: E402

LIBRARY = os.environ.get("STREAM_LIBRARY") or os.path.join(os.environ.get("ORE_DATA") or ROOT, "library")


def key(prompt):
    """The prompts.json key: stream/library.gd norm() (censor the first 150 chars, lower case, control chars as spaces, single spaces)."""
    return " ".join(w for w in "".join(c if ord(c) >= 32 else " " for c in censor(prompt[:150]).lower()).split(" ") if w)


def path(prompt):
    k = key(prompt)
    return os.path.join(LIBRARY, "games", "-".join(re.findall(r"[a-z0-9]+", k))[:60].strip("-") + "-" + hashlib.sha1(k.encode("utf-8")).hexdigest()[:8] + ".json")


def resolve_title(prompt):
    with open(os.path.join(LIBRARY, "titles.json"), encoding="utf-8") as source:
        registry = json.load(source)
    name = title_tokens(prompt)
    for slug, entry in registry["titles"].items():
        if name in entry["keys"]:
            return slug
    alias = registry.get("aliases", {}).get(name)
    if alias:
        return alias
    index = steam_index()
    steam_key = steam_title_key(prompt)
    if steam_key.startswith("steam:") and steam_key[6:] in index.get("apps", {}):
        return "steam_" + steam_key[6:]
    matches = index.get("titles", {}).get(steam_key, ())
    reviews = index.get("reviews", {})
    if matches and (len(matches) == 1 or reviews.get(matches[0]) != reviews.get(matches[1])):
        return "steam_" + matches[0]


def steam_index():
    return steam_file("steam_titles.json")


def steam_file(name):
    source = os.path.join(LIBRARY, name)
    if not os.path.isfile(source):
        source = os.path.join(ROOT, "library", name)
    if not os.path.isfile(source):
        return {}
    with open(source, encoding="utf-8") as f:
        return json.load(f)


def steam_details(prompt):
    index = steam_index()
    key = steam_title_key(prompt)
    appid = key.removeprefix("steam:").removeprefix("steam_")
    if appid not in index.get("apps", {}):
        matches = index.get("titles", {}).get(key, ())
        reviews = index.get("reviews", {})
        if not matches:
            raise SystemExit("Unknown Steam title or AppID: " + prompt)
        if len(matches) > 1 and reviews[matches[0]] == reviews[matches[1]]:
            raise SystemExit("Several Steam games share this title. Enter an AppID from " + ", ".join(matches) + ".")
        appid = matches[0]
    data = steam_file("steam_title_details.json")
    entry = data.get("apps", {}).get(appid)
    if not entry:
        raise SystemExit("No Steam metadata found for AppID " + appid)
    entry = {"name": index["apps"][appid], **entry}
    labels = data.get("tag_names", {})
    result = {"appid": appid, **entry,
              "tags": [labels[str(tag)] for tag in entry.get("tag_ids", ()) if str(tag) in labels]}
    research = steam_file("steam_reference_facts.json").get(appid)
    if research:
        result["reviewed_research"] = research
    evidence = {}
    run_root = Path(ROOT) / "work" / "steam-reference-research"
    for run in sorted(run_root.iterdir(), reverse=True) if run_root.is_dir() else ():
        for suffix in (".json", ".partial.json"):
            source_path = run / "evidence" / (appid + suffix)
            if source_path.is_file():
                with source_path.open(encoding="utf-8") as stream:
                    evidence = json.load(stream)
                break
        if evidence:
            break
    ore_plan = steam_file("steam_ore_preplanning.json").get(appid)
    published_records = steam_file("source_achievement_items.json").get("titles", {})
    published = published_steam_records(published_records).get(appid)
    timing = steam_file("steam_timing_evidence.json").get("apps", {}).get(appid)
    roster = steam_file(f"steam_rosters/{appid}.json")
    result["preplanning"] = assess(appid, entry, research or {}, evidence, ore_plan, published, timing, roster)
    if timing:
        result["archived_timing_evidence"] = scoped_archived_timing(timing, research or {})
    if roster:
        result["published_roster"] = roster
    if evidence:
        result["collected_evidence"] = evidence
    schema = evidence.get("sources", {}).get("achievements", {})
    if schema.get("status") == "checked" or published:
        result["steam_goal_coverage"] = goal_coverage(schema, research or {}, published)
    if ore_plan:
        result["ore_preplanning"] = ore_plan
    if slug := entry.get("ore_title"):
        aliases = [alias for alias, title in steam_file("titles/aliases.json").items() if title == slug]
        if aliases and result["preplanning"]["aliases"]["status"] == "unknown":
            result["preplanning"]["aliases"] = field("partial", "Aliases are recorded for the edition-linked Ore title.",
                                                      forms=aliases, sources=["titles/aliases.json"])
        source = published_records.get(slug)
        if source:
            result["linked_achievement_reference"] = {"ore_title": slug, **source}
        planning_records = {}
        for field_name, file_name in (
            ("timing", "title_playtimes.json"),
            ("mechanic_requirements", "title_mechanic_requirements.json"),
            ("achievements", "title_achievements.json"),
            ("actors_and_objects", "title_actor_rosters.json"),
            ("scenarios", "title_scenarios.json"),
        ):
            record = steam_file(file_name).get("titles", {}).get(slug)
            if record:
                planning_records[field_name] = record
        if planning_records:
            result["linked_ore_records"] = planning_records
    return result


def title_requirements(slug):
    name = "title_mechanic_requirements.json"
    source = os.path.join(LIBRARY, name)
    if not os.path.isfile(source):
        source = os.path.join(ROOT, "library", name)
    with open(source, encoding="utf-8") as f:
        titles = json.load(f)["titles"]
    if slug not in titles:
        raise SystemExit("Unknown title slug: " + slug)
    return titles[slug]


def _strings(v):
    if isinstance(v, str):
        yield v
    elif isinstance(v, dict):
        for x in v.values():
            yield from _strings(x)
    elif isinstance(v, list):
        for x in v:
            yield from _strings(x)


def roster_problems(roster, goals, known):
    if not isinstance(roster, dict) or not isinstance(roster.get("actors"), list) or not roster["actors"]:
        return ["actor_roster needs actor and object slots"]
    found = set()
    bad = []
    active = False
    for row in roster["actors"]:
        if not isinstance(row, dict) or not isinstance(row.get("id"), str) or not row["id"] or row["id"] in found:
            bad.append("actor roster needs unique, nonempty slot IDs")
            continue
        found.add(row["id"])
        active |= row.get("autonomous") is True
        if not all(isinstance(row.get(k), list) and row[k] and all(
            isinstance(value, str) and value.strip() for value in row[k]
        ) for k in ("mechanics", "animations", "sections")):
            bad.append(f"roster slot {row['id']!r} needs mechanics, animations and sections")
        elif not set(row["mechanics"]) <= known:
            bad.append(f"roster slot {row['id']!r} needs an unknown mechanic")
        if not isinstance(row.get("ai"), str) or not row["ai"].strip():
            bad.append(f"roster slot {row['id']!r} needs AI behavior or NA")
    if roster.get("non_player_ai") != ("required" if active else "NA"):
        bad.append("roster non_player_ai does not match the autonomous slots")
    goal_ids = {a.get("id") for a in goals if isinstance(a, dict) and isinstance(a.get("id"), str)}
    bindings = roster.get("achievement_bindings")
    if not isinstance(bindings, list) or any(
        not isinstance(b, dict) or not isinstance(b.get("achievement_id"), str) or b["achievement_id"] not in goal_ids
        or not isinstance(b.get("slot_ids"), list) or not b["slot_ids"]
        or any(not isinstance(slot, str) or slot not in found for slot in b["slot_ids"]) for b in bindings
    ):
        bad.append("actor roster has an unresolved achievement binding")
    return bad


def check(plan_file):
    load = lambda name: json.load(open(os.path.join(LIBRARY, name), encoding="utf-8"))
    known = {m["id"] for m in load("mechanics.json")["mechanics"]}
    records = load("prompts.json").get("game", {})
    genres = load("genres.json")
    bases = {b["genre"] for b in genres["bases"] if "genre" in b}  # the worlds; the other bases are mechanic systems
    try:
        p = json.load(open(plan_file, encoding="utf-8"))
    except (OSError, ValueError) as e:
        return ["cannot read plan: %s" % e]
    bad, missing = [], set(p.get("missing", []))
    for m in p.get("mechanics", []):
        if m.get("id") not in known:
            bad.append("unknown mechanic %r" % m.get("id"))
        if m.get("from") == "prompt" and (m.get("score") or 0) < 85:
            bad.append("prompt mechanic %r scores %s (under 85)" % (m.get("id"), m.get("score")))
    bad += ["unknown removed mechanic %r" % r for r in p.get("removed", []) if r not in known]
    if p.get("base_genre") not in bases:
        bad.append("base_genre %r is not a base in genres.json" % p.get("base_genre"))
    titles = load("titles.json") if os.path.exists(os.path.join(LIBRARY, "titles.json")) else {}
    title_slug = p.get("title")
    if title_slug and titles and title_slug not in titles.get("titles", {}):
        steam_id = title_slug[6:] if isinstance(title_slug, str) and title_slug.startswith("steam_") else ""
        if not steam_id or steam_id not in steam_index().get("apps", {}):
            bad.append("title %r is not in titles.json or the Steam catalogue" % title_slug)
    for a in p.get("achievements") if isinstance(p.get("achievements"), list) else []:
        kind = a.get("kind") if isinstance(a, dict) else None
        if kind is not None and titles and kind not in titles.get("kinds", {}):
            bad.append("achievement kind %r is not in titles.json kinds" % kind)
    if "achievement_plan" in p:
        goals = p["achievement_plan"]
        if not isinstance(goals, list) or not goals:
            bad.append("achievement_plan must contain playable goal entries")
        else:
            seen = set()
            for a in goals:
                if not isinstance(a, dict):
                    bad.append("achievement plan entry must be an object")
                    continue
                goal_id = a.get("id")
                if not isinstance(goal_id, str) or not goal_id or goal_id in seen:
                    bad.append("achievement plan needs unique, nonempty goal IDs")
                else:
                    seen.add(goal_id)
                if not isinstance(a.get("condition"), str) or not a["condition"].strip():
                    bad.append(f"achievement {goal_id!r} has no condition")
                locations = a.get("locations")
                if not isinstance(locations, list) or not locations or any(
                    not isinstance(location, dict) or not all(isinstance(location.get(k), str) and location[k].strip()
                                                             for k in ("section", "site")) for location in locations
                ):
                    bad.append(f"achievement {goal_id!r} has no complete location")
                needs = a.get("mechanics")
                if not isinstance(needs, list) or not needs or any(
                    not isinstance(m, str) or m not in known or m in p.get("removed", []) for m in needs
                ):
                    bad.append(f"achievement {goal_id!r} needs valid, allowed mechanics")
    if "actor_roster" in p:
        goals = p.get("achievement_plan")
        bad.extend(roster_problems(p["actor_roster"], goals if isinstance(goals, list) else [], known))
    for lv in p.get("levels", []):
        if "record" in lv or "level" not in lv:  # a stage-1 area names its converted level instead ("" = to hand-build)
            if lv.get("record") not in records:
                bad.append("level %r: record %r is not a prompts.json game key" % (lv.get("id"), lv.get("record")))
        if lv.get("level") and not os.path.exists(os.path.join(ROOT, lv["level"][len("res://"):]) if lv["level"].startswith("res://") else lv["level"]):
            bad.append("level %r: level file %r does not exist" % (lv.get("id"), lv["level"]))
        bad += ["level %r needs unknown mechanic %r" % (lv.get("id"), n) for n in lv.get("needs", []) if n not in known and n not in missing]
    if p.get("passed"):
        bad += ["passed but level %r match is %s (under 90)" % (lv.get("id"), lv.get("match")) for lv in p.get("levels", []) if (lv.get("match") or 0) < 90]
        if missing:
            bad.append("passed but missing is not empty: %s" % sorted(missing))
    words = [(a["word"], re.compile(r"(?<![a-z0-9])%s(?![a-z0-9])" % re.escape(a["word"].lower()))) for a in genres["aliases"]]
    shown = [lv.get("name", "") for lv in p.get("levels", [])] + list(_strings(p.get("features"))) + list(_strings(p.get("ui")))
    for s in shown:
        bad += ["game name %r on screen in %r (originality rule)" % (w, s) for w, rx in words if rx.search(s.lower())]
    return bad


def sweep():
    out = []
    for f in sorted(glob.glob(os.path.join(LIBRARY, "games", "*.json"))):
        try:
            stage = json.load(open(f, encoding="utf-8")).get("stage")
        except (OSError, ValueError):
            stage = None
        out.append((str(stage), "PASS" if not check(f) else "FAIL", os.path.basename(f)))
    return sorted(out)


if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else ""
    if cmd == "path" and len(sys.argv) == 3:
        print(path(sys.argv[2]))
    elif cmd == "resolve-title" and len(sys.argv) == 3:
        slug = resolve_title(sys.argv[2])
        if slug is None:
            matches = steam_index().get("titles", {}).get(steam_title_key(sys.argv[2]), ())
            if len(matches) > 1:
                raise SystemExit("Several Steam games share this name. Enter a Steam AppID, such as " +
                                 ", ".join("steam:" + appid for appid in matches[:4]) + ".")
            raise SystemExit("Unknown game title or alias: " + sys.argv[2])
        print(slug)
    elif cmd == "steam-details" and len(sys.argv) == 3:
        print(json.dumps(steam_details(sys.argv[2]), ensure_ascii=True, indent=2))
    elif cmd == "check" and len(sys.argv) == 3:
        problems = check(sys.argv[2])
        print("\n".join(problems) or "ok")
        sys.exit(1 if problems else 0)
    elif cmd == "sweep":
        print("\n".join("stage %s  %s  %s" % row for row in sweep()) or "no plans")
    elif cmd == "requirements" and len(sys.argv) == 3:
        print(json.dumps(title_requirements(sys.argv[2]), ensure_ascii=False, indent=2))
    elif cmd == "achievements" and len(sys.argv) == 3:
        try:
            print(json.dumps(title_achievements(sys.argv[2], LIBRARY), ensure_ascii=False, indent=2))
        except KeyError:
            raise SystemExit("Unknown title or map slug: " + sys.argv[2]) from None
    elif cmd == "roster" and len(sys.argv) == 3:
        try:
            print(json.dumps(title_roster(sys.argv[2], LIBRARY), ensure_ascii=False, indent=2))
        except KeyError:
            raise SystemExit("Unknown title or map slug: " + sys.argv[2]) from None
    else:
        raise SystemExit('usage: game_plan.py path "<prompt>" | resolve-title "<prompt>" | steam-details "<title or AppID>" | check <plan.json> | requirements <title_slug> | achievements <slug> | roster <slug> | sweep')
