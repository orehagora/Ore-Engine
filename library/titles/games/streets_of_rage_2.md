# Breakdown: Streets of Rage 2 (1992 Mega Drive, single player or two-player co-op; a second player would be AI)

Facts came from Wikipedia, a Gaming Pastime review, and web search summaries of StrategyWiki, GameFAQs and Giant Bomb (those sites refuse automated reads; Sega Retro blocked us too). One page (TCRF) held text telling an AI to do unrelated tasks; ignored.
Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A side-scrolling street brawl. One or two heroes walk right through a stage that scrolls screen by screen; knots of thugs walk in from both edges and the heroes punch, kick, throw and jump-kick them down, grab a dropped weapon, break crates for food and points, and finish each stage with a boss. The ground is a shallow strip, so you move up and down as well as left and right and enemies line up with you. Each hero has a health bar, a few lives and a panic move that costs health. Cannot be removed: the shallow-strip side view, waves of weak enemies at both edges, a bar-based health pool, hit and grab combos, pick-up weapons, the strong boss at the end of each stage, and a partner next to you.

## 2. Mechanics

### View and movement
- **Side view, shallow strip**: the camera follows to the right; a stage is a run of screens, each locked until its enemies are beaten, then a "go" arrow appears (memory for the exact lock rule).
- **Walk and run**: walk in four directions on the strip; a double-tap runs (memory).
- **Jump**: straight up or forward; jump attacks in the air (memory).
- **Facing**: left or right only; turns when you press the other way.

### Combat
- **Normal combo**: a short chain of punches or kicks, ending in a finisher that knocks the target down (memory for chain length).
- **Grab and throw**: walk into an enemy to grab; hit while holding to knee, then a throw (memory).
- **Blitz attack**: each hero has one, done by double-tapping a direction then attacking (Wikipedia). It is a dash move, not a panic move.
- **Special attack**: each hero has a panic move that hits all around or does extra damage and costs the hero some health (Wikipedia). It replaced the first game's police-car strike. Cost size: (memory).
- **Hero stats**: power, technique, speed, jump and stamina differ per hero (Gaming Pastime). There are four heroes (Wikipedia names four).
- **Knockdown**: strong hits drop an enemy; he stands up after a beat; boss hits can interrupt your combos (review: bosses are called cheap for this).
- **Hurt and invulnerable**: a short flash after you stand up (memory).
- **Friendly fire**: in two-player co-op a player can hurt the partner (review); a mod turns it off.

### Weapons and pick-ups
- **Held weapons**: knife, kunai (thrown blades), lead pipe, katana; a few from the first game were removed (search summary). Weapons wear out and are lost when dropped too many times (a guide says three; memory-level).
- **Grenades**: can be thrown back if picked up before they go off (review).
- **Breakable objects**: reveal 1-ups, cash bags, gold and food (review). A cash bag is worth 1,000 points; a gold bar 5,000 (search summary). Food heals (amounts: memory).
- **Extra lives**: at score thresholds (review); the thresholds themselves: (memory).

### Flow and score
- **Lives and continues**: 3 starting lives by default, difficulty default Normal (search summary of cheat pages). Continues: 2 by default in one review, 3 in another source; sources differ. A continue uses a credit and resets the score (review).
- **Difficulty**: Easy, Normal, Hard, Hardest by default; a hidden controller code adds Very Easy and Mania and lets lives go up to 9 (search summary).
- **Hidden stage select**: through the same code (search summary).
- **Duel mode**: two humans fight each other on any stage (Wikipedia).
- **Arcade-hardware variant**: money bags instead of 1-ups and no timer (Wikipedia). The home game is the one covered here.
- **Score**: points per hit and kill, bonus bags, stage-end totals (memory).
- **Saving and UI**: no saving; health bar, lives, score and enemy name bar at the top (memory).

## 3. Themes and features

- A gritty city fed up with a crime syndicate; heroes are ex-police and friends; the plot is a rescue and a boss's fall (Wikipedia: one ending, boss defeated and the rescue made).
- Stage themes: downtown streets, a bridge, an amusement park, a stadium, a ship, a jungle, a munitions plant, a stronghold (review). Hazards: exploding pods, grenade throwers.
- Tone: loud, fast, neon-lit with a driving electronic soundtrack.
- Modes: story (1 or 2 players), duel (2 players), options screen.
- Difficulty: five or seven levels as above.

