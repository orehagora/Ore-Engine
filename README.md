# Ore Engine

Ore Engine turns a prompt into a stream. Type who the streamer is, what their room looks like and what game they are playing, and the engine assembles all three in a low-poly PS1 look: the game runs on a television, chat scrolls beside it, and the streamer reacts in their room.

- **One engine, many games.** Every mechanic exists once and is switched on per game from data, so a new game is mostly a record, not new code.
- **Plays itself.** An auto-player drives every game by logic; a human can take over at any time. Every other seat is AI.
- **Built for live use.** Chat, channel-point redeems and tips can feed prompts into the running stream.
- **Editor included.** F2 opens Ore Studio: prompts, a simulator, a level editor and a code editor with live rebuild.

Windows, C++ and CMake. Python tools build the models, sounds and data. Some tools call outside programs (Blender, a voice cloner, a local image model); the engine and its checks run without them.

Ore Engine, our own C++ engine in `engine/` (the Godot project was removed in stage 6). The screen is a fake stream: the game on a television, live chat, and the streamer in their room. Three prompt boxes build the streamer, the room and the game.

Start it with `scripts/Start Ore Engine.cmd` (build it first, see `tests/` below). Press F11 for full screen (the picture is always drawn at 1280 x 720). Numpad + hands control between you and the auto-player; numpad - shows the game only; Esc opens the pause menu.

Click **Customise** beside the streamer prompt to edit the current streamer. Pick another saved preset from the dropdown or enter any streamer prompt and click **Build draft**. Use **Update preview** to see your changes and **Save preset** to save under that prompt. Use **Save as new preset** to keep a copy under a different name. Saved presets load in the webcam and appear in the streamer prompt's saved list.

**Refresh** beside **Streamer prompt** or **Room prompt** uses the typed name, or the active preset if the box is empty. The owner's local ComfyUI FLUX generates one reference image and a Claude worker uses that image to match the character or room with Ore assets. The agent court under the game view shows the progress. The completed preset is saved under the requested name. The temporary reference and its generated-image cache copies are deleted after success or failure. A failed refresh keeps the previous look available. **Enter** and the saved-preset dropdown still load prompts directly.

The agent court under the game view shows Fable and each active worker at work. Saved bug notes go directly to the Opus game programmer.

Picture guides for all of this are in [library/guide/](library/guide/) (11 drawings: games, characters, levels, the room).

The saved game picker lists the saved games (for example Portal 2, Valorant and Smash Bros Ultimate); the current one is `current.game` in `library/prompts.json`. Portal 2 loads its chambers through its campaign routes. The mechanic and level-generation fixtures live separately under `library/catalog/`.

## Comparing game behavior before and after an engine change

From the project root, run the built shell twice with fresh output directories. Use the same data and executable
when checking repeatability. Build the changed engine before recording a refactor comparison.

```powershell
engine/build/bin/RelWithDebInfo/OreEngine.exe --sim trace engine/build/trace-before "game/valorant"
engine/build/bin/RelWithDebInfo/OreEngine.exe --sim trace engine/build/trace-after "game/valorant"
python engine/tools/trace_diff.py engine/build/trace-before engine/build/trace-after
```

The optional case prefix selects saved records under `game/` or catalogue fixtures under `mechanic/`. Without it,
the command attempts the full suite. Each case runs 900 auto-player ticks and 300 scripted input ticks. The trace
contains hook order, events, and fingerprints for saved state, the bot plan, and the HUD. Scene draw order is
sampled once a second. The comparison identifies the first changed case, tick, and fields. A failed capture leaves
`trace.partial.jsonl` with the last case reached. Run with the same data, build configuration, and graphics environment
on both sides. Catalogue fixtures exercise the current integration paths, with mechanic-specific behavior covered by
the corresponding simulation checks.

## Play window

The Ore play window can be resized by dragging its edges or maximized to fill the display. The shell keeps a
1280 × 720 canvas and scales it with nearest-neighbor sampling. Wide or tall windows have black bars around
the 16:9 view. The game keeps its existing internal pixel resolution.

## Stream modes

