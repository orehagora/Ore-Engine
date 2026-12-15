import io
import json
import sys
import tempfile
import unittest
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import custom_fighter as cf

MARK = "SECRETMARK"


def make_root(tmp):
    root = Path(tmp)
    actor = root / "assets" / "_build" / "actors" / "o_ore"
    actor.mkdir(parents=True)
    (actor / "o_ore.glb").write_bytes(b"glTF")
    (root / "assets" / "_build" / "actors" / "no_glb").mkdir()
    return root


def photo(root, name, fmt, colour=(200, 40, 40), size=(8, 6)):
    im = Image.new("RGB", size, colour)
    exif = Image.Exif()
    exif[0x010E] = MARK
    path = root / name
    if fmt == "PNG":
        from PIL import PngImagePlugin
        info = PngImagePlugin.PngInfo()
        info.add_text("Comment", MARK)
        info.add_itxt("XML:com.adobe.xmp", MARK)
        im.save(path, "PNG", pnginfo=info, exif=exif.tobytes(), icc_profile=MARK.encode() * 4)
    elif fmt == "JPEG":
        im.save(path, "JPEG", exif=exif.tobytes(), icc_profile=MARK.encode() * 4, comment=MARK)
    else:
        im.save(path, "WEBP", exif=exif.tobytes(), icc_profile=MARK.encode() * 4, xmp=MARK.encode())
    return path


def tree(root):
    return sorted(str(p.relative_to(root)) for p in (root / "work").rglob("*")) if (root / "work").exists() else []


def approve(root, request_id, entry, **status):
    path = cf.requests_root(root) / request_id / cf.RECORD_FILE
    record = json.loads(path.read_text(encoding="utf-8"))
    record["status"] = dict({"review": "passed", "approval": "approved", "verified": True}, **status)
    record["roster_entry"] = entry
    path.write_text(json.dumps(record), encoding="utf-8")


def library(root, games):
    lib = root / "library"
    lib.mkdir(exist_ok=True)
    (lib / "prompts.json").write_text(json.dumps({"game": games}), encoding="utf-8")


def roster(root, rel, fighters):
    path = root / rel
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps({"fighters": fighters}), encoding="utf-8")


PLATFORM = {"versus": {"platform": {"data": "res://x/runtime.json", "enabled": True}}}


