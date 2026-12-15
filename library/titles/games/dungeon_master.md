# Breakdown: Dungeon Master (1987 Atari ST; single player real-time party dungeon crawler)

Facts came from the Wikipedia article, the original game manual (a scan with a text layer, read in full for the mechanics
chapters), a community forum table of the game's creature data, a walkthrough site's level headings, and a long blog
playthrough. Numbers marked "(memory)" could not be confirmed. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.
Edition: the 1987 original only. Chaos Strikes Back (1989) and later sequels are NOT covered; its extra creatures and
character editor are left out.

## 1. Core idea

You lead a party of up to four heroes through a maze of stone corridors seen from the front, moving one square at a
time and turning in 90 degree steps, with a mouse that acts directly on the picture: pick things up, throw them, pull
levers, press wall buttons, swing weapons, and speak spell syllables from a row of symbols. Nothing pauses: monsters
walk up while you read the screen, so fighting, eating, drinking, lighting torches and casting are all done under time
pressure. Skills grow only by use (no experience points or levels shown), food and water run down, and the dungeon is
a chain of puzzles built from doors, plates, keys, teleporters, pits and hidden switches. Remove the grid-step first
person view, the four-person party with front and back rows, real-time pressure or the build-a-spell-from-syllables
magic, and it stops being this game.

## 2. Mechanics

### View, movement and party
- **First-person grid view**: pseudo-3D view of the square ahead and several squares deep; the party always stands on one square and faces one of four directions (Wikipedia, manual).
- **Six movement buttons**: turn left or right by 90 degrees, step forward, step back, step left, step right without turning (manual).
- **Party of one to four**: chosen from a hall of 24 frozen champions held in mirrors; four shown on screen as small top-down pictures with their facing (Wikipedia, manual).
- **Formation and rows**: front two squares of the party square are the front row, back two the back row; swung weapons only reach an enemy next to that champion, so strong fighters stand in front; the player can swap two champions by clicking one picture then the other (manual). Positions are four corners of the square (memory for "corners").
- **Party leader**: one champion is the leader whose hand is the mouse hand; changing the leader is a click on a name (manual).
- **Party speed**: the party moves at the pace of its slowest member; an injured or overloaded champion slows it (manual).
- **Threat facing**: when threatened, champions turn to face the threat; all normally face forward (manual).
- **Turn the party on the spot, no free look**: there is no mouse look; the view is always straight down one of four directions (manual).

### Interface and objects
- **Direct mouse hand**: the pointer becomes a hand; clicking an object in the view picks it up if it is near enough; clicking again drops or throws it (manual).
- **Throwing**: lift an object to eye level and click; it flies as far as the leader's strength allows and trains throwing (manual).
- **Wall controls**: levers, buttons, key locks and coin-style slots only work when the party stands directly in front of the wall that holds them; a key is dragged to the lock and clicked (manual).
- **Inventory screen**: per champion: two hands (left ready hand holding ammunition, right action hand holding the weapon), head, body, legs, feet, neck, pouch, quiver and a backpack of 17 slots; only the right kind of item fits each slot (manual).
- **Examining**: moving an item to the eye shows its weight and sometimes more depending on the champion's skills; an empty hand on the eye shows attributes and skills (manual).
- **Carry load**: shown as kilograms carried over a maximum; red text means overloaded and slower; maximum drops when stamina is under half (manual).
- **Container items**: a chest placed in the action hand opens, and things can be added or removed while it stays there (manual).
- **Save game**: a button freezes the game and saves to a formatted disk; the game can be saved and continued or saved and quit; resume through the re-enter option at the entrance (manual).

### Combat
- **Real-time melee**: press a champion's action button to open a small menu of that weapon's actions; each action has its own use of stamina and a recovery time (manual; times memory).
- **Action list grows with skill**: a novice fighter can only swing; parrying, thrusting and further attacks unlock as that skill rises (manual).
- **Bare-hand actions**: punch, kick, war cry always available (manual).
- **Ranged weapons**: bows, crossbows and slings need matching ammunition in the ready hand; after a shot the ready hand reloads from the quiver on its own (manual).
- **Throwing weapons**: daggers and similar are thrown from the hand (manual hint, memory for item kinds).
- **Body-part wounds**: a hit marks a body part in the inventory red and the injury affects abilities tied to that place; healing potions cure it (manual).
- **Health, stamina, mana**: three bars per champion, shown as a number pair current/maximum (example in the manual: 97/118 health, 106/110 stamina, 2/3 mana); health at zero kills that champion (manual).
- **Stamina use**: fighting and carrying drain stamina; below half, carrying capacity falls (manual).
- **Monsters have facing**: attacking from behind or the side is easier (blog; memory for numbers).
- **Doors as weapons**: a monster standing in a doorway can be hit by the closing door repeatedly (blog tip).
- **Poison**: touching the mouth with an empty hand shows whether the champion is poisoned (manual); poison damage rate (memory).

