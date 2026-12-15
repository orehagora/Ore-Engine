# Breakdown: Back 4 Blood (2021, four-player co-op campaign; the other three Cleaners are AI here)

Facts came from Wikipedia, Turtle Rock's own AI dev diary, Game Developer (card system article), PCGamesN (acts), GameRant (corruption cards), gamepressure-style guides and search summaries. Fandom, Steam and one Windows Central page refused or came back empty, so many numbers are "(memory)".
Our own facts come from `library/titles/WHAT_WE_HAVE.md` only. Edition: the base game as released in 2021 plus the offline-campaign update; the three paid expansions (extra Cleaners, hives, an extra act, four extra enemies, two more acts) are left out.
Compared with `library/titles/games/left_4_dead.md`: that file is thin (23 mechanics, 6 enemies); the differences below are the part this file adds.

## 1. Core idea

Four Cleaners fight through a long, mostly one-way chain of levels to a safe room, against swarming common Ridden and a larger cast of special Ridden that grab, pin, blind, crush or alert the horde. Before each run each player builds a deck of up to 15 perk cards, and an AI Director plays its own "Corruption" cards against the team at the start of each level. Copper found in the level buys healing, ammo and gear at the safe room. Cannot be removed: the horde plus special-Ridden pressure, the Director's card-driven pacing, the downed-and-rescue loop, and the safe-room / copper economy.

### What differs from the Left 4 Dead breakdown (mechanically)

- **Cards on both sides**: players bring a 15-card deck; the Director deals Corruption cards that change enemy rules. The older game has only a pacing Director and no player build.
- **More special kinds**: about 18 special Ridden (grouped into three families plus loners) against five specials; many have weak points (arm, neck) that change how to kill them.
- **Trauma**: damage lowers your maximum health until a station fixes it. The older game has temporary health only.
- **Copper economy**: money found in the level buys items between levels; the older game gives pick-ups only.
- **Awareness model**: Ridden have vision cones, per-type hearing ranges, noise from shots, steps and doors, and an ambush state. The older game's infected simply notice at a range.
- **Meta progression**: supply points unlock cards in "supply lines"; difficulty has three tiers and a Classic mode with no cards. Not in the older game.
- **Bots**: the three teammates are bots when no humans fill in; the older game also has bots, but here they are part of the sold feature list (solo and offline play).
- **Versus**: Swarm lets four players play the mutated Ridden against four Cleaners (8 players), with the Ridden side chosen by players rather than the Director.

## 2. Mechanics

**Camera and view**
- **First-person shooter view**: weapon in hand, over-the-shoulder look; downed view changes (memory).
- **Teammate outlines and item highlights (new mechanic)** through walls (memory).
- **Pings (ping markers)** to mark items and threats for teammates (memory).

**Movement**
- **Walk, sprint, crouch, jump**: sprint and melee draw from a stamina bar (memory); team stamina pools are card-affected (memory).
- **Vault and climb** low obstacles and ladders (memory).
- **Shove or melee swing (knockback)**: pushes common Ridden back at stamina cost (memory).

**Combat**
- **Firearms (shooting)**: pistols, SMGs, rifles, shotguns, snipers and LMGs (memory for exact count); two main weapon slots plus a sidearm (memory).
- **Ammo and reload**: magazine, reserve ammo, ammo piles and ammo stations (memory).
- **Attachments (equipment)**: sights, magazines, barrels bought or found; weapons have rarity tiers (memory).
- **Melee weapons (melee attack)**: a slot with its own swing, stamina cost and durability (memory).
- **Throwables (throwing)**: grenade-class items that distract or hurt (memory).
- **Weak points (new mechanic)**: shooting a swollen part of one special Ridden removes its crushing arm; another dies fast to a neck shot (guide summaries).
- **Friendly fire (new mechanic)**: allies take reduced damage that rises with difficulty (memory).
- **Turrets and gadgets (new mechanic)** on the map or in shops (memory).

