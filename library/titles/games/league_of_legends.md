# Breakdown: League of Legends (2009, the standard 5v5 map; the nine other players are AI)

Facts come from Wikipedia and the official League wiki pages for turrets, minions, the epic monsters, gold and death timers; a search summary gave class names and the dragon pit. Items marked (memory) were not found.
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

Two teams of five each pick a champion with four special moves, level up and buy gear as they earn gold, and push three lanes of marching minions past defensive towers until one team destroys the other's core building. A match is a 25-45 minute (memory) tug of war: lane duels, roaming ganks from a jungler, neutral monsters that grant team-wide boosts, and team fights. What cannot be removed: top-down click-to-move play, the 5v5 teams, three lanes with minion waves and turrets, gold and levels that make one champion stronger over a match, and a core to destroy. Here the nine others are AI bots that must play these roles.

## 2. Mechanics

**Camera and control**
- **View**: fixed angled top-down camera that follows your champion or is moved by the mouse near screen edges (memory); no player-controlled rotation.
- **Click-to-move**: right-click on ground walks there, on an enemy attacks it; movement is not tied to the keyboard (memory: WASD is not used).
- **Fog of war**: you only see what your team's units and wards see; enemy units in bushes stay hidden until you are close (memory).
- **Minimap, pings, chat**: a corner map with live team positions; quick pings tell allies to come, danger, missing enemy (memory).

**Champion**
- **Four abilities plus a passive**: three basic abilities (ranks 1-5, one point per level, max rank 5; memory) and an ultimate (ranks 1-3, first point at level 6, then 11 and 16; memory), each with a cost, a cooldown and a target kind.
- **Target kinds**: a straight line shot, a click on a unit, a spot on the ground, a self cast, or a cone (memory).
- **Auto attack**: a unit attack with a windup and attack speed; move and attack are freely interleaved (memory).
- **Stats**: health, mana or another resource, attack damage, ability power, armour, magic resistance, attack speed, move speed, crit, cooldown cut (memory). Armour and resistance reduce damage by a share = value / (100 + value) (memory).
- **Level and experience**: levels 1-18 (looked up as the cap in the death table); experience from nearby kills and objectives.
- **Crowd control**: stun, slow, root, knock-up, silence, fear, taunt, suppress (memory).
- **Summoner spells**: two short-cooldown extras picked before the match (heal, short teleport, ignite and so on; memory).

**Economy**
- **Gold**: start 500; passive 20.4 per 10 s from 1:05; last-hit minion bounties about 20 (melee), 14 (caster), 50-69 (cannon, rising); average wave about 115-150 gold.
- **Shop and items**: recall to base (about 8 s channel; memory) to buy; six item slots and a trinket slot (memory); components combine into larger items.
- **Kill bounty**: killer gets gold, assisters a share; a long kill streak raises the bounty and ending a streak pays extra (shutdown, amount not found).
- **Death timer**: base seconds by level 1-18: 10, 10, 12, 12, 14, 16, 20, 25, 28, 32.5, 35, 37.5, 40, 42.5, 45, 47.5, 50, 52.5; after 15:00 it grows by up to 50%; maximum 78.75 s.

**Lanes, minions, structures**
- **Minion waves**: first at 0:30 then every 30 s; every 25 s from 14:00 and every 20 s from 30:00; per wave 3 melee + 3 caster (casters drop to 2 after 30:00); cannon minion from the third wave (1:30) every 3rd wave, every 2nd wave from 14:00, every wave from 25:00; minions in a wave spawn 0.8 s apart; they upgrade at 0:30 and every 90 s after; hit champions and towers at 60% damage.
- **Super minions**: a destroyed inhibitor sends one super minion down that lane, two per lane if all three are down; no cannon in those waves.
- **Turrets**: 3 lanes x (outer, inner, inhibitor turret) = 9 per team, plus 2 beside the core = 11. All: range 750 units, 0.833 attacks per second. Health outer 9,000, inner 5,000, inhibitor 4,750, core turrets 3,500; damage rises with game time from about 182 up to 427; armour and resistance 60 (outer decays after 11:00).
- **Turret targeting priority**: cannon and super minions, then melee, then casters, then champions; it switches to a champion who hits an ally champion within 1,400 units.
- **Turret plates**: each outer lane turret has 5 plates worth 120 gold each to the team near it; the first turret down gives 300 bonus gold; outer bounty 50 global, inner and inhibitor 25.
- **Inhibitors**: 3 per team; destroying one opens that lane's inner base and sends super minions; they come back after about 5 minutes (memory).
- **Core**: one per team behind the base; destroying it ends the match.
- **Distance**: the two cores are about 20,500 units apart.

