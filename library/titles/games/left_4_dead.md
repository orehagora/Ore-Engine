# Breakdown: Left 4 Dead (2008, four-player co-op campaign; the other three survivors are AI here)

Facts came from Wikipedia, Valve's developer wiki search summary (Director option names), and search summaries; the rest is "(memory)".
Several wikis refused automated reads and a Valve PDF could not be read as text, so most Director and infected numbers are memory.
Our own facts come from `library/titles/WHAT_WE_HAVE.md` only. Edition: the first game (2008) only; the sequel's extra infected, melee weapons, finale rules and its Director changes are left out.

## 1. Core idea

Four survivors walk a linear route through a ruined town toward a safe room, fighting waves of fast, weak infected and a
few special ones that each break the group in a different way (grab, pin, blind, crush). A hidden "Director" watches how
stressed the team is and times the waves: build up, peak, then a quiet stretch. Cannot be removed: the Director's
pacing, the teammates who must help each other up, the special infected that need a rescue, and the safe-room end point.

## 2. Mechanics

**Camera and view**
- **First person**, a weapon in hand; a silhouette outline shows teammates through walls and shows items to pick up (memory).
- **Pain hints**: red screen edge when hurt, black and white view when incapacitated (memory).

**Movement**
- **Walk, run, crouch, jump**: standard speeds (memory); no sprint (memory).
- **Ladders and ledges**: climb ladders; a survivor hanging from a ledge needs a pull-up from a teammate.
- **Shoved**: you can shove (melee push) with a button to knock back enemies at close range, with a cooldown that grows with repeats (memory).

**Combat**
- **Firearms**: everyone starts with a pistol with unlimited ammo (Wikipedia); at the start of a campaign each player picks a submachine gun or a pump shotgun (Wikipedia); later finds: an assault rifle, a semi-automatic shotgun, a hunting rifle (Wikipedia).
- **Grenades**: a burning bottle or a noise bomb that draws common infected away (Wikipedia names Molotov or pipe bomb; here we use a "flame jar" and a "noise box").
- **Friendly fire**: allies take reduced damage from your shots, rising with difficulty (memory).
- **Headshots**: kill commons at once (memory).

**Resources**
- **Carry limits**: three items: a grenade, a first-aid kit, pain pills (Wikipedia).
- **Health**: 100 points (memory); first-aid heals most of the missing health (memory); pain pills give temporary health that fades (memory).
- **Incapacitation**: at zero health you are down; you can use only the pistol; a teammate can heal you (Wikipedia); the third time kills you (Wikipedia).
- **Death and rescue**: in campaign a killed survivor respawns in a closet and must be freed by a teammate (Wikipedia).
- **Ammo piles**: a stack of ammo you grab to refill; the pistol never runs out.
- **Team loss**: if all human survivors are incapacitated, the level restarts (Wikipedia); in our single-player the "humans" are the one player.

**The Director (what to build)**
- **Intensity**: a number for each survivor and the team, raised by damage taken, nearby infected, being incapacitated, and special infected attacks; it decays when nothing is happening (Valve summary, details memory).
- **Phases**: build up (infected appear and mobs can spawn only here, per Valve's developer wiki), peak (sustain), peak fade, relax (quiet).
- **Timings**: a minimum build-up of 15 s by default; sustain-peak range examples of 5-10 s; a mob size of 30 in an example script (Valve developer wiki search summary). Relax is about 30-45 s (memory).
- **Spawns**: infected spawn out of sight, near the team's route, never inside a line of sight; each special type has a cap (an example script shows a Hunter cap of 2 (second game's script, treat as memory)) and a delay between spawns (memory).
- **Mobs**: a sudden horde of common infected; arrives by a timer in the build-up or by a panic event (an alarm, a lift, a gate) (memory).
- **Items**: the Director also places health and ammo and varies them to the team's state (Wikipedia: places enemies and items by each player's situation, status, skill and location).
- **Difficulty**: four settings that scale damage, counts and friendly fire (memory).

**World rules**
- **Safe room**: a closed door; all living survivors must be in it; it saves progress and resupplies (memory).
- **Panic events**: pressing an alarm or a button calls a long mob wave (memory).
- **Campaign**: 4 original campaigns of 5 levels each (Wikipedia); safe rooms between levels.

**Saving and UI**
- Health bars for all four, an item slot row, teammate names via outline; chapter name card.
- Modes: campaign, versus, survival, single-player (Wikipedia). We cover campaign and single-player; versus and survival are optional.

## 3. Themes and features

- A collapsed city after a plague: streets, a hospital roof, a rail line, a river farm, an airport.
- Tone: grim, dark humour, rain and dusk, flares and stuttering lights.
- Voice banter between survivors, more than 1,000 voice lines each (Wikipedia).
- Safe rooms as light-filled rest points.
- Campaign structure: an escape run to a vehicle at the end of each campaign.

## 4. Level layout and count

