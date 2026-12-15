"""Compile approved screen packets into a staged Ore floodworks record."""
import argparse
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PLAN = ROOT / "library/build_plans/games/hollow_knight_production_plan.json"
NAMES = ("Receiving Deck", "Carriage Spine", "Sorting Drums", "Tension Terrace",
         "Wind Index", "Blue Ledger", "Upper Baffle", "Thermal Gallery",
         "Dry Orchard", "Glass Lift", "Lower Siphon", "Bell Basin", "Service Loom",
         "Split Reservoir", "Pivot Crown", "Dropwork Court", "Field of Flags")
OPTIONAL_FROM = {
    "04O01": "04A02", "04O02": "04C03", "05O01": "05C03", "07O01": "07B04",
    "08O01": "08C04", "10O01": "10B06", "11O01": "11C02", "12O01": "12B05",
    "12O02": "12A04", "13O01": "13B06", "15O01": "15B05",
}
FEATURES = ("movement", "repair", "melee", "enemies", "bosses", "checkpoints",
            "line", "clamp", "sail", "boots", "fork", "carriage", "route",
            "release", "map", "journal", "speech", "achievements", "settings", "audio")
DEPENDENCIES = {
    "repair": ("movement",), "melee": ("movement",), "enemies": ("movement",), "bosses": ("enemies",),
    "checkpoints": ("movement",), "line": ("movement", "repair"), "clamp": ("movement", "repair"),
    "sail": ("movement", "repair"), "boots": ("movement", "repair"), "fork": ("movement", "repair"),
    "carriage": ("checkpoints", "map", "repair"), "route": ("checkpoints", "repair"),
    "release": ("route",), "map": ("movement",), "speech": ("audio",),
}
# Each witness is ordered and tied to a named control or placement in the plan.
EARLY = {
    "01A01": ("E Dispatch stand", "F Sacrificial vane", "E Feed lamp"),
    "01A02": ("F Loose panel catch", "E Inspection hatch"),
    "01B01": ("F Rail vane", "E Rail isolator"),
    "01B02": ("E Upstream cup", "E Downstream cup", "E Center notch"),
    "01C01": ("E Low bleed", "E High valve", "E Needle marks"),
    "01C02": ("E Select cup", "E Left channel", "E Right channel", "T Pressure test"),
    "02A01": ("E Near brake face", "E Far brake face"),
    "02A02": ("E Motor feed", "T Exposed near pulley"),
    "02A03": ("E Stop-arm guide", "E Cabin alignment marks"),
    "02B01": ("E Shunt unlock", "T Brake parking lever"),
    "02B02": ("B Rail breaker", "E Stranded anchor"),
    "02B03": ("E Test stroke at bolt A", "T Slack line", "E Latch at bolt B"),
    "02C01": ("T Board cabin", "E Protected stop", "E Dry mark"),
    "02C02": ("E Near loading switch", "E Far loading switch"),
    "02C03": ("E First docking lamp", "E Second docking lamp", "E Deliver dispatch to Vale"),
    "03A01": ("T Read unloaded cycle", "E Drum stop pin"),
    "03A02": ("B Beetle rail breaker", "T Clean-tray diverter"),
    "03A03": ("T Jammed collar", "T Moving tray", "E Tool ledge"),
    "03A04": ("E Low pulley stop", "E Upper pointer", "E Release stop pin"),
    "03B01": ("T Behind working face", "E Reverse drum"),
    "03B02": ("E Shunt crank", "T Dry route pin"),
    "03B03": ("E First clean route", "E Second clean route", "T Tray bridge"),
    "03B04": ("B Marked-tile cutoff", "E High keeper"),
    "03C01": ("E Near feeder", "E Far feeder"),
    "03C02": ("B Drum Tender disengage breaker",),
    "03C03": ("T Initial lane", "B Reverse sweep breaker"),
    "03C04": ("E Spring-line compartment", "X Demonstrator Rail", "E High outbound latch"),
}
SPECIAL = {
    "04A01": ("X Apron Rail", "E Seat apron hook"),
    "04A02": ("E Lift signal ribbon", "X Splice Rail", "E Mark lower return"),
    "04A03": ("X Junction Rail", "E Fit isolator", "E Fit counterhook"),
    "04A04": ("X Shade Rail", "E Align tension hand"),
    "04B01": ("X Blue Anchor Rail", "E Pull rail eye"),
    "04B02": ("X Baffle Rail", "E Fit axle vane"),
    "04B03": ("X Weft Rail", "E Direct capstan"),
    "04B04": ("E Lower tension readout", "E Upper tension readout"),
    "04C01": ("X Needle Rail", "E Leeward safety catch"),
    "04C02": ("X Ridge Rail", "E Set bypass switch"),
    "04C03": ("X Bellmouth Rail", "E Reset wind baffle"),
    "04C04": ("E Lace lower bridge end", "E Lace upper bridge end"),
    "04O01": ("X Stitch Rail", "E Take Splice integrity tag"),
    "04O02": ("X Hook Rail", "E Take Hook integrity tag"),
    "05A01": ("F Strike index reset", "E Inspect loaded fan belt"),
    "05A02": ("B Fan drive breaker", "E Seat belt on low track"),
    "05A03": ("E Center counterweight", "E Near limit dog", "E Far limit dog", "T Empty test stroke"),
    "05A04": ("X Tail Rail", "B Disengage warden", "E Pull limit latch"),
    "05A05": ("E Short load mark", "E Tall load mark"),
    "05B01": ("E Reposition red weight", "E Brace weight from upper bay"),
    "05B02": ("B Wind Meter breaker", "E Inspect exposed gear"),
    "05B03": ("E Lower load pad", "T Settle upper load pad"),
    "05B04": ("X Batten Rail", "E Start return elevator"),
    "05B05": ("B Wind Meter breaker", "T High seating", "T Low seating", "E Catch pull pin"),
    "05C01": ("E Acquire grip clamp", "C Marked rail", "E Open arrival latch"),
    "05C02": ("C Far alignment rail", "E Mount alignment arm"),
    "05C03": ("X Outer Brace Rail", "C Inside intake rail", "E Move intake damper"),
    "05C04": ("E Near fan reverser", "E Middle fan reverser", "E High fan reverser", "E Set branch feed"),
    "05C05": ("E Survey reference strip", "E Thermal strip lamp", "E Dry nozzle", "E Approve branch feeds"),
    "05O01": ("C High Index rail", "E 02 signal paddle", "E 05 signal paddle"),
    "06A01": ("E Read idle drain mark", "E Note upstream rim"),
    "06A02": ("E Open sample hatch", "T Take filled sample"),
    "06A03": ("E Check lower notch", "E Seat reference arm"),
    "06A04": ("B Beetle rail breaker", "E Authenticate dry reference"),
    "06B01": ("F Raise survey plate", "E Record upper bearing"),
    "06B02": ("E Raise low gate plate", "E Raise high gate plate", "T Compare needle positions"),
    "06B03": ("C Sampling hose rail", "E Record both fillings"),
    "06B04": ("E Seat upstream input", "E Seat entry input", "E Read upper sample"),
    "06C01": ("E Install upstream sample", "E Install entry sample", "E Select relief scale"),
    "06C02": ("T Secure sluice crank", "E Sight both elevations"),
    "06C03": ("E Compare first water pin", "E Compare second water pin", "E Compare third water pin", "E Install relief sheet"),
    "06C04": ("E Show upper reading to Neri", "E Save survey map"),
    "07A01": ("C Far clamp rail", "E Adjust inspection flap"),
    "07A02": ("B Isolate diving rail", "E Clear axle chain"),
    "07A03": ("E Take test float", "E Stow float at lift chain"),
    "07A04": ("X Banner Rail", "C Outside rail", "E Push shoulder pin"),
    "07B01": ("C Float lift berth", "E Position float"),
    "07B02": ("E Clear off-lane stop", "C Rail pocket", "T Latch float test"),
    "07B03": ("X Brake Rail", "B Reverse warden swing", "E Exercise slip pin"),
    "07B04": ("E Vent-line wheel", "E Check center groove"),
    "07B05": ("E Secure raised arm", "E Install shield wedge", "T Exercise float"),
    "07C01": ("E Fit near brace", "E Fit far brace"),
    "07C02": ("T Isolate pressure spur", "E Divert to bypass notch"),
    "07C03": ("B Isolate fan stripe", "F Turn dry pressure crank"),
    "07C04": ("E Secure intake float", "E Raise bypass", "E Verify bypass lamp"),
    "07C05": ("E Pick up extension coil",),
    "07C06": ("X Blue Extension Rail", "E Local return latch"),
    "07O01": ("C Spill Rib", "E Take Spill integrity tag"),
    "08A01": ("E Inspect closed shutter edge", "E Inspect open shutter edge"),
    "08A02": ("E Cycle dry shutter panel", "T Inspect far active lamp"),
    "08A03": ("B Isolate exchanger fan", "E Lift intake keeper"),
    "08A04": ("X Copper Rail", "T Seat intake hook"),
    "08A05": ("E Isolate heat channel", "E Remove hinge blank", "F Open glass door"),
    "08B01": ("E Set mechanical carryover", "T Record stop tray"),
    "08B02": ("B Isolate beetle rail", "E Separate crossed couplers", "E Seat cooling loop"),
    "08B03": ("X Louver Rail", "E Set upper vane", "E Set middle vane", "E Set lower vane"),
    "08B04": ("T Traverse first shutter", "T Traverse second shutter", "E Set shield angle", "T Read outlet dial"),
    "08B05": ("E Shield near regulator face", "E Shield far regulator face", "T Confirm smooth outlet"),
    "08C01": ("E Speak to Hollis", "E Foil sail cabinet"),
    "08C02": ("S Inspection Ramp", "E Reset sail marker"),
    "08C03": ("S Vent Apron", "E Record lower apron return"),
    "08C04": ("S Turnout Shelf", "E Braid air route"),
    "08C05": ("E Near cooling lever", "E Far cooling lever", "T Test Glass Lift seal"),
    "08O01": ("S Loop Shelf", "E Take Copper integrity tag"),
    "09C02": ("E Orchard stop lamp", "E Boarding authorization", "E Return test"),
    "09A04": ("E Speak to Daro", "E Record wet trial card", "E Record dry trial card"),
    "09A05": ("E Check wet-flow card", "E Check dry-flow card", "E Open either service bay"),
    "09B01": ("X Irrigation Socket", "E Check dry return"),
    "09B03": ("D Set upper root valve", "D Set upstream root valve", "D Set downstream root valve"),
    "09C06": ("E Verify Orchard return", "E Open Siphon card gate"),
    "10A02": ("S Lower Hoist", "E Dry stair marker"),
    "10A06": ("S Preview updraft release", "E Read Pane Rail"),
    "10B01": ("S Pane Rail", "E Docking collar"),
    "10B02": ("S Inner lift ribbon", "T Wait for low arm clearance"),
    "10B06": ("E First spring cup", "E Second spring cup", "E Take spring serial"),
    "10C05": ("E Insert spring serial", "T  First lift call", "T Second lift call", "E Cradle release plate"),
    "10C06": ("R Inspect lit lift lock", "E Stamp lower-Basin card"),
    "11B04": ("E Acquire flood boots", "W Marked current channel"),
    "11C06": ("E Check Loom approach", "E Record Basin link"),
    "12O02": ("E Standby handwheel", "E Relay cutoff"),
    "12B06": ("W Low-side route lamp", "E High-side route lamp"),
    "13B03": ("E Take bypass fork", "K Near polarity terminal", "E Verify open return"),
    "13C05": ("R Inspect upper-ready lamp", "R Inspect low-ready lamp", "R Inspect loom-ready lamp"),
    "13C06": ("E Record Loom junction", "E Read three linked commissioning lamps"),
    "14A06": ("D Align branch reference", "E Copy checkpoint card"),
    "14B01": ("C East Wind Bench", "E Slide gate detent"),
    "14B02": ("S East Relay", "T Set east diagnostic"),
    "14B03": ("W West inlet gate", "T Open inlet valve during clear window"),
    "14B04": ("X West Relay rail", "K Change West phase", "E Set west diagnostic"),
    "14B05": ("K Restore panel polarity", "E Retain both diagnostic flags"),
    "14B06": ("E Send east report", "E Send west report"),
    "14B07": ("T Check fault with west open", "T Check fault with east open"),
    "14B08": ("E Select east pressure profile", "E Select west pressure profile", "T Verify dual gate"),
    "14C01": ("E Set provisional discharge",),
    "14C02": ("D Set discharge companion plate", "E Compare diagnostic receipts"),
    "14C04": ("R Compare preview to vent board", "T Practice dry crossing"),
    "14C06": ("E Check selected release", "E Check matching companion plate"),
    "16A01": ("E Confirm release route",),
    "16A02": ("E Arm rehearsal vent", "L Step on dry safety plate", "T Test rehearsal vent"),
    "16A03": ("C Red vent recess", "T Operate after moving shield"),
    "16A04": ("M Ride moving rib", "E Open dry switchback"),
    "16A05": ("E Open first valve", "L Arm separate safety plate", "T Check simultaneous latch"),
    "16A06": ("E Arm first release", "L Stand on confirmation plate", "T Confirm release one"),
    "16B01": ("S East first landing", "E Set East pressure marker"),
    "16B02": ("X East tether", "T Open East valve after vent cue"),
    "16B03": ("T Observe counterplate from cover", "L Hold runway contact"),
    "16B04": ("K Set route-side pressure", "T Verify settled pressure"),
    "16B05": ("D Align first actuator", "D Align second actuator", "T Acknowledge reset alarm"),
    "16B06": ("L Verify first volume plate", "L Verify second volume plate", "T Confirm release two"),
    "16C01": ("M Cross the advancing rib", "E Punch shallow-bend contact"),
    "16C02": ("B Isolate Lock Beetle", "T Stop the machinery"),
    "16C03": ("R Read upper vent lamp", "R Read bypass lamp", "R Read protection lamp"),
    "16C04": ("X Pressure shutter rail", "C Protection lever notch", "E Lock opposite protection"),
    "16C05": ("E Set final vent influence", "L Hold safety return", "T Confirm release three"),
    "16C06": ("E Unlock final return",),
    "17A02": ("R Inspect selected intake", "E Compare recovered report"),
    "17A06": ("P Take warning buoy", "I Release buoy at passage", "R Observe physical passage"),
    "17B02": ("D Align left landing ramp", "D Align right landing ramp", "E Make landing public"),
    "17B03": ("E File intake report", "E File passage report", "E File landing report"),
    "17B06": ("E Submit signed dispatch",),
    "17C06": ("E Dispatch closure",),
}
ACTIONS = {"E": "use", "F": "crank", "T": "use", "X": "line", "C": "clamp",
           "S": "sail", "W": "boots", "K": "fork", "B": "breaker",
           "R": "read", "P": "take", "I": "place", "D": "tune", "M": "ride", "L": "plate"}