**Neutral monsters**
- **Small camps**: 6 camps per side, mirrored across the river: two buff camps (a blue and a red kind) and four small camps; each camp respawns by itself (first spawn about 1:30 and respawn 2:15 to 5:00 by camp; memory).
- **Buff camps**: kill one and the champion gets a timed boost (mana/cooldown or damage-over-time slow; about 2 min; memory).
- **River crab (scuttler)**: one per river half, runs away when hit, gives a speed and vision boost when killed (memory); first about 3:30 (memory).
- **Void grubs**: an early epic camp in the top river pit (about 6:00, memory); each kill adds stacking damage to towers.
- **Herald**: spawns about 15:00 (wiki data, sources disagree); a kill lets a team bring it down a lane as a charging ally that smashes towers.
- **Elemental drakes**: first spawn 5:00, respawn 5:00 after each kill; six types (chemtech, cloud, hextech, infernal, mountain, ocean) each give a permanent team boost; the fourth kill by a team gives a Dragon Soul; the elder dragon spawns 6:00 after that and gives a short strong boost.
- **Big baron**: first spawn 20:00, respawn 6:00 after a kill; about 17,800-19,200 health; kill gives 150 gold to all of the team plus 100 to the killer, 650 team experience (looked up) and a 3-minute team boost that also powers nearby minions.

**Match flow**
- **Pick phase**: ban some champions and each player picks one before the match (memory).
- **Match length**: no time limit; surrender vote after about 15-20 minutes (memory).
- **HUD**: your health and resource bars, four ability icons with cooldowns, items, gold, scoreboard of kills/deaths/assists, minimap.

## 3. Themes and features

- A competitive arena: a fantasy world of many races and magic; each champion has its own look and voice.
- Modes: the standard 5v5 map (this breakdown); a one-lane random-pick brawl; an auto-battler mode; rotating event modes (looked up on Wikipedia). Only the standard 5v5 is covered here.
- A huge roster (173 as of 2025-2026) with a new one every few months; here a small starting roster of 20 is enough, grouped by pattern (section 5).
- Ranked ladder and matchmaking; here replaced by the AI skill tiers.
- Voice lines, announcer calls, a team scoreboard; each is replaced by our own.

## 4. Level layout and count

- One map, square, two bases in opposite corners, 3 lanes (top, middle, bottom) joined by a jungle on each side of the diagonal river (Wikipedia). Rules: the bases are mirror images; each lane has 3 turrets and 1 inhibitor per team; 2 turrets guard the core; each jungle half holds 6 camps and one river crab; the dragon pit is in the bottom half and the baron pit in the top half; brush patches give hiding.
- Counts for our version: 1 map, 3 lanes, 22 turrets, 6 inhibitors, 2 cores, 12 small camps (6 x 2), 1 dragon pit, 1 baron pit, about 20 brush patches (memory).
- Progression: lane phase (0-14 min), mid game objectives (14-25), late game baron and elder (20+); no gates except turret order (outer, then inner, then inhibitor, then core turrets).
- Never copied: the exact layout of the original map, its names and art.
- Run length: 25-45 minutes (memory); we target 20 minutes by faster gold.

## 5. Everything with AI

