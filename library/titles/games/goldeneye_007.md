# Breakdown: GoldenEye 007 (1997, console shooter: campaign plus versus with AI opponents)

Facts: Wikipedia (difficulty, objectives, weapons, health and armour, multiplayer modes, alerts), a Game Developer article on the game's AI (states, senses, sight check), web-search summaries of fan wikis (20 missions, 2 bonus levels, custom difficulty). Fandom, StrategyWiki, Giant Bomb and the Elite wiki refused or gave nothing. Many numbers are "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only.
Note: the original versus mode has no AI opponents (The AI "simulants" belong to its successor). The brief asks for AI opponents, so section 5 describes bots as our own addition.

## 1. Core idea

First-person shooter built around objectives, not just kills: in each mission you sneak or shoot through a space, with a few tasks (steal, destroy, rescue, escort, disarm, photograph) that grow with difficulty. Guards react to sight and noise, a hit to the head hurts most, armour is a second health bar and there are no health pickups. Weapons are fixed hitscan-style guns with reloads, a few with silencers or scopes. Versus is a four-player split-screen deathmatch with modes (normal, two lives, flag hold, golden gun one-shot, one-hit kills). Take away objectives that change with difficulty, no-regen health with armour, or noise-driven guards and it is a plain shooter.

## 2. Mechanics

**Camera and view**
- **First person**: eye view with the gun in the lower right; the view sways while walking (memory).
- **Aim mode**: hold a button to stand still and aim with a crosshair; the view looks freely up and down; a scoped weapon zooms (memory: sniper rifle only).
- **Split-screen**: up to four players (Wikipedia; search summary).

**Movement**
- **Walk and strafe**: analogue move and turn; no jump, no crouch (memory); doors open on use or auto (memory).
- **Run speed** about 4 m/s (memory).
- **Falling**: not a mechanic.

**Combat**
- **Weapon kinds**: more than 20 weapons: pistols, submachine guns, assault rifles, a sniper rifle, grenades, throwing knives (Wikipedia). Others from memory: shotgun, rocket launcher, remote and proximity mines, a timed mine.
- **Magazines and reload**: most weapons use magazines that must be reloaded; some pistols and SMGs share ammo (Wikipedia).
- **Suppressor and scope**: attachments on some guns; a suppressed shot does not attract guards (Game Developer: a silenced pistol attracts no attention).
- **Hit zones**: head hits do the most, arm and leg hits the least (Wikipedia); multipliers (memory: head about 8x, body 1x, limbs about a half).
- **Dual wield**: a small SMG can be used in pairs (Wikipedia: the Klobb can be dual-wielded).
- **Spread and recoil**: the Klobb has a high fire rate, wide spread, low power, heavy recoil (Wikipedia).
- **Melee**: a hit with a held item at close range (memory).
- **Grenades and mines**: thrown or placed; explosions damage by distance (memory).
- **Armour**: body armour adds a second bar; health and armour shown as red and blue bars (Wikipedia); no health pickups (Wikipedia).
- **Enemy damage scaling**: difficulty changes enemy health and damage dealt (Wikipedia).

**Resources**
- **Ammo pickups**: dropped by enemies and placed in the level; ammo supply varies by difficulty (Wikipedia).
- **Armour pickups**: vests in the level (memory).
- **Gadgets**: a watch with a laser, magnet and a communicator (memory); used for objectives.
- **Keys and cards**: keycards open doors (memory).

**World rules**
- **Objectives**: recover items, destroy objects, defeat enemies, rescue hostages (Wikipedia); the list grows by difficulty.
- **Stealth and alerts**: gunfire alerts nearby guards, larger radii for repeated fire (Wikipedia); alarms can spawn more enemies (Wikipedia).
- **Sight**: guards cannot see through windows (Wikipedia); sight uses a room-based check, not a ray (Game Developer).
- **Hearing**: radius depends on the weapon and fire rate; only rocket-class weapons are louder than long bursts (Game Developer).
- **Innocents**: scientists and civilians must not be killed; they freeze at gunpoint and then run (Game Developer).
- **Mission timers**: some levels have an escape or defuse countdown (memory).
- **Cheats**: earned by clearing levels under target times (Wikipedia): infinite ammo, invincibility, and others.
- **Custom difficulty**: after clearing all three, sliders for enemy health, reaction time, aim accuracy and damage (Wikipedia).

