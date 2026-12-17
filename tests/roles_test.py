import io
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import roles


class RolesTest(unittest.TestCase):
    def setUp(self):
        self.scratch = tempfile.TemporaryDirectory()
        self.addCleanup(self.scratch.cleanup)
        env = {"ORE_ROLES_FILE": str(Path(self.scratch.name) / "roles.json"),
               "ORE_MAIN_CHECKOUT": "", "VOICE_TOOL_DIR": ""}
        patcher = patch.dict(os.environ, env)
        patcher.start()
        self.addCleanup(patcher.stop)
        roles._roles = None
        self.addCleanup(setattr, roles, "_roles", None)

    def test_first_use_fills_the_file_from_what_answers(self):
        replies = {"http://127.0.0.1:8188/object_info/UNETLoader": {"UNETLoader": {"input": {"required": {"unet_name": [["a.safetensors"]]}}}},
                   "http://127.0.0.1:11434/v1/models": {"data": [{"id": "local-one"}]}}
        with patch.object(roles, "_get", side_effect=lambda url, headers=None: replies.get(url)), \
                patch.object(roles, "local_path", return_value=""), patch.object(roles.sys, "stderr"), \
                patch.object(roles.sys, "stdin", io.StringIO()):
            self.assertEqual(roles.role("picture_maker"), "a.safetensors")
        saved = json.loads(Path(os.environ["ORE_ROLES_FILE"]).read_text(encoding="utf-8"))
        self.assertEqual(saved["local_modeller_url"], "http://127.0.0.1:11434")
        self.assertEqual(saved["local_modeller"], "local-one")
        self.assertEqual(saved["voice_tool"], "windows")
        self.assertEqual(saved["judge"], "gpt-6.3-astra")
        self.assertEqual(roles.model_flag("judge"), ["--model", "gpt-6.3-astra"])

    def test_asking_keeps_enter_takes_answers_and_blanks_a_dash(self):
        Path(os.environ["ORE_ROLES_FILE"]).write_text(json.dumps({"judge": "old", "planner": "plan", "modeller": "shape"}), encoding="utf-8")
        with patch.object(roles.sys, "stdin", io.StringIO("\nmy-planner\n-\n")), patch.object(roles.sys, "stderr"):
            roles.roles(asking=True)
        saved = json.loads(Path(os.environ["ORE_ROLES_FILE"]).read_text(encoding="utf-8"))
        self.assertEqual((saved["judge"], saved["planner"], saved["modeller"]), ("old", "my-planner", ""))

    def test_saved_file_and_environment_supply_the_cli_model(self):
        Path(os.environ["ORE_ROLES_FILE"]).write_text(json.dumps({"judge": "mine"}), encoding="utf-8")
        with patch.object(roles, "_get", side_effect=AssertionError("no detection when the file exists")):
            self.assertEqual(roles.model_flag("judge"), ["--model", "mine"])
            with patch.dict(os.environ, {"ORE_ROLE_JUDGE": "other"}):
                self.assertEqual(roles.model_flag("judge"), ["--model", "other"])
            roles._roles = {"judge": ""}
            self.assertEqual(roles.model_flag("judge"), [])


if __name__ == "__main__":
    unittest.main()
