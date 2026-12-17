import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import ore_translator as translator


class TranslatorTests(unittest.TestCase):
    def test_local_repair(self):
        report = 'Typing "fps platformer" gives the wrong camera. ' + 'Long details. ' * 20
        with patch.object(translator, "reply") as ai:
            result = translator.repair(report, local=True)
            ai.assert_not_called()
        self.assertIn(report, result)
        self.assertIn("fps → first-person", result)
        self.assertIn("platformer → side-scroller", result)
        self.assertIn("dropped conflicts", result)

    def test_default_is_long_repair(self):
        answer = "Fix the actual cause. " * 20
        with patch.object(sys, "argv", ["ore_translator.py", "wrong camera"]), \
                patch.object(translator, "reply", return_value=answer) as ai, \
                patch("builtins.print") as output:
            self.assertEqual(translator.main(), 0)
            self.assertTrue(ai.call_args.kwargs["repair_mode"])
            output.assert_called_with(answer)

    def test_repair_revision(self):
        with patch.object(translator, "reply", return_value="revised") as ai:
            translator.repair("Only after loading", "Camera bug")
            self.assertEqual(ai.call_args.args[0]["previous"], "Camera bug")

    def test_writer_revises_without_truncating(self):
        with patch.object(translator, "reply", side_effect=[
            '{"game":"","room":"' + "é"*151 + '","streamer":""}',
            '{"game":"","room":"' + "é"*150 + '","streamer":""}',
        ]) as respond:
            self.assertEqual(translator.compose("darker", {"room": "attic"}, "room"), {"room": "é"*150})
            self.assertEqual(respond.call_args.args[0]["previous"], {"room": "attic"})

    def test_mixed_and_targeted(self):
        with patch.object(translator, "reply", return_value='{"game":"Fog","room":"Blue loft","streamer":""}'):
            self.assertEqual(translator.compose("both", {}), {"game": "Fog", "room": "Blue loft"})
            with self.assertRaises(RuntimeError):
                translator.compose("room only", {}, "room")

    def test_copy_only_prompt_as_data(self):
        with patch.object(translator.subprocess, "run") as run:
            translator.copy_prompt({"room": "Café $x", "game": "Fog"}, "room")
            self.assertEqual(run.call_args.kwargs["input"], "Café $x".encode())

    def test_builder_requirements(self):
        matches = translator.mechanics("Give my player a double jump")
        self.assertIn("needs jumping", matches["double-jump"])
        self.assertIn("Builder pending", translator.mechanics("health regen")["health-regen"])

    def test_lock(self):
        result, status = translator.translate("How do I lock the game while streaming?", [], True)
        self.assertEqual(status, 0)
        self.assertIn("Game playing", result)

    def test_builder_guides(self):
        result, _ = translator.translate("How can I give my player a double jump in Game Builder?", [], True)
        self.assertIn("Open Game Builder", result)
        self.assertIn("General controls", result)
        self.assertNotIn("text editor", result)

    def test_follow_up(self):
        history = []
        with patch.object(translator, "reply", return_value="Select double-jump") as respond:
            translator.translate("double jump", history)
            translator.translate("What does it need?", history)
            data = respond.call_args.args[0]
            self.assertEqual(data["history"], [("double jump", "Select double-jump")])
            self.assertTrue(any("double-jump" in m for m in data["mechanics"]))

    def test_failure_is_explicit(self):
        with patch.object(translator, "reply", side_effect=RuntimeError("offline")):
            result, status = translator.translate("wall jump", [])
            self.assertEqual(status, 1)
            self.assertIn("no AI translation", result)
            self.assertIn("wall-jump", result)


if __name__ == "__main__":
    unittest.main()