# Coordinates identify independent physical work sites in the first three regions.
# L and R are offsets from the takeoff and landing edge, not a linear objective rail.
FIELD_WORK = {
    "01A01": [("E", "Read dispatch", "L", -4.3, 0, "", 0),
               ("F", "Test the sacrificial vane", "L", -1.1, 0, "", 0),
               ("R", "Face the feed lamp", "R", 1.4, 0, "", 1)],
    "01A02": [("F", "Release loose panel catch", "L", -1.4, 0, "", 0),
               ("R", "Read the hatch from the gutter", "R", 2.0, 0, "", -1)],
    "01B01": [("F", "Strike the rail vane", "L", -1.8, 0, "", 0),
               ("B", "Reach the rail isolator or stop the crawler", "R", 2.0, 0, "", 0)],
    "01B02": [("P", "Retrieve upstream cup", "L", -1.9, 0, "upstream cup", 0),
               ("I", "Seat upstream cup", "R", 1.3, 0, "upstream cup", 0),
               ("P", "Retrieve downstream cup", "L", -2.8, 0, "downstream cup", 0),
               ("I", "Seat downstream cup", "R", 2.3, 0, "downstream cup", 0),
               ("D", "Match flow to center notch", "R", 3.9, 0, "", 2)],
    "01C01": [("F", "Open low bleed", "L", -2.0, 0, "", 0),
               ("T", "Open high valve in dry interval", "R", 1.8, 0, "", 0),
               ("R", "Compare both needle marks", "R", 3.6, 0, "", -1)],
    "01C02": [("D", "Select a collection cup", "L", -1.6, 0, "", 1),
               ("T", "Feed cup from first channel", "R", 1.6, 0, "", 0),
               ("T", "Match second channel to same cup", "L", -2.1, 0, "", 0),
               ("R", "Read full-cup pressure lamp", "R", 3.8, 0, "", 1)],
    "02A01": [("R", "Read near brake face", "L", -1.4, 0, "", 1),
               ("R", "Read far brake face", "R", 2.7, 0, "", -1)],
    "02A02": [("E", "Open motor feed", "L", -2.0, 0, "", 0),
               ("T", "Confirm pulley spins", "R", 2.2, 0, "", 0)],
    "02A03": [("R", "Inspect the crossed brake guides", "R", 1.3, 0, "", -1),
               ("D", "Reseat guide paired with stop arm", "L", -1.7, 0, "", 3),
               ("R", "Read cabin alignment marks", "R", 3.3, 0, "", 1)],
    "02B01": [("E", "Unlock the low shunt", "L", -2.5, 0, "", 0),
               ("T", "Park the cabin at painted stop", "R", 2.4, 0, "", 0)],
    "02B02": [("B", "Clear crawler jam at paired breaker", "R", 2.4, 0, "", 0),
               ("F", "Free stranded cabin anchor", "R", 3.6, 0, "", 0)],
    "02B03": [("E", "Start test stroke at bolt A", "L", -2.6, 0, "", 0),
               ("P", "Catch slack line", "L", -.85, 0, "cabin line", 0),
               ("I", "Latch line at bolt B", "R", 2.5, 0, "cabin line", 0)],
    "02C01": [("M", "Board cabin and ride toward its dock", "L", .40, 0, "", 0),
               ("T", "Exercise the protected cabin stop", "R", .8, 0, "", 0),
               ("R", "Inspect dry dismount mark", "R", 3.3, 0, "", 1)],
    "02C02": [("D", "Align near passenger-gate switch", "L", -1.8, 0, "", 1),
               ("D", "Align far passenger-gate switch", "R", 2.9, 0, "", 3)],
    "02C03": [("R", "Read near docking mark", "L", -1.2, 0, "", 1),
               ("R", "Read far docking mark", "R", 1.7, 0, "", -1),
               ("E", "Deliver dispatch to Vale", "R", 3.5, 0, "", 0)],
    "03A01": [("T", "Read unloaded drum cycle", "L", -1.5, 0, "", 0),
               ("P", "Collect visible stop pin", "L", -2.1, 0, "stop pin", 0),
               ("I", "Fit stop pin on dry deck", "R", 2.4, 0, "stop pin", 0)],
    "03A02": [("B", "Isolate the diving rail", "L", -.8, 0, "", 0),
               ("D", "Route clean trays to upper sifter", "R", 2.2, 0, "", 2)],
    "03A03": [("P", "Pick up jammed collar", "L", -1.4, 0, "drum collar", 0),
               ("M", "Take the following tray", "L", .45, 0, "", 0),
               ("I", "Seat collar at tool ledge", "R", 2.8, 0, "drum collar", 0)],
    "03A04": [("E", "Stop the idle pulley", "L", -2.5, 0, "", 0),
               ("D", "Align the outer pointer", "R", 2.0, 0, "", 2),
               ("E", "Release pulley stop pin", "L", -1.6, 0, "", 0)],
    "03B01": [("T", "Inspect the working face from its refuge", "L", -1.4, 0, "", 0),
               ("F", "Reverse the drum", "R", 2.2, 0, "", 0)],
    "03B02": [("E", "Turn protected shunt crank", "L", -1.4, 0, "", 0),
               ("T", "Pull dry pin out of the sweep", "R", 2.4, 0, "", 0)],
    "03B03": [("D", "Set first clean route", "L", -2.6, 0, "", 1),
               ("D", "Set second clean route", "R", 2.6, 0, "", 3),
               ("M", "Ride tray through linked chutes", "L", .35, 0, "", 0)],
    "03B04": [("B", "Divert marked-tile trap from keeper", "R", 1.6, 0, "", 0),
               ("E", "Open high keeper", "R", 3.2, 0, "", 0)],
    "03C01": [("E", "Disconnect near loaded feeder", "L", -2.0, 0, "", 0),
               ("E", "Disconnect far loaded feeder", "R", 2.5, 0, "", 0)],
    "03C02": [("B", "Defeat the Tender or work its disengage breaker", "R", 2.3, 0, "", 0)],
    "03C03": [("R", "Read first working lane lamp", "L", -1.2, 0, "", 1),
               ("R", "Read second working lane lamp", "R", 1.6, 0, "", -1),
               ("B", "Stop reverse sweep during recovery", "R", 2.8, 0, "", 0)],
}
THREATS = (
    ("drum tender", "drum"), ("wind meter", "meter"), ("basin latch", "latch"),
    ("crawler", "crawler"), ("skid fan", "fan"), ("ring warden", "warden"),
    ("lock beetle", "beetle"), ("flash jack", "jack"),
)
GRANT_AT = {
    "line": "03C04", "clamp": "05C01", "line_charge": "07C05", "upper_ready": "07C04",
    "boots": "11B04", "diagnostics": "14B06", "selected": "14C04",
    "route_locked": "16A01", "release_3": "16C05", "fork": "13B03",
    "intake_ok": "17A02", "passage_ok": "17A06", "landing_ok": "17B02", "report_done": "17B06",
}
GRANT_AT.update({"diagnostics": "14B08", "selected": "14C01"})
WEST_WORK = {
    "16B01": ("W West low inlet", "L West hold-down plate", "E Open downstream wet gate"),
    "16B02": ("W Cross the live current", "T Operate wet valve at the clear cue"),
    "16B03": ("W Reach the exposed counterplate", "L Seat West safety shoe"),
    "17A03": ("W Brace in reserve channel", "E Inspect stored-water return"),
}


