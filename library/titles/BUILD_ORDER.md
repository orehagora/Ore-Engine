# Build order: which engine bases unlock the most games

Made from `tags/part_*.json` (every game in `queue.json` tagged with the bases in `library/genres.json` `"bases"` that its "To build" section asks for). 449 games tagged; 447 need at least one base. No script in `tools/` writes this file (`tools/picture_queue.py` reads it). Which bases are built now is the `"state"` in `library/genres.json` (14 Dec 2026: 62 bases, 35 finished, 27 untested).

A game counts as **unlocked** when every base it needs is built. Its own one-off items (the `own` field in the tags) and its content still have to be made.

`ui_hud_and_screen_mode` is left out of the ranking: taggers applied it unevenly (it was tagged on 142 games) and almost every new mode needs some of it, so it is built piece by piece alongside each base.

## 1. Bases by how many games need them

| # | Base | Games that need it | Games where it is the biggest gap | Depends on | Technique note |
|---|---|---|---|---|---|
| 1 | Inventory, money and shops outside the sandbox (`inventory_money_shop`) | 159 | 1 | ui_hud_and_screen_mode | - |
| 2 | Health, damage and hostile creatures in the walking sim (`walking_sim_combat_core`) | 134 | 11 | - | - |
| 3 | Boss phases and patterns (`boss_phases`) | 128 | 1 | walking_sim_combat_core | boss_phases_and_patterns.md |
| 4 | Checkpoints, continues and saves (`checkpoints_and_saves`) | 115 | 0 | - | checkpoints_respawn_savestates.md |
| 5 | Quest and mission engine (`quest_mission_engine`) | 108 | 0 | triggers_cutscenes_qte | - |
| 6 | Creature path finding and movers (`creature_navigation`) | 104 | 4 | - | pathfinding_and_group_steering.md |
| 7 | Guns: hitscan and projectiles (`guns_hitscan_projectile`) | 102 | 21 | walking_sim_combat_core | hitscan_and_projectile_guns.md |
| 8 | Hand-built levels with keys, switches and movers (`placed_levels_keys_switches`) | 97 | 3 | - | - |
| 9 | Stats, levels, skill trees and cooldown abilities (`rpg_character_build`) | 84 | 8 | ui_hud_and_screen_mode | - |
| 10 | Vehicle mover (`vehicle_mover`) | 82 | 37 | - | vehicle_physics_and_ball.md |
| 11 | Map screen, minimap, radar and fog of war (`maps_radar_fog`) | 82 | 0 | ui_hud_and_screen_mode | - |
| 12 | Third-person orbit camera and aim (`third_person_camera_and_aim`) | 72 | 13 | - | - |
| 13 | Dialogue boxes, choices and story flags (`dialogue_and_choices`) | 64 | 5 | ui_hud_and_screen_mode | - |
| 14 | Game clock, calendar and weather (`world_clock_calendar_weather`) | 62 | 7 | - | - |
| 15 | Status effects (`status_effects`) | 60 | 3 | - | status_effects.md |
| 16 | Companion AI, downed state and revive (`squad_companions_and_revive`) | 56 | 3 | creature_navigation | - |
| 17 | Cursor camera and world picking (`cursor_world_picking`) | 54 | 5 | - | - |
| 18 | Rigid-body and ball physics (`rigid_body_and_ball_physics`) | 51 | 18 | - | vehicle_physics_and_ball.md |
| 19 | Triggers, cutscenes and quick-time events (`triggers_cutscenes_qte`) | 49 | 10 | - | - |
| 20 | 2D side-view mode (`side_view_mode`) | 47 | 14 | - | - |
| 21 | Wave spawner and director (`wave_spawner_director`) | 46 | 3 | - | - |
| 22 | Third-person melee combat (`third_person_melee_combat`) | 45 | 23 | third_person_camera_and_aim, walking_sim_combat_core | third_person_action_combat.md |
| 23 | Team match shell (`match_shell_teams_rounds`) | 44 | 17 | ui_hud_and_screen_mode | - |
| 24 | Top-down and isometric mode (`top_down_mode`) | 43 | 20 | - | - |
| 25 | Sprint, crouch, prone, mantle and stamina (`movement_stances_stamina`) | 40 | 2 | - | - |
| 26 | Platformer movement set (`platformer_movement`) | 40 | 17 | - | platformer_movement_3d.md |
| 27 | Deep water and swimming (`swimming_deep_water`) | 38 | 2 | - | swimming_deep_water.md |
| 28 | Combat bot brain (`shooter_bot_brain`) | 35 | 0 | creature_navigation, guns_hitscan_projectile | bot_brain_perception_tactics.md |
| 29 | Local multiplayer and split screen (`local_multiplayer_split_screen`) | 33 | 0 | - | - |
| 30 | Management economy (`management_economy`) | 33 | 5 | ui_hud_and_screen_mode | - |
| 31 | Stealth detection (`stealth_detection`) | 32 | 11 | creature_navigation | bot_brain_perception_tactics.md |
| 32 | Flight mover (`flight_mover`) | 26 | 12 | - | - |
| 33 | NPC needs, schedules and relationships (`npc_life_sim`) | 26 | 5 | creature_navigation, world_clock_calendar_weather | - |
| 34 | Roads, traffic and law (`road_network_traffic`) | 23 | 1 | vehicle_mover, creature_navigation | - |
| 35 | Cover system (`cover_shooting`) | 22 | 2 | guns_hitscan_projectile, third_person_camera_and_aim, shooter_bot_brain | bot_brain_perception_tactics.md |
| 36 | Forced-scroll stage (`forced_scroll_stage`) | 22 | 20 | - | - |
| 37 | Turn-based battle loop (`turn_based_battle_loop`) | 21 | 11 | ui_hud_and_screen_mode, data_effect_interpreter | turn_based_battle_and_effect_interpreter.md |
| 38 | Random loot and rarity (`loot_rarity_generator`) | 20 | 0 | inventory_money_shop | - |
| 39 | Effect interpreter from data (`data_effect_interpreter`) | 19 | 0 | - | turn_based_battle_and_effect_interpreter.md |
| 40 | Generated floors and run structure (`roguelike_run`) | 19 | 6 | - | - |
| 41 | Race manager and rival drivers (`race_manager_ai`) | 18 | 1 | vehicle_mover | racing_tracks_laps_ai.md |
| 42 | Versus fighting core (`versus_fighting_core`) | 18 | 15 | walking_sim_combat_core | - |
| 43 | Grid build mode (`grid_build_mode`) | 16 | 6 | cursor_world_picking | - |
| 44 | Strategy base (`strategy_base`) | 13 | 9 | cursor_world_picking, creature_navigation, maps_radar_fog | pathfinding_and_group_steering.md |
| 45 | Snap-piece building in the smooth world (`snap_piece_building`) | 13 | 1 | - | - |
| 46 | Inspect, use-with and evidence (`adventure_interaction`) | 12 | 8 | dialogue_and_choices, inventory_money_shop | - |
| 47 | Fixed camera zones and camera banks (`fixed_and_bank_cameras`) | 12 | 5 | - | - |
| 48 | Fishing (`fishing_minigame`) | 11 | 2 | swimming_deep_water | - |
| 49 | Stalker threat (`stalker_threat_ai`) | 11 | 4 | creature_navigation | - |
| 50 | 2D grid puzzle board (`grid_board_puzzle`) | 11 | 9 | ui_hud_and_screen_mode | - |
| 51 | Ball-sport team AI (`ball_sport_team_ai`) | 11 | 7 | rigid_body_and_ball_physics, match_shell_teams_rounds | - |
| 52 | Grid tactics (`grid_tactics`) | 10 | 7 | turn_based_battle_loop, cursor_world_picking, creature_navigation | turn_based_battle_and_effect_interpreter.md |
| 53 | Card deck engine (`card_deck_engine`) | 10 | 8 | data_effect_interpreter, ui_hud_and_screen_mode | turn_based_battle_and_effect_interpreter.md |
| 54 | Aim and power shot (`aim_power_shot`) | 9 | 5 | rigid_body_and_ball_physics | - |
| 55 | Rhythm chart engine (`rhythm_chart_engine`) | 8 | 8 | ui_hud_and_screen_mode | - |
| 56 | Factory logistics (`factory_logistics`) | 8 | 3 | grid_build_mode | - |
| 57 | Board and trick sports (`board_trick_sports`) | 8 | 7 | - | - |
| 58 | Creature catching and party (`creature_collection_party`) | 6 | 3 | inventory_money_shop | - |
| 59 | Tower defence (`tower_defence`) | 3 | 3 | wave_spawner_director, cursor_world_picking | - |