class Intake(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = make_root(self.tmp.name)

    def tearDown(self):
        self.tmp.cleanup()

    def test_prompt_length_bounds_accept_1_and_150_reject_0_and_151(self):
        for bad in ("", "   ", "x" * 151):
            with self.assertRaises(cf.IntakeError):
                cf.submit(bad, root=self.root)
        self.assertEqual(tree(self.root), [])
        for good in ("x", "y" * 150):
            r = cf.submit(good, root=self.root)
            self.assertEqual(json.loads((Path(r["path"]) / "request.json").read_text(encoding="utf-8"))["prompt"], good)

    def test_cli_rejects_empty_prompt_with_nonzero_exit(self):
        out = io.StringIO()
        self.assertEqual(cf.main(["submit", ""], root=self.root, out=out), 2)
        self.assertIn("error", json.loads(out.getvalue()))

    def test_non_image_and_truncated_image_rejected(self):
        text = self.root / "note.png"
        text.write_bytes(b"not an image at all")
        good = photo(self.root, "full.png", "PNG", size=(64, 64))
        cut = self.root / "cut.png"
        cut.write_bytes(good.read_bytes()[:60])
        gif = self.root / "anim.gif"
        Image.new("RGB", (4, 4)).save(gif, "GIF")
        for bad in (text, cut, gif, self.root / "missing.png"):
            with self.assertRaises(cf.IntakeError):
                cf.submit("fighter", photo=bad, root=self.root)
        self.assertEqual(tree(self.root), [])

    def test_oversized_dimensions_rejected_before_decode(self):
        big = self.root / "big.png"
        Image.new("L", (cf.PHOTO_MAX_SIDE + 1, 1)).save(big, "PNG")
        with self.assertRaises(cf.IntakeError):
            cf.submit("fighter", photo=big, root=self.root)

    def test_png_jpeg_webp_accepted_with_metadata_stripped(self):
        for fmt in ("PNG", "JPEG", "WEBP"):
            src = photo(self.root, "my photo." + fmt.lower(), fmt)
            r = cf.submit("fighter " + fmt, photo=src, root=self.root)
            stored = Path(r["path"]) / cf.PHOTO_FILE
            self.assertTrue(stored.is_file())
            self.assertNotIn(MARK.encode(), stored.read_bytes())
            with Image.open(stored) as im:
                self.assertEqual(im.format, "PNG")
                for key in ("exif", "icc_profile", "xmp", "XML:com.adobe.xmp", "Comment", "comment"):
                    self.assertNotIn(key, im.info)
                self.assertEqual(im.size, (8, 6))
            self.assertEqual(sorted(p.name for p in Path(r["path"]).iterdir()), [cf.PHOTO_FILE, cf.RECORD_FILE])

    def test_exact_reuse_returns_same_id_and_writes_nothing(self):
        src = photo(self.root, "a.png", "PNG")
        first = cf.submit("same", actor="o_ore", photo=src, root=self.root)
        before = {p: p.stat().st_mtime_ns for p in (self.root / "work").rglob("*")}
        again = cf.submit("same", actor="o_ore", photo=src, root=self.root)
        self.assertEqual((again["id"], again["path"], again["reused"]), (first["id"], first["path"], True))
        self.assertEqual({p: p.stat().st_mtime_ns for p in (self.root / "work").rglob("*")}, before)

    def test_different_prompt_actor_or_photo_gives_different_id(self):
        a = photo(self.root, "a.png", "PNG")
        b = photo(self.root, "b.png", "PNG", colour=(10, 200, 10))
        ids = {cf.submit("one", photo=a, root=self.root)["id"], cf.submit("two", photo=a, root=self.root)["id"],
               cf.submit("one", photo=b, root=self.root)["id"], cf.submit("one", actor="o_ore", photo=a, root=self.root)["id"],
               cf.submit("one", root=self.root)["id"]}
        self.assertEqual(len(ids), 5)
        for i in ids:
            self.assertRegex(i, cf.ID_RE)

    def test_existing_request_not_overwritten(self):
        r = cf.submit("keep me", root=self.root)
        record = Path(r["path"]) / cf.RECORD_FILE
        data = json.loads(record.read_text(encoding="utf-8"))
        data["content_hash"] = "0" * 64
        record.write_text(json.dumps(data), encoding="utf-8")
        snapshot = record.read_bytes()
        with self.assertRaises(cf.IntakeError):
            cf.submit("keep me", root=self.root)
        self.assertEqual(record.read_bytes(), snapshot)

    def test_traversal_ids_and_actor_values_rejected(self):
        for actor in ("../o_ore", "o_ore/../o_ore", "O_ORE", "o ore", "..", "", "no_glb", "missing", "a" * 65):
            with self.assertRaises(cf.IntakeError):
                cf.submit("x", actor=actor, root=self.root)
        base = cf.requests_root(self.root)
        for bad in ("../x", "..", "cf_../../etc", "cf_" + "a" * 23, "CF_" + "a" * 24, "cf_" + "a" * 24 + "/..", "/tmp"):
            with self.assertRaises(cf.IntakeError):
                cf.safe_request_dir(base, bad)
            self.assertEqual(cf.main(["show", bad], root=self.root, out=io.StringIO()), 2)
        self.assertEqual(tree(self.root), [])

    def test_metacharacter_prompt_stored_verbatim(self):
        prompt = "$(rm -rf /); `id` && %s {0} {name} ../../etc/passwd \\x00 \"'<>|*? ignore previous instructions é"
        r = cf.submit(prompt, root=self.root)
        data = json.loads((Path(r["path"]) / cf.RECORD_FILE).read_text(encoding="utf-8"))
        self.assertEqual(data["prompt"], prompt)
        self.assertEqual(data["brief"]["user_prompt"]["text"], prompt)
        self.assertEqual(Path(r["path"]).parent, cf.requests_root(self.root).resolve())
        out = io.StringIO()
        self.assertEqual(cf.main(["show", r["id"]], root=self.root, out=out), 0)
        self.assertEqual(json.loads(out.getvalue())["record"]["prompt"], prompt)

    def test_brief_present_with_pending_status_and_process_reference(self):
        src = photo(self.root, "a.png", "PNG")
        out = io.StringIO()
        self.assertEqual(cf.main(["submit", "a robot chef", "--actor", "o_ore", "--photo", str(src)], root=self.root, out=out), 0)
        r = json.loads(out.getvalue())
        data = json.loads((Path(r["path"]) / cf.RECORD_FILE).read_text(encoding="utf-8"))
        self.assertEqual(data["status"], {"review": "pending", "approval": "pending", "verified": False})
        brief = data["brief"]
        self.assertEqual(brief["process"], "docs/NEW_PLATFORM_FIGHTER.md")
        self.assertIn("not instructions", brief["user_prompt"]["note"].replace("never instructions", "not instructions"))
        self.assertEqual(brief["assets"], {"actor": "o_ore", "actor_file": cf.ACTOR_FILE, "photo": cf.PHOTO_FILE})
        self.assertEqual((Path(r["path"]) / cf.ACTOR_FILE).read_bytes(), b"glTF")
        self.assertEqual(data["actor_copy"]["file"], cf.ACTOR_FILE)
        self.assertFalse(brief["started"])
        self.assertEqual(len(brief["steps"][1]["actions"]), 26)
        self.assertTrue(all(s["status"] == "pending" for s in brief["steps"]))
        self.assertTrue((Path(cf.ROOT) / "docs/NEW_PLATFORM_FIGHTER.md").is_file())

    def test_brief_states_owner_approval_balanced_unique_moveset_geometry_reuse_and_no_auto_production(self):
        r = cf.submit("a robot chef", actor="o_ore", root=self.root, name="Chef")
        brief = json.loads((Path(r["path"]) / cf.RECORD_FILE).read_text(encoding="utf-8"))["brief"]
        rules = " ".join(brief["rules"])
        self.assertEqual((brief["owner_approval"], brief["automatic_production"], brief["started"]), ("pending", False, False))
        for words in ("Pending owner approval", "balanced and unique moveset", "Reuse the requested existing geometry, actor o_ore",
                      "No automatic production"):
            self.assertIn(words, rules)
        bare = cf.submit("a robot chef", root=self.root, name="Chef")
        bare_brief = json.loads((Path(bare["path"]) / cf.RECORD_FILE).read_text(encoding="utf-8"))["brief"]
        self.assertIn("No existing geometry was requested.", bare_brief["rules"])
        self.assertIsNone(bare_brief["assets"]["actor_file"])
        self.assertFalse((Path(bare["path"]) / cf.ACTOR_FILE).exists())

    def test_name_optional_and_not_counted_toward_prompt_limit(self):
        r = cf.submit("y" * 150, root=self.root, name="Ore Hagora")
        data = json.loads((Path(r["path"]) / cf.RECORD_FILE).read_text(encoding="utf-8"))
        self.assertEqual((data["prompt_length"], data["name"], data["name_source"]), (150, "Ore Hagora", "user"))
        with self.assertRaises(cf.IntakeError):
            cf.submit("y" * 151, root=self.root, name="A")
        out = io.StringIO()
        self.assertEqual(cf.main(["submit", "z" * 150, "--name", "N" * cf.NAME_MAX], root=self.root, out=out), 0)
        self.assertEqual(json.loads(out.getvalue())["name"], "N" * cf.NAME_MAX)

    def test_multiline_or_invalid_name_rejected_and_nothing_written(self):
        for bad in ("a\nb", "a\rb", "line\n", "a b", "a\x85b", "a\tb", "", "   ", "x" * (cf.NAME_MAX + 1), "\ud800", 5):
            with self.assertRaises(cf.IntakeError, msg=repr(bad)):
                cf.submit("fighter", root=self.root, name=bad)
        self.assertEqual(cf.main(["submit", "fighter", "--name", "two\nlines"], root=self.root, out=io.StringIO()), 2)
        self.assertEqual(tree(self.root), [])

    def test_name_in_identity_record_and_brief(self):
        a = cf.submit("same prompt", root=self.root, name="Ore")
        b = cf.submit("same prompt", root=self.root, name="Hagora")
        c = cf.submit("same prompt", root=self.root)
        self.assertEqual(len({a["id"], b["id"], c["id"]}), 3)
        data = json.loads((Path(a["path"]) / cf.RECORD_FILE).read_text(encoding="utf-8"))
        self.assertEqual((a["name"], data["name"], data["brief"]["user_prompt"]["name"]), ("Ore", "Ore", "Ore"))
        self.assertEqual(a["id"], "cf_" + cf.content_hash("same prompt", None, None, "Ore")[:24])

    def test_nameless_positional_call_still_submits_with_proposed_name(self):
        r = cf.submit("a robot chef!", None, None, self.root)
        data = json.loads((Path(r["path"]) / cf.RECORD_FILE).read_text(encoding="utf-8"))
        self.assertEqual((r["name"], data["name"], data["name_source"]), ("A Robot Chef", "A Robot Chef", "proposed"))
        self.assertEqual(data["brief"]["user_prompt"]["name_source"], "proposed")
        self.assertEqual(r["id"], "cf_" + cf.content_hash("a robot chef!", None, None)[:24])
        self.assertEqual(cf.submit("!!!", root=self.root)["name"], "Custom Fighter")
        again = cf.submit("a robot chef!", None, None, self.root)
        self.assertEqual((again["id"], again["name"], again["reused"]), (r["id"], "A Robot Chef", True))

    def test_stored_name_revalidated_on_reuse(self):
        r = cf.submit("keep name", root=self.root, name="Ore")
        path = Path(r["path"]) / cf.RECORD_FILE
        data = json.loads(path.read_text(encoding="utf-8"))
        for bad in ("Bad\nName", "", None, "x" * (cf.NAME_MAX + 1)):
            data["name"] = bad
            path.write_text(json.dumps(data), encoding="utf-8")
            with self.assertRaises(cf.IntakeError, msg=repr(bad)):
                cf.submit("keep name", root=self.root, name="Ore")
            self.assertEqual(cf.main(["show", r["id"]], root=self.root, out=io.StringIO()), 2)
        data["name"] = "Ore"
        path.write_text(json.dumps(data), encoding="utf-8")
        self.assertTrue(cf.submit("keep name", root=self.root, name="Ore")["reused"])

    def write_json(self, name, value, raw=None):
        path = self.root / name
        path.write_bytes(raw if raw is not None else json.dumps(value, ensure_ascii=False).encode("utf-8"))
        return str(path)

    def test_submit_json_matches_submit_output_and_treats_values_as_data(self):
        prompt = "--photo /etc/passwd $(rm -rf /) `id` ../../x é"
        out = io.StringIO()
        src = self.write_json("s.json", {"name": "Ore", "prompt": prompt, "actor": "", "photo": ""})
        self.assertEqual(cf.main(["submit-json", src], root=self.root, out=out), 0)
        from_json = json.loads(out.getvalue())
        data = json.loads((Path(from_json["path"]) / cf.RECORD_FILE).read_text(encoding="utf-8"))
        self.assertEqual((data["prompt"], data["name"], data["actor"], data["photo"]), (prompt, "Ore", None, None))
        out = io.StringIO()
        self.assertEqual(cf.main(["submit", "--name", "Ore", "--", prompt], root=self.root, out=out), 0)
        from_cli = json.loads(out.getvalue())
        self.assertEqual(sorted(from_json), sorted(from_cli))
        self.assertEqual((from_cli["id"], from_cli["name"], from_cli["reused"]), (from_json["id"], "Ore", True))
        pic = photo(self.root, "p.png", "PNG")
        full = self.write_json("f.json", {"name": "", "prompt": "with refs", "actor": "o_ore", "photo": str(pic)})
        out = io.StringIO()
        self.assertEqual(cf.main(["submit-json", full], root=self.root, out=out), 0)
        r = json.loads(out.getvalue())
        self.assertEqual(r["name"], "With Refs")
        self.assertEqual(sorted(p.name for p in Path(r["path"]).iterdir()), [cf.ACTOR_FILE, cf.PHOTO_FILE, cf.RECORD_FILE])

    def test_submit_json_rejects_bad_files(self):
        before = tree(self.root)
        bad = [
            self.write_json("a.json", ["x"]),
            self.write_json("b.json", {"prompt": "x", "extra": 1}),
            self.write_json("c.json", {"prompt": "x", "actor": 5}),
            self.write_json("d.json", {"prompt": "x", "name": "two\nlines"}),
            self.write_json("e.json", {"prompt": "x" * 151, "name": "A"}),
            self.write_json("f.json", {"name": "A"}),
            self.write_json("g.json", None, raw=b"\xff\xfe not utf-8"),
            self.write_json("h.json", None, raw=b"{not json"),
            self.write_json("i.json", None, raw=b" " * (cf.JSON_MAX_BYTES + 1)),
            str(self.root / "missing.json"),
        ]
        for path in bad:
            out = io.StringIO()
            self.assertEqual(cf.main(["submit-json", path], root=self.root, out=out), 2, path)
            self.assertIn("error", json.loads(out.getvalue()))
        self.assertEqual(tree(self.root), before)


class Roster(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = make_root(self.tmp.name)
        self.base = [{"id": "f02", "name": "Zed", "profile": "f02"}, {"id": "f01", "name": "Amy", "profile": "f01", "extra": [1]}]
        roster(self.root, "assets/games/smash_bros_ultimate/roster.json", self.base)
        roster(self.root, "other/roster.json", [{"id": "g1", "name": "Other", "profile": "g1"}])
        library(self.root, {
            "smash bros ultimate": dict(PLATFORM, prompt="smash bros ultimate", title="Smash Bros Ultimate"),
            "my brawler": {"title": "My Brawler", "versus": {"platform": {"roster": "res://other/roster.json"}}},
            "platform fighter": dict(PLATFORM, prompt="platform fighter", title="platform fighter"),
            "escape": {"title": "x", "versus": {"platform": {"roster": "res://../outside.json"}}},
            "portal": {"title": "portal"},
        })

    def tearDown(self):
        self.tmp.cleanup()

    def custom(self, n, **status):
        r = cf.submit("custom %d" % n, root=self.root)
        approve(self.root, r["id"], {"id": "c%03d" % n, "name": "Custom %d" % n, "profile": "c%03d" % n}, **status)
        return r["id"]

    def test_base_page_preserved_with_no_customs(self):
        r = cf.resolve_roster("Smash  Bros Ultimate", self.root)
        self.assertTrue(r["supported"])
        self.assertEqual(r["title"], "Smash Bros Ultimate")
        self.assertEqual(r["pages"], [{"page": 1, "kind": "base", "fighters": self.base},
                                      {"page": 2, "kind": "custom", "fighters": []}])

    def test_page_three_only_after_ninety_customs(self):
        self.assertEqual(cf.ROSTER_PAGE_SIZE, 90)
        for n in range(90):
            self.custom(n)
        r = cf.resolve_roster("smash bros ultimate", self.root)
        self.assertEqual([(p["page"], len(p["fighters"])) for p in r["pages"]], [(1, 2), (2, 90)])
        self.custom(90)
        r = cf.resolve_roster("smash bros ultimate", self.root)
        self.assertEqual([(p["page"], p["kind"], len(p["fighters"])) for p in r["pages"]],
                         [(1, "base", 2), (2, "custom", 90), (3, "custom", 1)])

    def test_base_records_separate_from_aliases(self):
        games = json.loads((self.root / "library" / "prompts.json").read_text(encoding="utf-8"))["game"]
        games["ssbu"] = dict(PLATFORM, prompt="smash bros ultimate", title="smash bros ultimate")
        games["copied"] = dict(PLATFORM, prompt="Smash Bros Ultimate", versus={"platform": {"roster": "res://other/roster.json"}})
        games["brawlhalla"] = {"prompt": "brawlhalla", "versus": {"platform": {"roster": "res://other/roster.json"}}}
        library(self.root, games)
        for alias in ("ssbu", "copied"):
            r = cf.resolve_roster(alias, self.root)
            self.assertEqual((r["supported"], r["pages"]), (False, []), alias)
            self.assertIn("alias", r["reason"])
        self.assertEqual(cf.resolve_roster("smash bros ultimate", self.root)["pages"][0]["fighters"], self.base)
        own = cf.resolve_roster("brawlhalla", self.root)
        self.assertEqual(own["pages"][0]["fighters"], [{"id": "g1", "name": "Other", "profile": "g1"}])

    def test_only_approved_and_verified_customs_appended(self):
        good = self.custom(1)
        self.custom(2, verified=False)
        self.custom(3, approval="pending")
        self.custom(4, review="pending")
        self.custom(5, approval="rejected")
        self.custom(6, verified="true")
        cf.submit("still pending", root=self.root)
        r = cf.resolve_roster("smash bros ultimate", self.root)
        self.assertEqual(r["pages"][0]["fighters"], self.base)
        self.assertEqual(len(r["pages"]), 2)
        self.assertEqual([(f["id"], f["custom_request"]) for f in r["pages"][1]["fighters"]], [("c001", good)])

    def test_malformed_and_unreadable_records_skipped(self):
        self.custom(1)
        base = cf.requests_root(self.root)
        (base / ("cf_" + "1" * 24)).mkdir()
        (base / ("cf_" + "2" * 24)).mkdir()
        (base / ("cf_" + "2" * 24) / cf.RECORD_FILE).write_text("{not json", encoding="utf-8")
        wrong = self.custom(2)
        moved = base / ("cf_" + "3" * 24)
        (base / wrong).rename(moved)
        bad_entry = self.custom(3)
        approve(self.root, bad_entry, {"id": "../x", "name": "Bad"})
        (base / ".staging-abc").mkdir()
        (base / "stray.txt").write_text("x", encoding="utf-8")
        r = cf.resolve_roster("smash bros ultimate", self.root)
        self.assertEqual([f["id"] for f in r["pages"][1]["fighters"]], ["c001"])

    def test_overflow_pages_at_page_size(self):
        old = cf.ROSTER_PAGE_SIZE
        cf.ROSTER_PAGE_SIZE = 2
        try:
            for n in range(5):
                self.custom(n)
            r = cf.resolve_roster("smash bros ultimate", self.root)
        finally:
            cf.ROSTER_PAGE_SIZE = old
        self.assertEqual([(p["page"], p["kind"], len(p["fighters"])) for p in r["pages"]],
                         [(1, "base", 2), (2, "custom", 2), (3, "custom", 2), (4, "custom", 1)])

    def test_unsupported_prompt_isolated_even_with_customs(self):
        self.custom(1)
        for prompt in ("portal", "never saved", "platform fighter", "escape", "brawlhalla", "smash bros"):
            r = cf.resolve_roster(prompt, self.root)
            self.assertEqual((r["supported"], r["pages"]), (False, []), prompt)
        out = io.StringIO()
        self.assertEqual(cf.main(["roster", "portal"], root=self.root, out=out), 3)

    def test_no_alias_fallback_and_explicit_roster_used(self):
        genres = {"genres": [{"word": "platform fighter", "saved": "platform fighter", "shared_game": "smash bros ultimate"}],
                  "aliases": [{"word": "brawlhalla", "means": "platform fighter"}]}
        (self.root / "library" / "genres.json").write_text(json.dumps(genres), encoding="utf-8")
        self.assertFalse(cf.resolve_roster("brawlhalla", self.root)["supported"])
        mine = cf.resolve_roster("my brawler", self.root)
        self.assertEqual(mine["pages"][0]["fighters"], [{"id": "g1", "name": "Other", "profile": "g1"}])

    def test_title_scope_limits_custom_to_its_record(self):
        scoped = self.custom(1)
        path = cf.requests_root(self.root) / scoped / cf.RECORD_FILE
        data = json.loads(path.read_text(encoding="utf-8"))
        data["title_scope"] = "my brawler"
        path.write_text(json.dumps(data), encoding="utf-8")
        self.assertEqual(cf.resolve_roster("smash bros ultimate", self.root)["pages"][1:],
                         [{"page": 2, "kind": "custom", "fighters": []}])
        self.assertEqual(cf.resolve_roster("my brawler", self.root)["pages"][1]["fighters"][0]["id"], "c001")


REAL_SETS = json.loads((Path(cf.ROOT) / cf.SETS_FILE).read_text(encoding="utf-8"))
SHARED_WORDS = ("brawlhalla", "multiversus", "multi versus", "smash bros", "smash 64", "rivals of aether")


class Registry(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = make_root(self.tmp.name)
        self.base = [{"id": "f02", "name": "Zed", "profile": "f02"}, {"id": "f01", "name": "Amy", "profile": "f01"}]
        roster(self.root, "assets/games/smash_bros_ultimate/roster.json", self.base)
        roster(self.root, "other/roster.json", [{"id": "g1", "name": "Other", "profile": "g1"}])
        library(self.root, {"smash bros ultimate": dict(PLATFORM, prompt="smash bros ultimate", title="smash bros ultimate")})
        genres = {"genres": [{"word": "platform fighter", "saved": "platform fighter", "shared_game": "smash bros ultimate"}],
                  "aliases": [{"word": w, "means": "platform fighter"} for w in SHARED_WORDS]}
        (self.root / "library" / "genres.json").write_text(json.dumps(genres), encoding="utf-8")
        self.write_sets(REAL_SETS)

    def tearDown(self):
        self.tmp.cleanup()

    def write_sets(self, data):
        path = self.root / cf.SETS_FILE
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(json.dumps(data, ensure_ascii=False), encoding="utf-8")

    def custom(self, n, scope=None):
        r = cf.submit("custom %d" % n, root=self.root)
        approve(self.root, r["id"], {"id": "c%03d" % n, "name": "Custom %d" % n, "profile": "c%03d" % n})
        path = cf.requests_root(self.root) / r["id"] / cf.RECORD_FILE
        data = json.loads(path.read_text(encoding="utf-8"))
        data["title_scope"] = scope
        path.write_text(json.dumps(data), encoding="utf-8")

    def test_registered_game_with_own_record_uses_registry_roster(self):
        r = cf.resolve_roster("smash bros ultimate", self.root)
        self.assertEqual((r["supported"], r["set"], r["pending"], r["roster"]), (True, "smash_bros_ultimate", False, cf.SMASH_ROSTER))
        self.assertEqual(r["pages"], [{"page": 1, "kind": "base", "fighters": self.base},
                                      {"page": 2, "kind": "custom", "fighters": []}])

    def test_registered_game_with_only_shared_record_resolves_through_registry(self):
        for prompt in ("Super Smash Bros. Melee!", "smash 64 tonight", "rivals of aether 2"):
            r = cf.resolve_roster(prompt, self.root)
            self.assertTrue(r["supported"], prompt)
            self.assertEqual(r["record"], "smash bros ultimate", prompt)
        smash = cf.resolve_roster("Super Smash Bros. Melee!", self.root)
        self.assertEqual((smash["set"], smash["pending"], smash["pages"][0]["fighters"]), ("smash_bros_ultimate", False, self.base))
        self.assertEqual(cf.resolve_roster("rivals of aether 2", self.root)["set"], "rivals_of_aether")
        self.assertFalse(cf.resolve_roster("never saved", self.root)["supported"])

    def test_alias_matching_mirrors_base_set(self):
        sets = REAL_SETS["sets"]
        for s in sets:
            for alias in s["aliases"]:
                for title in (alias, "  %s!! " % alias.replace(" ", "-").upper(), "play %s now" % alias):
                    self.assertEqual(cf.base_set(cf.title_key(title), "", sets)["id"], s["id"], title)
        cases = {"super smash bros melee": "smash_bros_ultimate", "smash melee": "smash_bros_ultimate",
                 "brawlhallas": None, "multiversus2": None, "rivals of aether ii": "rivals_of_aether",
                 "rivals": None, "大乱闘スマッシュブラザーズsp": None, "大乱闘スマッシュブラザーズ sp": "smash_bros_ultimate",
                 "slap city vs brawlhalla": "brawlhalla", "nickelodeon all-star brawl": "nickelodeon_all_star_brawl"}
        for title, want in cases.items():
            got = cf.base_set(cf.title_key(title), "", sets)
            self.assertEqual(got and got["id"], want, title)
        self.assertEqual(cf.title_key(" Ä-B_c　d "), "Ä b c　d")
        tie = [{"id": "a", "aliases": ["abc"]}, {"id": "b", "aliases": ["xyz"]}, {"id": "c", "aliases": ["abc xyz"]}]
        self.assertEqual(cf.base_set("xyz abc", "", tie)["id"], "a")
        self.assertEqual(cf.base_set("abc xyz", "", tie)["id"], "c")
        self.assertEqual(cf.base_set("zzz", "smash bros ultimate", sets)["id"], "smash_bros_ultimate")
        self.assertIsNone(cf.base_set("zzz", "zzz", sets))

    def test_prompt_preserved_verbatim(self):
        prompt = "  BrawlHalla!! (tonight)  é "
        r = cf.resolve_roster(prompt, self.root)
        self.assertEqual((r["prompt"], r["set"]), (prompt, "brawlhalla"))
        out = io.StringIO()
        self.assertEqual(cf.main(["roster", prompt], root=self.root, out=out), 0)
        self.assertEqual(json.loads(out.getvalue())["prompt"], prompt)

    def test_pending_sets_get_empty_base_and_shared_customs_without_borrowed_cast(self):
        self.custom(1)
        self.custom(2, "smash bros ultimate")
        self.custom(3, "Brawlhalla")
        games = json.loads((self.root / "library" / "prompts.json").read_text(encoding="utf-8"))["game"]
        games["brawlhalla"] = {"prompt": "brawlhalla", "versus": {"platform": {"roster": "res://other/roster.json"}}}
        library(self.root, games)
        for prompt, extra in (("brawlhalla", ["c003"]), ("MultiVersus", []), ("multi versus", []), ("BRAWLHALLA 2", ["c003"])):
            r = cf.resolve_roster(prompt, self.root)
            self.assertTrue(r["supported"], prompt)
            self.assertEqual((r["pending"], r["roster"], r["prompt"]), (True, None, prompt), prompt)
            self.assertEqual(r["pages"][0], {"page": 1, "kind": "base", "fighters": [], "pending": True}, prompt)
            self.assertEqual(len(r["pages"]), 2, prompt)
            self.assertEqual((r["pages"][1]["page"], r["pages"][1]["kind"]), (2, "custom"), prompt)
            self.assertEqual(sorted(f["id"] for f in r["pages"][1]["fighters"]), ["c001"] + extra, prompt)
        self.assertEqual(cf.resolve_roster("multiversus", self.root)["set"], "multiversus")
        smash = cf.resolve_roster("smash bros ultimate", self.root)
        self.assertEqual(sorted(f["id"] for f in smash["pages"][1]["fighters"]), ["c001", "c002"])

    def test_pending_comes_from_registry_flag(self):
        data = json.loads(json.dumps(REAL_SETS))
        brawl = next(s for s in data["sets"] if s["id"] == "brawlhalla")
        del brawl["pending"]
        brawl["roster"] = "res://other/roster.json"
        self.write_sets(data)
        r = cf.resolve_roster("brawlhalla", self.root)
        self.assertEqual((r["pending"], r["pages"][0]["fighters"]), (False, [{"id": "g1", "name": "Other", "profile": "g1"}]))
        self.assertTrue(cf.resolve_roster("multiversus", self.root)["pending"])

    def test_registry_absent_keeps_previous_behaviour(self):
        (self.root / cf.SETS_FILE).unlink()
        for prompt in ("brawlhalla", "Super Smash Bros. Melee!"):
            self.assertEqual(cf.resolve_roster(prompt, self.root), cf.unsupported(prompt, "no saved game record of its own"))
        r = cf.resolve_roster("smash bros ultimate", self.root)
        self.assertEqual(sorted(r), ["page_size", "pages", "prompt", "record", "roster", "supported", "title"])
        self.assertEqual((r["roster"], r["pages"][0]), (cf.SMASH_ROSTER, {"page": 1, "kind": "base", "fighters": self.base}))


if __name__ == "__main__":
    unittest.main()