**Health and downed state**
- **Health and trauma (new mechanic)**: damage also lowers a maximum-health cap (called trauma); ordinary bandages do not repair the cap; first-aid stations do (guide summaries).
- **Healing items**: bandage, pain pills (temporary health), medkit; beta prices 150, 100 and 500 copper (guide summary, may have changed).
- **Health stations (healing items)**: at least one per level, several charges (guide summary).
- **Downed and revive**: a downed Cleaner is revived by a teammate holding interact; one card makes it quicker (guide summary).
- **Death and rescue (new mechanic)**: a dead Cleaner returns when the squad reaches a rescue point or the next safe room (memory).
- **Run failure (new mechanic)**: whole squad downed or dead ends the level attempt (memory).

**Resources and economy**
- **Copper (shops)**: money found, spent at the safe room's shop on items, ammo, weapons (Wikipedia: copper spent on upgrades and items).
- **Supply points (unlockables)**: earned per level, spent on supply lines to unlock cards (Game Developer; 3 lines open at the start).
- **Supply lines (unlockables)**: each groups cards around a play style; time-limited merchant lines were added later (search summary).

**The card system**
- **Player deck (deck building)**: starts as a 7-card deck, grows to 15 (Game Developer); cards give stat changes, ability changes or rule changes; rule-changing cards were liked more than plain stat cards.
- **Hand per act (card hand)**: players draw a hand at the start of each act and pick which to activate (Game Developer; hand size not found).
- **Corruption cards (card effects)**: the Director plays cards at the start of each level, scaled by difficulty and by past performance, more over a chapter (GameRant). Five groups: common-Ridden changes, special-Ridden changes, challenge-and-reward cards, event cards, finale cards (GameRant).
- **Common-Ridden cards (card effects)**: over a dozen; examples change blood to acid or make headshots explode (GameRant).
- **Special-Ridden cards (card effects)**: stronger health, speed or attacks, or a new effect such as spit that blinds and slows or a stalker that heals on hit (GameRant).
- **Challenge cards (card effects)**: a side goal (e.g. finish without setting off alarms) pays a copper bonus (GameRant: 500 copper for one example).
- **Event cards (card effects)**: extra hordes, alarms, or a flock of birds that can be startled (GameRant).
- **Finale cards (card effects)**: change how a level ends (hold out, or escape with a horde behind you) (GameRant).
- **Classic mode (new mechanic)**: removes cards for new players (Wikipedia).

**The Director and world rules**
- **Horde pacing (enemy waves)**: it decides how many Ridden, which specials and where they spawn (search summary); phase names and timers are not in the sources read (memory).
- **Ridden awareness (vision cones)**: three states: wander, alert, ambush. Alert comes from a vision cone with a close guaranteed-notice zone, from sound (each type has its own hearing range; unsuppressed shots are far louder than steps; doors and Cleaner actions make noise) or from taking damage (Turtle Rock dev diary).
- **Target choice (creature pathfinding)**: most common Ridden take the shortest path to the nearest Cleaner and re-check for a nearer one; some specials hold a target until they have hit it; ambush types hide first (dev diary).
- **Alarms and triggers**: car alarms, alarmed doors, crow flocks and event buttons call hordes (GameRant, memory).
- **Safe room (checkpoints)**: closed room at each level end where the squad shops and heals (Wikipedia describes a shop; memory for door rules).
- **Level events (scripted events)**: hold-outs, defend-a-door, escorting, an escape run (memory).

**Campaign, modes and saving**
- **Campaign (missions)**: 4 acts in the base game, 33 missions in chapters of 1-5, last mission of a chapter being a finale (PCGamesN).
- **Run saving (save slots)**: quit after any chapter and resume with "continue run" (PCGamesN).
- **Difficulty**: three tiers (Recruit, Veteran, Nightmare), chosen when a run starts (search summary).
- **Swarm versus (team match)**: 8 players, two teams of 4, one side Cleaners and one mutated Ridden, rounds swap (Wikipedia).
- **Offline campaign with progression (new mechanic)** added by a December 2021 update (search summary).
- **Cleaners (special abilities)**: a dozen playable characters, each with a passive team perk and a starting loadout (Wikipedia; DLC ones excluded; count to confirm).
- **Achievements** (memory).

## 3. Themes and features

