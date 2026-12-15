# valorant: bot plan (B1, run valorant-match-81208)

Owner request, 8 Dec 2026: the tactical bots in our "valorant" match work the way the Counter-Strike bots do. This file is the plan for B2 (ore-game-programmer). Title stays `valorant`, exactly. Names in our code and data stay ours (charge, device, site, choke, seat; our agents, maps and guns from `library/matching/out/valorant.json`). No "kiln" in any new name. Every other seat is an AI.

## 0. Sources and the source rule

**SOURCE RULE (binding):** the leaked repository `perilouswithadollarsign/cstrike15_src`, its mirrors and forks were NOT opened, fetched, searched or quoted. No code, identifier, data table or comment from it is in this plan. Every search below that could reach code hosts was run with GitHub, GitLab and similar hosts blocked or with the allowed domain limited to `gdcvault.com`. No pastebin dump of a game data file was opened.

Tags used on every item:
- **[OPENED n]**: a page opened in this session and read; n is the source number below.
- **[DECK p.N]**: Michael Booth's GDC 2004 slide deck (source 1), read from its own decoded text on 8 Dec 2026 (B1r citation check). N is the PDF page, which equals the number printed at the foot of the page; each page holds two slides. Same grade as OPENED. (This replaces the earlier [EXTRACT 1] tag, which came from search-engine snippets of the deck; every one was checked against the page text.)
- **NOT SOURCED**: no public source was read for it. These items are designed by us, and the plan says "(ours)".
- **(ours)** marks every interpretation, number or design choice of ours, including those built on a sourced fact.

| # | Source | What happened | What it supports |
|---|---|---|---|
| 1 | Booth, "The Official Counter-Strike Bot", GDC 2004 slide deck, `https://media.gdcvault.com/gdc04/slides/making_of_official.pdf` (also reached through `https://www.gdcvault.com/play/mediaProxy.php?sid=1022878`, which redirects to it) | OPENED in B1r: downloaded with curl (HTTP 200, 1.53 MB), text extracted per page with `pdftotext` (29 numbered pages), read in full, then the copy deleted. (B1 had only search-engine extracts of it.) | Nav areas, edges and attributes (p.4); movement features (p.7); A* cost with jump/crouch/ladder and danger, safest or fastest route (p.11); stuck detection and un-sticking, attention targets, hearing, game events (p.12); field of view, view drift (p.14); spring/damper view model (p.15); what to decide on (p.16); danger and morale (p.17); aim pipeline (p.18); weapon proficiency rules, head aim, hiding and sniping spots (p.20); retreat spot rule (p.21); sneaking to a noise, follow-the-leader (p.22); radio calls and talk rules (p.23); per-bot variation incl. teamwork (p.24); map learning (p.25); personalities incl. weapon preferences (p.26); four difficulty levels (p.27); deferring to and praising the player (p.28) |
| 2 | GDC Vault session page, "The Making of the Official Counter-Strike Bot", `https://gdcvault.com/play/1013625/The-Making-of-the-Official` | OPENED | The bot was built to play in a human-like way by modelling human limits such as reaction times and attention prioritization |
| 3 | "Zbot commands", `https://nebulos.net/dl/nebulos/cs/zbot.html` (community reference for the Condition Zero / 1.6 bot) | OPENED | `bot_difficulty` 0 to 3 (easy, normal, hard, expert; only new bots take it), `bot_quota`, `bot_allow_*` weapon classes, `bot_allow_rogues` (a rogue runs and guns and refuses radio orders), nav editing: one-way connect (two-way unless a jump-down), crouch and jump area flags, splice for slopes, `bot_nav_analyze` computes approach points and encounter spots, `bot_quicksave` skips analysis (then bots do not look round properly), `bot_show_danger` draws each area's danger per team, `bot_walk`, `bot_stop` |
| 4 | Steam discussion "BotProfile.db settings, what do they do?", `https://steamcommunity.com/app/730/discussions/0/2934616148055943634/` | OPENED (one question post, no answers) | Only the names of profile settings: Skill, Rank, Aggression, Cost, VoicePitch, ReactionTime, AimFocusInitial, AimFocusDecay, AimFocusOffsetScale, AimFocusInterval, LookAngle (accel, stiffness, damping, normal and attacking). No meanings |
| 5 | Steam group post linking the slide PDF, `https://steamcommunity.com/groups/p_nm/discussions/0/522730075468755846` | OPENED | Only two links to copies of the deck (both failed, below) |

**Pages that failed to open (items that depended only on them are NOT SOURCED):**
- Valve Developer Community: `https://developer.valvesoftware.com/wiki/Navigation_Meshes`, `.../wiki/Bots`, `.../wiki/Nav_Mesh_Editing`, `.../w/index.php?title=Navigation_Meshes&action=raw`: HTTP 403 on every try. No VDC page was read.
- `https://www.dropbox.com/s/ykexusl5ew710kh/GDC2004_Booth_Michael_The_Official_Counter-Strike_Bot.pdf?dl=1`: Dropbox error page.
- `http://files.aigamedev.com/insiders/GDC2004_Booth_Michael_The_Official_Counter-Strike_Bot.pdf`: DNS failure. `web.archive.org` copy: the fetch tool may not use it.
- `https://counterstrike.fandom.com/wiki/Bot`: HTTP 402.
- Steam guides `https://steamcommunity.com/sharedfiles/filedetails/?id=126699221`, `?id=2489476865`, `?id=898696469`: HTTP 429.
- `https://steamsolo.com/guide/counter-strike-condition-zero-bot-commands-and-navigation-mesh-editing-the-definitive-guide-counter-strike-condition-zero/`: navigation only, no guide body.
- `https://www.shacknews.com/article/25989/counter-strike-bot-qa`: news teaser only, no interview text.
- `https://cdn.fastly.steamstatic.com/apps/valve/2009/ai_systems_of_l4d_mike_booth.pdf` (a later Booth talk): fetched, binary not decodable; nothing used.

