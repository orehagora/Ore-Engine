# Breakdown: Splatoon (2015, the first game; online battles plus the single-player campaign)

Facts looked up on Wikipedia (the game's page), the Octo Valley and mode pages seen in search summaries (Splatoon wiki, StrategyWiki, Prima), and Nintendo pages. Where I could not confirm a number it is marked "(memory)". Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A third-person team shooter where the weapon is paint. Two teams of four spray ink on the ground and walls; the team with more of the floor covered wins a short match. You turn into a small swimming creature to move fast and refill inside your own team's ink, and you are slow and harmed in the other team's ink. What cannot be removed: ink that colours terrain and scores it, the transform-and-swim move, the ink tank that limits shooting, and short team matches. Without these it is a plain shooter.

## 2. Mechanics

**Camera and view**
- **S1 Third-person aim camera**: behind the shoulder; a pad screen shows a map; gyro aim is optional (confirmed).
- **S2 Map and super jump (map screen)**: pick a teammate on the map to launch to them (confirmed).

**Movement**
- **S3 Humanoid walk and jump (jumping)** (memory: about the speed of a light shooter).
- **S4 Squid form (new mechanic)**: swim through your own ink, climb walls, pass through grates, hide, refill ink (confirmed).
- **S5 Enemy ink (surface gels)**: slows you in humanoid form, cannot be swum through, and slowly damages (confirmed).

**Combat and weapons**
- **S6 Primary weapon classes (shooting)**: shooters, rollers, brushes (confirmed); sloshers and splatlings added Aug 2015 (confirmed); chargers (memory). 
- **S7 Total main weapons (weapon switching)**: about 50 by the end (memory).
- **S8 Secondary (sub) weapon (throwing)**: ink balloons, sprinklers, disruptive fields (confirmed kinds); about 10 subs (memory).
- **S9 Special attack (special abilities)**: charges by covering ground (confirmed); about 8-9 kinds (memory).
- **S10 Splat and respawn (team match)**: hitting an enemy splats them and sends them to their start point (confirmed); respawn wait about 5 s (memory).
- **S11 Ink tank (ammo)**: shots and rolls spend ink; swimming in own ink refills (confirmed qualitatively; numbers memory).

**Modes**
- **S12 Turf War (territory)**: 3 minutes, most inked ground wins (confirmed). 4v4, up to eight players (confirmed).
- **S13 Ranked rotation (objective modes)**: Splat Zones, Tower Control, Rainmaker (confirmed); about 5 minutes each (memory for the first game; confirmed 5 for the sequel).
- **S14 Ranks (new mechanic)**: C- up to S+; S and S+ added Aug 2015 (confirmed).
- **S15 Map rotation (new mechanic)**: two stages per mode, changing every four hours at launch (confirmed).
- **S16 Splatfest (calendar events)**: timed events, pick one of two teams, winners earn a respec item (confirmed).
- **S17 Local two-player Battle Dojo** (confirmed).

**Gear and economy**
- **S18 Gear (equipment)**: headgear, clothing, shoes; each carries abilities that change stats (confirmed). Bought at hub shops (confirmed).
- **S19 Figure-unlocked missions** via amiibo (confirmed; hardware tie, we cut it).

**Single player**
- **S20 Campaign (level based)**: rescue a big power item from the enemy faction; fixed levels; each of five areas ends with a boss (confirmed). The weapon is a set one (confirmed).

## 3. Themes and features

- Bright cartoon city of squid kids with a street-fashion look.
- Tone: loud, silly, colourful, sporty.
- Hub town with shops and a lobby; battles are off to the side.
- Time-limited events and a rotating stage list.
- Single player is a hidden underground world with enemies and boss kettles.

## 4. Level layout and count

- **L1 Multiplayer stages**: about 5 at launch and 16 by the end (memory); each a small arena with 2 spawn points, narrow lanes, high spots and wall paintable surfaces.
- **L2 Stage size**: about 60-90 m across (memory).
- **L3 Rotation**: two maps per mode, every four hours (confirmed).
- **L4 Campaign layout**: 5 zones; 27 lair levels in total, plus 5 boss kettles (confirmed from Prima/Splatoon wiki summary); the last boss fight opens after all other levels (confirmed).
- **L5 Hub**: one town where you shop and queue (confirmed).
- **L6 Progression**: levels, ranks and gear unlocks (memory). Ranked battles open at level 10 (confirmed).

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Training course, then the first Turf War match in a small urban arena (a city street underpass with walls to climb) | one arena about 60-90 m across (memory), 4v4 | about 5 minutes of training (memory) then 3 minutes a match | walk, shoot, squid swim and refill, wall climbing, splat and respawn, the 3-minute area count |
| 2 | Turf War levels 1-9 on the two rotating arenas (city street, warehouse interior, sea rig, mall kinds) | 2 arenas at a time from 5 at launch (memory) | 3 minutes a match; about 3-5 hours to level 10 (memory) | sub weapons, specials, gear shops in the hub, more main weapons by level |
| 3 | Ranked battles from level 10: zone control first, then tower escort and the carried-weapon mode | same arenas, objective rules | about 5 minutes a match (memory for this game) | ranks C- to S+, objective play, knock-out wins |
| 4 | Campaign zones 1-5 in an underground valley of floating test platforms (5 zones, 27 levels) | 5-6 levels a zone | about 5-10 minutes a level (memory) | the enemy faction's soldiers, flyers, turrets, shields, spawners, rails and sponges |
| 5 | Campaign zone bosses and the final fight | 5 boss arenas | about 5-10 minutes each, the last 15-20 minutes (memory) | the five boss patterns; the final fight opens after every other level |

**Unit 1 for our build**: the training course and one 3-minute Turf War match in a small city street arena, 4v4 with seven AI players, about 8 minutes.

## 5. Everything with AI

In our version every other player is an AI bot, and the campaign enemies are grouped by behaviour pattern.

### Bots (the other seven players)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Turf painter (teammate or foe) | Sprays ground in lanes, swims back to refill when the tank is below about 30% (memory), avoids enemy ink, flees when low | `h_mascot` painters in team colours (new paint kit) |
| P2 | Slayer shooter | Seeks and shoots foes, strafes, uses sub weapon on contact, splat means respawn | `h_trainer` (team colours) |
| P3 | Roller | Rolls forward painting a wide strip; flings at close range | `s_worker` (team colours) |
| P4 | Charger sniper | Holds a high spot, charges a long shot, repositions after firing | `s_ninja` |
| P5 | Objective runner | Takes the tower or carries the Rainmaker toward the goal, calls help | `h_fighter` |
| P6 | Support | Uses a special as soon as it is full, super-jumps to a teammate under attack | `s_robot` |

Bot rules: 4v4 ordering, a role per bot (about two painters, two fighters at start; memory), ranks set accuracy and reaction (about 0.2-0.5 s; memory), they must obey the same ink, tank and respawn rules as the player.

### Campaign enemies (the enemy faction)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Foot soldiers (basic) | Walk toward you, shoot an ink glob at about 10 m; killed in 1-2 hits; groups of 2-5 (memory) | **Slogwarden** [`goblin`] with a bucket-sprayer |
| E2 | Rotor flyers | Hover above, drop splash shots on a marker; die to a few hits (memory) | **Whirr pod** [`security_drone`] |
| E3 | Large floating carriers | Slowly drift, drop spawnlings, take several hits (memory) | **Bell drifter** [`jellyfish`] |
| E4 | Fixed turrets | Do not move; fire in a fan; tough (memory) | **Cap turret** [`turret`] |
| E5 | Shielded and armoured soldiers | Block frontal hits; vulnerable from the side (memory) | **Plate hulk** [`haunted_armour`] |
| E6 | Snipers with laser | Warning line then a heavy shot (memory) | **Gaze bulb** [`floating_eye`] |
| E7 | Spawner pods | Release small fighters until broken (memory) | **Spore nest** [`spore_puff`] |

### Bosses (five, one per zone; confirmed that five exist)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Stomping giant | Slams feet to create shock waves; hits only in a weak spot after a stomp (memory) | **Rubble striker** [`stone_golem`] |
| B2 | Nozzle boss | Sucks and blasts a stream; weak point inside its mouth (memory) | **Gulp bloom** [`carnivorous_plant`] |
| B3 | Spinning boss | Spins fast and sweeps arena; dodges needed (memory) | **Dust twister** (new model: sand-coloured spinning drum) |
| B4 | Chasing biter | Chases down a track, bites; hit from behind (memory) | **Burrow chaser** [`sand_worm`] |
| B5 | Final king | Multi-phase fight with five stages (confirmed); phase shift at health shares (memory); summons helpers (memory) | **Overseer** [`mech_walker`, enlarged and repainted] |

## 6. Goals and achievements

- **Goal**: win matches by covering more ground, climb the ranks, and clear the campaign.
- **Win**: more of the arena inked than the other team when the 3 minutes run out; in the campaign, beat every boss and the final fight.
- **Lose**: less ground inked at the end; being splatted costs time only.

**Unit 1 must-complete** (each one a check can tell is done):
- Finish the training course (reach its end gate).
- Refill the ink tank by swimming in own ink at least once.
- Climb one wall in squid form.
- Splat at least one foe in the first match.
- Finish one 3-minute Turf War match with the player's team ink share at 50% or more.

Achievement kinds:
1. Win a first match.
2. Cover a set area in one match.
3. Win 10 matches.
4. Splat 5 foes in one match.
5. Win without being splatted.
6. Use each special once.
7. Use each sub weapon once.
8. Swim through 100 m of your own ink.
9. Climb a wall to a high spot.
10. Reach a ranked tier.
11. Win each ranked rule.
12. Try every weapon class.
13. Buy a piece of gear.
14. Fill a gear slot with matched abilities.
15. Clear the first campaign zone.
16. Beat a boss.
17. Clear all 27 lairs.
18. Beat the final fight.
19. Join a themed event.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The squid kids, their names, the pop idol duo and the hub's name | Paint kids from `h_mascot` and others; a new hub name |
| The enemy faction, its boss names and the power-item story | Slogwarden family and Overseer (section 5) |
| Weapon, sub and special names and designs (real shooters, rollers, ink bombs) | Own names; "paint gun", "mop roller", "sticky bomb" etc., made by us |
| Each stage's name, shape and layout | Our own arenas by style rules in section 4 |
| Gear, shops, brands that sell gear | Our own shop and our own fashion items |
| Music and sound effects | Our own loops |
| Rank letters pattern is generic and may stay | Kept as C to S plus |

Not-allowed list: the kids' look and names; the two idols; any stage name or layout; the weapon list; the boss designs; the music; the game's logo.

## 8. Match against what we already have

Base: the walking sim with `"combat"`, `"guns"`, the orbit camera and over-the-shoulder aim, the team match shell (match_shell_teams_rounds) and the shooter bot brain (`"bots"`); the campaign adds boss_phases and fixed levels. Still missing: ink that colours and scores the ground, the swim form, wall climbing in ink.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| S1 Third-person aim camera | orbit camera + over-the-shoulder aim, reticle | 80 | Tune distance and fov |
| S2 Map and super jump | map screen (M), no jump to a team-mate | 20 | Launch arc to a picked seat new |
| S3 Walk and jump | `_move` | 80 | Values only |
| S4 Squid form and swim in ink | surface gels speed patches (extras), swimming base | 25 | New ink surface model |
| S5 Enemy ink slows and hurts | surface gels stick patch (extras) | 30 | Per-team patches, slow hurt |
| S6 Weapon classes | guns kinds as data (auto, scatter, lobber) | 50 | Rollers and brushes new |
| S7 Many main weapons | `game/guns.json` kinds | 50 | Data rows |
| S8 Sub weapons | guns thrown frag, lobber charges | 60 | New sub kinds as data |
| S9 Specials | character build abilities with meters | 40 | Meter filled by inked area new |
| S10 Splat and respawn | team match `respawn` instant, delay 3 s | 80 | Delay 5 s |
| S11 Ink tank | guns `mag` and reload | 50 | Refill by swimming new |
| S12 Turf War (3 minutes) | team match rounds `time`, territory zones (extras) | 30 | Score by painted cells new |
| S13 Ranked rules | team match objective zone and capture | 50 | Zone mode near; escort and carry new |
| S14 Ranks | achievements | 10 | New |
| S15 Map rotation | none | 5 | Timer item |
| S16 Splatfest | none | 5 | New |
| S17 Local two-player | none | 0 | Cut |
| S18 Gear abilities | character build gear feeds, pack shops | 60 | Slots and ability data |
| S19 Figure missions | none | 0 | Cut |
| S20 Campaign | level chain, walking sim combat, bosses | 50 | Records plus enemies |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 Painter bot | shooter bot brain with a `goal` | 30 | Paint-the-lane goal new |
| P2 Slayer bot | shooter bot brain (sight, react, aim, burst, strafe) | 80 | Skill rows |
| P3 Roller bot | bot brain, close range | 30 | Roller weapon new |
| P4 Sniper bot | bot brain `keep` distance, cover points | 50 | Charge shot and high spots new |
| P5 Objective bot | match `creature_brain` goes to its objective | 50 | Escort and carry new |
| P6 Support bot | squad allies (follow, revive) | 20 | Super jump and specials new |
| E1 Foot soldiers | walking sim combat ranged creatures with bolts | 80 | Data entry |
| E2 Rotor flyers | nav `movers` fly | 50 | Drop shots on a marker new |
| E3 Floating carriers | fly movers, boss `summon` | 35 | Summon on a normal kind |
| E4 Fixed turrets | ranged creature at speed 0, boss fan attacks | 60 | Fan shot data |
| E5 Shielded soldiers | boss `weak` from behind with `armour` | 50 | On a normal kind |
| E6 Snipers | ranged, boss `windup` telegraph | 40 | Warning line drawn |
| E7 Spawner pods | boss `summon` adds | 30 | A still spawner kind |
| B1 Stomping giant | boss phases: ring marks, weak during recover | 80 | Data attacks |
| B2 Nozzle boss | boss attacks ranged, weak during recover | 50 | Weak point by place new |
| B3 Spinning boss | boss area attacks | 40 | Spin sweep new |
| B4 Chasing biter | boss, weak from behind | 35 | Track-bound chase new |
| B5 Final king | boss phases, summons, enrage | 70 | Five phases as data |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 Arena stages (16) | fixed levels, level editor | 30 | Build each |
| L2 Stage size | n/a | 20 | Block editor builds |
| L3 Rotation | none | 5 | Timer |
| L4 Campaign (27 lairs, 5 bosses) | level chain, level pieces, bosses | 40 | Build |
| L5 Hub town | pack shops with stalls, walking sim | 50 | Hub with shop stalls and a lobby |
| L6 Progression | character build levels and xp | 40 | Level 10 gate for ranked |
| L7 Units in play order (training, Turf War, ranked, campaign) | level chain, match lobby | 40 | Training as a fixed level, then the match |

Counts: mechanics 20, AI 18, features 7 = 45 rows. At 80 or more: 6 of 45 (13%) (S1, S3, S10, P2, E1, B1).

## 9. To build (everything under 80)

### Code
1. **Paintable ground and the team score** (S4 25, S5 30, S12 30, L1 30): a surface that holds team colours, read by the match shell's score.
2. **Ink guns on the guns base** (S6 50, S11 50, S8 60, S9 40): roller and brush kinds, tank refill by swimming, specials charged by inked area.
3. **Turf and objective rules on the match shell** (S12 30, S13 50, P5 50): area score, escort and carry modes.
4. **Bot roles on the shooter bot brain** (P1 30, P3 30, P4 50, P6 20): painters, rollers, snipers, support.
5. **Enemy kinds**: flyers, carriers, shields, spawners, chase and spin bosses (E2 50, E3 35, E5 50, E7 30, B2 50, B3 40, B4 35, B5 70).
6. **Shop, gear, ranks** (S14 10, S18 60, L6 40).

### Model / art
- Paint kits for `h_mascot`, `h_trainer` in two team colours.
- Dust twister (new model).
- Arena pieces (ramps, ink walls, grates); `skate_ramp`, `bridge_segment` exist.
- picture wanted: a bright arena half covered in two team colours seen from behind a painter.

## 10. Not verified

- Looked up: Wikipedia (4v4, 3-minute Turf War, modes, ranks, weapon classes, specials, gear, amiibo, Splatfest, campaign), Splatoon wiki and Prima summaries (27 lairs, 5 boss kettles, five boss names count), Nintendo pages (rule names).
- From memory: total stage count 16, stage size, main weapon count about 50, sub count, special count, respawn 5 s, ranked match 5 minutes, all enemy health and shot counts, bot role split.
- Not copied: specific stage names and layouts, weapon list.
- Our side from WHAT_WE_HAVE only; no code opened.
- Deepen pass 30 Nov 2026: one web search (Nintendo Life, Nintendo's own site summaries): ranked battles opened at level 10 in the first game. Not found: campaign length, ranked match time in this game. New (memory): training minutes, hours to level 10, campaign minutes per level and boss, launch arena kinds. Section 2 names tagged with catalogue words. Rescored 35 rows against WHAT_WE_HAVE's orbit and aim camera, guns, team match shell, shooter bot brain, boss phases, nav movers, character build and extras (gels, territory); 2% -> 13%; added L7; section 8 base line and section 9 corrected.
