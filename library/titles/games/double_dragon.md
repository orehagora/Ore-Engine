# Breakdown: Double Dragon (1987 arcade, single player or two-player co-op; a second player would be AI)

Facts came from Wikipedia (game page and series page, first 100,000 characters of the game page) and web search summaries (Giant Bomb, TV Tropes and others). Hardcore Gaming 101 was down; StrategyWiki and GameFAQs refuse automated reads. Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only. Home-port features (NES level-up, no co-op) are left out.

## 1. Core idea

A side-scrolling street brawler. One or two brothers walk right along a shallow strip, beating up gang members who arrive in small groups, grabbing dropped weapons, and facing a big boss at the end of each mission. You move in four directions but face only left or right. Each player has a life gauge, a few lives and a time limit per stage. The partner can grab an enemy from behind so you hit him freely. At the very end two players must fight each other. Cannot be removed: the shallow strip, punch/kick/jump with combined moves, weapons knocked out of enemy hands, a boss per mission, the time limit, falling into holes costing a life, a co-op partner who can also turn on you.

## 2. Mechanics

### View and movement
- **Side view, shallow strip**: move in four directions, face left or right only (Wikipedia, series page).
- **Scrolling**: missions 1-3 form one long scrolling map; mission 4 is a separate map inside a building with traps (Wikipedia).
- **Boss cue**: the background music changes when a boss is near; when he falls, remaining underlings retreat and the player walks on automatically (Wikipedia).
- **Screen lock**: the arcade holds you until the screen is clear (memory).
- **Pits and spikes**: falling off the bottom, into a hole or river, or onto spikes costs a life (Wikipedia).

### Combat
- **Controls**: joystick plus three buttons: kick, jump, punch; used alone or together (Wikipedia).
- **Moves**: basic punches and kicks, throws and elbow strikes (Wikipedia). Others commonly named: jump kick, backwards kick, hair grab, head butt (search summary; a home-port source, so unconfirmed for the arcade, memory).
- **Combo**: a punch chain ending in a knockdown; length: (memory).
- **Elbow on a fallen foe**: lets the player keep hitting a downed enemy while stepping sideways, with no counter (Wikipedia, series page).
- **Grab from behind**: one player holds an enemy so the partner attacks unimpeded; some enemies do this to players too (Wikipedia).
- **Weapon knock-off**: weapons can be knocked out of enemy hands and used (Wikipedia). Weapons: baseball bat, whip, throwing knives, dynamite (Wikipedia); rocks, oil drums and boxes lying around can be lifted and thrown (Wikipedia).
- **Damage values**: per weapon and per move: (memory).
- **Knockdown**: strong hits drop an enemy; he gets up after a beat (memory).

### Flow and score
- **Life gauge**: drops with each hit; zero costs a life (Wikipedia). Size: (memory).
- **Lives**: a set number of extra lives (Wikipedia); the number: (memory), 3 (memory).
- **Time limit**: per stage; running out costs a life (Wikipedia). Seconds: (memory).
- **Continues**: a credit lets you resume at the same spot (memory).
- **Two-player rules**: both play at once; if both reach the end, they fight each other; both gauges refill, extra lives are cleared, and the timer resets (Wikipedia). If a lone player or one player beats the leader, the game ends there.
- **Friendly fire**: players can hit each other during play (memory); the source describes only the grab and the final duel.
- **Score**: points per hit and kill, bonus at stage end (memory). Extra life thresholds: (memory).
- **UI**: two life gauges, lives, score, timer at the top (memory). No saving.

## 3. Themes and features

- Urban gang-war revenge story with a rescue of a kidnapped woman and a gang leader armed with a machine gun (Wikipedia); no names here.
- Settings, kinds only: city slum, factory, forest, a fortress hideout with traps.
- Tone: gritty, 1980s martial-arts movie, with punchy sounds and a driving beat.
- Modes: one-player or two-player story; final duel at the end for two (Wikipedia).
- Difficulty: fixed; later enemies hit harder (memory).

## 4. Level layout and count

- 4 missions (Wikipedia). Missions 1-3 are one continuous scroll with a boss at the end of each; mission 4 is a separate indoor map ending in the main hall (Wikipedia).
- Layout style: a left-to-right strip about one screen tall, with enemy groups entering from the right and left; sets of hazards (pits, rivers, spikes, conveyor-like platforms) appear from mission 2 on (Wikipedia mentions holes, rivers and spikes; conveyor: memory).
- Building blocks: street with oil drums and crates, factory floor with conveyors and gaps, forest with cliffs and bridges, trap rooms with spikes and moving walls (memory).
- Progression: fixed order, boss gate, no choices.
- Mission lengths: 4-6 minutes each (memory); full run: about 15 minutes (memory).
- Never copied: any specific mission's layout or enemy placement.

## 5. Everything with AI

