# Breakdown: Overwatch (2016, the first game; the other players are AI)

Facts come from Wikipedia's article on the 2016 game and web-search summaries (Fandom, Giant Bomb and the game's own hero pages did not give numbers). Anything not found is marked "(memory)".
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.
Edition note: this is the 2016 game only. The 2023 sequel's features (5v5, a push mode, passive health regeneration for everyone, role passives) are not used here. Wikipedia says the roster went from 21 heroes in May 2016 to 32 by April 2020 and no more after.

## 1. Core idea

A team objective shooter: two teams of six pick heroes, each hero a fixed kit of a weapon, two to four abilities with cooldowns and one ultimate that charges from dealing damage and healing. The team that captures points or moves a cart to the end in time wins. What cannot be removed: a hero chosen from a roster with distinct kits, switching heroes during a match, an ultimate meter, three roles that need each other (damage, tank, support), and an objective that decides the match instead of a kill count. Here every other player, friend and foe, is an AI bot.

## 2. Mechanics

**Camera and view**
- **View (first person)**: first person for most heroes with a weapon in view; some heroes have a close shoulder-free first-person aim (looked up: it is a first-person shooter; Wikipedia calls it a team-based multiplayer first-person shooter, wording memory).
- **Killcam and play of the game (new mechanic)**: the match ends with a replay of the best moment (looked up that it exists).

**Teams, roles, heroes**
- **Team size (new mechanic)**: two teams of six (looked up).
- **Roles (new mechanic)**: damage, tank, support; the game launched with four classes (offense, defense, tank, support) and merged offense and defense into damage in June 2018 (looked up).
- **Roster (hero select)**: 21 heroes at launch (May 2016), 32 by April 2020 (looked up).
- **Hero swap (new mechanic)**: you can change heroes during a match (looked up); at a spawn room (memory).
- **Role queue (new mechanic)**: forced 2 damage, 2 tank... later role locks in 2019 (memory; skip for ours, we use one team plan of 2 damage, 2 tank, 2 support).

**Combat**
- **Weapons (guns)**: each hero has one weapon: hitscan rifles, projectile launchers, shotguns, melee, beams, snipers (memory).
- **Ammo and reload**: most weapons have a magazine and reload, some are infinite with a heat limit (memory).
- **Abilities (new mechanic)**: 2-4 per hero with cooldowns of 4-15 s (memory); basic ones include dashes, shields, grenades, heals.
- **Ultimate (new mechanic)**: charges from dealing damage and healing allies (looked up); cannot be earned by waiting (memory); costs the whole bar to use.
- **Health, armour, shields**: three bars: health, armour (reduces each hit by a fixed amount, memory) and shields (regenerate after a pause, memory); most heroes 200 health, tanks 400-600 (memory).
- **Headshots (critical hits)**: critical hits at 2x on a few weapons (memory).
- **Respawn (new mechanic)**: back in the spawn room after a timer of about 10 s (memory).
- **Healing (new mechanic)**: support abilities restore health to allies, some through beams and some through projectiles (memory).
- **Crowd control (new mechanic)**: stuns, sleeps, hooks, knockback, slows (memory).

**Objectives and rules**
- **Modes at launch (new mechanic)**: assault (capture two points in order), escort (push a cart along a route), hybrid (capture one point then escort), control (fight for one point, best of three) (looked up in a search summary; Wikipedia lists point-control and escort families, plus later deathmatch, capture the flag and seasonal modes).
- **Maps (new mechanic)**: 12 at launch (looked up in a search summary).
- **Capture (territory control)**: standing on the point with no enemy there fills a bar; contested stops (memory); time to capture 5-6 s... a full point about 1 minute with a few players (memory).
- **Cart (new mechanic)**: moves while an attacker stands near it, stops when contested, rolls back slowly if nobody is near (memory).
- **Timer and overtime (new mechanic)**: attackers have a set time per stage; overtime lasts while the objective is being held and ends quickly if pushed off (looked up in a search summary).
- **Match length (timed match)**: 8-15 minutes (memory).