## 4. Level layout and count

- 8 stages (review and Wikipedia-agreeing guide text), each with several areas (review). Rule: a left-to-right corridor about one screen tall, scrolling in screen-sized blocks; the way is blocked until the screen is clear.
- Areas per stage: 3-4 typical (memory), each a locked arena plus a short walk.
- Hazards as building blocks: pits (memory), exploding pods, conveyor strips (memory), moving traps, stage-specific set pieces (a lift, a rolling object).
- Progression: stages one after another, no stage choice (except the hidden select); each ends in a boss; stage 8 has a bodyguard boss then the last boss (search summary).
- Length: about 40 minutes for a full run (memory).
- Gate: lives, continues, the boss at the end of each stage.

## 5. Everything with AI

Every enemy shares one rule: walks to the strip row of the hero, stops at close range and attacks on a cooldown; some wait offscreen, some block, some carry weapons. Per-enemy health numbers were not found (memory throughout; classes only).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Basic street punks (denim, shirtless-with-glasses, mohawk; each palette-swapped into several named variants) | Walk in from either edge; light punches and kicks; low health class; two or three attacks in a row then back off; appear in groups of 2-4 at once (memory) | **Alley goblins** [`goblin`, three tints] |
| E2 | Knife punks | Run across the strip in a charge with a blade, retreat and charge again; low health; drop the knife when killed (memory) | **Skitter rats** [`rat`] that run and bite in a line |
| E3 | Grenade and thrown-weapon thugs | Stand at range and throw a grenade (timed) or throw a blade; move away when the hero closes; low health | **Spore lobbers** [`spore_puff`] that lob a spore pod on a timer |
| E4 | Whip-wielding women | Long reach lash along the row; medium speed; block (memory); low-medium health | **Whip-tail imps** [`imp`] with a long reach tail lash |
| E5 | Blocking brawlers (some can block, per review) | Raise a guard when the hero attacks from the front; open to grabs and throws from behind; medium health | **Shield knights** [`knight_enemy`] guarding to the front |
| E6 | Motorbike riders | Ride in from an edge and ram across the strip; get knocked off; then fight on foot | **Wheel sentries** [`wheel_sentry`] that roll in and ram |
| E7 | Ninja-like fast fighter | Fast dashes, jump flips, short strong combos; medium health; dodges if hit from a hold | **Shadow hounds** [`shadow_hound`] leaping and dodging |
| E8 | Big slow bruisers (wrestler, large brawler) | High health; slow; heavy grab and slam, big knockback; ignore light hits (no flinch on weak hits) | **Ogre brutes** [`armoured_ogre`], [`orc_brute`] |
| E9 | Small bosses (minibosses, stage 1-7 end) | One named fighter per stage end: high health bar shown at the top; can interrupt combos and strike right after a hit (review); two attacks per cycle; reappear later as palette-swapped minibosses (search summary) | Seven **stage guardians**: [`stone_golem`], [`mech_walker`], [`sand_worm`], [`spider_queen`], [`yeti`], [`wyrm`], [`gargoyle`] |
| E10 | Bodyguard boss (stage 8 mid-boss) | Fast tall fighter; chains blitzes and slams; high health | **Hollow champion** [`haunted_armour`] |
| E11 | Final boss | Big health bar; shoots and throws combos; can grab the hero out of attacks; the final fight has a second bar (memory) | **The Lamp Warden** [`lamplight`], new horns and a cloak, flagged |
| E12 | Second player (co-op partner) | Needs an AI hero: stays within about one screen of the player, picks the nearest enemy, uses combos and blitz, jumps off hazards, picks up weapons it walks past, uses the panic move when three or more enemies surround it and health is above half; never hits the player | **Partner bot** (new code), model [`h_fighter`] |
| E13 | Enemy waves and spawner | Enemies spawn from both edges when a screen locks; counts per area: 4-8 (memory); some drop in from above (memory) | **Wave script** (new code, data table per area) |
| E14 | Item breakables | Crates and barrels hold food, bags, 1-ups, weapons; break in 1-3 hits | **Wooden crates**, **barrels** [`crate`, `barrel`] |

Count: 14 rows.

Behaviour-pattern groups for the bigger roster: "walker and brawler" (E1), "charger" (E2, E6), "thrower" (E3), "reach" (E4), "guard" (E5), "dasher" (E7), "slow heavy" (E8), "boss with interrupt" (E9-E11).

