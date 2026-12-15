"""One settings dict per relay campaign; campaign.py, build_solo.py and story.py read the selected one."""

from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]

PORTAL_SCAN = (r"portal ?2|portal2|p2_|GLaDOS|Wheatley|Cave( Johnson)?|Announcer|Aperture|Chell\b|Atlas|P-?body|"
               r"SINGLE PLAYER|CO-OPERATIVE|MOTION:|SURFACE ACCESS|COURSE COMPLETE|Courtesy Call|Cold Boot|The Return|"
               r"The Surprise|The Escape|The Fall|The Reunion|The Itch|Team Building|Mass and Velocity|Hard-Light|"
               r"Excursion Funnel|Mobility Gel|Art Therapy|Part Where He Kills|sp_a[1-4]|mp_coop|portal2-transitions|"
               r"assets/actors/portal2|traversal tool|second-channel module|Station checkpoint|flow sampler|Valve offline")

PORTAL_OFF = ["pedestals", "cube_spring", "latch_door", "timed_stop", "control", "require_control", "emitter",
              "receiver", "receiver_sequence", "latch_receiver", "optics", "laser_curtain", "require_bridge",
              "ballast_delivery", "coated_surface", "gel_dropper", "launch", "return_launch", "partner_handoff",
              "intro_flag", "hint"]
PORTAL_OFF_RECORD = ["seats", "campaign_routes", "win_text", "win_return_title"]

CAMPAIGNS = {
    "portal2": {
        "title": "portal 2", "relay_campaign": "portal2",
        "levels": ROOT / "library/layouts/games/portal2", "flat": False,
        "routes": HERE / "routes", "stage_file": None, "first": "sp_a1_intro1",
        "labels": {"solo": "SINGLE PLAYER", "coop": "CO-OPERATIVE", "standard": "MOTION: STANDARD",
                   "advanced": "MOTION: ADVANCED", "motion-coop": "MOTION: CO-OPERATIVE"},
        "tiers": {1: "sp_a1_intro3", 2: "sp_a2_intro"},
        "dialogue": HERE / "dialogue.tsv", "audio": ROOT / "assets/sounds/portal2_dialogue",
        "voice_prefix": "p2_voice_",
    },
    "portal": {
        "title": "portal", "relay_campaign": "portal",
        "levels": ROOT / "library/layouts/games/portal", "flat": True,
        "routes": HERE / "routes/portal", "stage_file": HERE / "portal_chambers.txt",
        "stage_data": HERE / "portal_stages.json", "first": "chamber_00",
        "labels": {"solo": "PLAY"},
        "tiers": {1: "chamber_00", 2: "chamber_01"},
        "dialogue": HERE / "portal_dialogue.tsv", "audio": ROOT / "assets/sounds/portal",
        "voice_prefix": "portal_voice_", "voice_seconds": 3.0, "speaker": "GLaD0S",
        "scan": PORTAL_SCAN, "off": PORTAL_OFF, "off_record": PORTAL_OFF_RECORD,
        "record": {
            "genre": "Walking sim", "relay_look": "portal",
            "mover": {"accel": 28, "gravity": 18, "jump": 1.0, "speed": 4.5},
            "air_control": {"accel": 4.5, "friction": .5},
            "keys": {"jump": "Left Shift", "relay_pause": "1"},
            "ui": {"confirm_keys": ["E"]},
            "music_by": {"title": "bgm_menu"},
            "ambience": "ambience_area",
            "sound_feedback": {
                "remap": {"ui_select": False, "bump": "portal_fizzle"},
                "events": {"portal_blue": "portal_shot_blue", "portal_orange": "portal_shot_orange",
                           "relay": {"crossing": "portal_enter", "fling": "portal_enter", "ballast": "pickup",
                                     "plate_loaded": "switch_press", "ball_caught": "energy_catch",
                                     "incinerated": "incinerator_roar", "incinerated_1": "incinerator_roar",
                                     "incinerated_2": "incinerator_roar", "incinerated_3": "incinerator_roar",
                                     "incinerated_4": "incinerator_roar", "exit_field_crossed": "emancipation_zap",
                                     "scrub": "portal_close", "reset": "death", "hazard": "acid_splash",
                                     "projector_acquired": "pickup", "projector_upgraded": "pickup",
                                     "ballast_scrubbed": "emancipation_zap", "hurt": "hurt", "heal": "heal"},
                           "interact": "switch_press", "rocket_fired": "rocket_launch", "rocket_blast": "explosion",
                           "glass_broken": "explosion", "sentry_spot": "turrat_spot",
                           "campaign_clear": "elevator_ding"}},
        },
        "music": {"teal": "bgm_teal", "brick": "bgm_brick", "boss": "bgm_boss"},
        "result": {"title": "YOU GOT OUT", "lines": "TIME {time}  DEATHS {deaths}", "buttons": ["PLAY AGAIN", "MENU"]},
        "achievements": [
            {"id": "ach_first_step", "name": "FIRST STEP THROUGH", "text": "Cross one portal.",
             "at": "/ev/relay/crossing", "n": 1},
            {"id": "ach_both_ends", "name": "BOTH ENDS OPEN", "text": "Place blue and orange at once.",
             "at": "/ev/relay/second_channel_placed", "n": 1},
            {"id": "ach_long_flight", "name": "LONG FLIGHT", "text": "Complete one fling.",
             "at": "/ev/relay/fling", "n": 1},
            {"id": "ach_clean_burn", "name": "CLEAN BURN", "text": "Burn the crate.",
             "at": "/ev/relay/incinerated", "n": 1},
            {"id": "ach_untouched", "name": "NOT A SCRATCH", "text": "Clear Test Chambar 15 without losing health.",
             "at": "/ev/campaign_clear/chamber_15", "n": 1},
            {"id": "ach_all_four", "name": "ALL FOUR BURNT", "text": "Burn the fourth bulb.",
             "at": "/ev/relay/incinerated_4", "n": 1},
        ],
        "final_achievement": "ALL FOUR BURNT",
    },
}

C = CAMPAIGNS["portal2"]


def select(name):
    global C
    C = CAMPAIGNS[name]
    return C
