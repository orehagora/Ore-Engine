# Breakdown: Fight Night Round 3 (2006, single player; the opponent is AI)

Facts came from Wikipedia's article (27 licensed fighters, stamina not shown on a bar, impact punches, open-weight bouts, career aim), a punch guide and a career FAQ on supercheats.com (punch types, haymaker rules, eight stats, 200 creation points, training minigames, weight ladder, status ladder), and search summaries of reviews (right-stick punching, impact punches, rival in career). Most review sites (GameSpot, CheatCC, OutNow, Operation Sports) refused, and the guide pages from GamesRadar and EA returned errors. What is not confirmed is marked "(memory)" beside it and listed in section 10. Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A realistic boxing fight seen from just behind your boxer, one on one, rounds on a clock. You throw every punch with a stick flick (the direction and the length of the movement choose the punch), lean and block with the other controls, and win by points or by knocking the opponent down for the count. There is no stamina bar by default: you read tiredness from how the boxer stands, moves and breathes, and from a face that swells and cuts. A heavy swing that lands can end a fight, but a swing that misses or is blocked costs you the round. Remove stick-flick punching, the knock-down count, or the swelling face and tired body, and this stops being the game.

## 2. Mechanics

Camera and view
- **Ring camera**: behind and above your boxer, looking at the opponent; swings with the clinch and the knockdown replay (memory).
- **Hidden HUD option**: by default, no health or stamina bars; stance, movement and face show the state (Wikipedia).
- **Optional HUD**: bars for health and stamina can be turned on (memory).
- **Knockdown replay camera** slows and circles the hit (memory).
- **First-person "Get in the Ring"** view on one platform (Wikipedia): left out.

Movement
- **Footwork**: step forward, back and sideways around the ring on the left stick; speed from the agility stat (career FAQ).
- **Leaning and head movement**: lean left, right and back to dodge (memory); agility sets how fast the boxer leans (career FAQ).
- **Ring edges and ropes**: you can be backed onto the ropes where movement is limited (memory).
- **Clinch**: both hold on; a referee breaks it (memory).

Combat
- **Punch kinds**: six: jab, straight, hook, cross, uppercut, haymaker (punch guide).
- **Total Punch Control**: the right stick throws every punch; the direction picks the punch, the distance pulled back picks the power (search summary of reviews).
- **Lead and power hand**: hooks come from the lead hand, crosses from the power hand (punch guide).
- **Impact punches**: variations on the haymaker new to this game; one is a stun punch (search summary). The punch guide also names a Flash KO punch that drains an opponent's health to critical.
- **Haymaker**: heavy swing, big damage, slow wind-up, blocked haymaker costs a lot of stamina and does little damage (reviews of the series, from search); a haymaker counter gives an adrenaline boost so you punch with no stamina loss for a while (punch guide).
- **Combos**: a string of punches with a bonus when mixed head and body (memory).
- **Blocking**: a high guard and a body guard by holding a button (memory).
- **Parry**: a timed block that leaves the attacker off balance (search summary of Round 2/3 guides).
- **Counter-punching**: punching as the opponent punches for extra damage (memory).
- **Head and body targets**: hits to the head swell and cut the face; hits to the body drain stamina (memory; chin and body stats in career FAQ).
- **Knockback**: a power uppercut knocks the opponent back (punch guide).

Health, stamina, damage
- **Health**: one health value per boxer; punches reduce it; heart stat speeds recovery (career FAQ).
- **Stamina**: spent by punching and moving, refilled by resting, rate set by the stamina stat (career FAQ).
- **Face damage**: hooks swell the face (punch guide); cuts and swelling grow through the fight and are resisted by the Cuts stat (career FAQ).
- **Cut and swelling repair between rounds**: a minigame lets the cornerman fix them (search summary).
- **Knockdown**: a connected haymaker (or enough health loss) puts the boxer down (punch guide).
- **Get-up count**: a count to 10; you mash or time inputs to rise; the heart stat helps you get up (career FAQ; count of 10 from memory).
- **Technical knockout**: a referee stops a fight after too many knockdowns or a bad cut (memory).
- **Decision by points**: judges score rounds if no knockout (memory).
- **Rounds and clock**: rounds of a few minutes with a one minute break (memory); the number of rounds rises with the bout (memory).

