"""Compare the source solution record and the two verified Ore traces for each solo map."""

from itertools import groupby
from campaign import CATALOG, ENGINE, ROOT, ROUTES, STUDY, checksum, read, sequences
from story import table

# Representative campaign beats for maps with pre-existing authored routes. Prefix-free
# names below are native relay events. Detailed per-stage sequences take precedence.
MAP_BEATS = {
    1:"scene_end:SP-04 crossing ballast plate_loaded exit_field_crossed",
    2:"relay_pedestal:cube_cell ballast relay_pedestal:button_cell plate_loaded relay_pedestal:exit_cell exit_field_crossed",
    6:"fling ballast fling plate_loaded", 7:"crossing ballast scene_end:SP-06",
    8:"scene_end:SP-07 ballast scene_end:SP-09", 9:"projector_upgraded second_channel_placed crossing exit_field_crossed",
    11:"ballast receiver ballast plate_loaded", 15:"crossing fling ballast launch_with_cube plate_loaded",
    16:"ballast receiver fling ballast plate_loaded", 17:"crossing ballast receiver exit_field_crossed",
    18:"launch ballast receiver exit_field_crossed", 20:"bridge ballast plate_loaded exit_field_crossed",
    24:"bridge launch_with_cube ballast plate_loaded", 27:"bridge cube_launched cube_intercepted ballast receiver",
    28:"launch receiver exit_field_crossed", 31:"ballast crossing", 32:"scene_end:SP-21 crossing",
    33:"ballast scene_end:SP-22", 34:"control receiver scene_end:SP-24", 35:"funnel_ridden scene_end:SP-25",
    36:"ballast crossing control scene_end:SP-29", 37:"scene_end:SP-30",
    38:"crossing trigger:operate_station_1 trigger:operate_station_2", 39:"fling control",
    40:"bounce ballast plate_loaded", 42:"control bounce ballast plate_loaded", 44:"speed fling bounce",
    45:"speed ballast fling", 46:"trigger:operate_station_1 trigger:operate_station_2 control crossing",
    47:"fling bounce control", 48:"ballast control ballast", 49:"funnel_ridden ballast ballast_delivered",
    52:"ballast control ballast_delivered", 53:"fling ballast ballast_delivered", 55:"receiver launch_with_cube",
    57:"ballast_delivered speed crossing", 58:"control ballast_delivered bounce",
    59:"trigger:trap-lowers-over-walkway launch:trap control crossing", 61:"receiver speed crossing",
    62:"scene_end:SP-47 ballast receiver ballast receiver ballast receiver ballast control scene_end:SP-55",
}


def contains_sequence(observed, required):
    events = iter(observed)
    return all(any(event == target for event in events) for target in required)


def main():
    folder = ROOT / "work/portal2-playthrough"
    out = folder / "flow-review"
    sources = [r for r in table(STUDY/"mechanics/map-mechanics.csv") if r["route"] == "Solo"]
    ordered = sequences()["solo"]
    traces = []
    for run in (folder/"solo", ROOT/"work/portal2-autoplay/solo"):
        receipt = read(run/"verified.json")
        if not (receipt["passed"] and receipt["production"] and receipt["returned_to_title"] and
                receipt["worker_sha256"] == checksum(ENGINE.with_name("ore_game.exe")) and
                receipt["catalog_sha256"] == checksum(CATALOG)):
            raise ValueError(f"Stale or incomplete verification in {run}")
        rows = read(run/"route.json")
        if [r["id"] for r in rows] != ordered or not all(r["passed"] for r in rows):
            raise ValueError(f"Missing solo map in {run}")
        traces.append({r["id"]:r for r in rows})
    shortcut_receipt = read(out/"shortcut-checks"/"summary.json")
    if (not shortcut_receipt["production"] or shortcut_receipt["worker_sha256"] != receipt["worker_sha256"]
            or shortcut_receipt["catalog_sha256"] != receipt["catalog_sha256"]):
        raise ValueError("Shortcut tests do not match the live title")
    probes = read(out/"shortcut-checks"/"route.json")
    lines = ["# Solo chamber solutions and evidence","",
             "The source column gives the documented action for each map. The next columns show physical wins on the live player-input and autonomous routes, the authored sequence of contacts or actions observed in both, and direct no-interaction bypass attempts. Additional actions and source-specific differences can be inspected in each linked receipt. A dash in the ordered column means there was no separate ordered-event assertion for that map.","",
             "[Entrance comparison](ENTRANCE_REVIEW.md) · [Source solutions](../../../library/refs/portal_2_clean/mechanics/map-mechanics.csv) · [Player-input events](../solo/route.json) · [Autoplayer events](../../portal2-autoplay/solo/route.json) · [Direct approaches](shortcut-checks/summary.json) · [Launch measurements](plate-landings/summary.json)","",
             "| # | Chamber and source action | Inputs | Autoplayer | Ordered actions or contacts in both runs | Direct approaches stopped |",
             "| ---: | --- | ---: | ---: | --- | ---: |"]
    groups = [(k,list(v)) for k,v in groupby(ordered, lambda i:i.split("__")[0])]
    if len(groups) != len(sources): raise ValueError("Source and Ore map counts differ")
    for src, (map_id, stages) in zip(sources, groups):
        if src["map_id"] != map_id: raise ValueError(map_id)
        stages=list(stages)
        checks=[]
        for stage in stages:
            sequence=read(ROUTES/(stage+".json")).get("ordered_events",[])
            if not all(contains_sequence(trace[stage]["events"],sequence) for trace in traces):
                raise ValueError(f"Ordered proof missing: {stage}")
            if sequence: checks.append(" → ".join(name.replace("_"," ") for _,name in sequence))
        if int(src["order"]) in MAP_BEATS:
            seq = [word.split(":",1) if ":" in word else ["relay",word]
                   for word in MAP_BEATS[int(src["order"])].split()]
            for trace in traces:
                combined = [e for stage in stages for e in trace[stage]["events"]]
                if not contains_sequence(combined,seq):
                    raise ValueError(f"{map_id}: missing cross-chamber sequence {seq}")
            checks.insert(0," → ".join(name.replace("_"," ") for _,name in seq))
        attempts = [p for p in probes if p["id"] in stages]
        blocked = f"{sum(not p['cleared'] for p in attempts)}/{len(attempts)}" if attempts else "—"
        score = f"{len(stages)}/{len(stages)}"
        lines.append(f"| {src['order']} | **{src['map']}**. {src['player_action']} | {score} | {score} | {'<br>'.join(checks) or '—'} | {blocked} |")
    (out/"SOLO_FLOW.md").write_text("\n".join(lines)+"\n",encoding="utf-8")


if __name__ == "__main__":
    main()