- **Counts**: 4 original campaigns of 5 levels (Wikipedia) = 20 levels; extra downloadable campaigns of 2 and 3 levels (Wikipedia); Survival maps: the Survival Pack added 16 (Wikipedia).
- **Level shape**: a long mostly one-way route with side rooms and loot, ending in a safe room; one or two open areas per level for big mobs; a final level with a "hold and wait for rescue" event (memory).
- **Run length**: 20-75 minutes a campaign, by difficulty (Wikipedia).
- **Progression**: levels in a fixed order; each safe room unlocks the next.
- **Style**: no layout is copied; we keep one-way routes, a safe room every level and a finale.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Common infected (the mass) | Wander in idle packs; notice by sight or sound within about 15 m (memory); run at you very fast; claw 1 hit each; light health (dies to about a shot or two, headshot at once (memory)); mobs of 30 (Valve example) swarm from all sides; attracted by noise bombs | **Scrabble runner** [`alien_crawler` as small, retinted pale] or [`rat`]: knee-high swarming critters in packs. |
| E2 | Hunter (special) | Leaps from a distance onto a survivor, pins and claws; pinned survivor needs a teammate to shoot or shove it off; low health; jumps from ledges; heard by a growl before | **Rooftop lunger** [`shadow_hound`]: lean hound that crouch-pounces; pins; low health. |
| E3 | Smoker (special) | Stays at range (about 10-15 m (memory)), shoots a tongue that drags a survivor away; teammates cut the tongue by shooting the smoker or the tongue; releases a smoke cloud on death; low health | **Spore stalker** [`carnivorous_plant`, mobile new variant]: rooted-looking plant that lashes a vine and drags; puffs a cloud on death. |
| E4 | Boomer (special) | Slow, bloated; vomits on survivors, which attracts a mob and blinds the player; bursts on death, covering nearby survivors; very low health | **Gas bladder** [`jellyfish`, ground-hovering]: a drifting sac that spews bile and bursts. |
| E5 | Tank (special) | Huge; runs at a survivor; throws chunks of concrete; heavy health (thousands (memory)); very high damage; knocks survivors flying; fire damages it over time; one at a time; drops down from music cue | **Quarry colossus** [`stone_golem`] with torn rubble thrown; heavy health; fire hurts. |
| E6 | Witch (special) | Sits crying in a fixed spot; startled by light, noise, or getting close; then a fast single charge that incapacitates in one or two swipes (memory); never chases far; high health | **Weeping shade** [`ghost`]: a hooded figure that sobs; a flashlight startles it; charges once. |
| E7 | Survivor AI bots (the three teammates) | See below | **Bot team** (below) |

**Behaviour patterns**: 1. mass runner with sight/sound notice; 2. pouncer; 3. puller at range; 4. exploding vomiter; 5. giant with thrown objects and charge; 6. startled sitter; 7. noise-attracted chase; 8. pin and rescue; 9. mob timer.

### Survivor bots (the three AI teammates), how they must play

- **Follow**: stay within about 5-10 m of the human along the route; run ahead to the next safe room if far away (memory).
- **Shoot**: shoot the nearest infected in the crosshair cone; prioritise specials over commons; use a pistol if empty.
- **Rescue**: shoot a pinning infected off the player first; free a hung or incapacitated survivor; use first-aid on the player when the player is below a share of health (memory).
- **Threats**: throw a noise box at a mob; set a flame jar down in a doorway when 10+ infected are near (memory).
- **Items**: pick up health and ammo; heal themselves when low; share spare items.
- **Never**: pass the human through a safe-room door without waiting for them.

### Director (the AI that paces everything) — the AI that must be built

Inputs: per-survivor intensity from damage, kills, nearby infected, incapacitations, deaths, and special infected hits; team-wide average.
Outputs: phase (build up, sustain peak, peak fade, relax); mob timer; special-infected spawn choices and caps; item placement.
It must spawn only out of sight along the route ahead or behind; never spawn when the team is in a safe room; choose specials that
complement each other (a puller with a pouncer); and give a relaxed pause when the team is hurt.

## 6. Goals and achievements

- **Goal**: reach each safe room, finish the campaign by escaping in the finale.
- **Lose**: all survivors dead or incapacitated; in single-player, you restart the level.
- Achievement kinds: first safe room, first headshot, first special killed, a Tank killed, a Witch startled and survived, a Witch killed with one shot (memory), rescue a teammate from a pin, heal a teammate, finish a level with no incapacitations, a campaign on the hardest difficulty, a noise-box mob drawn off, set a mob on fire, 200 kills, kill 10 specials in one level, finish with full health, use the pistol only, a perfect finale, free a teammate from a closet, kill a Tank with fire only.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The four named survivors | **Ore** plus three streamer-kit presets as bots |
| The infected names and looks (the five specials and common infected) | Section 5 creatures with new names |
| Every campaign, town, safe room and chapter name | New names; counts and style only |
| The Director's brand name | "Pacer" (our own name) |
| The weapons' real-world brands and exact kit list | Generic rifles and shotguns, our own names |
| Music cues for each special, the voices, the banter lines | Own sound ids; none copied |
| The setting of a specific plague story | A neutral invented one |

