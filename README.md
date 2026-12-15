# Ore Engine

[![build](https://github.com/orehagora/Ore-Engine/actions/workflows/build.yml/badge.svg)](https://github.com/orehagora/Ore-Engine/actions/workflows/build.yml)

| | |
|---|---|
| ![valorant on the stream screen](docs/screenshots/valorant.png) | ![tetris on the stream screen](docs/screenshots/tetris.png) |
| ![smash bros on the stream screen](docs/screenshots/smash.png) | ![portal on the stream screen](docs/screenshots/portal.png) |

Ore Engine turns a prompt into a stream. Type who the streamer is, what their room looks like and what game they are playing, and the engine assembles all three in a low-poly PS1 look: the game runs on a television, chat scrolls beside it, and the streamer reacts in their room.

- **One engine, many games.** Every mechanic exists once and is switched on per game from data, so a new game is mostly a record, not new code.
- **Plays itself.** An auto-player drives every game by logic; a human can take over at any time. Every other seat is AI.
- **Built for live use.** Chat, channel-point redeems and tips can feed prompts into the running stream.
- **Editor included.** F2 opens Ore Studio: prompts, a simulator, a level editor and a code editor with live rebuild.

Windows, C++ and CMake, with Python scripts for models, sounds and data. MIT licence ([LICENSE](LICENSE)).

## Build and run

Run `engine/build.cmd` once to configure, then build from Git Bash in `engine/`:

```
MSYS_NO_PATHCONV=1 cmake --build build --config RelWithDebInfo -- /m:6 /nodeReuse:false
```

Start the engine with `scripts/Start Ore Engine.cmd`.

| Key | Does |
|---|---|
| Numpad + | Hands control between you and the auto-player |
| Numpad - | Shows the game only |
| F2 | Ore Studio |
| F5 | Refresh the current game |
| F11 | Full screen |
| Esc | Pause menu |

The picture is always drawn at 1280 x 720 and scaled to the window with black bars where needed.

## Prompts

Three prompt boxes build the streamer, the room and the game. **Enter** or the saved-preset dropdown loads a saved prompt straight away; the saved ones live in `library/prompts.json`.

- **Customise** beside the streamer prompt edits the current streamer: **Build draft**, **Update preview**, then **Save preset** or **Save as new preset**.
- **Refresh** beside a prompt rebuilds it from scratch (see Generating new content). A failed refresh keeps the previous look.
- New streamers and rooms are made in the background and each stays on screen at least `min_show_s` seconds (`library/tune.json`, default 60). The list under the chat shows what is coming next.

Picture guides for games, characters, levels and the room are in [library/guide/](library/guide/).

## Generating new content

A saved prompt needs nothing but the engine. A prompt the library has never seen has to be made: a reference picture, a model matched to it, sounds and voices, and for a game the plan, code and checks. Ore Engine does not care what makes them. Use any image generator, modelling tool, voice tool or coding agent you like, or make them by hand; the engine only reads the finished records and assets.

The documents name roles, not products, and nothing in the repository says which AI fills a role. That is set per machine in `roles.json`:

| Role | Does |
|---|---|
| `judge` | Directs a generation, briefs the workers and approves each phase |
| `planner` | Writes the game plan from the matched mechanics |
| `modeller` | Builds one model from its reference sheet |
| `game_programmer` | Codes missing mechanics and the final integration |
| `sound` | Dialogue, voices, music and sound effects |
| `worker` | Research, model and interface jobs handed out by the judge |
| `ask`, `chat` | The optional run-time helpers for unknown prompts and chat replies |
| `picture_maker`, `picture_maker_url` | Reference pictures, HUD art and textures |
| `local_modeller`, `local_modeller_url` | A model server on your own machine that takes over a refused model |
| `voice_tool` | Reads alerts and voice lines aloud |

The first time you work in the engine you are asked who does each job: judging, planning (which also hands out the work), modelling, coding, sound, pictures and voices. Run a generation tool in a terminal and it asks for each role in turn, showing what it found on your machine (a local picture server, a local model server, an API key, a voice folder); Enter keeps that, `-` leaves the role blank. A coding agent opening the repository without a `roles.json` asks you the same questions before it starts. Roles are independent, so you can mix: one AI to judge, another to model, a local one for pictures. A blank role means "use that program's own default". `python tools/roles.py --ask` asks again, `--detect` looks at the machine again, and plain `python tools/roles.py` shows the roles and writes them into the agent briefs in `.claude/agents/`. You can also edit `roles.json` by hand ([roles.example.json](roles.example.json) lists the names).

- The scripts in `tools/` and the launchers in `scripts/` are the author's own pipeline and are wired to one particular setup. Treat them as a worked example and swap in your own.
- Outside programs are found through environment variables or `local_paths.json`: copy [local_paths.example.json](local_paths.example.json) and fill in the ones you use. A tool that needs a missing entry says so and stops.
- **Auto Generation** (the switch above the Streamer prompt) hands a typed game prompt to the generation pipeline in the background. Progress shows under the game view and in `work/auto-generation/latest.log`. Extra requests wait their turn; switching it off clears the queue and lets the running one finish.
- A new game follows the [game workflow](docs/PLAN_FAST_GAMES.md): match the request to existing mechanics first, then plan, build and verify. A new game is a new record first and one new module at most.
- Optional AI helpers for live commentary, chat replies and game-plan drafts are switches in `library/tune.json`. They are off unless you set them up, and the prepared stories in `library/streamer_stories.json` work offline.

## Stream modes

Switch with the three tabs on top of the TV frame or in Ore Studio. The choice is saved as `stream_mode` in `library/tune.json`.

- **Game engine** (default): the game is on the TV and can be changed by prompts, refresh and paid requests.
- **Game playing**: the game keeps running but is locked. Game requests wait and apply when you switch back.
- **Hud engine**: you play your own game outside Ore. The TV area is solid key green (RGB 0, 255, 0) for a colour key filter in OBS; chat, tips and the streamer and room prompts keep working. In a 1920 x 1080 window the green area covers x 45-1286 and y 45-907.

## Live chat, tips and channel points

Open **Tips** by the chat panel, paste your StreamElements **Account ID** and **JWT token** and click **Connect**. The token needs `overlays:read` for chat and `activities:read` for subscriptions and redeems. Both are saved encrypted for your Windows user in `%LOCALAPPDATA%\OreEngine\streamelements.bin`, outside the repository; **Forget saved login** deletes them.

Viewers request a prompt by starting a tip message with a prefix. Allow at least 167 characters in tip messages so a 150-character prompt fits.

| Start the tip message with | Minimum tip |
|---|---:|
| `game_prompt:` | 100 |
| `room_prompt:` | 10 |
| `streamer_prompt:` | 1 |

- **Channel points.** A Twitch reward whose name contains `prompt` and one of `streamer`, `room` or `game` sends the viewer's text to that prompt box. Turn on "Require viewer to enter text" for the reward.
- **Alerts.** Tips, redeems and subscriptions get a pop-up and are read aloud in the voice named by `tip_voice` in `library/tune.json`, falling back to the Windows voice. Include Ore Engine audio in OBS to broadcast them.
- **Chatters.** While chat is connected, `tools/chatters.py` records chatters and their nicknames, so a streamer prompt that names a viewer can use their profile picture as the reference.
- **Testing.** Write one line `streamer prompt|room prompt` to `engine/run/fake_tip.txt` while Ore runs to fire a fake tip and redeem.

Requests that arrive while Ore is closed are not replayed; check the StreamElements activity feed.

## Where things are

| Folder | What it holds |
|---|---|
| `engine/shell/` | `OreEngine.exe`: the window, screen layout, chat, prompt boxes, keys, the self-test |
| `engine/core/` | Shared code: prompts to records, mechanics, chat, sounds, characters, rooms, the PS1 look |
| `engine/game/` | `ore_game.exe`: the games on the television |
| `engine/room/` | `ore_room.exe`: the streamer and the room |
| `engine/tests/`, `engine/tools/` | `ore_tests.exe`, the parity checks and trace comparison |
| `game/` | Game data, such as the block world's blocks, items, recipes and creatures in `game/sandbox/` |
| `library/` | Everything the prompts use: saved prompts, genre words, mechanics, run-time numbers, guides |
| `assets/` | Models, textures, animations, sounds, voices and fonts |
| `tools/`, `tests/` | Python scripts that make things, and their checks. Run them from the repository root |
| `scripts/` | Windows launchers |
| `docs/` | [Game workflow](docs/PLAN_FAST_GAMES.md), [new platform fighter](docs/NEW_PLATFORM_FIGHTER.md), [known issues](docs/KNOWN_ISSUES.md) |
| `skills/` | The step-by-step instructions an agent follows to build a streamer, a room or a game. If your coding agent only reads skills from its own folder, copy or link `skills/stream-everything-ps1` there |

| I want to change... | Go to |
|---|---|
| A number while the game runs (speeds, timings) | `library/tune.json` (applies within a second) |
| A block, item, recipe, creature or realm in the block world | `game/sandbox/*.json` |
| Which words build which game | `library/genres.json`, `library/mechanics.json` |
| A saved streamer, room or game | `library/prompts.json` |
| What a describing word does to a streamer ("tall", "pink", "gold") | `library/words.json` |
| A character's default colours, tags or outline | `assets/actors/<name>/<name>.json` |
| The screen layout, chat, prompt boxes, keys | `engine/shell/main.cpp`, `engine/core/stream.cpp`, `engine/core/boxes.cpp` |
| How any game runs (movement, camera, rules, auto-player) | `engine/game/game.cpp` |
| Sounds and the streamer's voice | `engine/core/sfx.cpp`, `assets/sounds/`, `assets/voice/` |

`scripts/Start Model Editor.cmd` opens a model in Blender with an **Ore Model** panel for importing a GLB, editing a variant, replacing its texture and exporting it again.

## `tests/`: the checks

Run these after any change; each must pass.

```
engine/build/bin/RelWithDebInfo/ore_tests.exe
engine/build/bin/RelWithDebInfo/OreEngine.exe --sim checks
engine/build/bin/RelWithDebInfo/OreEngine.exe --selftest
python engine/tools/parity.py
python engine/tools/chat_parity.py
python tests/desk_test.py
python library/matching/score.py --self-check
```

`--selftest` opens a window, so run one at a time. Every `tests/*_test.py` runs the same way as `desk_test.py`.

To compare game behaviour before and after an engine change, record a trace with each build and diff them. The comparison names the first changed case, tick and fields.

```
engine/build/bin/RelWithDebInfo/OreEngine.exe --sim trace engine/build/trace-before "game/valorant"
engine/build/bin/RelWithDebInfo/OreEngine.exe --sim trace engine/build/trace-after "game/valorant"
python engine/tools/trace_diff.py engine/build/trace-before engine/build/trace-after
```

## Take care

- `library/prompts.json`, `requests.json` and `words_learned.json` are written by the game while it runs: close the game before editing them by hand.
- `assets/index.json` and `library/catalog/*.md` are generated: edit the model's own `.json` or `catalog/wanted.json`, then run `python tools/make_index.py` and `python tools/make_catalog.py`.
- Known limits and crash lessons are in [docs/KNOWN_ISSUES.md](docs/KNOWN_ISSUES.md).
