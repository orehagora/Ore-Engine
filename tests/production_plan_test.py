from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from production_plan import check, replay


class ProductionPlanTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.directory = Path(self.temp.name)
        for path in ("layout.md", "reference.png", "cue.wav"):
            (self.directory / path).touch()
        self.plan = {
            "title": "Test plan", "menu_entry": "New Game", "source_review": "Original project",
            "modes": [{
                "id": "solo", "start": "entry", "ending": "confirm", "route": ["room"],
                "level_count": 1, "clear_minutes": 3, "completion_minutes": 5,
            }],
            "mechanics": [{
                "id": "signal", "input": "Press", "rule": "Connect signal", "feedback": "Lamp changes",
                "failure": "Unplugged", "persistence": "Room checkpoint", "implementation": "Relay",
            }],
            "assets": [{
                "id": "receiver", "purpose": "Confirm a signal", "fit": "On the mast", "palette": "White and teal",
                "silhouette": "Tapered case", "output": "receiver.glb", "preview": "Front and held",
                "must_preserve": "Visible status lens", "reject_if": "Hidden status lens",
                "states": ["idle", "active"], "references": ["reference.png"],
            }],
            "levels": [{
                "id": "room", "entry": "Closed gate", "exit": "Open gate", "shape": "Bent gallery",
                "palette": "Gray and white", "difficulty": "One dependency", "layout": "layout.md",
                "clear_minutes": 3, "completion_minutes": 5, "scene_plan": "Signal restored",
                "mechanic_timeline": [
                    {"id": "show", "mechanic": "signal", "phase": "demonstrate", "trigger": "Entry", "use": "See lamp"},
                    {"id": "start", "mechanic": "signal", "phase": "require", "trigger": "Use", "use": "Open gate"},
                ],
                "placements": [{
                    "id": "mast-receiver", "asset": "receiver", "site": "Mast",
                    "orientation": "Facing entry", "collision": "Mounted to mast",
                }],
                "puzzles": [{
                    "id": "unlock", "insight": "Close the circuit", "decision_group": "complete circuit",
                    "variation": "Mounted contact", "recovery": "Restore the contact",
                    "initial_state": {"energy": True, "open": False}, "goal_state": {"open": True},
                    "solution": [{
                        "id": "link", "beat": "start", "actor": "Operator", "action": "Connect",
                        "feedback": "Lamp lights", "requires": {"energy": True}, "sets": {"open": True},
                    }],
                    "failure_trials": [{
                        "id": "empty", "failed_state": {"energy": False}, "reset_sets": {"energy": True},
                    }],
                }],
                "scene_ids": ["confirm"], "achievement_ids": ["restored"],
            }],
            "scenes": [{
                "id": "confirm", "level": "room", "beat": "start", "trigger": "Gate opens",
                "camera": "Show gate", "blocking": "Operator before gate", "control": "Locked",
                "skip": "Enter", "resume": "At door", "duration_ms": 2000,
                "shots": [{"id": "door", "camera": "Player eye", "subject": "Gate",
                           "action": "Gate opens", "start_ms": 0, "end_ms": 2000}],
                "cues": [{"id": "dispatch", "speaker": "Dispatch", "line": "Go.", "caption": "Go.",
                          "audio": "cue.wav", "start_ms": 0, "measured_ms": 700}],
            }],
            "achievements": [{"id": "restored", "condition": "Gate opens", "verification": "Hear toast"}],
        }

    def problems(self):
        return "\n".join(check(self.plan, self.directory))

    def test_complete_plan(self):
        self.assertEqual(self.problems(), "")

    def test_planned_cue_and_final_audio_are_separate(self):
        cue = {"id": "dispatch", "speaker": "Dispatch", "purpose": "Signal the open gate",
               "start_ms": 100, "target_ms": 700}
        self.plan["scenes"][0]["cues"] = [cue]
        self.assertEqual(check(self.plan, self.directory, planning=True), [])
        self.assertIn("link the produced audio file", self.problems())
        cue["target_ms"] = 2000
        self.assertTrue(any("cue ends after its scene" in p for p in check(self.plan, self.directory, planning=True)))

    def test_scope_timing_and_missing_asset(self):
        self.plan["modes"][0]["level_count"] = 54
        self.plan["modes"][0]["completion_minutes"] = 12
        self.plan["assets"][0]["references"] = ["missing.png"]
        self.assertIn("route length does not match level_count", self.problems())
        self.assertIn("completion_minutes must equal the room total", self.problems())
        self.assertIn("link existing local reference images", self.problems())

    def test_scene_must_have_timed_shots_and_cues_in_range(self):
        self.plan["scenes"][0]["shots"][0]["start_ms"] = 20
        self.plan["scenes"][0]["cues"][0]["measured_ms"] = 2100
        self.assertIn("place shots consecutively", self.problems())
        self.assertIn("cue ends after its scene", self.problems())

    def test_order_and_failure_witness(self):
        self.plan["levels"][0]["mechanic_timeline"].reverse()
        trial = self.plan["levels"][0]["puzzles"][0]["failure_trials"][0]
        trial["reset_sets"] = {"open": False}
        self.assertIn("required before demonstration or practice", self.problems())
        self.assertIn("reset leaves the intended solution blocked", self.problems())

    def test_unmet_state_prerequisite(self):
        start = {"power": False}
        self.assertEqual(replay(start, [{"requires": {"power": True}, "sets": {"open": True}}]),
                         (start, "step 1 has unmet prerequisites"))


if __name__ == "__main__":
    unittest.main()
