"""Attach the voiced story to the authored campaign and its normal win conditions."""

import csv
from collections import defaultdict
from functools import lru_cache
import json
from pathlib import Path
import wave

from finale import shot, stage
from chassis import place
import campaigns


HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
STUDY = ROOT / "library/refs/portal_2_clean"
AUDIO = ROOT / "assets/sounds/portal2_dialogue"
RELOCATED = {
    "SP-20": "sp_a2_bts2", "MP-06": "mp_coop_teambts", "MP-08": "mp_coop_fan",
    "MP-10": "mp_coop_tbeam_redirect", "MP-12": "mp_coop_tbeam_end",
    "AT-01": "mp_coop_separation_1", "AT-16": "mp_coop_paint_crazy_box",
}
OPENING_MAP = "sp_a1_intro1"
OPENING_CUES = {"SP-03a", "SP-03b"}
# Pauses for a change of speaker and a reaction to the door crossing.
REACTION_GAPS = {"SP-02": 1.0, "SP-03": .65, "SP-03a": .9, "SP-03b": .85}
DEFAULT_REACTION_GAP = .75
STAGE_OVERRIDES = {"SP-05": "sp_a1_intro3", "SP-10": "sp_a2_intro", "SP-31": "sp_a3_01",
                   "SP-48": "sp_a4_finale4__space", "SP-49": "sp_a4_finale4__selector",
                   "MP-06": "mp_coop_teambts__02_disc", "MP-08": "mp_coop_fan__03_disc",
                   "MP-12": "mp_coop_tbeam_end__03_disc"}

# Acknowledgments use the completed mechanic, even if the next scene is waiting
# in the queue. Gameplay instructions can instead use an authored encounter.
CUE_CONDITIONS = {
    "SP-05": {"flag": "projector_acquired"},
    "SP-06": {"timer": .1},
    "SP-08": {"timer": .1},
    "SP-10": {"flag": "projector_upgraded"},
    "SP-12": {"flag": "landed_raised-receiving-deck"},
    "SP-15": {"flag": "exit_field_crossed"},
    "SP-19": {"flag": "first_outage"},
    "SP-22": {"timer": .1},
    "SP-24": {"flag": "relay_receiver"},
    "SP-27": {"timer": .1},
    "SP-28": {"event": "relay", "what": "control"},
    "SP-29": {"event": "relay", "what": "control"},
    "SP-31": {"event": "relay", "what": "crossing"},
    "SP-35": {"timer": .1},
    "SP-36": {"enter": [1.65, 1.52, -4.55], "size": [2, .7, 2]},
    "SP-44": {"flag": "relay_receiver"},
    "SP-48": {"timer": .1},
    "SP-49": {"event": "relay", "what": "control"},
    "SP-50": {"flag": "second_channel_placed"},
    "MP-02": {"flag": "first_signal"},
    "MP-03": {"timer": .1},
    "MP-03a": {"flag": "partner_load_delivered"},
    "MP-05": {"timer": .1},
    "MP-13": {"timer": .1},
    "AT-04": {"flag": "in_sync"},
    "AT-09": {"timer": .1},
    "AT-12": {"timer": .1},
}


def table(path, delimiter=","):
    with path.open(encoding="utf-8-sig", newline="") as stream:
        return list(csv.DictReader(stream, delimiter=delimiter))


MISSING_VOICE = set()


def own_story():
    groups = defaultdict(list)
    for row in table(campaigns.C["dialogue"], "	"):
        for stage_id in row["stage"].split(","):
            groups[stage_id.strip()].append(row)
    return groups


@lru_cache(maxsize=1)
def story_data():
    maps = table(STUDY / "inventory/map-loads.csv")
    chronology = {row["id"]: row for row in table(STUDY / "scenes/chronology.csv")}
    groups = defaultdict(list)
    for row in table(HERE / "dialogue.tsv", "\t"):
        cue = row["id"]
        if cue in OPENING_CUES:
            groups[OPENING_MAP].append(row)
            continue
        guide_ids = chronology[cue]["guide_sections"].split(",")
        map_id = RELOCATED.get(cue) or next(m["map_id"] for m in maps if m["guide_url"].split("#")[-1] in guide_ids)
        groups[map_id].append(row)
    return groups


def voice_id(cue):
    return campaigns.C["voice_prefix"] + cue.lower()


def duration(cue, audio_dir=None):
    if "voice_seconds" in campaigns.C:
        path = campaigns.C["audio"] / (voice_id(cue) + ".wav")
        if not path.is_file():
            MISSING_VOICE.add(cue)
            return campaigns.C["voice_seconds"]
    else:
        path = (audio_dir or AUDIO) / (cue.lower() + ".wav")
    try:
        with wave.open(str(path), "rb") as wav:
            seconds = wav.getnframes() / wav.getframerate()
    except (FileNotFoundError, EOFError, wave.Error) as error:
        raise ValueError(f"{cue} needs a readable dialogue WAV at {path}") from error
    if seconds <= 0:
        raise ValueError(f"{cue} contains no audio frames: {path}")
    return seconds


def voice_wait(cue, seconds):
    return seconds + REACTION_GAPS.get(cue, DEFAULT_REACTION_GAP)


def voice_steps(row):
    cue = row["id"]
    seconds = duration(cue)
    return [{"sound": voice_id(cue)}, {"say": row["speaker"] + ": " + row["line"], "for": seconds, "subtitle": True},
            {"wait": voice_wait(cue, seconds)}, {"set": cue + "-heard"}]