Count over the 40 items of part (a), each counted once under its main source: **10 OPENED** (A2, A5, A18, A20, A21, A22, A29, A38, A39, A40), **25 DECK** (A1, A3, A4, A6, A7, A8, A9, A10, A11, A12, A13, A14, A17, A19, A23, A24, A25, A26, A27, A28, A30, A32, A35, A36, A37), **5 NOT SOURCED** (A15, A16, A31, A33, A34), **0 EXTRACT** (B1r, 8 Dec 2026: all 21 former EXTRACT items were checked against the deck's own text and now carry page numbers; A12, A17, A27 and A28 gained a deck sentence; A13 and A29 lost their unsourced parts). When an item has a sourced core, it is counted under that core. Its unsourced parts (every number, range and trigger) are marked NOT SOURCED in the text, and there are 17 of them, in A5, A6, A8, A9, A10, A12, A14, A17, A18, A21, A22, A23, A25, A27, A28, A30, A32.

## (a) How those bots are built

### Navigation
- **A1 Nav areas.** The walkable world is cut into 2D walkable areas that a path may cross anywhere, joined along their edges (two-way, one-way or ladder links). An area can carry flags such as jump, crouch and "danger", and important scenario places such as a bomb site. [DECK p.4] Crouch and jump flags set by hand in the editor; a "splice" makes a joining area for slopes. [OPENED 3]
- **A2 Connections.** A link goes one way; editors link both ways unless the step is a jump down. [OPENED 3]
- **A3 Hiding spots.** When a bot decides to hide, guard a place or snipe, it takes a hiding spot near it. All hiding spots give cover; some are also flagged as sniper spots because of long sight lines. The search for "near" walks the mesh breadth-first, because straight-line distance misleads; the maximum search range depends on the current behaviour, and a spot already taken is skipped. [DECK p.20]
- **A4 Approach points.** Found automatically per area (the analysis step computes them [OPENED 3]); used as places a bot directs its attention, along with its current target, hiding spots, the last place a foe was known, foe noises and ladders. [DECK p.12] Map learning finds them automatically. [DECK p.25] Without the analysis bots do not look round the world properly. [OPENED 3]
- **A5 Encounter spots.** Computed by the same analysis step. [OPENED 3] How bots use them: NOT SOURCED.
- **A6 Danger per area.** When a team mate dies, danger is added to the areas near it; danger decays with time, is added to path cost, and its weight differs per bot personality, so routes vary round to round. [DECK p.17] The danger cost depends on whether the bot wants the "Safest" or the "Fastest" route; crossing jump, crouch and ladder areas also costs more. [DECK p.11] Danger is kept per team (drawn in two colours by `bot_show_danger`). [OPENED 3] Amount, radius and decay rate: NOT SOURCED.
- **A7 Map learning.** A bot added to a new map spends a few minutes learning it: it samples the map, merges the samples into areas with a greedy algorithm, writes a navigation file, and finds hiding spots and approach points. [DECK p.25] (We do not need this: our nav is built from the level at load.)
- **A8 Path following.** Bots must handle corners, irregular edges, small obstacles, ledges, gaps, drop-offs, doors, ladders, crouch vents and breakables. [DECK p.7] Stuck detection watches the average speed over a short time window; to get free a bot makes a random "wiggle", then adds a random jump after a short while. [DECK p.12] Look-ahead and repath timing: NOT SOURCED (ours).

### Behaviour (states and what changes them)
- **A9 Hide / hold / guard / snipe** → take a nearby hiding spot (A3). [DECK p.20] When to choose it: NOT SOURCED (ours: the holding side with no foe in sight; the attackers after a plant).
- **A10 Retreat.** A retreating bot takes a nearby hiding spot that no known foe can see and that is nearer its friends than any foe; if every spot is seen, it takes the one seen by the fewest foes. [DECK p.21] Trigger: NOT SOURCED (ours: health below the row's `retreat` share with a foe in sight).
- **A11 Follow.** A follower repaths to the leader from time to time, matches the leader's walk or run, and takes cover near the leader when the leader hides; guessing where a leader is going is harder when the follower walks in front ("taking the point"). [DECK p.22]
- **A12 Attack.** Weapon rules in a fight: switch to a pistol instead of reloading; a sniper switches to a pistol when the target is very close, a shotgun when it is very far; zoom scoped weapons when it pays; throw grenades well ahead. [DECK p.20] The state structure itself: NOT SOURCED (ours; the aim rules are A25-A28).
- **A13 Investigate a noise.** Bots look toward foe noises and the last known foe positions. [DECK p.12] A bot that is alone or has very few team mates left and hears a foe nearby goes to investigate, walking silently ("sneaking"), and tells the team it hears something. [DECK p.22]
- **A14 Plant, defuse, fetch the device.** Defusing the bomb is one of the game's scenarios [DECK p.1], and bots react to scenario announcements such as the bomb being planted [DECK p.12]. Scenario objectives are one of the inputs to deciding what to do. [DECK p.16] Task order, who carries, who escorts: NOT SOURCED.
- **A15 Escape the blast.** NOT SOURCED (ours; not in the deck).
- **A16 Hunt.** NOT SOURCED (ours; not in the deck).
- **A17 Idle / choose task.** A bot decides what to do from scenario objectives, danger, morale and teamwork [DECK p.16]; the behaviour runs as several concurrent state machines, each state with enter, update and exit steps [DECK p.28]. The priority order: NOT SOURCED (ours).
- **A18 Buy.** Weapon classes a bot may buy or use are switched per class (`bot_allow_pistols`, `_shotguns`, `_sub_machine_guns`, `_rifles`, `_machine_guns`, `_grenades`, `_snipers`, `_shield`). [OPENED 3] The buy rule itself: NOT SOURCED.
- **A19 Defer to humans.** By default bots leave the key scenario job to a human player so the player feels in charge. [DECK p.28]
- **A20 Rogues.** With rogues allowed, a bot sometimes goes rogue: it runs and guns and refuses radio orders. [OPENED 3]

### Senses
- **A21 Vision.** Bots see only what is in their field of view, and the view turns independently of movement. [DECK p.14] Field of view, sight range and line-of-sight numbers: NOT SOURCED. The bot models human limits, including attention priority. [OPENED 2]
- **A22 Recognition / reaction delay.** Reaction time is one of the human limits modelled [OPENED 2]; it is better at higher difficulty but stays human at the top [DECK p.27], and it varies from bot to bot [DECK p.24]. Numbers: NOT SOURCED.
- **A23 Hearing.** Bots hear noises, with the heard place randomized and noises prioritized, and look toward foe noises [DECK p.12]; when sneaking (A13) they walk silently and report what they hear to the team [DECK p.22]. Ranges for steps and shots: NOT SOURCED.
- **A24 Events.** Bots react to events such as scenario announcements, injuries, kills, bullet impacts and breaking windows. [DECK p.12]

### Aim
- **A25 Aim pipeline.** Pick a point on the target, add an aim offset made again from time to time by skill, add a view drift, then turn the view with angular forces (not a snap). [DECK p.18] The profile has aim-focus settings (initial, decay, offset scale, interval) and look-angle settings (accel, stiffness, damping, normal and attacking). [OPENED 4: names only] What each number does: NOT SOURCED.
- **A26 Aim point.** The head by default, except with some sniper rifles, shotguns and the knife. [DECK p.20]
- **A27 Settle time and tracking error.** The view turns by acceleration through a spring/damper model, and the spring is made stiffer while aiming; view drift is a separate layer on top of looking and aiming. [DECK p.14, p.15] Settle times and error sizes: NOT SOURCED (ours).
- **A28 Burst and spray control by range.** A rifle fires in bursts when the target is far away. [DECK p.20] Spray control and burst lengths: NOT SOURCED (ours).

### Profile and morale
- **A29 Profile.** Each bot has a profile with settings including Skill, Rank, Aggression, Cost, ReactionTime, voice pitch and the aim settings. [OPENED 4: names only] Bots differ in aggression, skill, teamwork, reaction time and morale [DECK p.24], and an editable bot "personality" holds behaviour attributes, weapon preferences, skin and voice [DECK p.26].
- **A30 Morale.** Each bot's morale goes up with kills, objectives done and rounds won, down with deaths and rounds lost, and decides whether it rushes or camps. [DECK p.17] Scale and step sizes: NOT SOURCED.

### Team play
- **A31 Roles per round.** NOT SOURCED (ours; not in the deck).
- **A32 Site choice and stated intent.** Bots say what they mean to do, e.g. that they will guard a named bomb site or plant the bomb. [DECK p.23] How a site is chosen: NOT SOURCED (ours).
- **A33 Rush timing against the other team's arrival time.** NOT SOURCED (ours; the deck only says morale decides rush or camp, A30).
- **A34 Guarding the planted device.** NOT SOURCED beyond A9 (guard → hiding spot) (ours).
- **A35 Radio calls.** Bots call foe sightings and how many foes are left, react to team mates' calls for backup and to a friend's death, and to a friend firing, and vary their phrases so no line repeats twice running; they avoid talking over friends, repeating what mates said, or talking too often. [DECK p.23]
- **A36 Congratulating the player.** Bots now and then praise the player for a kill. [DECK p.28] (left out, see (f))

### Difficulty
- **A37 Four levels.** Easy, Normal, Hard, Expert scale reaction time, aim, an extra delay before firing, and weapon proficiency; Easy has poor reactions, "terrible aim", a long extra delay, poor weapon proficiency and worse weapon choice; Hard has no extra delay; Expert has very good but human reactions and excellent aim. [DECK p.27] Set by `bot_difficulty` 0 to 3, which only bots made after the change take. [OPENED 3]
- **A38 Debug switches.** `bot_stop` (all bots stand and stop responding), `bot_walk` (all bots walk). [OPENED 3] (ours: the check scenes freeze foes the same way, see (e) item 1)
- **A39 Bot count.** `bot_quota` keeps a number of bots in the game. [OPENED 3] (we have fixed seats: nothing to do)
- **A40 Analysis needed for looking.** Without the analysis step (approach points) bots do not look round properly. [OPENED 3] (ours: this is why A4's "look at approach points" is in Part 2)

## (b) What we already have (read 8 Dec 2026, uncommitted tree)

Rule: extend the one bot system (`Bots`/`Brain` in `bots.*`, the seat brain `brain()` in `tactical.cpp`, `Nav` in `paths.*`, `Match` in `match.cpp`); no second copy of any mechanic. "ours" = our translation.

| Item | Ours today | Status | Where (file:line, function) | What to do (ours) |
|---|---|---|---|---|
| A1 areas | A* over stand points on a 0.5 m grid (`Arena::floor_at` / hits), not polygons | have (different form) | `paths.h:2-17, 53-99` `Nav::ask/step/follow` | keep; no area mesh |
| A2 one-way links | `Nav::Link {from,to,cost}`; the map's pads set as links, cost `pad_s` x walk speed | have | `paths.h:68-70`, `paths.cpp:221 Nav::set_links`, `tactical.cpp:2601-2606` | none |
| A3 hiding spots | record `cover` points (bots pick one within `pick` m facing the foe, hide/peek, flank); tactical maps have `chokes` and per-site `hold` | have in part | `cover.h:2-14, 37 Cover::bot`, `bots.cpp:263`; `tactical.cpp:1863-1866` (site hold) | extend: a hold spot per bot = the site's `hold` + `spread_at(mate_index)`; no breadth-first spot search (left out) |
| A4 approach points / look | bots face their walk direction when no target | missing | `bots.cpp:288` (want_yaw) | extend: `Brain::look` (INF default); tactical sets it to the nearest choke of its site; `want_yaw` uses it when no target and standing |
| A5 encounter spots | none | missing | | left out |
| A6 danger | none | missing | `paths.cpp` cost in `Nav::_expand` | extend `Nav`: per-team coarse danger cells (4 m), `danger_add(team, at, amount)`, decay, added to the step cost when a job carries a team; empty = no change |
| A7 map learning | nav from the level at load | not needed | `Nav::setup` | none |
| A8 path following | Route with repath, stuck and jitter timers | have | `paths.h:45-51, 86` `Nav::follow` | none |
| A9 hold | defenders go to the site's `hold`; rotate to a site where mates see foes within 40 m | have | `tactical.cpp:1863-1876` (`brain`) | extend with A4 look |
| A10 retreat | hurt: to a health pickup, else straight away from the foe | extend | `bots.cpp:261, 266-267` | extend: hurt with a foe in sight and the world has cover points → the cover point the foe cannot see, nearest a team mate (A10 rule); else as now |
| A11 follow | `help` order: goal = caller's place + spread; `ping` order | have in part | `tactical.cpp:1281-1301 obey`, `1235-1278 give_order` | extend: escorts follow the device carrier (goal = carrier + `spread_at`) |
| A12 attack | close in / back off / strafe / crouch-and-fire; reaction gate, cone, bursts | have | `bots.cpp:271-278, 287-317` | see A25-A28 |
| A13 noise | `Bots::noise` tells foes in range the spot; a remembered foe is hunted ("hunt where it was") | have | `bots.cpp:319-324, 279`; gunfire `316` (`hear` 25 m); steps `282-286` (`steps` 20 m in the record); map sounds `tactical.cpp:1738 make_noise` | keep; the moving side forgets memories on purpose (`tactical.cpp:1893-1897`); add the "heard" call (A35) |
| A14 plant / defuse / fetch | site_for errand (push site by round, one lurker), carrier fetch (`charge_retriever`), plant/defuse by standing in the site | have | `tactical.cpp:1102-1111 site_for/goal_for`, `1918-1919`; `match.cpp:448-482` (plant/defuse), `552-564 charge_retriever` | extend: carrier priority and escort (Part 1) |
| A15 escape | out of a foe ability's harm (`answer_before`, `way_out`); nothing for the device blast | missing for the blast | `tactical.cpp:800-819 way_out/escape`, `1933`; blast `match.cpp:487-496` (radius 6, damage 40 defaults) | extend `brain`: fuse low → leave the radius (Part 2) |
| A16 hunt | "hunt where it was" | have | `bots.cpp:279` | none |
| A17 idle / choose | the if-chain priority in `_think` and `brain` | have (implicit) | `bots.cpp:266-281`, `tactical.cpp:1842-1938` | write the priority as (C26.3) below; no new state machine |
| A18 buy | `bot_buy` budget rule by `eco`; `bot_tiers` limits classes | have | `tactical.cpp:1509-1536` | none |
| A19 defer to human | a human attacker gets the device reserved | have | `match.cpp:528-550 reset_charge` (`charge_reserved`) | none |
| A20 rogues | none | missing | | left out |
| A21 vision | front arc `arc`, range `sight`, always within 2 m, wall rays, smoke, blind, cover; `scan_n` foes a step | have | `bots.cpp:192-211`; `tactical.cpp:2945 Tac::unseen` | none for bots; the auto-player does NOT use it (balance cause H1, (e)) |
| A22 reaction | `b.on < sk.react` blocks the first shot; a new target resets `on` | have | `bots.cpp:227, 230, 298` | none |
| A23 hearing | gunfire `hear` m, running steps `steps` m, quiet walk silent | have | `bots.cpp:282-286, 316, 319-324`; `game.cpp:1732` (player steps) | none |
| A24 events | sightings told to mates within `squad` m | have in part | `bots.cpp:208-210` | extend: a team mate's death adds danger (A6) |
| A25 aim pipeline | error `aim`→`steady` over `settle` s, new error every 0.25 s eased at 0.15 a step, turn limit `turn` deg/s | have | `bots.cpp:288-295`; auto-player `guns.cpp:801-818` | none |
| A26 aim point | chest (0.6 x height) | extend | `bots.cpp:23 chest`, `197 pos` | skill-row key `head` (share of shots at 0.9 x height; default 0 = as now) |
| A27 settle | as A25 | have | `bots.cpp:291-294` | none |
| A28 burst / spray | burst `[a,b]`, `pause`, gun pattern pulled down by `comp`; crouch at >15 m with a gun that steadies crouched | have in part | `bots.cpp:300-307, 315, 271-278`; `game/bots.json:3-8` | extend: skill-row key `tap_m` (beyond it, burst = 1-2; default 0 = as now) |
| A29 profile | skill rows (react, aim, steady, settle, turn, sight, arc, memory, pause, cone, comp, burst); rank row picks the row, `cast`, `eco`, `squad` | have in part | `bots.h:40`, `bots.cpp:31-37`; record rows `cinder`/`inferno` (`library/prompts.json:119562-119595`); `tactical.cpp:1115-1123 row_at`, `1853` | aggression, teamwork: missing (aggression = morale start, ours; teamwork left out) |
| A30 morale | none | missing | | extend `Brain` with `morale` (Part 2) |
| A31 roles | agent roles at the select (comp); in play: breacher = team's second bot, rope holder = last bot, lurker = every 4th | have in part | `tactical.cpp:1108, 1825-1839` | extend: carrier + two escorts (Part 1) |
| A32 site choice / intent | attack site = round mod sites; defenders spread k mod sites; `go` order at round start | have | `tactical.cpp:1102-1110, 1438-1444` | add the "hold {site}" intent line (Part 2) |
| A33 rush timing | split-spawn gathering only | missing | `tactical.cpp:1884-1892` | morale decides rush or wait (Part 2); the arrival-time estimate is left out |
| A34 guard planted | after a plant every attacker's errand is the planted site's middle | extend | `tactical.cpp:1104` | hold spots round it, looking at its chokes (Part 2) |
| A35 radio | calls: enemy, enemies (n), device, planted, low, last, drop; orders go/hold/rotate/save/plant/defuse/push/fall_back/help/ping with replies, two variants each | have in part | `tactical.cpp:1176-1192 DEFAULT_CHAT`, `1370-1418 team_talk`, `1422-1457 ai_team` | add calls "heard" and "guard"; pick a variant other than the seat's last (A35) |
| A36 praise | none | missing | | left out |
| A37 difficulty | four rows in `game/bots.json` (easy, normal, hard, top) + the record's `cinder`/`inferno`; rank ladder picks one; `match_skill` fixed at agent lock | have | `game/bots.json:3-8`; `tactical.cpp:1853`; `tactical.h:194` | none (attack delay = `react` + `pause`) |
| Glide | bots glide when falling with the passive | have | `tactical.cpp:2204-2207` | routes never choose a drop over 3 m (`paths.h:54` `drop = 3`): extend `NavBody` with its own drop for glide bodies (Part 3) |
| Zip line / pads | `shortcut()` to a pad, rope or line end when much nearer the errand; rides by `climbing` | have | `tactical.cpp:1807-1823, 1899-1917` | check only (Part 3) |
| Crouch pose | `Brain::crouch` → state "crouch" → clip `crouch_idle` | have | `creatures.cpp:521`, `motion.cpp:11-12` | check only (Part 3) |
| Casting | `think_casts`: one try per 1.5 s, rank `cast` share, rules in `wants()` | have | `tactical.cpp:1588-1697` | count casts per state (Part 3) |

**Modes that use the bot system (each must keep working; every new key defaults to today's behaviour):**
1. The tactical match, the "valorant" record (`tactical.cpp brain()` → `Bots::think`), the only record in `library/prompts.json` with a `"bots"` key (`prompts.json:119559`).
2. Any walking-sim record that takes the mechanics whose record snippet has `"bots"`: `cover` (`library/mechanics.json:90`), `team-play` (`:314`), `bot-opponents` (`:420`), `spectator-camera` (`:539`), `voting-round` (`:541`); also `ammo-unlimited` (`:84`), `ammo-clip-reload` (`:87`) and `quiet-walk` (`:595`) list `bots.cpp` in their code.
3. The block sandbox's creatures (`bots.h:2-3`: both worlds; `Mobs::update` at `creatures.cpp:491` calls `Bots::think`; Nav on voxels).
4. The match shell for other records (`match.h`: `Bots::attach` on seats; `Match::creature_brain` fallback at `tactical.cpp:1846`).
5. The walking-sim auto-player's gun hand (`guns.cpp:757 Guns::_bot`), which reads the bots' skill row only inside a tactical match (`guns.cpp:801`).
6. Checks: `bots_checks.cpp` and `cover_checks.cpp` in `--sim checks`, `nav_checks` (`paths.h:101`), `--sim tactical_checks`.

## Priority when behaviours conflict (Guide book C26.3; ours)

One order, read top to bottom each step; the first that applies wins. It is the order the existing code already follows (`brain()` then `_think`), with the new items slotted in:
1. Out of a foe ability's harm, or out of the device's blast radius when the fuse is short (Part 2) (`answer_before`, `way_out`).
2. Detained, stunned, on a rope or line: nothing else (`tactical.cpp:1899-1906`).
3. Hurt below `retreat` with a foe in sight: retreat (A10).
4. On the site with the device (carrier) or on the planted device (defender) and no foe in sight: plant / defuse (stand still).
5. A foe in sight: fight (the carrier keeps walking to the site and fires on the move; Part 1).
6. An order from the team's caller (`obey`).
7. The errand: fetch, carry, escort, guard the planted device, hold a site, rotate.
8. The holding side only: a heard or remembered foe → investigate / hunt.
9. Nothing: stand at the hold spot and look at the approach (A4).

## (c) How abilities fit (the original has none; all ours)

Abilities go through the one existing path: `think_casts` (`tactical.cpp:1664-1697`) → `wants()` rules (`1588-1662`) → `Tac::cast`. No new caster. Per state, the rules that may fire (the rule names are the record's `"bot"` values):

| Bot state (priority above) | Rules that cast | Aim point |
|---|---|---|
| Buy phase | none (cast() refuses; charges are bought by `bot_buy`) | - |
| Errand, moving side (attack before the plant, defence after it) | `choke` (smoke the chokes on the way within 12 m), `push` (recon when 4-30 m from the site), `entry` (into the site, 4-15 m) | the choke, else the site |
| Carrier and escorts at the site | `entry`, `decisive` (Part 1 keeps these firing while the carrier plants: the escorts cast, the carrier does not) | the site |
| Hold (defence before the plant) | `hold` (traps and walls after 2 s, near the site), `push` (recon 3-25 s into the round) | the site's nearest choke |
| Guard the planted device (attack after the plant) | `hold` (now true for the attackers too: Part 2 treats "guarding" as holding), `planted` (a foe on the site) | the choke, the foe |
| Retake / defuse (defence after the plant) | `choke`, `entry`, `decisive` (moving side flips at `wants()` line 1595) | chokes, the site |
| Fight (a foe in sight) | `seen`, `decisive`, `choke` (holding side) | the foe |
| Retreat (hurt) | `ally_hurt` (mends), `soul` (when hurt) | self, the orb |
| Team mate down near | `ally_down` (revive) | the body |
| Investigate a noise | none new (left out: a recon cast toward a heard spot) | - |
| Escape the blast | none (left out: a dash toward the way out) | - |

Gates kept: the rank row's `cast` share, one try per 1.5 s, no cast while suppressed, detained or phased. One change (Part 3): `t.fired["cast <state>"]++` beside the existing per-mechanic counts, so the match output shows casts by state.

## (d) Check lines and balance targets

All lines print through `vm()` (`tactical_checks.cpp:650`), so each starts `valorant_match ` and is PASS/FAIL by `check()`. Each staged scene freezes every seat it does not use (A38's `bot_stop`, ours: dead or parked in its spawn, then the scene prints `note: nearest foe %.1f m`). Numbers in "want" are ours.

| # | Behaviour | Exact line (printf form) | Must show |
|---|---|---|---|
| T1 | teleporter (existing, fixed scene) | `feature map-teleporter: a one-way pad sends the player to its end, loud %d; the auto-player takes a pad toward its errand: with links %d, without %d (want >=1, 0)` | 1; >=1; 0 |
| T2 | auto-player senses | `bots auto-player sight: a foe 10 m behind it is shot at %d, behind a wall %d, in front in the open %d (want 0, 0, 1); first shot after %.2f s (want >= the row's react %.2f)` | 0, 0, 1; first >= react |
| T3 | carrier | `bots carrier: the device carrier reaches the site %d with a foe it has lost behind it, chases it %d; the plant starts %.1f s after it arrives (want 1, 0, <=1.0)` | 1, 0, <=1.0 |
| T4 | escort | `bots escort: %d team mates within 8 m of the carrier for %d%% of its walk (want >=2 for >=60%%)` | >=2, >=60 |
| T5 | sight (bots) | `bots sight: a foe 10 m behind seen %d, in front behind a wall %d, in front in the open %d (want 0, 0, 1); first shot after %.2f s (want >= react %.2f)` | 0, 0, 1 |
| T6 | danger | `bots danger: a team mate's death raises its team's danger there to %.2f (want >=1.00), %.2f after 20 s (want <0.40); that team's next route avoids it %d, the other team's route is unchanged %d (want 1, 1)` | as written |
| T7 | look at approach | `bots hold look: a defender with no foe faces its site's nearest choke within 30 deg for %d%% of 5 s (want >=70)` | >=70 |
| T8 | hearing a shot | `bots hearing: a shot 20 m away behind a wall: a holding defender turns to it in %.1f s and walks to it %d; a shot 30 m away heard %d (want <=1.5, 1, 0)` | <=1.5, 1, 0 |
| T9 | hearing steps | `bots steps: a running foe 15 m away heard %d, the same foe walking quietly heard %d (want 1, 0)` | 1, 0 |
| T10 | retreat | `bots retreat: hurt below %.0f%% with a foe in sight it goes to a cover point the foe cannot see %d, nearer a team mate than the foe %d (want 1, 1)` | 1, 1 (scene adds two cover points) |
| T11 | morale | `bots morale: start %.2f, after 3 kills %.2f, after 3 team deaths %.2f (want up, down); high morale leaves spawn in %.1f s, low in %.1f s (want <=3, >=6)` | as written |
| T12 | guard | `bots guard: after the plant %d of %d attackers hold within 12 m of the device facing a choke, %d stand on it (want >=2, 0)` | >=2, 0 |
| T13 | retake | `bots retake: with the device planted and no attacker left, a defender defuses %d in %.1f s (want 1, <= fuse)` | 1 |
| T14 | escape | `bots escape: %.1f s of fuse left, too little to defuse: defenders outside the blast %d of %d, attackers outside it at the blast %d of %d (want all, all)` | all |
| T15 | radio | `bots radio: a heard shot is called %d, a defender says the site it holds %d, a seat repeats its last line %d (want 1, >=1, 0)` | 1, >=1, 0 |
| T16 | aim point | `bots aim: at 12 m error at first sight %.1f deg, after settle %.1f deg (want first > after); head shots %d%% for a row head share %d%% (want within 15 points)` | as written |
| T17 | spray by range | `bots spray: bursts average %.1f shots at 25 m and %.1f at 8 m (want <=2.5, >=4)` | as written |
| T18 | crouch pose | `bots crouch: in a fight past 15 m with a gun that steadies crouched it crouched %d times, its clip crouch_idle %d (want >=1, 1)` | >=1, 1 |
| T19 | glide | `bots glide: a bot with the glide passive routes over a %.1f m drop %d and lands unhurt %d; a bot without it does not route there %d (want 1, 1, 0)` | 1, 1, 0 (scene drop 4-6 m) |
| T20 | zip line | `bots zip line: a bot whose errand is past the line rides it %d; one whose errand is nearer on foot does not %d (want 1, 0)` | 1, 0 |
| T21 | casting by state | match output line, not a check: `BOTCASTS|push %d|hold %d|guard %d|retake %d|fight %d|retreat %d` | each >=1 over a match on Layout 01 |

**Balance targets (ours; the numbers are NOT SOURCED):** measured over the 13-map sweep (`--sim valorant_match <seed> 40 <map>` for each of the 13 maps), from the existing `MAPROW` and `TEAMROW` lines plus one new per-match line `BOTROW|attack rounds %d|plants %d|plants in attack rounds %.0f%%|defuses %d|kill ratio team 0 to team 1 %.2f`:
- **Rounds:** neither team above 60 percent of all rounds over the sweep (the owner's number); no single map 13-0 or 0-13.
- **Kill ratio** team 0 : team 1 between 0.8 and 1.25 over the sweep (ours: today about 3 to 1; the ratio shows the cause even when rounds look even).
- **Plants:** in 40 to 70 percent of attack rounds over the sweep, and no map below 25 percent (ours). Why: in a plant-and-defuse round the device is the reason to fight at a site; when the attackers reach the site with it even half the time, the round's second half (plant, retake, defuse, escape) shows up in most matches. Under 25 percent (Layout 01 today: 1 in 18, 6 percent) means rounds are decided by a wipe before anyone reaches a site and the core loop is missing; over 70 percent means the defence does not hold. The bots' A30 morale and A9 hold already push the number between those ends.
- **Defuses:** in at least 15 percent of planted rounds (ours), so T13's behaviour happens in real matches.
- **Reduced-skill pass (Guide book B29.1):** once, the sweep on 3 maps with the auto-player's team at the `easy` row: the auto-player's team must still win at least 3 rounds a match (beatable, not hopeless).

## (e) Open bot items this job takes over

| Open item | Cause found (file:line) and what to do (ours) | Plan part |
|---|---|---|
| Failing `map-teleporter` check: `with links 0, without 0 (want >=1, 0)` | The scene (`tactical_checks.cpp:2687-2733`) parks only the other team's SEATS at their spawn (`2698-2699`). The auto-player's gun hand picks a target with `Mobs::threat(me, 30)` (`guns.cpp:765`), which by default needs no line of sight (`creatures.cpp:1516-1528`, `clear` false) and takes ANY creature `hostile()` calls a foe (`creatures.cpp:544-552`: team different from `my_team`, or a hostile kind with no team), so something within 30 m (F5 read 6 m) turns its errand into "shoot the ...". Fix the scene, not the rule: before both runs, put every living creature that `hostile()` calls a foe at the far spawn or kill it, and print `note: nearest foe %.1f m` from `threat(home, 200)`. Must print `with links >=1, without 0` | Part 1 |
| Balance: the auto-player's team wins about 13-3 with three times the kills | Measured causes to confirm first (ours, from reading): H1 the auto-player's target choice sees through walls and all round (`guns.cpp:765`, no `clear`, no front arc), while bots need arc, sight range and a clear line (`bots.cpp:205`); H2 the auto-player fires whenever on target, without the bots' burst, pause and cone limits (`guns.cpp:822-825` vs `bots.cpp:298-315`); H3 health: print each seat's starting health with shield once per round and confirm the player's and the bots' match (`tactical.cpp:1855` for bots; the player's at `tactical.cpp:1490`); H4 orders were team 0 only (fixed in F5, recheck by order counts per team). Fix H1 and H2 in the auto-player's tactical block only (`guns.cpp:801-818`): `threat(me, sk.sight, true)` and the row's `arc`, and fire in the row's bursts with its pause. Then T2 and the balance sweep | Part 1 |
| The auto-player now uses the bots' skill row | Done in F4 (`guns.cpp:801-818`). Keep; T2 proves its sight is the bots' too | Part 1 |
| Plants per round (Layout 01: 1 plant in 18 rounds) | The carrier fights like everyone else: `_think` "close in" (`bots.cpp:271`) pulls it off its way, and nothing keeps team mates with it. Carrier priority (priority 4-5 above), two escorts (A11 follow), plant on arrival. T3, T4, `BOTROW` plants | Part 1 |
| Gliding | Bots already glide when falling (`tactical.cpp:2204-2207`), but no route ever leaves a ledge higher than `drop` 3 (`paths.h:54`). Give `NavBody` its own drop (glide bodies 8 m; default = `cfg.drop`, so every other mode is unchanged). T19 | Part 3 |
| Zip line use | Exists (`tactical.cpp:1911-1916`; F1: 31 rides on Fractur3). Only a check is missing. T20 | Part 3 |
| Spray | Pattern and `comp` exist (`bots.cpp:302-307`); range-aware bursts missing. `tap_m` row key. T17 | Part 3 |
| Crouch pose | Exists (`creatures.cpp:521`, `motion.cpp:11-12`); not proven by a line. T18 | Part 3 |

Not taken here (level edit, not bot code): the L0tus quiet drop (`library/layouts/levels/valorant/l0tus.json` item 155 has no way up) stays in the coder round's list.

## (f) Build order for the coder

**Three parts, in this order, each its own small round (one build each; a second build only for a compile error); then V2's one full pass.** Each part runs only `--sim tactical_checks`, `--sim checks` (to see `bots_checks`, `cover_checks`, `nav_checks` unchanged: only the 8 old failures), and matches on its maps. Every new record key has a default that keeps today's behaviour, so modes 2-6 above do not change.

### Part 1, about 60 minutes: the gate and the balance
- Files: `engine/game/tactical_checks.cpp` (teleporter scene; T2-T4; `BOTROW` line), `engine/game/guns.cpp` (`Guns::_bot` tactical block only: sight with `clear`, front arc, bursts and pause), `engine/game/tactical.cpp` (`brain()`: carrier keeps its errand and fires on the move; two nearest attackers get goal = carrier + `spread_at`; a health print once per round under the check flag).
- Check lines: T1, T2, T3, T4; `MAPROW`, `TEAMROW`, `BOTROW`.
- Maps: Layout 01 (plants), B1nd (pads), Pear1 (was 13-1/13-3).
- Done when: T1-T4 pass; on those 3 maps the auto-player's team wins no match by more than 13-7 and the kill ratio is under 1.5. If Part 1 alone reaches the balance and plant targets on the 3 maps, Part 2's morale and danger stay in, but its tuning is light.

### Part 2, about 90 minutes: the Counter-Strike behaviours
- Files: `engine/game/paths.h`, `paths.cpp` (per-team danger cells: add, decay, cost; empty = no change; `nav_checks` stays green), `engine/game/bots.h`, `bots.cpp` (`Brain::look`, `Brain::morale`; retreat to a cover point unseen by the foe and nearer a mate; look at `look` when standing with no target), `engine/game/tactical.cpp` (`brain()`: hold look at the site's choke; investigate a heard foe on the holding side only; morale start = 0.5, +0.1 a kill, +0.15 a plant or defuse, +0.1 a round won, -0.1 a team death, -0.1 a round lost, clamp 0..1 (ours); morale > 0.6 → leave spawn at once (rush), < 0.4 → wait 6 s at spawn then go (ours); guard the planted device: attackers' goal = the planted site's `hold` spots facing a choke; escape: when `fuse` < `defuse_s` + walk time to the device, defenders leave to 1.5 x blast radius, and attackers leave it when `fuse` < 3 s; a death adds danger at that spot for its team; `DEFAULT_CHAT` calls `"heard": "Heard something {where}"` and `"guard": "Holding {site}"`, said by `team_talk` with a variant other than the seat's last).
- Check lines: T5-T15.
- Maps: Layout 01, Hav3n (three sites, rotations), L0tus (was 0-13 / 13-2).
- Done when: T5-T15 pass; on those 3 maps plants are in 40-70 percent of attack rounds and no match is decided 13-3 or worse.

### Part 3, about 60 minutes: aim, spray, glide, proofs
- Files: `engine/game/bots.h`, `bots.cpp` (skill keys `head` and `tap_m`, read in `read_skill`, default 0), `library/prompts.json` (the "valorant" record's `bots.skills` rows only: `head` 0.2 at `cinder` to 0.5 at `inferno`, `tap_m` 20; `game/bots.json` unchanged, so other modes keep their aim), `engine/game/paths.h`, `paths.cpp` (`NavBody` drop), `engine/game/tactical.cpp` (glide body drop from the passive; `fired["cast <state>"]`), `engine/game/tactical_checks.cpp` (T16-T21).
- Check lines: T16-T21.
- Maps: Fractur3 (zip line, split spawn), Breez3, B1nd.
- Done when: T16-T21 pass and the 3 maps keep Part 1 and 2's numbers.

### Then
V2 runs the full pass once on the Part 3 build: `ore_tests`, `--sim tactical_checks`, `--sim checks`, both parity tools, the 13-map sweep (all RESULT PASS, refused 0) and the balance targets in (d), plus the reduced-skill pass on 3 maps.

### Deliberately left out (smallest change set)
- A polygon nav mesh, breadth-first hiding-spot search, approach and encounter spot analysis (A1, A3, A4, A5): our grid nav plus the maps' drawn `chokes` and site `hold` spots stand in for them.
- The arrival-time estimate for rush timing (A33, NOT SOURCED): morale decides rush or wait.
- Rogue bots (A20), praise for the player (A36), a per-bot teamwork number and weapon preference (A29).
- A recon cast toward a heard noise and a dash out of the blast ((c)).
- Per-personality weight on danger (A6): one weight for all.

## Guide book rules this plan follows (Planning lines)
- **C26.1** decisions from data: bots read range and timing from the gun kinds (`range`, `rpm`, pattern) and the abilities' own data (`wants()` reads each ability's `do` range).
- **C26.2** human limits: reaction delay (`react`), turn rate, aim error that settles; Part 1 gives the auto-player the same limits.
- **C26.3** one priority order for conflicting behaviours (above).
- **C26.4** strong bots attack and leave openings: high morale rushes; top rows still burst and pause.
- **B29.1** the reduced-skill pass in (d).
- **B19.2 / B13.4**: the rank ladder picks the bots' row from the player's rank (matching by skill, kept as it is); bots are not scaled during a match (`match_skill` fixed at agent lock, `tactical.h:194`).

## Status: PARKED, not started (owner's order, 8 Dec 2026 16:47)
No part of this plan has been built. B2 is not dispatched. The open bot items and their failing check lines are in `valorant_match_build.md`, section "Parked for the owner". Sections (a) to (f) above are approved as research (accuracy 92, detail 91) and wait for the owner; the section below is his design and comes first where the two differ.

## Owner's design, 8 Dec 2026 (for the parked bot job, to be done with the owner)
In the owner's words, as relayed by the main session:
- The AI should feel like a reinforcement-learnt AI that went through enough generations to play the game like a human.
- It reacts to sound cues.
- It smokes off entrances when enemies are rushing in.
- It rotates if it hears people.
- It changes strategy if the same one keeps losing.
- It has set strats such as rush A, split A, fake A, play contact.
- Defence finds key positions that feel advantageous to hold and is sometimes aggressive.
- It understands how to retake a site and when to play retake.

Not yet mapped to parts or check lines (to be done with the owner). Where sections (a) to (f) already touch one of these, for whoever picks this up: sound cues and rotating on a heard foe are A13, A23 and T8, T9; smoking an entrance is the `choke` cast rule in (c); key positions to hold are A3, A9 and T7; retake is T13. Set strats, changing a strategy that keeps losing, a defence that is sometimes aggressive and "when to play retake" have no item above.
