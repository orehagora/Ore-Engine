# Breakdown: Armored Core (1997 PlayStation, single-player missions plus two-player versus; the first game only)

Facts came from Wikipedia (game page), the Raven Republic wiki page for the first game (part categories, arena, versus), and search summaries of a 1997 equipment FAQ and Giant Bomb. Our side comes from `library/titles/WHAT_WE_HAVE.md`.
This covers the first game only, not Project Phantasma (it added the arena), Master of Arena or any sequel. Numbers not found are marked "(memory)".

## 1. Core idea

A third-person mech game in two halves. In the garage you build your fighting machine from separately bought parts under a weight limit, spending money earned in missions. In the field you pilot it in open 3D levels, boosting, aiming with a lock-on system, shooting guns, missiles and lasers, and getting paid (minus ammunition and repair costs) when the job is done. You pick from a list of jobs, and the jobs you take change which others stay open. Take away the part-by-part build, or the pay-minus-costs loop, and it stops being this game.

## 2. Mechanics

### Camera and view
- **Third-person chase view** behind the machine, with the machine's own turning being slow; turning speed was widely criticised (Wikipedia).
- **Lock-on**: the fire-control part locks the nearest target; shots track it within range (memory; the FCS part category is confirmed by Raven Republic).
- **Two-player versus**: split screen or two-console link cable (Raven Republic, Wikipedia).

### Movement
- **Walk and boost**: ground walking, a booster for fast dashing and short flight (memory for the exact moves); leg type decides speed and jumping (Wikipedia: swap legs for speed).
- **Energy**: a generator supplies an energy meter that boost and energy weapons drain (memory; not confirmed in sources read).
- **Overheat**: none known in this game (memory); it does not appear in the sources.
- **Weight limit**: every part has a weight and a support limit; going over makes the machine unable to function (search summary of the 1997 equipment FAQ); legs are the exception to the total (same FAQ).

### Build and economy
- **Part categories**: ten: head, core, arm, fire control, boosters, generators, back units, right-arm units, left-arm units, optional parts (Raven Republic).
- **Parts**: more than 130 parts in the shop; most are on sale from the start, some open by conditions (Giant Bomb search summary). Combinations "in the very high millions" (a reviewer, Wikipedia).
- **Armour points (AP)**: a hit-point number for the machine; shown in the part sheet (search summary).
- **Money**: pay per mission rises with progress; ammunition and repairs are deducted from the pay, even on a failure (Wikipedia). Buying and selling is blocked while in debt (search summary).
- **Weapon kinds**: guns, rocket launchers, lasers, missiles and melee blades (Wikipedia). Weapon numbers (ammo, reload, damage) not looked up (memory).
- **Shop and network**: jobs and shopping are done through a computer network menu (search summary).

### Missions
- **Job list**: about 50 missions (a review cited in Wikipedia); several are offered at once and you choose the order; some choices close others, so the story branches (Wikipedia, search summary).
- **Mission goals**: destroy targets, defend, escort, reach a spot (memory).
- **Difficulty**: later missions are harder (Wikipedia).
- **Environments**: open levels from desert bases to space stations; enemies can arrive from any side (Wikipedia).
- **Pass and fail**: complete the goal; lose when the machine's armour reaches zero or the time/ammo condition fails (memory).
- **Ranking**: the pilot climbs a rank ladder by completing missions; there is no arena in the first game (Raven Republic, search summary).

### Menus, saving, unlocks
- **Garage menu**: part lists, stats, preview; weights and totals shown (memory).
- **Save**: memory card (memory).
- **Unlocks**: new parts and jobs open by progress (search summary).
- **Controls**: pad; two-stick style mixes (memory).

## 3. Themes and features

- Hard-science, industrial mecha fiction: corporations, mercenary pilots, a wartime future (memory).
- Tone: cold, quiet, mechanical; synth and noise music (memory).
- Environments: desert bases, ice, city ruins, space stations (Wikipedia, memory).
- Modes: mission mode, two-player versus (Wikipedia).
- Customisation as the main reward.

## 4. Level layout and count

- **Count**: about 50 missions (Wikipedia, memory for the exact value); there is no fixed number of maps since several missions reuse one map with different goals (memory).
- **Layout style**: open, mostly flat, outdoor arenas with scattered buildings and enemies; some are indoor corridor bases; a space-station set. Roughly 1-5 minutes per mission (memory).
- **Progression**: pick from the available list; completing a mission pays and may open or close others; the story has branches (Wikipedia).
- **Versus**: large varied arenas, praised by reviewers (Wikipedia); how many (memory).
- **Run length**: about 15-25 hours to see most branches (memory); one run less.

## 5. Everything with AI