Boxer building and career
- **Create a boxer**: 200 points across eight stats: power, speed, agility, stamina, chin, body, heart, cuts; a single stat cannot start above 30 percent (career FAQ).
- **Training**: three minigames: weightlifting, combo dummy, heavy bag; training in cycles between fights (career FAQ).
- **Trainers**: bought; one for power and one for speed; they keep points in one area (career FAQ).
- **Equipment**: a fight store sells gear that adds percent to stats (career FAQ).
- **Age curve**: ratings begin to decline around age 36 to 37 (career FAQ).
- **Weight ladder**: amateur, then middleweight, light-heavyweight, heavyweight (career FAQ).
- **Status ladder**: amateur, pro, world class, champion, the greatest (career FAQ).
- **Rival**: career has one main rival you face several times (search summary of a review).
- **Contract and sponsor**: sign contracts one at a time, then train, then fight (search summary); sponsored bouts appear (Wikipedia).
- **Open-weight bouts**: any fighter against any in exhibitions (Wikipedia).
- **Roster**: 27 licensed fighters (Wikipedia).
- **Modes**: career, exhibition, online (left out) (Wikipedia: single and multiplayer).
- **Saving**: career saved per profile (memory).

## 3. Themes and features

- Gritty realistic pro boxing, arenas and gyms, a rise from an unknown amateur to the greatest.
- Face and body show wear as the fight goes on.
- Commentary, a referee, a cornerman, crowd noise, an entry walk-in (memory).
- Hip-hop licensed music (memory): cannot be reused.
- Create a boxer with look and stat sliders.
- Rivalries and a story-less career.
- Two-player local bouts.

## 4. Level layout and count

- **One ring** per fight, a 20-foot square with ropes and four corners (memory), set inside an arena style: gym, club, casino hall, stadium (memory). Style only; no copied venue.
- **Count**: career is a ladder of bouts split across the weight classes in section 2; the exact number of career fights is not confirmed (memory: 40 to 60). Exhibitions use any roster pair.
- **Gate**: win a bout to be offered the next contract; a title defence is needed before the next class opens (career FAQ).
- **Pacing**: train, fight, a few weeks pass, repeat; about two fights per year of career age (career FAQ).
- **Run length**: a bout is about 10 to 15 minutes; a career is 15 to 20 hours (memory).

## 5. Everything with AI

Health/damage class: all boxers die in a bout, not in the world; class = how many clean punches to a knockdown: light = 6 to 10, medium = 10 to 16, heavy = 16 and up (memory). The opponent is AI, so every real boxer goes on the redesign list; each opponent keeps the style rules and becomes a different creature in a boxing ring.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Pressure fighter (swarmer) | Walks forward, keeps range short, many hooks, takes shots to land more, tires faster | **Wide crab bruiser** [`crab`] |
| A2 | Out-boxer | Keeps range with jabs and footwork, circles away, wins on points | **Lean hound** [`shadow_hound`] standing tall |
| A3 | Power puncher | Slow, waits for haymakers, big damage per hit, big stamina cost | **Hulking stone bear** [`stone_golem`] |
| A4 | Counter puncher | Blocks and parries, punches back right after your miss | **Mirror ghost** [`ghost`] |
| A5 | Body puncher | Targets the body, drains your stamina first | **Armoured scorpion** [`scorpion`] |
| A6 | Cut hunter | Targets an open cut or swollen eye after the first sign | **Wasp swarm head** [`wasp_swarm`] |
| A7 | Clincher | Ties up when tired or hurt, drags rounds | **Sticky slime** [`slime`] |
| A8 | Southpaw | Mirror stance so your lead hand meets his power hand | **Wolf** [`wolf`] fighting left-handed |
| A9 | Late-round fader | Strong early; stamina drops sharply from the middle rounds | **Fire sprite** [`fire_sprite`] |
| A10 | Chin-weak glass cannon | Hits hard, drops with fewer hits | **Mushroom puff** [`mushroom_walker`] |
| A11 | Iron-chin tank | Takes many hits before going down, slow movement | **Armoured ogre** [`armoured_ogre`] |
| A12 | Sparring partner (training minigame) | Moves slowly, fixed pattern, cannot hurt you | **Training dummy** [`mannequin_torso`] |
| A13 | Rival (repeat opponent) | Gets stats from your progress; learns one habit you rely on and answers it | **Rival yeti** [`yeti`] |
| A14 | Champion final opponent | Highest stats, switches style between rounds | **Chief wyrm** [`wyrm`] |
| A15 | Referee | Counts to 10, breaks clinches, stops a fight on three knockdowns or a bad cut (memory) | **Little imp referee** [`imp`] |
| A16 | Cornerman and cut man | Repairs cuts and swelling in a minigame between rounds | **Pocket goblin** [`goblin`] |
| A17 | Trainer (power and speed) | Menu seller; no fight AI | **Old rat trainer** [`rat`] |
| A18 | Judges | Score each round by landed punches and damage (memory) | **Three perched owls**: new model |
| A19 | Crowd | Reacts with sound; no gameplay effect | Sound only |
| A20 | Open-weight exhibition opponent | The same AI with a size gap in power and speed | any above |

