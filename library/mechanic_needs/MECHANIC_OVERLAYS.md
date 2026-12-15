# Mechanic overlay inventory

Generated from all 565 mechanics in `library/mechanics.json`.

- Explicit patch or runtime adapter — 71
- Named preset — 312
- Neutral preset — 182

Read each row as a record-configuration audit. A preset describes fields the catalogue can supply.
Runtime support still depends on which systems the scenario implements. A shared root is a field
written by multiple mechanics. Inspect the nested fields before migrating a mechanic out of a base
record. A missing preset can indicate an inherent rule, a custom-configured mechanic, or a runtime
hook that needs to be exposed.

| Mechanic | Activation | Presets | Record keys | Shared roots | Declared needs | Clash group |
|---|---|---|---|---|---|---|
| first-person | Explicit patch or runtime adapter | — | — | — | mouse-look | camera |
| third-person | Named preset | Walking sim | cam, fp | fp | — | camera |
| over-the-shoulder | Named preset | Walking sim, Block sandbox | orbit | orbit | aiming | camera |
| top-down | Named preset | Walking sim | fp, top_down | fp, top_down | — | camera |
| side-scroller | Named preset | Walking sim | side | side | — | camera |
| isometric | Named preset | Walking sim | fp, top_down | fp, top_down | — | camera |
| fixed-camera | Named preset | Walking sim | cams, fp | cams, fp | — | camera |
| chase-camera | Named preset | Walking sim | vehicles | vehicles | driving | camera |
| cockpit-view | Named preset | Walking sim | cockpit, vehicles | vehicles | driving | camera |
| free-pan | Named preset | Walking sim | cursor | cursor | no-avatar | camera |
| mouse-look | Explicit patch or runtime adapter | — | — | — | first-person | — |
| hud-speedometer | Neutral preset | any | speedometer | — | — | — |
| camera-view-toggle | Neutral preset | any | camera_views | — | — | — |
| camera-orbit | Named preset | Walking sim, Block sandbox | orbit | orbit | third-person | — |
| camera-zoom | Named preset | Walking sim | camera_zoom | — | — | — |
| split-screen | Named preset | Walking sim | seats | seats | — | — |
| local-multiplayer | Named preset | Walking sim | seats | seats | — | — |
| shared-camera | Named preset | Walking sim | seats | seats | — | — |
| hot-seat | Named preset | Walking sim | seats | seats | — | — |
| camera-shake | Named preset | Walking sim | camera_shake | — | hit-feedback | — |
| photo-mode | Named preset | Walking sim | photo_mode | — | camera-orbit | — |
| walking | Explicit patch or runtime adapter | — | — | — | — | movement |
| vehicle-only | Named preset | Walking sim | vehicle_only, vehicles | vehicle_only, vehicles | driving | movement |
| flight-only | Named preset | Walking sim | rings, vehicle_only, vehicles | rings, vehicle_only, vehicles | planes | movement |
| underwater | Named preset | Walking sim, Block sandbox | swim | swim | swimming | movement |
| on-rails | Named preset | Walking sim | fp, scroll | fp, scroll | — | movement |
| grid-step | Named preset | Walking sim | fp, top_down | fp, top_down | — | movement |
| auto-run | Named preset | Walking sim | fp, scroll | fp, scroll | — | movement |
| click-to-move | Named preset | Walking sim | cursor | cursor | — | movement |
| ball-rolling | Named preset | Walking sim | ball_rolling | — | — | movement |
| no-avatar | Named preset | Walking sim | ui | ui | — | movement |
| ground-running | Neutral preset | any | ground_run | — | walking | — |
| sprint | Named preset | Walking sim, Block sandbox | stances | stances | walking, stamina | — |
| no-fall-damage | Neutral preset | any | fall_damage | fall_damage | — | — |
| fall-damage | Neutral preset | any | fall_damage | fall_damage | — | — |
| air-control | Neutral preset | any | air_control | — | jumping | — |
| jump-buffer | Neutral preset | any | jump_buffer, platformer | platformer | jumping | — |
| wall-slide | Neutral preset | any | platformer, wall_slide | platformer | jumping | — |
| jumping | Neutral preset | any | ground_jump | — | walking | — |
| double-jump | Neutral preset | any, Walking sim | air_jump, platformer | platformer | jumping | — |
| variable-jump | Named preset | Walking sim | platformer | platformer | jumping | — |
| coyote-time | Named preset | Walking sim | platformer | platformer | jumping | — |
| wall-jump | Named preset | Walking sim | platformer | platformer | jumping | — |
| prone | Neutral preset | any | prone, stances | stances | walking | — |
| lean-peek | Named preset | Walking sim | fp, lean_peek, stances | fp, stances | walking | — |
| crouch | Named preset | Walking sim, Block sandbox | platformer, stances | platformer, stances | walking | — |
| slide | Named preset | Walking sim, Block sandbox | platformer, stances | platformer, stances | sprint | — |
| ladder-climb | Neutral preset | any | ladder_climb | — | walking | — |
| climbing | Named preset | Walking sim | items, stances | items, stances | walking | — |
| ledge-grab | Named preset | Walking sim, Block sandbox | platformer, stances | platformer, stances | climbing | — |
| swimming | Named preset | Walking sim, Block sandbox | swim | swim | walking, texture:water_ripple | — |
| diving | Named preset | Walking sim, Block sandbox | swim | swim | swimming | — |
| dash | Named preset | Walking sim | platformer | platformer | walking | — |
| wall-run | Named preset | Walking sim | platformer, wall_run | platformer | sprint | — |
| grappling-hook | Named preset | Walking sim | grapple | — | aiming, asset:grappling-hook | — |
| gliding | Named preset | Walking sim | rings, vehicles | rings, vehicles | jumping | — |
| jetpack | Named preset | Walking sim | rings, vehicles | rings, vehicles | asset:jetpack | — |
| flying | Named preset | Walking sim | rings, vehicle_only, vehicles | rings, vehicle_only, vehicles | walking | — |
| ground-pound | Named preset | Walking sim | platformer | platformer | jumping | — |
| skateboarding | Named preset | Walking sim | board, vehicles | board, vehicles | asset:skateboard | — |
| skiing | Named preset | Walking sim | board, vehicles | board, vehicles | texture:snow, asset:skis | — |
| parkour | Named preset | Walking sim | parkour | — | climbing | — |
| zip-lines | Named preset | Walking sim | zip_lines | — | asset:zip-line | — |
| swinging | Named preset | Walking sim | swing | — | grappling-hook | — |
| teleport | Named preset | Walking sim | hyperspace | hyperspace | — | — |
| zero-gravity | Named preset | Walking sim | zero_gravity | — | — | gravity |
| low-gravity | Named preset | Walking sim | low_gravity | — | jumping | gravity |
| fall-respawn | Explicit patch or runtime adapter | — | — | — | walking | — |
| stamina | Named preset | Walking sim, Block sandbox | stances | stances | — | — |
| mounts | Named preset | Walking sim | vehicles | vehicles | walking, creature:horse | — |
| melee-attack | Explicit patch or runtime adapter | — | — | — | hit-points, asset:melee-weapon | — |
| combos | Named preset | Walking sim | combat, melee | combat, melee | melee-attack | — |
| shooting | Named preset | Walking sim, Block sandbox | guns | guns | aiming, ammo, hit-points, asset:gun | — |
| aiming | Named preset | Walking sim, Block sandbox | guns | guns | — | — |
| aim-down-sights | Named preset | Walking sim | ads | — | shooting | — |
| lock-on | Named preset | Walking sim, Block sandbox | orbit | orbit | enemy-ai | — |
| auto-aim | Named preset | Walking sim, Block sandbox | combat, guns | combat, guns | shooting | — |
| projectiles | Named preset | Walking sim, Block sandbox | combat, guns | combat, guns | shooting | — |
| throwing | Neutral preset | any, Walking sim, Block sandbox | guns, physics | guns, physics | asset:grenade | — |
| explosives | Named preset | Walking sim, Block sandbox | guns | guns | asset:bomb | — |
| ammo-unlimited | Neutral preset | any | ammo_unlimited | — | shooting | — |
| contact-damage | Neutral preset | any | combat, contact_damage | combat | — | — |
| reload-timing | Neutral preset | any | reload_timing | — | ammo-clip-reload | — |
| ammo-clip-reload | Neutral preset | any | ammo_clip_reload | — | shooting | — |
| ammo | Named preset | Walking sim, Block sandbox | guns | guns | asset:ammo-box | — |
| weapon-switching | Named preset | Walking sim, Block sandbox | guns | guns | shooting | — |
| cover | Named preset | Walking sim | bots, combat, cover, fp, guns, orbit | bots, combat, fp, guns, orbit | third-person | — |
| blocking | Named preset | Walking sim | combat, melee | combat, melee | melee-attack | — |
| parry | Named preset | Walking sim | combat, melee | combat, melee | blocking | — |
| dodge-roll | Named preset | Walking sim | combat, melee | combat, melee | walking | — |
| stealth | Named preset | Walking sim, Block sandbox | combat, stealth | combat, stealth | crouch, vision-cones | — |
| stealth-takedown | Named preset | Walking sim, Block sandbox | combat, stealth | combat, stealth | stealth | — |
| vision-cones | Named preset | Walking sim, Block sandbox | combat, stealth | combat, stealth | enemy-ai, creature:guard | — |
| noise-detection | Named preset | Walking sim, Block sandbox | combat, stealth | combat, stealth | enemy-ai | — |
| disguises | Named preset | Walking sim, Block sandbox | combat, stealth | combat, stealth | stealth | — |
| hit-points | Explicit patch or runtime adapter | — | — | — | — | health |
| one-hit-death | Named preset | Walking sim | combat, one_hit | combat | — | health |
| percent-damage | Named preset | Walking sim | combat, percent_damage | combat | knockback | health |
| health-regen | Explicit patch or runtime adapter | — | — | — | hit-points | — |
| healing-items | Named preset | Walking sim | combat, healing_items | combat | hit-points, asset:medkit | — |
| armour | Explicit patch or runtime adapter | — | — | — | hit-points | — |
| energy-shield | Named preset | Walking sim | energy_shield | — | hit-points | — |
| damage-types | Named preset | Block sandbox, Walking sim | combat, effects | combat, effects | hit-points | — |
| status-effects | Named preset | Block sandbox, Walking sim | combat, effects | combat, effects | damage-types | — |
| critical-hits | Named preset | Walking sim | combat, critical_hits | combat | hit-points | — |
| knockback | Explicit patch or runtime adapter | — | — | — | — | — |
| hit-feedback | Named preset | Walking sim | combat, hit_feedback | combat | — | — |
| enemy-flier-swoop | Neutral preset | any | combat, enemy_fliers | combat | — | — |
| enemy-walker-patrol | Neutral preset | any | combat, enemy_patrols | combat | — | — |
| enemy-turret | Neutral preset | any | combat, enemy_turrets | combat | — | — |
| enemy-ranged-keep-distance | Neutral preset | any | combat, ranged_enemies | combat, ranged_enemies | enemy-ai | — |
| enemy-death-effect | Neutral preset | any | enemy_death_effects | — | — | — |
| enemy-split-on-death | Neutral preset | any, Walking sim | combat, enemy_splits | combat | — | — |
| enemy-ranged-shooter | Neutral preset | any | combat, ranged_enemies | combat, ranged_enemies | enemy-ai | — |
| enemy-ai | Explicit patch or runtime adapter | — | — | — | creature-animation, creature:enemy | — |
| patrol-ai | Named preset | Walking sim, Block sandbox | combat, stealth | combat, stealth | enemy-ai | — |
| creature-pathfinding | Named preset | Block sandbox | nav | — | enemy-ai | — |
| enemy-waves | Neutral preset | any, Walking sim | combat, waves | combat, waves | enemy-ai | — |
| boss-arena-lock | Neutral preset | any | boss_arena_lock | — | bosses | — |
| boss-health-bar | Neutral preset | any | boss_health_bar | — | bosses | — |
| bosses | Explicit patch or runtime adapter | — | — | — | enemy-ai, creature:boss | — |
| boss-phases | Named preset | Walking sim | bosses, combat | combat | bosses | — |
| special-abilities | Neutral preset | any | character | character | — | — |
| magic-spells | Named preset | Walking sim | combat, magic | combat | special-abilities | — |
| summons | Named preset | Walking sim | combat, squad, summons | combat, squad | special-abilities | — |
| bullet-time | Named preset | Walking sim | bullet_time, combat | combat | shooting | — |
| artillery-aim | Named preset | Walking sim | physics, shot | physics, shot | aiming | — |
| bullet-patterns | Named preset | Walking sim | combat, scroll, waves | combat, scroll, waves | projectiles | — |
| twin-stick-aim | Named preset | Walking sim | fp, top_down | fp, top_down | aiming | — |
| auto-fire | Named preset | Walking sim | auto_fire, combat | combat | shooting | — |
| enter-vehicle | Named preset | Walking sim | vehicles | vehicles | asset:car | — |
| car-stealing | Named preset | Walking sim | roads | roads | enter-vehicle, driving, asset:car, creature:pedestrian | — |
| driving | Named preset | Walking sim | vehicles | vehicles | asset:car | — |
| boats | Named preset | Walking sim | swim, vehicles | swim, vehicles | driving, swimming, asset:boat | — |
| planes | Named preset | Walking sim | rings, vehicles | rings, vehicles | asset:plane | — |
| helicopters | Named preset | Walking sim | rings, vehicles | rings, vehicles | asset:helicopter | — |
| motorbikes | Named preset | Walking sim | vehicles | vehicles | driving, asset:motorbike | — |
| spaceflight | Named preset | Walking sim | rings, vehicles | rings, vehicles | planes, asset:spaceship | — |
| mechs | Named preset | Walking sim | combat, vehicle_ram, vehicles | combat, vehicle_ram, vehicles | enter-vehicle, asset:mech | — |
| racing-laps | Named preset | Walking sim | race | race | driving, asset:checkpoint-flag | — |
| drifting | Named preset | Walking sim | vehicles | vehicles | driving | — |
| boost | Named preset | Walking sim | vehicles | vehicles | driving | — |
| vehicle-damage | Neutral preset | any | vehicle_damage | — | driving | — |
| vehicle-combat | Named preset | Walking sim | vehicle_combat | — | driving, shooting | — |
| kart-items | Named preset | Walking sim | kart_items, race | race | racing-laps, asset:item-crate | — |
| traffic | Named preset | Walking sim | roads | roads | asset:car | — |
| road-network | Named preset | Walking sim | roads | roads | driving | — |
| race-ai | Named preset | Walking sim | race | race | racing-laps | — |
| time-trial | Named preset | Walking sim | race | race | racing-laps | — |
| arcade-handling | Named preset | Walking sim | vehicles | vehicles | driving | handling |
| vehicle-building | Named preset | Walking sim | vehicle_building | — | block-placing | — |
| sim-handling | Named preset | Walking sim | sim_handling, vehicles | vehicles | driving | handling |
| endless-world | Explicit patch or runtime adapter | — | — | — | — | world-shape |
| open-world | Named preset | Walking sim | open_world | — | — | world-shape |
| level-based | Explicit patch or runtime adapter | — | — | — | — | world-shape |
| voxel-world | Explicit patch or runtime adapter | — | — | — | — | world-shape |
| arena | Named preset | Walking sim | items | items | — | world-shape |
| single-screen | Named preset | Walking sim | single_screen | — | — | world-shape |
| hub-world | Named preset | Walking sim | triggers | triggers | — | world-shape |
| room-graph | Named preset | Walking sim | run | run | — | world-shape |
| overworld-map | Named preset | Walking sim | overworld_map | — | — | world-shape |
| interconnected-map | Named preset | Walking sim | interconnected_map | — | — | world-shape |
| race-track | Named preset | Walking sim | race, race_track | race | texture:asphalt | world-shape |
| board-world | Neutral preset | any | achievements, dice_board, ui | achievements, dice_board, ui | — | world-shape |
| biomes | Explicit patch or runtime adapter | — | — | — | endless-world | — |
| day-night | Named preset | Walking sim | clock | clock | — | — |
| weather | Named preset | Walking sim, Block sandbox | clock | clock | — | — |
| calendar-events | Named preset | Walking sim, Block sandbox | clock | clock | day-night | — |
| time-speed | Named preset | Walking sim, Block sandbox | clock | clock | day-night | — |
| time-away | Named preset | Walking sim, Block sandbox | clock | clock | day-night, save-load | — |
| seasons | Named preset | Walking sim, Block sandbox | clock | clock | day-night | — |
| missions | Named preset | Walking sim | quests | quests | objective-marker | — |
| quest-log | Neutral preset | any | quest_log | — | quests | — |
| quests | Named preset | Walking sim | quests | quests | missions, dialogue | — |
| map-screen | Named preset | Walking sim, Block sandbox | map | map | — | — |
| fast-travel | Named preset | Walking sim | fast_travel | — | map-screen | — |
| wanted-level | Named preset | Walking sim | roads | roads | enemy-ai, creature:police-officer, asset:car_police | — |
| npc-crowds | Named preset | Walking sim | roads | roads | creature:pedestrian | — |
| shops | Named preset | Walking sim | pack | pack | economy, creature:shopkeeper | — |
| housing | Named preset | Walking sim | housing, items, pack, saves | items, pack, saves | interiors | — |
| interiors | Named preset | Walking sim | interiors | — | — | — |
| destructible-props | Neutral preset | any | physics | physics | — | — |
| things-worth-a-look | Explicit patch or runtime adapter | — | — | — | endless-world | — |
| interact-use | Explicit patch or runtime adapter | — | — | — | — | — |
| pickups | Explicit patch or runtime adapter | — | — | — | — | — |
| collectibles | Named preset | Walking sim | collectibles, combat | combat | pickups | — |
| loot-containers | Explicit patch or runtime adapter | — | — | — | interact-use, loot-drops | — |
| goal-gates | Explicit patch or runtime adapter | — | — | — | endless-world | — |
| reach-goal | Explicit patch or runtime adapter | — | — | — | — | — |
| factions | Named preset | Walking sim | factions | — | — | — |
| random-events | Named preset | Walking sim | combat, random_events | combat | — | — |
| timer-hud | Neutral preset | any | timer_hud | — | — | — |
| time-limit | Named preset | Walking sim | ui | ui | — | — |
| score | Named preset | Walking sim | combat, score_counter | combat, score_counter | — | — |
| ambient-wildlife | Explicit patch or runtime adapter | — | — | — | creature-animation | — |
| treasure-maps | Named preset | Walking sim | pack, treasure_maps | pack | map-screen | — |
| delivery | Neutral preset | any | extras_b | extras_b | driving | — |
| lives | Named preset | Walking sim | combat, lives | combat | — | death |
| permadeath | Named preset | Walking sim | run | run | — | death |
| instant-retry | Named preset | Walking sim | combat, instant_retry | combat | — | death |
| checkpoints | Explicit patch or runtime adapter | — | — | — | — | — |
| level-flags | Explicit patch or runtime adapter | — | — | — | checkpoints | — |
| save-slots | Explicit patch or runtime adapter | — | — | — | checkpoints | — |
| results-screen | Neutral preset | any | results_screen | — | — | — |
| no-fail-state | Neutral preset | any | failure_policy | — | — | — |
| game-over | Named preset | Walking sim | ui | ui | — | — |
| level-clear | Explicit patch or runtime adapter | — | — | — | reach-goal | — |
| xp-levels | Explicit patch or runtime adapter | — | — | — | — | — |
| skill-tree | Neutral preset | any | character | character | xp-levels | — |
| stats | Neutral preset | any | character | character | — | — |
| loot-drops | Explicit patch or runtime adapter | — | — | — | — | — |
| loot-rarity | Named preset | Walking sim | character, combat, loot, pack | character, combat, pack | loot-drops | — |
| inventory | Explicit patch or runtime adapter | — | — | — | — | — |
| hotbar | Explicit patch or runtime adapter | — | — | — | inventory | — |
| equipment | Neutral preset | any, Walking sim | character, pack | character, pack | inventory | — |
| crafting | Explicit patch or runtime adapter | — | — | — | inventory | — |
| crafting-stations | Explicit patch or runtime adapter | — | — | — | crafting | — |
| tool-tiers | Explicit patch or runtime adapter | — | — | — | mining | — |
| smelting | Explicit patch or runtime adapter | — | — | — | crafting-stations | — |
| mining | Explicit patch or runtime adapter | — | — | — | voxel-world | — |
| block-placing | Explicit patch or runtime adapter | — | — | — | voxel-world | — |
| building | Explicit patch or runtime adapter | — | — | — | — | — |
| farming | Explicit patch or runtime adapter | — | — | — | asset:crop, asset:hoe, texture:tilled_soil | — |
| fishing | Named preset | Walking sim | achievements, fishing, pack, ui | achievements, pack, ui | — | — |
| cooking | Explicit patch or runtime adapter | — | — | — | asset:stove | — |
| trading | Named preset | Walking sim | achievements, loadout, pack | achievements, loadout, pack | economy | — |
| currency | Neutral preset | any | currency | — | — | — |
| hud-currency-counter | Neutral preset | any | currency_hud | — | — | — |
| economy | Neutral preset | any | economy | economy | — | — |
| upgrades | Named preset | Walking sim | achievements, economy | achievements, economy | economy | — |
| unlockables | Named preset | Walking sim | run | run | — | — |
| achievements-list | Neutral preset | any | achievement_list | — | achievements | — |
| achievements | Explicit patch or runtime adapter | — | — | — | — | — |
| meta-progression | Named preset | Walking sim | run | run | save-load | — |
| taming | Explicit patch or runtime adapter | — | — | — | creature:wild-animal | — |
| durability | Explicit patch or runtime adapter | — | — | — | tool-tiers | — |
| torches-light | Explicit patch or runtime adapter | — | — | — | block-placing | — |
| clicker | Named preset | Walking sim | economy, saves, ui | economy, saves, ui | economy | — |
| idle-income | Named preset | Walking sim | achievements, economy, saves, ui | achievements, economy, saves, ui | economy | — |
| farm-animals | Named preset | Walking sim | farm, pack | pack | creature:cow, creature:chicken, creature:pig, creature:sheep | — |
| switches | Named preset | Walking sim | level_kit | level_kit | interact-use | — |
| sfx-feedback | Neutral preset | any | sound_feedback | — | — | — |
| door-open | Named preset | Walking sim | door_interactions | — | — | — |
| keys-and-doors | Named preset | Walking sim | level_kit | level_kit | asset:key, asset:door | — |
| inspect-items | Named preset | Walking sim | adventure, pack, triggers | adventure, pack, triggers | — | — |
| use-item-on | Named preset | Walking sim | adventure, pack, triggers | adventure, pack, triggers | — | — |
| combine-items | Named preset | Walking sim | adventure, pack, triggers | adventure, pack, triggers | — | — |
| present-evidence | Named preset | Walking sim | adventure, pack, triggers | adventure, pack, triggers | — | — |
| pushing-blocks | Neutral preset | any | physics | physics | — | — |
| pressure-plates | Neutral preset | any | plates | plates | asset:pressure_plate | — |
| physics-objects | Neutral preset | any | physics | physics | — | — |
| match-3 | Named preset | Walking sim | achievements, grid_board, ui | achievements, grid_board, ui | — | — |
| falling-blocks | Named preset | Walking sim | achievements, grid_board, ui | achievements, grid_board, ui | — | — |
| portals | Explicit patch or runtime adapter | — | — | — | — | — |
| time-rewind | Named preset | Walking sim | combat, time_rewind | combat | — | — |
| gravity-flip | Named preset | Walking sim | gravity_flip | — | — | — |
| light-beams | Neutral preset | any | beams | beams | — | — |
| code-locks | Neutral preset | any | code_locks | code_locks | — | — |
| word-puzzle | Named preset | Walking sim | achievements, grid_board, ui | achievements, grid_board, ui | — | — |
| launch-physics | Named preset | Walking sim | physics, shot | physics, shot | physics-objects | — |
| moving-platforms | Named preset | Walking sim | level_kit | level_kit | jumping, asset:platform_floating | — |
| level-pieces | Named preset | Walking sim | level_kit | level_kit | — | — |
| falling-platforms | Named preset | Walking sim | falling_platforms | — | jumping | — |
| hazards | Explicit patch or runtime adapter | — | — | — | hit-points, asset:spike_trap | — |
| bounce-pads | Named preset | Walking sim | platformer | platformer | jumping, asset:spring_pad | — |
| stomp-enemies | Named preset | Walking sim | platformer | platformer | jumping, enemy-ai | — |
| power-ups | Named preset | Walking sim | combat, double_damage | combat, double_damage | pickups | — |
| breakable-blocks | Named preset | Walking sim | breakable_blocks, combat, pack | combat, pack | jumping | — |
| lane-switching | Named preset | Walking sim | scroll | scroll | auto-run | — |
| flapping | Named preset | Walking sim | scroll, side | scroll, side | — | — |
| unit-selection | Named preset | Walking sim | cursor | cursor | no-avatar | — |
| unit-commands | Named preset | Walking sim | combat, cursor, rts | combat, cursor, rts | unit-selection | — |
| base-building | Named preset | Walking sim | build, cursor, pack | build, cursor, pack | no-avatar | — |
| grid-build | Named preset | Walking sim | build, cursor, pack | build, cursor, pack | no-avatar | — |
| resources | Neutral preset | any | economy | economy | economy | — |
| fog-of-war | Named preset | Walking sim, Block sandbox | map | map | — | — |
| tech-tree | Named preset | Walking sim | combat, cursor, rts | combat, cursor, rts | resources | — |
| unit-production | Named preset | Walking sim | combat, cursor, rts | combat, cursor, rts | unit-commands | — |
| tower-placement | Named preset | Walking sim | build, cursor, pack | build, cursor, pack | economy, asset:tower | — |
| creep-paths | Named preset | Walking sim | combat, cursor, towers, waves | combat, cursor, towers, waves | enemy-waves | — |
| strategy-ai | Named preset | Walking sim | combat, cursor, rts | combat, cursor, rts | unit-commands | — |
| lanes | Named preset | Walking sim | achievements, combat, cursor, towers, waves | achievements, combat, cursor, towers, waves | creep-paths | — |
| city-zoning | Named preset | Walking sim | city_zoning, combat, pack | combat, pack | no-avatar | — |
| population-needs | Named preset | Walking sim | pack, population_needs | pack | — | — |
| production-chains | Neutral preset | any | economy | economy | resources | — |
| conveyors | Named preset | Walking sim | conveyors | — | production-chains | — |
| diplomacy | Named preset | Walking sim | diplomacy | — | — | — |
| territory | Named preset | Walking sim | territory | — | — | — |
| squad-command | Neutral preset | any, Walking sim | combat, squad | combat, squad | companions | — |
| ball-physics | Neutral preset | any | physics | physics | asset:ball | — |
| team-play | Named preset | Walking sim | bots, combat, guns | bots, combat, guns | — | — |
| goals-scoring | Neutral preset | any | goal_frames, physics | physics | ball-physics, asset:goal_frame | — |
| match-clock | Named preset | Walking sim | match_clock | — | — | — |
| golf-swing | Named preset | Walking sim | physics, shot | physics, shot | ball-physics, asset:golf-club | — |
| tricks | Named preset | Walking sim | board, vehicles | board, vehicles | — | — |
| rhythm-notes | Named preset | Walking sim | achievements, rhythm, ui | achievements, ui | — | — |
| fighting-rounds | Named preset | Walking sim | versus | versus | hit-points | — |
| special-moves | Named preset | Walking sim | versus | versus | melee-attack | — |
| ring-out | Named preset | Walking sim | versus | versus | knockback | — |
| character-select | Neutral preset | any | select, ui | ui | — | — |
| dialogue | Named preset | Walking sim | talk | talk | creature:villager | — |
| dialogue-choices | Named preset | Walking sim | talk | talk | dialogue | — |
| relationships | Named preset | Walking sim | clock, life | clock, life | dialogue | — |
| pets | Named preset | Walking sim, Block sandbox | combat, squad | combat, squad | creature:dog, creature:cat | — |
| virtual-pet | Named preset | Walking sim | pet_care | pet_care | pets | — |
| monster-collecting | Neutral preset | any | abilities, party | abilities, party | creature:tameable-monster | — |
| monster-battles | Neutral preset | any | abilities, party | abilities, party | monster-collecting, turn-based | — |
| party-members | Neutral preset | any, Walking sim | combat, squad | combat, squad | companions | — |
| companions | Named preset | Walking sim, Block sandbox | combat, squad | combat, squad | — | — |
| npc-schedules | Named preset | Walking sim | clock, life | clock, life | — | — |
| life-needs | Named preset | Walking sim | clock, life | clock, life | — | — |
| decorating | Named preset | Walking sim | decorating | — | housing | — |
| order-serving | Named preset | Walking sim | order_serving, pack | pack | cooking | — |
| cleaning | Neutral preset | any | extras_b | extras_b | — | — |
| detective-evidence | Named preset | Walking sim | adventure, pack, triggers | adventure, pack, triggers | dialogue | — |
| document-checking | Named preset | Walking sim | document_checking, pack | pack | — | — |
| photography | Named preset | Walking sim | photography | — | — | — |
| trivia | Neutral preset | any | quiz | quiz | — | — |
| streamer-reactions | Explicit patch or runtime adapter | — | — | — | — | — |
| hunger | Explicit patch or runtime adapter | — | — | — | — | — |
| thirst | Named preset | Walking sim | combat, thirst | combat | — | — |
| temperature | Named preset | Walking sim | combat, pack, temperature | combat, pack, temperature | — | — |
| oxygen | Named preset | Walking sim | combat, oxygen | combat | — | — |
| sleep | Explicit patch or runtime adapter | — | — | — | day-night | — |
| night-monsters | Explicit patch or runtime adapter | — | — | — | day-night, enemy-ai, creature:night-monster | — |
| base-defence | Named preset | Walking sim | combat, cursor, towers, waves | combat, cursor, towers, waves | enemy-waves, block-placing | — |
| limited-light | Named preset | Walking sim | light_pickups, pack, torch | pack, torch | asset:flashlight | — |
| hiding | Explicit patch or runtime adapter | — | — | — | asset:locker_row | — |
| chase-sequences | Named preset | Walking sim | chase, combat | combat | enemy-ai | — |
| security-cameras | Named preset | Walking sim | cams | cams | asset:security-camera | — |
| jump-scares | Named preset | Walking sim, Block sandbox | combat, stalker | combat, stalker | — | — |
| sanity | Named preset | Walking sim, Block sandbox | combat, stalker | combat, stalker | — | — |
| ghost-hunting | Named preset | Walking sim | ghost_hunt | — | asset:ghost-detector | — |
| stalker | Named preset | Walking sim, Block sandbox | combat, stalker | combat, stalker | enemy-ai | — |
| deck-building | Neutral preset | any | abilities, battle, cards | abilities, battle, cards | card-hand | — |
| card-hand | Neutral preset | any | abilities, battle, cards | abilities, battle, cards | asset:card | — |
| dice | Neutral preset | any, Walking sim | achievements, dice_board, ui | achievements, dice_board, ui | asset:dice | — |
| board-movement | Neutral preset | any | dice_board, ui | dice_board, ui | board-world | — |
| real-time | Explicit patch or runtime adapter | — | — | — | — | time |
| turn-based | Neutral preset | any | abilities, battle | abilities, battle | — | time |
| attack-order-view | Neutral preset | any | tactics_attack_order_view | — | enemy-phase-in-order, enemy-telegraph-tiles | — |
| push-one-tile | Neutral preset | any | tactics_push | — | grid-tactics | — |
| undo-move | Neutral preset | any | tactics_undo_move | — | move-then-act | — |
| reset-turn-once | Neutral preset | any | tactics_reset_player_phase | — | player-phase-any-order | — |
| player-phase-any-order | Neutral preset | any | tactics_player_phase | — | grid-tactics | — |
| end-turn-confirm | Neutral preset | any | tactics_end_phase_confirm | — | player-phase-any-order | — |
| pilot-carry-time-travel | Neutral preset | any | tactics_pilot_carry | — | pilot-passive-skill, pilot-xp-levels | — |
| pilot-passive-skill | Neutral preset | any | tactics_pilots | — | grid-tactics | — |
| pilot-xp-levels | Neutral preset | any | tactics_pilot_xp | — | pilot-passive-skill | — |
| unit-disabled-not-dead | Neutral preset | any | tactics_unit_disabled | — | grid-tactics | — |
| grid-weapon-slots | Neutral preset | any | tactics_weapon_slots | — | grid-tactics | — |
| status-armour | Neutral preset | any | tactics_armour | — | grid-tactics | — |
| no-random-combat | Neutral preset | any | tactics_certain_attacks | — | grid-tactics | — |
| reactor-core-power | Neutral preset | any | tactics_reactor | — | grid-tactics | — |
| weapon-upgrade-power | Neutral preset | any | tactics_weapon_upgrades | — | reactor-core-power | — |
| full-repair-between | Neutral preset | any | tactics_repair_between | — | grid-tactics | — |
| reputation-reward | Neutral preset | any | tactics_reputation | — | mission-objectives-bonus | — |
| reputation-no-carry | Neutral preset | any | tactics_reputation_expires | — | reputation-reward | — |
| shop-after-island | Neutral preset | any | tactics_island_shop | — | reputation-reward | — |
| civilians-saved-count | Neutral preset | any | tactics_civilians | — | building-civilian-tile | — |
| mission-objectives-bonus | Neutral preset | any | tactics_mission_objectives | — | grid-tactics | — |
| power-grid-shared | Neutral preset | any | tactics_power_grid | — | grid-tactics | — |
| building-civilian-tile | Neutral preset | any | tactics_buildings | — | power-grid-shared | — |
| building-defend-chance | Neutral preset | any | tactics_building_defense | — | building-civilian-tile | — |
| unit-health-small | Neutral preset | any | tactics_health_pips | — | grid-tactics | — |
| weapon-damage-small | Neutral preset | any | tactics_weapon_damage | — | grid-tactics | — |
| status-shield | Neutral preset | any | tactics_hit_shields | — | grid-tactics | — |
| status-frozen | Neutral preset | any | tactics_freeze_status | — | grid-tactics | — |
| status-web-hold | Neutral preset | any | tactics_web_status | — | grid-tactics | — |
| status-fire-burn | Neutral preset | any | tactics_fire_status | — | grid-tactics | — |
| status-acid-double | Neutral preset | any | tactics_acid_status | — | grid-tactics | — |
| status-smoke-cancel | Neutral preset | any | tactics_smoke_status | — | grid-tactics | — |
| terrain-forest-burns | Neutral preset | any | tactics_forest | — | status-fire-burn | — |
| terrain-sand-smoke | Neutral preset | any | tactics_sand | — | status-smoke-cancel | — |
| terrain-acid-pool | Neutral preset | any | tactics_acid_pools | — | status-acid-double | — |
| idle-repair | Neutral preset | any | tactics_repair | — | grid-tactics | — |
| terrain-mountain-block | Neutral preset | any | tactics_mountains | — | grid-tactics | — |
| terrain-ice-tile | Neutral preset | any | tactics_ice | — | grid-tactics, push-into-water-drown | — |
| push-into-water-drown | Neutral preset | any | tactics_deep_water | — | push-one-tile | — |
| push-into-chasm-kill | Neutral preset | any | tactics_chasms | — | push-one-tile | — |
| push-collision-damage | Neutral preset | any | tactics_push_collision | — | push-one-tile | — |
| emerge-tiles-telegraph | Neutral preset | any | tactics_reinforcements | — | grid-tactics | — |
| enemy-telegraph-tiles | Neutral preset | any | tactics_enemy_intents | — | grid-tactics | — |
| enemy-attack-relative-aim | Neutral preset | any | tactics_relative_intents | — | enemy-telegraph-tiles | — |
| enemy-phase-in-order | Neutral preset | any | tactics_enemy_phase | — | grid-tactics | — |
| enemy-friendly-fire | Neutral preset | any | tactics_enemy_friendly_fire | — | enemy-telegraph-tiles | — |
| board-8x8 | Neutral preset | any | tactics | tactics | grid-tactics | — |
| move-then-act | Neutral preset | any | tactics_move_then_act | — | grid-tactics | — |
| move-path-blockers | Neutral preset | any | tactics_path_blockers | — | grid-tactics | — |
| turn-limit-battle | Neutral preset | any | tactics_round_limit | — | grid-tactics | — |
| grid-tactics | Neutral preset | any | abilities, battle, tactics | abilities, battle, tactics | turn-based | — |
| active-time | Named preset | Walking sim | active_time | — | — | time |
| real-time-pause | Named preset | Walking sim | combat, real_time_pause | combat | — | time |
| procedural-runs | Named preset | Walking sim | run | run | endless-world | — |
| run-upgrades | Named preset | Walking sim | run | run | — | — |
| item-synergies | Named preset | Walking sim | item_synergies | — | run-upgrades | — |
| bot-opponents | Named preset | Walking sim | bots, combat, guns | bots, combat, guns | — | — |
| pvp-arena | Named preset | Walking sim | combat, match | combat, match | bot-opponents, shooting | — |
| leaderboards | Named preset | Walking sim | combat, leaderboard | combat | score | — |
| drop-in | Named preset | Walking sim | drop_in | — | — | — |
| co-op-bot | Neutral preset | any, Walking sim | combat, squad | combat, squad | companions | — |
| social-deduction | Named preset | Walking sim | social_deduction | — | bot-opponents | — |
| scoreboard | Neutral preset | any | scoreboard | — | team-match | — |
| objective-modes | Named preset | Walking sim | combat, match | combat, match | bot-opponents | — |
| team-match | Named preset | Walking sim | combat, match | combat, match | bot-opponents | — |
| title-menu | Explicit patch or runtime adapter | — | — | — | — | — |
| pause-menu | Named preset | Walking sim | saves | saves | — | — |
| milestone-autosave | Named preset | Walking sim | autosave | autosave | — | — |
| rotating-autosave | Named preset | Walking sim | autosave | autosave | — | — |
| manual-save-only | Neutral preset | any | autosave | autosave | save-load | — |
| periodic-autosave | Neutral preset | any | autosave | autosave | — | — |
| save-load | Explicit patch or runtime adapter | — | — | — | — | — |
| loading-screen | Explicit patch or runtime adapter | — | — | — | — | — |
| game-only-mode | Explicit patch or runtime adapter | — | — | — | — | — |
| level-select | Named preset | Walking sim | level_select | — | level-based | — |
| cutscene-skip | Neutral preset | any | cutscene_skip | — | cutscenes | — |
| cutscenes | Named preset | Walking sim | scenes, triggers | triggers | — | — |
| scripted-triggers | Named preset | Walking sim | triggers | triggers | — | — |
| quick-time-events | Named preset | Walking sim | triggers | triggers | scripted-triggers | — |
| tutorial-prompts | Named preset | Walking sim | tutorial | — | — | — |
| settings-menu | Named preset | Walking sim | settings_menu | — | — | — |
| difficulty | Named preset | Walking sim | combat, difficulty | combat | — | — |
| crosshair | Explicit patch or runtime adapter | — | — | — | first-person | — |
| minimap | Named preset | Walking sim, Block sandbox | map | map | — | — |
| health-bar | Explicit patch or runtime adapter | — | — | — | hit-points | — |
| ammo-counter | Named preset | Walking sim, Block sandbox | combat, guns | combat, guns | ammo | — |
| objective-marker | Named preset | Walking sim | quest_hud | — | — | — |
| radar | Named preset | Walking sim, Block sandbox | map | map | — | — |
| compass | Named preset | Walking sim, Block sandbox | map | map | — | — |
| waypoint | Named preset | Walking sim, Block sandbox | map | map | map-screen | — |
| area-names | Named preset | Walking sim, Block sandbox | map | map | — | — |
| score-counter | Named preset | Walking sim | combat, score_counter | combat, score_counter | score | — |
| damage-numbers | Neutral preset | any | ui | ui | hit-points | — |
| music-ambience | Explicit patch or runtime adapter | — | — | — | — | — |
| footsteps | Explicit patch or runtime adapter | — | — | — | walking | — |
| genre-fonts | Explicit patch or runtime adapter | — | — | — | — | — |
| calm-mode | Explicit patch or runtime adapter | — | — | — | — | — |
| takeover | Explicit patch or runtime adapter | — | — | — | — | — |
| frame-rate-watchdog | Explicit patch or runtime adapter | — | — | — | — | — |
| hacking | Neutral preset | any | hacking | hacking | asset:computer_console | — |
| lockpicking | Neutral preset | any | lockpicking | lockpicking | keys-and-doors | — |
| time-loop | Named preset | Walking sim | time_loop | — | save-load | — |
| bot-pathfinding | Explicit patch or runtime adapter | — | — | — | walking | — |
| bot-explorer | Explicit patch or runtime adapter | — | — | — | endless-world | — |
| bot-stuck-recovery | Explicit patch or runtime adapter | — | — | — | bot-pathfinding | — |
| bot-menus | Explicit patch or runtime adapter | — | — | — | title-menu | — |
| bot-sandbox | Explicit patch or runtime adapter | — | — | — | mining, crafting, block-placing | — |
| bot-combat | Explicit patch or runtime adapter | — | — | — | enemy-ai | — |
| bot-driving | Named preset | Walking sim | vehicles | vehicles | driving | — |
| creature-animation | Explicit patch or runtime adapter | — | — | — | — | — |
| walking-sim-combat | Explicit patch or runtime adapter | — | — | — | enemy-ai, hit-points | — |
| cursor-picking | Named preset | Walking sim | cursor | cursor | — | — |
| prestige | Named preset | Walking sim | economy | economy | economy | — |
| loans | Neutral preset | any | economy | economy | economy | — |
| market-prices | Neutral preset | any | economy | economy | economy | — |
| offline-progress | Named preset | Walking sim | economy, saves | economy, saves | economy, save-load | — |
| budget-ledger | Neutral preset | any | economy | economy | economy | — |
| effect-interpreter | Neutral preset | any | abilities | abilities | — | — |
| downed-revive | Neutral preset | any, Walking sim | combat, squad | combat, squad | companions | — |
| gifts | Named preset | Walking sim | clock, life | clock, life | relationships | — |
| move-in-out | Named preset | Walking sim | clock, life | clock, life | life-needs | — |
| aim-power-shot | Named preset | Walking sim | physics, shot | physics, shot | ball-physics | — |
| camera-broadcast-side | Named preset | Walking sim | sport_broadcast | sport_broadcast | ball-sport-team | — |
| shot-clock | Named preset | Walking sim | sport_shot_clock | — | ball-sport-team | — |
| control-switch-teammate | Named preset | Walking sim | sport_player_switch | — | ball-sport-team | — |
| match-quarters | Named preset | Walking sim | sport_periods | — | ball-sport-team | — |
| overtime | Named preset | Walking sim | sport_overtime | — | ball-sport-team | — |
| win-by-points | Named preset | Walking sim | sport_points_result | — | ball-sport-team | — |
| two-vs-two | Named preset | Walking sim | sport_roster | — | ball-sport-team | — |
| pass-to-teammate | Neutral preset | any | sport_passing | — | ball-sport-team | — |
| pass-types | Neutral preset | any | sport_pass_styles | — | ball-sport-team | — |
| pass-icon-receiver | Neutral preset | any | sport_pass_icons | — | ball-sport-team | — |
| three-point-line | Neutral preset | any | sport_hoop_scoring | sport_hoop_scoring | ball-sport-team | — |
| score-one-two-arc | Neutral preset | any | sport_hoop_scoring | sport_hoop_scoring | ball-sport-team | — |
| free-throws | Neutral preset | any | sport_free_throws | — | ball-sport-team | — |
| fouls-personal-team | Neutral preset | any | sport_fouls | — | ball-sport-team, free-throws | — |
| sport-scoreboard-hud | Neutral preset | any | sport_scoreboard | — | ball-sport-team | — |
| camera-court-side-follow | Neutral preset | any | sport_broadcast | sport_broadcast | ball-sport-team | — |
| three-vs-three-half-court | Neutral preset | any | sport_half_court | — | ball-sport-team | — |
| possession-reset-clear | Neutral preset | any | sport_clear_arc | — | ball-sport-team | — |
| no-shot-clock-no-fouls | Neutral preset | any | sport_live_edges | — | ball-sport-team | — |
| win-first-to-target-by-two | Neutral preset | any | sport_target_score | — | ball-sport-team | — |
| ball-sport-team | Named preset | Walking sim | physics, sport | physics | ball-physics | — |
| board-tricks | Named preset | Walking sim | board, vehicles | board, vehicles | — | — |
| snap-pieces | Named preset | Walking sim | snap | — | — | — |
| factory-belts | Named preset | Walking sim | economy, factory | economy | economy | — |
| carry-weight | Neutral preset | any | carry | — | — | — |
| replay-ghost | Neutral preset | any | replay | — | — | — |
| character-customiser | Neutral preset | any | customise, ui | ui | — | — |
| board-movement-dice | Neutral preset | any | dice_board, ui | dice_board, ui | — | — |
| damage-types-resist | Neutral preset | any | damage_types | — | — | — |
| breeding-family | Neutral preset | any | breeding, ui | ui | — | — |
| ping-markers | Neutral preset | any | pings, ui | ui | — | — |
| subtitles-language | Neutral preset | any | language, ui | ui | — | — |
| transform-evolve | Neutral preset | any | evolve | — | — | — |
| slot-machine-gacha | Neutral preset | any | gacha, ui | ui | — | — |
| wearable-cosmetics | Neutral preset | any | ui, wardrobe | ui | — | — |
| tournament-bracket | Neutral preset | any | bracket, ui | ui | — | — |
| screen-filters | Neutral preset | any | filters | — | — | — |
| cheat-codes | Neutral preset | any | extras_b | extras_b | — | — |
| grow-shrink | Neutral preset | any | extras_b | extras_b | — | — |
| surface-grip | Neutral preset | any, Walking sim | extras_b, vehicles | extras_b, vehicles | — | — |
| darkness-hazard | Neutral preset | any | extras_b | extras_b | — | — |
| scanner-pulse | Neutral preset | any | extras_b | extras_b | — | — |
| escort-rescue | Neutral preset | any | extras_b | extras_b | — | — |
| reroll-offers | Neutral preset | any | extras_b | extras_b | — | — |
| vehicle-tuning | Neutral preset | any, Walking sim | extras_b, pack, vehicles | extras_b, pack, vehicles | — | — |
| accessibility-toggles | Neutral preset | any | extras_b | extras_b | — | — |
| elite-variants | Neutral preset | any | extras_b | extras_b | — | — |
| cargo-delivery | Neutral preset | any | extras_b | extras_b | — | — |
| blood-gore-effects | Neutral preset | any, Walking sim | combat, extras_b | combat, extras_b | — | — |
| taunt-aggro | Neutral preset | any, Walking sim | combat, extras_b, squad | combat, extras_b, squad | — | — |
| tag-mode | Named preset | Walking sim | achievements, extras_b | achievements, extras_b | — | — |
| spectator-camera | Named preset | Walking sim | bots, combat, spectate | bots, combat | — | — |
| enchanting-brewing | Named preset | Walking sim | brew, pack | pack | — | — |
| voting-round | Named preset | Walking sim | bots, combat, vote | bots, combat | — | — |
| virtual-pet-care | Named preset | Walking sim | pet_care | pet_care | — | — |
| overheat-lockout | Named preset | Walking sim | combat, guns, overheat | combat, guns | — | — |
| quiz-questions | Named preset | Walking sim | quiz | quiz | — | — |
| power-up-suits | Named preset | Walking sim | combat, suits | combat | — | — |
| sit-on-seat | Named preset | Walking sim | sit | — | — | — |
| bribery | Named preset | Walking sim | bribe, pack, roads | pack, roads | — | — |
| playable-instrument | Named preset | Walking sim | combat, instrument | combat | — | — |
| dual-wield | Named preset | Walking sim | combat, dual_wield, guns | combat, guns | — | — |
| maze-generator | Named preset | Walking sim | maze | — | — | — |
| screen-warp-effect | Named preset | Walking sim | screen_warp | — | — | — |
| vehicle-ram | Named preset | Walking sim | vehicle_ram | vehicle_ram | — | — |
| charge-tackle | Named preset | Walking sim | charge_tackle | — | — | — |
| wrap-around-world | Named preset | Walking sim | wrap_world | — | — | — |
| docking | Named preset | Walking sim | docking | — | — | — |
| hyperspace-jump | Named preset | Walking sim | hyperspace | hyperspace | — | — |
| torch-battery | Named preset | Walking sim | torch | torch | — | — |
| hold-to-charge | Named preset | Walking sim | hold_charge | — | — | — |
| slipstream | Named preset | Walking sim | slipstream | — | — | — |
| card-draft | Named preset | Walking sim | card_draft | — | — | — |
| extra-action | Named preset | Walking sim | extra_action | — | — | — |
| double-damage-powerup | Named preset | Walking sim | double_damage | double_damage | — | — |
| arrest-jail | Named preset | Walking sim | combat, jail, pack | combat, pack | — | — |
| high-score-stats | Named preset | Walking sim | combat, high_scores, pack | combat, pack | — | — |
| cage-trap | Named preset | Walking sim | cages, combat | combat | — | — |
| trade-routes | Named preset | Walking sim | combat, pack, routes | combat, pack | — | — |
| body-temperature | Named preset | Walking sim | combat, pack, temperature | combat, pack, temperature | — | — |
| jamming | Named preset | Walking sim | combat, jammer | combat | — | — |
| reputation-karma | Named preset | Walking sim | karma | — | — | — |
| starting-loadout | Named preset | Walking sim | combat, loadout, pack | combat, loadout, pack | — | — |
| surface-gels | Named preset | Walking sim | combat, gel | combat | — | — |
| boomerang | Named preset | Walking sim | boomerang, combat | combat | — | — |
| faction-infighting | Named preset | Walking sim | combat, infighting | combat | — | — |
| killstreaks | Named preset | Walking sim | combat, killstreaks, pack | combat, pack | — | — |
| emotes-gestures | Named preset | Walking sim | emotes | — | — | — |
| practice-dummies | Neutral preset | any | combat, practice | combat | — | — |
| bonus-stage-room | Neutral preset | any | bonus_stage | — | — | — |
| level-bonus-tally | Neutral preset | any | level_tally | — | — | — |
| code-lock-panel | Neutral preset | any | code_locks | code_locks | — | — |
| light-beam-mirrors | Neutral preset | any | beams | beams | — | — |
| pressure-plates-held | Neutral preset | any | plates | plates | — | — |
| directional-influence-knock | Neutral preset | any | combat, dir_influence | combat | — | — |
| hacking-terminal | Neutral preset | any | hacking | hacking | — | — |
| lockpick-pins | Neutral preset | any | lockpicking | lockpicking | — | — |
| nested-mini-game | Neutral preset | any | nested_games | — | — | — |
| tilt-board-maze | Neutral preset | any | tilt | — | — | — |
| hover-craft-ride | Neutral preset | any | hover_craft | — | — | — |
| pinball-flippers-bumpers | Neutral preset | any | pinball | — | — | — |
| slingshot-pull-release | Neutral preset | any | slingshot | — | — | — |
| shrinking-zone | Named preset | Walking sim | combat, shrink_zone | combat | — | — |