### Magic
- **Syllable spells**: a spell is a sequence of symbols spoken in order; each symbol costs mana, some more than others; a cast button fires the finished spell; a recant arrow removes the last symbol but its mana is lost (manual).
- **Four influences**: power, element, form and class/alignment, six symbols in each, 24 symbols in all (manual).
- **Power symbols**: six steps from weakest to strongest; every step costs the same extra mana; the strongest needs a well-practised caster; the weakest weakens the spell but is easy for beginners (manual).
- **Element symbols**: six: earth, water, air, fire, void (harms only vapour or ethereal things) and negative matter (dangerous, needs much mana) (manual).
- **Form symbols**: six: poison, "creature-seeking" shaping, explosive force, flight, beneficial and harmful potion forms (manual).
- **Class symbols**: six: fighter, thief, wizard, priest, sun/energy and darkness (manual).
- **Spell success and failure**: a spell can fizzle if the caster lacks the skill for that power; failure still raises skill; some spells need an item in hand (an empty flask for a healing potion) (manual).
- **Practice**: lower powers are easier and more reliable; practising raises wizard or priest skill (manual).
- **Potion making**: priests make potions and defensive magic; most other spells belong to wizards (manual).
- **Mana regeneration**: mana returns slowly over time (manual); stored-mana items help when a caster has too little (manual).
- **Light spell and torches**: a first-power fire spell gives light (manual); torches burn only while held in a hand and run out (manual hint).

### Growth and survival
- **Four skill classes**: fighter, ninja, wizard, priest; a champion may mix all four; a skill rises by doing that kind of thing (fighters and ninjas by fighting, wizards and priests by casting) (manual).
- **Six attributes**: strength (hit power and carrying), dexterity (precision, dodging; ninjas highest), wisdom (learning spells, mana recovery), vitality (wound recovery, injury resistance), anti-magic, anti-fire (manual).
- **Attributes rise slowly**: about 1 to 3 per level-up while skill levels, health, stamina and mana rise faster (blog reader comment).
- **Food and water**: two bars per champion; at yellow or red the champion's abilities suffer; a champion can die of thirst or starvation; water comes from fountains and flasks, food mainly from creatures killed (manual).
- **Sleep**: one button puts the whole party to sleep to restore health, stamina and mana; they sleep until woken or attacked (manual).
- **Resurrect or reincarnate**: a dead champion's mirror-side shrine can bring them back unchanged, or as a new person with skills converted into higher attributes and a new name of up to 7 letters plus a title of up to 19 (manual).
- **Death of one is not the end**: the party goes on with the others; the game ends when all four are dead (blog reader comment; memory for the exact ending screen).
- **Solo play**: possible; inventory space becomes the limit (blog).

### World rules
- **Doors**: wooden, iron and portcullis kinds opened by buttons, levers, keys or plates; monsters can bash some (manual hints, memory for kinds).
- **Pressure plates and hidden switches**: stepping makes a click; levers and wall buttons may be hidden (manual hints).
- **Teleporters, pits and traps**: hinted at by the manual's sound hints ("telltale click of a hidden trap"); kinds beyond that (memory).
- **Sounds as clues**: distant door rattles, trap clicks and monster cries tell what is nearby (manual hint, Wikipedia).
- **Primitive dynamic lighting**: light level depends on carried torches or light spells and fades with distance; darkness hides detail (Wikipedia, manual).
- **Fluxcage and Firestaff finale**: the staff is found on level 7 and a power gem on level 14; the gem is fused into the staff by a spell, then the staff is used against the final enemy on level 13, whose square and all neighbours must be walls or fluxcages (walkthrough, forum). Alternative ending: leave with the staff without destroying him (Wikipedia).

## 3. Themes and features

