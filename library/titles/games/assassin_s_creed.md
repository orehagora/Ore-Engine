# Breakdown: Assassin's Creed (2007, single player, first game only)

Facts came from Wikipedia and gamepressure.com guide pages plus web-search summaries (a fan wiki refused automated reads); the rest is marked "(memory)".
Our own facts come from `library/titles/WHAT_WE_HAVE.md` only. Edition: the first game (2007); the later games' notoriety meter, hire-a-gang, brotherhood, economy and building features are not in it.

## 1. Core idea

An open-city stealth action game on rooftops and streets. You pick a district, climb a tall lookout to reveal the map,
run small side jobs to learn about a target, then sneak or fight your way to one kill and escape by losing the pursuers
(hide in a bench, a hay pile, a rooftop garden or blend into a crowd). Cannot be removed: free climbing of buildings,
the crowd you blend into, the "learn first, kill once, flee" mission loop, and the counter-based sword fight.

## 2. Mechanics

**Camera and view**
- **Camera**: third person behind the character, free mouse or stick orbit; a lock on the target in fights.
- **Eagle Vision**: a sense mode, available when the one sync bar is full (Wikipedia); it colours friends, foes and the target.
- **Viewpoint**: climb a tall tower and look out, which turns the camera 360 degrees and reveals the district's map markers (Wikipedia); then a dive into hay below (a "leap of faith", gamepressure).

**Movement**
- **Free climbing**: scale most walls and towers by holding a climb stance; ledges, beams and windows give grip.
- **Rooftop running and jumping**: run along roofs and leap gaps; beams give balance walking.
- **Walk, run, sprint**: quiet walk, normal run, sprint that alerts guards if they see it.
- **Crowd blending**: stand in a group of scholars or sit on a bench between two people to become unseen (web-search summary of guides).
- **Horse travel**: ride between cities and districts through an open kingdom between the three cities (Wikipedia: 3 cities; the kingdom is the travel area).

**Combat**
- **Stances**: low profile (offence) and high profile (defence) (gamepressure).
- **Strong attack**: hold attack for a slower, heavy hit; kills lesser enemies at once (gamepressure).
- **Combo**: press attack again right after a hit to strike a second enemy (gamepressure).
- **Counter**: hit attack at the moment an enemy swings; results from knock-out to kill (gamepressure); the single most useful technique.
- **Grab, throw, grab break, defence break (step forward and attack), dodge** (gamepressure).
- **Weapons**: sword, short blade, throwing knives, hidden blade (the silent kill), a sleeve dagger; five weapon types (memory).
- **Hidden blade kill**: a one-hit kill on the target while unseen or after a short ritual.
- **Pursuit and escape**: guards chase after you are seen; hide or lose line of sight to become anonymous again.

**Resources**
- **Health = synchronisation**: one bar; each hit lowers it; at zero the memory fails and restarts; it refills after you run away (gamepressure, Wikipedia); the bar splits into several segments as you advance (memory, up to 10).
- **Flags** (collectibles): about 420 flags and 60 Templars in total from one search summary; Masyaf 20, kingdom 100, Damascus 100 flags per a fan list, Acre Templar flags 33 (search summary, one source) (these counts are partly unconfirmed).
- **Scholars**: groups that give cover.

**World rules**
- **Missions**: nine assassination targets and 3 cities (Wikipedia); each target has investigations: four types (eavesdrop, interrogate, pickpocket, informer and fellow assassin tasks) (Wikipedia). Usually you need to finish at least 2-3 to unlock the kill (memory).
- **Guard alertness**: low-profile actions are ignored; high-profile actions (running, drawing a weapon, climbing near guards, pushing) draw suspicion and then a chase.
- **City districts**: each city is split into districts with a lookout, guards, scholars and citizens; the kingdom is an open travel area.
- **Time**: no day cycle or weather (memory).

**Saving and UI**
- **Save**: automatic after each mission and checkpoint (memory).
- **UI**: sync bar, a button-context icon showing what the current stance does, a map with objective icons, a mini-map (memory).

## 3. Themes and features

- A walled medieval-feeling city of white stone roofs, market squares, narrow streets, lookouts and a fortress.
- A modern frame story (a person strapped to a machine reliving ancestor memories) with glitch visuals.
- Religious order and secret society politics, very quiet tone.
- Stealth, crowds and rooftops as the main stage.
- A hub fortress that unlocks upgrades and tells the plot.
- Short cutscenes between mission blocks.

## 4. Level layout and count

- **Counts**: 3 cities (Wikipedia), plus a headquarters town and an open travel kingdom (Wikipedia); 9 assassination targets; 4 investigation types (Wikipedia); about 9 memory blocks (memory) with a sequence per target.
- **City layout**: 3 districts per city (rich, middle, poor) divided by walls and gates (memory), connected by streets, each with 1-2 lookouts (memory) and a safe house or two.
- **Progression order**: HQ briefing, then travel to a city, scout, kill, return; the order of the three cities is chosen by the player after the first (memory); each kill unlocks a new weapon or ability.
- **Run length**: about 15-20 hours (memory).
- **Style**: no actual city layout copied; we keep: three cities of three districts, each one with lookouts, roof routes and hiding spots.