def mechanism(verbatim, key, district):
    if key in EARLY or key in SPECIAL:
        return EARLY.get(key) or SPECIAL[key]
    description = verbatim.lower()
    if key in ("16A06", "16B06", "16C06"):
        return ("T Arm first vent", "E Verify warning lamp", "T Complete release")
    # Source copy identifies the operation in later traversal packets. Preserve the
    # full room prescription for manual expansion in the staged review record.
    if " spring-line" in description or re.search(r"g1\.[12]\d", description):
        method = "X"
    elif "glide" in description or "g1.48" in description or "1.55 reach" in description:
        method = "S"
    elif "clamp to" in description:
        method = "C"
    elif district >= 12 and ("boots " in description or "boots," in description):
        method = "W"
    elif district >= 13 and ("polarity" in description or "bypass fork" in description):
        method = "K"
    elif "timed" in description or "timing" in description or "after warning" in description:
        method = "T"
    else:
        method = "E"
    if method == "E":
        return ("E Read local indicator", "E Resolve local fixture")
    return (method + " Cross marked lane", "E Work-side control")


def make_room(screen, override=None):
    key = screen["id"]
    district = int(key[:2])
    sequence = int(key[-2:])
    text = screen["geometry_and_objective"]
    dims = re.search(r"(\d+)×(\d+)", text)
    width, height = (map(float, dims.groups()) if dims else
                     (18.0 + (sequence * 3 + ord(key[2])) % 6, 8.0 + sequence % 3))
    gap_match = re.search(r"g?(\d+\.\d+)(?:/\+(\d+\.\d+)| Reach)", text)
    gap = float(gap_match[1]) if gap_match else 0.55 + 0.025 * (sequence % 5)
    fixtures = override or mechanism(text, key, district)
    if override:
        gap = .56
    if key == "03C04":
        gap = 1.15
    if any(item[0] in "XS" for item in fixtures):
        gap = max(gap, 1.15)
    rise = min(0.62, float(gap_match[2] or 0.10) * 2.3) if gap_match else 0.18 * (sequence % 4)
    first_edge = round(width * (0.37 + 0.036 * (sequence % 4)), 2)
    far_edge = round(first_edge + min(gap, 1.55) * 4.4, 2)
    far_edge = min(width - 4.5, far_edge)
    low = -2.35 - 0.2 * (sequence % 3)
    long_transfer = any(item[0] in "XS" for item in fixtures) or gap > 1.03
    left_slope = 0.26 if key[2] == "A" else -0.15
    decks = [
        [0, 0, first_edge * .40, 0, 2.2],
        [first_edge * .40, 0, first_edge, left_slope, 1.55],
        [far_edge, rise, far_edge + (width - far_edge) * .5, rise + .2, 1.7],
        [far_edge + (width - far_edge) * .5, rise + .2, width, rise + .2, 1.5],
        [first_edge - 1.5, low, far_edge + 0.45, low + .12, 0.68],
    ]
    if not long_transfer:
        decks.append([far_edge - .35, low + 0.8, far_edge + 1.0, low + .96, .35])
    decks.append([first_edge - 1.70, low + .98, first_edge - .38, low + 1.08, .34])
    if any(item[0] == "C" for item in fixtures):
        decks.append([far_edge + .1, rise + 2.00, min(far_edge + 3.4, width), rise + 2.12, .31])
    if key in ("02C01", "03A03", "03B03") or any(v[0] == "M" for v in fixtures):
        decks += [[first_edge - .7, -.24, first_edge + .6, -.23, .30,
                   far_edge-first_edge+.22, rise+.32, 225]]
    threat = next((name for token, name in THREATS if token in text.lower()), "none")
    controls = []
    for index, encoded in enumerate(fixtures):
        mode, label = encoded.split(" ", 1)
        fraction = index / max(1, len(fixtures) - 1)
        x, y = ((2.1 + fraction * (first_edge - 3.0), 0.0) if fraction < .5 and key != "03C04"
                 else (far_edge + .7 + max(0, width - far_edge - 3) * fraction, rise + .15))
        if key in ("03C04", "05C01", "11B04", "13B03") and index == 0:
            x, y = 3., 0.
        if mode in "XS":
            x, y = far_edge + .25, rise
        if mode == "C":
            x, y = far_edge + 1.0, rise + 2.0
        if mode == "B":
            x, y = min(width - 2.2, far_edge + 1.5), rise + .15
        if mode == "M":
            x, y = first_edge + .2, 0.
        if mode == "W":
            x, y = far_edge + 1.7, rise
        part = "warning buoy" if key == "17A06" and mode in "PI" else ""
        controls.append({"at": [round(x, 2), round(y, 2)], "action": ACTIONS[mode],
                         "label": label.strip(), "timed": mode == "T",
                         "part": part, "target": ((sequence+index)%3)+1 if mode == "D" else 0})
    if key in FIELD_WORK:
        controls = []
        for mode, label, edge, offset, elevation, part, target in FIELD_WORK[key]:
            x = min(width - 1.1, max(1.85, (first_edge if edge == "L" else far_edge) + offset))
            y = (left_slope if edge == "L" else rise) + elevation
            controls.append({"at": [round(x, 2), round(y, 2)], "action": ACTIONS[mode],
                             "label": label, "timed": mode == "T", "part": part, "target": target})
        if key == "01A02":
            controls[0]["alternative"] = [[first_edge-2.8,0.15]]
            controls[1]["surveys"] = [[first_edge-2.1,0.15],[far_edge+.8,rise]]
        if key == "02A03":
            controls[-1]["surveys"] = [[first_edge-1.1,left_slope],[far_edge+1.4,rise]]
        if key == "03C03":
            controls[1]["surveys"] = [[first_edge-.38,left_slope],[far_edge+.8,rise]]
    hazards = []
    if key in {"01C02", "07C02", "08A02", "08B04", "12A05", "15B05",
               "16A02", "16A03", "16A06", "16B02", "16B04", "16C04", "16C05"}:
        x = far_edge + .35
        hazards.append({"low": [x,rise], "high": [x+min(1.25,width-x-.45),rise+.37],
                        "shift": [.3 if district < 15 else .86,0],
                        "repeat": 166 + (sequence%3)*20, "tell": 47, "active": 78})
    return {"id": key, "district": district, "name": NAMES[district - 1],
            "brief": text, "width": width, "height": height,
            "optional": screen["optional"], "planned_minutes": screen["first_clear_minutes"],
            "decks": [[round(v, 3) for v in d] for d in decks], "fixtures": controls,
            "plate": sequence == 1 and not screen["optional"], "threat": threat,
            "threat_x": round(far_edge + .8, 2), "socket": [round(far_edge + .25, 2), rise],
            "wind": [round(first_edge - .85, 2), round(far_edge + 1.4, 2)] if any(c[0] == "S" for c in fixtures) else [0, 0],
            "water": [round(far_edge - .35, 2), round(width - 1.1, 2)] if district >= 11 and ("water" in text.lower() or any(c[0] == "W" for c in fixtures)) else [0, 0],
            "clamp_x": round(far_edge, 2) if any(c[0] == "C" for c in fixtures) else 0,
            "doors": [], "grants": [], "hazards": hazards}