Basic enemy loop: walk to your strip row, stop at arm's length, attack on a cooldown, back off after a few hits. Per-enemy health numbers were not found (memory throughout).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Basic thug (vest, tank top) | Walks in from either edge; punches and kicks; carries a bat, dynamite or throwing knives; low health, 3-4 hits (memory) | **Alley goblins** [`goblin`] |
| E2 | Tougher thug (shirtless) | Same moves; uses heavy objects (oil drum, rock, box) as well; more health (Wikipedia) | **Orc rowdies** [`orc_brute`, smaller scale] |
| E3 | Whip woman | Long lash; sometimes unarmed; drops her whip on death (Wikipedia) | **Whip-tail imps** [`imp`] |
| E4 | Strongman sub-boss (bald, big) | Tosses the player into the air; throws heavy objects; very high health (Wikipedia) | **Ogre brutes** [`armoured_ogre`] |
| E5 | Mission 1 boss (bearded strongman) | Slightly stronger than E4; same toss and throw moves (Wikipedia) | **Stone golem** [`stone_golem`] |
| E6 | Mission 2 boss (martial artist) | Fast kicks; a head-swap of another fighter; reappears as a normal enemy in the last two missions (Wikipedia) | **Shadow hound** [`shadow_hound`] |
| E7 | Mission 3 gate boss (palette swap of E5) | E5's moves but faster walk and attack, so much tougher (Wikipedia) | **Haunted armour** [`haunted_armour`] |
| E8 | Final boss, gang leader | Machine gun: long-range fast shots that deal heavy damage (Wikipedia); one-hit kills in some versions (search summary, memory); fought in the hall | **The Lamp Warden** [`lamplight`] with a spore cannon (flagged) |
| E9 | Second player (partner) | **AI bot**: stays within one screen of the player, picks the nearest enemy, uses combos, grabs from behind when the player is attacking from the front, jumps pits, picks up weapons it walks past; never hits the player until the final duel, where it fights like a normal enemy of full strength | **Partner bot** (new code), model [`h_fighter`] |
| E10 | Enemy waves and spawner | Enemies enter from both edges when a screen locks; counts per area 3-6 (memory) | **Wave script** (new code) |
| E11 | Enemy grab | Some enemies grab the player from behind so another can strike (Wikipedia) | Same, new code on the E1-E4 AI |
| E12 | Item carriers | Crates and barrels hold weapons and food; break in 1-3 hits (memory) | **Crates**, **barrels** [`crate`, `barrel`] |
| E13 | Trap hazards | Spikes, pits, rivers, moving walls: instant kill on contact (Wikipedia for pits, rivers, spikes) | **Spike plate** [`spike_trap`], pits as holes |

Count: 13 rows.
Behaviour-pattern groups: "walk and punch" (E1, E2), "reach" (E3), "heavy thrower" (E4, E5, E7), "fast fighter" (E6), "gun boss" (E8), "bot partner" (E9).

## 6. Goals and achievements

Goal: beat all four missions and the gang leader before lives and time run out; with two players, win the final duel. Lose: all lives gone.

Achievement kinds (our words):
1. First knockdown.
2. Pick up a weapon.
3. Knock a weapon from an enemy's hand.
4. Throw an object at an enemy.
5. Finish mission one.
6. Finish a mission without being hit.
7. Beat a boss with no health lost.
8. Hit a fallen enemy with the elbow without being hit back.
9. Use a grab from behind.
10. Fall in a pit and still win.
11. Beat a mission with five seconds left.
12. Finish the game without a continue.
13. Finish the game on one life.
14. Win the final duel.
15. Break every crate in a mission.
16. Defeat a wave of six unhurt.
17. Beat the leader without using a weapon.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and logo | A new name such as "Twin Fist Alley" (record) |
| The two brothers, their looks, the kidnapped woman, the gang | New pair of heroes [`h_fighter`, `h_swordsman`], a new rescued person and a new gang (record) |
| Every enemy and boss name and look | Section 5 names |
| The four missions, their order and set pieces | Four new missions in the same style: street, factory, wood, fortress |
| Story, cut scenes, ending | A new short story |
| Music, sounds | New music; our own sound ids |
| Weapon list as the original sets it | Generic: bat, whip, knives, bomb; our own models |

Not-allowed list for a building agent:
- hero, enemy, boss and gang names and designs, palette swaps;
- the missions' layouts, order and set pieces;
- music and jingles;
- story and ending;
- the exact weapon and move list as the original sets it.

## 8. Match against what we already have

