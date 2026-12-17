# Levels, menus and models

**COPYRIGHT STOP — ASK THE OWNER IMMEDIATELY.** If a copyright restriction blocks any part of a request, pause that part, report the exact issue and ask the owner how to proceed. Never independently rename, replace, redesign, reinterpret, retry through another worker or change the prompt to avoid the restriction. Keep the original brief intact. Wait for an explicit choice and any required source material. Apply only a permitted option. This overrides automatic fallback and minimal-change instructions for copyright cases, including in delegated and resumed work.

**Planning owns the complete 1:1 handoff.** For each model, including every roster entry, supply approved full-resolution views, dimensions, camera poses, precise contours, material and UV boundaries, occluded surfaces, scale, rig and attachment points, placement, collision and verification frames. Planning resolves missing information. Modelling reproduces the package exactly, checks the blockout first, then matches pixels without making new design decisions. Return incomplete packages to planning.


Everything is PS1 style (FF8 class), whatever the prompt says. The modelling recipe is `$VIDEOHUB_WORK\PS1-CHARACTERS.md`, section "Monsters, props, levels"; the kit is `$VIDEOHUB_WORK\ps1kit`. Blender: `blender`, run headless, or the `blender` MCP server when it is connected.

## Steps for a level

1. **Pictures.** Generate the level reference as a separate original image at `library/refs/game_<slug>_level1.png`. Study how games of the genre lay out a first level and describe the bounded space from the game camera. Follow [Main-menu references](#main-menu-references) for the title screen.
2. **Item list.** List every separate thing in the pictures: ground, walls, each kind of prop, enemies, pickups, the goal, menu elements.
3. **Look up** each in `assets/index.json`. Score shape out of 100; above 90: reuse it and only change `"c"`.
4. **Make the rest** (below), each scored 8 out of 10 (80 or more out of 100) against its part of the picture.
5. **Lay it out** as record `items` (game.md). Large flat things (ground, walls, water, paths) stay boxes with a colour; things with a silhouette are models. Add the `route` for the auto-player as you place things.
6. Screenshot beside the reference, score, fix the worst item, repeat.

## Main-menu references

Start a fresh context for each existing game title. Bring in the current game's prompt, the four prompts below, and any existing artwork, UI elements, and screen requirements for that title. Run prompts 1–4 together in that context so the assembly step has the three assets from the preceding prompts. Keep any follow-on screens in the same title's context so they can reuse its assets and style. Start a new context when moving to the next title.

Take the game title from the user's prompt and substitute it for every `{game title}` in prompts 1–4, including both occurrences in prompt 4. Preserve the prompted title's spelling, punctuation, and subtitle. Use prompts 1–3 for separate Picture Maker assets, then use prompt 4 to assemble them in Ore Engine.

1. `{game title} ps1 main menu background image`
2. `{game title} ps1 title logo`
3. `{game title} ps1 main menu button without text`
4. `combine these to make the {game title} main menu with buttons that work in the same way that {game title} does it`

Give the background a clear area for controls. Request an original wordmark on transparency and a separate transparent, blank button sprite with room for live labels. Save the final layers under `assets/menus/<game-slug>/` and keep the prompts with the reference. Use the source game's navigation as a functional reference, map each label to an action the Ore game supports, and draw focus and hover states in the engine.

When more screens are needed, carry the same design forward. Reuse the existing background where it fits, blank button art, panel colours, type, focus treatment, portraits, and icons. Use the game's existing records for text and state. Generate only missing artwork. For Valorant, Agent Select uses the lobby backdrop and button art with the existing agent busts. Browsing previews an agent, **Lock In** confirms the choice, and the allied lineup and countdown appear before the match.

At the HUD creation stage, follow [HUD creation stage for a game](../../library/pregen/HUD_SHEETS.md#hud-creation-stage-for-a-game) to inventory the current variation's icons, show them together in a PS1 main-menu reference, and make its standalone sprites.

Capture the assembled menu and each destination. Verify each visible action through the normal input path at 276 × 191 and 426 × 240, including back, cancel, and confirmation where available. Save the captures and the annotated flow alongside the reference.

### Turning the concept into a live menu

- **Arrange the title, scene, and controls together.** Give the title the strongest visual weight. Use the reference to decide its scale, placement, line breaks, and lettering style. Reserve a clear area for the buttons and compose the scene so its focal subject stays visible.
- **Give each game its own visual treatment.** Build around its own landmark, environment, or original hero silhouettes. Match the reference’s lighting and palette relationships, then choose a button treatment that fits the scene, such as painted tabs, inset panels, or angled strips. Use shape or a marker as well as colour to show which button has focus.
- **Carry through the PS1 finish.** Use low-poly silhouettes, deliberately low-resolution textures, hard pixel edges, and restrained dithering. When the reference uses scanlines or a CRT edge, keep the effect subtle enough for the title and button labels to stay readable. Keep controls inside the frame at both 276 × 191 and 426 × 240.
- **Build the buttons as live controls.** Read the concept’s labels as visual examples. Use labels for the actions this game actually supports, with matching draw and click areas and a visible keyboard focus state. Treat platform marks, publisher credits, version labels, and franchise logos in the references as image content. Use original artwork and interface elements in the live game.

### Applying the workflow across the catalog

Use a title’s dedicated background when available. For titles sharing a level archetype, reuse the matching PS1 background plate under assets/menus/catalog and carry over the title’s own display lettering and palette. The engine reuses the blank button art and tints it with the title accent. Existing setup screens, modal choices, and the standard pause and options screen use the same treatment while retaining their game actions.

The catalog renderer writes the background, logo, and blank-button prompts for every title. Run tools/render_catalog_menus.py to refresh the manifest, check the main action and control bounds, and rebuild the gallery and flow cards. Generate a dedicated set with the prompts when a title needs a new visual direction.

### Approved visual benchmarks

| Reference | What to carry into the live design |
| --- | --- |
| [Slay the Spire](../../library/refs/menus/catalog/concepts/slay_the_spire.png) | Large gold fantasy lettering over a storm-lit tower scene. Give layered foreground silhouettes and the left-side painted controls room to read. |
| [Minecraft](../../library/refs/menus/catalog/concepts/minecraft.png) | A wide block-letter title above a centred stack of inset controls. Use an original block-built landscape at dusk, with cool selection colours against warm horizon light. |
| [1080° Snowboarding](../../library/refs/menus/catalog/concepts/1080_snowboarding.png) | An oversized, energetic title, a downhill action silhouette against open snow, and angled sports-style controls on the opposite side. |
| [Valorant](../../library/refs/menus/catalog/concepts/valorant.png) | Angular lettering and a compact control column on the darker side. Balance it with an original team or arena composition in violet twilight, with a warm accent for focus. |
| [Ratchet & Clank](../../library/refs/menus/catalog/concepts/ratchet_and_clank.png) | Bold two-tone title lettering over an industrial sci-fi skyline. Balance an original foreground subject with a framed control panel on the opposite side. |
| [20 Minutes Till Dawn](../../library/refs/menus/catalog/concepts/20_minutes_till_dawn.png) | A large crimson-and-cream title, a moonlit scene with an original foreground silhouette, and a compact control stack picked out by a restrained red focus accent. |

Review the live capture beside its concept. Check title prominence, scene composition, button treatment, and PS1 finish independently. If the capture retains only the background and a generic title-and-button stack, revise the title and controls before marking the menu complete.

## Making a model

- Build script with ps1kit: rings and faces you write, never ready-made shapes, shaded smooth, triangles in class (prop 90-170, monster 1,000-1,500, whole level about 1,000).
- **Blender's modelling tools are allowed** (owner, 24 Nov 2026) where a shape is easier that way than as rings: bmesh extrude/inset/bevel, booleans, curves, lattices, subdivide then decimate. Use custom-authored geometry, including for boolean cutters, except where the block-game rule in AGENTS.md permits cubes or voxels; the result is still kit parts with role names and UVs, in budget, reproduced by the script alone.
- **Texture is grey.** Every material painted in greys around 188/255 (light and shadow painted in, no hue), so the same model takes any colour. One kit part per differently-coloured region, named by role (`wood`, `leaf`, `metal`...); a part named `glow...` glows in the game. In Ore each part is tinted on its own by the PS1 renderer (`engine/core/ps1.cpp`): default colours come from the model's sidecar `parts`, an item's `"c": {"part": "#colour"}` overrides them. For props, paint the grey texture yourself with a small PIL script (fast); character texture workers paint in colour and made colour-neutral by `tools/make_actors.py` (each part divided by its average colour).
- Build script in `tools/blender/<props|creatures|actors>/<name>.py`, kit out folder `assets/_build/<name>/`, final `assets/<kind>/<name>/<name>.glb` + `sheet.png` + sidecar `<name>.json`. It loads at run time through `engine/core/world.cpp` `load_glb` (cached, with the sidecar's `solid` box as collision); no editor import.
- After each attempt follow [SKILL.md "Scoring"](SKILL.md#scoring-the-pass-bar-is-8-out-of-10-80-or-more-out-of-100-9-out-of-10-is-perfect-reusing-an-existing-part-still-needs-above-90) and [scoring-lessons.md](scoring-lessons.md) (exact vertices, three tries at most, then the owner's fix becomes a rule).

## assets/index.json (the lookup)

Never edit it by hand: write the model's sidecar `<name>.json` (same fields) and run `python tools/make_index.py`. One entry per model:

```json
{"name": "lamp_table", "kind": "prop", "path": "res://assets/props/lamp_table/lamp_table.glb",
 "describe": "small bedside lamp, square tapered shade on a short turned base", "tags": ["lamp", "light", "bedroom", "shade"],
 "size": [0.34, 0.5, 0.34], "triangles": 96, "score": 93, "made_for": "cosy bedroom streaming setup"}
```

Kinds: `streamer`, `streamer_part` (with `"part": "hair" | "hat" | "top" | ...`), `prop`, `enemy`, `pickup`, `level_piece`, `menu`.
Folders follow the kind: `assets/streamers/`, `assets/parts/<part>/`, `assets/props/`, `assets/enemies/`, `assets/pickups/`, `assets/level/`.
Describe the **shape** in the words someone would search for; never the colour. Contact sheets of everything made so far: `assets/_build/contact_*.png` and `actors_contact.png`.

## Kit rules learned building the first 116 props and creatures (24 Nov 2026)

Copy the helpers before writing new ones: `tools/blender/props/_room_common.py`, `_level_common.py` + `_level_paint.py`, `tools/blender/creatures/_common.py`. Each has a builder, a grey painter and a review-strip script.

- **Fresh layout every build:** delete `texture.png` and `islands.json` in the out folder first, call `finish(render=False)`, paint, then `finish()` again in the same Blender run (about 6 s a model).
- **Paint runs in system Python** (Blender's Python has no PIL), as a subprocess. PIL cannot Gaussian-blur float images: blur with numpy or go through 8 bits.
- **Caps and flat rings smear one texture row.** Build caps as your own n-gon `part.face` with real UVs, and set v by real surface length for rims and rings at the same height.
- **Force UVs for props:** make parts `uv='tube'` and pass UVs on every face; the kit's flat projections smear box sides. Give long thin parts their own `island=(w, h)` (or a tall sheet), and clamp any panel to 5:1 so a pole does not shrink everything else.
- **The tube island is mirrored:** u runs back, +X, front, so the island's left is the viewer's right; with a flat front (`phase=.5`) the front's middle is at `.5 - phase/n`, not .5. Decide which way u and v run before painting planks or stripes.
- **Domes:** space rings at even angles, not even heights, or blobs come out as cones.
- **Mirroring a part that already shares an island fails:** set the mirror's `.share` to the original owner.
- **Tiling pieces:** posts inside the segment, rails and walls the full length with open ends.
- **Small pale parts vanish against a pale body in grey** (tusks, teeth): make them bigger and clear of the body; check extras in silhouette.
- **Monster faces:** `K.head` + `paint_head` reads as a human. Use `grin=0`, paint the mouth yourself, call `sync_mouth_frames`; for a face that must read as its species, model the snout or jaw as geometry or assign the texture worker to paint it.
- **Wall and ceiling props** have their origin at the footprint centre with the bottom at 0 like everything else (sidecar tags `wall`, `ceiling`, `surface`, `floor` say where they go): place them by their bottom edge.
- **The kit's sheet has no top view:** judge flat-lying props (rug, keyboard, gamepad) from a top render you add yourself.
- **Judge in colour** (city pack, 24 Nov 2026): multiply each part's island by its sidecar tint and render a three-quarter view from above (`tools/blender/props/_city_common.py` `CProp.hero`); two-tone bodies, glow parts and stripes cannot be judged in grey.
- **Vehicles face +Y in Blender** to face -Z in Ore; the kit's `front` render then shows the rear, so add a render from the nose. One wheel with its pivot on the axle, the others `share=` it (a shared part needs its tint in the sidecar, no paint entry).
- **Hard surfaces are painted by projection in metres** (`_city_common.py` `Sheet`): sides on (y, z), top on (y, x), ends on (x, z), so seams, arches and grilles are drawn in real coordinates. Windows and two-tone panels are panes: a quad of another part 1.5-3 cm proud of the wall.
- **A part with no faces** must be left out of the sidecar `parts`. Poles, arms and flags break the footprint-centre assert: pass `offcentre=True`.
- **Humanoid monsters:** `_common.py` `humanoid()` builds the 16 shared parts unposed and asserts the names; held weapons point forward from the hanging fist.
- **Other creatures move by part name** (motion-sound-voice.md "Creature animation categories"): legs `leg*` pivoting at the hip, wings `wing*` at the root, `jaw*`, `lid` at its hinge, `tail*` at the body, glowing parts `glow*`; the sidecar gets `"anim"` (humanoid, blob, quadruped, flyer or static).

## Kit rules learned in the rebuild, environment and enemy packs (24 Nov 2026)

Newest helpers to copy: `tools/blender/props/_rebuild_common.py` (`adopt()`, `scale(k)`), `_env_common.py` (auto-centred footprint, `gable()`), `tools/blender/creatures/_enemy_common.py` (`shift()`, `arcs()` for open shells); each pack points `_rebuild_common.RSCORES` at its own scores file. Tiling textures: `tools/make_textures.py` -> `assets/textures/` (64 px, seamless, average 188, standard deviation about 22). Block sandbox faces (`BLOCK_SET` there, 26 Nov 2026; one tile = one block face): `melt` (one picture over 2 x 2 blocks: `engine/game/voxel.cpp` spans its top face by world position; ten domed crust plates of mixed size with a stepped dark rim, cracks hairline to 2 px, three small round hot pools; kept dark, glow about 15%, because the block glows), `slag` (clinker relief over the full grey range, not `finish()`-normalised, so the dark tint keeps it), `wheat_0..3` (one per crop stage, drawn at the panel's true aspect then squashed), `door` (one picture over both halves: `voxel.cpp` maps the upper half to its top), `ladder` (seamless up and down), `glass` (only its frame and streak band show). Cut-outs: black is a hole on any `box` block (the voxel shader in `engine/core/ps1.cpp` discards below 0.08), every other texel stays 110 or more (the ladder's darkest is 120). Judging sheet `library/pregen/sheets/tex_judge.png` (`python tools/tex_judge_sheet.py library/pregen/sheets/tex_shots` on shots already taken).

- **A painted box is not a model.** Doors, windows, slots and panels that define the object are geometry (recessed or proud by 1.5-3 cm), not paint: a 6-triangle locker row was sent back.
- **Fine painted grids turn to stripes** below about 2 texture pixels per cell (nets, grilles): paint a coarse grid or model the bars/cords.
- **Every island needs some light and shade:** the painter rejects a nearly flat fill, so glow and black parts get a gradient or grid.
- **Sheet order:** `rect()` replaces what is under it; draw rects first, lines after.
- **Tube islands:** v=0 is the first ring of the path, so a leg built hip-down has its hoof band at v .86-1.
- **Two dark ellipses read as eyes:** on eyeless or shelled creatures use lines or ridges. A glow colour close to the body colour disappears.
- **Flat eye or visor faces** sit at least 1 cm proud of the curved surface and below any helmet edge. Enlarge a skull and its eye and mouth faces must move out with it.
- **Thin shells and plates need thickness** (inner and outer surface with a rim) or they read as paper from the side.
- **`lskin`** needs the same number of corners on every ring. Paint materials are `fabric` and `hide` (`cloth` and `leather` crash).
- **Chains:** crossed flat plates a quarter turn apart read as links for 2 triangles each.
- **Tiling pieces** stop exactly at the tile ends (pull overhanging leaves inside). Tiling textures: work the random values out once, then draw the wrapped copies.
- **A boss must look heavy:** chest, neck and head about 1.5x what looks right at normal size.
- **Humanoid scale last; discs at r*cos(pi/n);** shoulder pads about 0.95 of the upper arm ring (from the rebuild pack).
- **Wall and ceiling pieces** (`wall_vent`, `ceiling_lamp_flicker`, `hanging_cage`, `spike_ball_swing`) keep bottom at 0: hang them by their top.
