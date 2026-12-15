import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import ore_fable


class RefreshPublicationTest(unittest.TestCase):
    def review(self, edited_key):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            library = root / "library"
            library.mkdir()
            run = root / "work" / "auto-generation"
            run.mkdir(parents=True)
            catalog = library / "prompts.json"
            games = {
                "home": {"title": "home", "campaign_routes": [{"level": "first"}]},
                "first": {"next": "second"},
                "second": {"next": "first"},
                "other": {"title": "other"},
            }
            catalog.write_text(json.dumps({"game": games}))

            def publish(*args, **kwargs):
                games[edited_key]["win_text"] = "Signal restored"
                catalog.write_text(json.dumps({"game": games}))
                (run / "42-7.published.json").write_text(json.dumps({
                    "game_key": "home", "verification": "Played to the revised ending", "artifacts": [],
                }))
                return 0

            with patch.object(ore_fable, "ROOT", root), patch.object(ore_fable, "launch", side_effect=publish):
                return ore_fable.refresh_game("home", "home", library, run, "42-7", io.StringIO())

    def test_downstream_campaign_edit_accepts_publication(self):
        self.assertEqual(self.review("second"), 0)

    def test_unrelated_title_edit_keeps_publication_pending(self):
        self.assertEqual(self.review("other"), 76)


class ResumePlanTest(unittest.TestCase):
    def test_existing_plan_is_continued_not_restarted(self):
        with tempfile.TemporaryDirectory() as temp:
            plans = Path(temp) / "library/build_plans/games"
            plans.mkdir(parents=True)
            (plans / "space_race_generation_plan.md").write_text("| ID | Status |")
            with patch.object(ore_fable, "ROOT", Path(temp)):
                prompt = ore_fable.resume_prompt("Space  Race")
                self.assertIn("space_race_generation_plan.md", prompt)
                self.assertIn("IN PROGRESS", prompt)
                self.assertIn("BLOCKED", prompt)
                self.assertIsNone(ore_fable.resume_prompt("never planned"))


if __name__ == "__main__":
    unittest.main()
