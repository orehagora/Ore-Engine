# Ore Engine

[![build](https://github.com/orehagora/Ore-Engine/actions/workflows/build.yml/badge.svg)](https://github.com/orehagora/Ore-Engine/actions/workflows/build.yml)

Ore Engine puts a game, a virtual streamer and a room in one PS1-style scene. Pick a saved preset for each, then watch the auto-player or take over with **Numpad +**. You can try it offline without connecting a channel or setting up generation tools.


| ![Astronaut playing Valorant](docs/screenshots/valorant.png) | ![Frog wizard playing Tetris](docs/screenshots/tetris.png) |

| ![Paladin playing Smash Bros Ultimate](docs/screenshots/smash.png) | ![Robot playing Portal](docs/screenshots/portal.png) |

## Build and run on Windows

Install Git, CMake 3.24 or newer and Visual Studio 2022 with **Desktop development with C++** and a Windows SDK. Clone the repository and run these commands from its root in PowerShell. The first build downloads dependencies.

```powershell
.\engine\build.cmd
& ".\scripts\Start Ore Engine.cmd"
```

Use the dropdowns below the game and streamer to try different combinations. **F2** opens Ore Studio, where you can edit levels, inspect the simulation and change the stream layout.

| Key | Does |
|---|---|
| Numpad + | Hands control between you and the auto-player |
| Numpad - | Shows the game only |
| F2 | Ore Studio |
| F5 | Refresh the current game |
| F11 | Full screen |
| Esc | Pause menu |

Ore scales its 1280 × 720 play view to fit the window and adds black bars where needed.

For game authoring, see the [Studio guide](docs/AUTHORING.md) and open the [interactive movement tree](docs/movement.html) locally.

## Ore Translator

Double-click [Ore Translator](scripts/Ore%20Translator.cmd) and describe an engine issue. Include the exact input if you know it. For example, “Typing ‘fps platformer’ gives me a side view. I expected first person.” The default output is a detailed repair prompt for a coding agent with no 150-character limit. Use `/copy` to copy it, type corrections to revise it or use `/new` for another issue. For multiple lines enter `/paste`, then finish with `/end` on its own line. Use `/quit` to exit.

The signed-in coding agent receives your report, previous draft and relevant local guide and catalogue excerpts through the configured `ask` role. Remove secrets from logs before pasting. Run `python tools/ore_translator.py --local` for a local repair template, also used if the coding agent fails. Suggested mappings need runtime verification. The writer never applies fixes or submits prompts to Ore.

Optional in-game prompts still use 150 characters. Prefix an idea with `/game`, `/room` or `/streamer`, or launch with `--target auto` for mixed in-game prompts. Use `--guide` for instructions or `--offline` for local search only.

## Prompts

Three prompt boxes build the streamer, the room and the game. **Enter** or the saved-preset dropdown loads a saved prompt straight away; the saved ones live in `library/prompts.json`.

- **Customise** beside the streamer prompt edits the current streamer: **Build draft**, **Update preview**, then **Save preset** or **Save as new preset**.
- **Refresh** beside a prompt rebuilds it from scratch (see Generating new content). A failed refresh keeps the previous look.
- New streamers and rooms are made in the background and each stays on screen at least `min_show_s` seconds (`library/tune.json`, default 60). The list under the chat shows what is coming next.

Picture guides for games, characters, levels and the room are in [library/guide/](library/guide/).

## Optional content generation

Start with the saved library. To add new content, you can create assets by hand or connect tools for planning, modelling, artwork, voices and code. The included Python scripts are one example workflow.

1. If a tool needs an external program, copy [local_paths.example.json](local_paths.example.json) to `local_paths.json` and fill in the paths you use. You can also use environment variables.
2. Run `python tools/roles.py --ask` to choose tools for your machine. Review [roles.example.json](roles.example.json) for the available roles. Leave a role blank to use that program's default. Keep your local settings and credentials out of Git.
3. Turn on **Auto Generation** above the Streamer prompt when your tools are ready. New game requests queue in the background. Follow progress under the game or in `work/auto-generation/latest.log`. Turning it off clears waiting requests and lets the active job finish.

The [game workflow](docs/PLAN_FAST_GAMES.md) explains how a prompt is matched to existing mechanics, planned, built and checked. You can enable optional commentary and chat helpers in `library/tune.json`. Prepared stories work offline.

## Stream modes

Switch with the three tabs on top of the TV frame or in Ore Studio. The choice is saved as `stream_mode` in `library/tune.json`.

- **Game engine** (default): the game is on the TV and can be changed by prompts, refresh and paid requests.
- **Game playing**: the game keeps running but is locked. Game requests wait and apply when you switch back.
- **Hud engine**: you play your own game outside Ore. The TV area is solid key green (RGB 0, 255, 0) for a colour key filter in OBS; chat, tips and the streamer and room prompts keep working. In a 1920 x 1080 window the green area covers x 45-1286 and y 45-907.

## Optional live chat and viewer requests

Open **Tips** beside chat to connect StreamElements. Enter your Account ID and JWT token, then choose **Connect**. Use `overlays:read` for chat and `activities:read` for subscriptions and redeems. **Forget saved login** removes the saved credentials from your Windows account.

Choose the request types and prices that fit your channel. These examples show what a viewer can type at the start of a tip message.

| Example message | Changes |
|---|---|
| `game_prompt: tetris` | Game on the TV |
| `room_prompt: cosy cottage` | Streamer's surroundings |
| `streamer_prompt: cute frog wizard` | Streamer on camera |

**Set your own minimums.** The sample build routes requests from USD tips and uses separate minimums for games, rooms and streamers. To change them, edit the three amounts in `read_stream_tip` in [tip.cpp](engine/core/tip.cpp), update the matching expectations in `tip_checks` in [ore_tests.cpp](engine/tests/ore_tests.cpp) and rebuild with `engine/build.cmd`. If you use a different currency, update the currency check and tests too. Changing your tip page alone leaves the engine's minimums in place. A tip below the minimum still triggers an alert.

- **Channel points** can trigger requests independently of tip amounts. Include `prompt` and one of `streamer`, `room` or `game` in the Twitch reward name and require viewer text.
- **Alerts** use `tip_voice` in `library/tune.json` or the Windows voice. Include Ore audio in your broadcast to share them.
- **Viewer names and nicknames** are recorded by `tools/chatters.py` while chat is connected. A streamer prompt naming a viewer can use their profile picture as a reference.

Allow room for the prefix plus up to 150 prompt characters. Requests received while Ore is closed are not replayed.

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

Run the checks relevant to your changes from the repository root.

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

## Licensing

Ore Engine uses the [MIT license](LICENSE). The [bundled fonts](assets/fonts/README.md) have separate licenses and copyright notices.

## Take care

- `library/prompts.json`, `requests.json` and `words_learned.json` are written by the game while it runs: close the game before editing them by hand.
- `assets/index.json` and `library/catalog/*.md` are generated: edit the model's own `.json` or `catalog/wanted.json`, then run `python tools/make_index.py` and `python tools/make_catalog.py`.
- Known limits and crash lessons are in [docs/KNOWN_ISSUES.md](docs/KNOWN_ISSUES.md).