def assigned(map_id, first_stage, last_stage, stage_id=None):
    if campaigns.C["stage_file"]:
        return own_story().get(stage_id or map_id, [])
    if map_id == OPENING_MAP:
        return []  # The bedroom builder owns the opening exchange.
    result = []
    for row in story_data().get(map_id, []):
        if stage_id and row["id"] in STAGE_OVERRIDES:
            use = stage_id == STAGE_OVERRIDES[row["id"]]
        else:
            use = first_stage if row["position"] == "entry" else last_stage
        if use:
            result.append(row)
    return result


def apply_story(map_id, level, first_stage=True, last_stage=True, stage_id=None):
    rows = assigned(map_id, first_stage, last_stage, stage_id)
    if not rows:
        return {}
    rules = list(level.get("triggers", []))
    scenes = dict(level.get("scenes", {}))
    staged_items = level["items"]
    core = None
    if map_id in {"sp_a1_wakeup","sp_a2_core","sp_a4_finale4"}:
        staged_items, core = place(map_id,level,staged_items)
    required = []
    for row in rows:
        cue = row["id"]
        if row["position"] == "aside":
            rules.append({"id": "cue-" + cue, "when": [json.loads(row["when"])], "do": [{"scene": cue}], "bot": False})
            scenes[cue] = {"lock": False, "skip": False, "steps": voice_steps(row)}
            continue
        conditions = [{"flag": required[-1]}] if required else []
        when = json.loads(row["when"]) if row.get("when") else CUE_CONDITIONS.get(cue)
        at_exit = row["position"] == "exit" and cue != "MP-05"
        if at_exit:
            relay = level["relay"]
            # Record actual exit arrival once, even if a preceding clip is still playing.
            reach = level.get("goal_reach", .9)
            horizontal = {"enter": level["goal"], "r": reach}
            floor = {"enter": level["goal"], "size": [2*reach, 2*reach, 2*reach]}
            exit_flags = [*relay.get("required_flags", []), *relay.get("door_flags", [])]
            if relay.get("require_exit_field"):
                exit_flags.append("exit_field_crossed")
            rules.append({"id": cue + "-exit-arrival",
                          "when": [horizontal, floor, *({"flag": flag} for flag in dict.fromkeys(exit_flags))],
                          "do": [{"set": cue + "-arrived"}], "bot": False})
            conditions.append({"flag": cue + "-arrived"})
        if when is None and not at_exit:
            if row["position"] != "entry":
                raise ValueError(f"{cue} needs an authored encounter condition")
            when = {"timer": .1}
        if when:
            if "event" in when:
                ready = cue + "-ready"
                rules.append({"id": cue + "-completed", "when": when,
                              "do": [{"set": ready}], "bot": False})
                when = {"flag": ready}
            conditions.append(when)
        camera = shot(cue)
        if core and cue in {"SP-09","SP-26","SP-47"}:
            x,y,z = core
            camera = [{"camera":{"from":[x-1.3,y-.55,z+3.75],"to":[x-.55,y-.15,z+3.15],
                                 "look":[x-.63,y+.20,z+.59],"over":2.4}}]
        voice = voice_steps(row)
        if cue == "SP-52":
            voice[-1:-1] = [{"sound": "p2_gallery"}, {"wait": duration("gallery")}]
        scenes[cue] = {"lock": bool(camera), "skip": False, "steps": [*camera, *voice]}
        rules.append({"id": "cue-" + cue, "when": conditions, "do": [{"scene": cue}], "bot": False})
        required.append(cue + "-heard")
    relay = dict(level["relay"])
    if required:
        relay["required_flags"] = [*relay.get("required_flags", []), required[-1]]
    overlay = {"triggers": rules, "scenes": scenes, "dialogue_captions": True, "relay": relay}
    if core:
        overlay["items"] = staged_items
    if map_id == "sp_a4_finale4" and last_stage:
        overlay["items"] = stage(dict(level,items=staged_items))
        overlay.update(win_text="SURFACE ACCESS\n\nThe lift opens into daylight. Your cube lands beside you.\n\nEND",
                       win_hold=8, win_camera={"from":[139.7,1.55,3.4],"look":[140.2,1.1,-3]})
    return overlay


def story_actions(map_id, actions, first_stage=True, last_stage=True, stage_id=None):
    rows = assigned(map_id, first_stage, last_stage, stage_id)
    if rows:
        intro_wait = [{"wait": voice_wait(row["id"], duration(row["id"])) + .25}
                      for row in rows if row["id"] in ("SP-26","SP-47")]
        return [*intro_wait, *actions, {"await_win": 120}]
    return list(actions)


def register_sounds(destination=None):
    path = ROOT / "assets/sounds/sounds.json"
    catalog = json.loads(path.read_text(encoding="utf-8-sig"))
    for row in table(HERE / "dialogue.tsv", "\t"):
        cue = row["id"]
        file = "res://assets/sounds/portal2_dialogue/" + cue.lower() + ".wav"
        catalog[voice_id(cue)] = {"files": [file], "seconds": [duration(cue)], "loop": False}
    catalog["p2_gallery"] = {"files":["res://assets/sounds/portal2_dialogue/gallery.wav"],
                             "seconds":[duration("gallery")], "loop":False}
    destination = destination or path
    destination.parent.mkdir(parents=True, exist_ok=True)
    output = destination.with_suffix(".portal2.tmp")
    output.write_text(json.dumps(catalog, indent=1, ensure_ascii=False) + "\n", encoding="utf-8")
    output.replace(destination)


if __name__ == "__main__":
    import argparse

    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, help="Write an isolated sound catalog")
    register_sounds(parser.parse_args().output)