## 6. Goals and achievements

Goal: beat all 8 stages, stay alive with the lives and continues given, finish with a high score; lose when every life and continue is used up.

Achievement kinds (our words):
1. Break a first crate.
2. Beat the first stage.
3. Beat a stage without being hit.
4. Beat a boss with no health lost.
5. Win a fight using only the special attack.
6. Use a held weapon to defeat five enemies.
7. Throw an enemy into another.
8. Pick up a gold bar.
9. Earn an extra life.
10. Beat a stage without using a weapon.
11. Win with a partner on the screen the whole run.
12. Reach a score target.
13. Beat the game without a continue.
14. Beat the game on the hardest setting.
15. Beat the game as every hero.
16. Beat the final boss.
17. Defeat a wave of eight without being hit.
18. Throw back a grenade.
19. Win a duel match.
20. Find the hidden stage select.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and logo | New name such as "Cinder Lane Brawl" (record) |
| The four heroes, names, looks, bios | Four new heroes; bodies [`h_fighter`, `h_swordsman`, `h_hunter`, `h_marine`], new names (record) |
| Every enemy, boss and variant name | Section 5 names |
| The 8 stages, their order and set pieces | Eight new stages with the same style (street, bridge, funfair, arena, boat, wood, factory, tower) and our own set pieces |
| Story, ending, cut scenes | A new short story |
| Music, sounds | New music; our own sound ids |
| Special and blitz move names | Our own names; keep mechanics |
| Item and weapon lists (kunai, katana etc.) | Generic: knife, club, pipe, blade; our own models |
| Syndicate and "police car" panic move idea | Our own panic move: a shout shockwave |

Not-allowed list for a building agent:
- hero, enemy and boss names, designs, palette swaps;
- stage layouts, set pieces and order;
- music, jingles, voices;
- story and ending;
- the exact weapon, move and item lists as the original sets them.

## 8. Match against what we already have

Base: the walking sim for the side-scroll camera (`cam.offset` to the side, `mover.lock`); combat code from the block sandbox, which is first person only. Neither base has a side-scrolling brawler, and the sandbox's combat is not reusable in a side view without a move, so mixed scores stay low.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side view that scrolls | `cam.offset` to the side, `mover.lock` (no record uses it) | 35 | Side camera plus a screen lock |
| M2 Shallow strip movement (4 directions, locked) | walking sim movement | 45 | Lock the other axis loosely; depth range |
| M3 Jump and jump attacks | jump 1 m exists | 30 | Attack states while airborne |
| M4 Run | no sprint | 10 | Dash state |
| M5 Combo chain | melee swing, one kind | 20 | Chain of three with timing |
| M6 Grab and throw | none | 0 | Hold and throw states |
| M7 Blitz dash attack | none | 0 | Input double-tap |
| M8 Special attack costing health | area attack (`shape: area`) | 40 | Hero-owned area with a health cost |
| M9 Hero stats per character | creature traits per model | 35 | Per-hero data |
| M10 Knockdown and get up | creature flinch and die states | 25 | Fall and rise clips |
| M11 Held weapons that wear out | tool wear bar, `dmg` per item | 45 | Pick-ups with uses |
| M12 Throwable (blade, grenade) and throw back | bow arrows, bolts (hurt player only) | 25 | Thrown items both ways |
| M13 Breakable crates with loot | block breaking, `drops` | 50 | Crate props with drop tables |
| M14 Health pickup | food use | 50 | Instant-heal pickup |
| M15 Extra life and lives counter | no lives (death bundle only) | 5 | Lives and continue screen |
| M16 Score and score thresholds | stats counters | 10 | Score value on the HUD |
| M17 Difficulty levels | none in the sandbox | 10 | Data multiplier table |
| M18 Friendly fire between players | none | 0 | Two-body damage rules |
| M19 Duel mode | none | 0 | Versus mode |
| M20 Screen lock and "go" arrow | gates found, level goal | 20 | Locked arena rule |
| M21 Hurt flash, invulnerable frames | hurt flash | 40 | Frame counter |
| M22 HUD with bars, lives, enemy bar | sandbox HUD bars, boss bar | 40 | Re-layout for a side game |
| M23 Pause | pause menu | 80 | Works |
| M24 Saving | per-record save | 30 | Not needed; level reached only |
| M25 Continues | CONTINUE menu entry | 20 | Credit counter |
| M26 Hidden codes and stage select | none | 0 | Optional |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Alley goblins | `goblin` model; hostile walk and hit | 40 | Strip-row alignment logic is new |
| E2 Skitter rats | `rat`; hostile | 35 | Charge move is new |
| E3 Spore lobbers | `spore_puff`; ranged AI | 40 | Timed lob; ranged bolts exist |
| E4 Whip-tail imps | `imp`; data attacks | 40 | Long reach data attack |
| E5 Shield knights | `knight_enemy`; armour only | 25 | Front guard rule |
| E6 Wheel sentries | `wheel_sentry`; static motion | 20 | Roll-in ram |
| E7 Shadow hounds | `shadow_hound`; packs | 40 | Dash/dodge |
| E8 Ogre brutes | `armoured_ogre`, `orc_brute`; hostile | 45 | Grab slam is new |
| E9 Stage guardians (seven) | model set exists; data attacks with windup | 40 | Seven attack sets to write |
| E10 Hollow champion | `haunted_armour`; `teleport` | 40 | Blitz chain |
| E11 The Lamp Warden | `lamplight`; boss data attack code | 35 | Two-bar fight and shots |
| E12 Partner bot | sandbox bot structure (goal loop) | 20 | New bot for a strip fight |
| E13 Wave script | edge spawn pool exists in sandbox | 30 | Placed waves with counts |
| E14 Crates and barrels | `crate`, `barrel` models | 70 | Break and drop rules |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 8 stages, linear | level chain `next` (unused) | 35 | Eight records chained |
| F2 Locked-arena stage layout | fixed level of `items` | 35 | Locked arenas, hazards |
| F3 Four heroes, select screen | people bodies; no select | 25 | Select menu |
| F4 Two-player co-op | one human only | 5 | Second input or bot |
| F5 Stage set pieces (hazards) | `harms` blocks only | 15 | Moving traps |
| F6 TV picture fit | 276 x 191 | 85 | Side view fits |
| F7 Sound | swing, hit light/heavy, hurt, enemy_die, boss_roar | 65 | Reuse; music needed |
| F8 Achievements | data lists, new counters in code | 50 | Combo, crate counters |
| F9 Auto-player | sandbox bot only | 5 | New bot |
| F10 Story and ending | none | 0 | Small 2D scenes |