- Stone dungeon under a ruined keep: damp cells, crypts, wizard's laboratories, caves and a fire-and-void final region (memory for exact flavours).
- Tone: grim and quiet with sound-led dread; small cartoon-ish creatures mix with horrors.
- Frame story: a young apprentice must free champions and recover a staff from a cursed ruler (replace entirely).
- One mode: single player, single save slot per disk; no difficulty setting (memory).
- Hall of champions as a character-creation substitute: 24 premade heroes of fantasy archetypes (Wikipedia), each with different starting stats and a different class mix.
- No map in the game; players draw their own (Wikipedia review quote about the lack of a map).
- Sound as information: creature noises, door sounds, trap clicks (Wikipedia, manual).

## 4. Level layout and count

- **Layout style**: stacked flat grid floors joined by stairs and pits; each floor is a maze of one-square-wide corridors, small rooms and puzzle chambers, with walls carrying switches, torches, alcoves and signs (manual hints, walkthrough headings; memory for corridor width).
- **Count**: 14 levels (walkthrough headings: hall of champions first, the final-enemy level is 13, the dragon level is 14). The dragon level lies deepest, but the final enemy sits one level above it; the player must go down, then back up.
- **Size per level**: about 30 x 30 squares (memory).
- **Connections**: stairs up and down between floors, pits that drop one floor, teleporters within a floor (memory for teleporter use).
- **Order of progression and gates**: start at the hall of champions on the top level; descend through puzzle floors; keys and special items open locked doors; the staff is found on level 7; the power gem is held on level 14 behind a spell-gated pedestal needing an unusual spell (walkthrough: "cast a spell first"); fuse gem and staff; go to level 13 for the final fight.
- **Pacing**: first floors have a few weak creatures and food stockpiles; mid floors mix puzzles with groups; deep floors have fast, strong monsters that need armour and prepared spells (manual hints, memory for detail).
- **Run length**: about 15 to 40 hours first time (memory).
- **Never copied**: the actual maps, switch positions and puzzle chains; our levels use the same building blocks in new arrangements.

## 5. Everything with AI

Health class: light = 1-2 hits of a mid champion, medium = several hits, heavy = many, boss = long. Raw data below is
from a community forum table of the creature records (labels flagged as disputed by that thread: the hit-chance and
damage columns may be swapped). "Move" = a speed delay (bigger is slower) as the table lists it; "armour" and "base
health" are the table's raw columns. Several creature NAMES come from memory (marked); the forum rows are numbered 0-26.
All replacements keep the original's behaviour exactly, with a different look.

