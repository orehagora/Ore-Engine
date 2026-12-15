# Breakdown: Syphon Filter (1999, PlayStation, single player)

Facts from: Wikipedia (Syphon Filter video game page), PSX Data Center's PAL entry, and a web-search summary of a PSNProfiles guide and a 1999 GameFAQs weapons text. The fan wiki, TV Tropes and several guides refused automated reads. Anything marked (memory) was not confirmed.
Edition: the first game only. Sequels add weapons, a co-op-style dual mode, a new hero, bigger counts; none of that is included.

## 1. Core idea

A third-person stealth-action shooter. A government agent works through thirteen missions across city streets, a park, a subway, a museum and a military compound, stopping terrorists and a bio-weapon. You choose between quiet play (silenced weapons, taser, gas grenades, crawling under alarms) and loud play (rifles, shotguns, explosives). The feel is gadget-heavy: radar, lock-on, flashlight in the dark, targeted headshots against armour. Cannot be removed: third-person movement with lock-on shooting; a big weapon set with distinct uses; enemies whose AI reacts to nearby deaths; mission objectives (not just killing).

## 2. Mechanics

### Camera and view
| # | Mechanic | How it works |
|---|---|---|
| 1 | Third-person camera | Behind the agent; free to rotate in any direction (Wikipedia). |
| 2 | First-person aim for some weapons | Certain weapons (sniper rifle, rocket-style) switch to a first-person view to aim (Wikipedia). |
| 3 | Radar | Bottom-left; shows enemies, pickups and objectives (Wikipedia). |
| 4 | HUD | Top-left armour and a rising "danger" meter; bottom-right equipped weapon and ammo count; target-lock marker (Wikipedia). |
| 5 | Mission briefing | Re-readable at any time through a comms device (PSX Data Center). |

### Movement
| # | Mechanic | How it works |
|---|---|---|
| 6 | Walk and run | Pad or stick; run is the default; walking is for stealth (PSX Data Center names run and walk). |
| 7 | Crouch and kneel | Crouch to hide and to pass under things; kneel to steady aim (PSX Data Center). |
| 8 | Crawl under lasers | Laser alarms are passed by crawling or crouching (PSX Data Center). |
| 9 | Roll | A sideways roll to dodge (PSX Data Center). |
| 10 | Jump and climb | Jump gaps; climb ledges and ladders (PSX Data Center). |
| 11 | Fall damage | Dropping from a height hurts (memory). |

### Combat
| # | Mechanic | How it works |
|---|---|---|
| 12 | Three aiming modes | Default (auto-aim), manual look-and-aim, and target lock that holds the nearest foe (PSX Data Center). |
| 13 | Pistol, silenced | Quiet; does not alert neighbours at range (memory). |
| 14 | Assault rifles | The common enemy rifle, dropped by most enemies and stored in armouries (search summary of PSNProfiles). |
| 15 | Shotgun | Close range, loud; short reach (PSX Data Center names shotguns). |
| 16 | Machine guns | Automatic fire, loud, big ammo use (PSX Data Center). |
| 17 | Sniper rifle | Scoped first-person aim, one shot at range (memory). |
| 18 | Taser | Silent stun-then-kill; cannot pierce flak jackets, so aim for the legs (1999 GameFAQs text via search). |
| 19 | Grenades | Explosive thrown arc; blast radius; also lure and alert (PSX Data Center: "explosive grenades"). |
| 20 | Gas grenade | Non-lethal cloud that puts a group down or drops them quietly (search summary). |
| 21 | Grenade launcher | Fires explosive rounds at range (memory for the 1999 version). |
| 22 | Night vision | Goggles or scope that show in the dark (memory). |
| 23 | Flashlight | Needed in low light; makes you visible (Wikipedia: drawbacks in stealth). |
| 24 | Armoured enemies need headshots | Body armour means body shots do little (PSX Data Center). |
| 25 | Weapon count | At least 30 weapons and gadgets plus secret weapons (Wikipedia); 12 bullet-firing weapons (search summary of PSNProfiles). |
| 26 | Ammo and pickups | Ammo and health items lie around; enemy drops include rifles. |
| 27 | Armour | Flak-jacket armour shown on the HUD, absorbs damage until gone (Wikipedia). |
| 28 | Health | Health bar and medkits (memory). |
| 29 | Enemy reaction to deaths | Guards react when comrades are killed nearby; behaviour varies each play (Wikipedia). |
| 30 | Alarm and stealth | Being seen or a body found raises alarm; some missions fail if alarm sounds (memory). |
| 31 | Objectives | Rescue, plant, destroy, find, protect; shown on radar and in briefing (memory). |
| 32 | Hostages and friendlies | Do not shoot civilians or allies (memory). |
| 33 | Puzzles | Stealth missions contain puzzles (Wikipedia). |
| 34 | Mission fail | Death or objective lost restarts the mission (memory). |
| 35 | Saving | One memory-card block between missions (PSX Data Center). |
| 36 | Vibration | Dual Shock feedback; skip (PSX Data Center). |

