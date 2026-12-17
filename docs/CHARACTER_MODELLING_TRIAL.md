# Three-view character modelling trial

16 December 2026 • Experimental • Static meshes only

**Release decision.** Keep the trial available to Planning. Do not retire the previous character tools yet. The independent comparison did not reach the 8/10 threshold on both geometry and paint. Passing file checks alone does not qualify a character. Do not delete shared prop, room, rig, animation or review tools.

## Intake and Planning

Keep the exact game title, matcher decision and approved run length. Pre plan records duration only. The signed-in coordinator can dispatch `character_plan` in Planning and `character_model` after approval. It supplies a workspace-relative JSON `roster` path. Keep the source design, palette, proportions and mechanics unchanged. Defer design proposals to Fun and owner review. Never use character reconstruction to choose moves or invent a mechanic.

Sol prepares the roster. One example using saved original Ore references is [the cactus test](../work/character-check/cactus.json). This is the format for explicit local files.

```json
{
  "title": "Exact game title",
  "characters": [
    {
      "name": "Exact character name",
      "origin": "owner-upload",
      "source": "work/my-game/original.png",
      "views": {
        "front": "work/my-game/front.png",
        "side": "work/my-game/side.png",
        "top": "work/my-game/top.png"
      }
    }
  ]
}
```

Use `owner-upload` only for actual supplied character material. Use `original` for an original design with existing artwork. These declarations record provenance and require human verification. They do not grant permissions. A title or name alone cannot establish provenance.

```powershell
python tools/character_pipeline.py plan work/my-game/roster.json
python tools/character_pipeline.py model work/my-game/roster.json
```

For a saved horizontal triptych use `sheet` instead of `views`. Three equal cells must show front, left-facing side and overhead with the nose toward the bottom. Use the full pose, a transparent or uniformly neutral background and no shadows or labels. Check the side and top match the front in pose, orientation and colours. For a clean repeat the job can reopen its exact cached packet. The initial lookup also recognizes `library/refs/<title>/<name>/`, `assets/games/<title>/characters/<name>/` and `library/refs/characters/<key>/` with front.png, side.png, top.png, sheet.png or reference.png. The key is the SHA-256 digest returned by `character_pipeline.key(title, name)`. Explicit paths work for other storage locations. No fuzzy aliasing or automatic whole-roster sheet slicing.

With only a single verified source, Planning requests one sheet from signed-in Picture Maker. A missing Picture Maker executable before submission permits a Picture Maker attempt. A refusal remains pending with the exact provider message. Never change the prompt, reroute a refusal, or send the blocked job to another worker. Supply existing authorized views and the original artwork for the affected character. A blocked entry does not block unrelated planning rows.

Each successful row saves the packet, hashes, provenance, three views and combined sheet in `work/character-planning/<key>/`. Show the full sheet to the owner. Check all landmarks and record any unresolved regions before production. A valid image file cannot prove orientation or approval.

## Handoff and review

After actual review, add workspace-relative `brief` and `approval` paths to each roster row. Planning supplies a JSON brief containing all fields in `character_pipeline.FIELDS`. Use `dimensions` in metres as [width, height, depth], `triangle_budget` as an integer between 100 and 50000, and `pose` equal to `front-side-left-top-nose-down`. Optional `patches` are measured UV corrections, each with normalized XYZ bounds `min` and `max`, source view `from`, replacement view `use` and optional normalized `offset_v`. The approval record contains SHA-256 digests `packet` and `brief` plus paths to the actual nonempty evidence files `owner_review`, `astra_review` and `phase_approval`. The coordinator must confirm the meaning of the evidence. The script checks file presence and content hashes, not who signed it.

The experimental fitter intersects measured silhouettes, rounds edges according to local thickness and simplifies the mesh. It expects one connected volume. It cannot uniquely recover concavities, hidden surfaces, separate accessories, hair layers or joints. It uses measured dimensions and reference pixels. Other handoff fields are required for reviewers, but do not yet drive a rig, physics or gameplay. The trial uses the local reconstruction script directly. The generic Local Modeller prop test was unsuccessful.

Each brief has a separate `models/<brief hash>/` folder. Check the solid GLB and four native views first. Astra must score geometry at least 8 before automated painting. The surface pass projects the three images onto the locked vertices, reuses profile pixels on the far flank and saves the atlas and UV mapping. Check the painted GLB, sidecar, front, side, top and turned Ore captures against the original. A geometry or paint result below 8 stays pending. Review feedback with Planning and retain the evidence before correcting the brief. This process does not publish a game or register an actor automatically.

## Evidence and limits

| Trial | Observation |
| --- | --- |
| [Anivia](../assets/props/anivia/model.glb) | Separate manually traced single-view model with Local Modeller depth profiles. 612 triangles, geometry 8.6 and paint 9.0. Unseen surfaces and clipped tips inferred. [Ore](../work/local-ai/anivia/paint-front-3x.png) · [review](../work/local-ai/anivia/review.txt) |
| Anivia sheet | Picture Maker declined an exact model sheet. [Exact reply](../work/local-ai/anivia/turnaround/codex.txt). No alternate generator attempted. |
| [Original sheep reference](../work/character-check/sheep/source.png) | Picture Maker produced a [2172 × 724 sheet](../work/character-check/sheep/sheet.png). Generic prop worker scored 3 for geometry and then returned an empty revision. |
| Sheep silhouette study | [Solid](../work/character-planning/d473d11477eaf603314881e594987ced180ac46ee1349d84604b57abc83a1c23/solid-review.txt) 7.7. [Painted](../work/character-planning/d473d11477eaf603314881e594987ced180ac46ee1349d84604b57abc83a1c23/model-review.txt) 7.6 geometry and 7.1 paint. [Turn](../work/character-planning/d473d11477eaf603314881e594987ced180ac46ee1349d84604b57abc83a1c23/model-turn.png) shows a raised-looking back and texture seams. Diagnostic paint trials ran separately from the production gate. |
| Saved cactus | Three saved images loaded. A grey side view limits paint fidelity. Simplification exposed coincident opposite faces. Removing only verified opposite pairs restored a closed mesh. |
| Mechanics | Ore Matcher and native game-planning checks passed. These exercise matching, saved titles, mechanic selection and stage-one planning. They do not prove full-game fidelity or playability. |

The modelling environment is `work/local-ai/venv/Scripts/python.exe` with NumPy, Pillow, SciPy, scikit-image, trimesh and fast-simplification 0.2.0. This checkout has fast-simplification in `work/local-ai/character-deps`. The capture worker uses the existing Windows RelWithDebInfo OreEngine executable and a scratch data directory.

```powershell
python tests/character_pipeline_test.py
work/local-ai/venv/Scripts/python.exe tests/character_hull_test.py
python tests/production_plan_test.py
python tests/seed_match_test.py
work/local-ai/venv/Scripts/python.exe tools/ore_matcher/check.py
engine/build/bin/RelWithDebInfo/ore_tests.exe --game-planning
```

The pipeline tests use fixture approvals and simulated providers. The native smoke test uses real GLB files and eight Ore captures. Neither substitutes for an approved end-to-end character handoff.