def record(plan, overrides=None):
    rooms = {screen["id"]: make_room(screen) for screen in plan["screen_layouts"]}
    allowed = {"decks","fixtures","hazards","socket","clamp_x","wind","water","threat","threat_x","plate","width","height"}
    for key, patch in (overrides or {}).items():
        unknown = patch.keys() - allowed
        if key not in rooms or unknown:
            raise ValueError(f"Unsupported room override for {key}: {sorted(unknown)}")
        rooms[key].update(patch)
    bands = {room["id"]: room["screen_ids"] for room in plan["levels"]}

    def link(a, b, needs=(), both=True, spur=False):
        rooms[a]["doors"].append({"target": b, "forward": not spur, "spur": spur, "needs": list(needs)})
        if both:
            rooms[b]["doors"].append({"target": a, "forward": False, "spur": False, "needs": list(needs)})

    for chain in bands.values():
        for a, b in zip(chain, chain[1:]):
            link(a, b)
    graph = plan["traversal_graph"]
    for edge in graph["links"]:
        a, b = edge["source"], edge["target"]
        link(bands[a][-1], bands[b][0], edge["needs"], edge["both"],
             spur=(a, b) == ("11C", "07A"))
        if (a, b) == ("11C", "07A"):
            rooms[bands[b][0]]["doors"][-1]["spur"] = True
    for key, parent in OPTIONAL_FROM.items():
        link(parent, key, spur=True)
    for band, grants in graph["grants_by_room"].items():
        for grant in grants:
            at = grant.get("at", GRANT_AT.get(grant["flag"], bands[band][-1]))
            rooms[at]["grants"].append(grant)
    for key, flag in (("05O01", "carriage_05_ready"), ("09C02", "carriage_09_ready"),
                      ("12O02", "carriage_12_ready")):
        rooms[key]["grants"].append({"flag": flag, "needs": ["carriage"]})
    for key in plan["reward_placements"]["integrity_tag_screens"]:
        rooms[key]["grants"].append({"flag": "tag_" + key, "needs": []})
    for gate, exit in (("16A", "16B"), ("16B", "16C")):
        for door in rooms[bands[gate][-1]]["doors"]:
            if door["target"] == bands[exit][0]:
                door["needs"].append("release_" + str(ord(gate[2]) - 64))
    alternate = {}
    for screen in plan["screen_layouts"]:
        key = screen["id"]
        if key in WEST_WORK:
            west = make_room(screen,WEST_WORK[key])
            west["grants"] = rooms[key]["grants"]
            west["doors"] = rooms[key]["doors"]
            alternate[key] = west
    cue_source = ROOT / "assets/games/hollow_knight/voice/cues.json"
    speech_links = {
        "dispatch": "V01_request", "dispatch_idle": "V01_idle", "dispatch_ack": "V01_ack",
        "carriage_ack": "V02_ack", "survey": "V06_request", "survey_idle": "V06_idle",
        "survey_ack": "V06_ack", "hollis": "V08_request", "hollis_idle": "V08_idle",
        "hollis_ack": "V08_ack", "basin": "V12_ack", "choice": "V14_request",
        "choice_idle": "V14_idle", "choice_east": "V14_east", "choice_west": "V14_west",
        "ending_east": "V17_east", "ending_west": "V17_west",
    }
    speech = {}
    if cue_source.exists():
        cues = json.loads(cue_source.read_text(encoding="utf-8-sig"))
        for key, cue_id in speech_links.items():
            if cue_id not in cues:
                continue
            cue = cues[cue_id]
            speech[key] = {"line": cue["caption"], "speaker": cue.get("speaker", ""),
                           "frames": (cue["duration_ms"]*60+999)//1000,
                           "gap_frames": (cue["gap_ms"]*60+999)//1000,
                           "audio": "floodworks_" + cue_id}
    return {"prompt": "hollow knight", "title": "hollow knight", "genre": "Platformer",
            "by": "title-scenario", "fp": False, "start": [0, 0, 0],
            "cam": {"offset": [0, 4, 8]},
            "floodworks": {"features": dict.fromkeys(FEATURES, True), "rooms": list(rooms.values()), "speech": speech,
                           "west": alternate,
                           "runtime_stage": "prototype", "target_minutes": 1620}}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=ROOT / "work/hollow_knight/floodworks_record.json")
    parser.add_argument("--registry", type=Path, default=ROOT / "work/hollow_knight/mechanics_staged.json")
    parser.add_argument("--stage-library", type=Path, help="Create a fresh isolated library under work/hollow_knight.")
    parser.add_argument("--overrides", type=Path, default=ROOT / "work/hollow_knight/late_room_overrides.json")
    args = parser.parse_args()
    plan = json.loads(PLAN.read_text(encoding="utf-8"))
    overrides = json.loads(args.overrides.read_text(encoding="utf-8-sig")) if args.overrides.is_file() else {}
    result = record(plan,overrides)
    if args.stage_library is not None:
        stage = args.stage_library.resolve()
        work = (ROOT / "work/hollow_knight").resolve()
        if work not in stage.parents or stage.exists():
            parser.error("--stage-library must be a new directory below work/hollow_knight")
        stage.mkdir(parents=True)
        prompts = {"current": {"game": result["prompt"]}, "game": {result["prompt"]: result},
                   "room": {}, "streamer": {}}
        (stage/"prompts.json").write_text(json.dumps(prompts,ensure_ascii=False)+"\n",encoding="utf-8")
        (stage/"requests.json").write_text("{}\n",encoding="utf-8")
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, ensure_ascii=False, separators=(",", ":")) + "\n", encoding="utf-8")
    registry = []
    for feature in FEATURES:
        registry.append({"id": "floodworks-"+feature, "name": "Floodworks "+feature, "category": "campaign",
                         "toggle": "floodworks.features."+feature,
                         "needs": ["floodworks-"+parent for parent in DEPENDENCIES.get(feature, ())],
                         "status": "partial", "where": "engine/game/floodworks.cpp, engine/game/floodworks_view.cpp",
                         "notes": "Private production prototype. On/off and native acceptance pending."})
    args.registry.parent.mkdir(parents=True, exist_ok=True)
    args.registry.write_text(json.dumps(registry, indent=2) + "\n",encoding="utf-8")
    print(f"Staged {len(result['floodworks']['rooms'])} screen records at {args.output}")


if __name__ == "__main__":
    main()