### Creatures (grouped by behaviour pattern)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Giant scorpion (row 0, raw: armour 55, base health 150, move 8, attack 20, sight 3) | Slow-medium walker; melee sting with poison; takes the front row; has facing so rear hits land easier; absorbs projectiles (blocks arrows); medium health | **Brinecrab** [`crab`]: wide shelled walker, red-brown, one raised stinger claw |
| E2 | Swamp slime (row 1; armour 20, base health 110, move 15, attack 32, sight 2) | Slow crawler, medium health, hits hard in melee; absorbs projectiles; weak armour so melee works | **Mire blob** [`spore_puff`]: squat puffball oozing green drip |
| E3 | Giggler (row 2; armour 50, base health 10, move 3, attack 5, sight 6, bravery 0) | Fast, cowardly thief: runs in, steals an item from a champion's hands, then flees; attacks every position; very low health | **Pocket bat** [`bat`]: small furry bat that snatches an item and flutters away |
| E4 | Wizard's eye (row 3; armour 30, base health 40, move 10, attack 21, sight 10) | Floats over pits and walls-less spaces; attacks from all sides and every position; fires or casts; low health; avoids teleporters | **Hover bulb** [`tiny_ufo`]: small lens-shaped saucer with a glowing lens |
| E5 | Pain rat / hell hound (row 4; armour 45, base health 101, move 9, attack 8) | Fast melee biter, packs, drops items; bite damage medium; absorbs projectiles | **Grot gator** [`sewer_gator`]: long low armoured reptile with a snapping jaw |
| E6 | Ruster (row 5; armour 100, base health 60, move 20, attack 18) | Slow, heavy-armoured; its hit corrodes and damages a champion's gear (memory for the corrosion); absorbs projectiles | **Gnawshell** [`giant_beetle`]: low oval beetle that eats metal |
| E7 | Screamer (row 6; armour 5, base health 165, move 120, attack 10, sight 1, bravery 15) | Very slow (move 120), prefers back row, harmless-ish melee; killing it leaves edible remains (the main food source) | **Reed thump** [`cactus_creature`]: tall ribbed walking column that drops edible pods |
| E8 | Rock pile (row 7; armour 170, base health 50, move 185, attack 15) | Barely moves; huge armour so hits do little; poisonous bite medium; absorbs projectiles; leaves throwable rocks | **Slab clam** [`snapping_clam`]: heavy clamshell on the floor that snaps |
| E9 | Ghost (row 8, "Rive"; armour 15, base health 30, move 11, attack 16; non-material; sees invisible; attacks all sides) | Non-material: passes through walls, hurt only by fire-void or spell damage (memory), attacks from any side | **Pale wisp** [`ice_elemental`]: floating faceted ice figure |
| E10 | Stone golem (row 9; armour 240, base health 120, move 21, attack 14; magic-resistant 15) | Slow tank, huge armour, immune to spells and poison; very strong blows | **Ogre of slate** [`armoured_ogre`]: huge sagging giant in dull plates |
| E11 | Mummy (row 10; armour 25, base health 33, move 17, attack 12) | Slow shambler, melee; sees in darkness; absorbs projectiles; light-medium health | **Fen yeti** [`yeti`]: shaggy snow ape-man |
| E12 | Black flame (row 11; armour 45, base health 80, move 255, attack 8; non-material; spell and poison immune) | Floating flame that sits still (move 255), attacks all sides; non-material; only spell or void harms it | **Spite orb** [`hover_mine`]: floating dark armoured ball with a glowing seam |
| E13 | Skeleton (row 12; armour 22, base health 20, move 7, attack 7) | Medium-speed melee, drops items; sees in darkness | **Hollow goblin** [`goblin`]: small hunched humanoid with big head |
| E14 | Couatl (row 13; armour 42, base health 39, move 5, attack 10) | Fast flyer over pits; bites; absorbs projectiles; sees in darkness; medium health | **Bell drifter** [`jellyfish`]: domed bell flyer that stings |
| E15 | Vexirk (row 14; armour 47, base health 44, move 10, attack 20; teleport-aware, levitates) | Mage-like: keeps to the back row, casts at range, levitates, attacks every position; avoids teleporters; low bravery | **Cinder imp** [`imp`]: small wiry imp with a clay-pot head that flings fire pellets |
| E16 | Magenta worm (row 15; armour 72, base health 70, move 18, attack 19, sight 1) | Slow worm; melee bite; drops items; sleeps until close (sight 1) | **Tunnel crawler** [`alien_crawler`]: eyeless low four-legged crawler |
| E17 | Trolin / ant-man (row 16; armour 28, base health 20, move 13, attack 8) | Weak medium-speed melee; drops items; absorbs projectiles; comes in groups (memory) | **Burrow rat** [`rat`]: low pear-shaped hunched rat |
| E18 | Giant wasp (row 17, "Muncher"; armour 180, base health 8, move 1, attack 16) | Very fast flyer with high armour; low health; many hits needed though; absorbs projectiles | **Hornet bird** [`bird`]: plump fast flyer with a stinging beak |
| E19 | Animated armour (row 18; armour 140, base health 60, move 14, attack 6; magic-immune; sees nothing special) | Heavy, magic-immune hitter; drops items; hard to hurt without strong weapons | **Rust sentry** [`robot_guard`]: tall boxy machine humanoid |
| E20 | Materializer (row 19; armour 15, base health 33, move 5, attack 18; non-material; levitates) | Phases in and out; casts spells; levitates over pits; sees much; no telefrag | **Mist gargoyle** [`gargoyle`]: crouching stone demon with wings |
| E21 | Water elemental (row 20; armour 75, base health 144, move 25, attack 25; non-material; prefers back row) | Non-material; attacks all positions; back row; spell damage best; slow | **Tide ghoul** [`shadow_hound`]: gaunt dark hound-form |
| E22 | Oitu (row 21; armour 33, base health 77, move 7, attack 15) | Medium-fast melee with high strength; drops nothing special; strong hits | **Spike scorpion** [`scorpion`]: low flat armoured body with a hooked tail |
| E23 | Demon (row 22; armour 68, base health 100, move 10, attack 14; absorbs projectiles) | Strong melee; sees in darkness; bravery 15 (never flees) | **Hulk brute** [`orc_brute`]: huge hunched humanoid |
| E24 | Red dragon (row 24; armour 110, base health 255, move 13, attack 28, sight 5) | Prefers back row; breath attack (fire ball); huge health; absorbs projectiles; drops items | **Queen weaver** [`spider_queen`]: huge armoured spider boss that spits burning venom |
| E25 | Final ruler "Lord Chaos" (row 23; armour 255, base health 180, move 12, attack 22, sight 9; levitates, sees invisible and in dark, no telefrag) | Boss: floats, blinks between squares, casts; prefers back row; destroyed only by the fused staff after being boxed in by cages and walls | **The Hollow Regent**, new model: tall robed figure with a cracked glass mask, floating |