**Saving and UI**
- **Save**: progress and unlocks stored on the cartridge (memory).
- **HUD**: red and blue bars, ammo count, a crosshair, objective list in the pause screen (memory).

**Versus modes** (Wikipedia list): Normal (points for kills, teams or free-for-all); You Only Live Twice (two lives each); The Living Daylights (hold a flag longest); The Man With the Golden Gun (one-shot gun); Licence to Kill (one hit kills). Options: level, character, weapons, game length, and unlocks by campaign progress (Wikipedia).

## 3. Themes and features

- Spy-thriller locales: a dam, a bunker, a train, a jungle, a temple, a cradle in a dish: tone is cold, tense.
- Two parts: campaign and versus.
- Unlocks: cheats, bonus levels, multiplayer levels and characters.
- Tone: brisk, a little silly (big heads and invisible walls are cheats).

## 4. Level layout and count

- Campaign: 20 missions (search summary), of which 2 are bonus levels unlocked by clearing on Secret Agent and then 00 Agent (Wikipedia); the exact split of 18 + 2 is from memory.
- Three difficulties: Agent, Secret Agent, 00 Agent (Wikipedia); a fourth custom one after clearing all (search summary).
- Level style: interior complexes with rooms, corridors, doors, ventilation, outdoor yards; a mission is 5 to 15 minutes (memory).
- Versus maps: about 8 to 10, small to medium arenas with doors and corridors, with 4 to 6 weapon spawn points each (memory).
- Flow: start in a safe room, move through guarded rooms to an objective room, an exit; objectives change what you must do (Wikipedia).
- Gates: keycards, destroyable doors, completion of objectives before the exit.
- Run length: about 8 to 12 hours for all missions on all difficulties (memory).

## 5. Everything with AI

Roster is grouped by behaviour pattern. Health and damage values per kind are from memory; the behaviours (states, senses, sight rules) are from the Game Developer article unless noted.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Basic guard (soldier, many outfits) | Patrol or stand; wakes on seeing you, being shot, a nearby ally being shot in view, or gunfire within the weapon's hearing radius; then moves, side-steps, kneels, rolls and throws grenades; fires bursts, aim accuracy set by difficulty; dies in a few body hits or one head hit (memory); drops ammo | **Vale trooper** [`s_worker` in grey, helmeted] |
| E2 | Elite guard | Same states but quicker reactions, better aim, more health and damage (memory) | **Vale veteran** [`h_soldier`] |
| E3 | Sniper guard | Fixed spot; long sight; one slow shot; dies to a head shot (memory) | **Rooftop watcher** [`h_hunter`] |
| E4 | Heavy gunner (fast fire, armoured) | Stands and sweeps bursts; slow turn; high health (memory) | **Plated gunner** [`knight_enemy`] |
| E5 | Guard with alarm duty | On seeing you (not just hearing), runs to a panel and triggers the alarm without looking around; alarm spawns more guards (Wikipedia, search summary) | **Horn runner** [`h_marine`] |
| E6 | Hostile in a vehicle or turret | Fixed or rail-moving gun; fires on sight; high health (memory) | **Mounted gun** [`turret`] |
| E7 | Scientists, civilians, hostages | Freeze at gunpoint, then run; must not be killed; some are escorted or must be kept alive (Game Developer; Wikipedia) | **Lab clerk** [`s_pupil`], **tourist** [`h_civilian`] |
| E8 | Ally under escort | Follows you, uses a pistol, may die (a fail) (memory); the AI is told by script not to be shot at by everyone (Game Developer) | **Courier** [`h_agent`] |
| E9 | Boss-style named enemy | Same states with more health, a reserved weapon, and a script that triggers at an objective (memory) | **Colonel Dusk**: new model, tall man with a coat and a rifle |
| E10 | Hidden spawn guards | Appear from alarms or when you hear-but-do-not-see (Game Developer); "clones to investigate" | **Alarm reserve** (same trooper model) |
| E11 | Distant scripted rushers | Beyond the fog; rush you or switch off when far (Game Developer) | same trooper, a data flag |