Switch the mode with the three tabs on the top edge of the TV frame, or the same three buttons in Ore Studio's top bar (F2). The choice is saved as `"stream_mode"` in
`library/tune.json` and kept across restarts.

- **Game engine** (default): the Ore game is on the TV. Game prompts, the refresh button and F5, paid
  `game_prompt:` tips and automatic game changes all work.
- **Game playing**: the Ore game keeps running on the TV but cannot be changed. The Game prompt box and its
  refresh button are replaced by "Game locked", and F5 does nothing. Paid game prompts, finished generations and
  changed game records wait, and they apply when you switch back to Game engine.
- **Hud engine**: you play your own game outside Ore. The game worker saves and stops. The TV area is solid
  key green (RGB 0, 255, 0) with nothing drawn on it, and the frame around it stays. Chat, tips, subscriptions
  and the room and streamer prompts keep working, and game prompts wait as in Game playing. Switching back to
  Game engine or Game playing starts the game worker again from its save. Numpad - is ignored in this mode.

Hud engine needs a colour key filter in OBS on the Ore window capture, with your game's capture placed under it.
OBS is set up separately. In a 1920 × 1080 window the green area covers x 45-1286 and y 45-907 (1242 × 863 px).

New streamer and room prompts are made in the background. In the agent court the worker carries the finished model
to Fable: approved, it flies to the webcam and goes on screen; denied, it breaks and is made again. Each streamer and
room stays on screen at least `min_show_s` seconds (`library/tune.json`, default 60); the list under the chat shows
what is coming next.

## Auto Generation

Turn on **Auto Generation** above the Streamer prompt, type a title or description in the **Game prompt** box,
and press Enter. Ore launches Fable in the background with the full game request. Fable delegates planning,
and the animated notepad shows **Writing plan**. Once Fable approves every planning assignment at 90/100 or higher
for both accuracy and detail, the notepad changes to an animated wrench labeled **Building game**. Fable coordinates sound production,
modeling, programming and verification according to the generation guide. The switch starts off and remembers
your choice. Selecting a saved title, receiving a tip or reloading an updated record uses the normal prompt path.
Additional typed game requests wait while a session runs. Turning the switch off clears waiting requests and
lets the active session finish. Hover over the switch for the current title and queue count.
If Fable needs an image from you, the switch shows **Image requested**. Hover to see the requested pack and
drop-off path while other work continues. The latest agent result or error is in `work/auto-generation/latest.log`.

## Refresh a game

Click **Refresh** beside the Game prompt or press **F5**. Ore sends the typed title, or the current game when the
box is empty, to Fable. Enter `/refresh` in the Game prompt to refresh the current title. Refresh also works with
Auto Generation switched off. The game pane displays the repair
screen while Fable works. The room and Ore Studio stay available in the same session.

Ore loads the new release after Fable verifies and publishes it. A title you select during the refresh takes
precedence when the game pane comes back. If the refresh fails, click **Retry** or choose another saved game.
The launcher reports why it rejected the result in `work/auto-generation/latest.log`. A publication can update the
title record, a reachable campaign room, a runtime asset used by the title, or its worker executable.
For a running job, the log identifies the run-specific `.events.jsonl` journal with coordinator and worker
events. Check the saved planning scores, `.phase` file and `.published.json` receipt for approval and publication,
then confirm the game worker loaded the selected title in `engine/run/shell_log.txt`.

### Optional Claude API features

The separate API helpers use the existing `ask_claude` setting and configured API key. Enable the desired options in
the existing JSON object in `library/tune.json`.

```json
"ask_claude": true,
"claude_game_plans": true,
"claude_live_chat": true
```

- **Game plans.** With Auto Generation off, submit a new Game prompt. Ore creates its local game plan, then Claude drafts the player loop,
  first objective, starting layout, and relevant mechanics. Ore checks the mechanic IDs, saves the draft under
  `claude_draft` in the plan in `library/games/`, and queues the outstanding work in `library/work/in/`. The draft
  starts the build process. A builder still needs to finish and test the queued work.