Behaviour patterns grouped: pressure, out-box, power, counter, body-hunt, cut-hunt, clinch, southpaw mirror, fade, glass cannon, tank, passive sparring, rival learns, style switch, referee rules, repair minigame (16 patterns). All opponents also share: guard height choice, stamina-based aggression, a random chance to throw a haymaker when you are stunned, a get-up countdown, and a difficulty setting that changes reaction time (memory).

## 6. Goals and achievements

Win: reach the top of the status ladder (career) or win the exhibition. Lose: lose by knockout, referee stop or points; a career continues after a loss.

Achievement kinds: win by knockout; win a fight without a knockdown; floor an opponent; win from a knockdown; win by points; land a haymaker; land an impact punch; land a counter haymaker; win with no cuts; stop a fight on a cut; beat the rival; win a title; defend a title; move up a weight class; reach each status; max a stat; fill every training minigame record; win an open-weight bout against a bigger boxer; build a boxer from scratch to champion; win a fight with the HUD off; a one-round knockout.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Fight Night Round 3" and logo | Our prompt name (record) |
| The 27 real licensed boxers and their looks | Our creature fighters in section 5; no real person (new models) |
| The publisher brand and any real sponsors, gyms, belts, arenas | Our own brand-free gyms and belts (new level pieces) |
| The rival and story of the career | Our own rival creature `yeti` |
| The licensed music | Our own loops |
| Commentary lines | Our own text lines |
| The exact stat list and training minigame names | Our own names for the same ideas |
| Weight class and status names where a real title body is named | Our generic words |

Not allowed for a building agent: real boxers, real belts or sanctioning body names, brand logos, the licensed songs and commentary.

## 8. Match against what we already have

