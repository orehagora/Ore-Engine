# Breakdown: Journey (2012, single player; the one anonymous companion is AI)

Facts came from Wikipedia and web-search summaries (StrategyWiki and Fandom refused or were skipped); the rest is marked "(memory)".
Our own facts come from `library/titles/WHAT_WE_HAVE.md` only. Edition: the 2012 PS3 original; the later PC and PS4 releases are not covered.

## 1. Core idea

A wordless, short, linear walk across a desert toward a far mountain, in third person. You cannot fight. You move, jump,
call out one musical note, and use a scarf that gives short flights. Calling near dull cloth wakes it into bridges and
lifts; glowing symbols lengthen the scarf. One other traveller (here an AI) joins and leaves; the two of you can only call
to each other. Cannot be removed: no talk and no text, the one-note call, the scarf flight charge, a linear route of
sections ending at the mountain, a few hostile things that only tear scarf, and a mood arc from warm to bleak to bright.

## 2. Mechanics

**Camera and view**
- **Camera**: third person, trails the figure, tilted by stick; a motion-tilt option exists (Wikipedia).
- **Pictures for controls**: controls are taught with symbols, no text (Wikipedia).

**Movement**
- **Walk**: analogue stick, slow trudge through sand; sand slopes can be slid down (memory).
- **Jump**: one button (Wikipedia).
- **Scarf flight**: brief flight that uses a charge shown as glowing runes on the scarf; charge refills near floating cloth and by other means (Wikipedia). Flight time per charge is (memory) about 1-2 s at start length.
- **Scarf length**: touching glowing symbols lengthens the scarf and the flight time (Wikipedia); 21 symbols in the game (search summary, one source).

**Calling (the only "action")**
- **Call**: one button; a note in tune with the music; length and loudness follow how long it is held (Wikipedia).
- **Waking cloth**: calling near grey cloth turns it red; it can free magic cloth, form a bridge, or lift you (Wikipedia).
- **Companion call**: calling is the only way to talk to the other traveller; symbols appear above heads when calling (Wikipedia).

**Combat**
- None. The figure has no visible arms (Wikipedia). Stone creatures in later sections tear pieces off the scarf when they see you (Wikipedia); each lost piece is lost flight (memory).

**Resources**
- **Scarf charge**: the one meter; fills by the companion's nearness (the two scarves charge each other, Wikipedia) and by floating cloth.
- **Robe patterns**: new robe patterns are earned across playthroughs; the white robe needs all 21 symbols over one or several runs (search summary).
- **Glyphs**: 10 ancient murals to uncover for one achievement; they are optional (search summary).

**World rules**
- **Sand and wind**: dunes slope and carry you; wind in the cold section slows you and drains the scarf (memory).
- **Companion rule**: the other traveller cannot hurt you or block you, and the game never needs their help (Wikipedia); if you finish a section together you stay paired into the next, otherwise you are matched anew (Wikipedia).
- **Time**: no clock; the sun position moves along the route (memory).

**Saving and UI**
- **Save**: checkpoints at the end of each section; the whole run is one sitting of 2-3 hours (Wikipedia).
- **UI**: no HUD; the scarf is the only gauge; credits list the names of those who met you (Wikipedia).

## 3. Themes and features

- A wide, warm, nearly empty dunescape with half-buried ruins and floating cloth.
- A slow, quiet mood; music that follows your calls and your progress.
- A bright underground section, a flooded ruin, a snowy climb, and a final bright summit (memory for section order).
- Companion meeting and parting as the emotional core.
- Hostile stone machines that patrol ruins.
- Robe patterns as a keepsake.

## 4. Level layout and count

- **Counts**: a handful of linear sections, usually listed as seven (memory; the Wikipedia article gives no count), 2-3 hours total (Wikipedia).
- **Layout style**: one path forward, each section a single large open play space with one puzzle-like gate (cloth to wake) and one scenic beat; short cutscene between sections (search summary).
- **Progression order**: fixed; each section's exit opens when you reach a marked doorway; no backtracking.
- **Hidden things**: symbols off the main path; glyphs behind small detours.
- **Ending**: the climb ends in a short fade; the run restarts from the start dune.
- **Style we keep**: seven big open play spaces, one clear forward line, one hidden detour per section, one companion meeting per section.

## 5. Everything with AI