## 5. Everything with AI

Health class: light = dies in 1 counter; medium = 2-4 hits; heavy = many hits; boss = a duel.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Ordinary citizens | Walk set routes through crowds; shove if bumped; flee when a fight starts; do not fight | **Villager walker** [`h_civilian`, `h_farmer`, `s_granny`]: day routes through the streets. |
| E2 | Scholars in groups | Stand or walk slowly in clusters; you may blend into them for cover | **Reading circle** [`s_pupil`, `s_wizard`]: groups of 3-4 standing around a pole. |
| E3 | Beggars and drunks | Stay put, call out, bump into you; a distraction | **Corner loafer** [`s_balding`, `s_cosy`]: stationary, shout when touched. |
| E4 | Vigilantes (citizens who stop you) | Stand in the open; attack if you shove or run through; light | **Street warden** [`h_agent`]: a plain patrol that stops runners. |
| E5 | Guards on patrol | Walk a route in groups; notice by sight when you are in a high-profile action or you shove; then chase on foot; light-medium; swing a sword once alert | **Watch patrol** [`knight_enemy`, retinted brown]: pairs on set routes; sight cone about 15 m (memory). |
| E6 | Guards on rooftops (archers) | Stand on set roofs; shoot when you are in sight in the open; light | **Ledge slinger** [`goblin`]: a roof sniper with a sling. |
| E7 | Elite heavy soldiers | Stand still in a spot; wide swings; block a lot; need counters; heavy | **Steel warden** [`orc_brute`]: heavy and slow, guards one place. |
| E8 | Templar knights (named 60 in a flag set) | Stand at a spot; wait for you; strong attacks; heavy | **Hollow knight** [`haunted_armour`]: stand still until you pass within 6 m (memory). |
| E9 | Informers and fellow assassins | Wait at a given point; give a job on contact | **Roof informant** [`s_ninja`]: sits at a lookout and gives a task. |
| E10 | Merchants and market sellers | Stand at stalls; no AI beyond idle | **Stallkeeper** [`s_chef`]: idle. |
| E11 | Horse | Rideable by you; the walking sim lacks mounts | **Pack hound** [`wolf`] ridden (new model: tall pony). |
| E12 | Guards at gates | Fixed; check you when you are high profile; chase | **Gate sentry** [`robot_guard`, retinted]: fixed post, challenge. |
| B1-B9 | Nine targets: each a notable figure in a set place with a guard group and one trait (a speech, a walled hide, a patrol) | Each is unaware until the assassination; once you strike or are seen they flee or fight; a final duel in the last case; medium-heavy health | **Nine marks**: each one a new character (e.g. `s_gent`, `s_queen`, `s_cowboy`, `s_knight`, `s_worker`, `s_punk`, `s_rocker`, `s_gamer`, `s_gremlin`), each with a set place and a set guard group; duelists use `h_swordsman` and `h_fighter`. |
| B10 | The final duel with the order's leader | Strong counters and combos, a real fight; heavy | **Grand fencer** [`h_swordsman`, retinted gold]: a counter-heavy duelist. |

Behaviour patterns (for the building agent):
1. Idle crowd route; 2. Flee on danger; 3. Patrol with sight cone; 4. Alert to chase; 5. Lose track after a chase; 6. Archer on roof;
7. Counter-blocker (blocks if you attack while it watches); 8. Guard group that surrounds; 9. Mark who flees when alerted;
10. Mark who fights in duel; 11. Contact NPC with job; 12. Pickpocket target that notices theft; 13. Eavesdrop pair (two NPCs talking, you listen within 5 m (memory)); 14. Interrogation target that is stationary; 15. Merchants; 16. Mounts; 17. Gate sentries; 18. Heavy elite; 19. Knights who wait; 20. Bench sitters (a blend point).

## 6. Goals and achievements

- **Goal**: kill the nine marks, restore the order's trust, unlock the final truth.
- **Lose**: sync bar empties (replay the section).
- Achievement kinds: first kill, first counter, 100 counters (an achievement list mentions "100 counter attacks"), first hide, first leap of faith, all viewpoints in one city, all flags in one city (Acre Templar flags 33, memory-checked by search), all flags, all Templars, kill with the hidden blade, a kill without alert, escape a chase, an investigation of each type, pickpocket success, eavesdrop success, the full health bar at the end, no deaths in a memory, a crowd blend, a rooftop run across a district, finish the game.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The hero, his order, the mentor, the nine marks, the order of knights | A new character and order; nine marks as in section 5 |
| The three real cities, the headquarters town | Three invented cities with new names |
| The frame story (a person strapped to a machine) | A different frame: a person replaying a record in a sleep tank (own story) |
| The real religious setting and historical events | A neutral invented one (no real people or faiths) |
| The hidden blade and the order's symbols | A different silent weapon and different sign |
| The music and voice | Our own; none copied |
| The specific cities' layout, tower positions, mission chains | Counts and style only |
| The assassination target list | New characters; only the count (9) remains |

Not-allowed list for a building agent: no original character, group, city, tower, mission or music; no real people or religions; no copy of city maps.