Base: neither base fits. The sandbox has melee, health, hearts bar, knockback, an AI that fights and a boss bar, but is first person on blocks. The walking sim has a third-person camera but no combat. A boxing ring is one small fixed arena, so a fixed level with sandbox combat moved into it is the route (section 9).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Ring camera | Follow camera | 40 | Fixed look-at over the shoulder |
| M2 HUD hidden or shown | Sandbox HUD | 50 | Bars exist, toggle is data |
| M3 Knockdown replay camera | None | 0 | |
| M4 Footwork | Record `mover` | 50 | Circling the opponent with lock is new |
| M5 Lean and dodge | None | 0 | |
| M6 Ropes | Walls | 40 | Solid boxes |
| M7 Clinch | None | 0 | |
| M8 Six punch kinds | Melee, one swing | 10 | |
| M9 Stick flick punching | Mouse buttons | 5 | No stick input |
| M10 Lead and power hand | None | 0 | |
| M11 Impact punches | None | 0 | |
| M12 Haymaker | Charged bow draw | 25 | Charge concept only |
| M13 Combos | None | 0 | |
| M14 Blocking | None | 0 | |
| M15 Parry | None | 0 | |
| M16 Counter bonus | None | 0 | |
| M17 Head and body targets | Single box | 10 | |
| M18 Knockback | Creature knockback | 70 | Data |
| M19 Health | 20-point health | 70 | |
| M20 Stamina | None | 5 | Hunger drain only |
| M21 Face damage | None | 0 | |
| M22 Cutman minigame | None | 0 | |
| M23 Knockdown | None | 10 | |
| M24 Get-up count | Wake-up after knock out | 25 | Count UI new |
| M25 Referee stop | None | 0 | |
| M26 Points decision | None | 0 | |
| M27 Rounds and clock | None | 0 | |
| M28 Create a boxer | Preset swaps | 30 | |
| M29 Training minigames | None | 0 | |
| M30 Trainers and gear | Items | 20 | |
| M31 Ladders | Level chain | 35 | |
| M32 Rival | None | 0 | |
| M33 Contracts | None | 0 | |
| M34 Aging | None | 0 | |
| M35 Exhibition mode | Menu | 40 | |
| M36 Saving | One slot | 45 | |
| M37 Sound | 54 sounds | 60 | Needs a bell |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Swarmer | Hostile chase | 40 | |
| A2 Out-boxer | Ranged keep-away | 40 | |
| A3 Power puncher | Data attack with windup | 45 | |
| A4 Counter puncher | None | 10 | |
| A5 Body hunter | None | 0 | |
| A6 Cut hunter | None | 0 | |
| A7 Clincher | None | 0 | |
| A8 Southpaw | None | 0 | |
| A9 Fader | None | 0 | |
| A10 Glass cannon | Health and damage data | 70 | |
| A11 Tank | Health data | 70 | |
| A12 Sparring dummy | Static | 60 | |
| A13 Rival learning | None | 0 | |
| A14 Champion style switch | Boss attacks | 30 | |
| A15 Referee | None | 0 | |
| A16 Cornerman | None | 0 | |
| A17 Trainer | Villager trade | 50 | |
| A18 Judges | None | 0 | |
| A19 Crowd | Ambience | 60 | |
| A20 Weight gap | Per-creature data | 70 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One ring | Fixed level with boxes | 50 | `fence_segment` ropes |
| F2 Arena styles | Fixed level pieces | 45 | |
| F3 Weight ladder | `next` chain | 35 | |
| F4 Status ladder | Achievements | 40 | |
| F5 Career gating | Level chain | 30 | |
| F6 27 fighters | Creature list | 35 | New replacement models needed |
| F7 Stat creation | Preset swaps | 25 | |

Counts: mechanics 37, AI 20, features 7 = 64 rows. At 80 or more: 0 = 0%. Several 70s are near.

## 9. To build (everything under 80)

Code
1. **Third-person fixed-arena fight with a lock-on target**: M1, M4, M6, F1, M2.
2. **Punch set, directional input, guard, parry, counters, haymaker**: M8 to M16, A3, A4.
3. **Stamina, face damage and knockdown count**: M17, M20 to M25.
4. **Rounds, clock, judges, referee**: M26, M27, A15, A18.
5. **Boxer AI styles with a rival and champion**: A1 to A14.
6. **Career: stats, training, gear, contracts, ladders**: M28 to M34, F3 to F5, F7.
7. **Cut repair minigame**: M22, A16.

Model / art
- Fighter creatures for A1 to A14, a boxing ring set, gloves and trunks parts. picture wanted: the ring seen from behind one fighter in our PS1 style.

## 10. Not verified

- Looked up: Wikipedia (roster 27, stamina not shown, impact punches, open weights, career aim); two supercheats.com pages (punch kinds, haymaker, adrenaline boost, eight stats, 200 points, 30 percent cap, training minigames, weight ladder, status ladder, age 36 to 37); search summaries of reviews (right-stick punching, parry, cut repair between rounds, rival).
- From memory: rounds length and count, count of 10, referee stop rules, judges, fight count, career length, music genre, ring size, combos, lean and clinch details, difficulty reaction times, save rules.
- Our project: WHAT_WE_HAVE only; no code opened.
- Owner flag: stick-flick punching is the trademark; mechanic kept, input mapped to our own controls.
