# Mechanics to code

What is left to build is `MECHANICS_LEFT.md` (the one current list, made by `tools/mechanics_left.py`). This file is the coding order the agents worked from on 29 Nov 2026 and is not kept current: most rows below are built now (14 Dec 2026: 702 of the 711 ids in `library/mechanics.json` are done). WHAT_WE_HAVE.md still cites its row numbers.

Sorted from the 235 NEW groups in `mechanics_all.json` (234 mechanics plus the content group), judged against `engine/judging/API_SHEET.md`, `WHAT_WE_HAVE.md`, `library/mechanics.json` and the `includes` of the bases of that day. Verdicts per group: `mechanics_new_sorted.json`.

| Verdict | Groups |
|---|---|
| built | 67 |
| in_a_base | 82 |
| missing | 61 |
| too_vague | 14 |
| content | 11 |

Distinct things to code: 59 missing, 30 from the too_vague groups. Games = sum of the group sizes that name it (a game can sit in two groups, so it is an upper bound).

## Missing

| # | Games | Mechanic | What to code | Extends | Groups |
|---|---|---|---|---|---|
| 1 | 54 | character-select | pick the playable character or hero before a match or run (a menu over the kit characters) | ui_kit.h (menu) with charbuild.h load | hero-select 54 |
| 2 | 47 | carry-weight | items have weight, a carry limit slows or blocks pickup (pack.h only counts slots) | pack.h room/lacks plus stance.h speed | carry-weight 47 |
| 3 | 34 | replay-ghost | record the player run (inputs or poses) and play it back as a replay or a ghost to race | game.h process (input log) with actor.h | replay 34 |
| 4 | 27 | character-customiser | player picks colours and parts of their own character or vehicle in a menu (tints exist in actor.h) | actor.h tints with ui_kit.h menu | colour-customise 27 |
| 5 | 24 | board-movement-dice | a board path with dice or card moves, space effects and turn order (catalogue board-movement and dice, no base) | abilities.h rand01 with ui_kit.h and cursor.h picking | board-game 24 |
| 6 | 24 | damage-types-resist | damage kinds with a resist and weakness table per creature and item (WHAT_WE_HAVE: no resist percentages) | effects.h with combat.h hurt | damage-tracking 17, elements 7 |
| 7 | 19 | breeding-family | two creatures breed, a baby appears and grows up (taming says: no breeding) | sandbox.h taming feed, npc_life_sim | breeding 14, children 5 |
| 8 | 18 | ping-markers | team pings and markers placed on the map and in the world | map.h blips and waypoint | chat-comms 18 |
| 9 | 17 | subtitles-language | a subtitle box and a language switch for the text (WHAT_WE_HAVE: no subtitles box) | hud.h with triggers.h | text-ui 17 |
| 10 | 16 | transform-evolve | a creature or player changes form at a level or item and gets new stats and model | abilities.h verb with creature records in boss.h and game.h | evolution 16 |
| 11 | 13 | slot-machine-gacha | a reel spin or capsule pull that rolls a weighted prize and shows the result | loot.h roll with ui_kit.h | slots-gacha 13 |
| 12 | 12 | vehicle-damage | a vehicle takes damage and slows or breaks on a crash (catalogue vehicle-damage, no base) | vehicle.h | crash 12 |
| 13 | 12 | wearable-cosmetics | clothes and hats worn as equipment that swap actor parts | charbuild.h equip with actor.h head_extras | wardrobe 12 |
| 14 | 12 | tournament-bracket | a league or knockout bracket of matches with points and a final | match.h | tournament 12 |
| 15 | 12 | screen-filters | a full-screen filter on a state (distortion, tint, blur, noise) | ps1.h | visual-effects 12 |
| 16 | 11 | cheat-codes | typed or key-sequence codes that switch on a rule change | game.h key_actions | cheats 11 |
| 17 | 11 | grow-shrink | grow or shrink the body, hitbox and speed as a timed effect or item | effects.h | sizes 11 |
| 18 | 11 | surface-grip | ground surface kinds change vehicle grip and speed (grass, mud, road) | vehicle.h | off-road 11 |
| 19 | 10 | cleaning | dirt that a tool wipes away, repair of broken things for a reward (catalogue cleaning, no base) | pieces.h | cleanup 10 |
| 20 | 10 | darkness-hazard | dark places hurt, scare or hide enemies unless lit; light from torch or lamp is limited (catalogue limited-light) | effects.h with clock.h daylight | darkness 10 |
| 21 | 10 | scanner-pulse | a pulse that marks hidden or far things for a time | map.h blips | scanner 10 |
| 22 | 9 | escort-rescue | free a captive who then follows to a safe zone and can die | triggers.h with pieces.h | hostages 9 |
| 23 | 9 | reroll-offers | spend a token to redraw the offered upgrades, shop or cards | run.h rewarder with loot.h | reroll 9 |
| 24 | 9 | vehicle-tuning | garage: swap or upgrade engine and parts that change a vehicle stats (catalogue vehicle-building) | vehicle.h | engines 9 |
| 25 | 8 | accessibility-toggles | a settings page of accessibility switches and an easy/normal input setup (catalogue settings-menu, no base) | game.h apply_options with ui_kit.h menu | controller-support 8 |
| 26 | 7 | elite-variants | a data modifier that makes a creature an elite with extra health, speed or an aura | combat.h Foe with boss.h | enemy-variants 7 |
| 27 | 7 | cargo-delivery | pick up cargo or a passenger and deliver it for pay (catalogue delivery) | quest.h objectives with vehicle.h | cargo-hauling 7 |
| 28 | 7 | blood-gore-effects | blood splash, decals or gibs on a hit or death (WHAT_WE_HAVE: no particle system, no decals) | combat.h render | blood-gore 7 |
| 29 | 6 | taunt-aggro | force nearby enemies to target the taunter; aggro radius and threat table | combat.h Foe target choice | taunt 6 |
| 30 | 6 | tag-mode | one chaser; touching passes the chaser role on, with a timer | match.h | tag-chase 6 |
| 31 | 5 | spectator-camera | after death, watch other seats or bots with a free camera (WHAT_WE_HAVE: no spectator camera) | seats.h camera with match.h | spectate 5 |
| 32 | 5 | enchanting-brewing | a station that combines items into potions or adds an effect to an item (WHAT_WE_HAVE: no enchanting) | sandbox.h Crafting with effects.h | alchemy 5 |
| 33 | 5 | voting-round | a vote that removes or picks a player or NPC (catalogue social-deduction) | match.h with ui_kit.h menu | voting 5 |
| 34 | 5 | summons | the player calls helpers (spirit, ash, familiar) for a time (boss.h only summons adds for bosses) | abilities.h verb with squad followers | spirits 5 |
| 35 | 5 | virtual-pet-care | feed, clean, play with a pet; neglect has results (catalogue virtual-pet) | sandbox.h _pet with npc_life_sim needs | care 5 |
| 36 | 5 | overheat-lockout | a heat meter rises while firing or boosting; at full the weapon locks until it cools | guns.h with stance.h | burnout 5 |
| 37 | 5 | quiz-questions | a question, answer choices or typed answer, right or wrong result (catalogue trivia) | talk.h with ui_kit.h text_box | questions-quiz 5 |
| 38 | 4 | light-beams-mirrors | beams and turnable mirrors (catalogue light-beams) | pieces.h | mirrors-reflection 4 |
| 39 | 4 | power-up-suits | a pickup that changes the body for a time or until hit (catalogue power-ups) | effects.h with pieces.h pickups | suits 4 |
| 40 | 4 | sit-on-seat | sit on a chair, bench or bed object, camera and controls change; stand up again | pieces.h with orbit.h | stand-sit 4 |
| 41 | 4 | bribery | pay a guard, police or NPC to look away or help | road_network_traffic crime with pack.h wallet | bribery 4 |
| 42 | 4 | playable-instrument | play notes or short songs on an instrument and a song effect (puzzle or buff) | triggers.h QTE inputs with sfx.h | flute-songs 4 |
| 43 | 3 | dual-wield | hold a weapon in each hand, fire or swing both | guns.h with melee.h | dual-wield 3 |
| 44 | 3 | maze-generator | a maze layout made from a seed for a floor or level | run.h floor fill | mazes 3 |
| 45 | 3 | code-locks | a lock opened by entering a code or password found elsewhere | pieces.h | passwords 3 |
| 46 | 3 | shrinking-zone | last one standing in a shrinking safe ring with a drop-in start (catalogue shrinking-zone, drop-in) | match.h objectives | battlegrounds 3 |
| 47 | 3 | arrest-jail | get arrested, serve time or pay bail to get out (road_network_traffic only has pursuit) | road_network_traffic with progress.h | bail-out 3 |
| 48 | 3 | high-score-stats | a score and statistics table across runs (catalogue leaderboards) | progress.h with ui_kit.h | hall-fame 3 |
| 49 | 3 | cage-trap | a trap or cage that holds a creature or the player until freed | pieces.h | cage-trap 3 |
| 50 | 3 | trade-routes | goods carried between towns or ports for profit by route | economy.h with quest.h or vehicle.h | imports 3 |
| 51 | 3 | body-temperature | cold and heat build up from weather and gear and hurt or slow (catalogue temperature) | effects.h with clock.h weather cold | frostbite 3 |
| 52 | 3 | jamming | a device that disables sensors, radios or enemy detection nearby | map.h blips with stealth_detection | jammer 3 |
| 53 | 3 | reputation-karma | a score changed by choices that gates what NPCs and endings allow (catalogue factions) | talk.h flags with charbuild.h | karma 3 |
| 54 | 3 | starting-loadout | a record gives the player a set bag, gear and money at the start of a run or game | pack.h load with run.h | starting-kit 3 |
| 55 | 3 | surface-gels | paintable surface kinds (bounce, speed, stick) from thrown liquids | physics.h with pieces.h | gel-physics 3 |
| 56 | 2 | boomerang | a thrown projectile that returns to the thrower | guns.h _fly | boomerang 2 |
| 57 | 2 | faction-infighting | enemies of different factions attack each other (catalogue factions) | combat.h Foe target choice | infighting 2 |
| 58 | 2 | killstreaks | a reward at a count of kills without dying | match.h | killstreaks 2 |
| 59 | 1 | emotes-gestures | a gesture animation (bow, wave, dance) triggered by key or script | actor.h play | nods-bows 1 |