## 8. Match against what we already have

**Read first:** the base is the **walking sim** (third person) for fixed levels and movement, and the **block sandbox** for AI, combat and health. Neither has free climbing, crowds, stealth, locking on or a hide mechanic. This game needs a new base.

### Mechanics

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person camera | walking sim follow camera | 50 | Add free orbit |
| M2 Eagle Vision | none | 5 | Highlight shader pass |
| M3 Viewpoint reveal | none (notables in worldgen) | 15 | Reveal markers on map |
| M4 Free climbing | `climb` for creatures; ladders for player | 15 | Wall climb for the player |
| M5 Rooftop run and jump | walk and jump | 40 | Add leaps and beams |
| M6 Crowd blending | none | 5 | Zone rule: blend near groups |
| M7 Horse travel | none (`rideable` is a flag only) | 5 | Mount |
| M8 Stances low/high | none | 0 | Stance toggle |
| M9 Strong attack and combo | single swing | 20 | Charge and chain |
| M10 Counter | none | 0 | Timed reply |
| M11 Grab, throw, dodge, defence break | none | 0 | New moves |
| M12 Weapons | items with `dmg` | 40 | Data |
| M13 Hidden blade kill | none | 10 | Silent kill state |
| M14 Pursuit and hide | none | 5 | Alert state and hide spots |
| M15 Sync bar as health | sandbox health 20 | 60 | Different bar, refill rule |
| M16 Flags and collectibles | pickups | 50 | Counts and map |
| M17 Investigations (4 kinds) | none | 5 | Mini-tasks |
| M18 Guard suspicion by action | none | 5 | Suspicion rule |
| M19 Districts and cities | worldgen notables | 15 | Hand built levels |
| M20 Auto save | sandbox save | 45 | Add to walking sim |
| M21 Map and objective icons | compass only | 15 | Map |
| M22 Day cycle | sandbox day | 60 | Optional |
| M23 Achievements | `achievements.cpp` | 70 | Data |

### AI things

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Citizens on routes | villager strolls | 40 | Route walk |
| E2 Scholar clusters | none | 15 | Group stand |
| E3 Loafers | passive wander | 40 | Stationary |
| E4 Vigilantes | hostile | 35 | Stopper |
| E5 Guard patrol | hostile chase | 30 | Patrol and suspicion |
| E6 Roof archers | `skeleton_warrior` ranged | 50 | Fixed roof spot |
| E7 Elites | hostile data attacks | 45 | Block rule |
| E8 Waiting knights | neutral/hostile | 40 | Wake radius |
| E9 Informers | villager | 20 | Talk |
| E10 Merchants | villager trading | 45 | List |
| E11 Mount | none | 5 | Mount |
| E12 Gate sentries | hostile | 40 | Challenge |
| B1-B9 Marks | boss code | 25 | Per-mark set |
| B10 Duel | boss slam and volley | 30 | Counter fight |

### Features and layout

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Three cities of districts | fixed level of `items` | 15 | Hand-built |
| F2 Lookouts | none | 10 | Tower pieces (`watchtower`) |
| F3 Nine targets with investigations | none | 10 | Mission list |
| F4 Safe houses and hubs | village huts | 25 | Level pieces |
| F5 Open kingdom | endless smooth world | 50 | Reuse |
| F6 Medieval look | models: houses, towers, walls | 70 | Pieces exist |
| F7 Frame story overlay | none | 10 | Glitch effect |

Counts: mechanics 23, AI things 14, features 7 = 44 rows. At 80 or more: 0 of 44 (0%).

## 9. To build (everything under 80)

Code:
1. **Player wall climbing and rooftop movement** (M4, M5, M3, F2).
2. **Stance combat: counter, strong attack, grab, dodge** (M8-M11, E7, B10).
3. **Stealth: suspicion, pursuit, hide spots, crowd blend** (M6, M14, M18, E5, E8).
4. **Crowd routes** (E1-E3, E10).
5. **Mission set: investigations and nine marks** (M17, B1-B9, F3).
6. Eagle Vision pass, map (M2, M21), mount (M7, E11).

Model / art:
- Nine new mark characters; a pony; a dark-hilted silent blade.
- picture wanted: a roofline of three districts, for the level builder.

## 10. Not verified

- Looked up: Wikipedia (9 targets, 3 cities, 4 investigation types, one sync bar, eagle vision), gamepressure.com (stances, counter, combo, haystack leap), search summaries (flags totals and per-city counts, hide spots), tvtropes appeared in results but was not used.
- Still from memory: memory block count (memory), weapon count (memory), guard sight range (memory), district count per city (memory), run length (memory), save rule (memory), the "up to 10 sync segments" (memory), the number of investigations needed to unlock a kill (memory), the eavesdrop distance (memory).
- Flag counts (420 total, 60 Templars, Masyaf 20, Acre 33) came from search summaries, one source each, unconfirmed.
- Read in our project: only `WHAT_WE_HAVE.md`.
- Owner decision flag: the hidden-blade "unseen kill, then flee" loop is the game's trademark; kept as mechanics with a different weapon and sign.
- No page text addressed me.