Health class: a minion about 500-900 health (memory); a champion 550-700 at level 1 growing to 2,000-3,500 at 18 (memory); a turret 3,500-9,000 (looked up); the baron about 18,000 (looked up).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Melee minion | 3 per wave, spawns every 30 s from 0:30, walks the lane, attacks nearest enemy minion/champion/turret in about 1.5 m; 60% damage to champions and structures; ~20 gold bounty; upgrades every 90 s. | **Lane pawn** [`goblin`, retinted team colour] |
| A2 | Caster minion | 3 per wave (2 after 30:00), ranged about 5 m, stays behind the melee; ~14 gold. | **Lane pawn archer** [`imp` with a bow] |
| A3 | Siege (cannon) minion | From 1:30 every 3rd wave, 2nd from 14:00, every wave from 25:00; tougher, longer range, 50-69 gold. | **Siege pawn** [`mech_walker`, small] |
| A4 | Super minion | One per lane when an inhibitor is down (two when all are); big, strong, leads the wave. | **Giant pawn** [`armoured_ogre`] |
| A5 | Lane turrets (outer, inner, inhibitor) | Range 750 units, 0.833 shots/s, damage 182-427, priority cannon/super then melee, caster, champion; switches to the champion that hit an ally; plates and bounties as in section 2. | **Lane gun post** [`turret`, three tiers] |
| A6 | Core turrets and core | 2 turrets with 3,500 health; the core ends the match. | **Heart reactor** [`reactor_core`] and core turrets [`turret`] |
| A7 | Small jungle camps (4 kinds) | Stand idle; attack back when hit; return to spot and heal if you leave; respawn on a timer. | **Wild pack kinds**: [`rat`], [`wolf`], [`boar`], [`spider`] |
| A8 | Two buff camps | Strong camp of 3 (a boss plus 2 small); boss drops a timed boost. | **Boost beasts**: [`stone_golem`] (blue glow) and [`yeti`] (red tint) |
| A9 | River crab | Flees from you when hit; kill gives speed + vision zone; respawns. | **Skitter** [`crab`] |
| A10 | Void grubs | 3 in the top pit, spawn once early; kills stack tower damage. | **Larva cluster** [`spore_puff` x3] |
| A11 | Rift herald | Spawns ~15:00 in the baron pit; kill, then carry it to a lane; it charges the nearest turret. | **Siege gargoyle** [`gargoyle`] |
| A12 | Six elemental drakes | One at a time at 5:00, respawn 5:00; each kind gives its own team boost; random element order; 4 kills = soul. | **Elemental beasts**: [`wyrm`] retinted per element (6) |
| A13 | Elder dragon | 6:00 after a team gets soul; huge; its kill gives a short team boost with an execute effect (memory). | **Elder wyrm** [`dragon_red`, retinted] |
| A14 | Baron | 20:00 spawn, 6:00 respawn; ~18,000 health; spits and slams; kill gives the 3-minute boost. | **Pit tyrant** [`spider_queen`, retinted] |
| A15 | AI top-laner (other player) | Takes the top lane; farms last hits, trades hits when the enemy uses an ability, retreats at 30% health, returns after shopping; teleports to fights (memory). | bot driving a fighter-pattern champion (see A21-A44); body [`h_fighter`] |
| A16 | AI mid-laner | Middle lane; farms, pushes waves, helps both side lanes at 6+ min; casts abilities on cooldown at enemies in range. | bot with a burst-mage body [`h_mage`] |
| A17 | AI jungler | Clears camps in a fixed route (small camps, buff, crab), walks to a lane that is pushed forward and helps kill; takes drakes at spawn if team near. | bot, body [`h_hunter`] |
| A18 | AI marksman | Bottom lane; keeps max range, kites back after each shot, stays behind the support; targets nearest, not highest value. | bot, body [`h_soldier`] |
| A19 | AI support | Bottom lane next to the marksman; stays within 6 m of the partner, uses heal/shield when ally health under 50%, places vision wards (memory). | bot, body [`h_healer`] |
| A20 | AI skill tiers | Reaction delay 0.2 s to 0.8 s, miss share of line shots 5-45%, use of objectives by timer, team grouping to fight after 14:00. | settings table for the bot |

