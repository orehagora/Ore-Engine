"""Completion targets shared by the planning and map-generation tools."""

import argparse
import json
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
LIBRARY = ROOT / "library"
CATALOGUE = "title_playtimes.json"


def load(library=LIBRARY):
    source = Path(library) / CATALOGUE
    if not source.is_file():
        source = LIBRARY / CATALOGUE
    return json.loads(source.read_text(encoding="utf-8"))


def span(bounds):
    lo, hi = bounds
    return f"{lo:g}" if lo == hi else f"{lo:g}–{hi:g}"


def duration(minutes):
    hours, rest = divmod(minutes, 60)
    if not hours:
        return f"{rest} min"
    return f"{hours} h {rest} min" if rest else f"{hours} h"


def section_target(plan, section_id=None):
    """Text safe to send to the original-art generator, without reference names."""
    section_id = section_id or plan.get("first_map_section", "1")
    section = next((row for row in plan["sections"] if row["id"] == section_id), None)
    if section is None or "play_minutes" not in section:
        raise ValueError(f"Missing playable section {section_id} for {plan['title']}")
    timing = f"Target {section['play_minutes']:g} minutes of active play for one pass through this section."
    sessions = plan.get("sessions_minutes", {})
    if sessions:
        timing += " Mode timing targets in minutes: " + ", ".join(
            f"{mode} {span(bounds)}" for mode, bounds in sessions.items()
        ) + "."
    return timing + (
        " Use this timing to budget traversal, objectives and interactions. "
        "Keep the timing instructions off the artwork."
    )


def has_plan(key):
    return (LIBRARY / "build_plans" / "games" / f"{key}.md").is_file()


def plan_link(text, key):
    return f"[{text}](../build_plans/games/{key}.md)" if has_plan(key) else text


def title_markdown(key, plan):
    lines = [
        f'<a id="{key}"></a>',
        f"## {plan['title']}", "",
        f"- **All achievements** · {duration(plan['total_minutes'])} · {plan['basis']}.",
    ]
    if source := plan.get("source"):
        ref = plan["reference_hours"]
        reference = span(ref) if isinstance(ref, list) else f"{ref:g}"
        edition = f" for {plan['source_edition']}" if "source_edition" in plan else ""
        sample = f" ({plan['submissions']} submissions)" if plan.get("submissions") else ""
        lines.append(f"- Original reference{edition} · {reference} h{sample}. [Timing reference]({source})")
    if plan["scope"] == "ore_checklist":
        lines.append("- Scope ends at the last planned Ore achievement.")
    for mode, bounds in plan.get("sessions_minutes", {}).items():
        lines.append(f"- **{mode.capitalize()}** · {span(bounds)} min.")
    if notes := plan.get("mode_notes"):
        lines.append(f"- {notes}")
    if source := plan.get("session_source"):
        lines.append(f"- [Mode timing reference]({source})")
    lines += [
        f"- Section order uses the {plan['sections_basis']}." + (f" {plan_link('Build plan', key)}" if has_plan(key) else ""),
        "", "| Section | Minutes per pass | Minutes in 100% route |",
        "| --- | ---: | ---: |",
    ]
    for row in plan["sections"]:
        text = row["section"].replace("|", r"\|")
        if count := row.get("unit_count"):
            text += f" ({count} units)"
        play = f"{row['play_minutes']:g}" if "play_minutes" in row else "Varies"
        lines.append(f"| {text} | {play} | {row['budget_minutes']} |")
    return "\n".join(lines)


def map_timing(row, parent):
    return (
        f"Target {span(row['match_minutes'])} min for a standard match and "
        f"{span(row['short_match_minutes'])} min for the short format. "
        f"This map contributes to the {duration(parent['total_minutes'])} Ore achievement route."
    )


def check(data):
    registry = json.loads((LIBRARY / "titles.json").read_text(encoding="utf-8"))["titles"]
    titles, maps = data["titles"], data["maps"]
    missing = sorted(set(registry) - set(titles))
    extra = sorted(set(titles) - set(registry))
    unguided = sorted(key for key in maps if not has_plan(key))
    if data.get("schema") != 1 or missing or extra or unguided:
        raise ValueError(f"Play-time catalogue coverage: no timing for {missing}, not in registry {extra}, maps without a guide {unguided}")
    for key, plan in titles.items():
        sections = plan["sections"]
        playable = sections[:-1]
        if not playable or [row["id"] for row in playable] != [str(n) for n in range(1, len(sections))]:
            raise ValueError(f"{key}: missing or unordered playable sections")
        section_target(plan)
        if sections[-1]["id"] != "achievements" or plan["checklist_kinds"] != registry[key]["achievements"]:
            raise ValueError(f"{key}: achievement scope differs from the title registry")
        if sum(row["budget_minutes"] for row in sections) != plan["total_minutes"]:
            raise ValueError(f"{key}: section budgets do not sum to the total")
        if any(not row["section"] or row["budget_minutes"] <= 0 for row in sections):
            raise ValueError(f"{key}: invalid section budget")
        if any(row["play_minutes"] <= 0 or row.get("unit_count", 1) <= 0 for row in playable):
            raise ValueError(f"{key}: invalid per-pass or per-unit target")
        if any(not 0 < lo <= hi for lo, hi in plan.get("sessions_minutes", {}).values()):
            raise ValueError(f"{key}: invalid match or run target")
    for key, row in maps.items():
        modes = titles[row["parent"]]["sessions_minutes"]
        if row["match_minutes"] != modes["match"] or row["short_match_minutes"] != modes["short match"]:
            raise ValueError(f"{key}: map timing differs from the parent mode")


def markdown(data):
    lines = [
        "# Play-time targets by title", "",
        "Minutes per pass are design targets for an active human player. For grouped units the target applies "
        "to one unit. The 100% route column is the incremental time credited to each section, including expected "
        "retries and revisits. Read the [timing workflow](PLAYTIME_WORKFLOW.md) for scope and generation rules.",
        "", "## Standalone tactical maps", "",
        "| Map | Standard match | Short match |",
        "| --- | ---: | ---: |",
    ]
    for key, row in data["maps"].items():
        lines.append(
            f"| {plan_link(row['title'], key)} | {span(row['match_minutes'])} min | "
            f"{span(row['short_match_minutes'])} min |"
        )
    lines += ["", "Maps share the [VALORANT achievement route](#valorant).", ""]
    lines.extend(title_markdown(key, plan) + "\n" for key, plan in data["titles"].items())
    return "\n".join(lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("title_or_action", help="Title slug, map slug, check, or render")
    args = parser.parse_args()
    data = load()
    key = args.title_or_action
    if key in ("check", "render"):
        target = LIBRARY / "titles" / "PLAYTIME_TARGETS.md"
        report = markdown(data)
        if key == "render":
            target.write_text(report, encoding="utf-8")
        check(data)
        if key == "check" and target.read_text(encoding="utf-8") != report:
            parser.error("PLAYTIME_TARGETS.md is stale. Run title_playtime.py render.")
        print(f"Verified {len(data['titles'])} titles and {len(data['maps'])} standalone maps.")
    elif key in data["titles"]:
        print(title_markdown(key, data["titles"][key]))
    elif key in data["maps"]:
        row = data["maps"][key]
        print(map_timing(row, data["titles"][row["parent"]]))
    else:
        parser.error(f"unknown title or map {key}")


if __name__ == "__main__":
    main()