The forum table also lists two more final-boss rows (rows 25 and 26: copies of the boss values). They belong to the
later game as far as I can tell (memory); not used.

### Behaviour patterns we need (every one in the table above)

| # | Pattern | Rule for our builder |
|---|---|---|
| P1 | Slow melee approach | Walks one step every move-delay, stops next to the party square, hits the front row. |
| P2 | Fast melee biter | Short delay, packs of 2-4. |
| P3 | Thief | Steals an item from a hand slot, flees at once; killed it returns the item. |
| P4 | Projectile absorber | Arrows and thrown things stop on it. |
| P5 | Non-material | Moves through walls; physical hits do little or nothing; spells and void work. |
| P6 | Levitating | Crosses pits; flyers over traps. |
| P7 | Back-row preference | Stays behind others and attacks from range or when the front is blocked. |
| P8 | Attacks all sides | Hits any champion position regardless of facing. |
| P9 | Spell immune / poison immune | Resist element damage entirely. |
| P10 | Armour-class tank | Raw armour so high that weak weapons do 0. |
| P11 | Gear corroder | Damages carried gear on hit. |
| P12 | Food source | Dies into edible remains. |
| P13 | Caster | Throws spells at range; keeps distance. |
| P14 | Teleport-aware | Avoids teleport squares. |
| P15 | Door-aware | Cannot pass a closed door unless a bash rule says it can; door shut on a monster damages it. |
| P16 | Sleeper | Only notices at a tiny sense range until woken. |
| P17 | Fire breather | Breath attack at range along a line. |
| P18 | Boss sealing | Beaten only by a combined item plus boxing in the boss's square. |

Sense, speed and attack timers are given by the table's columns, not by me; the forum thread says some flag
meanings were still being tested (section 10).

### Non-enemy AI
| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | Other adventurers / ghosts that speak | None as live AI: champions are in mirrors and freed by the player (manual) | none needed |
| N2 | Shopkeepers | None in this game (memory: no trading) | none |

## 6. Goals and achievements

- **Win**: take the staff, fuse it with the gem from the deepest floor, destroy the final ruler; or leave with the staff for the shallow ending (Wikipedia). **Lose**: all four champions dead; or starvation.
- Achievements in our own words:
  1. Free a first champion from a mirror.
  2. Free all four of a party.
  3. Reincarnate one champion.
  4. Resurrect one champion.
  5. Cast any spell.
  6. Cast a spell using all four symbol kinds.
  7. Make a healing potion.
  8. Kill your first creature.
  9. Kill ten creatures without anyone being hurt.
  10. Drink from a fountain.
  11. Eat a creature's remains.
  12. Sleep until morning without being woken.
  13. Open a locked door with a key.
  14. Survive a pit fall.
  15. Reach the bottom floor.
  16. Reach the third skill rank in any class.
  17. Lock a monster behind a door that then hits it.
  18. Recover a stolen item from a thief.
  19. Win with a party of one.
  20. Win without any champion dying.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Dungeon Master" | "Keepdelver" style generic title; typed by the prompt (menu title) |
| Hero Theron, the grey wizard Lord Chaos, "Grey Lord", "Lord Order" | New cast: a young lamp-keeper, a hollow regent; `game/` new record text |
| The Firestaff and the Power Gem | A "cinder rod" and "heart stone" items; same fuse rule |
| The 24 champion names and bios | 24 new heroes drawn from our own hero models; stats ours |
| Symbol names (LO UM ON EE PAL MON; YA VI OH FUL DES ZO; VEN EW KATH IR BRO GOR; KU ROS DAIN NETA RA SAR) | Our own 24 symbols with new names (6 per kind) and a new spell chart |
| Exact spell list (fireball = fire + flight etc.) | Our own list: same grammar of kinds, different symbols and results |
| Every creature name in section 5 and their pictures | Section 5 replacements |
| The 14 specific levels, their maps, puzzles, key positions | New hand-made levels using the same building blocks |
| Hall of Champions, mirrors, level 7 tomb | A "roll hall" of statues, a different vault |
| Original music and sound | Our `sounds.json` sets |

