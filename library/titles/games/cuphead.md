# Breakdown: Cuphead (2017 base game; a second player would be AI)

Facts came from Wikipedia (Cuphead) and search summaries of review and walkthrough pages (Prima, TrueAchievements, a review count of run-and-gun levels). Exact hit-point, card and weapon data pages were not reachable, so those are marked "(memory)".
Edition: the 2017 base game only. Excluded because they are the 2022 expansion: the third playable character, her double jump and parry-dodge, new weapons, new charms, the extra island and its bosses.

## 1. Core idea

A hard side-view shooter where every boss is a multi-phase pattern puzzle. The player has a tiny health pool (a handful of hits, no healing), a gun that is always firing, a dash and a jump. Pink objects can be bounced off (parry) to fill a meter that pays for a stronger shot or a super. Death is cheap (infinite tries, same fight restarts) and each defeat teaches the pattern. Run-and-gun levels between bosses earn the coins that buy new guns and charms. Cannot be removed: tiny health pool, dodge-and-shoot loop, pattern-based phased bosses, parry, and a screen-filling cartoon look.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| M1 | Side-on 2D camera | The fight sits on one screen; run-and-gun levels scroll left to right with a few vertical areas. |
| M2 | Run | Fixed run speed on the ground; no acceleration curve (memory). |
| M3 | Jump | Variable height by hold time; jump again over a short gap in a dash (memory); no double jump in the base game. |
| M4 | Dash | A short horizontal burst with brief invulnerability to hits (memory), usable in the air; the air dash is one per jump (memory). |
| M5 | Duck and lock | Duck to shrink the hitbox; lock-in-place to aim without moving. |
| M6 | Aim 8 directions | Fire in eight directions while locked or moving. |
| M7 | Auto-fire | Hold to shoot a stream; the shot is a thin bullet that can be knocked back by the target. |
| M8 | Weapons | Several shot kinds (memory): a quick stream, a wide spread, a homing, a lobbed arc, a piercing charge, a looping orbit; each with a per-shot damage and a reach. Two can be equipped; swap in a fight. |
| M9 | Parry | Press jump near a pink object to bounce, adds to the meter and a brief lift; some enemies and bullets are pink. |
| M10 | Super meter | 5 cards (confirmed); a stronger version of the equipped shot costs 1 card; a super art needs the full meter (confirmed). Filled by hitting and by parrying (memory). |
| M11 | Super arts | 3 in the base game, one earned in each of the first three worlds (confirmed). Each is a long, harmless-for-the-user effect (invincible cutscene, a beam, an assist); effects from memory. |
| M12 | Hit points | A small pool, about 3 (memory), no regeneration; at zero the fight ends; a brief invulnerability after a hit. |
| M13 | Charms | Equip one at a time (memory); kinds: extra health, a parry that also grants a dodge, damage up, a longer dash, a smoke bomb dash, a super that starts fuller. |
| M14 | Coins and shop | Coins hidden in run-and-gun levels (confirmed as their main source) buy guns and charms from a shopkeeper (confirmed). |
| M15 | Boss fights | One screen, 2-4 phases, health bar hidden; each phase has a pattern of attacks and a transformation; ends on a knockout. |
| M16 | Run-and-gun levels | 6 in the base game (confirmed by a review count); small enemies, platforms, a mini-boss at the end; coins and parry spots. |
| M17 | Difficulty modes | 3 per boss: simple, regular, expert (confirmed); the last two bosses lack simple; beating regular unlocks expert (confirmed). |
| M18 | Grades | A rank per run from time, hits taken, parries and super use (memory); earned for each boss and level. |
| M19 | Infinite lives | A loss restarts the fight at once; equipment is kept (confirmed). |
| M20 | Co-op | Two players locally (confirmed); a fallen player becomes a ghost who can be revived by a parry on the ghost (memory); the boss gains health in co-op (memory). |
| M21 | Overworld | A walkable map of islands with boss doors, shops and secret pickups; no combat. |
| M22 | Mausoleum fights | 3 side fights, each a parry-only challenge to unlock a super (memory; the super arts are linked to these; not the same as the "first three worlds" line, so unsure). |
| M23 | Final boss | A last fight against the devil in 3 phases (confirmed). |
| M24 | Cartoon look | 1930s rubber-hose animation, grainy film, mono sound. The look is the brand, see section 7. |

## 3. Themes and features

- A world of 1930s cartoon plain, funfair, city, casino, mountain and a hell; the tone is mischievous, lethal and comic.
- 3 main islands plus a final island and the casino-themed finale (the review notes isle 3 unlocks a final hell zone with nine casino mini-bosses and a dice-headed boss).
- 4 worlds (confirmed): each has its own bosses and run-and-gun levels.
- Modes: single player, 2-player local co-op, three difficulties.
- Collectables: coins, charms, weapons, grades.