Not-allowed list: no original survivor, infected name or design, campaign, level, or voice line; no brand weapons; no layout copies.

## 8. Match against what we already have

**Read first:** the base is the **block sandbox**: first person, melee, bow, creature AI with chase, ranged, windup and area attacks, health 20, death bundle, day and night. It has no guns, no bots that fight as teammates, no Director, no pins or grabs, no incapacitation state.

### Mechanics

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | sandbox first person | 90 | Same |
| M2 Outline through walls | none | 5 | Shader outline |
| M3 Walk, run, jump, crouch | sandbox mover | 70 | Crouch only missing |
| M4 Shove | creature knockback exists; no player shove | 20 | Short push button |
| M5 Firearms with ammo | bow (draw, arrow, speed, ammo count) | 40 | Instant ray, reload |
| M6 Grenade types | boomer area attack (data attack) | 25 | Thrown item |
| M7 Three carry slots | inventory 36 slots | 50 | Slots lock |
| M8 Health and first aid | hp 20, food heals | 55 | Heal items |
| M9 Pain pills (temporary health) | none | 10 | Fading buffer |
| M10 Incapacitation then death | knocked out state, bundle | 30 | New downed state |
| M11 Teammate revive | pet fights only | 5 | Revive action |
| M12 Closet rescue | none | 0 | Rescue point |
| M13 Friendly fire scaling | none | 0 | Rule |
| M14 Director intensity | none | 0 | New system |
| M15 Phases and mob timer | `_try_spawn` (caps, timers) | 25 | Replace with state machine |
| M16 Out-of-sight spawn along route | spawns 16-32 m away | 45 | Route bias |
| M17 Panic events | none | 0 | Trigger objects |
| M18 Safe room | bed and hut | 25 | Door and save |
| M19 Items placed by Director | village chest | 15 | Placer |
| M20 Campaign of levels | level chain `next` | 35 | Chain exists in walking sim |
| M21 Difficulty settings | creature tune values | 40 | Data |
| M22 Headshot | none | 0 | Hit zones |
| M23 Achievements | `achievements.cpp` | 70 | Data |

### AI things

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Common mob | `zombie` hostile, spawn caps 8 | 45 | Faster, packs of 30 |
| E2 Pouncer | `shadow_hound` pack, teleport | 30 | Leap and pin |
| E3 Puller | ranged creature | 20 | Drag |
| E4 Vomiter | boomer area, windup | 40 | Attract effect |
| E5 Giant | `_boss` slam and volley | 50 | Throw rubble |
| E6 Startled sitter | neutral, anger on looked_at | 65 | Fits near exactly; sob and charge |
| E7 Survivor bots | sandbox bot, pet fights | 25 | Squad logic |
| Director | spawn pool only | 15 | New |

### Features and layout

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Linear route levels with safe rooms | fixed level of `items`, hand-built blocks | 30 | Build |
| F2 20 levels | level chain | 20 | Many levels |
| F3 Ruined city look | PS1 and town pieces | 60 | Models exist |
| F4 Rain/dusk ambience | none (no weather) | 15 | Fog tint |
| F5 Voice banter | none | 5 | Sounds |
| F6 Finale hold-out | boss event | 25 | Scripted |

Counts: mechanics 23, AI things 8, features 6 = 37 rows. At 80 or more: 1 (M1) of 37 (3%).

## 9. To build (everything under 80)

Code:
1. **Director** (M14, M15, M16, M17, M19, E1, E2, E5) – lifts most rows.
2. **Firearms with instant hits, reload and head zones** (M5, M22, E1).
3. **Downed state, revive and rescue** (M10, M11, M12).
4. **Bot squad** (E7).
5. **Pin and drag attacks** (E2, E3) and the safe-room save (M18).
6. **Level chain of 20 routes** (F1, F2).

Model / art:
- Scrabble runner, rooftop lunger, spore stalker, gas bladder, quarry colossus, weeping shade (some are retints of existing models).
- picture wanted: an outline shader look for teammates through walls.

## 10. Not verified

- Looked up: Wikipedia (campaign counts, survivor count, special infected list of five, incapacitation, carry slots, weapons, modes, 16 survival maps), Valve developer wiki via search summary (phase names, 15 s build-up, 5-10 s sustain peak, mob size 30 example; one example script was from the second game).
- Still from memory: all health numbers, damage, health values for specials, the Director's relax time (30-45 s), infected notice range, smoker range, pill rules, shove cooldown, friendly-fire scaling, the Witch's number of swipes, difficulty tuning, crouch and sprint rules.
- Valve's AI paper could not be read as text; reading it would settle the Director numbers.
- Read in our project: only `WHAT_WE_HAVE.md`.
- Owner decision flag: the Hunter-pin and Smoker-drag behaviours and the crying Witch are the game's trademark; kept as mechanics with different looks and names.
- No page text addressed me.