Not-allowed list for a builder: copying any original map, puzzle sequence, symbol name, spell recipe, creature name,
hero name or bio, or the plot; using the original box art or fonts; any original music.
Flag for owner: the "6 symbols in 4 kinds" grid is a trademark-like feature; kept as mechanic, renamed and re-sized
when possible.

## 8. Match against what we already have

Base: **block sandbox** (first person, real time, creatures, items, hearts and hunger bars, crafting) is closest;
the walking sim has the level and goal rules but no combat. The grid-locked movement, party, mouse hand actions and
turn buttons are new. Many rows score at most 50 because the base is free-moving.

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person grid view, 4-way facing | first person eye 1.6 m with free mouse look | 25 | Snap yaw to four directions and positions to 1 m cells |
| M2 Six move buttons | WASD walking | 20 | Replace smooth motion with one-cell steps and 90-degree turns |
| M3 Party of up to four | none (one body) | 0 | New party object with four champions |
| M4 Formation rows, swapping | none | 0 | New |
| M5 Party leader hand | none | 0 | New |
| M6 Party slowest-member speed | none | 0 | New |
| M7 Champions turn to face threats | none | 0 | New |
| M8 Mouse hand picks up/throws | `Sandbox use/dig` clicks | 30 | Click picks from a view; throwing needs new code |
| M9 Wall controls (lever, button, lock) | `lever` and door use, key items `opens` | 45 | Add wall facing check and key-on-lock drag |
| M10 Inventory slots per champion, 17 pack | 36-slot bag | 35 | New per-champion slot map |
| M11 Examine / eye | none | 0 | New |
| M12 Carry load kg | none | 0 | New |
| M13 Container items | chests, 27 slots | 60 | Chest in hand opens |
| M14 Save | sandbox save | 55 | New data for party and grid |
| M15 Real-time melee actions menu | melee hold-click, 0.45 s | 25 | Needs per-action cost and time |
| M16 Action list grows with skill | none | 0 | New |
| M17 Bare-hand actions | hand dmg 1 | 25 | Add three actions |
| M18 Ranged weapons + ready-hand ammo | bow (draw, arrow) | 45 | Reload from quiver, ready hand |
| M19 Throwing weapons | none | 0 | New |
| M20 Body-part wounds | none | 0 | New |
| M21 Health, stamina, mana bars | hearts only | 25 | Add stamina and mana |
| M22 Stamina drain/capacity | hunger | 20 | Different |
| M23 Monster facing/backstab | none | 0 | New |
| M24 Door as weapon | placed doors | 25 | Add damage on closing |
| M25 Poison | none on player | 0 | New |
| M26 Syllable spell casting | none (`magic_staff` model only) | 0 | New |
| M27 Four influences x six symbols | none | 0 | New |
| M28 Power/element/form/class rules | none | 0 | New |
| M29 Spell failure and practice | none | 0 | New |
| M30 Potion making | none | 0 | New |
| M31 Mana regen | hunger regen | 15 | New |
| M32 Torch and light | torches, light level | 70 | Torches only burn held; add timer |
| M33 Skill rises with use | experience bar | 20 | Replace with per-skill counters |
| M34 Six attributes | none | 0 | New |
| M35 Food and water bars | hunger | 55 | Add water bar and status penalty |
| M36 Sleep restores | bed sleep | 50 | Sleep without bed, wake on attack |
| M37 Resurrect/reincarnate | none (death bundle) | 10 | New |
| M38 One death not the end | death bundle | 10 | New |
| M39 Doors, plates, switches | doors, `pressure_plate` prop, lever prop | 40 | Grid puzzle logic needed |
| M40 Teleporters, pits | `fall damage` | 20 | Teleporter new |
| M41 Sound clues | sounds.json | 60 | Positional audio absent |
| M42 Fluxcage + staff finale | none | 0 | New |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Giant scorpion | hostile melee (`giant_beetle` hostile) | 45 | Grid steps and poison missing |
| E2 Swamp slime | `slime` neutral | 50 | |
| E3 Giggler | none (thief) | 10 | Steal item rule |
| E4 Wizard's eye | ranged flyer (`dragon` flier only) | 25 | New flyer |
| E5 Pain rat | wolf pack, hostile | 55 | |
| E6 Ruster | none | 10 | Corrosion |
| E7 Screamer | passive | 50 | Slow, food drop |
| E8 Rock pile | none | 15 | Armour class |
| E9 Ghost | none | 5 | Non-material |
| E10 Golem | hostile heavy (kiln maw) | 30 | Immunity data |
| E11 Mummy | zombie | 70 | |
| E12 Black flame | none | 5 | |
| E13 Skeleton | skeleton_warrior hostile | 60 | |
| E14 Couatl | none flyer | 15 | |
| E15 Vexirk | ranged + teleport | 40 | Combine |
| E16 Worm | hostile | 55 | |
| E17 Trolin | goat/rat | 50 | |
| E18 Wasp | none flyer | 15 | |
| E19 Animated armour | hostile | 40 | |
| E20 Materializer | teleport | 30 | |
| E21 Water elemental | none | 5 | |
| E22 Oitu | hostile | 55 | |
| E23 Demon | hostile | 55 | |
| E24 Dragon | `dragon` (one per realm) | 35 | New breath rules |
| E25 Final ruler | boss code, unused | 20 | |
| P1-P18 patterns | creature traits in `creatures.cpp` | 35 avg | Sensing, ranged, teleport, climb exist; no non-material, thief, absorb |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 14 stacked levels | fixed level, `next` chain | 40 | Chain works; no stairs or pits |
| F2 Maze of one-square corridors | voxel world, level editor blocks | 40 | Hand-built blocks |
| F3 Hall of champions pick | none | 0 | New menu |
| F4 No map | none | 100 | Nothing to build |
| F5 Gate order: staff, gem, fuse | key items | 30 | |
| F6 Alternate ending | none | 10 | |
| F7 One save slot | save | 60 | |
| F8 Dark lit look | PS1 renderer, light | 60 | |
| F9 Menu | main menu | 70 | |

