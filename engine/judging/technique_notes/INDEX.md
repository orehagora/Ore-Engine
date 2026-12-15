# Technique notes: index

These notes explain, in our own words, how shipped games implement mechanics that Ore Engine lacks. They come from
reading the decompiled and reconstructed games in the "awesome-rea-games" list (HaozheH3/awesome-rea-games, README
at HEAD, read 2026-11-28). No code, names, assets or data were copied. The licence is given beside every source.

## Notes (most wanted first)
1. [pathfinding_and_group_steering.md](pathfinding_and_group_steering.md): A* over voxel stand-cells and 3D levels, budgets, repath, separation, blocked-by-unit. Read: OpenXcom (GPL-3.0), OpenRA (GPL-3.0).
2. [third_person_action_combat.md](third_person_action_combat.md): lock-on and its camera, stamina, roll i-frames, swept hit arcs, guard and parry windows, stagger, hit-stop. Read: zeldaret/oot (none stated), zeldaret/tww (CC0), zeldaret/ss gauge (CC0).
3. [bot_brain_perception_tactics.md](bot_brain_perception_tactics.md): sight cones with reaction delay, hearing, memory, cover, squads, skill tables, think budget. Read: perfect_dark (MIT), 007 (none stated).
4. [hitscan_and_projectile_guns.md](hitscan_and_projectile_guns.md): fire rate, magazines, spread and recoil, hit zones, penetration, projectiles, blast falloff. Read: perfect_dark (MIT), 007 (none stated).
5. [vehicle_physics_and_ball.md](vehicle_physics_and_ball.md): wheel forces, grip and slip, drift, landing, wall driving, sub-stepped ball collision. Read: REDRIVER2 (MIT), mk64 (none stated), SpaceCadetPinball (MIT).
6. [platformer_movement_3d.md](platformer_movement_3d.md): analog run and turn, jump family, wall kick, ledge grab, platform carry, follow camera. Read: sm64 (CC0), jak-project (ISC).
7. [turn_based_battle_and_effect_interpreter.md](turn_based_battle_and_effect_interpreter.md): turn phases, an action queue, an effect-script interpreter, triggers, seeded RNG, cursor play. Read: pokeemerald (none stated), OpenXcom (GPL-3.0).
8. [swimming_deep_water.md](swimming_deep_water.md): surface and underwater states, buoyancy, breath and drowning, the camera. Read: sm64 (CC0), oot (none stated), jak-project (ISC).
9. [status_effects.md](status_effects.md): timed effect instances, a summed modifier table, stacking rules, rate vs level effects, turn ticks. Read: OpenMW (GPL-3.0), pokeemerald (none stated).
10. [checkpoints_respawn_savestates.md](checkpoints_respawn_savestates.md): continue points, per-level persistent flags, respawning placed enemies, save states. Read: jak-project (ISC), sm64 (CC0), oot (none stated).
11. [boss_phases_and_patterns.md](boss_phases_and_patterns.md): phases by health share, timeline scripts, telegraphs, weighted no-repeat picks, weak-point gates. Read: th06 (CC0), oot boss overlay (none stated).
12. [racing_tracks_laps_ai.md](racing_tracks_laps_ai.md): a waypoint path with progress, laps and anti-shortcut checks, places, AI lines, rubber-banding. Read: mk64 (none stated), REDRIVER2 traffic AI (MIT).

## All games in the list
"Best for" uses our mechanic numbers above. **Bold** means we read that project for a note. Other entries are
judged from the genre and the README only, so open them first if a note needs a third source. Licences come from the
licence file at each repo's HEAD; "none" means none stated. A recompilation (recomp) or port that wraps a ROM is a
poor reading source: its gameplay code is machine-translated, or sits in a decomp listed elsewhere.