## 3. Themes and features

- Tone: 1990s techno-thriller, serious, with a government agency and a plague weapon.
- Locations (kinds only): city streets, a park, subway line, a museum, a military base, an open steppe, a pharmaceutical building (memory), an airfield.
- Modes: single player only; memory-card save.
- A cinematic cut-scene feel between missions (memory).
- Reviewers praised the reactive enemy AI (Wikipedia).
- Style: low-poly 3D; ours is already PS1 style.

## 4. Level layout and count

- 13 missions (PSX Data Center), each 10-25 minutes (memory).
- Layout: mission-sized spaces with several optional routes, a main objective chain of 3-8 steps, locked doors with key cards or switches, and a final reach-the-exit point. Open-air missions are wider than interiors.
- Pacing: stealth intro, then escalate to gunfights, a subway set-piece, mid-game open ground, a lab/compound, a final hunt.
- Gates: key cards, switches, a rescued ally, a destroyed objective.
- Total run: about 6-8 hours (memory).
- Briefings give objective order; the radar points to the next target.
- Mission kinds, not maps, are recorded; no real layout copied.

## 5. Everything with AI

Enemy and ally roster grouped into behaviour patterns (memory for specifics; no readable source listed enemy types). Health classes: light = 1-2 body shots, medium = 3-5, heavy = 6-10, boss = long bar. Our replacements are new creatures built from finished models; none is a human soldier look-alike.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Terrorist rifle soldier | Patrol a fixed route; see within 20 m in a cone; shoot with an assault rifle in bursts; take cover then peek; alerted by gunshots and by seeing a dead comrade (Wikipedia). Light-medium. | **Plate drone** [`robot_guard`]: tall boxy walker with a rifle arm. |
| E2 | Flak-jacket soldier | Same as E1 but takes little damage to the body; headshots or leg shots only (PSX Data Center). Medium. | **Hardshell** [`armoured_ogre`]. |
| E3 | Silenced-weapon guard | Quiet patrol; less likely to reveal; slow alarm raise (memory). | **Drift sentry** [`security_drone`]. |
| E4 | Sniper | Fixed high post; long sight; one big shot every 3-4 s (memory); light health. | **Roost turret** [`turret`]. |
| E5 | Grenade thrower | Throws grenades to flush you from cover; avoids the blast zone (memory). | **Pot flinger** [`imp`]. |
| E6 | Shotgun trooper | Rushes to 5 m; heavy short-range hit; medium. | **Brute scuttler** [`scorpion`]. |
| E7 | Machine-gunner | Stays put; sweeping fire in a cone; heavy health (memory). | **Gatling hover** [`hover_mine`]. |
| E8 | Door-guard / sleeping guard | Stationary or asleep; wakes by noise; can be taser-killed silently. | **Dozing husk** [`mushroom_walker`]. |
| E9 | Dog-less patrol pair | Two guards coordinating; one flanks (memory). | Two E1 bodies. |
| E10 | Security cameras and laser traps | Fixed detectors; alarms when line of sight breaks; passable by crawling (PSX Data Center). | **Watcher eye** [`floating_eye`]; lasers as props. |
| E11 | Turret / automated gun | Fixed; rotates and fires when you are in range; destroyable. | [`turret`] |
| E12 | Mid-boss heavy trooper | High health, strong rifle, sprays; arrives in the compound (memory). | **Plate warden** [`mech_walker`]. |
| E13 | Final boss (the villain) | Armed human with a scripted fight in the last mission (memory). | **Grave overseer** [`wraith`] new model look. |
| E14 | Allied agent | Follows or waits; helps in some missions; must not be shot (memory). | **Friendly scout** [`h_agent`]. |
| E15 | Hostages and civilians | Panic and cower; never attack; fail if killed (memory). | **Bystander** [`h_civilian`]. |
| E16 | Scientists in labs | Run and hide; carry objective items (memory). | **Lab bystander** [`h_healer`]. |
| E17 | Helicopter or vehicle threat | A single mission set-piece (memory). | **Hover saucer** [`tiny_ufo`]. |