## 4. Level layout and count

- Boss count: about 19 (one source; the planned figure was 30+, confirmed as the development plan), 25 total encounters including run-and-gun and mausoleum fights (memory).
- 6 run-and-gun levels, 4 islands (3 + a finale). Each boss arena is one screen; each run-and-gun is 1-3 minutes (memory).
- Progression: overworld doors open as bosses are beaten; later islands open after islands before; no gating by stats, only by player skill.
- A boss fight is 1-4 minutes (memory). Whole game: 4-8 hours for a first win (memory).
- Layout rules only: a boss arena is a flat or a few platforms; a run-and-gun level is a horizontal strip.

## 5. Everything with AI

A second player is a bot. All bosses have a 2D pattern of 2-4 phases; each pattern below is kept exactly, shape and name are ours. Health class: light = dies to 2-6 hits (run-and-gun enemies); heavy = a long bar split between phases (bosses). Pink = parryable.

### Second player and helper

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Player 2 (the second cup) as AI | Mirrors player 1 within 4 m; shoots the boss from a flank; dashes through a telegraphed attack; parries pink objects when near; a downed ghost waits for a parry from the human; skill setting 1-3 sets reaction 0.6-0.15 s and parry accuracy. | **Companion mug** (new model: a stout ceramic mug-person, other tint; not `s_robot`) |
| E2 | Shopkeeper | Stands, sells; no behaviour. | **Peddler** [`h_trainer`-style: new model, rotund merchant] |

### Run-and-gun enemies, grouped

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E3 | Walkers (flowers, mushrooms, bugs) | Walk toward the player on a ledge; one burst of an arc shot; light. | **Stompers** [`mushroom_walker`] |
| E4 | Hoppers | Jump in a fixed arc each 1.2 s (memory) onto where the player was. | **Hoppers** [`bird`: flightless] |
| E5 | Flyers (birds, bees) | Fly in a sine wave from the right edge; drop a shot or a bomb; light. | **Wave flyers** [`wasp_swarm`] |
| E6 | Turrets | Fixed; fire at the player every 2 s in 1 or 3 directions. | **Plate guns** [`turret`] |
| E7 | Chasers (rolling things) | Roll along the floor from one side at speed; never turn. | **Rollers** [`spore_puff`] |
| E8 | Ambush plants | Rise from the floor when the player is within 3 m; strike once; retract. | **Snap sprouts** [`carnivorous_plant`] |
| E9 | Drop bombs | Fall from the top at a set interval; explode on contact. | **Drop pods** [`hover_mine`] |
| E10 | Mid-boss of a run-and-gun | A bigger walker with a 3-pattern loop and a health bar; heavy. | **Lumber chief** [`stone_golem`] |