Health class: none; nothing dies. Hits take scarf pieces.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The other traveller (here AI) | Appears at set meeting points; walks the same route; stays within about 10 m (memory) of you; calls back when you call; jumps and flies near you; recharges your scarf when within about 3 m (memory); leaves after a section end or by chance; when you are lost, it waits | **Pilgrim companion** [`s_hero` or `s_pupil` body, retinted, wearing a long scarf; new model for the scarf]: the bot must call every 15-25 s, follow within 10 m, wait at gates, and never block or harm |
| E2 | Small flying cloth creatures | Drift in loops; some approach and give a short ride or a charge; harmless | **Ribbon drifter** (new model: flat paper-kite ribbon, two tails) |
| E3 | Floating red cloth strips | Fixed in air; refill scarf charge when touched | **Ribbon charge** (new model: loop of red ribbon; a prop) |
| E4 | Large flying cloth creature (one big, a guide) | Swoops in a path past you; a scripted event; harmless | **Sky ray** [`jellyfish` retinted] flying a fixed route |
| E5 | Ground stone guardians (ruined machines) | Patrol or stand; see by a cone (about 12 m, memory); a beam sweeps; on sight, charge and tear scarf pieces; one hit each; cannot be killed | **Rust sentries** [`wheel_sentry`, `hover_mine`]: patrol a cone, tear a scarf piece on touch, flee when you hide behind a wall |
| E6 | Flying stone guardians (a larger kind, later) | Circle over open ground with a spotlight; dive when you are in the open; break scarf pieces; you can hide under cloth shelter | **Spotlight drone** [`security_drone`]: circles and dives; hidden in shade |
| E7 | The huge sand creature (a buried leviathan, a scripted pass) | Rises from sand in a set section, slides at you through the sand, passes under; a set-piece | **Sand eel** [`sand_worm`] scripted set piece |
| E8 | Fish-like flying cloth in the underground cavern | Swim through air along fixed paths; harmless | **Glass fry** (new model: tiny glowing fish) |
| E9 | Ambient creatures: birds in flocks | Fly in flocks | **Small bird** [`bird`] flocks |

Behaviour patterns (for the building agent):
1. Companion follow-and-wait; 2. Companion call-and-answer; 3. Companion meet and part; 4. Cone patrol with scarf tear; 5. Spotlight circle and dive; 6. Scripted set piece pass; 7. Drifting harmless creature; 8. Charge refill prop; 9. Waiting at a gate; 10. Ambient flock; 11. Cloth wake on call; 12. Wind push zone; 13. Slide-down slope zone; 14. Checkpoint save; 15. Section handoff cutscene; 16. Hidden symbol trigger; 17. Glyph reveal; 18. Pairing roll across sections (AI companion appears or not; no matching, only a roll); 19. Hide under shade; 20. Scarf-piece loss and restore.

## 6. Goals and achievements

- **Goal**: reach the mountain's summit.
- **Lose**: nothing; a lost scarf piece only shortens flight. At the cold climb, exhaustion falls you to a rest, then you continue (memory).
- Achievement kinds: first call, first flight, wake first cloth, first symbol, all symbols in one section, all 21 symbols, first guardian escape, first companion meet, pair through two sections, pair through the whole run, reach each section end, uncover 10 glyphs, white robe, finish within 2 hours, finish without a lost scarf piece, call 100 times, ride a cloth creature, reach the summit, new robe pattern.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The robed figure and the red scarf | A new pilgrim in a different cloak, a long blue-green banner (new model) |
| The mountain, desert, ruined city and each section's set pieces | Invented places; style, counts only (section 4) |
| Murals and story pictures | Invented murals; only the idea |
| The musical score and call sound | Our own music; not copied |
| Glowing symbols and symbol shapes | Our own shapes |
| Guardian designs and the leviathan | Section 5 replacements |
| The credits list of players | Our own list of AI "met" names |
| Game name and publisher, studio | Not used |

Not-allowed list for a building agent: no original level, figure, mural, symbol, song, text or place; no copy of a section's layout.

## 8. Match against what we already have