Behaviour patterns: patrol-in-cone, alert-by-sound, alert-by-corpse, burst-fire-and-cover, flank-pair, rush-shotgun, fixed-sniper, sweep-gunner, grenade-flush, sleep-and-wake, camera-detector, laser-trigger, turret-track, armour-needs-headshot, civilian-panic, ally-follow, boss-phase.

## 6. Goals and achievements

- Goal: finish all thirteen missions; stop the bio-weapon.
- Lose: death or a failed objective restarts the mission (memory).
- Achievement kinds:
  1. Finish the first mission.
  2. Finish a mission without raising an alarm.
  3. Kill a guard silently with the stun weapon.
  4. Headshot an armoured enemy.
  5. Use every bullet-firing weapon once.
  6. Use a gas grenade on a group.
  7. Crawl under a laser.
  8. Disarm or pass a camera unseen.
  9. Finish a mission without using a medkit.
  10. Rescue a captive.
  11. Defeat a sniper from a long range.
  12. Kill five enemies with one explosion.
  13. Use night vision in a dark area.
  14. Finish a mission without killing a civilian.
  15. Find a secret weapon.
  16. Beat the mid-game boss.
  17. Beat the final boss.
  18. Finish with an accuracy over 60%.
  19. Complete the game on hard.
  20. Finish every mission.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, hero name (Gabe Logan), partner, the agency, the villain and his plot | New hero, agency and plague name in `prompts.json` record |
| Mission names, maps (D.C. park, subway, museum, compound) | Thirteen original missions from section 4 rules |
| Real weapon brand names (PK-102, Glock, H&K models, M-79) | Generic or invented weapon names; models from `knife`, `bow`, `bomb` pickups |
| The real city (Washington D.C.) | A made-up city |
| Voice lines, cutscenes, music | New text and our loops |
| Real organisation names | Invented |

Not-allowed list for the building agent: no real city layout, no real gun brand, no original mission or story, no original character, no music.

## 8. Match against what we already have

