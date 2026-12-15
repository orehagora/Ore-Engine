# Breakdown: Among Us (2018, the original crewmate/impostor mode only; every other player is AI)

Facts from Wikipedia (article text), a reverse-engineered game-options document on GitHub (defaults), and web-search summaries of fan guides (sabotage timers). Our side from `library/titles/WHAT_WE_HAVE.md`.
Edition: the 2018 release with two roles (crewmate, impostor). Later roles (engineer, scientist, shapeshifter, tracker, phantom and so on) and Hide and Seek are NOT in this breakdown.

## 1. Core idea

A small crew lives on one ship (or base) and must finish chores while one to three hidden impostors, who look exactly like the crew, quietly kill. A body found or a button pressed stops everything: all players talk, accuse, defend and vote one player out. The loop is "do chores, watch who was near whom, argue, vote". It stops being this game without three things: hidden roles, kills that are only seen if someone is near, and the discussion and vote. In our version the human is one of 4-15 and **everyone else is AI** that must talk and lie believably.

## 2. Mechanics

**Camera and view**
- **Top-down view**: the player is seen from above, centred; the crew sees only a circle round them (crewmate vision 1.0, impostor vision 1.5 in the options defaults), blocked by walls.
- **Map and task list**: a flat map screen with a "you are here" dot; a task list at the side; a progress bar of all crew tasks at the top.

**Movement**
- **Walking**: eight-way walking at one speed (speed modifier default 1.0), no jump, no sprint; walls block; doors are open gaps.
- **Vents** (impostor only): enter and leave a vent, travel between linked vents; seen entering or leaving by anyone nearby.
- **Ghosts**: a dead player floats through walls, is invisible to the living, and keeps playing.

**Combat (killing)**
- **Kill**: an impostor next to a crewmate (kill distance default 1, the short setting) presses kill; the victim becomes a body at that spot; the killer snaps to the body's place; then a kill cooldown of 45 s (default; also applies after a meeting).
- **No other combat**: no weapons, no health, no fighting back.

**Resources and chores (tasks)**
- **Tasks**: each crewmate gets common 1, short 2, long 1 by default (so 4 chores) from a list of mini-games, button-holds and toggles; common ones are given to everyone; some are "visual" (others can see it happen, default on).
- **Fake tasks**: an impostor sees a list too but cannot finish it; they stand by chores to look busy.
- **Progress bar**: fills as each chore completes; full = crew wins; (no hiding it in the original default).