Base: the walking sim for a locked side camera and flat movement (`mover.lock`, no record uses it); combat code exists only in the block sandbox, first person. No brawler exists.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side view, shallow strip | `cam.offset` side, `mover.lock` | 35 | Lock axis loosely, depth range |
| M2 Scroll lock and boss cue | gates, goal | 20 | Locked arena rule |
| M3 Pits, rivers, spikes kill | fall out of world; `harms` | 25 | Kill zones |
| M4 Punch, kick, jump buttons | one swing, jump 1 m | 25 | Attack states |
| M5 Combo chain | one swing kind | 20 | Chain of three |
| M6 Throws and grabs from behind | none | 0 | Hold and throw |
| M7 Elbow on a fallen foe | none | 0 | Fallen-target hit |
| M8 Knockdown and rise | creature flinch, die states | 25 | Fall and rise clips |
| M9 Weapon pickup, knock-off | item `dmg`, tool wear | 40 | Held weapons with wear |
| M10 Throw heavy objects (rocks, drums, boxes) | none; bow arrows only | 15 | Throw state |
| M11 Dynamite and thrown knives | bow arrows, burst arrow | 40 | Timed bomb, blade |
| M12 Life gauge | player health 20 | 55 | Bar re-layout |
| M13 Lives and continues | none | 5 | Counter, credit |
| M14 Per-stage timer | none | 10 | Text label timer |
| M15 Two-player co-op | one body | 5 | Bot partner |
| M16 Friendly fire and final duel | none | 0 | Two-body damage rule |
| M17 Score and extra lives | counters | 10 | Score label |
| M18 HUD with two gauges | sandbox HUD bars | 40 | Re-layout |
| M19 Pause | pause menu | 80 | Works |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Alley goblins | `goblin`; hostile | 40 | Strip-row alignment is new |
| E2 Orc rowdies | `orc_brute`; hostile | 40 | Object use new |
| E3 Whip-tail imps | `imp`; data attacks | 40 | Long reach lash |
| E4 Ogre brutes | `armoured_ogre` | 45 | Toss move new |
| E5 Stone golem boss | `stone_golem`; data attacks | 40 | Toss and throw |
| E6 Shadow hound boss | `shadow_hound`; packs | 40 | Fast kicks |
| E7 Haunted armour boss | `haunted_armour` | 40 | Faster variant |
| E8 Lamp Warden | `lamplight`, ranged AI | 35 | Gun pattern, one-hit rule |
| E9 Partner bot | sandbox bot structure | 15 | New brawler bot |
| E10 Wave script | sandbox spawn pool | 30 | Placed waves |
| E11 Enemy grab | none | 0 | Grab state |
| E12 Crates, barrels | `crate`, `barrel` models | 70 | Break and drop |
| E13 Trap hazards | `spike_trap` model, `harms` | 60 | Instant-kill zone |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 4 missions, one long map | level chain, fixed level | 35 | One record plus a hideout record |
| F2 Locked-arena layout | fixed level of items | 35 | Arena rule |
| F3 Hazard dressing (pits, spikes) | level pieces | 50 | Place pits and plates |
| F4 Hero bodies | `h_fighter`, `h_swordsman` | 85 | Use as is |
| F5 TV picture fit | 276 x 191 | 85 | Fits |
| F6 Sound | swing, hit light/heavy, hurt, enemy_die, boss_roar | 65 | Music new |
| F7 Achievements | data lists | 50 | Combo, throw counters |
| F8 Auto-player | sandbox bot only | 5 | New brawler bot |
| F9 Story scenes | none | 0 | Small 2D scenes |

Counts: mechanics 19 + AI 13 + features 9 = 41 rows. At 80 or more: 3 of 41 (7%): M19 pause, F4 hero bodies, F5 picture fit.

## 9. To build (everything under 80)

### Code
1. Strip brawler core: strip movement, locked screens, hit boxes, combo, grab, throw, knockdown, elbow on fallen, kill zones: lifts M1-M8, M3, E1-E7, E11, E13.
2. Held weapons, thrown objects, bombs, crate loot: M9-M11, E12.
3. Life gauge, lives, timer, score, continues, HUD: M12-M14, M17, M18.
4. Boss scripts: toss and throw, fast kicker, gun boss: E4-E8.
5. Partner bot, two-player rules, final duel: E9, M15, M16.
6. Wave script and chained mission records: E10, F1, F2.

### Model / art
- Hero combat clips: punch, kick, throw, elbow, hurt, fall, rise (none exist).
- Four mission dressings with pits, spikes, conveyors, traps.
- Lamp Warden gun look.
- Original music, impact sounds.
- picture wanted: a side-view mission frame at 276 x 191 with two heroes, three enemies and two gauges.

## 10. Not verified

- Looked up: Wikipedia game page (enemy roster and what each does, moves, weapons and objects, four missions, boss cues, two-player rules and final duel, lives and time rules, port differences) and series page (strip movement, elbow on a fallen foe, development); web search summaries (additional moves: sourced from a home port, so unconfirmed). Hardcore Gaming 101 was offline.
- Still from memory: starting lives, life gauge size, time per stage, enemy health and hit counts, damage values, combo length, weapon damage, score and extra life rules, run length, mission lengths, enemy counts per area, friendly fire rule, continue rule, UI layout, screen lock rule, hazard types beyond pits, rivers and spikes.
- Edition: the arcade game only. NES level-up system, alternating two-player and a different second boss belong to home ports and are left out.
- Flag for the owner: the final boss's machine gun is the game's signature; mechanics kept, look and name changed.
- Scores from WHAT_WE_HAVE only; `mover.lock` side view is untested per that file.
