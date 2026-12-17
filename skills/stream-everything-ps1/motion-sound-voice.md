# Animation, IK, sound and voice

**COPYRIGHT STOP — ASK THE OWNER IMMEDIATELY.** If a copyright restriction blocks any part of a request, pause that part, report the exact issue and ask the owner how to proceed. Never independently rename, replace, redesign, reinterpret, retry through another worker or change the prompt to avoid the restriction. Keep the original brief intact. Wait for an explicit choice and any required source material. Apply only a permitted option. This overrides automatic fallback and minimal-change instructions for copyright cases, including in delegated and resumed work.


## Rig: every character and humanoid monster moves the same way

- In a game build, animation rigs are generated in parallel with modelling and linked to each model when it is done; the Stitching phase gives every model its animations ([the phases](../../docs/PLAN_FAST_GAMES.md#the-five-phases)).

- A ps1kit model is already a rig: rigid parts parented at their joints (PS1 style). Exported **unposed** (`tools/make_actors.py`, which runs the build with `PS1KIT_NOPOSE=1`), every joint's rest rotation is zero.
- All humanoids use the same part names (streamer.md), so **one set of clips drives all of them**. `engine/core/actor.cpp` samples the clip, cross-fades from whatever the body was doing (`Actor::play`), then applies IK and the head look. That cross-fade is what keeps motion fluid when the action or the game changes.
- Clips: `assets/anims/*.json` (`{"fps", "clips": {name: {"loop", "frames", "rot": {part: [[x,y,z,w]...]}, "hips_pos": [[x,y,z]...]}}}`, Y up, facing +z, the character's left is +x; hip offsets in hip heights so tall and short bodies share clips).
  - `base.json` from `tools/make_anims.py`: hand-written fallback cycles. The ten clips in use (`idle, walk, run, jump, sit, cheer, attack, hit, die, wave`) are **Mixamo** clips, one json each, loaded over the fallbacks.
  - **Mixamo:** download FBX "Without Skin", 30 fps, "In Place" for walks and runs, into `assets/anims/mixamo_fbx/` named after the clip (`walk.fbx`, `run.fbx`...), then `blender -b --factory-startup --python tools/blender/mixamo_to_clip.py`. Each becomes `assets/anims/<name>.json` and replaces the hand-written clip of that name. The converter turns Mixamo's T-pose rotations into our hanging-limb rest pose. Proven on ten clips (24 Nov 2026). Mixamo needs the user signed in at mixamo.com in the browser pane; never type their password.
  - **The whole Mixamo library (2,484 clips, 7 Dec 2026):** `assets/anims/mixamo/<clip>.json`. Any actor plays one with `Actor::play("<clip>")`; the engine reads the file on first play, so startup stays fast. Find clips in `assets/anims/mixamo/index.json` (Mixamo id -> `clip`, `name`, `description`; names are Mixamo's in snake case, repeats get `_2`, `_3`; a pack's files are `<pack>_<file>`). Refresh: `py -3.13 tools/mixamo_all.py` (plain Chrome with its own saved login, resumes; FBX go to the git-ignored `assets/anims/mixamo_fbx_all/`), then `blender -b --factory-startup --python tools/blender/mixamo_to_clip.py -- all` (skips converted clips; loop = last frame returns to the first). The mixamo-mcp server (`.mcp.json`, code in `$MIXAMO_MCP_DIR`) is for one-off browsing, uploads and auto-rigging.
  - Getting one from the site: open `https://www.mixamo.com/#/?page=1&query=<words>&type=Motion%2CMotionPack`, click the animation, Download, Skin = Without Skin, 30 fps, Download. The browser pane leaves the file in Downloads as `<id>.tmp`; `python tools/grab_mixamo.py <clip name>` copies the newest one to `assets/anims/mixamo_fbx/<clip name>.fbx`. Only the hips' height is kept, so "In Place" does not matter.
  - `jump` is the mid-air loop (Mixamo "Falling Idle"), not a whole jump. `sit` lowers the hips itself, so a room's `seat` is `[0, 0, 0]` with the chair seat at about 0.5 m.
- **IK is set outright, never nudged.** Each joint's rotation is built from the target and the pole every frame (`Actor::aim`), not by rotating from last frame's pose; that is what stopped the hands spinning and flipping. Targets glide (`lerp`), they never jump.
- **IK** (`engine/core/actor.cpp`, `ik["hand_L" | "hand_R" | "foot_L" | "foot_R"] = {"to": global point, "pole": direction the elbow or knee bends towards}`): two-bone IK on the rigid parts, applied after the clip. Used for the streamer's hands; use it for feet on steps and slopes, hands on ladders, weapons and levers before writing a new clip.
- `look_target` (a global point) turns the head (limited), `mouth` (0..1) picks the mouth picture.
- Non-humanoid creatures (`"rig": "rigid_parts"`): same node layout, their own part names. They move by their animation category (below), never by code or clips of their own; Mixamo is for humanoids only.
- The game picks clips from the action, never per game: `engine/game/game.cpp` `Game::_move` (`idle / walk / run / jump / cheer`). A new mechanic adds its clip name there once.

## Creature animation categories

Every creature (`assets/enemies`, kind `enemy` or `critter`) has exactly one `"anim"` in its sidecar (copied into
`assets/index.json` by `make_index.py`), and each category has ONE shared animation set, so no two creatures ever
have two slightly different versions of the same motion. `engine/game/motion.cpp` (`Motion`) does all of it from part names; it
names no creature (the test checks). Any model whose `anim` is not `static` gets a motion, so a creature moves wherever it is placed. Interface for world
code: `Motion::set_state("idle" | "move" | "alert" | "hit" | "die")` and its velocity (world metres a second,
set by the caller); the creature turns to face where it goes.

| Category | Creatures | The one set |
|---|---|---|
| `humanoid` | armoured_ogre, ghost_pirate, goblin, haunted_armour, imp, knight_enemy, orc_brute, robot_guard, skeleton_warrior, stone_golem, wrapped_shambler, yeti, zombie | rebuilt as an `Actor` (`engine/core/actor.cpp`): the player's own clips from the same shared set (idle, walk / run, attack = alert, hit, die), exactly as the player. Extras (wings, tails, weapons) ride along. |
| `blob` | slime, mushroom_walker, spore_puff, cactus_creature, snow_slider (critter), treasure_mimic | the model's top node squashes and stretches about the ground under it, width = 1/sqrt(height) so the volume stays the same: idle breathes, move hops (0.7 s, 15 cm up), alert stands tall. Caps, stubby legs and arms follow the body. |
| `quadruped` | alien_crawler, boar, wolf, shadow_hound, sewer_gator, mech_walker, wyrm, giant_beetle, scorpion, spider_queen, voidling_small, lamplight, goat (critter) | `leg*` parts swing about their hip in two alternating sets chosen by where each leg sits (front to back on each side, the sides opposite): four legs = diagonal pairs, six or eight = alternating threes and fours. Stride matches speed (frequency = speed / (4 x hip height x sin 20 degrees)), and the body dips by exactly what the tilted rigid legs lose, so feet stay on the ground. Alert leans in. |
| `flyer` | fire_sprite, floating_eye, hover_mine, ice_elemental, wraith, ghost, wasp_swarm, jellyfish, gargoyle | hovers 15 cm up and bobs; leans into flight; rises when alert. `wing*` flap at the root (sideways pair by side; a pair modelled in one mesh flickers). |
| `static` | rat, bird (critter), spider, security_drone, fish (critter), snapping_clam, bat, crab, tiny_ufo (all small); turret, sand_worm, carnivorous_plant, snake (fixed in place, or only a part would track); wheel_sentry (no set fits a wheel) | nothing at all: no motion node. |

- **Size rule:** a creature under **0.65 m tall and under 1.5 m along its longest side** (sidecar `size`) is small and
  `static`, unless it is a `blob` (a blob is all body, no limbs to keep still, and the owner wants slimes to move:
  only the slime is both). The ten small ones are listed above.
- **Shared extras, all moving categories (one implementation):** `jaw*` open on alert (down, or sideways for a
  left/right pair of mandibles), `lid` hinges open on alert, `tail*` sways (faster when moving), `glow*` pulses about
  its own middle. A matched part inside another matched part rides along (tail_tip, wingbone_L). `hit` = a quick
  squash, `die` = tip over onto the side (a flyer drops first), the same for every category but humanoid (clips).
- **Critters** (kind `critter`: bird, fish, snow_slider): harmless wildlife allowed in the walking sim. A critter that
  is not static wanders a slow 1.5 m round (0.4 m/s) from where it was placed, on the ground of the endless world,
  and stands still while the camera is within 4 m, so it never walks up to the player. Only the model inside the
  placed node moves: the collision box and the notable spot stay put.
- **Parts that do not fit:** gargoyle has `arm_L/R` and `leg_L/R` (one piece per limb), so it cannot take the
  humanoid clips; it would need `uparm/forearm/hand` and `thigh/shin/foot` pieces (a remodel, not a rename), so it is a
  `flyer` for now. wheel_sentry would need a roll set; snake and sand_worm a rearing head; none was added to keep the
  set small. Rotors (`rotor_*`, only on the static security_drone) do not spin.
- **Adding a creature:** name its parts by the patterns (`leg*`, `wing*`, `jaw*`, `lid`, `tail*`, `glow*`; humanoids
  use the player's part names), put `"anim": "<category>"` in its sidecar, run `python tools/make_index.py`. No new
  code. Contact sheet: `OreEngine.exe --judge sheet @creatures` (every creature as the block sandbox tints and scales it) or
  `--judge sheet @enemy` (`engine/judging/JUDGING_SHOT.md`).

## The streamer puppet (`engine/core/stream.cpp` `Stream::_puppet`)

| | Auto-player playing | Human playing (numpad +) |
|---|---|---|
| Voice | the personality's lines in the owner's voice, reading and answering chat, reacting to the game (personas.md) | silent |
| Keyboard hand | a key press whenever the auto-player's input changes | a key press on every real key press |
| Mouse hand | small idle drift | follows the real mouse, dips on clicks |
| Head | looks at the game screen, glances at chat when a message arrives | looks where the cursor is on the stream (over the chat = at chat) |
| Mouth | follows the loudness of the voice | closed |

Room records give the targets: `keyboard`, `mouse` (wrist positions), `look_screen`, `look_chat`, `seat`.

## Sound (`engine/core/sfx.cpp`)

- All sound is **original**, synthesised by `tools/make_sounds.py` into `assets/sounds/<id>_<n>.wav` with the manifest `assets/sounds/sounds.json`. The style is measured from the owner's reference folder `$ORE_REFS\sounds` (catalogue: `$SOUND_LIBRARY\`), which is copyrighted game audio: **measure it, never copy, sample, pitch-shift, layer or trace a melody from it**, and never copy a file from it into the project.
- A new sound: add a function to `make_sounds.py` in the same style, run it, use the id. Files are read at run time (no import).
- The game asks by id: `Sfx::play("jump")`; records name `footstep`, `music`, `ambience`. Variations rotate so the same file never plays twice running. A missing id is silent.

## Voice

- **Streamer commentary.** See [personas](personas.md) for the Voice Tool server, cache in `assets/voice/cache/`, and requests in `library/voice_queue/`. Voices come only from Voice Tool (`tools/voice_say.py`).
- **Scripted game dialogue.** Use the [Voice Tool and audio acceptance workflow](../../docs/PLAN_FAST_GAMES.md#write-and-produce-cutscene-dialogue-in-the-build-brief) for saved character identities, directed takes, staged WAV checks, listening and builder handoff.

## Fonts

- `assets/fonts/*.ttf` with `fonts.json` (the feel of each and the genres it suits; all open-licence, from Google Fonts). `engine/game/hud.cpp` `lib_font` loads one at run time with hard pixel edges.
- A game's title and menus use the font that matches the menu reference picture for that game: look at the lettering in the picture, pick the closest font by `feel`, and put `"font": "<name>"` (and `"font_size"`) on the game record. With no `font`, the game picks by genre and tags.
- No font fits above 90? Download another open-licence font into `assets/fonts/`, add it to `fonts.json` with its feel, genres, licence and source.
- The stream's own labels use `pixelify`.