- Start: a small town's streets and houses, walked out of a walled camp hub (the first mission).
- A ruined America-like country after a parasite outbreak: streets, a hotel, a farm, a swamp, a ship, a bridge; tone: grim, dark humour, rain, rust.
- Infection by a parasite that turns people into "Ridden" (in our version: some other cause; see section 7).
- Squad of survivors with unlike skills and banter; voice lines not copied.
- Hordes in the open, ambushes in the dark, indoor clearing; crows and car alarms as noise hazards.
- Deckbuilding between runs; the Director's cards make a replayed level feel different.
- Supply-line unlock track; copper shop in each safe room.
- Solo with bots, online co-op, offline campaign, Swarm versus.
- Giant burrowing creature as a finale threat (Wikipedia names one massive burrower).

## 4. Level layout and count

- **Counts**: 4 acts (13, 10, 9 and 1 levels), 33 missions in all (PCGamesN); about 10 chapters of 1-5 missions each (search summary, to confirm).
- **Shape**: mostly one-way routes with side rooms for loot and copper, open arenas for hordes, tight corridors for specials, ending in a safe room or an escape.
- **Connections**: levels are chained; a chapter ends with a finale and a safe room; quit and resume at chapter ends.
- **Length**: one chapter takes about as long as a whole older co-op campaign (just under an hour, PCGamesN); a full act takes several hours.
- **Pacing**: build-up to a horde, then quiet while looting; finales are timed events.
- **Progression**: acts unlock in order; cards unlock through supply points; harder tiers unlock after clearing lower ones (memory).
- **Style**: no layout copied; we keep route shape, a safe room per chapter and a finale type.
- **Swarm maps**: small closed arenas (memory); optional for us.