**World rules**
- **Body report**: walking into view of a body lets you report it, which starts a meeting.
- **Emergency button**: one table button; each player can use it a set number of times (default 1), after a start delay of 15 s (cooldown default); no use while a critical sabotage is running (guides agree; some say lights too).
- **Sabotage** (impostor): reactor and oxygen (critical: crew must fix before a countdown, which depends on the map: 30 s Skeld, 45 MIRA-sized, 60 Polus-sized, 90 Airship-sized per a fan guide; reactor needs two players holding panels at once), lights (crew vision shrinks; one player fixes in the electric room), communications (map and task details hidden until fixed), doors (a room's doors lock for about 10 s, separate cooldown). A sabotage cooldown applies to all of them.
- **Cameras and admin tools**: a room with security screens, a table showing where players are; these are what the crew uses to catch lies.

**Meetings and voting**
- **Discussion**: a free chat for a set time (default 15 s, long ones usually raised by hosts), everyone sees who called it and where the body lay.
- **Vote**: voting time default 120 s; each living player votes for one player or skips; most votes ejects; a tie ejects nobody; whether the ejected role is shown is an option (default true).
- **Ghosts cannot vote or talk** to the living.

**Survival and time**
- **Round clock**: none outside the sabotage countdown; a round ends when a side wins.

**Win and lose**
- **Crew wins**: all chores done (including by dead crew) or all impostors ejected.
- **Impostors win**: living impostors equal living crew, or a critical sabotage runs out.

**Saving and UI**
- **Lobby settings**: player count, impostor count (default 1, up to 3), map, speed, vision, kill cooldown, tasks counts, meeting count, discussion and voting time.
- **No saving**: every round is fresh; roles are random each round.

## 3. Themes and features

- **Tone**: light, cute, tense; cartoon crew in coloured suits, a quiet sci-fi workplace, humour in the arguing.
- **Setting kinds**: a spaceship, a research base, a moon outpost, an airship, a jungle camp (five maps by 2026; the 2018 launch had fewer).
- **Mode**: online party game for 4-15 players with free text or voice chat.
- **Customisation**: crew colour, hats and pets (cosmetic only).
- **Rounds are short**: about 10-15 minutes.

## 4. Level layout and count

Style, not any single map:
- A **map** is a hub of 10-16 rooms joined by corridors, with one central meeting room holding the emergency button. A fan guide counts 14 rooms for the first map (memory for the others).
- Every room holds at least one chore spot; chores of one kind are spread over the map so a route to finish them is a loop.
- **Vents**: linked groups of 2-3 vents placed in side rooms so an impostor can cross the map quickly; a vent opening must be hidden from the main hall's view.
- **Critical sabotage spots** (reactor, oxygen) sit far from the meeting room, forcing a run; the light switch room is near the middle.
- Maps are separate, chosen in the lobby; there is no progression: 5 maps as of 2026, each fully playable at once.
- Run length: one round is 10-15 minutes (memory); a session is many rounds.
- Our plan: **3 maps**, 12-14 rooms each, built from existing level pieces (`scifi_corridor_wall`, `airlock_door`, `scifi_door_frame`, `computer_console`, `crew_bunk`, `reactor_core`, `cargo_container`).

## 5. Everything with AI

In the original every other player is a human. In ours all of them are AI bots. Every bot has: a body (a replacement creature, never the original's bean), a colour modifier, a name from our own list, a memory of who it saw where and when, and a "suspicion" number per player.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Honest crewmate (the large majority; 4-15 players total, 1-3 impostors) | Walks to its next chore by shortest route, does it (about 5-15 s of standing still at the spot, memory), repeats; sees only inside the vision circle; notes who it sees (who, where, when); reports any body it sees at once; at a meeting tells what it saw (honestly, only what it noted); votes for the player with the highest suspicion, skips if all low; may press the emergency button if a trusted claim contradicts a bot's memory. | **Dwellers**: pick a rotating set of finished creatures as crew bodies, small ones: [`slime`], [`goblin`], [`imp`], [`rat`], [`spore_puff`], [`crab`], [`snow_slider`], [`mushroom_walker`]; each wears a colour modifier. Crew bodies use the `blob` or `humanoid` motion set. |
| A2 | Impostor (1-3 per round, random, secret) | Fakes chores (walks to chore spots, stands the right time, no progress); hunts alone: picks a lone target out of sight of other bots (a bot "sees" only inside vision range and facing walls), kills when no witness within vision of the kill spot, then walks away not running (a non-run exit), or vents out; waits out the 45 s cooldown near a crowd; sabotages to split a group or to bait a meeting; may self-report a body it killed ("find it first"); at a meeting lies using rules in A5. | Same bodies as A1 (impostors must look identical to the crew). One extra internal tag, no visible tell. |
| A3 | Ghost crewmate (killed or ejected) | Floats through walls; unseen; keeps doing chores (still counts for the progress bar); cannot speak or vote with the living; a ghost impostor can still sabotage but not kill. | Same body shown as a pale translucent copy [`ghost` styling as a modifier], bot keeps its chore route. |
| A4 | Witness bot at a kill | Sees the kill (inside vision range at the moment); runs straight to the meeting button or the nearest body report; at the meeting names the killer with high certainty (a real witness claim). An impostor bot that is witnessed must kill the witness too, or bluff first. | Same bodies. |
| A5 | **Accusations, lies and voting (the part bots must get right)** | **Accusing**: a bot accuses a player when (a) it saw that player near a body shortly before (within about 30 s, memory), (b) it saw them vent, kill or fail a visible chore (a "visual task"), (c) the player was alone with the body's last place per the bot's map logs, (d) the player's story contradicts another bot's, (e) the player went silent or voted late. **Lying (impostor bots)**: claim to have been doing a chore it could not have done (pick one that really exists near its true location), copy a real bot's alibi, accuse a real crew member with a made-up sighting that fits the time (never claim a sighting in a room the target could not reach), defend a teammate lightly but not too much (so a cluster of "defend" does not give impostors away), sometimes accuse the teammate when the teammate is already doomed. **Honest bots may be wrong**: each claim carries a confidence of 0.6-0.95; wrong claims at low confidence must happen so crews do not look perfect. **Voting**: each bot votes for the highest-suspicion player over a threshold; else skip; voting is staggered so they don't all vote at the same instant; crowds follow a loud accuser (a "pile-on" weighting); a tie ejects nobody. **Talking**: a short fixed set of templates ("I saw X in Y at about time Z", "I was doing chore C", "X is lying") shown as text lines in turns, spaced a few seconds; the human can type or pick lines. | The speech box is a **new UI** (our text-only), see section 9. |
| A6 | Difficulty of the bot (host settings) | Three levels: "easy" (low memory, no lying cleverness), "normal", "hard" (remembers all sightings, lies with consistent stories). Memory length and lying consistency are tuning values. | Data in `tune.json`-style table. |
| A7 | Automated, non-player: cameras and admin table | Shows rooms' movement; the bot checks them at a fixed rate and uses them as sources of sighting (crew side) or avoids them (impostor side). | Prop [`computer_console`] with a screen-light flicker. |

## 6. Goals and achievements

**Goals**: as crew, finish all chores or eject every impostor; as impostor, reduce the crew or let a critical sabotage run out. Lose conditions are the opposite. A round is won or lost in minutes; there is no campaign.

**Achievement kinds (our words)**:
1. Finish every chore you were given in one round.
2. Be the first to report a body.
3. Eject an impostor with a correct accusation.
4. Eject a crew member by mistake (a "wrong vote" tally).
5. Win as impostor without being suspected in a vote.
6. Make two kills inside 10 seconds.
7. Kill a player in a room full of others without being seen.
8. Use a vent to escape a witnessed kill.
9. Win a round as the last living crewmate.
10. Fix a reactor sabotage with seconds left.
11. Fix oxygen alone.
12. Win as a ghost (crew chores finished by dead players).
13. Survive a round without being voted for.
14. Be wrongly voted out and still see the crew win.
15. Talk a whole table out of the right impostor.
16. Play ten rounds.
17. Win on every one of the three maps.
18. See a kill and report it before the body is found by anyone else.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title "Among Us", "Crewmate", "Impostor"/"Imposter", "Sus", "Emergency Meeting" wording | Our title and role names, e.g. "Hushed Hands", "Dwellers", "Masks" (data in the record) |
| The bean-shaped character with a visor and backpack, its colours' set, hats and pets | Creature crew from section 5 with colour modifiers; cosmetic items are data, not copies |
| The specific maps (their names, room names and the exact floor plans) | Three new maps from the style rules in section 4; room names ours |
| The exact chore list (wiring, card swipe, fuel, download, asteroids, medbay scan and the rest) | Our own chore kinds: hold-and-wait, simple pattern puzzle, delivery trip, wire-matching variants made new |
| The kill animations, the red-skinned vote screen layout and the ejected-player cinematic | A new, calm banner with our own art; no copied animation |
| The music and sound effects (the "sus" stinger, the emergency sound) | Our own tracks from `assets/sounds`; no copy |
| Developer, publisher and brand marks | Not shown |

**Not-allowed list for the building agent**: no real map name or plan, no bean character, no named chore from the original, no original's meeting screen look, no original sound, no copy of the title's wording.

## 8. Match against what we already have

**Base it would run on**: Walking sim for the walking, the fixed level and the bots, with a new HUD and a new meeting screen. The block sandbox contributes creature AI and a text HUD, but is first person only and has no social features; chat, voting, and hidden roles do not exist in either base.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down view with a vision circle | `cam.offset` straight above; no vision limit | 30 | Overhead camera works; a vision-radius darkening effect is new (no post effects) |
| M2 Eight-way walking | Walking sim `_move` (4 m/s, WASD world-relative) | 80 | Tune speed; world-relative WASD is exactly what a top-down view needs |
| M3 Vents | none | 0 | New: a vent entity, enter, travel, exit |
| M4 Ghost movement and unseen | none | 5 | New: a no-collision state and a visibility flag |
| M5 Kill with cooldown | block sandbox melee (0.45 s, crosshair pick) | 30 | New: proximity kill, body left behind, 45 s cooldown, only on a hidden role |
| M6 Chores (task spots) | walking sim pickups, lever and lid, gates | 30 | Need mini-games and a per-player list; only hold/toggle exist |
| M7 Fake tasks | none | 0 | New: same spots, no progress |
| M8 Task progress bar | HUD text label only (walking sim) | 15 | New bar on the 2D layer (the sandbox HUD shows bars exist as drawing code) |
| M9 Body report and bodies | death bundle (sandbox) | 10 | New body prop and a see-it report trigger |
| M10 Emergency button and meeting count | none | 0 | New |
| M11 Sabotage set (reactor, oxygen, lights, comms, doors) | none | 0 | New: timers, shared fix spots, door locks |
| M12 Discussion chat | none (no dialogue boxes or speech bubbles) | 0 | New text lines and an input list |
| M13 Voting screen | sandbox screens (mouse-driven cursor UI) | 25 | Cursor UI exists only in the sandbox; port it |
| M14 Hidden role assignment | none | 0 | New: role record per player |
| M15 Win and lose conditions | `LEVEL CLEAR` goal text in the walking sim | 15 | Needs counters and two-sided checks |
| M16 Lobby settings | pause menu options | 15 | New options page, data-driven |
| M17 Sight and fog of what others see | none (creatures sense through walls) | 5 | New: line-of-sight with walls for bots |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Honest crewmate bot | walking-sim bot (A* over a 96 x 96 m grid, aims at next goal) | 40 | The route-to-goal logic is reused; memory and talk are new |
| A2 Impostor bot | sandbox creature hostile `_think` | 15 | Hunting by hidden rule, not rush; new planner |
| A3 Ghost bot | none | 5 | New |
| A4 Witness behaviour | none | 0 | New |
| A5 Accuse / lie / vote | none | 0 | New: memory table, suspicion, template speech, voting; biggest item |
| A6 Bot skill levels | `tune.json` edits | 40 | Data values, once the planner exists |
| A7 Camera/admin props | `computer_console` model | 50 | Model fine; the live view is new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Hub map with 10-16 rooms | fixed level with level pieces from the editor | 55 | Hand-build with the editor; no doors that lock, no vents |
| F2 Three maps | level chain `next` (no record uses it) | 40 | Three records; chain by choice not by progress |
| F3 Round loop, random roles each round | main menu NEW GAME, no round restart | 15 | New round controller |
| F4 4-15 players as bots | none | 10 | Bodies exist (colour modifiers on creatures); crowd logic new |
| F5 Light and dark rooms, vision | light level system, torches (sandbox only) | 20 | Walking sim has no light levels |
| F6 Crew body variety | finished creature models | 85 | Use models in section 5; colour modifiers per memory note (applied at run time) |
| F7 Sounds (alarm, vent, kill) | 54 sound ids incl. `enemy_alert`, `door`, `lever` | 70 | Reuse; add a vent and meeting stinger |
| F8 Achievements | `achievements.cpp` data list | 60 | New data list; new counters (kills, ejects, chores) need stats |
| F9 Saving | not needed | 100 | Nothing to save beyond stats |
| F10 Map screen | none | 0 | New 2D overlay |

**Counts**: mechanics 17 rows, AI 7 rows, features 10 rows = 34 rows. At 80 or more: M2, F6, F9 = **3 of 34 (about 9%)**.

## 9. To build (everything under 80)

**Code** (ordered by how much it unblocks)
1. **Social round engine**: role assignment, rounds, win checks, meeting and vote, bodies, report (lifts M5, M9, M10, M13, M14, M15, M12, F3).
2. **Bot memory and talk** (suspicion, sightings, templates, lie rules in A5), including line-of-sight checks (lifts A1-A6, M17).
3. **Chore system**: spots, per-player lists, fake chores, a few mini-games, progress bar (M6, M7, M8).
4. **Sabotage set and door locks and fix spots** (M11).
5. **Vision radius with wall blocking** and a top-down follow camera (M1, F5, M17).
6. **Vents and ghost state** (M3, M4, A3).
7. **Lobby settings page and player count** (M16, F4).
8. **Achievement counters** (F8).

**Model / art**
- Pale ghost modifier, body-lying pose (a "fallen" look) for every crew model (M9, A3).
- Vent cover prop, button table prop, light-switch panel, reactor panel pair (M3, M10, M11).
- Three map kits from existing level pieces; new chore props (`new model` each, five words).
- picture wanted: a crowd of ten coloured creatures in a corridor, to judge readability at 276 x 191.
- picture wanted: the meeting screen with speech lines and vote chips, for the HUD.

## 10. Not verified

- **Looked up**: Wikipedia (player count 4-15, up to 3 impostors, five maps as of 2026, win rules, roles added later, emergency meeting cannot be pressed during critical sabotages); the GitHub options document (defaults: kill cooldown 45 s, kill distance 1, discussion 15 s, voting 120 s, emergency meetings 1, emergency cooldown 15 s, tasks common 1 / short 2 / long 1, speed 1.0, crewmate vision 1.0, impostor vision 1.5, confirm ejects true, visual tasks true, impostor count 1); web-search summaries of fan guides for sabotage timers (30/45/60/90 s by map) and the doors lock (about 10 s) and the 14 rooms of the first map. These guide figures are second-hand and sources conflict on whether lights block the button and whether a body report ends a critical sabotage.
- **Still from memory**: chore time of 5-15 s, a round length of 10-15 minutes, the cluster of vent counts per map, the exact reach of the kill (given only as default 1), and how many rooms the non-first maps hold. Bot-memory windows (30 s) are our own design tuning, not original numbers.
- **Our project**: read only `WHAT_WE_HAVE.md`; no code opened. Scores trust its limits column.
- **Flag for owner**: hidden-role deception is the game's identity; we keep the mechanics and change look, name and chore list. The kill-then-report behaviour is also in the original's trademark; owner decides how close to stay.
- Page note: the Wikipedia fetch showed no instruction text aimed at me.