Counts: mechanics 26 + AI 14 + features 10 = 50 rows. At 80 or more: 2 of 50 (4%): M23 pause, F6 picture fit.

## 9. To build (everything under 80)

### Code
1. Side-strip brawler core: strip movement, locked screens and go arrow, hero hit boxes, combo chain, grab, throw, knockdown, hurt frames: lifts M1-M6, M10, M20, M21, E1-E8, E13.
2. Held weapons, thrown items and lives, score, continues: M11, M12, M15, M16, M25.
3. Boss patterns with interrupt rules and two health bars: E9-E11.
4. Partner bot and two-player: E12, F4, M18, M19.
5. Crate loot and food: M13, M14, E14.
6. Hero select and chained stage records: F1, F3.
7. Stage hazards and difficulty table: F5, M17.

### Model / art
- Hero combat clips (punch, kick, throw, blitz, hurt, fall, rise): the project has none.
- Seven guardian looks to tune, and Lamp Warden horns.
- Eight backdrops with hazards, crates, barrels.
- Original music; sounds.
- picture wanted: a side-view stage mock with one hero, three enemies, bars at 276 x 191.

## 10. Not verified

- Looked up: Wikipedia (release years, four heroes named, special attack costs health, blitz double-tap, duel mode, one ending, arcade variant); Gaming Pastime review (eight stage themes, weapons, pick-ups, difficulty and continue notes, friendly fire); search summaries of StrategyWiki, GameFAQs and Giant Bomb (boss list, standard enemy families, options defaults, 1,000 and 5,000 point items, three continues in one source).
- Still from memory: health values, enemy counts per area, extra-life thresholds, combo length, hero stats, weapon use counts, special attack cost size, run length, areas per stage, stage lock rule, panic move invulnerability, food amounts.
- Sources disagree on continues: 2 versus 3.
- Flag for the owner: the heroes are replaced by new bodies and names; the panic move and blitz are kept as mechanics.
- Scores from WHAT_WE_HAVE only; `mover.lock` side view is untested per that file.