Base it would run on: the walking sim for third person, fixed levels and the bot, plus sandbox combat code moved over. All combat and AI exist only in the voxel sandbox in first person; the walking-sim creatures only wander.

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Third-person camera | follow camera | 55 | Needs rotate and aim shoulder view |
| 2 First-person aim | sandbox eye | 55 | Switch for scoped weapons |
| 3 Radar | none (only compass) | 10 | New HUD element, projected points |
| 4 HUD bars | sandbox HUD | 50 | Armour plates exist; danger meter new |
| 5 Briefing | pause menu | 20 | Text panel |
| 6 Walk and run | `_move` | 80 | Data |
| 7 Crouch and kneel | none | 5 | New stance |
| 8 Crawl under lasers | none | 5 | New stance, trigger |
| 9 Roll | none | 5 | New move |
| 10 Jump and climb | jump; ladder blocks | 55 | Ledge climb missing |
| 11 Fall damage | sandbox fall | 50 | Port to walking sim |
| 12 Three aiming modes | crosshair pick | 25 | Auto-aim and lock new |
| 13 Silenced pistol | none | 10 | New weapon + quiet flag |
| 14 Assault rifle | creature bolt | 30 | Hitscan burst |
| 15 Shotgun | none | 15 | Pellets |
| 16 Machine guns | none | 20 | Rate-of-fire |
| 17 Sniper rifle | bow zoom missing | 20 | Scope view |
| 18 Taser | none | 10 | Stun status |
| 19 Grenades | `area` attack, bow burst | 45 | Throw arc and area |
| 20 Gas grenade | none | 5 | Cloud effect |
| 21 Grenade launcher | burst arrow | 40 | |
| 22 Night vision | none | 0 | Post effect missing |
| 23 Flashlight | omni light range 8 torches | 50 | Attach light to hand |
| 24 Armour needs headshot | armour reduces by 4% a point | 10 | Hit zones missing |
| 25 Weapon count (30) | ~10 items | 20 | Data and models |
| 26 Ammo and pickups | `ammo_box`, `medkit` models | 50 | Pickup logic exists in sandbox |
| 27 Armour | armour slot | 60 | Reuse |
| 28 Health | 20 hearts | 75 | Re-tune |
| 29 Enemy reacts to deaths | no group anger | 10 | Alarm to nearby |
| 30 Alarm and stealth | none | 5 | Detection system |
| 31 Objectives | `goal` | 35 | Several steps |
| 32 Hostages | villagers | 40 | Do-not-kill rule |
| 33 Puzzles | levers, gates | 30 | Level items |
| 34 Mission fail | wake at bed | 40 | Restart |
| 35 Saving | `levels.json` | 55 | |
| 36 Vibration | none | 0 | skip |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Rifle soldier | `ranged` skeleton_warrior | 40 | Needs sight cone, cover |
| E2 Flak-jacket | `armour` | 20 | Hit zone |
| E3 Quiet guard | none | 10 | Alert delay |
| E4 Sniper | `ranged` 11 m | 30 | Longer range |
| E5 Grenade thrower | `ranged` with area | 35 | |
| E6 Shotgun rusher | hostile | 40 | |
| E7 Machine-gunner | `volley` fan | 40 | |
| E8 Sleeper | none | 10 | Sleep state |
| E9 Pair | none | 10 | Group coordination |
| E10 Camera and laser | none | 5 | Triggers |
| E11 Turret | `turret` model, static | 40 | Needs fire |
| E12 Mid-boss | `_boss` | 40 | |
| E13 Final boss | `_boss` | 30 | |
| E14 Ally | pet follower | 40 | |
| E15 Hostage | villager | 40 | |
| E16 Scientist | villager | 35 | |
| E17 Helicopter | dragon flyer | 20 | |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 13 missions | `next` chain | 40 | |
| F2 City street levels | boxes and building models | 55 | Building models done |
| F3 Subway | `tunnel_wall`, rail props | 55 | |
| F4 Museum / interiors | no insides | 20 | Fixed rooms from boxes |
| F5 Military compound | `airlock_door`, `cargo_container`, fences | 70 | |
| F6 Park | trees, benches | 80 | |
| F7 Key cards and doors | `key_card`, `door` | 50 | No logic |
| F8 Cutscenes | none | 5 | |
| F9 Sounds (shots, alarm) | `shoot`, `enemy_alert` | 70 | |
| F10 Auto-player | A* bot | 20 | Needs fight |

Counts: mechanics 36, AI 17, features 10 = 63 rows. At 80 or more: 2 of 63 (3%): row 6 and F6 (F6 at 80; row 6 at 80).

## 9. To build (everything under 80)

Code:
1. Third-person shooter core in the walking sim: aim modes, lock-on, hitscan guns, hit zones (12-18, 24, 25; lifts about 14 rows). picture wanted: shoulder-view crosshair layout.
2. Guard AI with sight cone, hearing, corpse-found alert and cover (E1-E9, 29, 30).
3. Stealth tools: crouch, crawl, roll, silent weapons, stun (7-9, 13, 18).
4. Objectives with keys, switches, hostages, mission fail (31-34, F7).
5. Radar with world-to-screen points and HUD danger meter (3, 4).
6. Night vision and flashlight post effects (22, 23).
7. Detectors: cameras, lasers, turrets (E10, E11).
8. Boss fight scripting (E12, E13).
9. Ledge climb and fall damage in walking sim (10, 11).
10. Gas clouds and grenade arcs (19, 20).

Model / art:
- Rifle, silenced pistol, sniper, taser, shotgun, launcher weapon models for the hand.
- New: Plate warden, Grave overseer retints.
- Interior set pieces: subway platform, museum hall.
- picture wanted: the radar disc with enemy dots, for HUD art.

## 10. Not verified

- Looked up: Wikipedia (third person, aiming first-person, radar, HUD, 30+ weapons, reactive AI, missions); PSX Data Center PAL page (13 missions, targeting modes, moves, armoured need headshots, weapons kinds, memory block); a web-search summary of PSNProfiles (12 bullet weapons) and of a 1999 GameFAQs text (taser cannot pierce flak).
- From memory: every enemy kind beyond the armoured soldier, their health and sight ranges, sniper timing, boss details, alarm rules, run length, the grenade launcher, night vision details, medkits, fall damage.
- Refused or unreadable: the fan wiki, TV Tropes, GameFAQs full pages.
- Read in our project: WHAT_WE_HAVE only.
- Trademark flag: lock-on stealth gadget set is the series' signature; mechanics kept, names and brands changed.
- No page text addressed me.