**Progress and UI**
- **Level and loot boxes (gacha)**: a box on each level-up, win or lose, with cosmetics only; could also be bought (looked up).
- **HUD (new mechanic)**: health, ultimate percent, ability icons with cooldowns, objective bar top middle, team portraits, killfeed (memory).
- **Voice lines and pings (ping markers)**: heroes shout their ultimate, and a ping wheel sets markers (memory).
- **Matchmaking and lobby (new mechanic)**: queue by role later; a hero select screen with a countdown (memory).

## 3. Themes and features

- Bright, near-future cartoon look, a diverse cast, humour; ours is a new cast and a PS1 look.
- Short rounds with a replay and a "best play" moment.
- Cosmetic-only rewards.
- Modes beyond objectives: deathmatch and capture the flag were added later (looked up).
- Seasonal modes (looked up that limited-time modes exist).

## 4. Level layout and count

- 12 maps at launch (looked up in a search summary), sorted into 4 mode families: assault, escort, hybrid, control. Each is a small arena, 100-200 m across (memory).
- Style: a clear attacker spawn and defender spawn, 2-3 stages, narrow chokepoints, side paths for flankers, high ground, health packs in side rooms; spawn rooms have doors that only the owners can open (memory).
- Rules for ours: 6 maps of 80-120 m, 2 per mode family (assault, escort, control), each with 2 spawn rooms, 3-6 health packs, 2 flank routes, 1 high ground.
- Progression: none inside a match; match is 1-3 stages, then the next map.
- Run length: 8-15 minutes (memory).
- Never copied: any specific map, its route or layout.

