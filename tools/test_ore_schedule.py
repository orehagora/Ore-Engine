"""Offline checks for fast matching, independent of local inference and sign-in."""
import copy
from pathlib import Path
import shutil
import tempfile
import unittest
from unittest.mock import patch

import ore_schedule as s


class Schedule(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folder = s.REGISTRY / "roof-market"
        cls.record = s.load(cls.folder / "approval.json")
        cls.prompt = cls.record["prompt"]
        cls.match = s.load(cls.folder / "match-reconciled.json")
        cls.reference = (s.table(cls.folder / "reference.csv"), s.table(cls.folder / "variants.csv"),
                         s.load(s.ATOMS / "super_mario_bros.json")["atoms"], 115)

    def test_index_checks(self):
        self.assertEqual(s.audit(self.match, *self.reference), [])
        for mutate in (
            lambda d: d["mechanics"].pop(),
            lambda d: d["mechanics"][0]["introduction"].update(stage="2-2"),
            lambda d: d["levels"]["rows"][0].update(next="1-3"),
            lambda d: d["levels"]["rows"][-1].update(next="1-1"),
            lambda d: d["levels"]["rows"][0]["variant_introductions"].pop(),
            lambda d: d["variant_introductions"][0].update(stage="8-4"),
            lambda d: d["matching_runtime_recommendation"].update(minutes=116),
        ):
            candidate = copy.deepcopy(self.match)
            mutate(candidate)
            self.assertTrue(s.audit(candidate, *self.reference))

    def test_review_includes_non_stage_entries(self):
        packet = s.review_packet(self.match, self.record)
        self.assertEqual(packet["actual_fingerprint"], packet["approved_fingerprint"])
        rows = packet["first_use_counts"]
        self.assertEqual(sum(r[1] for r in rows) + len(packet["outside_campaign_mechanics"]), 83)
        self.assertEqual(sum(r[2] for r in rows) + len(packet["outside_campaign_variants"]), 35)
        self.assertEqual(packet["outside_campaign_variants"][0]["stage"], "post-clear")

    def test_receipts(self):
        vector = dict(prompt=self.prompt)
        self.assertIsNone(s.replay(self.prompt + " remix", vector, "pack"))
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            folder = root / "fixture"
            shutil.copytree(self.folder, folder)
            record = dict(self.record, pack=s.digest("pack"), vector=s.digest(s.json.dumps(vector)))
            s.save(folder / "approval.json", record)
            self.assertEqual(s.replay(self.prompt, vector, "pack", root)[0], self.match)
            for v, text in [(vector, "other"), (dict(vector, changed=True), "pack")]:
                with self.assertRaisesRegex(ValueError, "drift"):
                    s.replay(self.prompt, v, text, root)
            candidate = copy.deepcopy(self.match)
            candidate["mechanics"][0]["weight"] = 0
            s.save(folder / "match-reconciled.json", candidate)
            with self.assertRaisesRegex(ValueError, "reviewed match changed"):
                s.replay(self.prompt, vector, "pack", root)
            shutil.copytree(folder, root / "ambiguous")
            with self.assertRaisesRegex(ValueError, "ambiguous"):
                s.replay(self.prompt, vector, "pack", root)

    def test_new_prompt(self):
        index = s.catalogue()
        self.assertTrue({p.stem for p in (s.LIB / "titles/games").glob("*.md")} <= index.keys())
        vector = dict(prompt="different platformer", closest_titles=[dict(title="celeste")],
                      mechanics=[dict(id="missing-feature")])
        draft = s.proposal(vector, index)
        self.assertEqual(draft["source"], "celeste")
        self.assertEqual(draft["missing"], ["missing-feature"])
        self.assertEqual(draft["status"], "proposal only")

    def test_review_cannot_be_assumed(self):
        with tempfile.TemporaryDirectory() as tmp, patch("ore_rag.load_index"), patch("ore_rag.ore_matcher", return_value={}), \
                patch("ore_rag.retrieve"), patch("ore_rag.pack", return_value="pack"), \
                patch.object(s, "replay", return_value=(self.match, self.record, self.folder)), \
                patch.object(s, "judge", return_value="REVIEW unresolved") as judge:
            for fresh in (False, True):
                _, result = s.intake(self.prompt, Path(tmp) / str(fresh), fresh)
                self.assertFalse(result["target_met"])
                self.assertEqual(result["status"], "review required")
            judge.assert_called_once()

    def test_parameter_limits(self):
        atoms = self.reference[2]
        for phrase in ("-1 starting lives", "0 starting lives", "5.5 starting lives",
                       "5 starting lives or 6 starting lives", "8 new enemies", "99 levels and 5 starting lives"):
            self.assertIsNone(s.bindings("32 stages with " + phrase, atoms, 32))
        self.assertIsNone(s.bindings("32 levels with 5 starting lives", [], 32))
        self.assertIsNone(s.bindings("16 levels with 5 starting lives", atoms, 32))

    def test_new_match_requires_independent_decisions(self):
        prompt = "Original 32-level platformer inspired by Super Mario Bros. with 4 starting lives and 75 points per coin"
        vector = dict(prompt=prompt, route="unseen", closest_titles=[{"title": self.record["source"]}], mechanics=[])
        source = self.record["source"]
        index = {source: dict(mechanics=self.reference[2], first_use=[])}
        def respond(mode, task, reference, model, *, output, **kwargs):
            output.write_text('{"lives.start":4,"coin-collect.points":75}' if output.name == "sol.txt" else "MATCH OK")
            return 0
        with tempfile.TemporaryDirectory() as tmp, patch("ore_rag.load_index"), \
                patch("ore_rag.ore_matcher", return_value=vector), patch("ore_rag.retrieve"), \
                patch("ore_rag.pack", return_value="blind pack"), patch.object(s, "catalogue", return_value=index), \
                patch("ore_worker.dispatch", side_effect=respond) as dispatch:
            folder = Path(tmp) / "new"
            _, result = s.intake(prompt, folder, True)
            self.assertEqual(result["status"], "match")
            self.assertEqual(dispatch.call_count, 2)
            match = s.load(folder / "match.json")
            self.assertEqual(match["title"], prompt)
            self.assertEqual(match["levels"], self.match["levels"])
            self.assertNotIn("matching_runtime_recommendation", match)
            self.assertEqual(match["variant_introductions"], self.match["variant_introductions"])
            for move in match["mechanics"]:
                if move["reference_atom"] == "lives":
                    self.assertEqual(move.pop("numbers"), {"start": 4})
                if move["reference_atom"] == "coin-collect":
                    self.assertEqual(move.pop("numbers"), {"points": 75})
            self.assertEqual(match["mechanics"], self.match["mechanics"])
            with patch.object(s, "judge", return_value="REUSE wrong decision"):
                _, refused = s.intake(prompt, Path(tmp) / "reuse", True)
                self.assertFalse(refused["target_met"])
            with patch.object(s, "judge") as judge:
                vector["prompt"] = prompt.replace("4 starting", "7 starting")
                _, conflict = s.intake(vector["prompt"], Path(tmp) / "conflict", True)
                self.assertEqual(conflict["status"], "proposal")
                judge.assert_not_called()


if __name__ == "__main__":
    unittest.main()
