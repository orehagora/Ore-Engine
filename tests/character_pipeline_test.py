"""Character pipeline tests. Providers and review verdicts are isolated fixtures."""
from pathlib import Path
from contextlib import nullcontext
import json
import shutil
import sys
import unittest
from types import SimpleNamespace
from unittest.mock import Mock, patch
from uuid import uuid4
from PIL import Image, ImageDraw

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"tools"))
import character_pipeline as cp
import character_review
import character_sheet
import character_registration as registration
import ore_judge_dispatch
from local_ai import character_hull as hull
from local_ai.character_skin import NAMES, PARENTS, glb_chunks, validated_binding

REPO=Path(__file__).resolve().parents[1]
EVIDENCE=REPO/"work/cinder-split"


class CharacterTests(unittest.TestCase):
    def setUp(self):
        self.root=REPO/f"character-test-{uuid4().hex[:12]}"
        self.root.mkdir()
        self.addCleanup(shutil.rmtree,self.root)
        mock=patch.object(cp,"ROOT",self.root)
        mock.start()
        self.addCleanup(mock.stop)
        self.row=dict(name="subject",origin="original",source="source.png")
        self.manifest=dict(title="test",characters=[self.row])
        self.folder=self.root/"work/character-planning"/cp.key("test","subject")
        self.paths={}
        for v in cp.VIEWS:
            source=Path(__file__).resolve().parents[1]/"assets/_build/cactus_creature/renders"/(v+".png")
            self.paths[v]=v+".png"
            shutil.copyfile(source,self.root/self.paths[v])
        shutil.copyfile(self.root/"front.png",self.root/"source.png")

    def run_stage(self,stage="plan"):
        return cp.run(stage,self.manifest)[0]

    def saved(self):
        self.row["views"]=self.paths
        outcome=self.run_stage()
        self.assertNotIn("pending",outcome)
        return outcome

    def approve_fixture(self):
        outcome=self.saved()
        plan={k:"fixture" for k in cp.FIELDS}
        plan.update(dimensions=[.6,1.5,.5],triangle_budget=1000,pose="front-side-left-top-nose-down")
        self.row.update(brief="brief.json",approval="approval.json")
        cp.write(self.root/"brief.json",plan)
        for k in ("owner","astra","phase"):
            (self.root/k).write_text("test fixture")
        cp.write(self.root/"approval.json",dict(packet=outcome["sha256"],brief=cp.digest(self.root/"brief.json"),
                 owner_review="owner",astra_review="astra",phase_approval="phase"))

    def test_saved_and_reopen(self):
        with patch.object(cp,"request_sheet") as generate:
            first=self.saved()
            del self.row["views"],self.row["source"]
            self.assertEqual(first,self.run_stage())
            generate.assert_not_called()

    def test_generate_only_once(self):
        def fixture(title,name,source,folder):
            cp.join([self.root/v for v in self.paths.values()],folder/"sheet.png")
            return {"provider":"fixture"}
        with patch.object(cp,"request_sheet",side_effect=fixture) as mock:
            a=self.run_stage()
            self.assertNotIn("pending",a)
            self.assertEqual(a,self.run_stage())
            self.assertEqual(mock.call_count,1)

    def test_refusal_is_terminal(self):
        def refused(*args,output,**kwargs):
            output.write_text("I can’t generate an exact model sheet.",encoding="utf-8")
            return 0
        flux=Mock()
        with patch.object(character_sheet,"dispatch",side_effect=refused) as mock,patch.dict(
                sys.modules,ore_picture=SimpleNamespace(generate=flux)):
            self.assertIn("can’t",self.run_stage()["pending"])
            self.assertIn("can’t",self.run_stage()["pending"])
            self.assertEqual(mock.call_count,1)
            flux.assert_not_called()
            self.saved()

    def test_missing_cli_before_dispatch(self):
        def flux(prompt,target,ref,**options):
            cp.join([self.root/v for v in self.paths.values()],target)
            return dict(prompt_id="test")
        with patch.object(character_sheet,"dispatch",side_effect=RuntimeError("Worker CLI was not found")),patch.dict(
                sys.modules,ore_picture=SimpleNamespace(generate=flux)):
            self.assertNotIn("pending",self.run_stage())
            self.assertEqual(cp.read(self.folder/"packet.json")["provenance"]["prompt_id"],"test")

    def test_no_cross_title(self):
        self.saved()
        self.manifest["title"]="TEST"
        self.row.pop("source")
        self.row.pop("views")
        self.assertIn("pending",self.run_stage())

    def test_ambiguous(self):
        for p in ("library/refs/test/subject","assets/games/test/characters/subject"):
            folder=self.root/p
            folder.mkdir(parents=True)
            shutil.copy(self.root/"source.png",folder/"reference.png")
        self.assertIn("Ambiguous",self.run_stage()["pending"])

    def test_missing_view(self):
        self.row["views"]={"front":"front.png"}
        self.assertIn("pending",self.run_stage())

    def test_duplicate_view(self):
        self.row["views"]=dict(self.paths,side="front.png")
        self.assertIn("Duplicate",self.run_stage()["pending"])

    def test_blank(self):
        Image.new("RGBA",(160,160)).save(self.root/"top.png")
        self.row["views"]=self.paths
        self.assertIn("Blank",self.run_stage()["pending"])

    def test_escape(self):
        self.row["source"]="../source.png"
        self.assertIn("pending",self.run_stage())

    def test_missing_approval(self):
        self.saved()
        with patch.object(cp,"reconstruct") as worker:
            self.assertIn("pending",self.run_stage("model"))
            worker.assert_not_called()

    def test_stale_brief(self):
        self.approve_fixture()
        with (self.root/"brief.json").open("a") as out:
            out.write(" ")
        self.assertIn("approval",self.run_stage("model")["pending"])

    def test_stale_source(self):
        self.approve_fixture()
        shutil.copy(self.root/"top.png",self.root/"source.png")
        self.assertIn("Changed source",self.run_stage("model")["pending"])

    def revision_fixture(self, *, isolate_assembly=True):
        if isolate_assembly:
            checker = patch.object(cp, "validate_assembly")
            checker.start()
            self.addCleanup(checker.stop)
        legacy=self.saved()
        historical={p.name:p.read_bytes() for p in self.folder.glob("*") if p.is_file()}
        folder=self.root/"revision"
        folder.mkdir()
        mapping=dict(source="source.png")
        for view, registered in zip(cp.VIEWS, cp.REGISTER_KEYS):
            path=folder/(view+".json")
            shutil.copyfile(EVIDENCE/f"sentinel-revision/neutral-{registered}.geometry.json",path)
            mapping[view]=cp.relative(path)
        sheet=Image.new("RGBA",(2172,724))
        for i,view in enumerate(cp.VIEWS):
            sheet.paste(cp.image(self.root/self.paths[view]).resize((724,724)),(i*724,0))
        sheet.save(folder/"sheet.png")
        register=cp.read(EVIDENCE/"plates-sentinel/register.json")
        register["canonical_packet"]="numerical.json"
        cp.write(folder/"register.json",register)
        shutil.copyfile(EVIDENCE/"sentinel-v4-packet.json",folder/"numerical.json")
        mapping.update(sheet="revision/sheet.png",geometry="revision/geometry.json",
                       surface_map="revision/surface-map.json")
        faces=[[0,2,1],[0,1,3],[0,3,2],[1,2,3]]
        cp.write(folder/"geometry.json",dict(vertices=[[0,0,0],[.6,0,0],[0,1.5,0],[0,0,.5]],faces=faces,
                 paint=[dict(patch="fixture",pixels=[[4,4],[7,4],[4,7]]) for _ in faces]))
        cp.write(folder/"surface-map.json",dict(source_dimensions_px=list(cp.image(self.root/"source.png").size),
                 patches=[dict(id="fixture",source="../source.png",receipt="receipt.json",kind="surface",
                               source_polygon_px=[[3,3],[8,3],[3,8]],padding_px=4,tile_size_px=[14,14],
                               subtract_source_polygons=[])]))
        cp.write(folder/"receipt.json",dict(job="fixture"))
        cp.write(folder/"assembly.json", {})
        packet=folder/"packet.json"
        inputs={p:cp.digest(self.root/p) for p in (*mapping.values(),"revision/receipt.json",
                                                 "revision/register.json","revision/numerical.json","revision/assembly.json")}
        cp.write(packet,dict(version=1,title="test",name="subject",origin="original",
                             predecessor=legacy["sha256"],mapping=mapping,inputs=inputs,
                             registration="revision/register.json",assembly="revision/assembly.json"))
        self.row.pop("views")
        self.row["revision"]=dict(path=cp.relative(packet),sha256=cp.digest(packet))
        return legacy,historical

    def reseal_revision(self, path, record):
        cp.write(self.root/path,record)
        packet=self.root/"revision/packet.json"
        revision=cp.read(packet)
        revision["inputs"][path]=cp.digest(self.root/path)
        cp.write(packet,revision)
        self.row["revision"]["sha256"]=cp.digest(packet)
        self.approve_revision_fixture()

    def test_registered_capture_keeps_witnesses_through_both_stages(self):
        self.revision_fixture()
        self.approve_revision_fixture()
        rendered=[]
        original={v:cp.digest(self.root/f"revision/{v}.json") for v in cp.VIEWS}

        def renderer(command, **options):
            scene,out=command[-3],command[-1]
            self.assertTrue(scene.name.endswith("-scene.json"))
            self.assertFalse(out.exists())
            camera=cp.read(scene)["cam"]
            observed={v:cp.digest(scene.parent/f"{v}.json") for v in cp.VIEWS}
            self.assertEqual(observed,original)
            if "-registered-" in scene.name:
                self.assertEqual(command[4], "room-registered")
                self.assertEqual(camera["mode"], "registered_raw")
                self.assertEqual(camera["projection"], "orthographic")
                self.assertEqual(camera["px_per_m"], 300)
                self.assertEqual(camera["frame_px"], [724,724])
                frame=Image.new("RGBA",(724,724))
                frame.putpixel((362,362),(255,255,255,255))
                frame.save(out)
            else:
                self.assertEqual(command[4], "room")
                self.assertIn("fov",camera)
                Image.new("RGB",(480,356)).save(out)
            rendered.append(scene.name)

        def reconstruct(folder,stage,plan,*,registered):
            with patch.object(hull.subprocess,"run",side_effect=renderer), patch.object(
                    hull,"calibrated_shell",return_value=self.root/"fixture.exe"):
                hull.build(folder,stage,hull.np.array(plan["dimensions"]),plan["triangle_budget"],
                           registered=registered)

        with patch.object(cp,"reconstruct",side_effect=reconstruct), patch(
                "character_review.review",side_effect=self.fixture_review):
            result=self.run_stage("model")
            self.assertIn("candidate",result,result)
        expected=[f"{stage}-{v}-scene.json" for stage in ("solid","model")
                  for v in (*cp.VIEWS,"turn",*(f"registered-{v}" for v in cp.VIEWS))]
        self.assertEqual(rendered,expected)
        folder=(self.root/result["candidate"]["model"]).parent
        for v in cp.VIEWS:
            self.assertEqual(cp.digest(folder/f"{v}.json"),original[v])
            self.assertEqual(cp.image(folder/f"model-registered-{v}.png").size,(724,724))
        self.assertEqual(cp.read(folder/"model-registered-side-scene.json")["cam"]["eye"],[4,.95,0])
        top=cp.read(folder/"model-registered-top-scene.json")["cam"]
        self.assertEqual((top["eye"],top["target"],top["up"]),([0,4,0],[0,0,0],[0,0,-1]))
        self.assertEqual(cp.image(folder/"model-turn.png").size,(360,246))
        receipt=cp.read(folder/"model-registered-capture.json")
        self.assertEqual(receipt,character_review.registered_evidence(folder,"model"))
        native=folder/"model-registered-side.png"
        with native.open("ab") as stream:
            stream.write(b"changed")
        with patch.object(character_review,"review") as review:
            self.assertIn("changed calibrated registered capture",self.run_stage("model")["pending"])
            review.assert_not_called()

    def test_reviewed_contacts_reach_preflight_construction_and_cache(self):
        _, historical = self.revision_fixture()
        np = hull.np
        a = hull.trimesh.creation.box()
        b = a.copy()
        b.apply_translation([1, 0, 0])
        mesh = hull.trimesh.util.concatenate([a, b])
        mesh.apply_translation([-.5, .5, 0])
        contact = dict(components=["fixed", "moving"], bounds_tyn=[[0, 0], [0, 1], [-.5, .5]])
        geometry = dict(vertices=mesh.vertices.tolist(), faces=mesh.faces.tolist(),
                        components={"fixed": list(range(12)), "moving": list(range(12, 24))},
                        interfaces=[], paint=[dict(patch="fixture", pixels=[[4,4],[7,4],[4,7]])]*24)
        path = "revision/geometry.json"
        self.reseal_revision(path, geometry)
        brief = self.root/"brief.json"
        cp.write(brief, dict(cp.read(brief), dimensions=[2, 1, 1]))
        (self.root/"signed.json").write_bytes(brief.read_bytes())
        cp.write(self.root/"signed.json", dict(cp.read(brief), triangle_budget=None, run="fixture"))
        approval_path = self.root/"approval.json"
        approval = dict(cp.read(approval_path), brief=cp.digest(brief))
        for field in cp.REVIEWS:
            review = self.root/field
            cp.write(review, dict(cp.read(review), brief=cp.digest(brief)))
            approval["review_sha256"][field] = cp.digest(review)
        cp.write(approval_path, approval)
        revision = cp.read(self.root/"revision/packet.json")
        contract = dict(revision=self.row["revision"]["sha256"], brief=cp.digest(brief),
                        geometry=cp.digest(self.root/path), accepted_contacts={"accepted": [contact]},
                        surface_map=revision["inputs"][revision["mapping"]["surface_map"]],
                        continuations={})
        witnesses = {name: (self.root/name).read_bytes() for name in revision["inputs"]}
        observed = []

        def worker(command, **options):
            stage = command[4] if command[1] == "-B" else command[3]
            expected = command[command.index("--geometry-sha256") + 1]
            if stage == "validate":
                geometry_path, surface_map, source = map(Path, command[-3:])
            else:
                folder = Path(command[2])
                geometry_path = Path(command[command.index("--geometry") + 1])
                surface_map, source = folder/"surface_map.json", folder/"source.png"
                self.assertEqual((folder/"geometry.json").read_bytes(), witnesses[path])
            observed.append((stage, geometry_path.read_bytes()))
            try:
                if stage == "validate":
                    hull.validate_registered(geometry_path, surface_map, source, np.array([2,1,1]),
                                             1000, geometry_hash=expected)
                else:
                    hull.build(folder, stage, np.array([2,1,1]), 1000,
                               registered=True, geometry=geometry_path, geometry_hash=expected)
            except ValueError as error:
                if stage != "validate":
                    options["stdout"].write(str(error))
                return SimpleNamespace(returncode=1, stderr=str(error))
            return SimpleNamespace(returncode=0, stderr="")

        def evaluated(title, name, folder, source, stage, **options):
            (folder/(stage+"-verdict.json")).touch()
            return {"geometry": 9, "paint": 9}

        with (
            patch.object(cp, "SENTINEL", ("test", "subject")),
            patch.object(cp, "SENTINEL_AUTHORITY", "signed.json"),
            patch.object(cp, "sentinel_contract", return_value=contract),
            patch.object(cp, "validate_diagnostics"),
            patch.object(cp, "validate_sentinel_allocation"),
            patch.object(cp, "validate_sentinel_review"),
            patch.object(cp.subprocess, "run", side_effect=worker),
            patch.object(hull, "capture"),
            patch.object(cp, "evaluate", side_effect=evaluated),
        ):
            contract["accepted_contacts"] = {}
            self.assertIn("Excluded component", self.run_stage("model")["pending"])
            contract["accepted_contacts"] = {"accepted": [contact]}
            observed.clear()
            result = self.run_stage("model")
            self.assertIn("candidate", result, result)
            self.assertEqual([stage for stage, _ in observed],
                             ["validate", "validate", "solid", "validate", "model", "validate"])
            effective = observed[0][1]
            self.assertTrue(all(raw == effective for _, raw in observed))
            self.assertEqual(json.loads(effective), dict(geometry, interfaces=[contact]))
            observed.clear()
            self.assertEqual(self.run_stage("model"), result)
            self.assertEqual(observed, [("validate", effective)]*4)
            folder = (self.root/result["candidate"]["model"]).parent
            staged = folder/"effective-geometry.json"
            expected = cp.digest(staged)
            staged.write_bytes(witnesses[path])
            self.assertIn("changed effective registered geometry", self.run_stage("model")["pending"])
            for stage in ("solid", "model"):
                with self.assertRaisesRegex(ValueError, "Changed effective registered geometry"):
                    hull.build(folder, stage, np.array([2,1,1]), 1000, registered=True,
                               geometry=staged, geometry_hash=expected)
                with self.assertRaisesRegex(ValueError, "Excluded component"):
                    hull.build(folder, stage, np.array([2,1,1]), 1000, registered=True, geometry=staged)
            staged.write_bytes(effective)
            (self.root/path).write_bytes(witnesses[path] + b" ")
            self.assertIn("Changed or noncanonical revision input", self.run_stage("model")["pending"])
            (self.root/path).write_bytes(witnesses[path])

        for name, raw in witnesses.items():
            self.assertEqual((self.root/name).read_bytes(), raw)
        for name, raw in historical.items():
            self.assertEqual((self.folder/name).read_bytes(), raw)

    def test_native_frame_rejects_missing_or_perspective_output(self):
        output=self.root/"existing.png"
        original=b"retained"
        output.write_bytes(original)
        scene=self.root/"scene.json"
        cp.write(scene,{})
        camera=dict(frame_px=[724,724])
        def perspective(command, **options):
            Image.new("RGBA",(480,356)).save(command[-1])
        for renderer,error in ((lambda *args, **options: None,FileNotFoundError),
                               (perspective,ValueError)):
            with patch.object(hull.subprocess,"run",side_effect=renderer):
                with self.assertRaises(error):
                    hull.native_frame("fixture",self.root,scene,output,camera=camera)
            self.assertEqual(output.read_bytes(),original)
            self.assertEqual(list(self.root.glob(".capture-*.png")),[])
        with patch.object(hull,"ROOT",self.root):
            with self.assertRaisesRegex(ValueError,"Calibrated registered Ore executable"):
                hull.calibrated_shell()

    def test_native_f5_independent_calibration_and_glb(self):
        binary_dir=REPO/"engine/build_f5_99721-185446/direct"
        fixture=EVIDENCE/"native-f5-99721-185446/calibration"
        if not all((binary_dir/name).is_file() for name in character_review.F5_BINARIES):
            self.skipTest("Isolated F5 executable pair unavailable")
        shell=hull.calibrated_shell()
        data=self.root/"data"
        (data/"library").mkdir(parents=True)
        for view,native in zip(cp.VIEWS,("front","profile","overhead")):
            scene=fixture/(native+".json")
            camera=cp.read(scene)["cam"]
            replay=self.root/(native+"-replay.png")
            hull.native_frame(shell,data,scene,replay,camera=camera)
            self.assertEqual(cp.image(replay).tobytes(),cp.image(fixture/(native+".png")).tobytes())
            witness=dict(camera=dict(camera,roll_degrees=0))
            for key in ("eye","target","up"):
                x,y,z=camera[key]
                witness["camera"][key]=[-x,y,z]
            cp.write(self.root/(view+".json"),witness)
            print(f"F5 {native} calibration pixel match, PNG SHA-256 {cp.digest(replay)}",flush=True)

        size=hull.np.array([.6,1.5,.5])
        mesh=hull.trimesh.creation.box(extents=size)
        mesh.apply_translation([0,.75,0])
        mesh.metadata["solid_faces"]=[list(range(len(mesh.faces)))]
        mesh.visual=hull.trimesh.visual.TextureVisuals(
            uv=hull.np.full((len(mesh.vertices),2),.5),image=Image.new("RGB",(4,4),"#8aabc4"))
        hull.capture(mesh,self.root,"solid",size,registered=True)
        receipt=cp.read(self.root/"solid-registered-capture.json")
        self.assertEqual(receipt,character_review.registered_evidence(self.root,"solid"))
        for name,value in receipt["hashes"].items():
            print(f"F5 independent GLB {name} SHA-256 {value}",flush=True)

    def test_registered_eligible_hip_inherits_parent_exclusions(self):
        self.revision_fixture()
        source,surface=self.root/"source.png",self.root/"revision/surface-map.json"
        mesh,_=hull.registered_inputs(self.root/"revision/geometry.json",hull.np.array([.6,1.5,.5]),1000)
        record=cp.read(surface)
        parent=record["patches"][0]
        subpatch="distinct_eligible_skin_patch"
        parent.update(id="hip-minus-face", subtract_source_polygons=["mask"])
        parent[subpatch]=dict(source_polygon_px=[[4,4],[7,4],[4,7]])
        record["patches"].append(dict(id="mask",kind="aperture",tile_size_px=[10,10],
                                      source_polygon_px=[[5,5],[6,5],[5,6]]))
        cp.write(surface,record)
        def paint(points, patch="hip-minus-face"):
            return hull.registered_paint(mesh,[dict(patch=patch,subpatch=subpatch,pixels=points)]*4,
                                         surface,source,render=True)
        _,mapping,_=paint([[4,4],[4.9,4],[4,4.9]])
        self.assertEqual(mapping["hip-minus-face/"+subpatch]["parent"],"hip-minus-face")
        for points in ([[3.5,4],[4.9,4],[4,4.9]],[[4,4],[7,4],[4,7]]):
            with self.assertRaisesRegex(ValueError,"source island or an exclusion"):
                paint(points)
        with self.assertRaisesRegex(ValueError,"Aperture evidence"):
            paint([[4,4],[4.9,4],[4,4.9]],patch="mask")

    def test_invalid_registered_geometry_and_paint_fail_preflight(self):
        self.revision_fixture()
        geometry="revision/geometry.json"
        surface="revision/surface-map.json"
        baseline=cp.read(self.root/geometry)
        for field,value,message in (
                ("faces",[[0,2,8],*baseline["faces"][1:]],"Invalid registered vertices"),
                ("faces",[[0,1,2],*baseline["faces"][1:]],"closed winding"),
                ("vertices",[[0,0,0],[.7,0,0],*baseline["vertices"][2:]],"dimensions"),
                ("paint",[dict(patch="missing",pixels=[])]+baseline["paint"][1:],"Unknown registered patch"),
                ("paint",[dict(patch="fixture",pixels=[[4,4],[7,4],[float("nan"),7]])]+baseline["paint"][1:],
                 "Invalid triangle source coordinates"),
                ("paint",[dict(patch="fixture",pixels=[[4,4],[7,4],[8,7]])]+baseline["paint"][1:],
                 "Triangle crosses")):
            with self.subTest(message=message):
                self.reseal_revision(geometry,dict(baseline,**{field:value}))
                self.assertIn(message,self.run_stage("validate")["pending"])
        self.reseal_revision(geometry,baseline)
        record=cp.read(self.root/surface)
        record["patches"][0]["kind"]="aperture"
        self.reseal_revision(surface,record)
        self.assertIn("Aperture evidence",self.run_stage("validate")["pending"])

    def test_registered_vectors_are_checked_against_bound_evidence(self):
        self.revision_fixture()
        front="revision/front.json"
        baseline=cp.read(self.root/front)
        for field,value,message in (
                ("camera",dict(baseline["camera"],up=[0,-1,0]),"camera"),
                ("camera",dict(baseline["camera"],frame_px=[720,724]),"camera"),
                ("depth_station_loops_max_n_then_min_n",{},"station loops"),
                ("bore_profiles",dict(baseline["bore_profiles"],**{"+T":{}}),"bore profiles")):
            with self.subTest(field=field):
                self.reseal_revision(front,dict(baseline,**{field:value}))
                self.assertIn(message,self.run_stage("plan")["pending"])
        poisoned=cp.read(EVIDENCE/"sentinel-revision/neutral-front.geometry.json")
        poisoned["depth_station_loops_max_n_then_min_n"]["helmet"][0][0][0]=float("inf")
        self.reseal_revision(front,poisoned)
        self.assertIn("station loops",self.run_stage("plan")["pending"])
        self.reseal_revision(front,baseline)
        packet=self.root/"revision/packet.json"
        revision=cp.read(packet)
        sheet=self.root/"revision/sheet.png"
        cp.image(sheet).resize((2170,724)).save(sheet)
        revision["inputs"]["revision/sheet.png"]=cp.digest(sheet)
        cp.write(packet,revision)
        self.row["revision"]["sha256"]=cp.digest(packet)
        self.assertIn("three 724 x 724 panels",self.run_stage("plan")["pending"])
        del revision["inputs"]["revision/numerical.json"]
        cp.write(packet,revision)
        self.row["revision"]["sha256"]=cp.digest(packet)
        self.assertIn("numerical packet digest",self.run_stage("plan")["pending"])

    def test_sentinel_authority_rejects_consistent_replacements(self):
        with patch.object(cp,"ROOT",REPO):
            draft=cp.read(EVIDENCE/"sentinel-revision/registered-cec38d85/revision-draft.json")
            brief=cp.read(EVIDENCE/"sentinel-character-brief-v4.json")
            predecessor=REPO/brief["reference_authority"]["historical_packet"]
            historical=cp.read(predecessor)["identity"]
            cp.verify_sentinel_authority(draft,historical,predecessor)
            for evidence in (cp.SENTINEL_AUTHORITY, brief["verification"]["pose_register"],
                             brief["reference_authority"]["source_receipt"],brief["uv"]["map"],
                             "work/cinder-split/sentinel-v4-packet.json"):
                with self.subTest(evidence=evidence):
                    changed=dict(draft,inputs=dict(draft["inputs"],**{evidence:"0"*64}))
                    with self.assertRaisesRegex(cp.Pending,"authority|approved Sentinel evidence"):
                        cp.verify_sentinel_authority(changed,historical,predecessor)
            changed=dict(draft,mapping=dict(draft["mapping"],source=draft["mapping"]["front"]))
            with self.assertRaisesRegex(cp.Pending,"historical appearance"):
                cp.verify_sentinel_authority(changed,historical,predecessor)

    def approve_revision_fixture(self):
        plan={k:"fixture" for k in cp.FIELDS}
        plan.update(dimensions=[.6,1.5,.5],triangle_budget=1000,pose="front-side-left-top-nose-down")
        self.row.update(brief="brief.json",approval="approval.json")
        cp.write(self.root/"brief.json",plan)
        review_hashes={}
        selected=cp.read(self.root/self.row["revision"]["path"])
        for key,scope in zip(cp.REVIEWS,("design","reconstruction","phase-release")):
            evidence=self.root/key
            cp.write(evidence,dict(title="test",name="subject",revision=self.row["revision"]["sha256"],
                     brief=cp.digest(self.root/"brief.json"),geometry=selected["inputs"][selected["mapping"]["geometry"]],
                     raster=selected["inputs"][selected["mapping"]["sheet"]], pose=plan["pose"],
                     triangle_budget=plan["triangle_budget"],scope=scope,role=key,decision="approve",
                     observations="Isolated approval parser fixture."))
            review_hashes[key]=cp.digest(evidence)
        cp.write(self.root/"approval.json",dict(
            packet=self.row["revision"]["sha256"],brief=cp.digest(self.root/"brief.json"),
            review_sha256=review_hashes,**{k:k for k in cp.REVIEWS}))

    def test_explicit_revision_selection(self):
        legacy,historical=self.revision_fixture()
        with patch.object(cp,"request_sheet") as generation:
            prepared=self.run_stage()
            self.assertEqual(prepared["packet"],"revision/packet.json")
            self.assertEqual(prepared["sheet"],"revision/sheet.png")
            self.assertIn("Awaiting",self.run_stage("validate")["pending"])
            self.approve_revision_fixture()
            validated=self.run_stage("validate")
            self.assertEqual(validated["sha256"],prepared["sha256"])
            with patch.object(cp,"reconstruct",side_effect=cp.Pending("fixture stops before reconstruction")) as worker:
                self.assertIn("fixture stops",self.run_stage("model")["pending"])
                self.assertEqual(worker.call_args.args[1],"solid")
                self.assertTrue(worker.call_args.kwargs["registered"])
                self.assertEqual((worker.call_args.args[0]/"geometry.json").read_bytes(),
                                 (self.root/"revision/geometry.json").read_bytes())
            del self.row["revision"],self.row["source"]
            self.assertEqual(self.run_stage(),legacy)
            for path,contents in historical.items():
                self.assertEqual((self.folder/path).read_bytes(),contents)
            generation.assert_not_called()

    def test_revision_conflicts_and_stale_evidence(self):
        self.revision_fixture()
        self.approve_revision_fixture()
        with patch.object(cp,"request_sheet") as generation,patch.object(cp,"reconstruct") as worker:
            self.row["views"]=self.paths
            for stage in ("plan","validate","model"):
                self.assertIn("Conflicting revision views",self.run_stage(stage)["pending"])
            self.row.pop("views")
            for path,message,stage in (
                ("revision/packet.json","Changed revision packet","plan"),
                ("revision/front.json","Changed or noncanonical revision input","plan"),
                ("revision/surface-map.json","Changed or noncanonical revision input","validate"),
                (cp.relative(self.folder/"packet.json"),"Changed historical predecessor","model"),
                (cp.relative(self.folder/"front.png"),"Changed reference","model"),
                ("brief.json","approval evidence","validate"),
                ("astra_review","changed review digest","model"),
            ):
                with self.subTest(path=path):
                    target=self.root/path
                    contents=target.read_bytes()
                    target.write_bytes(contents+b" ")
                    self.assertIn(message,self.run_stage(stage)["pending"])
                    target.write_bytes(contents)
            for field in cp.REVIEWS:
                with self.subTest(approval=field):
                    approval=self.root/"approval.json"
                    record=cp.read(approval)
                    missing=dict(record)
                    del missing[field]
                    cp.write(approval,missing)
                    self.assertIn("approval evidence",self.run_stage("model")["pending"])
                    cp.write(approval,record)
            self.assertNotIn("pending",self.run_stage("validate"))
            generation.assert_not_called()
            worker.assert_not_called()

    def test_view_tampering(self):
        self.approve_fixture()
        shutil.copy(self.root/"top.png",self.folder/"side.png")
        self.assertIn("Changed reference",self.run_stage("model")["pending"])

    def test_blockout_rejected(self):
        self.approve_fixture()
        with patch.object(cp,"reconstruct") as worker,patch.object(cp,"evaluate",side_effect=cp.Pending("below 8")):
            self.assertIn("below 8",self.run_stage("model")["pending"])
            self.assertEqual([c.args[1] for c in worker.call_args_list],["solid"])

    def test_order_and_cache(self):
        self.approve_fixture()
        def capture(folder,stage,plan):
            for view in (*cp.VIEWS,"turn"):
                shutil.copy(self.root/"front.png",folder/(stage+"-"+view+".png"))
            for suffix in (".json",".glb"):
                (folder/(stage+suffix)).write_bytes(b"fixture")
            for f in ("atlas.png","mapping.json","locked.npz"):
                (folder/f).write_bytes(b"fixture")
        with patch.object(cp,"reconstruct",side_effect=capture) as worker,patch("character_review.review",side_effect=self.fixture_review):
            a=self.run_stage("model")
            self.assertIn("candidate",a)
            self.assertEqual(a,self.run_stage("model"))
            self.assertEqual([c.args[1] for c in worker.call_args_list],["solid","model"])
            verdict=(self.root/a["candidate"]["model"]).with_name("solid-verdict.json")
            retained=cp.read(verdict)
            for score in (float("nan"),11):
                cp.write(verdict,dict(retained,score=dict(retained["score"],geometry=score)))
                self.assertIn("Invalid character review score",self.run_stage("model")["pending"])
            cp.write(verdict,retained)
            (self.root/a["candidate"]["model"]).write_bytes(b"changed")
            self.assertIn("pending",self.run_stage("model"))

    @staticmethod
    def fixture_review(folder, stage, *args):
        score=dict(geometry=9,paint=0 if stage=="solid" else 9,observations="Fixture score.")
        cp.write(folder/(stage+"-review.txt"),score)
        return score

    def test_approval_dispositions_and_review_separation(self):
        self.revision_fixture()
        self.approve_revision_fixture()
        self.assertNotIn("pending",self.run_stage("validate"))
        path=self.root/"approval.json"
        for alteration in ({"decision":"hold"},{"scope":"phase-release"},{"revision":"0"*64},
                           {"geometry":"0"*64},{"raster":"0"*64},{"observations":""}):
            with self.subTest(alteration=alteration):
                self.approve_revision_fixture()
                astra=self.root/"astra_review"
                cp.write(astra,dict(cp.read(astra),**alteration))
                approval=cp.read(path)
                approval["review_sha256"]["astra_review"]=cp.digest(astra)
                cp.write(path,approval)
                self.assertIn("Inapplicable",self.run_stage("validate")["pending"])
        self.approve_revision_fixture()
        approval=cp.read(path)
        approval["astra_review"]=approval["owner_review"]
        approval["review_sha256"]["astra_review"]=approval["review_sha256"]["owner_review"]
        cp.write(path,approval)
        self.assertIn("separate",self.run_stage("validate")["pending"])

    def test_sole_correction_preserves_measurements_and_physical_n(self):
        folder=EVIDENCE/"sentinel-revision"
        saved=folder/"registered-cec38d85"
        register=cp.read(EVIDENCE/"plates-sentinel/register.json")
        numerical=cp.read(EVIDENCE/"sentinel-v4-packet.json")
        records=[cp.read(folder/f"neutral-{v}.geometry.json") for v in cp.REGISTER_KEYS]
        projected=[cp.read(saved/f"{v}-sole-datum.json") for v in cp.REGISTER_KEYS]
        cameras=[register["cameras"][v] for v in cp.REGISTER_KEYS]
        loops,_,_=registration.station_data(register,numerical)
        overlay=cp.read(saved/"sole-datum.json")
        adjusted=registration.corrected_stations(loops,records,cameras,overlay,projected)
        self.assertEqual(adjusted["image_left_foot"][0][6][1],0)
        self.assertGreater(loops["image_left_foot"][0][6][1],0)
        overlay["changed"][0]["station"]=1
        with self.assertRaisesRegex(ValueError,"physical N"):
            registration.corrected_stations(loops,records,cameras,overlay,projected)

    def test_unrelated_geometry_rejected_with_retained_witnesses(self):
        self.revision_fixture(isolate_assembly=False)
        revision=cp.read(self.root/"revision/packet.json")
        assembly={k:revision["inputs"][revision["mapping"][k]]
                  for k in ("geometry","sheet","surface_map")}
        register=cp.read(self.root/"revision/register.json")
        assembly.update(panel_order=list(cp.VIEWS),cameras=[register["cameras"][k] for k in cp.REGISTER_KEYS],
                        interfaces=[],channels={},surfaces={})
        geometry=cp.read(self.root/"revision/geometry.json")
        geometry.update(components={"box":[0,1,2,3]},surfaces=["box"]*4,interfaces=[])
        self.reseal_revision("revision/geometry.json",geometry)
        assembly["geometry"]=cp.digest(self.root/"revision/geometry.json")
        assembly["surfaces"]["box"]=dict(component="box",patch="fixture",bounds_tyn=[[-1,1],[0,2],[-1,1]])
        self.reseal_revision("revision/assembly.json",assembly)
        self.assertIn("all registered stations",self.run_stage("plan")["pending"])

    def test_comparison_panels_follow_geometry_and_registered_order(self):
        vertices=[[0,0,0],[.5,0,0],[0,.8,0],[0,0,.3]]
        faces=[[0,2,1],[0,1,3],[0,3,2],[1,2,3]]
        cameras=[dict(target=[0,0,0],frame_px=[128,128],px_per_m=50)]*3
        register=dict(cameras=dict(zip(cp.REGISTER_KEYS,cameras)),landmarks={"root":{"tyn_m":[0,0,0]}})
        panels=[]
        for index in range(3):
            panel=Image.new("RGBA",(128,128),(0,0,0,255))
            points=([(64,64),(89,64),(64,24),(64,64)],
                    [(64,64),(64,64),(64,24),(49,64)],
                    [(64,64),(89,64),(64,64),(64,79)])[index]
            draw=ImageDraw.Draw(panel)
            for face in faces:
                draw.polygon([points[j] for j in face],fill=(255,255,255,255))
            panels.append(panel)
        hashes=dict.fromkeys(("geometry","sheet","surface_map"),"isolated")
        revision=dict(title="test",name="fixture",inputs=hashes,mapping={k:k for k in hashes})
        geometry=dict(vertices=vertices,faces=faces,components={"body":[0,1,2,3]},interfaces=[],
                      surfaces=["side"]*4,paint=[{"patch":"paint"}]*4)
        bounds=[[-.5,0],[0,.8],[0,.3]]
        spec=dict(hashes,panel_order=list(cp.VIEWS),cameras=cameras,interfaces=[],channels={},
                  surfaces={"side":dict(component="body",patch="paint",bounds_tyn=bounds)},
                  stations={},root_tyn=[0,0,0],bounds_tyn=bounds,landmarks={},background_rgba=[0,0,0,255])
        surface_map=dict(patches=[dict(id="paint",kind="surface")])
        with patch.object(registration,"station_data",return_value=({},{},{})):
            registration.validate_assembly(spec,geometry,surface_map,panels,register,{},[],revision,None)
            with self.assertRaisesRegex(ValueError,"raster disagrees"):
                registration.validate_assembly(spec,geometry,surface_map,panels[::-1],register,{},[],revision,None)
            moved=dict(geometry,vertices=[[x+.1,y,z] for x,y,z in vertices])
            with self.assertRaisesRegex(ValueError,"bounds|placement"):
                registration.validate_assembly(spec,moved,surface_map,panels,register,{},[],revision,None)

    def test_continuous_uv_and_raw_triplets(self):
        self.revision_fixture()
        path=self.root/"revision/geometry.json"
        mesh,_=hull.registered_inputs(path,hull.np.array([.6,1.5,.5]),1000)
        options=(self.root/"revision/surface-map.json",self.root/"source.png")
        def paint(points):
            return hull.registered_paint(mesh,[dict(patch="fixture",pixels=points)]*4,*options,render=True)
        paint([[4,4],[4.01,4],[4,4.01]])
        for bad in ([[4],[5],[6]],[[4,4],[4,4],[4,4]],[[4,"4"],[5,4],[4,5]]):
            with self.assertRaises(ValueError):
                paint(bad)
        polygon=hull.np.array([[0,0],[10,0],[10,10],[0,10]])
        cut=hull.np.array([[4.1,4.1],[4.3,4.1],[4.3,4.3],[4.1,4.3]])
        self.assertFalse(hull.continuous_paint(hull.np.array([[4,4],[4.45,4],[4,4.45]]),polygon,[cut]))

    def test_supplement_requires_exact_returned_authority_and_preserves_signed_prefix(self):
        self.revision_fixture()
        folder = self.root/"revision"
        base_path = folder/"surface-map.json"
        base = cp.read(base_path)
        base["patches"].append(dict(base["patches"][0], id="opening", kind="aperture witness only",
                                    source_polygon_px=[[6,6],[7,6],[6,7]], tile_size_px=[10,10]))
        cp.write(base_path,base)
        original = base_path.read_bytes()
        source = (self.root/"source.png").read_bytes()
        receipt = (folder/"receipt.json").read_bytes()
        candidates = folder/"candidates"
        candidates.mkdir()
        patch = dict(base["patches"][0], id="successor", source="../../source.png",
                     receipt="../receipt.json", indexed_owner="shell", destination_surface="shell-return",
                     source_view="F", subtract_source_polygons=["opening"])
        combined = dict(base, patches=[*base["patches"], patch])
        map_path = candidates/"combined.json"
        cp.write(map_path, combined)
        geometry_path = folder/"geometry.json"
        geometry = cp.read(geometry_path)
        ancestry = dict(parent_id="shell/f000", child_id=0)
        geometry.update(components={"shell": list(range(4))}, interfaces=[],
                        surfaces=["original-return"]*4, face_ancestry=[ancestry]*4)
        for paint in geometry["paint"]:
            paint["pixels"] = [[4,4],[6,4],[4,6]]
        geometry["paint"][0]["patch"] = "successor"
        cp.write(geometry_path, geometry)
        face = geometry["faces"][0]
        fitted = dict(face=0, component="shell", surface=geometry["surfaces"][0],
                      destination="shell-return", paint=geometry["paint"][0], ancestry=ancestry,
                      destination_vertex_ids=face, destination_anchors_tyn_m=[
                          [-x,y,z] for x,y,z in (geometry["vertices"][i] for i in face)])
        faces_path = candidates/"faces.json"
        cp.write(faces_path, [fitted])
        obj = cp.read(folder/"packet.json")
        for path in (base_path, geometry_path, map_path, faces_path):
            obj["inputs"][cp.relative(path)] = cp.digest(path)
        obj["supplementary_materials"] = dict(map=cp.relative(map_path), faces=cp.relative(faces_path))
        packet_hash, brief_hash = "a"*64, "b"*64
        journal = self.root/"work/auto-generation/fixture.events.jsonl"
        journal.parent.mkdir()
        report = journal.parent/"report.json"
        cp.write(self.root/"signed.json", dict(run="fixture"))
        dispatch = "c"*32
        review = dict(title=obj["title"], name=obj["name"], scope="registered-materials", decision="approve",
                      revision=packet_hash, brief=brief_hash, geometry=cp.digest(geometry_path),
                      signed_map=cp.digest(base_path), source=cp.digest(self.root/"source.png"),
                      supplementary_map=cp.digest(map_path), faces=cp.digest(faces_path),
                      patches=["successor"], observations="Fixture", dispatch=dispatch)
        cp.write(report, review)
        approval = dict(material_review=dict(path=cp.relative(report), sha256=cp.digest(report)))
        events = [dict(event="worker_dispatched", worker="ore-astra", id=dispatch),
                  dict(event="worker_tool_returned", worker="ore-astra", id=dispatch, error=False,
                       model="gpt-6.3-astra", report=report.name, report_sha256=cp.digest(report))]

        def journal_events(entries):
            journal.write_text("\n".join(map(json.dumps, entries)), encoding="utf-8")

        with unittest.mock.patch.object(cp, "SENTINEL_AUTHORITY", "signed.json"):
            for bad, message in (({}, "requires an applicable"), (approval, "returned host-journal")):
                journal_events(events[:1])
                with self.assertRaisesRegex(ValueError, message):
                    cp.registered_export_geometry(obj, bad, packet_hash, brief_hash, None)
            journal_events(events)
            with self.assertRaisesRegex(ValueError, "Inapplicable"):
                cp.registered_export_geometry(obj, approval, "d"*64, brief_hash, None)
            effective = cp.registered_export_geometry(obj, approval, packet_hash, brief_hash, None)
            staged = folder/"effective.json"
            staged.write_bytes(effective)
            _, _, packed = hull.validate_registered(staged, base_path, self.root/"source.png",
                                                     hull.np.array([.6,1.5,.5]), 1000,
                                                     render=True, geometry_hash=cp.digest(staged))
            self.assertEqual(set(packed[1]), {"fixture", "successor"})
            report.write_bytes(report.read_bytes()+b" ")
            with self.assertRaisesRegex(ValueError, "Changed supplementary"):
                cp.registered_export_geometry(obj, approval, packet_hash, brief_hash, None)

        for change in (dict(component="elsewhere"), dict(destination="wrong"), dict(ancestry={"parent_id": 2}),
                       dict(destination_vertex_ids=list(reversed(face))),
                       dict(destination_anchors_tyn_m=[[0,0,0]]*3)):
            with self.subTest(change=change), self.assertRaises(ValueError):
                registration.validate_supplementary_faces(geometry, [patch], [dict(fitted, **change)])
        with self.assertRaisesRegex(ValueError, "complete signed map prefix"):
            registration.supplementary_patches(base, dict(combined, patches=[patch]))
        wrong_origin = dict(patch, source=base["patches"][0]["source"])
        cp.write(map_path, dict(base, patches=[*base["patches"], wrong_origin]))
        obj["inputs"][cp.relative(map_path)] = cp.digest(map_path)
        with self.assertRaisesRegex(ValueError, "Missing workspace file"):
            cp.revision_materials(obj, geometry, base)
        self.assertEqual(base_path.read_bytes(), original)
        self.assertEqual((self.root/"source.png").read_bytes(), source)
        self.assertEqual((folder/"receipt.json").read_bytes(), receipt)

    def test_serialized_uv_rejects_reversal_in_both_conventions(self):
        np = hull.np
        polygon = np.array([[0,0],[14,0],[14,14],[0,14]])
        pixel = np.array([[4,4.234],[8,5.342],[6,4.78800001]])
        size = np.array([1024,18])
        uv = (pixel+.5)/size
        packer = (1-uv[:,1]).astype("<f4").astype(float)
        gltf = uv[:,1].astype("<f4").astype(float)
        self.assertGreater(hull.cross2(pixel[1]-pixel[0],pixel[2]-pixel[0]), 0)
        self.assertLess(hull.cross2(*np.diff(np.c_[uv[:,0],1-packer], axis=0)), 0)
        self.assertLess(hull.cross2(*np.diff(np.c_[uv[:,0],gltf], axis=0)), 0)
        with self.assertRaisesRegex(ValueError, "packer float32 UV changes orientation"):
            hull.serialized_paint(uv,pixel,[0,0],size,polygon,[],3891)
        pixel = np.array([[4,4.13],[8,5.19],[6,4.66000001]])
        with self.assertRaisesRegex(ValueError, "glTF float32 UV changes orientation"):
            hull.serialized_paint((pixel+.5)/size,pixel,[0,0],size,polygon,[],3891)
        with self.assertRaisesRegex(ValueError, "exclusion"):
            cut = np.array([[4,4],[5,4],[5,5],[4,5]])
            triangle = np.array([[2,2],[9,2],[2,9]])
            hull.serialized_paint((triangle+.5)/size,triangle,[0,0],size,polygon,[cut],0)

    def test_weighted_glb_round_trip_and_stage_lock(self):
        self.revision_fixture()
        np = hull.np
        folder = self.root/"revision"
        surface = folder/"surface_map.json"
        shutil.copyfile(folder/"surface-map.json", surface)
        shutil.copyfile(self.root/"source.png", folder/"source.png")
        path = folder/"geometry.json"
        geometry = cp.read(path)
        for paint in geometry["paint"]:
            paint["pixels"] = [[4,4],[6,4],[4,6]]
        mats = {name: np.eye(4) for name in NAMES}
        mats["carriage_left"][0,3] = .25
        mats["carriage_right"][0,3] = -.25
        mats["barrel_left"][:3,:3] = [[0,0,1],[0,1,0],[-1,0,0]]
        mats["barrel_left"][1,3] = .5
        rest = {}
        for n in NAMES:
            rest[n] = rest.get(PARENTS[n], np.eye(4)) @ mats[n]
        weights = [[1,0,0,0,0],[0,.25,0,.75,0],[0,0,.5,0,.5],[0,.5,.5,0,0]]
        binding = dict(node_order=list(NAMES), parents=PARENTS,
                       local_rest_ore={n: m.tolist() for n,m in mats.items()},
                       inverse_global_bind_ore={n: np.linalg.inv(m).tolist() for n,m in rest.items()},
                       vertex_weights=weights)
        geometry["_registered_export"] = dict(base_map_sha256=cp.digest(surface),
            source_sha256=cp.digest(folder/"source.png"), patches=[], faces=[], binding=binding,
            binding_sha256="a"*64)
        cp.write(path, geometry)
        exports = {}

        def capture(mesh, folder, stage, size, **options):
            exports[stage] = hull.registered_glb(mesh)

        with patch.object(hull, "capture", side_effect=capture):
            for stage in ("solid","model"):
                hull.build(folder,stage,np.array([.6,1.5,.5]),1000,registered=True,
                           geometry=path,geometry_hash=cp.digest(path))
            binding["vertex_weights"] = [weights[0]]*4
            cp.write(path,geometry)
            with self.assertRaisesRegex(ValueError, "inputs changed since solid pass"):
                hull.build(folder,"model",np.array([.6,1.5,.5]),1000,registered=True,
                           geometry=path,geometry_hash=cp.digest(path))
        with self.assertRaisesRegex(ValueError, "skin weights"):
            validated_binding(dict(binding, vertex_weights=[[1,1,0,0,0]]*4), 4)

        posed_triangles = []
        for raw in exports.values():
            tree, data = glb_chunks(raw)

            def read_accessor(index, dtype):
                acc = tree["accessors"][index]
                view = tree["bufferViews"][acc["bufferView"]]
                return np.frombuffer(data,dtype=dtype,count=view["byteLength"]//np.dtype(dtype).itemsize,
                                     offset=view.get("byteOffset",0)+acc.get("byteOffset",0))

            skin, = tree["skins"]
            nodes = tree["nodes"]
            self.assertEqual([nodes[i]["name"] for i in skin["joints"]],list(NAMES))
            def node_matrix(node):
                self.assertNotIn("matrix",node)  # Ore reads joint TRS.
                x,y,z,w = node["rotation"]
                matrix = hull.trimesh.transformations.quaternion_matrix([w,x,y,z])
                matrix[:3,3] = node["translation"]
                return matrix

            for i,name in enumerate(NAMES):
                node = nodes[skin["joints"][i]]
                self.assertEqual([nodes[j]["name"] for j in node.get("children",[])],
                                 [n for n in NAMES if PARENTS[n]==name])
                np.testing.assert_allclose(node_matrix(node),mats[name],atol=1e-12,rtol=0)
            inverse = read_accessor(skin["inverseBindMatrices"],"<f4").reshape(-1,4,4).transpose(0,2,1)
            np.testing.assert_allclose(np.array(list(rest.values())) @ inverse,np.tile(np.eye(4),(5,1,1)))
            mesh_node, = [n for n in nodes if "mesh" in n]
            self.assertEqual(mesh_node["skin"],0)
            primitive, = tree["meshes"][mesh_node["mesh"]]["primitives"]
            attrs = primitive["attributes"]
            points = read_accessor(attrs["POSITION"],"<f4").reshape(-1,3)
            joints = read_accessor(attrs["JOINTS_0"],"<u2").reshape(-1,4)
            slots = read_accessor(attrs["WEIGHTS_0"],"<f4").reshape(-1,4)
            decoded = np.zeros((len(points),5))
            np.put_along_axis(decoded,joints,slots,axis=1)
            vertex_ids = np.argmin(np.linalg.norm(points[:,None,:]-np.array(geometry["vertices"])[None,:,:],
                                                 axis=2),axis=1)
            np.testing.assert_array_equal(decoded,np.array(weights)[vertex_ids])
            acc = tree["accessors"][primitive["indices"]]
            faces = read_accessor(primitive["indices"],{5123:"<u2",5125:"<u4"}[acc["componentType"]]).reshape(-1,3)
            np.testing.assert_allclose(points[faces],np.array(geometry["vertices"])[geometry["faces"]],atol=1e-7)
            global_pose = {}
            for i,name in enumerate(NAMES):
                matrix = node_matrix(nodes[skin["joints"][i]])
                if name == "barrel_left":
                    matrix[2,3] += .125
                global_pose[name] = global_pose.get(PARENTS[name],np.eye(4)) @ matrix
            skinned = np.array(list(global_pose.values())) @ inverse
            moved = np.einsum("vj,jab,vb->va",decoded,skinned,np.c_[points,np.ones(len(points))])[:,:3]
            posed_triangles.append(moved[faces])
            self.assertTrue(np.any(np.isclose(moved[:,2]-points[:,2],.09375)))
        np.testing.assert_array_equal(*posed_triangles)

    def test_touching_components_and_closed_channel(self):
        np=hull.np
        a=hull.trimesh.creation.box()
        b=a.copy()
        b.apply_translation([1,0,0])
        mesh=hull.trimesh.util.concatenate([a,b])
        groups={"fixed":list(range(12)),"moving":list(range(12,24))}
        mesh.metadata["solid_faces"]=list(groups.values())
        geometry=dict(components=groups,interfaces=[dict(components=["fixed","moving"],
                        bounds_tyn=[[-.5,-.5],[-.5,.5],[-.5,.5]])])
        hull.validate_interfaces(mesh,geometry)
        mesh.visual=hull.trimesh.visual.TextureVisuals(uv=np.zeros((len(mesh.vertices),2)),
                                                       image=Image.new("RGB",(4,4)))
        self.assertTrue(hull.registered_glb(mesh).startswith(b"glTF"))
        geometry["interfaces"]=[]
        with self.assertRaisesRegex(ValueError,"Excluded component"):
            hull.validate_interfaces(mesh,geometry)
        passing=dict(start=[0,-1,2],end=[0,1,2],radius=.042)
        hull.validate_channels(mesh,{"witness":passing})
        with self.assertRaisesRegex(ValueError,"Obstructed"):
            hull.validate_channels(mesh,{"witness":dict(passing,start=[0,-1,0],end=[0,1,0])})

    def test_bad_origin_does_not_block_independent_row(self):
        self.row["views"]=self.paths
        self.manifest["characters"].insert(0,dict(name="unknown"))
        bad,good=cp.run("plan",self.manifest)
        self.assertIn("pending",bad)
        self.assertIn("packet",good)

    def test_planning_dispatch(self):
        self.row["views"]=self.paths
        cp.write(self.root/"roster.json",self.manifest)
        answers=iter([dict(status="delegate",assignments=[dict(kind="character_plan",roster="roster.json",prompt="test",description="sheet")]),dict(status="complete")])
        def dispatch(*args,output,**kwargs):
            cp.write(output,next(answers))
            return 0
        with patch.object(ore_judge_dispatch,"dispatch",side_effect=dispatch),patch.object(
                ore_judge_dispatch.tempfile,"TemporaryDirectory",side_effect=lambda: nullcontext(self.root)):
            self.assertEqual(ore_judge_dispatch.coordinate(self.root,"test",None,None),0)
        self.assertTrue((self.folder/"packet.json").exists())


