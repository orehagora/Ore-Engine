# Breakdown: Brawlhalla (2017, offline single player against AI fighters; current live version)

Facts looked up on the Brawlhalla wiki.gg wiki (weapons, movement, stats, stances, gadgets, maps, modes, stock rules, attacks, terminology) and Wikipedia. Online play, ranked and matchmaking are left out; the other fighters are AI.
Numbers not found are marked "(memory)" beside the number and again in section 10.

## 1. Core idea

A free-for-all or team fighting game on floating stages. You do not beat a health bar down: every hit adds to the victim's damage percent, and the higher it is the farther each hit throws them. You win a stock by throwing someone off the edge or into the bottom zone. Everyone has two weapons and a small set of fixed moves per weapon, plus two jumps in the air, a dodge, and a recovery move to climb back. Weapons and gadgets drop in and anyone can throw or pick them up. Matches are short (default 8 minutes, 3 lives) (wiki). What cannot be removed: damage-percent knockback, off-stage kills, a fixed move set per weapon with a signature move, limited air actions, dodge with short invulnerability, soft platforms, and picked-up weapons and gadgets.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| M1 | Side-on 2D camera | A fixed camera that frames all fighters on a stage, zooming to keep everyone in view (memory). |
| M2 | Run, walk, dash | Run speed comes from the Speed stat; a forward dash is faster and can cancel into attack, jump or dodge; a back-dash waits 7 frames before cancelling and has a 38-frame cooldown (wiki). Forward dash startup 1 frame, 8 frames when chained (wiki). |
| M3 | Jumps (double jump) | Two air jumps before touching ground or a wall; a recovery move also uses one of three total air actions; being hit while out of jumps gives one back; jump startup 2 frames; landing leaves 4 frames of lock (wiki). |
| M4 | Fast fall (new mechanic) | Hold down in the air to drop faster; release or jump cancels; a dash jump allows an instant full-speed fast fall (wiki). |
| M5 | Soft platforms (new mechanic) | Stand on a platform, drop through it by holding down; "ledge cancel" snaps a down-air or ground-pound onto a soft platform; holding down more than 4 frames blocks the snap; restriction lifts 12 frames after dropping (wiki). |
| M6 | Wall cling and wall jump | You can cling to stage walls and jump off; after 9 air actions without ground, a hit or a landing you enter "wall slip" and can only wall jump; warning marks at 5 and 7 (wiki). |
| M7 | Dodge (dodge roll) | Grounded: spot dodge only (16 frames of invulnerability, wiki). Air: 8-way directional dodge 12 frames, aerial spot dodge 20 frames; chase dodge 17 frames; 2 frames startup (wiki). After a grounded dodge you cannot dodge again for 1 second, after an air dodge 3 seconds (wiki). Not possible on a wall. |
| M8 | Gravity cancel (new mechanic) | An attack within 18 frames of an aerial spot dodge becomes a grounded light or heavy attack in the air (wiki). |
| M9 | Ledge and recovery (ledge grab) | Recovery is the aerial neutral heavy; it uses an air action; you can grab ledges (the wiki page I read did not describe ledges) (memory). |
| M10 | Light attacks (combos) | Fast, low knockback; 3 grounded (neutral, side, down) and 3 aerial per weapon, chained into strings (wiki). |
| M11 | Heavy (signature) attacks (special moves) | 3 grounded per weapon (also the legend's signatures) and 2 aerial: recovery and ground-pound (wiki). Charging a heavy or throw delays it; full charge multiplies damage and variable force by 1.25 (wiki). |
| M12 | Unarmed fighting (new mechanic) | With no weapon you punch and kick; unarmed heavies are not signatures (wiki). |
| M13 | Weapon pairs (weapon switching) | Each legend carries 2 of 15 weapons and swaps between them by throwing or picking up (wiki: 15 weapons, 2 per legend). |
| M14 | Weapon pickup (weapon pickups) | Weapon drops appear as flaming swords at semi-random spots, alternate kinds, and vanish after 30 seconds untouched (wiki). |
| M15 | Throwing | Weapons and gadgets can be thrown and charged for speed, force and damage; the thrower can re-pick a thrown weapon for 11 frames after it lands (wiki). |
| M16 | Throw clash (new mechanic) | If the thrower is stunned, a weapon thrown within 25 frames passes through enemies (wiki). |
| M17 | Damage and defence (stats) | Damage depends on attacker Strength versus defender Defense; equal gives 1x (wiki). |
| M18 | Knockback (force) | Force is variable (grows with damage, Strength, charge) plus fixed; variable part scales by about d/100 + d squared/20000 using damage after the hit (wiki). Hitting a teammate reduces it to 0.75x (wiki). |
| M19 | Hit-stun and bounce (new mechanic) | Each attack has a fixed stun not scaled by damage; faster than 96 units a frame extends stun; faster than 9.6 units a frame bounces off surfaces at 0.8x (0.9 on some maps) (wiki). |
| M20 | Directional influence | Holding a direction changes your path in a true combo only if the same move hits twice (wiki). |
| M21 | Combos vs strings | A combo is a hit chain with no dodge window; a string is a rapid sequence you can dodge out of (wiki). |
| M22 | Active inputs (new mechanic) | After a first hit lands, the attack's ending depends on held direction (scythe, battle boots, some signatures) (wiki). |
| M23 | Legend stats | Four stats 0-11, default total 22, each default 3-9: Strength (damage and force), Dexterity (shorter recovery), Defense (less damage and knockback), Speed (movement only, not attack speed) (wiki). |
| M24 | Stances (stats) | Normal (+1/-1), Super (+2 with -1 -1 or -2), Challenge (-2 all); 9 per legend: 4 normal, 4 super, 1 challenge unlocked by level (wiki). |
| M25 | Gadgets (throwing) | 16 total: 7 regular (bouncy bomb, mine, spike ball, sidekick, boomerang, sticky bomb, bubble bomb) and 9 mode-specific (wiki). Most despawn after 15 seconds (wiki). Held gadget is dropped when hit (wiki). |
| M26 | Stocks and sudden death (lives) | Default 3 stocks (1-99), 8:00 timer; at zero the most stocks wins; a tie goes to sudden death with high damage and one life each (wiki). |
| M27 | Match modes (objective modes) | 20 standard modes listed (Stock, Timed, Brawlball, Kung Foot, Horde, Walker Attack, Gadget Mayhem, Dodgebomb, Bombsketball, Beachbrawl, Buddy, Brawldown, Capture the Flag, Bubble Tag, Crew Battle, Street Brawl, Bounty, Dice & Destruction, Volleybrawl, Oddbrawl) plus Brawl of the Week extras and variations Strikeout, Switchcraft, Morph (wiki). |
| M28 | Custom lobby rules (new mechanic) | Max players 2-8 (default 4), damage 50-300%, teams on/off, weapon spawn rate, gadget spawn rate, time 1-15 min or none (wiki). |
| M29 | Stage sizes and kill zones (ring out) | Maps come in small, standard and big versions; about 55 regular maps (wiki); leaving the screen bounds costs a stock (memory). |
| M30 | Damage colour (percent damage) | Icon colour moves white to red to black as damage rises; about 150 percent red means one combo can finish (wiki). |
| M31 | Teams (team match) | Two to four teams, friendly knockback reduced (wiki). |
| M32 | Respawn (new mechanic) | Respawn on a platform with a short invulnerable window (memory). |
| M33 | Legend roster and unlocks | About 70 legends (Wikipedia), 71 on the wiki list; unlocked with currency or events (memory). |
| M34 | Training room and bots (practice dummies) | Offline Training and a Bot Bracket are listed; bot difficulty not found (wiki, memory). |
| M35 | Levelling and cosmetics | Legends level up, giving stances; skins and avatars; no effect on moves (memory). |
| M36 | Menus and controls (new mechanic) | Keyboard or gamepad, remapping, controller-first (memory). |

## 3. Themes and features

- Viking-hall arena brawling with a very mixed cast: soldiers, animals, ghosts, robots, vikings, wizards.
- Cartoon flat shading, bright colours, crowds off screen.
- Party modes: ball games, capture the flag, bomb tag, last-stand and survival waves.
- Mode variations that change the rules mid-match (Switchcraft swaps weapons; Morph swaps legends; Strikeout one stock for three fighters).
- Weekly rotating modes.
- Free-to-play with cosmetic shop; crossover guests.

## 4. Level layout and count

| Item | Rule |
|---|---|
| Stage | One screen, one to three hard platforms and one to four soft platforms, open edges, gaps below; some have walls, moving or breaking parts (memory). |
| Count | About 55 regular maps, 23 mode-specific, 3 challenge, 1 test (wiki). |
| Size | Small, standard, big per map; small for 1v1, big for free-for-all (wiki). |
| Hazards | Few; some maps move or sink (memory). |
| Match length | 8:00 default (wiki), usually 2-5 minutes in practice (memory). |
| Progression | None inside a match; levelling is outside (M24, M35). |
| Gates | Mode and map choice by lobby settings. |

**Units in play order** (the original has no levels or campaign; these are its modes in the order a new offline player meets them; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | The three tutorial lessons on one practice stage: a floating stone castle courtyard platform over open sky (memory) | one screen, one hard platform and two soft ones (memory) | about 5-10 minutes for all three (memory) | moving, jumping, attacks, dodging, picking up a weapon; 450 gold for finishing (search summary) |
| 2 | A first offline stock match against one bot on a small map | one screen | about 3-5 minutes (memory) | 3 stocks, the damage colour, knock-offs, weapon drops |
| 3 | Free-for-all against 3 bots on standard or big maps | one screen, more platforms | 4-8 minutes (memory; 8:00 cap from the wiki) | four fighters, gadgets, crowd fights at the edges |
| 4 | Team matches (2 against 2) | one screen | 4-8 minutes (memory) | team-mates, reduced friendly knockback |
| 5 | Party modes (ball, bomb, flag, waves) | mode-specific maps | 3-5 minutes each (memory) | objectives, mode gadgets, rule twists |
| 6 | The bot bracket and harder bot tiers | a run of matches | 15-30 minutes (memory) | stronger bots, faster reactions, longer combos |

**Unit 1 for our build**: the first unit, the tutorial practice stage, a floating stone castle courtyard platform one screen wide, the three lessons, about 5-10 minutes.

## 5. Everything with AI

Every other fighter is AI. Our replacements keep each legend's move set shape (weapon pair, 4 stats) and become new animals and constructs. The roster of about 70 is grouped by behaviour pattern (24 patterns); each pattern lists the weapon pair it fits and how the bot plays it. All bots share a base brain: stay on stage, read damage percent, choose a move by range, dodge when an attack tell is seen, always try to recover.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Sword + hammer fighters (balanced) | Spaces at mid range, jabs, uses signature at ledge (memory). | **Brindle**: stout boar (`boar`) |
| B2 | Sword + blasters / sword + spear (all-round zoner) | Keeps 4-6 m, sword jab when closed in, blasts at gaps (memory). | **Tinker** (`goblin`) |
| B3 | Axe + spear / axe + bow heavy | Slow big swings, high force, walks into attacks and trades (memory). | **Moss-ogre** (`orc_brute`) |
| B4 | Katars + spear (rushdown) | Dashes in, chains lights, dodges through, pushes to the ledge (memory). | **Quick-gust** (`rat`) |
| B5 | Katars + gauntlets | Combo spam, low force; goes for percent not kills (memory). | **Splintrat** (`spider`) |
| B6 | Scythe + katars | Uses active input; mixes grabs then side finisher (memory). | **Reaper hen** (`bird`) |
| B7 | Greatsword + battle boots | Opening chains, bridge, closer; uses dash cancel resets (wiki: greatsword dash cancel). | **Plate-hound** (`wolf`) |
| B8 | Greatsword + hammer | Strong lights, slow dodge recovery (memory). | **Granite pup** (`stone_golem`) |
| B9 | Bow + blasters / bow + katars (zoner) | Stays at long range, fires on approach, retreats when closed in, edge-guards from range (memory). | **Quill-archer** (`skeleton_warrior`) |
| B10 | Blasters + rocket lance | Air control, chains blasts, rocket ends combos (memory). | **Spark-fox** (`fire_sprite`) |
| B11 | Rocket lance + cannon | Dive attacks from above, strong recovery (memory). | **Spear-wasp** (`wasp_swarm`) |
| B12 | Cannon + sword / cannon + orb | Wide hits with quick starts, heavy knockback (wiki: cannon surprisingly quick). | **Brass-toad** (`slime`) |
| B13 | Orb + sword | Easy, quick, ranged-ish magic (wiki: orb is easy to control). | **Glow-wisp** (`ghost`) |
| B14 | Orb + katars / orb + scythe | Mixes quick orb pokes with close chains (memory). | **Pale caster** (`wraith`) |
| B15 | Hammer + axe (grappler, heavy) | Walks forward, grabs with hook effects, big finishers (wiki: grapple hammer has grapple effects). | **Boulder-badger** (`yeti`) |
| B16 | Chakram + any | Switches between "fused" and "split" move sets (wiki: chakram); the bot checks range to pick which. | **Coin-spinner** (`tiny_ufo`) |
| B17 | Gauntlets + hammer | Heavy punches, combos into launches (wiki). | **Knuckle-bear** (`yeti` retinted) |
| B18 | Boots + spear | Kick combos, active input; mobile (wiki). | **Stomp-crane** (`bird`) |
| B19 | Unarmed / weapon-starved bot | When disarmed it runs to the nearest weapon drop or throws away the enemy's (memory, wiki term "weapon starving"). | Any base |
| B20 | Gadget user | Picks up gadgets, throws bombs at range, mines near its ledge (wiki). | **Bomb-hog** (`boar`) |
| B21 | Edge-guarder | Stands at the ledge and hits the recovering fighter off (memory). | **Ledge-crab** (`crab`) |
| B22 | Recovery hunter | Chases an opponent who is out of jumps; wall slip rule means they have 9 actions (wiki). | **Ravener** (`gargoyle`) |
| B23 | Mode bots: ball, flag, bomb, volleyball | Pathing to the objective with the same movement brain (memory). | New objective props; brain unchanged |
| B24 | Team partner bots | Stays near teammate, covers their recovery, does not hit them for full force (0.75x rule in wiki). | Same models, team tint |

Crossover characters (a famous platformer hero, a famous assassin and others appear as playable guest legends; Wikipedia names the platformer hero and an assassin character, memory for others): replaced by original new models and added to section 7.

Difficulty for bots: three tiers by reaction time, dodge rate and combo length (memory).

## 6. Goals and achievements

- **Goal**: take the other fighters' stocks.
- **Win**: last with stocks, or most stocks or points at the timer (wiki). Sudden death if tied (wiki).
- **Lose**: lose all stocks.

**Unit 1 must-complete** (each one a check can tell is done):
- finish the movement lesson: jump twice in the air and drop through a soft platform;
- finish the attack lesson: land a light and a heavy attack on the practice dummy;
- finish the dodge lesson: dodge one attack;
- pick up one weapon drop and throw it at the dummy;
- knock the dummy off the stage once.

Achievement kinds:
1. Win a stock match without losing a stock.
2. Finish a match under 60 seconds.
3. Knock out three fighters in one stock.
4. Land a string of ten hits without a break.
5. Win with each weapon.
6. Win with each legend (or a family of them).
7. Throw a weapon that knocks out a fighter.
8. Win a free-for-all with 7 bots.
9. Win with only light attacks.
10. Win a match you started with 1 stock down.
11. Win after being at the highest damage colour.
12. Use all gadget kinds.
13. Reach each stance count.
14. Clear all mode types once.
15. Survive on a small map against 3 bots.
16. Win a match with no dodges.
17. Win a match unarmed.
18. Beat the hardest bot tier.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Brawlhalla, Valhalla setting, Blue Mammoth names | Our title from the prompt; arena called something plain |
| Every legend (about 70) and their lore | Section 5 patterns B1-B24; each legend a new animal or construct |
| Crossover characters: the platformer hero, the assassin, Adventure Time, Star Wars, Street Fighter and Tekken guest content named by Wikipedia | Original characters from section 5; no licensed skins |
| Weapon names used as brands (rocket lance, battle boots, chakram) | Generic names: spear, sword, axe, bow, blasters, hammer, gloves, orb, scythe, boots, ring; the rocket lance renamed "jet spear" |
| Specific stage designs and mode names | Style and counts in section 4; modes named by us (e.g. "Pit Ball") |
| The 3-signature moves per legend per weapon (content list) | Kinds only: 3 ground, 2 air per weapon; our own animations |
| Cosmetic items, soundtrack, voice lines | New |

Not allowed for a building agent: any legend name or art, any crossover guest, the exact signature moves, the exact map shapes, the music.

## 8. Match against what we already have

**Base (30 Nov 2026: partly stale; the walking sim now has the side view, the platformer move set, versus fighting, the match shell, melee dodge, percent damage with ring-outs and directional influence; rows rescored, see section 10):** closest is the walking sim's side-on camera idea (`cam.offset` to the side with `mover.lock` pinning an axis, no record uses it) and the sandbox creatures' combat code. Fighting needs a new 2D fighter base: no air jumps, no knockback by damage percent, no hit-stun, no health meter that raises force. WHAT_WE_HAVE: no double jump, no dash, no combos, no lock-on.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side camera | side view base | 60 | Framing several bodies new |
| M2 Run, dash | platformer run and `dash` | 70 | Dash cancels new |
| M3 Jumps | platformer `jumps` 2/3 | 80 | Shared air-action count data |
| M4 Fast fall | platformer `fall`, `max_fall` | 65 | Held-down fast fall new |
| M5 Soft platforms | side view `thin` platforms (S drops through) | 85 | Data |
| M6 Wall cling | platformer `wall_slide`, `wall_jump` | 75 | Wall slip after 9 actions new |
| M7 Dodge | melee dodge (unhurtable 0.04-0.4 s) | 60 | Spot and 8-way air dodges new |
| M8 Gravity cancel | none | 0 | New |
| M9 Ledge, recovery | platformer `ledge` | 50 | Recovery move new |
| M10 Light attacks | versus moves as data; melee light strings | 60 | Air lights per weapon new |
| M11 Heavy and signature | versus moves (startup, active, recovery, launch) | 55 | Charge and per-weapon sets new |
| M12 Unarmed | melee `fists`; versus fighters | 50 | Data |
| M13 Weapon pairs | held item slots | 20 | Swap system new |
| M14 Pickup | pickup items | 55 | Timed drops new |
| M15 Throwing | guns base `throwing` (walking sim) | 50 | Thrown weapon that can be picked up again new |
| M16 Throw clash | none | 0 | New |
| M17 Damage and defence | armour 4% per point | 35 | Strength vs defense formula |
| M18 Knockback | `percent-damage` (extras_k: throws by a %, rings out) | 65 | Force formula from the wiki new |
| M19 Hit-stun and bounce | versus `hitstun`, `hitstop`, `launch` | 50 | Bounce off surfaces new |
| M20 DI | `directional-influence-knock` (extras_e) | 75 | Data |
| M21 Combos | versus combo scaling, n HITS | 55 | Strings with dodge gaps new |
| M22 Active inputs | versus motion inputs | 30 | Held-direction endings new |
| M23 Legend stats | character build `attributes` with `feeds` | 60 | Four stats data |
| M24 Stances | character build attributes | 40 | Stat shifts data |
| M25 Gadgets | burst arrow (3 m blast) | 20 | More gadget kinds |
| M26 Stocks, sudden death | match shell rounds, respawn, score | 50 | Stocks and sudden death new |
| M27 Match modes | match shell objectives (zone, capture, plant); ball sport | 40 | Each party mode new |
| M28 Custom rules | match shell `lobby` panel (size, win, time) | 70 | Spawn-rate settings new |
| M29 Stage sizes, kill zones | percent damage ring-outs; side `bounds` | 60 | Blast lines new |
| M30 Damage colour | HUD hurt flash | 20 | Icon colour |
| M31 Teams | match shell `teams`, colours, no friendly fire | 80 | 0.75x friendly force data |
| M32 Respawn | match shell `respawn` instant (3 s) | 75 | Invulnerable window new |
| M33 Roster | creatures.json models | 50 | Data per legend |
| M34 Training and bots | versus AI `skill` tiers; `practice-dummies` | 50 | Platform-fighter brain new |
| M35 Levelling | character build levels | 60 | Stance unlock |
| M36 Menus | `hud.cpp` menus, pause | 55 | Mode menu |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| B1 Sword + hammer | versus AI brain (block, punish, anti-air) | 35 | Platform and edge rules new |
| B2 Sword + blasters | versus AI; ranged AI | 35 | Keeps range [near,far] |
| B3 Axe + spear | versus AI | 35 | Slow swings |
| B4 Katars + spear | versus AI (`aggro`) | 35 | Dash chains |
| B5 Katars + gauntlets | hostile chase | 10 | Combo logic |
| B6 Scythe + katars | none | 5 | Active input |
| B7 Greatsword + boots | none | 5 | Chain logic |
| B8 Greatsword + hammer | hostile | 10 | Heavy |
| B9 Bow + blasters | bow, ranged AI | 25 | Zoner |
| B10 Blasters + lance | none | 5 | Air control |
| B11 Lance + cannon | dragon dive (flyer) | 15 | Dive |
| B12 Cannon | area attack | 20 | Wide hit |
| B13 Orb | ranged AI | 20 | Quick magic |
| B14 Orb + katars | none | 10 | Mix |
| B15 Hammer grappler | none | 5 | Grab |
| B16 Chakram | none | 0 | Form switch |
| B17 Gauntlets | none | 5 | Launch combos |
| B18 Boots | none | 5 | Kicks |
| B19 Disarmed bot | none | 5 | Fetch weapon |
| B20 Gadget user | boomer blast | 10 | Throw |
| B21 Edge-guarder | cliff refusal `_cliff` | 10 | Guard ledge |
| B22 Recovery hunter | none | 5 | Chase |
| B23 Mode bots | match shell objective brains | 45 | Ball and bomb objectives |
| B24 Team partner | match shell team seats | 55 | Cover the recovery new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Stage design | side view `tiles` ('#' ground, '=' thin platforms) | 60 | Moving and breaking parts |
| F2 Map count | records | 20 | Data |
| F3 Map sizes | none | 10 | Variants |
| F4 Hazards | `harms` blocks | 30 | Moving hazards new |
| F5 Match length | match shell `rounds.time`, HUD clock | 85 | Data |
| F6 PS1 look | `core/ps1.cpp` | 80 | Bright flat tint |
| F7 Sounds hit/swing | sounds.json swing, hit | 80 | Already there |
| F8 Music | two loops | 30 | More |
| F9 Achievements | `achievements.cpp` | 60 | New counters |

Counts: mechanics 36, AI 24, features 9, total 69. At 80 or more: 6 of 69 (about 9%: M3, M5, M31, F5, F6, F7).

## 9. To build (everything under 80)

### Code
1. **A 2D fighter base** (side-on bodies on platforms, damage percent, knockback scaling, hit-stun, stocks, kill zones) (M1, M17-M19, M26, M29, M30, F1).
2. **Movement set** on the platformer move set: fast fall, dash cancels, 8-way dodge, wall slip, recovery (M2 70, M4 65, M6 75, M7 60, M8 0, M9 50).
3. **Move sets per weapon**: 3 light, 3 air light, 3 signature, recovery, pound; strings and active input (M10, M11, M21, M22).
4. **Weapon and gadget pick-up and throw** (M13-M16, M25).
5. **Fighter AI brain** with the 24 patterns and bot tiers (B1-B24, M34).
6. **Mode rule sets and custom lobby** (M27 40, M28 70; teams M31 now 80).
7. **Stats and stances data** (M23, M24, M35).

### Model / art
- Roster: 24 new fighter bodies (see section 5), 12 weapon props, 7 gadget props, 6 stage kits.
- picture wanted: a stage with platforms and the damage icon, for the HUD.

## 10. Not verified

- Looked up: Brawlhalla wiki.gg (weapons: 15, attacks per weapon, throws and pickup times; movement: jumps, dodge frames, wall slip, platform drop; stats 0-11 and total 22; stances 9 per legend; gadgets 16, despawn 15 s; maps about 55 plus 23; modes list of 20; stock rules 3 stocks, 8:00, sudden death; attack force formula, hit-stun rules); Wikipedia (release dates 17 Oct 2017, 70 legends, 15 weapons, crossovers Rayman and Ezio, platforms, crossplay).
- From memory: camera zoom, ledge grab, kill zones, respawn, bot tiers, stage hazards, roster unlock costs, the behaviour of each legend group in section 5 (the AI patterns are my reading of the weapon descriptions, not wiki text), stage structure numbers.
- Edition: current live version; legends count differs by page (70 or 71).
- Read in our project: WHAT_WE_HAVE only.
- Owner decision: the weapon-pair-per-legend system and stat blocks are the game's identity; mechanics kept.
- 30 Nov 2026 deepen pass: one web search (beginner-guide summaries: dashfight, BlueStacks, Touch Tap Play): three tutorial lessons under offline play teaching attack, jump and dodge, 450 gold for all three. Added the mode table (no levels in the original), unit 1 line and must-complete list, Goal/Win/Lose lines, catalogue words on section 2 names. New (memory): the practice stage's look (a floating stone castle courtyard platform), every mode's minutes, the bot bracket length. Rescored against WHAT_WE_HAVE (side view, platformer move set, versus fighting, match shell, melee dodge, percent damage, directional influence, character build): M1 40 -> 60, M2 30 -> 70, M3 25 -> 80, M4 5 -> 65, M5 5 -> 85, M6 0 -> 75, M7 0 -> 60, M9 0 -> 50, M10 25 -> 60, M11 5 -> 55, M12 30 -> 50, M15 15 -> 50, M18 25 -> 65, M19 15 -> 50, M20 0 -> 75, M21 0 -> 55, M22 0 -> 30, M23 40 -> 60, M24 10 -> 40, M26 15 -> 50, M27 0 -> 40, M28 25 -> 70, M29 25 -> 60, M31 10 -> 80, M32 30 -> 75, M34 15 -> 50, M35 40 -> 60, B1-B4 15/20 -> 35, B23 10 -> 45, B24 30 -> 55, F1 40 -> 60, F5 15 -> 85; share at 80+ 3% -> 9%.