## 2. A build order that completes whole games soonest

Each step builds the base (with anything it depends on) that completes the most games per base built. "Unlocked so far" is cumulative.

| Step | Base | Games this step completes | Unlocked so far |
|---|---|---|---|
| 1 | 2D grid puzzle board | Baba Is You, Bejeweled, Dr. Mario, Her Story, Tetris, Wordle | 6 |
| 2 | Local multiplayer and split screen | Mario Party, Puyo Puyo, Puzzle Bobble, You Don't Know Jack | 10 |
| 3 | Forced-scroll stage | Duck Hunt, Galaga, Space Invaders, Swing Copters | 14 |
| 4 | Rhythm chart engine | Beat Saber, Dance Dance Revolution, Just Dance, Space Channel 5 | 18 |
| 5 | Cursor camera and world picking | Bookworm, Cooking Mama, osu!, Scrabble | 22 |
| 6 | Rigid-body and ball physics | 3D Pinball for Windows: Space Cadet, Cut the Rope, Pinball Fantasies, WarioWare, Inc.: Mega Microgame$! | 26 |
| 7 | Top-down and isometric mode | Breakout, Frogger, Pac-Man, Pong | 30 |
| 8 | Health, damage and hostile creatures in the walking sim | - | 30 |
| 9 | Versus fighting core | Mortal Kombat, Punch-Out!!, Soulcalibur, Street Fighter II, The Simpsons Wrestling, The Thrill of the Fight, Virtua Fighter | 37 |
| 10 | Management economy | AdVenture Capitalist, Catan, Trivia Crack | 40 |
| 11 | Game clock, calendar and weather | Clicker Heroes, Cookie Clicker, Proteus, Tamagotchi | 44 |
| 12 | Aim and power shot | Golf With Your Friends, Mario Golf, Track & Field | 47 |
| 13 | 2D side-view mode | Chrome Dinosaur Runner, Flappy Bird, GunBound, Worms | 51 |
| 14 | Boss phases and patterns | DoDonPachi, Gradius, Ikaruga, Streets of Rage 2 | 55 |
| 15 | Checkpoints, continues and saves | Candy Crush Saga, Final Fight, Kirby's Pinball Land, R-Type | 59 |
| 16 | Dialogue boxes, choices and story flags | Doki Doki Literature Club!, Friday Night Funkin', Papers, Please, Steins;Gate, Touhou Koumakyou: the Embodiment of Scarlet Devil | 64 |
| 17 | Triggers, cutscenes and quick-time events | Detroit: Become Human, Dragon's Lair, Heavy Rain, Panzer Dragoon, PaRappa the Rapper | 69 |
| 18 | Hand-built levels with keys, switches and movers | Angry Birds, Antichamber, The Talos Principle, The Witness, What Remains of Edith Finch, World of Goo | 76 |
| 19 | Platformer movement set | Braid, Celeste, Crash Bandicoot, Donkey Kong, Kirby's Adventure, N++, Rayman, Rivals of Aether and 2 more | 86 |
| 20 | Inventory, money and shops outside the sandbox | Guitar Hero, Temple Run, The Legend of Zelda | 89 |
| 21 | Inspect, use-with and evidence | Colossal Cave Adventure, Day of the Tentacle, Gone Home, Myst, Phoenix Wright: Ace Attorney, Return of the Obra Dinn, The Hitchhiker's Guide to the Galaxy, The Secret of Monkey Island and 1 more | 98 |
| 22 | Team match shell | Brawlhalla, Buzz! The Music Quiz, Scorched Earth, Super Smash Bros. Melee, Town of Salem, WWF No Mercy | 104 |
| 23 | Creature path finding and movers | Bomberman, Dig Dug, Diner Dash, Lemmings, Overcooked | 109 |
| 24 | Quest and mission engine | Jetpack Joyride, Job Simulator, Subway Surfers, Touhou Bunkachou: Shoot the Bullet | 113 |
| 25 | Ball-sport team AI | Everybody's Golf, FIFA Street, John Madden Football, NBA Jam, NBA Street, Wii Sports | 119 |
| 26 | NPC needs, schedules and relationships | Dead or Alive Xtreme Beach Volleyball, Dogz, Nintendogs, The Legend of Zelda: Majora's Mask, Tomodachi Life | 124 |
| 27 | Third-person orbit camera and aim | Fall Guys, Harvest Moon, Spyro the Dragon, Super Mario Galaxy, Tekken 3 | 129 |
| 28 | Deep water and swimming | Banjo-Kazooie, Limbo, Roblox, Super Mario 64, Super Mario Bros., Super Mario Sunshine | 135 |
| 29 | Guns: hitscan and projectiles | Cuphead, Dead Space, Donkey Kong 64, Mega Man 2, Peter Jackson's King Kong, Pokémon Snap | 141 |
| 30 | Combat bot brain | Armored Core, Garry's Mod, Quake, Splatoon, Team Fortress 2, Unreal Tournament, Wolfenstein 3D | 148 |
| 31 | Wave spawner and director | Asteroids, Centipede, Commando, Dragon Quest Builders, Geometry Wars: Retro Evolved, Project Winter, Rez, Robotron: 2084 and 1 more | 157 |
| 32 | Map screen, minimap, radar and fog of war | Among Us, Doom, FIFA 23, Firewatch, Luigi's Mansion, Metroid Prime, Pro Evolution Soccer 6, Super Metroid | 165 |
| 33 | Flight mover | Ace Combat 04: Shattered Skies, Crimson Skies, Dragon Ball Z: Budokai Tenkaichi 3, Elite Dangerous, Freelancer, Helicopter Game, Kerbal Space Program, Microsoft Flight Simulator and 3 more | 176 |
| 34 | Vehicle mover | Astro Bot, L.A. Noire, LEGO Island, Paperboy, Rocket League, Sid Meier's Pirates!, Supersonic Acrobatic Rocket-Powered Battle-Cars, Twisted Metal and 1 more | 185 |
| 35 | Race manager and rival drivers | Crash Team Racing, Diddy Kong Racing, F-Zero, Gran Turismo, Mario Kart 64, OutRun, Ridge Racer, TrackMania Nations Forever and 2 more | 195 |
| 36 | Companion AI, downed state and revive | Blazing Angels: Squadrons of WWII, Cannon Fodder, Contra, Double Dragon, ICO, Journey, Left 4 Dead, MechWarrior 2: 31st Century Combat and 5 more | 208 |
| 37 | Third-person melee combat | Bayonetta, Castlevania 64, Conker's Bad Fur Day, Dead Rising 2: Case Zero, Dynasty Warriors 2, MediEvil, Ratchet & Clank, The Legend of Zelda: The Wind Waker and 4 more | 220 |
| 38 | Stats, levels, skill trees and cooldown abilities | Brotato, Castle Crashers, Fight Night Round 3, God of War, League of Legends, Ninja Gaiden, Ori and the Blind Forest, Overlord and 4 more | 232 |
| 39 | Status effects | Alien Swarm, Bloodborne, Castlevania: Symphony of the Night, Deep Rock Galactic, Don't Starve, Dota 2, Hollow Knight, Hyper Light Drifter and 10 more | 250 |
| 40 | Sprint, crouch, prone, mantle and stamina | Battlefield 1942, Counter-Strike, Dark Souls, Dauntless, Dear Esther, Minecraft, NBA 2K11, No Man's Sky and 5 more | 263 |
| 41 | Stealth detection | Assassin's Creed, Assassin's Creed IV: Black Flag, BioShock, Crysis, Deus Ex, Dishonored, Elden Ring, Far Cry 3 and 12 more | 283 |
| 42 | Cover system | Call of Duty 4: Modern Warfare, Fallout 3, Gears of War, Half-Life, Halo: Combat Evolved, Kill Switch, Mass Effect 2, Max Payne and 7 more | 298 |
| 43 | Roads, traffic and law | Burnout 3: Takedown, Carmageddon, Crazy Taxi, Cyberpunk 2077, Driver, Euro Truck Simulator 2, EVE Online, Forza Horizon 4 and 11 more | 317 |
| 44 | Random loot and rarity | Apex Legends, Borderlands, Call of Duty: Warzone, Destiny 2, Devil May Cry, Diablo II, Path of Exile, PUBG: Battlegrounds and 1 more | 326 |
| 45 | Grid build mode | Besiege, Cities: Skylines, Frostpunk, RollerCoaster Tycoon, SimCity, The Sims, Theme Park, Unpacking | 334 |
| 46 | Strategy base | Age of Empires II, Civilization, Command & Conquer, Rome: Total War, StarCraft, Stellaris, Theme Hospital, Warcraft III: Reign of Chaos | 342 |
| 47 | Fixed camera zones and camera banks | Alone in the Dark, Fez, Grim Fandango, I'm on Observation Duty, Metal Gear Solid, Night Trap, Resident Evil, Tunic | 350 |
| 48 | Stalker threat | Alien: Isolation, Amnesia: The Dark Descent, Fatal Frame, Five Nights at Freddy's, Layers of Fear, Outer Wilds, Outlast, P.T. and 2 more | 360 |
| 49 | Snap-piece building in the smooth world | Death Stranding, Fortnite, Green Hell, Raft, Rust, Stranded Deep, Subnautica, The Forest | 368 |
| 50 | Fishing | A Short Hike, Animal Crossing, DayZ, Dredge, Fishing Planet, Sega Bass Fishing, Stardew Valley, Terraria and 2 more | 378 |
| 51 | Board and trick sports | 1080° Snowboarding, OlliOlli, Roadster City, Skate 3, Ski or Die, SSX, Steep, Tony Hawk's Pro Skater | 386 |
| 52 | Factory logistics | Anno 1800, Dwarf Fortress, Factorio, Farming Simulator 22, RimWorld, Satisfactory, Shapez, Vintage Story | 394 |
| 53 | Generated floors and run structure | 20 Minutes Till Dawn, Dead Cells, Diablo, Enter the Gungeon, Rogue, Spelunky, Torchlight | 401 |
| 54 | Effect interpreter from data | Back 4 Blood, Dungeon Master, Hades, NieR: Automata, Risk of Rain, The Binding of Isaac, Vampire Survivors | 408 |
| 55 | Turn-based battle loop | Chrono Trigger, Dragon Quest, Dungeon Crawl Stone Soup, EarthBound, Final Fantasy VII, Lost Odyssey, NetHack, Paper Mario and 2 more | 418 |
| 56 | Grid tactics | Advance Wars, Baldur's Gate 3, Battle Chess, Final Fantasy Tactics Advance, Fire Emblem: Three Houses, Heroes of Might and Magic III, Into the Breach, Ultima IV: Quest of the Avatar and 2 more | 428 |
| 57 | Card deck engine | Balatro, Clubhouse Games: 51 Worldwide Classics, Gwent: The Witcher Card Game, Hearthstone, Inscryption, Magic: The Gathering Arena, Monster Train, Slay the Spire and 2 more | 438 |
| 58 | Creature catching and party | ARK: Survival Evolved, Digimon World, Palworld, Persona 5, Pokémon Red and Blue, Temtem | 444 |
| 59 | Tower defence | Bloons TD 6, Kingdom Rush, Plants vs. Zombies | 447 |

## 3. Games needing no base beyond screen work

Her Story

## 4. How many bases a game needs

| Bases needed | Games |
|---|---|
| 0 | 1 |
| 1 | 28 |
| 2 | 42 |
| 3 | 54 |
| 4 | 54 |
| 5 | 45 |
| 6 | 44 |
| 7 | 51 |
| 8 | 45 |
| 9 | 31 |
| 10 | 26 |
| 11 | 11 |
| 12 | 8 |
| 13 | 6 |
| 15 | 1 |