## Split up from too_vague groups

| # | Games | Mechanic | What to code | Extends | Group |
|---|---|---|---|---|---|
| 1 | 23 | tutorial-prompts | timed on-screen hints that teach a control and tick off when done | ui_kit.h pop plus triggers.h | training 23 |
| 2 | 23 | practice-bots | a practice mode with passive bots and no scoring | match.h | training 23 |
| 3 | 22 | bonus-stage | a side room or short stage entered from a level for extra pickups on a timer | triggers.h with pieces.h | bonus-rewards 22 |
| 4 | 22 | level-bonus-tally | end-of-level bonus count (time, kills, secrets) added to the score | ui_kit.h level clear screen | bonus-rewards 22 |
| 5 | 20 | code-locks | a lock opened by entering a code or password found elsewhere | pieces.h | puzzle 20 |
| 6 | 20 | light-beams-mirrors | beams that bounce off turnable mirrors to hit a target | pieces.h | puzzle 20 |
| 7 | 20 | pressure-plates | plates held down by weight or a box that open doors | pieces.h | puzzle 20 |
| 8 | 19 | reputation-karma | a score changed by choices that gates what NPCs and endings allow | talk.h flags plus charbuild.h | influence 19 |
| 9 | 19 | directional-influence | steering the knockback direction while in hit stun | melee.h | influence 19 |
| 10 | 18 | hacking-minigame | a short on-screen puzzle that opens a terminal | ui_kit.h screen mode | minigames 18 |
| 11 | 18 | lockpicking-minigame | a timing or tension minigame that opens a lock | pieces.h with ui_kit.h | minigames 18 |
| 12 | 18 | nested-minigame | a self-contained sub-game opened from inside a level and returning a result | triggers.h | minigames 18 |
| 13 | 17 | tilt-board | tilt the whole board or table to roll a ball through a maze | physics.h | tilt 17 |
| 14 | 17 | hover-craft | a ride kind that floats a fixed height over ground and water | vehicle.h kinds | tilt 17 |
| 15 | 16 | pinball-flippers | paddles and bumpers that kick a ball when a key is pressed or it touches | physics.h joints | slingshot 16 |
| 16 | 16 | slingshot-launch | pull back and release to fire an object (aim_power_shot covers it; listed so it is checked) | physics.h | slingshot 16 |
| 17 | 12 | fast-travel | jump to a discovered map point from the map screen (WHAT_WE_HAVE: no fast travel) | map.h | warp-travel 12 |
| 18 | 12 | screen-warp-effect | a wobble or stretch filter for warp or drugs | ps1.h | warp-travel 12 |
| 19 | 10 | vehicle-ram | a vehicle damages what it hits by speed | vehicle.h | ramming 10 |
| 20 | 10 | charge-tackle | a running melee attack that knocks over | melee.h | ramming 10 |
| 21 | 8 | time-loop | the day or minutes reset and keep knowledge or items (catalogue time-loop) | clock.h with progress.h | loop-structure 8 |
| 22 | 8 | wrap-around-world | leaving one edge enters the opposite edge | worldgen.h | loop-structure 8 |
| 23 | 6 | docking | line up and attach to a station or ship to refuel or enter | flight.h | hyperspace-warp 6 |
| 24 | 6 | hyperspace-jump | a charged jump to another system or map | flight.h with map.h | hyperspace-warp 6 |
| 25 | 4 | torch-battery | a lamp or device drains a battery that must be swapped or charged (catalogue limited-light) | effects.h | batteries 4 |
| 26 | 4 | hold-to-charge | hold a button to charge a stronger attack | melee.h | batteries 4 |
| 27 | 4 | slipstream | a car close behind another gets speed | vehicle.h | drafting 4 |
| 28 | 4 | card-draft | pick one of several shown cards to add (run-upgrades covers pick one of three in run.h) | card_deck_engine | drafting 4 |
| 29 | 2 | extra-action | a second action in one turn | grid_tactics enemy planner and ui | double-actions 2 |
| 30 | 2 | double-damage-powerup | a timed damage multiplier pickup | effects.h | double-actions 2 |