All enemies have one behaviour set: sense the machine, move, fire. Numbers per kind are not looked up (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Small combat vehicles (tanks, trucks) | Drive on the ground toward the player, stop and fire a cannon at range; low armour; roll in groups (memory) | `wheel_sentry` and `mech_walker` small, retinted |
| A2 | Helicopters and flyers | Fly in circles, fire missiles in volleys; vulnerable to lock-on (memory) | `security_drone`, `tiny_ufo` |
| A3 | Fixed gun emplacements | Do not move; fire at the first sight within range; high armour (memory) | `turret` |
| A4 | Mobile small mechs (the common enemy) | Walk toward the player, fire rifle or rockets, strafe sometimes (memory) | `robot_guard` retinted, `haunted_armour` shape is NOT used |
| A5 | Heavy mechs | Slow, strong armour; heavy cannon; dangerous at close range (memory) | `armoured_ogre`-sized `stone_golem` retinted |
| A6 | Missile drones and mines | Fly or float to the machine, explode on contact (memory) | `hover_mine` |
| A7 | Enemy pilots (rival armoured cores) | Assembled like the player from parts: boost, lock on, fire; each different loadout; used for key missions and the ranking (Wikipedia: "Cores and vehicles") | new model: modular kit mech, three body kits mixed |
| A8 | Mission bosses (huge machines, large ground bases) | One big machine with weak points; patterned fire; several phases (memory) | `mech_walker` large and new model "giant spider crane" |
| A9 | Allies (escort or fellow pilots) | In some missions an ally unit fights beside you or must be escorted (memory) | `robot_guard` retinted, pet logic |
| A10 | Versus opponent | A human; here an AI | AI player: builds a random loadout within the weight limit, boosts, strafes, retreats when low on armour |
| A11 | Network operator / client voices | Text and menu only | Text strings |

## 6. Goals and achievements

- Win: finish the job list and climb to the top of the pilot ranking (memory). Lose a mission: armour at zero or the goal fails; money is still deducted.
- Achievement kinds (our words): finish the first mission; finish 10 missions; finish all missions of one branch; buy a first part; carry the heaviest allowed build; finish a mission with full armour; finish one without spending ammunition cost; earn a high payment; clear a debt; win a versus round; reach the top pilot rank; destroy a rival pilot; destroy a boss machine; unlock a new part; finish with only one weapon; finish with melee only; finish in the shortest time; see both branches; save the game; build a flying leg set.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and "Raven", the pilot name, "Nest", the network and its corporations | Own names: pilot "chassis driver", "dispatch" network, our firms |
| The part names, stats and the exact 130-part list | Our own part kinds (head, core, arms, legs and the rest) with new names and stat tables, written from scratch |
| The mission list, maps, branching story and dialogue | Style rules in section 4; our own jobs, maps and story |
| The enemy machine designs and the rival pilots | A1-A9 retinted or new models |
| The garage and HUD look | Our PS1 flat style |
| Music and sound | Original |

Not-allowed list for a building agent: no original mission, map, part list, pilot, firm, enemy design, story text, music or voice; no part stat table copied.

## 8. Match against what we already have

Base it would run on: the **block sandbox** (combat, ranged creatures, bolts, health, boss bar, armour, saving) but it is first person only and a voxel world. The walking sim has the third-person camera and fixed levels but no combat. Either base needs real work (route a: third person in the sandbox; route b: combat on fixed levels).

### Mechanics

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person chase camera | `main.cpp camera` at `cam.offset` (walking sim) | 50 | Needs to exist where combat is; no orbit |
| M2 Lock-on to targets | `Mobs::pick` (crosshair pick) | 10 | Pick nearest in view and hold |
| M3 Slow turning | mouse look yaw | 40 | Limit turn rate by a part number |
| M4 Walk (legs decide speed) | `mover` speed, accel, jump | 60 | Speed values per leg part as data |
| M5 Boost dash and short flight | none (dash sound only) | 5 | Thrust with energy cost, gravity change |
| M6 Energy meter from generator | hunger meter (`survival.cpp tire`) | 25 | A refilling meter drained by boost and energy guns |
| M7 Weight limit | none | 0 | Part weights, total vs limit, block play when over |
| M8 Armour points | player health 20 hearts | 60 | Higher numbers; per-part armour sum |
| M9 Part categories (ten slots) | one armour slot, tool slots | 10 | Ten equipment slots; part records as data |
| M10 Part shop and sell | trading list (item swaps, no money) | 15 | A money shop with stock |
| M11 Money, mission pay, ammo and repair deductions | none (no money) | 5 | Wallet, pay table, cost counters |
| M12 Debt rule | none | 0 | Wallet may go negative; block shop |
| M13 Guns | `bow.cpp` (first person, arrows) | 30 | Rate of fire, ammo, spread; third-person aim |
| M14 Rockets and missiles | creature bolts, burst arrow (3 m blast) | 30 | Lock and track; blast radius exists |
| M15 Lasers | none | 10 | Beam and energy cost |
| M16 Melee blade | melee hit 0.45 s, 3.5 m reach | 55 | Blade arc with energy |
| M17 Mission list and choice | `next` chain only | 15 | A menu of jobs with locks |
| M18 Mission goals (kill, defend, escort, reach) | walking sim goal, achievements | 20 | Goal types as data |
| M19 Mission end: pay or fail | LEVEL CLEAR, death rules | 35 | Result screen with money |
| M20 Branching unlocks | achievements (`achievements.cpp`) | 25 | Flags that close and open jobs |
| M21 Garage screen with stats and weight | crafting/bag screens (mouse-driven) | 35 | Equipment screen is new; click UI exists |
| M22 Open outdoor maps and indoor bases | endless chunks, fixed levels, `box->vox` | 40 | Hand-built level records; no real maps for a mech |
| M23 Memory card save | sandbox save JSON | 55 | Save wallet, parts, branch flags |
| M24 Two-player versus | none | 0 | Replace by AI (A10) |
| M25 Rank ladder | experience level | 15 | Rank by missions |

### AI things

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Ground vehicles | ranged creature, `wheel_sentry` | 40 | Keep range, aimed bolts; path stuck behind walls |
| A2 Helicopters and flyers | dragon circling, flyer motion set | 30 | Orbit and volley; dragon breath fan exists |
| A3 Fixed turrets | `turret`, ranged creature | 55 | Fixed shooter data; `turret` model exists |
| A4 Small mechs | `robot_guard`, hostile creature | 40 | Walk toward, fire; no strafing |
| A5 Heavy mechs | `stone_golem`, data attacks | 40 | Slow heavy hit; windups exist |
| A6 Missile drones and mines | `hover_mine`, boomer blast | 55 | Fly and explode: boomer-style `self_destruct` area |
| A7 Rival pilots | none | 15 | AI that boosts, strafes, locks on |
| A8 Mission bosses | boss code, dragon | 30 | Weak points and phases new |
| A9 Allies | pet taming (`_pet`) | 40 | Follow and fight; escort rule new |
| A10 AI versus player | sandbox bot (`_plan`) | 20 | Needs a mech-fighting plan |
| A11 Operator text | text label | 40 | Strings |

### Features and layout

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 About 50 missions | game records | 15 | Many records and a job menu |
| L2 Open outdoor level | `endless smooth world` with props | 50 | Flat terrain exists; mech-scale props |
| L3 Indoor bases and space stations | `scifi_corridor_wall`, `airlock_door`, `station_ring` pieces | 55 | Level records |
| L4 Branching story | none | 5 | Flags and text |
| L5 Garage HUD (armour, energy, ammo) | sandbox bars | 30 | Add ammo and energy bars |
| L6 Sound set (explosions, shots, lock) | sound ids shoot, explosion, hit | 60 | Existing ids; add lock-on beep |
| L7 Music | two loops | 10 | New tracks |
| L8 Versus arenas | none | 5 | Open arenas as records |

Counts: mechanics 25 rows, AI 11 rows, features 8 rows = 44 rows. At 80 or more: 0 of 44 (0%).

## 9. To build (everything under 80)

Code (ordered by what it unblocks):
1. **Combat in the third-person base**: third-person camera with turn rate, lock-on, aim (M1-M3, M13-M16, A1-A8).
2. **Mech movement**: boost, energy meter, weight-limit rule, leg stats (M4-M7).
3. **Money loop**: wallet, shop with sell, mission pay and cost deductions, debt rule (M10-M12).
4. **Equipment system**: ten slots, part data tables, armour sum, garage screen (M8, M9, M21).
5. **Mission system**: job list, goal kinds, locks and branching, result screen (M17-M20, L1, L4).
6. **Mech enemy AI**: strafing, aimed volleys, weak-point bosses (A4, A5, A7, A8).
7. **AI versus pilot** that builds and fights (A10, M24).

Model / art:
- Modular mech part kit: heads, cores, arms, legs, boosters, weapons (a six-by-six mix-and-match set); A7 and A8 new models; mech-scale outdoor props.
- picture wanted: a single sheet of one mech assembled from three body kits, to settle scale and parts.
- Original music and lock-on and boost sounds.

## 10. Not verified

- **Looked up**: Wikipedia (release, mission count from a review, pay, environments, weapon kinds, parts, versus, turning criticism); Raven Republic wiki (ten part categories, no arena, versus link); search summaries of a 1997 equipment FAQ and Giant Bomb (weight limit, 130 parts, debt, AP, network).
- **Still from memory (14)**: energy meter and boost behaviour, absence of overheat, lock-on, mission goals, pass and fail conditions, enemy behaviours and their numbers (A1-A9), weapon numbers, garage detail, save, controls, level counts and length, mission and versus arenas, run length, story setting.
- **Our side**: read only WHAT_WE_HAVE; no code opened. Which base is closer is a judgement: this breakdown picks the sandbox because it holds all combat code.
- **Owner decisions**: the build-your-machine-from-parts gimmick is the game's trademark; kept as mechanics with new names, part designs and looks.