**Units in play order** (the original's own units; sources in section 10). A new player meets the training modes first, then the regular maps by mode family:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Tutorial (an industrial indoor training facility) | one short route, one rifle hero | about 10 minutes (memory) | moving, shooting, abilities, the ultimate, against static and simple targets |
| 2 | Practice range (the same training facility) | an open range with target bots, no objective | 5-15 minutes (memory) | trying any hero, cooldowns and kits, nobody to beat |
| 3 | Practice against AI on one regular map | 1 match, 6v6 with AI on both sides | 8-15 minutes (memory) | hero select, roles, an objective, respawns, overtime |
| 4 | Quick play across the four mode families (assault, escort, hybrid, control) | 12 maps at launch | several hours (memory) | each mode's rules, hero swaps to counter, team play |
| 5 | Level-ups and later modes (deathmatch, capture the flag, seasonal) | open-ended | many hours | loot boxes on level-up, limited-time rules |

**Unit 1 for our build**: the tutorial route in one indoor training facility followed by one practice match against AI on one escort map, about 20-25 minutes.

## 5. Everything with AI

Health class: a hero has 200 health (damage and support) or 400-600 (tank) (memory); ultimates cost 1,000-4,000 charge points (memory).

Bots fill all 11 other seats. The bots play roles; the hero kits below are grouped by ability pattern so a builder writes each pattern once and applies it to many bodies.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Team composition | Bots pick 2 damage, 2 tank, 2 support, avoid duplicates of one hero; the player's seat is left as chosen | new rule, data |
| E2 | Hero swap | Every 90-120 s, a bot may swap to a counter if it is killed twice in a row by the same enemy kit | new rule |
| E3 | Attack objective | Attacker bots move together to the point or cart, wait for the tank to step in, then follow | bot code |
| E4 | Defence objective | Defender bots stand near the point at set angles; fall back when the point is lost | bot code |
| E5 | Ultimate use | A bot uses an ultimate when at least 2 enemies are within its range or the team is losing a fight; never in the spawn room | bot code |
| E6 | Bot skill tiers | Accuracy 20-70%, reaction 0.3-0.9 s, ult discipline low to high | data table |
| E7 | Aim by weapon kind | Hitscan bots hold aim for 0.2 s at long range, projectile bots lead targets by speed | bot code |
| E8 | Support priority | Heal the lowest-health ally in view first, then boost the tank, then fight if safe | bot code |
| E9 | Tank behaviour | Move first into the choke, keep the shield or armour between team and enemy | bot code |
| E10 | Flankers | Take a side route, hit the back line, retreat on low health | bot code |
| E11 | Sniper bots | Hold a high spot, retreat when flanked | bot code |
| E12 | Rifle shooter, hitscan damage | Steady fire at medium range, one grenade-type ability | `h_soldier`-like new bodies |
| E13 | Projectile launcher damage | Splash hits, self-jump or dash ability, slow shell | new bodies, `h_marine` |
| E14 | Close-range shotgun damage | Burst at 10 m or less, dash to close | `s_punk` style new body |
| E15 | Blinker or recall flanker | Short teleports, can rewind to 3 s back (memory) | `s_ninja` style |
| E16 | Sniper | Scoped charged shot, 1-2 s charge, one hit on a 200 health target | `h_hunter` style |
| E17 | Turret or deployable builder | Places a gun or a mine that fires on its own for 10-30 s (memory) | `turret` |
| E18 | Trap and area denial | Sets traps, slows or immobilises, damage over time | `s_gremlin` style |
| E19 | Flame, stream or beam damage | Short range continuous damage, no reload, heat or fuel limit | `fire_sprite`-armed body |
| E20 | Jetpack flyer | Lifts off, shoots from the air, lands when hit by a hitscan | `bat` / jetpack body |
| E21 | Hook and pull | Throws a hook, pulls a target to the team, 8 s cooldown (memory) | `s_pirate` style |
| E22 | Barrier tank | Holds a big front shield, can lose it to damage, 2 s regrow; charge ability | `knight_enemy`-armoured body |
| E23 | Charge and dive tank | Runs through enemies, knocks back, pins to a wall | `armoured_ogre` body |
| E24 | Gravity or control tank | Pulls enemies into a point for a team ultimate | `s_robot` style |
| E25 | Heal beam support | A beam stays on one ally, boosts damage on another mode | `h_healer` |
| E26 | Area heal and burst support | Heal pulses and a cone burst | `s_maid` style |
| E27 | Buff support (damage boost) | An aura or projectile that raises ally damage | `s_gent` |
| E28 | Speed aura support | Aura that speeds allies, a sound-wave knockback | `s_rocker` |
| E29 | Revive support | An ability that raises a number of dead allies in a radius | `h_mage` |
| E30 | Stealth or hack | Invisible for 3 s, hacks a health pack so enemies cannot use it | `ghost` / `s_ninja` |
| E31 | Transform or mech ultimate | Becomes a larger body with a bigger weapon for 10 s | new model: `mech_walker` |
| E32 | Armour-giving support | Gives armour to allies and shields a point | `h_builder` |
| E33 | Crowd control (stun or sleep) | Single-target stun, cooldown 10 s | `s_wizard` |
| E34 | Drone or companion summon | A drone follows and heals or attacks | `security_drone` |
| E35 | Payload | A cart moves when an attacker is within 4 m, stops if a defender is also near, rolls back after 10 s alone (memory) | `cart` + `mine_cart_rail` |
| E36 | Capture point | A bar fills from standing on it; contested pauses | `checkpoint_flag` |
| E37 | Health pack | Heals 75 or 250 on touch, respawns in 10 s (memory) | `medkit` |

## 6. Goals and achievements

- **Goal**: win objective matches with a team of heroes, as every role.
- **Win**: complete the objective for your team before time ends (or hold it to the end when defending).
- **Lose**: the enemy completes or holds the objective first. Draw possible when both reach the same stage (memory).

**Unit 1 must-complete** (each one a check can tell is done):
- Reach the end of the tutorial route, using each ability and the ultimate once.
- Pick a hero on the hero select screen and spawn with five AI teammates.
- Push the cart through at least one checkpoint.
- Finish one practice match against AI (win or lose) and see the best-play replay.

- Achievements (our own words): win a first match; win as each role; get a kill with a headshot; win an assault map; win an escort map; win a control map; use an ultimate and kill 4 enemies with it; heal 1,000 damage in one match; block 5,000 damage as a tank; capture with overtime; escort a cart to the end; get 4 kills in a short time; kill an enemy flanker without dying; play as 5 different heroes; reach level 10; reach level 50; switch heroes to counter an enemy; earn the best-play replay; win without anyone dying on your team; open 10 loot boxes.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, "Overwatch", faction names, story, every named hero and their lines | New cast of 6 or more per role, new names, built from `h_*`/`s_*` bodies |
| Hero ability names and look, ultimate names | New names and effects, same patterns (section 5) |
| Maps and their names | 6 new maps (section 4) |
| Loot box, skin names, emotes, victory poses | Our own cosmetic names |
| "Play of the Game" label and layout | "Best Moment" |
| Voice lines, music | Our own sounds |

Not-allowed list for a building agent: no original name, hero look, ability look-alike, map layout, voice line or tune.

## 8. Match against what we already have

Base: the block sandbox for first-person, bow and projectiles, health, bosses and creatures. No base has teams, hero kits, abilities or objectives.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view with weapon | first person, hand | 70 | Retune hand per weapon |
| M2 Movement | walk, jump | 45 | Add crouch, dash |
| M3 Hero select and swap | none | 0 | New |
| M4 Hitscan and projectile guns | bow arrow, gravity | 25 | New guns |
| M5 Ammo and reload | arrows count | 5 | New |
| M6 Abilities with cooldowns | none | 5 | New |
| M7 Ultimate meter | xp bar | 5 | New |
| M8 Health, armour, shields | 20 health, armour | 25 | Three bars |
| M9 Healing allies | none | 0 | New |
| M10 Crowd control | knockback | 15 | New |
| M11 Teams and friend or foe | pets follow | 5 | New teams |
| M12 Capture point | `checkpoint_flag` prop only | 5 | New |
| M13 Payload | none | 0 | New |
| M14 Hybrid, control, multi-stage | none | 0 | New |
| M15 Timer and overtime | none | 0 | New |
| M16 Respawn and spawn room | wake at bed | 15 | New |
| M17 Killfeed, killcam, best moment | messages | 5 | New |
| M18 Scoreboard and match end | none | 0 | New |
| M19 HUD (ability icons, ult) | hotbar, bars | 25 | New HUD |
| M20 Level and loot boxes | xp levels | 15 | New cosmetics |
| M21 Lobby and matchmaking | menu | 5 | New |
| M22 Voice lines and callouts | sounds | 10 | New |
| M23 Map hazards | lava | 20 | Reuse |
| M24 Jump pads and pickups | pickups | 15 | Reuse |
| M25 Extra modes | none | 0 | Not needed |
| M26 Scope zoom | none | 0 | New |
| M27 Movement abilities (blink, flight) | teleport creatures | 15 | New |
| M28 Deployable barriers | place blocks | 25 | New |
| M29 Deployable turrets | `turret` prop | 15 | New code |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Team composition | none | 0 | New |
| E2 Hero swap | none | 0 | New |
| E3 Attack objective | none | 0 | New |
| E4 Defence objective | none | 0 | New |
| E5 Ultimate use | none | 0 | New |
| E6 Bot tiers | none | 5 | Table |
| E7 Aim by weapon | sandbox bot shoots flyers | 15 | New |
| E8 Support priority | none | 0 | New |
| E9 Tank behaviour | none | 0 | New |
| E10 Flankers | none | 5 | New |
| E11 Sniper bots | bow shooting | 15 | Extend |
| E12 Rifle shooter | ranged creature | 30 | Extend |
| E13 Launcher | ranged creature | 25 | Extend |
| E14 Shotgun | hostile melee | 20 | Extend |
| E15 Blink and recall | teleport | 30 | Extend |
| E16 Sniper | ranged | 25 | Extend |
| E17 Deployable turret | none | 10 | New |
| E18 Traps | none | 5 | New |
| E19 Flame beam | none | 5 | New |
| E20 Flyer | flyer set | 25 | Extend |
| E21 Hook and pull | none | 0 | New |
| E22 Barrier tank | none | 5 | New |
| E23 Charge tank | none | 10 | New |
| E24 Control tank | none | 0 | New |
| E25 Heal beam | none | 0 | New |
| E26 Area heal | none | 0 | New |
| E27 Buff | none | 0 | New |
| E28 Speed aura | none | 0 | New |
| E29 Revive | none | 0 | New |
| E30 Stealth | none | 0 | New |
| E31 Transform | none | 0 | New |
| E32 Armour giver | none | 0 | New |
| E33 Stun | none | 5 | New |
| E34 Drone | none | 5 | New |
| E35 Payload | none | 0 | New |
| E36 Capture point | none | 0 | New |
| E37 Health pack | pickups | 25 | Extend |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Map set (6 maps) | fixed level, voxel | 25 | Hand build |
| F2 Map structure by mode | none | 10 | New |
| F3 Arena scale | fixed level | 40 | Fits |
| F4 Spawn rooms with doors | doors, huts | 40 | Door rules |
| F5 Health pack placement | items in level | 50 | Reuse |
| F6 Flank routes, high ground | level pieces | 45 | Hand build |
| F7 Hero bodies | people bodies 53 | 85 | Reuse |
| F8 Weapon models | `sword` `knife` `bow` | 25 | Need guns |
| F9 Deployable models | `turret` | 85 | Reuse |
| F10 PS1 look | renderer | 100 | Already |
| F11 Sounds | `shoot`, `explosion`, `hurt` | 60 | Add |
| F12 Music | two loops | 40 | More |
| F13 Biomes for map themes | six biomes | 40 | Reuse |
| F14 Payload cart model | `cart`, `mine_cart_rail` | 85 | Reuse |
| F15 Capture marker | `checkpoint_flag` | 80 | Reuse |
| F16 Training modes then mode families in play order | level select, `next` chain | 30 | A tutorial record, a range record, then map records by mode |

Counts: mechanics 29 + AI 37 + features 16 = 82 rows; at 80 or more: 5 of 82 (6%): F7, F9, F10, F14, F15.

## 9. To build (everything under 80)

**Code**
1. Match shell: 6v6 teams, friend and foe, spawn rooms, round timer, objectives, overtime, win and killcam (M11-M18, M21, E35, E36).
2. Hero kit engine: data-driven weapons, abilities with cooldowns, ultimates, three health bars, healing and status effects (M3-M10, M19, M27-M29, E12-E34).
3. Team bots: composition, swap, objective play, ult use, role AI, skill tiers (E1-E11).
4. Gun feel: hitscan and projectile, reload, recoil, scope, hit markers (M4, M5, M26).
5. Map pieces: payload with route, capture point, health packs, a tutorial route and a range (E35-E37, F1-F6, F16).
6. Hero select screen and HUD (M3, M19).

**Model / art**
- About 6 hero bodies per role are reuse of `h_*`/`s_*`, with new tints; 8 gun models; a payload cart with lights.
- picture wanted: an escort map top view with 2 spawns, a cart route and 3 chokepoints at 276 x 191.
- Sounds: gun kinds, ability casts, ultimate shout, point-captured chime.

## 10. Not verified

- Looked up: Wikipedia (6v6, damage/tank/support, class merge in June 2018, 21 heroes at launch and 32 by April 2020, hero swapping, ultimate from damage and healing, loot boxes on level-up and cosmetic only, play of the game); search summaries (the four launch modes, 12 maps at launch, overtime in control, search found no capture time or payload numbers).
- Still from memory: all health numbers, cooldowns, ultimate costs, capture and payload speeds, respawn time, match length, headshot multiplier, health pack values, which weapons exist.
- Our project: only `WHAT_WE_HAVE.md` read.
- Doubt: the first search mixed numbers from the 2023 sequel (passive regeneration, tank bonus health); those were left out.
- Doubt: whether control was best of three at launch; stated as "best of three" from one source.
- Owner call: the archetype list matches real heroes ability for ability; the visible look and the names change, the mechanics stay.
- Deepen pass (30 Nov 2026): one web search (summaries of a fan wiki mirror and Blizzard forum posts): the tutorial is a training map with industrial terrain from launch; the practice range has no objective; practice against AI uses the regular maps. New (memory): every minute range in the unit table.