**Read first:** the base is the **walking sim** (third person, fixed levels, no combat) which fits almost everything here. The only parts needing the sandbox are creature AI; none of it needs a health bar. Missing: free flight, a charge meter, a call, cloth, a companion AI.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person camera | walking sim follow camera | 55 | Add stick-tilt and trail |
| M2 Walk | walking sim `mover` | 85 | Tune speed down |
| M3 Jump | walking sim jump | 85 | Data |
| M4 Scarf flight (charge, glide) | none (no double jump or glide) | 5 | Flight state with charge |
| M5 Scarf length by pickup | pickups, no counter on the body | 30 | Counter, a length that grows |
| M6 Call (note by hold time) | `jump`, `dash` sounds, no call | 15 | New action and sound by length |
| M7 Cloth wake on call | lever/door props | 10 | Trigger by call near a prop |
| M8 Companion call and answer | none | 5 | Event pair |
| M9 Scarf recharge by nearness | none | 0 | Shared meter rule |
| M10 Scarf tear by guardian | `hurt` for the player in sandbox | 20 | Lose length, not health |
| M11 Slide on slopes | walking sim slopes over 45 degrees are walls | 10 | Slide rule |
| M12 Wind and sand push zones | none | 5 | Zone force |
| M13 Section checkpoints | sandbox save, `next` chain | 45 | Per-section save in walking sim |
| M14 Robe patterns unlock | achievements data, preset parts | 40 | Unlock by data |
| M15 Glyph reveal | pickups, `notables` | 40 | Reveal rule |
| M16 No HUD, picture controls | HUD text label only | 70 | Hide label |
| M17 Music following progress | two music loops | 25 | Layers per section |
| M18 Achievements | `achievements.cpp` | 75 | Data |
| M19 Scripted camera cuts | none | 10 | Cutscene camera |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Pilgrim companion | pet follow, sandbox only | 30 | Follow, wait, call, recharge; move to walking sim |
| E2 Ribbon drifters | `bird`, flyer motion | 35 | Fixed loop, new model |
| E3 Ribbon charge props | pickups | 40 | Recharge on touch |
| E4 Sky ray | `jellyfish` flyer | 40 | Fixed route flight |
| E5 Rust sentries | hostile, `hover_mine`, `wheel_sentry` | 30 | Cone patrol; no damage but scarf |
| E6 Spotlight drone | `security_drone` model, `ranged` | 25 | Circle and dive |
| E7 Sand eel | `sand_worm` model | 20 | Scripted pass |
| E8 Glass fry | `fish` model | 40 | Flock path |
| E9 Bird flocks | `bird` | 45 | Group flight |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Seven linear sections | fixed level of `items`, `next` | 50 | Chain of 7 records |
| F2 Desert dunescape | endless smooth world, dunes biome | 55 | Tune ground |
| F3 Ruin pieces | `sandstone_wall`, `broken_pillar`, `dune_arch` | 80 | Pieces exist |
| F4 Underground, flooded and snowy sections | `cave_mouth`, `ice_spire`, `igloo`, `frozen_pond_edge` | 70 | Pieces mostly there |
| F5 Gates between sections | `goal_arch`, `iron_gate` | 85 | Data |
| F6 Cutscenes | none | 10 | Camera script |
| F7 Quiet mood audio and colour | sky, fog | 55 | Per-section values |
| F8 Credits roll | none | 10 | Text roll |

Counts: mechanics 19, AI things 9, features 8 = 36 rows. At 80 or more: 4 of 36 (11%): M2, M3, F3, F5.

## 9. To build (everything under 80)

Code:
1. **Scarf flight, length and charge, scarf tear** (M4, M5, M9, M10).
2. **Companion AI in the walking sim** (E1, M8, M9).
3. **Call action and cloth wake** (M6, M7).
4. **Section chain with checkpoints and cutscene camera** (F1, M13, M19, F6).
5. **Zones: slide, wind, shade** (M11, M12, E6).
6. Cone patrol and circling flyers (E5, E6, E7); music layers (M17, F7).

Model / art:
- A scarfed pilgrim body, ribbon drifter, red ribbon loop, glass fry, glowing symbol shapes.
- picture wanted: a long banner scarf in flight, for the modeller.

## 10. Not verified

- Looked up: Wikipedia (2-3 hours, controls, scarf and cloth, symbols and companion rules, stone creatures, no arms); web-search summaries (21 symbols, 10 glyphs, white robe, chapter notes).
- Still from memory: number of sections (seven), flight time per charge, scarf tear loss, guardian sight range, companion distances, wind rule, exhaustion rule, section order and set pieces, checkpoint rule.
- StrategyWiki, Fandom and Giant Bomb were not fetched (refuse automated reads).
- Read in our project: only `WHAT_WE_HAVE.md`.
- Owner decision flag: the stone-guardian-tears-scarf idea and the call-and-recharge pairing are the game's trademarks; kept as mechanics with different look, name and wording.
- No page text addressed me.