**Units in play order** (the original's own units; sources in section 10). Before each run the squad stands in a walled camp hub (a firing range and the deck table, no enemies). The units are missions, grouped:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Act 1, chapter 1, mission 1: a small town's streets, houses and a bar at night | a route of about 400-600 m (memory) | about 15-25 minutes (memory) | Commons, the first specials, copper, cards, the first safe room and shop |
| 2 | Act 1, chapter 1, missions 2-4: tunnels under the town, a rail yard, a river crossing | 3 missions (search summary) | about 45-60 minutes (PCGamesN: a chapter just under an hour) | The first giant, alarms, a hold-out finale at the crossing |
| 3 | Act 1, chapters 2-4: a town search and rescue (streets, a library, a bar), a roadside diner, a farmland hollow | 3, 2 and 4 missions (search summary, Fandom count) | about 3-4 hours (memory) | Event cards, escort and defend goals, the tank-sized foe |
| 4 | Act 2: countryside, farms, a swamp and a dam (memory) | 10 missions (PCGamesN) | about 3-4 hours (memory) | More special families, longer hordes |
| 5 | Act 3: a city, a hotel, a harbour and a ship (memory) | 9 missions (PCGamesN) | about 3-4 hours (memory) | Hardest mixes of specials, timed escapes |
| 6 | Act 4: one finale mission against the burrowing giant | 1 mission (PCGamesN) | about 20-30 minutes (memory) | The erupting boss |

**Unit 1 for our build**: unit 1, the first mission in a small town's streets and houses, a route of about 400-600 m (memory) ending in a safe room, about 15-25 minutes first time (memory).

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Common Ridden (the swarm) | Wander until alerted; notice by vision cone, noise or being shot; then run the shortest path to the nearest Cleaner, swapping if another is nearer; swarm in big hordes; one claw each; light health (memory); explode or burn under some Corruption cards | **Pack crawler**: [`alien_crawler`] retinted, knee-high swarmers in packs of 20-40 |
| E2 | Stinger | Fast, fragile; fires a projectile that blurs the screen; slows with a card (dbltap, GameRant) | **Dart scorpion**: [`scorpion`] spits a blinding glob from range |
| E3 | Hocker | Fires a sticky glob that pins a Cleaner and does damage over time (dbltap) | **Web spitter**: [`spider`], pinning web shot, damage over time while stuck |
| E4 | Stalker | Pounces and drags a Cleaner away from the team; heals on hit under one card (dbltap, GameRant) | **Drag gator**: [`sewer_gator`], pounce and drag, a rescue frees the victim |
| E5 | Reeker | Bloated; bursts on death over nearby Cleaners; can charge and knock back (dbltap) | **Bloat spore**: [`spore_puff`], burst cloud on death that attracts hordes |
| E6 | Retch | Vomits on Cleaners at range; learns your position then waits in hiding (dev diary, dbltap) | **Spit clam**: [`snapping_clam`], ambush spitter that hides until you pass |
| E7 | Exploder | Runs in and detonates on its own for heavy damage (dbltap) | **Fuse mine**: [`hover_mine`], floats in and bursts |
| E8 | Tallboy | Huge arm that crushes; short charges; shoot the inflamed shoulder to remove the arm (dbltap) | **Hammer giant**: [`armoured_ogre`], one swollen arm that can be shot off |
| E9 | Bruiser | Pounds the ground in a frenzy (dbltap) | **Pounder brute**: [`orc_brute`], ground-slam frenzy |
| E10 | Crusher | Grabs and squeezes a Cleaner into a downed state (dbltap) | **Vice golem**: [`stone_golem`], grab and squeeze, downs in one grab |
| E11 | Snitch | If left alive after spotting you it screams and pulls a horde (dbltap, GameRant); long swollen neck is the weak point | **Alarm imp**: [`imp`], shrieks once alerted; neck shot kills |
| E12 | Hag | Wanders slowly; if hurt or startled it chases one Cleaner to swallow them whole (dbltap) | **Gulper**: [`gargoyle`] on foot, wanders then a single chase to swallow |
| E13 | Ogre | Slow; huge damage; very high health (dbltap) | **Siege walker**: [`mech_walker`], slow tank with huge health |
| E14 | Breaker | Gorilla-like jumper and charger; ground slam shockwave knocks back (search summary) | **Leaping brute**: [`yeti`], long jumps, charge, slam shockwave |
| E15 | Sleeper | Dormant clusters that wake when you come near (search summary; behaviour otherwise memory) | **Dormant husk**: [`wrapped_shambler`], stands still until noise or approach |
| E16 | Burrowing giant (finale threat) | Massive creature that erupts from the ground (Wikipedia); attacks in phases (memory) | **Dune leviathan**: [`sand_worm`], erupting finale boss |
| E17 | Crow flocks (event card) | Birds that burst into flight when startled and call a horde (GameRant) | **Roost flock**: [`bird`], startle trigger |
| E18 | Bot Cleaners (three teammates) | See bot rules below | **Bot squad**: three streamer-kit actors (e.g. `h_survivor`, `h_soldier`, `h_hunter`) |
| E19 | AI Director | Spawns hordes and specials out of sight, plays Corruption cards, scales with difficulty and team performance (search summaries) | New system: "Pacer" |
| E20 | Swarm opponents (other team) | Four players choose mutated Ridden types and spawn at spots near the Cleaners, rounds swap (Wikipedia, memory) | **AI mutant team**: bots choose specials and coordinate (below) |
| E21 | Human players | The 4th Cleaner is the player; all other Cleaners are bots | **Ore** is the player |

**Behaviour patterns (18)**: 1. horde swarmer with shared target swap; 2. sight-cone notice; 3. noise-seeking; 4. damage-triggered target lock; 5. ambush hider; 6. ranged blinder; 7. pin-at-range spitter; 8. pounce-and-drag; 9. death-burst; 10. self-detonate; 11. arm-crush with weak point; 12. alarm caller; 13. startle-then-single-chase; 14. dormant until woken; 15. slow tank; 16. jumper-charger; 17. erupting finale boss; 18. Director with card modifiers.

### Bot Cleaners (the three AI teammates), how they must play

- **Follow**: stay within a few metres of the human along the route; they cluster too close in the original (reviews) so allow loose spacing as a setting.
- **Shoot**: nearest common Ridden first; switch to specials that pin or grab; use the weak spots of the big ones (arm, neck) when known.
- **Rescue**: run to a downed teammate even when staying back is smarter (review criticism); we make this a risk-aware choice.
- **Heal**: use medkit or pain pills on the self when low; bring the human to a health station when trauma is high.
- **Loot**: pick up copper, ammo, items; the original bots were weak at it, so ours get a loot pass in quiet phases.
- **Shop**: spend copper in the safe room by a fixed priority (healing, ammo, then attachments).
- **Navigation**: must not fall off ledges or get stuck on geometry (known weakness of the original).
- **Noise**: do not fire an unsuppressed weapon near sleeping or dormant Ridden unless forced.

### AI mutant team for Swarm (optional)

- Choose a special from a hand of types, spawn out of sight at set points, wait for a Cleaner to be isolated, then attack together (pin, then horde).
- Rotate roles each round; skill level adjustable so Ore can win.

### The Director ("Pacer"), what must be built

- **Inputs**: team stress (damage taken, kills, downed, noise made), time since last horde, difficulty tier, current cards.
- **Outputs**: horde size and timing, which specials appear and how many (caps), where they spawn (out of sight, ahead of the route), item and copper placement.
- **Cards**: a hand of Corruption cards dealt at level start, five groups, each one a rule change on the AI table above.
- **Rules**: never spawn in a safe room; give quiet after heavy damage; scale with chapter number.

## 6. Goals and achievements

- **Goal**: reach each safe room, finish every act's finale, unlock cards and finish the campaign on each difficulty tier.
- **Lose**: the whole squad is downed or dead; in our solo play, if Ore and all bots are down the level restarts.
- **Win a level**: everyone alive reaches the exit room or the finale ends.
- **Win**: finish the last act's finale.

**Unit 1 must-complete** (each one a check can tell is done):
- Reach the safe room at the end of the town route with at least one squad member up.
- Kill 30 commons.
- Kill one special.
- Revive one downed teammate.
- Pick up 300 copper and buy one item in the safe room.

Achievement kinds (in our words): first headshot; first special killed; weak point shot off a giant; a pinned teammate freed; a downed teammate revived; heal a teammate with a station; clear a level with no downs; finish a level without setting off an alarm; startle a flock on purpose and survive; kill a burrowing finale boss; finish an act on the hardest tier; reach 15 cards in a deck; unlock a supply line; spend 5,000 copper in one run; kill 200 commons in one level; kill 10 specials in one level; finish a chapter with full health; use only melee on one level; clear a level on Classic mode; win one Swarm round.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The twelve named Cleaners and their backstories | Ore plus streamer-kit presets (`h_*`, `s_*`) as bots; new names |
| "Ridden" and the parasite story | Our own cause and name (section 5 names are placeholders) |
| Every special Ridden name and design (Stinger, Hocker, Stalker, Reeker, Retch, Exploder, Tallboy, Bruiser, Crusher, Snitch, Hag, Ogre, Breaker, Sleeper, the burrowing giant) | Section 5 replacements with new names |
| The card list (player and Corruption), their names and effects | Own card kinds in data; generic effect words only |
| Supply lines, copper, supply points, Cleaners' abilities | Own currency name and unlock track |
| The four acts, every level, chapter and safe-room layout | New names; counts and style only |
| Real brand weapons and attachments | Generic rifles, shotguns, pistols with our own names |
| Voice lines, music, sound cues, characters' banter | Own sound ids; none copied |
| The Director's name | "Pacer" |
| The Swarm mode name and its map layouts | "Mutant round"; own arenas |

Not-allowed list for a building agent: no original Cleaner, no Ridden or special-Ridden name or silhouette, no card name or exact effect text, no act, level, chapter or safe-room layout, no brand weapon, no voice line or music.

## 8. Match against what we already have

**Read first**: the base is the **walking sim with `"combat"`** in first person, with the guns, waves director, squad (downed and revive), bots, stealth senses, stances and pack bases switched on (WHAT_WE_HAVE sections 1-5; rescored 30 Nov 2026). Still missing: pins and grabs, the card rules on the Director, trauma, outlines and pings, friendly-fire between allies.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view | sandbox first person | 90 | Same view; add a gun in the hand |
| M2 Teammate outlines through walls | none (no outline-through-wall pass) | 5 | Shader pass for allies |
| M3 Pings | `ping-markers` (extras_a, not wired) | 20 | Wire it; world label |
| M4 Walk, sprint, crouch, jump, stamina | stances base and stamina | 80 | Data |
| M5 Melee swing with stamina | action melee move set (stamina, knockback) | 80 | A shove move as data |
| M6 Firearms with ammo, reload | guns base (kinds, mags, reload, reserve) | 80 | Data kinds |
| M7 Weapon slots, attachments, rarity | guns `carry` slots, loot rarity | 50 | Attachments on a gun |
| M8 Throwables | guns frag kind | 80 | Data |
| M9 Weak points | guns hit zones by height, boss `parts` | 60 | A named part per kind |
| M10 Health with trauma cap | player health 20, hunger heals | 35 | Second cap value that stations clear |
| M11 Healing items and pills | `healing_items` (standin) | 70 | Temporary health for pills |
| M12 Health stations | bots' `health` pickups that come back `every` s | 60 | Charges and trauma repair |
| M13 Downed state and revive | squad base downed, revive, bleed out | 80 | Data |
| M14 Death, rescue point | squad ally lost | 30 | Rescue point returns the lost |
| M15 Copper and shop | pack wallet and shops | 80 | Data |
| M16 Supply points and supply lines | roguelike run meta-progression, unlockables | 50 | Lines of card unlocks |
| M17 15-card player deck | card deck engine (battle only), effects as data | 30 | Cards that change real-time rules |
| M18 Hand drawn per act | card hand (battle only), `card_draft` | 30 | A pick screen per act |
| M19 Corruption cards | effects as data, record overrides of creature traits | 30 | Director deals rule cards |
| M20 Director pacing | waves base `director` (build, peak, rest) | 80 | Data |
| M21 Out-of-sight spawn along route | waves `ring`, `points`, `edges` | 60 | Out-of-sight and ahead-on-route rule |
| M22 Horde events (alarms, birds) | triggers and waves `start.flag` | 80 | Data |
| M23 Noise awareness | stealth hearing, `make_noise` | 60 | Gunshots must make noise |
| M24 Vision cone | stealth cone and near arc | 80 | Data |
| M25 Safe room | checkpoint, shop stall, flag door | 70 | Room rules (no spawns inside) |
| M26 Campaign of levels, finales | level chain `next` | 50 | Levels to build |
| M27 Difficulty tiers | `difficulty` (extras_g) | 80 | Data |
| M28 Classic mode (no cards) | n/a | 70 | Simply card system off |
| M29 Friendly fire | bots `friendly_fire` | 60 | Scaled by difficulty |
| M30 Bots as teammates | squad base plus bots `mates` with guns | 80 | Data |
| M31 Cleaner abilities | character build special abilities | 60 | Team perks |
| M32 Swarm versus | match shell teams and rounds | 40 | Playing as specials |
| M33 Run saving and continue | save slots, checkpoints | 80 | Data |
| M34 Achievements | `achievements.cpp` | 70 | Data, new counters |
| M35 Pickups: ammo, copper, items | guns pickups, pack pickups | 80 | Data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Common swarm | waves base, nav packs | 60 | Hordes of 20-40 within the budget |
| E2 Stinger | `armed` creature with a gun `effect` | 60 | Blur look |
| E3 Hocker | `cages` hold the player (E struggles) | 50 | Pin from range |
| E4 Stalker | `shadow_hound` pack, teleport | 30 | Pounce, drag |
| E5 Reeker | area attack, `self_destruct` | 50 | Burst on death, horde attract |
| E6 Retch | ranged + `lamplight` neutral | 35 | Ambush hide state |
| E7 Exploder | area attack `self_destruct` in walking-sim combat | 80 | Data |
| E8 Tallboy | boss `parts` that break | 70 | Arm as a part |
| E9 Bruiser | boss mark attacks, `enrage` | 70 | Frenzy as data |
| E10 Crusher | `cages` hold | 40 | Grab and squeeze |
| E11 Snitch | stealth alert call, waves on an event | 60 | Shriek starts a wave |
| E12 Hag | neutral anger on looked_at/near | 55 | Single chase, swallow |
| E13 Ogre | boss phases | 80 | Data |
| E14 Breaker | climber, `_boss` slam | 35 | Long jump and charge |
| E15 Sleeper | stealth guard at a post, hearing | 70 | Data |
| E16 Burrowing boss | boss phases, nav `burrow` movers | 40 | Erupt from smooth ground |
| E17 Crow flocks | triggers on `enter`, waves start | 40 | Flock models that fly off |
| E18 Bot Cleaners | squad and bots with guns | 70 | Looting and shopping |
| E19 Director | waves director | 60 | Card dealing |
| E20 AI mutant team | match shell bot seats | 30 | Special-picking brain |
| E21 Human player | first person body | 90 | Same |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 33 missions in 4 acts | level chain | 40 | Many levels |
| F2 One-way route with side rooms | fixed level of `items` | 30 | Build routes from kit pieces |
| F3 Finale events | waves `win` survive, boss, triggers | 60 | Escape run |
| F4 Ruined-country look | town pieces, PS1 look | 60 | Models exist |
| F5 Rain, dusk, fog tint | world clock weather looks | 60 | No rain particles |
| F6 Deck-build screen | screen-mode menu panels | 40 | Card faces |
| F7 Voice banter | none | 5 | Sounds |
| F8 Offline play with progression | save slot | 50 | Same |
| F9 Unit 1 small town streets route | fixed level, town props, combat, waves | 50 | Build the route and safe room |

Counts: mechanics 35, AI things 21, features 9 = 65 rows. At 80 or more: 17 of 65 (26%) (M1, M4-M6, M8, M13, M15, M20, M22, M24, M27, M30, M33, M35, E7, E13, E21).

## 9. To build (everything under 80)

Code:
1. **Card rules on the Director "Pacer"**: a deck and a hand that change real-time rules, Corruption cards dealt per level (M16-M19, E19, F6).
2. **Pin, drag, grab, pounce behaviours** (E3, E4, E10, E14) and gunshot noise (M23).
3. **Trauma, rescue points, stations with charges** (M10, M12, M14).
4. **Hordes and specials**: horde size, out-of-sight spawns, weak-point parts, burst and alarm calls (E1, E5, E8, E9, E11, E16, E17, M9, M21).
5. **Level chain of routes with safe rooms and finales** (F1-F3, F9, M25, M26).
6. **Bot looting and shopping; outlines and pings** (E18, M2, M3, M7, M11, M29, M31).
7. Optional: AI mutant team (M32, E20).

Model / art:
- Pack crawler, dart scorpion, web spitter, drag gator, bloat spore, spit clam, fuse mine, hammer giant (single swollen arm), vice golem and others are retints of the listed models with small parts changed; the **hammer giant arm** and **burrowing leviathan** need new parts.
- Guns: rifles, shotguns, pistols (new models).
- picture wanted: an outline-through-walls look for allies.
- picture wanted: a card face layout for the deck screen.

## 10. Not verified

- Looked up: Wikipedia (release, modes, 8-player versus, deck described, copper, expansions), Turtle Rock dev diary (awareness states), Game Developer (deck 7 to 15, three supply lines, hand per act), PCGamesN (4 acts, 13/10/9/1 = 33 levels), GameRant (five corruption groups and examples), search summaries (difficulty tiers, trauma, health stations, prices, bots reviews, Ridden family lists).
- Still from memory: all health, damage and timer numbers, sprint and stamina rules, exact weapon and attachment counts, the Director's phase timers, safe-room rules, death and rescue rules, friendly-fire values, exact number of playable Cleaners in the base game (Wikipedia lists 12 including one added later), Sleeper behaviour beyond "dormant", chapter count (10 from a search summary).
- Not confirmed: whether the later "Bloater" and "Seeker" names exist (not found; left out); sources named "Snitcher" for the Snitch.
- Read in our project: only `WHAT_WE_HAVE.md`.
- Owner decision flag: the pin, drag, grab and alarm-call behaviours are the genre's signature; kept as mechanics with different looks and names. The sandbox's creatures ignore each other and `windup` always fires; bots here need new squad code.
- Page text addressed me: none found (the Windows Central and Steam pages came back empty).
- Deepen pass (30 Nov 2026): looked up a web-search summary (Act 1's chapters and missions, the 33-mission count from Prima). From memory: which places fall in acts 2 and 3, route sizes, every minute figure but the chapter-just-under-an-hour one. Added the unit table, unit 1 line, a section 3 start line, a Win line, unit 1 must-complete, row F9; tagged 36 section 2 names (27 mapped, 9 new mechanic). Rescored 50 stale rows against WHAT_WE_HAVE (guns, waves director, squad, bots, stealth, stances, melee, pack, saves, difficulty) and corrected section 8's base line (the walking sim now has combat): 3% -> 26%.