Roster patterns. Every original champion fits one of these; our small roster of 20 uses 20 of them, the rest are for later. Behaviour mechanics kept, look and name new (bodies from `h_*` or creatures):

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A21 | Marksman group | Ranged auto-attacks, attack-speed scaling, no big spell damage, one mobility move; weak early, strong late. | [`h_soldier`] bow |
| A22 | Burst mage | Short cooldown chain of 3 spells that kill in 2 seconds, low health. | [`h_mage`] |
| A23 | Artillery mage | Long-range line and ground spells (range 1,000-1,500 units; memory); weak close up. | [`s_wizard`] |
| A24 | Battle mage | Sustained area damage in a short range, wants to stand in the fight. | [`s_robot`] |
| A25 | Enchanter (support) | Heals/shields a chosen ally; speed boost; low damage. | [`h_healer`] |
| A26 | Catcher (support) | Pulls or stuns an enemy at range, then the team kills it. | [`h_hunter`] |
| A27 | Juggernaut fighter | Tanky melee, slow, no gap closer; slows enemies near. | [`orc_brute`] model as body |
| A28 | Diver fighter | Jumps in on the back line, dash plus stun, bursts, then dies or leaves. | [`h_swordsman`] |
| A29 | Assassin slayer | Stealth or blink to a lone target and kills it in 1-2 seconds, then resets cooldowns on a kill. | [`s_ninja`] |
| A30 | Skirmisher slayer | Wins duels: dash on a short cooldown, damage grows with fights. | [`h_fighter`] |
| A31 | Vanguard tank | Engages with a big knock-up or pull, soaks damage. | [`armoured_ogre`] |
| A32 | Warden tank | Peels for carries: shields allies, slows chasers. | [`haunted_armour`] |
| A33 | Specialist, pets | Spawns small allies that fight (turrets, mines, minion packs). | [`s_gremlin`] |
| A34 | Skillshot line kind | A bolt that goes along a line and hits the first enemy; can be dodged. | in A21, A23 bots |
| A35 | Click-target kind | Instant hit on a clicked enemy in range; cannot be dodged. | in A22 |
| A36 | Ground-target area kind | A zone appears at a point after a 0.5-1 s delay and damages those in it. | in A23 |
| A37 | Dash / blink kind | Move 400-600 units in 0.25 s; cooldown 8-20 s (memory). | in A28-A30 |
| A38 | Stealth kind | Invisible for 3-5 s (memory) unless an enemy ward or sweep sees it. | in A29 |
| A39 | Shield and heal kind | Absorbs damage for 2-3 s or restores health to ally; stays at 3 or fewer casts. | in A25 |
| A40 | Stance-change kind | Two forms with different spell sets; swap on a button. | [`s_catfolk`] |
| A41 | Global / long-range ultimate kind | Hits across the map or a very long line, 100+ s cooldown (memory). | in A23 |
| A42 | Execute kind | Does more damage the lower the target's health. | in A29 |
| A43 | Damage-over-time and stacking kind | Marks that stack to a burst. | in A24 |
| A44 | Revive / second-life kind | One death undone every 300 s (memory). | [`s_skeleton`] |

## 6. Goals and achievements

- Goal: destroy the enemy core before they destroy yours. Lose: the opposite. Surrender ends it early (memory).
- Achievements (our own words): first kill; first assist; first last-hit; reach level 6; reach level 18; kill 100 lane pawns; destroy a turret; destroy an inhibitor; kill a boost beast; kill an elemental beast; collect a soul; slay the pit tyrant; win a match; win without losing a turret; win under 20 minutes; kill a stealth champion; an ace (all five enemies dead in 10 seconds); a 10-kill streak; a comeback win from 10,000 gold behind (memory: the original has a gold-gap measure); place 50 wards (memory); win as each class; finish a match with no deaths.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, the name "Summoner", "Nexus", "Inhibitor", "Baron", "Dragon", "Herald", "Rift" | "Pilot", "Heart reactor", "Lane lock", "Pit tyrant", "Elemental beast", "Siege gargoyle", "the Arena" (section 5) |
| Every champion's name, look, voice lines, abilities | Our roster of 20 from the pattern list (A21-A44) |
| The exact map layout | A new mirrored 3-lane map with the same counts (section 4) |
| Minion and turret designs | Lane pawns, gun posts (A1-A6) |
| Item list and shop names | Our own 40 items in 6 kinds (memory estimate), new names |
| Music, announcer, champion lore | Our own |
| Ability names and icons | Our own, from pattern kinds |