Versus bots (our addition; the original has none). A bot must:
- **B1 Bot, rookie**: picks the nearest weapon, walks the map along a fixed route, fires only when it sees you in the same or an adjacent room, 0.8 s reaction, wide error; flees under 30% health. [`s_streamer`-like preset not allowed; use `s_worker`, `s_biker`, `s_ninja`, `s_skater` bodies]
- **B2 Bot, regular**: collects the best weapon, strafes while firing, picks up armour, 0.4 s reaction, medium error.
- **B3 Bot, expert**: remembers where you were last seen, ambushes weapon spawns, aims for the head half the time, 0.2 s reaction, small error.
- **B4 Mode roles**: in the flag-hold mode, one bot carries and runs, others chase the carrier; in the one-shot-gun mode, all hunt the holder; in the two-lives mode, play safer on the last life; in the one-hit mode, wait at corners and fire first.
- **B5 Bot team rules**: teams share targets by shouting (a team-wide alert on a visible enemy).

Player replacement: **Agent in a tuxedo-less suit**: [`h_agent`] player body.

## 6. Goals and achievements

- Goal: complete every objective in each mission and reach the exit; win a versus match by the mode's rule. Lose: health and armour at 0, a mission-critical ally dead, an objective failed, timer expired.
- Achievements: finish the first mission; finish a mission on each difficulty; finish with no alarm; finish without a death; kill a guard with a headshot; use a silenced gun to clear a room; destroy an object with a mine; rescue all hostages; escort an ally alive; finish a mission under a target time; unlock a cheat; unlock a bonus level; finish all missions on the hardest setting; win a versus match against three bots; win one-shot mode; win the flag mode; finish with all bonus and cheat unlocks; kill 10 guards without taking damage; use dual weapons for a kill; play the custom difficulty.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "GoldenEye 007", the agent, the villains, allies, the spy agency, the film licence | **Dusk Protocol**, the **Agent**, **Colonel Dusk**, the **Courier** (`library/prompts.json` record) |
| Weapons by real brands and names (the pistol, the SMG, the rifles) | Generic: **pocket pistol**, **burst SMG**, **long rifle** [`bow`-class not usable], **frag** [`bomb`] |
| Gadgets (watch, magnet, laser, camera) | **Wrist tool**: a plain tool kit |
| Every named level and every versus map | Own interiors and arenas built from our pieces |
| The specific objective lists of the original missions | Own objectives from the kinds above |
| Music, voices, the theme tune | Our `music_walk` and a stealth loop |
| Versus mode names | **Standard**, **Two lives**, **Hold the flag**, **Golden shot** (one-shot weapon, a plain gold prop), **One hit** |
| Characters (film cast) | Own set of presets |

Not-allowed list: the film, character and actor likenesses; every mission and map; objective chains; weapon names and looks; gadgets as drawn; music; the intro and menu looks.

## 8. Match against what we already have