class SentinelContractTests(unittest.TestCase):
    candidate = EVIDENCE/"sentinel-revision/game-rig-9926f296"

    def test_reviewed_stations_reach_the_real_geometry_failures(self):
        with patch.object(cp, "ROOT", REPO):
            revision = cp.read(self.candidate/"revision.json")
            with self.assertRaisesRegex(ValueError, r"outside 2 mm at 79 controls") as error:
                cp.validate_revision_views(revision)
            audit = cp.read(EVIDENCE/"sentinel-revision/registration-f5e9b8cd/station-audit.json")
            self.assertEqual(len(audit), 260)
            self.assertEqual(sum(row["roundoff"] for row in audit), 130)
            failures = [f'{row["section"]}[{row["ring"]}][{row["control"]}]'
                        for row in audit if row["failed"]]
            self.assertEqual(str(error.exception).split(": ", 1)[1].split(", "), failures)

    def test_clamps_only_barycentric_roundoff(self):
        weights = registration.normalized_weights([-1.124e-14, 0, 1 + 1.124e-14])
        self.assertEqual(weights, [0, 0, 1])
        for invalid in ([-1e-10, 0, 1 + 1e-10], [float("nan"), 0, 1],
                        [.3, .3, .3], [True, 0., 0.]):
            with self.subTest(invalid=invalid), self.assertRaises(ValueError):
                registration.normalized_weights(invalid)

    def test_continuations_require_the_exact_reviewed_owner_and_donor(self):
        with patch.object(cp, "ROOT", REPO):
            rules = cp.sentinel_contract()["continuations"]
        surface_map = cp.read(EVIDENCE/"plates-sentinel/surface-map.json")
        patches = {p["id"]: p for p in surface_map["patches"]}
        self.assertEqual(len(rules), 96)
        self.assertEqual(len({rule["patch"] for rule in rules.values()}), 15)
        for label, rule in rules.items():
            patch_record = patches[rule["patch"]]
            registration.validate_material_donor(label, patch_record, rule["component"], {}, rules)
            for bad_label, owner, donor in (
                    ("arbitrary / " + rule["destination"], rule["component"], patch_record),
                    (label, "wrong owner", patch_record),
                    (label, rule["component"], patches["visor-glass"])):
                with self.assertRaisesRegex(ValueError, "Unregistered"):
                    registration.validate_material_donor(bad_label, donor, owner, {}, rules)

    def test_exact_candidate_contact_sets_and_excluded_conditional_pairs(self):
        path = self.candidate/"geometry.json"
        with patch.object(cp, "ROOT", REPO):
            contract = cp.sentinel_contract()
            obj = cp.read(self.candidate/"revision.json")
            args = obj, {}, contract["revision"], contract["brief"], contract, "99721-185446"
            geometry = json.loads(cp.sentinel_contact_geometry(*args))
            with self.assertRaisesRegex(cp.Pending, "applicable reviewed contact ledger"):
                cp.sentinel_contact_geometry(*args[:2], "0"*64, *args[3:])
            with self.assertRaisesRegex(cp.Pending, "Changed Sentinel contact geometry"):
                changed = dict(obj, inputs=dict(obj["inputs"], **{obj["mapping"]["geometry"]: "0"*64}))
                cp.sentinel_contact_geometry(changed, *args[1:])
        ledger = cp.read(self.candidate/"interface-ledger.json")
        components = cp.read(self.candidate/"component-ledger.json")
        accepted = contract["accepted_contacts"]
        pending = {1, 3, 7, 8, 27, 32, 33, 52}
        self.assertEqual(set(map(int, accepted)), set(range(1, 56)) - pending)
        self.assertEqual(set(contract["conditional_ids"]), pending)
        for index, row in enumerate((row for row in ledger["all_neutral_contacts"]
                                      if row["classification"] == "unadjudicated contact"), 1):
            a, b = [components[name]["face_range"][0] for name in row["components"]]
            pairs = [[a+i, b+j] for i, j in row["pairs"]]
            if index in pending:
                self.assertFalse(any(pair in item["face_pairs"] for item in geometry["interfaces"]
                                     for pair in pairs))
            else:
                record, = accepted[str(index)]
                self.assertIn(record, geometry["interfaces"])
                self.assertEqual(record["face_pairs"], pairs)
                self.assertEqual(record["bounds_tyn"], row["bounds_tyn_m"])
                for face_pair in pairs:
                    for owner, face in zip(record["components"], face_pair, strict=True):
                        self.assertIn(face, geometry["components"][owner])
        self.assertEqual(len(geometry["interfaces"]), len(ledger["confirmed"]) + 47)

    def test_budget_applies_only_to_the_exact_reviewed_candidate(self):
        with patch.object(cp, "ROOT", REPO):
            contract = cp.sentinel_contract()
            obj = cp.read(self.candidate/"revision.json")
            signed = cp.read(REPO/cp.SENTINEL_AUTHORITY)
            plan = cp.read(self.candidate/"candidate-brief.json")
            for revision, brief, budget in (
                    (contract["revision"], contract["brief"], 10508),
                    ("0"*64, contract["brief"], 10508),
                    (contract["revision"], "0"*64, 10508),
                    (contract["revision"], contract["brief"], 10509)):
                check = nullcontext() if (revision, brief, budget) == (
                    contract["revision"], contract["brief"], 10508) else self.assertRaisesRegex(
                        cp.Pending, "fresh measured")
                with self.subTest(revision=revision, brief=brief, budget=budget), check:
                    cp.validate_sentinel_allocation(obj, dict(plan, triangle_budget=budget),
                                                   signed, {}, revision, brief, contract)
            with self.assertRaises(ValueError):
                cp.read(REPO/contract["review"]["path"])

    def test_successor_requires_its_own_host_returned_contact_ledger(self):
        root = REPO/f"character-contact-test-{uuid4().hex[:12]}"
        root.mkdir()
        self.addCleanup(shutil.rmtree, root)
        with patch.object(cp, "ROOT", root):
            geometry = root/"geometry.json"
            mesh = dict(faces=[[0,1,2], [0,2,3]], components={"a": [0], "b": [1]}, interfaces=[])
            cp.write(geometry, mesh)
            contract = dict(revision="old", brief="old", geometry=cp.digest(geometry),
                            accepted_contacts={"old": [{"predecessor_only": True}]})
            geometry.write_bytes(geometry.read_bytes() + b" ")
            geometry_hash = cp.digest(geometry)
            obj = dict(mapping={"geometry": geometry.name}, inputs={geometry.name: geometry_hash})
            journal = root/"work/auto-generation/fixture.events.jsonl"
            journal.parent.mkdir(parents=True)
            review = journal.parent/"contacts.json"
            dispatch = "b"*32
            added = dict(components=["a","b"], face_pairs=[[0,1]], bounds_tyn=[[0,0],[0,1],[0,1]])
            record = dict(title=cp.SENTINEL[0], name=cp.SENTINEL[1], scope="registered-contacts",
                          decision="approve", revision="successor", brief="new-brief", geometry=geometry_hash,
                          dispatch=dispatch, interfaces=[added], observations="Isolated exact-face ledger fixture.")
            with self.assertRaisesRegex(cp.Pending, "applicable reviewed contact ledger"):
                cp.sentinel_contact_geometry(obj, {}, "successor", "new-brief", contract, "fixture")
            for change, returned, stale, error in (
                    ({}, True, False, None),
                    ({"geometry": contract["geometry"]}, True, False, "Inapplicable"),
                    ({"revision": "old"}, True, False, "Inapplicable"),
                    ({}, False, False, "host-journal"),
                    ({}, True, True, "Changed Sentinel contact review")):
                cp.write(review, record | change)
                selection = dict(path=cp.relative(review), sha256=cp.digest(review))
                events = [dict(event="worker_dispatched", worker="ore-astra", id=dispatch)]
                if returned:
                    events.append(dict(event="worker_tool_returned", worker="ore-astra", id=dispatch,
                                       error=False, model="gpt-6.3-astra", report=review.name,
                                       report_sha256=selection["sha256"]))
                journal.write_text("\n".join(map(json.dumps, events)), encoding="utf-8")
                if stale:
                    review.write_bytes(review.read_bytes() + b" ")
                with self.subTest(change=change, returned=returned, stale=stale), (
                        self.assertRaisesRegex(cp.Pending, error) if error else nullcontext()):
                    effective = cp.sentinel_contact_geometry(obj, {"contact_review": selection},
                                                            "successor", "new-brief", contract, "fixture")
                    self.assertEqual(json.loads(effective), dict(mesh, interfaces=[added]))
            self.assertEqual(cp.digest(geometry), geometry_hash)

    def test_fresh_budget_requires_measured_count_and_host_review(self):
        root = REPO/f"character-allocation-test-{uuid4().hex[:12]}"
        root.mkdir()
        self.addCleanup(shutil.rmtree, root)
        with patch.object(cp, "ROOT", root):
            cp.write(root/"geometry.json", {"faces": [[0, 1, 2]] * 101})
            geometry = cp.digest(root/"geometry.json")
            obj = dict(mapping={"geometry": "geometry.json"}, inputs={"geometry.json": geometry})
            signed = dict(run="fixture", triangle_budget=2400)
            plan = dict(triangle_budget=101)
            contract = dict(revision="old", brief="old", geometry="old", indexed_triangles=10508)
            dispatch = "a"*32
            journal = root/"work/auto-generation/fixture.events.jsonl"
            journal.parent.mkdir(parents=True)
            review = journal.parent/"allocation.json"
            positive = dict(title=cp.SENTINEL[0], name=cp.SENTINEL[1], scope="indexed-allocation",
                            decision="approve", revision="revised", brief="new-brief", geometry=geometry,
                            indexed_triangles=101, triangle_budget=101, dispatch=dispatch,
                            observations="Isolated measured allocation fixture.")
            for field in cp.REVIEWS:
                (root/field).write_text("fixture", encoding="utf8")
            for change, returned, error in (
                    ({}, True, None), ({"indexed_triangles": 102}, True, "Inapplicable"),
                    ({"scope": "reconstruction"}, True, "Inapplicable"),
                    ({}, False, "host-journal")):
                cp.write(review, positive | change)
                selection = dict(path=cp.relative(review), sha256=cp.digest(review))
                events = [dict(event="worker_dispatched", id=dispatch, worker="ore-astra")]
                if returned:
                    events.append(dict(event="worker_tool_returned", id=dispatch, worker="ore-astra",
                                       error=False, model="gpt-6.3-astra", report=review.name,
                                       report_sha256=selection["sha256"]))
                journal.write_text("\n".join(map(json.dumps, events)), encoding="utf8")
                approval = {field: field for field in cp.REVIEWS} | {"allocation_review": selection}
                with self.subTest(change=change, returned=returned), (
                        self.assertRaisesRegex(cp.Pending, error) if error else nullcontext()):
                    cp.validate_sentinel_allocation(obj, plan, signed, approval, "revised", "new-brief", contract)


class InterfaceTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        revision=EVIDENCE/"sentinel-revision"
        cls.sections=json.loads((revision/"moving-assembly-v1-99721-185446/sections-v1.json").read_bytes())
        cls.body=json.loads((revision/"body-99721-185446/body-surfaces.json").read_bytes())

    def retained_pair(self, parts, names, vertex_key):
        meshes=[]
        for name in names:
            part=parts[name]
            vertices=hull.np.asarray(part[vertex_key])*[-1,1,1]
            mesh=hull.trimesh.Trimesh(vertices,[face["indices"] for face in part["faces"]],process=False)
            self.assertTrue(mesh.is_volume,name)
            meshes.append(mesh)
        mesh=hull.trimesh.util.concatenate(meshes)
        split=len(meshes[0].faces)
        groups={names[0]:list(range(split)),names[1]:list(range(split,len(mesh.faces)))}
        mesh.metadata["solid_faces"]=[group.tolist() for group in
            hull.trimesh.graph.connected_components(mesh.face_adjacency,nodes=hull.np.arange(len(mesh.faces)))]
        return mesh,dict(components=groups,interfaces=[])

    def test_retained_body_crossings_and_face_ledgers(self):
        np=hull.np
        expected=[(42,18),(39,3),(12,11),(18,15),(4,4)]
        self.assertEqual(len(self.sections["body_crossings"]),len(expected))
        for crossing,(count,old_failures) in zip(self.sections["body_crossings"],expected):
            names=crossing["components"]
            with self.subTest(components=names):
                mesh,geometry=self.retained_pair(self.body["parts"],names,"vertices_tyn_m")
                first,second=(geometry["components"][name] for name in names)
                ledger=[[first[i],second[j]] for i,j in crossing["intersecting_face_pairs_zero_based"]]
                self.assertEqual(len(ledger),count)
                bounds=np.asarray(crossing["crossing_point_bounds_tyn_m"])
                triangles=mesh.triangles*np.array([-1,1,1])
                pairs=triangles[ledger]
                old_low=pairs.min(axis=2).max(axis=1)
                old_high=pairs.max(axis=2).min(axis=1)
                self.assertEqual(np.count_nonzero(np.any((old_low<bounds[:,0]-1e-7) |
                                                        (old_high>bounds[:,1]+1e-7),axis=1)),old_failures)
                interface=dict(components=names,bounds_tyn=bounds.tolist(),face_pairs=ledger)
                geometry["interfaces"]=[interface]
                geometry["components"]=dict(reversed(list(geometry["components"].items())))
                hull.validate_interfaces(mesh,geometry)

                # A crossing missing from the exact ledger still lies inside the original box.
                interface["face_pairs"]=ledger[1:]
                with self.assertRaisesRegex(ValueError,"Excluded component intersection"):
                    hull.validate_interfaces(mesh,geometry)
                interface["face_pairs"]=[ledger[0][::-1],*ledger[1:]]
                with self.assertRaisesRegex(ValueError,"face ownership"):
                    hull.validate_interfaces(mesh,geometry)
                absent=next([i,j] for i in first for j in second if [i,j] not in ledger)
                interface["face_pairs"]=[*ledger,absent]
                with self.assertRaisesRegex(ValueError,"Missing face contact"):
                    hull.validate_interfaces(mesh,geometry)

    def test_retained_v1_rolling_feeds_penetrate_housing(self):
        np=hull.np
        for side,count,t in [("plus",40,.468),("minus",52,-.453)]:
            with self.subTest(side=side):
                names=[f"{side}/rolling-feed",f"{side}/housing-0"]
                mesh,geometry=self.retained_pair(self.sections["parts"],names,"vertex_tyn_m")
                feed,housing=(mesh.triangles[geometry["components"][name]]*[-1,1,1] for name in names)
                self.assertTrue(hull.strictly_inside(np.array([t,.900,.303]),housing))
                with self.assertRaisesRegex(ValueError,"Excluded component intersection"):
                    hull.validate_interfaces(mesh,geometry)
                lower,upper=housing.min(axis=1),housing.max(axis=1)
                contacts,previous=0,0
                for triangle in feed:
                    hits=np.all((triangle.max(axis=0)>=lower-1e-8)&(upper>=triangle.min(axis=0)-1e-8),axis=1)
                    contacts+=sum(bool(len(hull.triangle_contact(triangle,face))) for face in housing[hits])
                    previous+=sum(hull.triangles_touch(triangle,face) for face in housing[hits])
                # The older predicate also counted near contacts against N=.300.
                self.assertEqual(previous,count)
                self.assertEqual(contacts,32)

    def test_triangle_contact_includes_coplanar_and_boundary_extrema(self):
        np=hull.np
        a=np.array([[0,0,0],[2,0,0],[0,2,0]],dtype=float)
        cases=[([[1,0,0],[3,0,0],[1,2,0]], [1,0,0],[2,1,0]),
               ([[2,0,0],[3,-1,0],[3,1,0]], [2,0,0],[2,0,0]),
               ([[1,-1,-1],[1,3,-1],[1,1,1]], [1,0,0],[1,1,0])]
        for vertices,low,high in cases:
            b=np.asarray(vertices,dtype=float)
            for first,second in [(a,b),(b,a)]:
                contact=hull.triangle_contact(first,second)
                np.testing.assert_allclose(contact.min(axis=0),low,atol=1e-10)
                np.testing.assert_allclose(contact.max(axis=0),high,atol=1e-10)
        self.assertFalse(len(hull.triangle_contact(a,a+[0,0,1e-9])))

    def test_interface_rejects_translation_and_enclosed_component(self):
        outer=hull.trimesh.creation.box()
        other=hull.trimesh.creation.box(extents=[.4,.4,.4])
        groups=dict(outer=list(range(12)),other=list(range(12,24)))
        interface=dict(components=list(groups),bounds_tyn=[[-.5,-.5],[-.2,.2],[-.2,.2]])
        for position,error in [(.7,None),(.69,"Excluded component intersection|Missing face contact"),
                               (.71,"Missing contact"),(0,"Excluded enclosed component")]:
            with self.subTest(x=position):
                part=other.copy()
                part.apply_translation([position,0,0])
                mesh=hull.trimesh.util.concatenate([outer,part])
                mesh.metadata["solid_faces"]=list(groups.values())
                geometry=dict(components=groups,interfaces=[interface])
                if error:
                    with self.assertRaisesRegex(ValueError,error):
                        hull.validate_interfaces(mesh,geometry)
                else:
                    triangles=mesh.triangles
                    interface["face_pairs"]=[[i,j] for i in groups["outer"] for j in groups["other"]
                                             if hull.triangles_touch(triangles[i],triangles[j])]
                    hull.validate_interfaces(mesh,geometry)


if __name__=="__main__":
    unittest.main()