Not-allowed list for a building agent: no original champion names, abilities or looks; no copy of the map; no original item names; no announcer lines; no brand art.

## 8. Match against what we already have

Base: the block sandbox for combat and AI, since the walking sim has none. Both are first person or a fixed follow camera; nothing is click-to-move, there are no abilities, no gold, no teams, no multiplayer roles.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Angled top-down camera | `cam.offset` above/side, walking sim only | 40 | New record, add edge-pan |
| M2 Click-to-move and attack | none; WASD only | 10 | New input path |
| M3 Fog of war and wards | none | 0 | New |
| M4 Minimap, pings, chat | compass and place name | 10 | Minimap new |
| M5 Four-ability kit with ranks | data attacks on creatures only | 15 | Player ability system new |
| M6 Target kinds | creature bolts, area attacks | 30 | Reuse shapes for player |
| M7 Auto attack | melee 0.45 s hits | 40 | Add range and attack speed |
| M8 Stats and damage reduction | armour points 4% each | 25 | New stat table |
| M9 Level and experience | experience levels in sandbox | 30 | Switch to 1-18 with stats |
| M10 Crowd control | none (knockback only) | 10 | New |
| M11 Summoner spells | none | 0 | New |
| M12 Gold and passive income | none | 0 | New |
| M13 Shop and items | crafting screen, 36 slots | 15 | New shop UI |
| M14 Kill bounty and streaks | none | 0 | New |
| M15 Death timer table | death and bundle | 25 | Table plus respawn point |
| M16 Minion waves | spawning pool, no waves | 20 | Timed lane waves |
| M17 Super minions | none | 0 | New |
| M18 Turrets | creature bolts, `turret` model | 40 | Static shooter with priorities |
| M19 Turret targeting and plates | none | 5 | New |
| M20 Inhibitors | none | 0 | New |
| M21 Core and win | boss kill, goal | 20 | New win rule |
| M22 Small jungle camps | wild spawn pool | 35 | Placed camps with leash |
| M23 Buff camps and effects | none | 10 | Status effects new |
| M24 River crab | passive flee | 55 | Flee plus reward |
| M25 Void grubs | none | 10 | Tower damage stack |
| M26 Herald | none | 5 | New carried ally |
| M27 Drakes and soul | dragon in a realm | 25 | Timer plus team buffs |
| M28 Elder boost | none | 5 | New |
| M29 Baron and boost | boss code only | 25 | Bar exists; buff new |
| M30 Pick and ban | none | 0 | New menu |
| M31 Surrender vote | none | 0 | New |
| M32 HUD | sandbox HUD (hearts etc.) | 25 | New bars and scoreboard |
| M33 Match flow and mode | no teams | 0 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Melee pawn | hostile creature, no wave | 40 | Lane following new; model `goblin` 91 |
| A2 Caster pawn | ranged creature | 55 | Retarget minions; `imp` 91 |
| A3 Siege pawn | ranged creature | 40 | `mech_walker` 91 |
| A4 Giant pawn | boss walk | 30 | `armoured_ogre` 91 |
| A5 Lane gun post | creature bolts, `turret` | 45 | Priority rules |
| A6 Core turrets and core | `reactor_core` | 35 | Win rule |
| A7 Small camps | creature kinds, wander | 50 | `rat` `wolf` `boar` `spider` finished |
| A8 Buff camps | none | 25 | `stone_golem` `yeti` finished, buff new |
| A9 River crab | passive flee | 60 | `crab` finished |
| A10 Larva cluster | spawn groups | 40 | `spore_puff` |
| A11 Siege gargoyle | flyer motion set | 30 | `gargoyle` |
| A12 Elemental beasts | dragon | 35 | `wyrm` |
| A13 Elder wyrm | dragon | 45 | `dragon_red` 74 |
| A14 Pit tyrant | slam and volley code | 40 | `spider_queen` |
| A15 Top bot | sandbox bot | 10 | Different game goals |
| A16 Mid bot | sandbox bot | 10 | New |
| A17 Jungle bot | sandbox bot | 10 | New |
| A18 Marksman bot | bot shoots flyers | 15 | New |
| A19 Support bot | none | 5 | New |
| A20 Skill tiers | none | 5 | New table |
| A21-A44 Roster patterns (24 rows treated as 24 items) | data attacks, bolts, teleport | 15 | Player and bot ability system new; bodies `h_*` 91 |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Mirrored 3-lane map | level editor, fixed level | 25 | Build with walls and models |
| F2 Roster of 20 | people bodies 53 | 55 | Reuse and retint bodies |
| F3 Match modes and ladder | none | 0 | Not needed at first |
| F4 Lane/gun/camp models | `turret`, `goblin`, `crab` etc. | 85 | Reuse |
| F5 Map props | level pieces 112 | 85 | Reuse |
| F6 PS1 look | renderer | 100 | Already there |
| F7 Sounds | sound ids 54 | 40 | New announcer and ability sounds |
| F8 Auto-player | sandbox bot | 10 | New team bot |