Counts: 42 mechanics rows, 25 + patterns AI rows, 9 feature rows. Score at 80+: about 1 (F4) of roughly 77, 1%.

## 9. To build (everything under 80)

### Code
1. **Grid-step party game mode** (view snap, six buttons, formation, leader): lifts M1-M7.
2. **Four-champion stats**: health, stamina, mana, food, water, six attributes, four skills, per-champion inventory: M10-M12, M20-M22, M33-M38.
3. **Real-time action menus and weapon action lists**: M15-M19, M23-M25.
4. **Syllable spell system** with power/element/form/class data: M26-M31.
5. **Creature traits missing**: thief, non-material, levitate, absorb, corrode, projectile caster, front/back row, door bash: E3, E4, E6, E8, E9, E12, E14, E18, E21.
6. **Dungeon pieces on a grid**: stairs, pits, teleporters, plates, door types, wall controls: M9, M39, M40, F1.
7. **Finale rules**: fusion and cage seal: M42, E25.

### Model / art
1. 25 enemy rows reuse models; a new "Hollow Regent" model.
2. Wall switches and lever pictures, torches, fountain, altar.
3. Symbol icons for 24 spell symbols.

picture wanted: a screen layout mock of the party panel, action buttons, spell row and view, for the HUD builder.

## 10. Not verified

- **Looked up**: Wikipedia (platforms, copies, endings, interface, 24 champions, 1987 release); the original manual (stats, bars, example numbers 97/118, 106/110, 2/3, name limits 7 and 19, 17 backpack slots, food/water rules, sleep, spell grammar and symbol meanings); a community forum table of creature records (all armour, health, move, attack, sight values; the thread says label meanings may be swapped and the final-ruler rows are partly duplicated); a walkthrough site (level headings 13 and 14, staff on level 7, fluxcage rule); a blog playthrough (door trick, rear-attack tip, multi-class heroes).
- **From memory**: monster names mapped to the forum rows (rows 3, 4, 8, 12, 14, 17, 19, 20 are best guesses), the corrosion, thief and poison details, the level size, the ending screen, throwing weapon kinds, trap kinds, run length, the exact hit and time numbers for actions, torch burn times, door kinds, whether some creatures come in groups.
- **Our project**: WHAT_WE_HAVE only; no code opened.
- The claim "1% at 80+" counts only the "no map" row; every other row needs building.