### Boss pattern kinds (each of the 19 fights is covered by at least one)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Stationary giant with a fan of bullets | Sits at screen edge; fires a spread of 5-7 bullets every 3 s (memory); phase 2 adds a sweeping beam. | **Gazer tower** [`floating_eye`, scaled] |
| B2 | Boss that chases along the ground | Charges the player's side; stops and changes direction at the wall; phase change adds a jump. | **Dust mauler** [`boar`, large] |
| B3 | Boss that flies in laps | Circles the arena in a figure of eight; drops bombs at each turn; a lower pass in phase 2. | **Cloud rider** [`bat`, large] |
| B4 | Boss that rises through platform tiers | Fixes on a platform; a vertical column of shots; platforms rise and fall. | **Tide drum** (new model: a tall drum-turret on rails) |
| B5 | Pink projectile boss | Every third bullet is pink so the player must parry it; heavy health. | **Rubber caster** [`ice_elemental`] |
| B6 | Boss with summoned minions | Throws a minion every 5 s that bounce around and can be killed; phase 2 summons in pairs. | **Pod mother** [`spider_queen`] |
| B7 | Boss that shrinks the arena | Moving walls close in; platforms narrow in phase 2. | **Squeeze hall** (new model: two grinding stone doors) |
| B8 | Boss with a rotating weak spot | Only its face takes damage; the face moves round the body every 4 s. | **Turning idol** [`idol_head`] |
| B9 | Boss that fires a laser line | Aims for 1 s then a beam across the floor; the jump over it. | **Beam eye** [`security_drone`] |
| B10 | Boss that transforms every phase | A fresh body and pattern each time; a big flash between. | **Shift beast** (new model: rock into crystal into storm) |
| B11 | Two-boss duo | Two parts alternate attacks; killing one makes the other faster. | **Twin hounds** [`wolf` x2] |
| B12 | Rhythm boss | Attacks follow a regular beat (about 90 bpm, memory); each hit on the beat. | **Metronome frog** [`slime`] |
| B13 | Boss on a moving vehicle | A rolling stage; the arena scrolls sideways. | **Rail wagon** [`mine_cart_rail`+`cart`] |
| B14 | Boss that uses falling hazards | Drops spiked objects from the top at fixed columns in a pattern. | **Rock dropper** [`gargoyle`] |
| B15 | Boss with gambling-style pick | Random choice of 1-of-3 patterns per round shown by a card; rest is fixed. | **Card dealer** [`s_gent`-style: new model, tall bowler hat dealer] |
| B16 | Boss with a bullet hell finale | Dense slow bullets with a safe gap; dash through. | **Storm bloom** [`jellyfish`] |
| B17 | Boss that swallows and spits | Eats the player's pink orb or minion and shoots it back. | **Gulp pit** [`snapping_clam`] |
| B18 | Underwater or tilted boss | Gravity and arena feel change (swimming up). | **Brine jelly** [`crab`] |
| B19 | Boss that mimics the player | Copies the player's dashes with a delay of 1 s; must be baited. | **Echo sprite** [`ghost`] |
| B20 | Boss with spreading ground fire | A trail of flames that stay for 4 s; arena shrinks. | **Cinder worm** [`sand_worm`] |
| B21 | Boss that teleports | Blinks to the opposite side 1 s after a hit group. | **Hush imp** [`imp`] |
| B22 | Final devil-class boss, 3 phases | Phase 1 summons and parries; phase 2 spawns tendril floors; phase 3 is a fast chase with a big bullet wall. | **Horned duke** [`dragon_red`-like: new model, tall horned lord; avoid devil look] |

## 6. Goals and achievements

- Win: beat the last boss; lose a single fight: hit points reach zero, the fight restarts at once.
- Long goals: all grades, expert bosses, all coins, all charms, all weapons.
- Achievement kinds (own words): beat the first boss; first parry; 10 parries in one fight; beat a boss on regular; beat a boss on expert; beat a boss without taking damage; finish a run-and-gun without a hit; collect all coins in one level; use a super; use all three super arts; buy a gun; buy all guns; equip a charm; beat the finale; beat a boss in co-op; beat a boss with the second player as a bot; beat a run-and-gun level in under a time; get a top grade; beat all bosses on simple; beat all bosses on expert.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Cuphead, Mugman, the Elder Kettle, the Devil, King Dice, Porkrind, the Inkwell Isles | Our mug-people, an invented realm, our own villain and shopkeeper |
| Every boss (Goopy Le Grande, Hilda Berg, Cagney Carnation, Ribby and Croaks, Djimmi, Baroness Von Bon Bon and the rest) | The pattern replacements in section 5 |
| Every run-and-gun level and the world order | Levels from the rules in section 4 |
| The rubber-hose 1930s look, film grain, the big-band music | Our PS1 look and our own music |
| Super arts, charms, the weapon lineup | New names and effects (data only) |

Not allowed for a building agent: any original boss, level or music; a copy of the rubber-hose style; an exact weapon or charm list.

## 8. Match against what we already have

