"""Write the per-map delivery score from continuous production playthrough reports."""

from itertools import groupby
from pathlib import Path

from campaign import CATALOG, ENGINE, LABELS, ROOT, STUDY, checksum, level_path, read, sequences
from story import table


def score():
    evidence = ROOT / "work/portal2-playthrough"
    maps = {m["map_id"]:m["name"] for m in table(STUDY / "inventory/map-loads.csv")}
    maps.update({m["map_id"]:m["chamber"] for m in table(STUDY / "mechanics/motion-chambers.csv")})
    expected = sequences()
    worker_hash = checksum(ENGINE.with_name("ore_game.exe"))
    catalog_hash = checksum(CATALOG)
    lines = ["# Ore campaign playthrough scores", "",
             "Each route starts from the normal title menu in the production catalogue. One run replays player inputs and a second gives control to the stream autoplayer. "
             "The stage score counts real exits and the required gameplay events observed in that run. "
             "It measures functional traversal. [Solo source actions and ordered input evidence](flow-review/SOLO_FLOW.md) and the [entrance comparison](visual-review/SOLO_MAP_AUDIT.md) give the separate puzzle and visual results.", ""]
    all_cues = set()
    expected_cues = {r["id"] for r in table(Path(__file__).with_name("dialogue.tsv"), "\t")}
    for branch,label in LABELS.items():
        folder = evidence / branch
        report = read(folder / "route.json")
        walkthrough = read(folder / "walkthrough.json")
        verified = read(folder / "verified.json")
        bot_folder = ROOT / "work/portal2-autoplay" / branch
        bot = read(bot_folder / "verified.json")
        autonomous = read(bot_folder / "route.json")
        if not (bot.get("production") and bot.get("passed") and bot.get("simulation") == "relay_autoplay"
                and bot.get("returned_to_title") and autonomous[-1].get("returned_to_title")):
            raise ValueError(f"Missing successful production autoplayer verification for {label}")
        hashes = {stage:checksum(level_path(branch,stage)) for stage in expected[branch]}
        for result, path in ((bot,bot_folder),(verified,folder)):
            if (result["worker_sha256"] != worker_hash or result["catalog_sha256"] != catalog_hash
                    or result["levels_sha256"] != hashes or result["inputs_sha256"] != checksum(path/"walkthrough.json")):
                raise ValueError(f"Verification does not match the live build and inputs for {label}")
        if not (verified.get("production") and verified.get("passed") and
                verified.get("simulation") == "relay_route" and verified.get("returned_to_title")):
            raise ValueError(f"Missing successful production player-input verification for {label}")
        if any([r["id"] for r in trace] != expected[branch] for trace in (report,autonomous)):
            raise ValueError(f"Incomplete or out-of-order run for {label}")
        bot_by_stage = {r["id"]:r for r in autonomous}
        if walkthrough.get("title_choice") != label or walkthrough.get("menu_prompt") != "portal 2":
            raise ValueError(f"Missing normal menu start for {label}")
        if not report[-1].get("returned_to_title") or not (folder / "return-menu.png").is_file():
            raise ValueError(f"Missing title return after the ending for {label}")
        lines.extend([f"## {label.title()}", "",
                      f"[Menu]({branch}/menu.png) · [Ending]({branch}/ending.png) · [Return to title]({branch}/return-menu.png) · [Input trace]({branch}/route.json)", "",
                      "| Order | Source map load | Player inputs | Autoplayer | Story cues completed |",
                      "| ---: | --- | ---: | ---: | --- |"])
        for order,(source,group) in enumerate(groupby(report, key=lambda r:r["id"].split("__")[0]),1):
            rows = list(group)
            passed = sum(r["passed"] and not r["missing"] and r["state"] == "win" for r in rows)
            bots = [bot_by_stage[r["id"]] for r in rows]
            auto_passed = sum(b["passed"] and not b["missing"] and b["state"] == "win" and
                              b["step"] == 0 and b["human_seconds"] == 0 and b["bot_seconds"] > 0 for b in bots)
            if passed != len(rows) or auto_passed != len(rows):
                raise ValueError(f"Failed stage in {label}, {source}")
            cues = [name for r in rows for kind,name in r["events"] if kind == "scene_end" and name in expected_cues]
            all_cues.update(cues)
            bot_cues = [name for b in bots for kind,name in b["events"] if kind == "scene_end" and name in expected_cues]
            if cues != bot_cues:
                raise ValueError(f"Autoplayer and player-input story completions differ in {source}")
            lines.append(f"| {order} | {maps[source]} (`{source}`) | {passed}/{len(rows)} | {auto_passed}/{len(rows)} | {', '.join(cues) or '—'} |")
        lines.append("")
    if expected_cues != all_cues:
        raise ValueError(f"Scene mismatch: {sorted(expected_cues.symmetric_difference(all_cues))}")
    lines.append(f"All {len(all_cues)} authored speech cues reached their scene-end events.")
    (evidence / "SCORES.md").write_text("\n".join(lines)+"\n", encoding="utf-8")


if __name__ == "__main__":
    score()