| Game | Genre | Project(s) | Licence | Best for |
|---|---|---|---|---|
| Super Mario 64 | Platformer | **n64decomp/sm64**, sm64pc/sm64ex, HarbourMasters/Ghostship, coop-deluxe/sm64coopdx | CC0; none; MIT; none | **6, 8, 10**, 11 |
| Super Mario Sunshine | Platformer | doldecomp/sms, chasem-dev/sms-english, sms-pc-port, sms-launcher | CC0; CC0; MIT; MIT | 6, 8 |
| Super Mario Galaxy | Platformer | SMGCommunity/Petari | CC0 | 6 (gravity-field platforming) |
| Super Mario 64 DS | Platformer | tangosdev/sm64ds-decomp | MIT | 6 |
| Zelda: Breath of the Wild | Action-adventure | zeldaret/botw | none | 2, 9 (partial decomp) |
| Zelda: Skyward Sword | Action-adventure | **zeldaret/ss** | CC0 | **2** (stamina gauge only) |
| Zelda: Ocarina of Time | Action-adventure | **zeldaret/oot**, HarbourMasters/Shipwright | none; none (assets licence only) | **2, 8, 10, 11** |
| Zelda: Twilight Princess | Action-adventure | zeldaret/tp, TwilitRealm/dusklight | CC0; CC0 | 2, 5 (horse) |
| Zelda: Wind Waker | Action-adventure | **zeldaret/tww**, ZeldaWWHDRecomp | CC0; MPL-2.0 | **2** (parry), 8 |
| Zelda: Majora's Mask | Action-adventure | zeldaret/mm, Zelda64Recomp, 2ship2harkinian | none; GPL-3.0; CC0 | 2, 8, 10 |
| Zelda: The Minish Cap | Action-adventure | zeldaret/tmc | none | 1 (2D), 11 |
| Zelda II | Action RPG | troyedwardsjr/z2rs | MIT (clean-room) | 2 (side-view sword) |
| Zelda: Link's Awakening (Switch) | Action-adventure | peiikai/LASRecomp | MIT | (recomp) |
| Metroid Prime | First-person adventure | AxioDL/metaforce, Odrannnn/MetroidPrimePort | none; none | 4, 11 (lock-on beam combat) |
| Sonic Mania | 2D platformer | RSDKModding/Sonic-Mania-Decompilation, RSDKv5-Decompilation | own non-commercial decomp licences | 6 (2D slopes and loops), 11 |
| Sonic Unleashed | Platformer | hedge-dev/UnleashedRecomp | GPL-3.0 | (recomp) |
| Donkey Kong 64 | Platformer | Rainchus/Donkey-Kong-64-Recompiled | GPL-3.0 | (recomp) |
| Crash Bandicoot | Platformer | wurlyfox/c1 | none | 10 (checkpoint crates), 6 |
| Crash Bandicoot 2 | Platformer | Zumbo06/Crash2Recomp, ughman/c2c | none; none | 10 |
| Conker's Bad Fur Day | Platformer | sciaschi/CBFD-Recompiled | MIT | (recomp) |
| Banjo-Kazooie | Platformer | BanjoRecomp, HarbourMasters/Lighthouse | GPL-3.0; CC0 | 6, 8 |
| Castlevania: Symphony of the Night | Action RPG | Xeeynamo/sotn-decomp, BlackLabelHQ/SymphonyRecomp | AGPL-3.0; none | 11, 9 |
| Castlevania 64 | Action | RevoSucks/CV64Recomp, spacefarergames/CV64-Recomp | GPL-3.0; none | (recomp) |
| Sly Cooper | Stealth platformer | TheOnlyZac/sly1, theclub654/ProjectCane | CC0; none | 3 (guard sight cones), 6 |
| Ratchet & Clank | Platformer shooter | OpenRAC/rac1-decomp | GPL-3.0 | 4, 6 |
| Jak and Daxter series | Platformer | **open-goal/jak-project** | ISC | **6, 8, 10**, 5 (Jak 2 and 3 vehicles) |
| The Simpsons Game | Platformer | YesterMester/TheSimpsonsGameRecomp | GPL-3.0 | (recomp) |
| LOTR: The Two Towers | Action | Gumpolas/TooTawersRecomp | MIT | 2 |
| LEGO Island | Adventure | isledecomp/isle, isle-portable | LGPL-3.0 | 5 (simple driving) |
| MediEvil | Action | medievil-decomp, BlackLabelHQ/MediEvilRecomp | MIT; none | 2, 10 |
| ICO | Action-adventure | nathanialf/ico-pc | MIT | 6 (ledges), 3 (companion) |
| King Kong | Action | TekRantGaming/king-kong-recompiled | MIT | (recomp) |
| Pokemon Red/Blue | RPG | pret/pokered | none | 7, 9 |
| Pokemon Crystal | RPG | pret/pokecrystal | none | 7, 9 |
| Pokemon Ruby/Sapphire | RPG | pret/pokeruby | none | 7, 9 |
| Pokemon Emerald | RPG | **pret/pokeemerald** | none | **7, 9** |
| Pokemon FireRed | RPG | pret/pokefirered | none | 7 |
| Pokemon HeartGold/SoulSilver (two games) | RPG | pret/pokeheartgold | none | 7 |
| Pokemon Platinum | RPG | pret/pokeplatinum, cybervisi0n/pokeplatinum | none; none | 7 |
| Pokemon Ultra Sun | RPG | tylergraydev/UltraSunnyMoon | none | 7 (partial) |
| Kingdom Hearts 358/2 Days | Action RPG | Yokimitsuro/khdays-decomp, khdays-port | CC0; MIT | 2 |
| Diablo II: Resurrected | Action RPG | jhaizhou-ops/d2r-mobile | MIT | (compatibility layer) |
| Diablo | Action RPG | diasurgical/DevilutionX, d07RiV/diabloweb | Sustainable Use (source-available); none | 1, 9, 4 (missiles) |
| Morrowind | RPG | **OpenMW/openmw** | GPL-3.0 | **9**, 3, 1 |
| Final Fantasy Tactics Advance | Tactics RPG | Jorge262007/FFTARecomp | none | 7 (recomp) |
| Ultima Underworld I and II (two games) | Dungeon RPG | abedegno/underworld-exhumed | MIT | 1, 9 |
| Vandal Hearts | Tactics RPG | HalmyLyseas/VandalHearts-PcPort | GPL-2.0 | 7 |
| Paper Mario | RPG | pmret/papermario, Paper_Mario_64_Recomp, HarbourMasters/PaperBoat | none; none; CC0 | 7 (timed action commands) |
| The Binding of Isaac | Action roguelike | whylurking/IsaacRecomp | MIT (engine code) | 4 (tears), 9 |
| Lost Odyssey | RPG | freefrank/LostOdysseyRecomp | GPL-3.0 | (recomp) |
| GTA: Vice City Stories | Open-world action | PSPRecomp vcs profile, codepdbh/PSPRecomp-VCS-Android | MIT; MIT | (recomp) |
| GTA: Liberty City Stories | Open-world action | elmasas/lcs-recomp | MIT | (recomp) |
| GoldenEye 007 | FPS | **n64decomp/007**, jkdansereau/goldeneye-pc-port | none; MIT | **3, 4** |
| Halo | FPS | chrissotraidis/projectreach | none | (compatibility layer) |
| Halo 2 | FPS | kirklandsig/halo2-decompiled | GPL-3.0 | 3, 5 (not opened) |
| Super Smash Bros. Ultimate | Fighting | Denkishi/ssbu-recomp | GPL-3.0 | (recomp) |
| DBZ Budokai Tenkaichi 3 | Fighting | z3xox/Tenkaichi3Decomp | AGPL-3.0 | 2 (lock-on fighting) |
| Super Smash Bros. Melee | Fighting | doldecomp/melee, Hero88go/melee-unlocked | none; GPL-3.0 | 2 (hitboxes, hitlag), 9 |
| Saints Row | Open-world action | whompay/SaintsReborn | Apache-2.0 | 5, 4 |
| Star Fox 64 | Rail shooter | Starfox64Recomp, HarbourMasters/Starship | GPL-3.0; CC0 | 11 (boss patterns), 4 |
| Perfect Dark | FPS | **n64decomp/perfect_dark**, perfect-dark-pc-port | MIT; MIT | **3, 4** |
| Syphon Filter | Third-person shooter | Madxbio97/SF-pc-port | MIT | 3, 4 |
| Syphon Filter: The Omega Strain | Third-person shooter | zm2283145/syphon-filter-omega-strain-decomp | none | 3, 4 |
| The Darkness | FPS | portingpete/The-Darkness-Recomp | GPL-3.0 | (recomp) |
| P.T. | Horror | LoreanXavier/pt-pc | GPL-3.0 | (port) |
| Silent Hill | Horror | shdecompilations/silent-hill-decomp | GPL (version per file header) | 3 (enemy senses), 2 |
| Dead Rising 2: Case Zero | Action | wivi514/..._Case_Zero_Xenon_Recomp | PolyForm Noncommercial | (recomp) |
| Dead Rising 2: Case West | Action | wivi514/..._Case_West_Xenon_Recomp | PolyForm Noncommercial | (recomp) |
| Fatal Frame | Horror | Mikompilation/Himuro, MikuPan | MIT; AGPL-3.0 | 11 (ghost fights), 3 |
| Mario Kart 64 | Racing | **n64decomp/mk64**, MarioKart64Recomp, HarbourMasters/SpaghettiKart | none; GPL-3.0; none | **5, 12** |
| Need for Speed: Most Wanted | Racing | SpeedBreakerProject/speedbreaker | GPL-3.0 | 12, 5 (recomp) |
| Need for Speed: Underground 2 | Racing | codepdbh/nfsu2-recompiled | none | (recomp) |
| Skate 3 | Sports | mchughalex/skate3recomp | none | (recomp) |
| DOA Xtreme Beach Volleyball | Sports | NoRain211/doaxvb-re | GPL-3.0 | 5 (ball) |
| FIFA Street | Sports | samuelit0davila/fifa-street-pc-port | MIT | 5 (ball), 3 (team AI) |
| Crash Team Racing | Kart racing | CameronRedmore/Crash-Team-Racing-Turbocharged | GPL-3.0 | 12, 5 (not opened) |
| Tony Hawk's Pro Skater | Sports | LANCommander/TonyWasAProSkater | none | 6 (grind and air) |
| WWE SmackDown vs. Raw 2011 | Fighting | SVR2011-Recomp, wwe-svr2011-pc | BSD-3; MIT | (recomp) |
| The Simpsons Wrestling | Fighting | TekRantGaming/simpsons-wrestling-recompiled | none | (recomp) |
| Driver | Driving | alexbeavs-ps1-ports/driver-recomp | PolyForm Noncommercial | 5 (recomp) |
| Driver 2 | Driving | **OpenDriver2/REDRIVER2** | MIT | **5, 12** (traffic and cops) |
| Ski or Die: Snowball War | Arcade | tuunanet/rea-ski-or-die-reconstruction | MIT or Apache-2.0 | 4 (thrown arcs) |
| Animal Crossing | Life sim | ACreTeam/forest, ac-decomp, flyngmt/ACGC-PC-Port | CC0; CC0; dual (CC0 + own) | 10 (persistent world flags) |
| Animal Crossing: Wild World | Life sim | banatic/acww-decomp | CC0 | 10 |
| The Sims: Bustin' Out (GBA) | Life sim | DaBrown95/tsbodp | MIT | 3 (needs-driven agents) |
| Command & Conquer / Dune 2000 | RTS | **OpenRA/OpenRA** | GPL-3.0 | **1** (group moves), 3 |
| RollerCoaster Tycoon 2 | Management | OpenRCT2/OpenRCT2 | GPL-3.0 | 1 (crowd paths), 12 (track pieces) |
| X-COM: UFO Defense | Tactics | **OpenXcom/OpenXcom** | GPL-3.0 | **1, 7**, 3 |
| Theme Hospital | Management | CorsixTH/CorsixTH | MIT-style | 1, 3 |
| Mario Party 4 | Party | mariopartyrd/marioparty4 | CC0 | 7 (board turns) |
| Pokemon Snap | Rail photo | JackandBeans/Snap64Recomp | GPL-3.0 | (recomp) |
| Chrome Dinosaur Runner | Arcade | zhxunzh84/rea-dino-reverse-engineering | MIT | 6 (2D jump feel) |
| 3D Pinball: Space Cadet | Pinball | **k4zmu2a/SpaceCadetPinball** | MIT | **5** (ball collision) |
| Touhou 6 | Bullet hell | **GensokyoClub/th06** | CC0 | **11** |
| Touhou 8 | Bullet hell | N0zoM1z0/th08, th08-web | MIT; MIT | 11 |
| Touhou 9.5 | Bullet hell | N0zoM1z0/th095 | MIT | 11 |
| Touhou 4 | Bullet hell | N0zoM1z0/th04 | MIT | 11 |
| DX-Ball | Brick-breaker | N0zoM1z0/dx-ball | MIT | 5 (ball bounces) |
| Larax & Zaco | Arcade | Hubert-Rybak/lezac-decompilation | none | - |
| The Little Prince: Among the Stars | Browser 3D | (no repository listed) | - | - |
| Roadster City | Browser driving | 0xCodez/roadster-city | none | 5 |

The table has one row per game. Two rows each cover two games, so they stand for 103 games in total.