Base it would run on: the **walking sim** with `cam.offset` set to the side and `mover.lock` "x" or "z" (the only side-scroller route). It has no combat, no health, no shooting and no enemies. The block sandbox has shooting (bow), hostile creatures and a boss HUD, but first-person only. A side-view shooter is mostly new code on either base. The side-scroller route "has no record using it".

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side camera | `cam.offset` + `mover.lock` | 50 | No bounds or look-ahead |
| M2 Run | walking mover | 70 | Speed value |
| M3 Jump | jump 1 m | 65 | Variable height needed |
| M4 Dash | none | 0 | New |
| M5 Duck and lock | none | 0 | New |
| M6 Aim 8 directions | none | 0 | New |
| M7 Auto-fire | bow draw (first person) | 20 | New fire loop |
| M8 Weapons | bow arrow 2-8 dmg | 20 | New shot kinds |
| M9 Parry | none | 0 | New |
| M10 Super meter | xp bar | 10 | HUD pips |
| M11 Super arts | area attack | 20 | Effects |
| M12 Hit points | sandbox health 20 | 25 | Small pool, no regen |
| M13 Charms | none | 0 | Data modifiers |
| M14 Coins and shop | villager barter | 35 | Currency |
| M15 Boss fights | boss bar, dragon phases | 35 | 2D patterns |
| M16 Run-and-gun levels | fixed level, goal | 35 | Enemies in level |
| M17 Difficulty | none | 0 | Setting |
| M18 Grades | achievements | 15 | |
| M19 Infinite lives | wake at bed | 40 | Instant restart |
| M20 Co-op | none | 0 | Bot is player 2 |
| M21 Overworld | endless smooth world | 40 | Hand-made map |
| M22 Mausoleum fights | none | 0 | |
| M23 Final boss | boss code | 25 | |
| M24 Cartoon look | PS1 renderer | 20 | Different look |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Player-2 bot | walking-sim bot | 15 | Fights, parries |
| E2 Peddler | villager | 60 | Trade list |
| E3 Stompers | walking hostile | 60 | 2D |
| E4 Hoppers | slime hop | 60 | |
| E5 Wave flyers | flyer motion | 45 | |
| E6 Plate guns | ranged static creature | 70 | |
| E7 Rollers | none | 15 | |
| E8 Snap sprouts | ambush `looked_at` | 30 | |
| E9 Drop pods | none | 10 | |
| E10 Lumber chief | boss code | 30 | |
| B1 Gazer tower | ranged volley | 50 | Fan shot |
| B2 Dust mauler | hostile chase | 55 | Charge |
| B3 Cloud rider | dragon circle | 35 | |
| B4 Tide drum | none | 10 | |
| B5 Rubber caster | none | 10 | Pink |
| B6 Pod mother | none | 15 | Spawn |
| B7 Squeeze hall | none | 0 | |
| B8 Turning idol | none | 5 | |
| B9 Beam eye | ranged | 30 | Beam |
| B10 Shift beast | none | 5 | |
| B11 Twin hounds | pack | 40 | |
| B12 Metronome frog | none | 5 | |
| B13 Rail wagon | none | 0 | |
| B14 Rock dropper | none | 10 | |
| B15 Card dealer | none | 5 | |
| B16 Storm bloom | volley | 25 | |
| B17 Gulp pit | none | 5 | |
| B18 Brine jelly | none | 5 | |
| B19 Echo sprite | none | 5 | |
| B20 Cinder worm | none | 5 | |
| B21 Hush imp | teleport when hit | 60 | |
| B22 Horned duke | dragon | 25 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One-screen boss arena | level editor | 55 | Hand-built |
| F2 6 run-and-gun levels | level chain | 45 | |
| F3 4 islands overworld | fixed level | 40 | |
| F4 Difficulty tiers | none | 0 | |
| F5 Shop | village trades | 50 | |
| F6 Co-op | none | 0 | |
| F7 Cup-person models | `h_critter`, `h_mascot` | 60 | Retint |
| F8 Boss models | list above | 55 | |
| F9 Sound | sounds.json | 60 | |
| F10 HUD pips and cards | hearts, hotbar | 30 | |

Counts: mechanics 24 rows, AI 32 rows (E1-E10, B1-B22), features 10 rows. Total 66. At 80 or more: 0 of 66 (0%).

## 9. To build (everything under 80)

Code:
1. Shooting for the player in 2D: auto-fire, 8-way aim, lock, weapon kinds, damage and knockback (M6, M7, M8; lifts all enemy and boss rows).
2. Side-scroller base: camera with bounds, locked axis, small health pool, instant restart (M1, M3, M12, M19).
3. Dash, duck and parry plus a meter and super art (M4, M5, M9, M10, M11).
4. Boss framework: phases, pattern timers, projectile kinds including parryable (M15, B1-B22).
5. Bot partner that dodges, parries and shoots (E1, M20).
6. Run-and-gun enemy kit (E3-E10, M16).
7. Shop, coins, charms, difficulty and grades (M13, M14, M17, M18).
8. Moving arena and scroll bosses (B7, B13).

Model / art:
- 22 boss models (many reuse bases), E2, companion mug, an overworld map set.
- picture wanted: a boss-arena mock in our PS1 style with a clear parry colour.

## 10. Not verified

- Looked up: Wikipedia (Cuphead): 4 worlds, 3 difficulties, 5-card meter, 3 super arts, infinite lives, 2 players, 3-phase final, boss count context (30+ planned); search summaries: 19 bosses, 6 run-and-gun levels, coins and shop, isle structure.
- From memory: hit points (3), dash numbers, charm and weapon list, parry rules, grades, boss attack numbers and phase counts, mausoleum fights, co-op boss health.
- Doubt: the "first three worlds" super statement versus the mausoleum unlocks. Some replacement names reuse generic words only.
- A boss's behaviour is its trademark (rubber-hose look, a wacky gimmick); mechanics kept and looks changed; flagged for the owner.
- Read in our project: `WHAT_WE_HAVE.md` only.