Base it would run on: Block sandbox, for combat and creature AI (first person, hitscan-like bow, health, armour, hostile and ranged creatures), but its world is blocks, not rooms with doors and windows; the walking sim has no combat. Everything is first person only.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view | first person in the sandbox | 85 | Hand model swap |
| M2 Aim mode and zoom | none | 10 | New |
| M3 Walk and strafe | sandbox `_move` | 75 | Remove jump |
| M4 Run | none | 30 | |
| M5 Weapon set (20+ guns) | one bow, melee tools | 10 | Gun fire code new |
| M6 Magazines and reload | none | 5 | |
| M7 Suppressor and scope | none | 5 | |
| M8 Hit zones | one box | 10 | Head and limb boxes |
| M9 Dual wield | none | 0 | |
| M10 Melee | sandbox melee | 55 | |
| M11 Grenades and mines | boomer blast, bow burst | 40 | Placed timed |
| M12 Armour as second bar | armour slot 5-16 points | 45 | Bar and damage order new |
| M13 No health pickups | player health 20 | 55 | |
| M14 Ammo pickups | arrows | 35 | |
| M15 Objectives | achievements | 15 | Mission list new |
| M16 Hearing and alerts | creatures sense 16 m any direction | 40 | Noise radius new |
| M17 Sight (rooms, windows) | line-of-sight for hits only | 30 | Room check new |
| M18 Innocents | villagers | 40 | Freeze at gunpoint new |
| M19 Mission timers | none | 10 | |
| M20 Difficulty sliders | `tune.json` | 50 | Data |
| M21 Cheats by time | achievements | 25 | |
| M22 Save and unlocks | sandbox save | 40 | |
| M23 HUD | sandbox HUD | 60 | Bars exist, ammo not |
| M24 Split-screen | none | 0 | Not in scope: one player + bots |
| M25 Versus modes (5) | none | 5 | |
| M26 Sounds | `shoot`, `hit`, `explosion` | 70 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Basic guard | hostile ranged `skeleton_warrior` | 40 | Hearing, side-step, grenade new |
| E2 Elite | same | 40 | Data |
| E3 Sniper | ranged | 35 | Fixed spot |
| E4 Heavy gunner | ranged | 35 | |
| E5 Alarm runner | none | 10 | |
| E6 Turret | `turret` | 55 | |
| E7 Civilians | villager | 40 | |
| E8 Escort | pet follow | 45 | |
| E9 Named boss | boss code | 40 | |
| E10 Spawned reserves | spawn pool | 40 | Alarm trigger |
| E11 Distant rushers | none | 15 | |
| B1-B3 Bots | sandbox bot loop | 30 | Bots fight with a bow only |
| B4 Mode roles | none | 5 | |
| B5 Team alert | none | 5 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 20 missions | block world, fixed level | 10 | Rooms with doors needed |
| F2 Indoor complexes | village huts | 25 | |
| F3 Versus arenas (8-10) | none | 10 | |
| F4 Difficulties (3 + custom) | `tune.json` | 50 | |
| F5 Main menu | `_menu` | 90 | |
| F6 Pause menu | `pause_menu` | 85 | |
| F7 Achievements | `achievements.cpp` | 50 | |
| F8 Auto-player | sandbox bot | 20 | Knows no gun or room rules |

Counts: mechanics 26 + AI 14 + features 8 = 48 rows. At 80 or more: 3 of 48 (6%) (M1, F5, F6).

## 9. To build (everything under 80)

**Code**
1. Gun system: hitscan fire, reload, spread, recoil, attachments, hit zones, ammo (lifts M2, M5-M9, M14).
2. Room-and-door level base with windows, keys and sight checks (lifts M17, F1-F3).
3. Guard AI: hearing, alert, side-step, grenade, alarm, group alert (lifts E1-E5, E10, E11, M16).
4. Objectives and mission flow with difficulty scaling (lifts M15, M19, M20).
5. Versus: modes, bot brains, spawn points, scoring (lifts M25, B1-B5, F3).
6. Armour bar, no-heal rule, mines and grenades (lifts M11-M13).
7. Innocents and escorts (lifts E7, E8).

**Model / art**
- New models: guns and gadgets, Colonel Dusk, golden prop, indoor wall and door pieces, vests.
- picture wanted: a first-person room with a guard, a gun in hand and the red and blue bars, to check readability at 276 x 191.

## 10. Not verified

- Looked up: Wikipedia (difficulties, bonus levels, 20-plus weapons, hit zones, no health pickups, armour, alerts, windows, five versus modes, custom difficulty); Game Developer (states, senses, sight check, innocents, spawn clones); search summaries (20 missions, 4 players).
- From memory: head multiplier, run speed, melee, mines, ammo and armour pickups, number of versus maps and per-map spawns, mission length, mission timers, save details, guard health and reaction numbers, bot designs (ours).
- Blocked: Fandom, Elite wiki, Giant Bomb, StrategyWiki.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the one-shot golden weapon mode and the alarm-runner guard are signature gimmicks; kept as rules, names and looks changed. The original has no AI opponents, so the bot roster is new design.