Counts: mechanics 33 + AI 44 (A21-A44 scored as a block of 24 rows, counted 24) + features 8 = 85 rows; at 80 or more: 2 of 85 (2%).

## 9. To build (everything under 80)

**Code**
1. Team and match core (M33, M12-M14, M21, M30, M32, A15-A20, F8): two teams, bot roles, gold, shop, scoreboard, win rule. Lifts about 20 rows.
2. Champion ability system and click-to-move (M2, M5-M11, A21-A44): four abilities with ranks, target kinds, crowd control, a table-driven roster. Lifts about 40 rows.
3. Lanes and structures (M16-M20, A1-A6): wave timer, lane walking, turret priority, inhibitors, super waves.
4. Neutral objectives (M22-M29, A7-A14): camps with leash, boosts, drake timer and soul, baron, herald.
5. Camera, minimap and fog (M1, M3, M4).

**Model / art**
- Eleven model retints and the 20 champion bodies (people bodies are finished, only retints).
- A Heart reactor in team colours; Lane gun post tiers.
- picture wanted: a top-down mock-up of the mirrored map with lanes, camps and pits at 276 x 191 for the TV.
- Sounds: ability casts, turret shot, announcer lines, team music loop.

## 10. Not verified

- Looked up: Wikipedia (release 2009, 173 champions, 5v5, modes, win condition); the League wiki pages for turrets (health, damage, range, plates, targeting), minions (spawn timing and composition, gold), the Baron (20:00 spawn, 6:00 respawn, rewards, 3-minute boost), the dragon pit (5:00 first spawn, 5:00 respawn, soul rule, 6:00 elder), gold (500 start, 20.4 per 10 s from 1:05), death timers (full table), the jungle page (6 camps per side); a search summary for class and subclass names (classes: controller, fighter, mage, marksman, slayer, tank, plus specialist) and for herald timing (conflicting: 15:00 vs 16:00 vs old 8:00).
- Still from memory: champion base health and speed, ability rank counts and the ultimate levels, item slots, recall time, crowd control list, summoner spell kinds, jungle camp respawn and buff durations, void grub and scuttler timings, inhibitor respawn, brush count, match length, surrender timing, most per-pattern cooldowns.
- Our project: only `WHAT_WE_HAVE.md` read.
- Doubt: row A21-A44 were scored as one block; counts treat them as 24 rows.
- Owner call: class names are generic. The champion-pattern idea (ability archetypes) is the trademark; kept as behaviour only.