- **Live chat.** Submit a message in the in-game Chat box. Claude replies as **Claude** in that chat panel. Viewer
  messages are sent one at a time with a 20-second gap and a 192-token output limit. Simulated chatter stays local.
  The helper uses Haiku 5.5 and stops after 40 billed replies in a rolling hour or 160 in a day. Estimates are logged
  to `library/claude_chat_usage.json`.

### Game-generation agents and stream alerts

Start a full game request in Claude Code from this repository, or run `python tools/ore_fable.py` for a dedicated
generation session using the local Claude credential. Fable approves each of the [five phases](docs/PLAN_FAST_GAMES.md#the-five-phases) and maintains the workflow Markdown. Every new game starts with the [matching workflow](docs/PLAN_FAST_GAMES.md#the-matching-workflow-comes-first-owner-14-dec-2026) (Ore Matcher, our own local AI in `tools/ore_matcher/`). Sonnet plans from the answer key, ore-codex makes images with local ComfyUI FLUX, Opus models (Mellum, the local model, takes over a refused or limited mesh), and the Opus game programmer owns coding
and the final playable integration. The local OpenAI credential lives in the ignored `library/codex_key.txt`.

In Ore, open **Tips** and enter your StreamElements Account ID and JWT. The panel reports chat and subscription
connection status. The StreamElements token needs `overlays:read` for chat and `activities:read` for subscriptions.
The connection uses the Twitch channel already linked to StreamElements. OBS streaming credentials are separate.

During autoplay, the `ask_claude` setting enables API-backed live commentary. Ordinary chat takes priority at a line break.
After 12 seconds of quiet, the streamer can continue a saved story. A tip or subscription cuts in immediately.
Tip, redeem and subscriber alerts are read as described under **Voice** below.
The three prepared Claude stories in `library/streamer_stories.json` work offline. The older story library
serves as a fallback if the prepared file is absent.

## Chatters and profile pictures

Ore starts `tools/chatters.py` by itself when its StreamElements chat connects (or run
`python tools/chatters.py watch <your channel>`). It saves the chat to `library/chatters/chat.jsonl` and
every chatter to `library/chatters/chatters.json`, and every ten minutes, if someone new has chatted, scans the chat
for nicknames ("call me Davo", or a short form of one chatter's name heard three times). A Streamer prompt that
contains a chatter's exact username or a linked nickname has the local FLUX reference guided by that viewer's Twitch
profile picture, which always becomes a character. Link a nickname by hand with
`python tools/chatters.py nick <login> <nickname>`.

## StreamElements tips and prompt requests

Set the StreamElements tipping page currency to USD and allow at least 167 characters in tip messages so a 150-character prompt fits with its prefix. In the Ore stream window, open **Tips** by the chat panel. Paste the **Account ID** and **JWT token** from the StreamElements channel settings for the channel you want, then click **Connect**. The JWT is masked. Ore saves the Account ID and JWT encrypted for your Windows user (DPAPI) in `%LOCALAPPDATA%\OreEngine\streamelements.bin`, outside the repo, and connects with them by itself each time it starts. **Disconnect** stops for now; **Forget saved login** also deletes the saved details. If the token stops working, enter a new one and it replaces the saved one. [StreamElements account settings](https://docs.streamelements.com/getting-started/account-settings)

| Start the tip message with | Minimum in USD |
| --- | ---: |
| `game_prompt:` | $100 |
| `room_prompt:` | $10 |
| `streamer_prompt:` | $1 |

Viewers enter their request after the colon. Completed, approved tips get a pop-up and are read aloud (see **Voice**). A qualified request also goes to its existing Ore prompt box. Tips with no qualifying request get the regular tip alert. Include Ore Engine audio in OBS to broadcast the announcements.

**Voice.** Tip and redeem alerts are read in the saved VelvetVoice voice named by `"tip_voice"` in `library/tune.json` (default `sora voice`; names: `python tools/velvet_say.py --list`). Ore starts `tools/voice_server.py` when StreamElements connects; the pop-up waits for the line to be rendered (a few seconds, 30 at most) and falls back to the Windows voice if the server is not running. The alert is read first and the streamer or room changes when the read-out ends. A streamer or room prompt that has to wait in the pending list (each one stays on screen `min_show_s` seconds) is read out when its turn comes, then changes. Test without a real tip while Ore runs: write one line `streamer prompt|room prompt` to `engine/run/fake_tip.txt` (Ore fires a fake $5 streamer tip and a fake Room prompt redeem and deletes the file); `ORE_TIP_FAKE` set to the same text does it once at start-up.

**Channel points.** A Twitch channel point reward whose name contains `prompt` and one of `streamer`, `room` or `game` (for example "Streamer prompt") sends the viewer's text to that prompt box, with the same pop-up and spoken alert. Turn on "Require viewer to enter text" for the reward. Any other reward gets an alert only. Redeems arrive through the same StreamElements connection (the subscriptions line in the Tips panel must say connected); each one is written to the log as `redeem: ...`.

Ore listens while connected. If a tip arrives while Ore is closed or disconnected, check the StreamElements Activity Feed and enter the request manually. Requests waiting on a worker are kept for the current Ore session.

## Quick finder

| I want to change... | Go to |
|---|---|
| A number while the game runs (speeds, timings) | `library/tune.json` (applies within a second) |
| A block, item, recipe, creature or realm in the block world | `game/sandbox/*.json` |
| Which words build which game | `library/genres.json`, `library/mechanics.json` |
| A saved streamer, room or game | `library/prompts.json` |
| What a describing word does to a streamer ("tall", "pink", "gold") | `library/words.json` |
| A character's default colours, tags or outline | `assets/actors/<name>/<name>.json` |
| The screen layout, chat, prompt boxes, keys | `engine/shell/main.cpp`, `engine/core/stream.cpp`, `engine/core/boxes.cpp` |
| Auto Generation switch and the loading rings beside the prompt boxes | `engine/shell/main.cpp`, `tools/ore_fable.py`. The switch saves `auto_generation` in `library/tune.json`. |
| How any game runs (movement, camera, rules, auto-player) | `engine/game/game.cpp` |
| Sounds and the streamer's voice | `engine/core/sfx.cpp`, `assets/sounds/`, `assets/voice/` |
| Window size, full screen scaling | `engine/shell/main.cpp` |

## Folders

| Folder | What it holds |
|---|---|
| `engine/` | The C++ engine and its tests |
| `tools/`, `tests/` | Python scripts that make things, and their checks. Run them from the repository root |
| `game/`, `library/`, `assets/` | Game data, the prompt library, and models, textures and sounds |
| `docs/` | Project documents: [game workflow](docs/PLAN_FAST_GAMES.md), [new platform fighter](docs/NEW_PLATFORM_FIGHTER.md), [known issues and crash lessons](docs/KNOWN_ISSUES.md), [owner tasks](docs/OWNER_TASKS.md) |
| `scripts/` | Windows launchers (`Start Ore Engine.cmd` and friends) |

### Outside tools on your machine

Some tools call programs that are not in this repository (a voice cloner, a model kit, a sound reference library, Blender, Godot for the old parity runs). Their folders are read from environment variables, or from `local_paths.json` in the repository root: copy [local_paths.example.json](local_paths.example.json) to `local_paths.json` (git-ignored) and fill in the ones you use. A `$NAME` in the documents, such as `$VELVETVOICE_DIR`, means that entry. Tools that need a missing entry say so and stop; the engine and its checks run without any of them.

### `engine/`: the code (each old Godot file's C++ home is listed in `engine/judging/port_status.md`)
| Folder | What it does |
|---|---|
| `shell/` | `OreEngine.exe`: the window, the screen layout, chat drawing, the prompt boxes, keys, the self-test (`selftest.cpp`) |
| `core/` | Shared by all: `library.cpp` (a prompt becomes a record), `mechanics.cpp` (genre words build a game), `stream.cpp` (chat and talk), `boxes.cpp` (the prompt boxes, asking Claude), `sfx.cpp` (sounds, voice), `actor.cpp` / `world.cpp` / `ps1.cpp` (characters, rooms and levels, the PS1 look) |
| `game/` | `ore_game.exe`, the games on the television: `game.cpp` (every game type), `sandbox*.cpp`, `voxel.cpp`, `worldgen.cpp`, `crafting.cpp`, `survival.cpp`, `creatures.cpp`, `bow.cpp`, `hand.cpp`, `realms.cpp`, `village.cpp`, `hud.cpp` (pause menu and screens), `sandbox_bot.cpp` (the block world's auto-player) |
| `room/` | `ore_room.exe`: the streamer and the room |
| `tests/`, `tools/` | `ore_tests.exe`; the parity checks, `trace_diff.py`, `achieve_proof.py` |
| `release/` | the last gated build: run data-only checks there without compiling |

### `game/sandbox/`: block world data (change a number, not the code)
| File | Holds |
|---|---|
| `blocks.json` | Every block: texture (`tex`), colour (`c`), hardness, slabs and stairs (`of`, `form`, `face`), water (`level`) |
| `items.json` | Tools, food, the bow, arrows, the pail and their numbers |
| `recipes.json` | What makes what |
| `creatures.json` | Every creature: model, tint, health, speed, attacks, drops, where and when it spawns |
| `realms.json` | The Kilnlands and the Hollow Steppe: terrain, sky, light, gateways |
| `village.json` | The village and its trades |

### `library/`: everything the prompts use
| File or folder | Holds |
|---|---|
| `prompts.json` | Every saved streamer, room and game, and which three are current |
| `tune.json` | Run-time numbers; edits apply while the game runs |
| `genres.json`, `mechanics.json` | Genre words and game names -> mechanics; which mechanics are built |
| `words.json`, `words_learned.json` | Describing words for streamers and what each does |
| `requests.json` | The wanted list: missing parts and mechanics with who needs them (`python tools/gear_requests.py`, `python tools/mechanic_requests.py`) |
| `catalog/` | Lists of what exists and what is still wanted (`wanted.json` is the one you edit; the `.md` files are generated) |
| `refs/` | Reference pictures, including yours (`owner_*.webp`, `owner_ore.md`) |
| `guide/` | The picture guides |
| `personas.json`, `stories.json`, `censor.json` | Streamer personalities, chat stories, the censored-word list |
| `pregen/sheets/` | Screenshots and judging pictures |

### `assets/`: models, textures, sounds
| Folder | Holds |
|---|---|
| `actors/` | Characters: each has a `.glb`, a grey texture and a `.json` (tags, default colours, mouth, `outline`, `seat_lift`). Ore is `actors/o_ore` |
| `enemies/`, `props/`, `level/`, `pickups/` | Creatures, furniture and props, level pieces, pick-ups |
| `textures/` | Block and ground textures (grey, tinted in game) |
| `anims/`, `sounds/`, `voice/`, `fonts/` | Shared animation clips, sounds, voice lines, fonts |
| `index.json` | The lookup of every model. Generated: after adding or retagging a model run `python tools/make_index.py`, then `python tools/make_catalog.py` |

### `tools/`: scripts that make things
`make_index.py`, `make_catalog.py` (the lookups), `make_textures.py` (block textures), `make_actors.py` and `blender/` (models), `make_sounds.py`, `velvet_say.py` (voices), `people_match.py`, `gear_requests.py`, `mechanic_requests.py`. Game work: `game_check.py` (try a game from data on `engine/release/`), `game_plan.py`, `production_plan.py`, `mechanics_left.py`, `mechanic_tree.py`, `capabilities_check.py`, `fighter_splash.py` (`scripts/New Fighter.cmd`, see [docs/NEW_PLATFORM_FIGHTER.md](docs/NEW_PLATFORM_FIGHTER.md)), `new_model.py` (`scripts/New Model.cmd`). Each prints its usage in its first lines.

### Model Editor

Run `scripts/Start Model Editor.cmd` and select **Ore Model** in Blender’s 3D View sidebar. The launcher uses
`ORE_BLENDER` if set, then `blender`, then Blender on PATH. You can also pass a GLB, glTF,
or blend file to the launcher.

From **Ore Model → Model Prop from Reference**, select a project reference image, enter the prop brief, and run **Mellum**. Start the LM Studio local server on port 1234 first. Fable briefs the worker and compares native Ore front, three-quarter and side views to the reference after each revision. Once the geometry is accepted, the paint pass keeps it fixed and maps the visible reference surfaces to the mesh. The panel reports separate geometry and texture scores and the retained GLB path. The editable Blender source and Ore capture sit beside the GLB. Ore Local AI exposes the same workflow through `make_prop_from_reference`.

1. Use **Import GLB / glTF**, then **Duplicate as Variant** to make an independent mesh copy. The source objects are hidden in the viewport.
2. Choose **Edit Vertices**. Use Blender’s **G** tool or **Move Selected Vertices** for a local offset. Use **Subdivide Selected Edges** to add vertices.
3. Use **Open UV Workspace** for individual UV points and islands, or **Transform Selected Face UVs** for a numeric scale and offset.
4. Choose **Replace Texture** in Object Mode. If the active material has multiple image nodes, choose the node to replace.
5. Select the variant’s objects and use **Export Selected Variant** to write a GLB with embedded textures. Save a Blender project for further editing.

The [water crown example](assets/effects/fx_splash_crown) includes an editable blend file, a GLB, and an Ore asset
sidecar. Its [comparison](library/pregen/sheets/fx_splash_crown_comparison.png) uses the splash from
`library/refs/effects_ref.png` and two renders from Ore Engine. The source effects sheet scored 74/100 in the
handoff. The variant is pending its own score.

### `tests/`: the checks
Run after any change; each must pass. Build from Git Bash in `engine/` (or run `engine/build.cmd` once to configure):

```
MSYS_NO_PATHCONV=1 cmake --build build --config RelWithDebInfo -- /m:6 /nodeReuse:false
engine/build/bin/RelWithDebInfo/ore_tests.exe
engine/build/bin/RelWithDebInfo/OreEngine.exe --sim checks
engine/build/bin/RelWithDebInfo/OreEngine.exe --selftest      (opens a window; one at a time: take engine/run/selftest.lock)
python engine/tools/parity.py
python engine/tools/chat_parity.py
python tests/desk_test.py ; python tests/game_plan_test.py ; python tests/seed_match_test.py   (every tests/*_test.py follows the same pattern)
python library/matching/score.py --self-check
```

## Common jobs

- **Change a creature** (speed, health, drops, colour): `game/sandbox/creatures.json`. The abilities you can switch on are listed in `.claude/skills/stream-everything-ps1/game.md` under "Creature abilities".
- **Add a slab or stair for another block:** copy the `planks_slab` / `planks_stair` entries at the end of `game/sandbox/blocks.json` with a new `of`, and add two recipes in `recipes.json`.
- **Recolour a block or change its texture:** `c` and `tex` in `blocks.json`; textures live in `assets/textures/`.
- **Restyle Ore's outline:** `outline.colour` and `outline.width` in `assets/actors/o_ore/o_ore.json`.
- **Change a saved streamer:** its record in `library/prompts.json` under `streamer`: `actor` (body), `swap` (head, hair, hat, glasses, scale), `tints` (colours per part).
- **Make a genre word build a different game:** `library/genres.json`.
- **Make a new game type:** read `library/guide/03_reuse_ladder.png` and `04_new_template_steps.png`, then `.claude/skills/stream-everything-ps1/game.md` and `library/titles/WHAT_WE_HAVE.md`. A new game is a new record first, one new module at most, never a copy of `engine/game/game.cpp`.

## Take care

- `library/prompts.json`, `requests.json` and `words_learned.json` are written by the game while it runs: close the game before editing them by hand.
- `assets/index.json` and `library/catalog/*.md` are generated: edit the model's own `.json` or `catalog/wanted.json`, then run the two scripts.
- Your hand-made data is listed in `docs/OWNER_TASKS.md` section C; add a line there when you change something by hand so it is never overwritten.
- Every fix is written down in `.claude/skills/stream-everything-ps1/fixes.md`; the rules of the project are in `SKILL.md` in the same folder; `docs/KNOWN_ISSUES.md` says where the work stands.
