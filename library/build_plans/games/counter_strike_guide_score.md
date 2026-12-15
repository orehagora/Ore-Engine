# counter-strike: Guide book score

Scored: planning gate, brief counter_strike_brief.md (job A3, run counter-strike-91209). Method: GUIDE_BOOK.md (yes 1, partly 0.5, no 0, n/a with reason). Chapters B, C, D, N, J, I. Section numbers are the brief's.

## Planning score

| Chapter | Applicable checks | Points | Percent |
|---|---|---|---|
| B Game Essence | 46 of 62 | 36.5 | 79.3 % |
| C Planning and Game Design | 44 of 73 | 34.5 | 78.4 % |
| D Design Specifics | 26 of 61 | 21.0 | 80.8 % |
| N Game Concepts | 32 of 53 | 25.0 | 78.1 % |
| J UI | 21 of 47 | 15.5 | 73.8 % |
| I Audio | 18 of 29 | 12.5 | 69.4 % |
| Total | 187 of 325 | 145.0 | 77.5 % |

Result: FAIL (needs 80 % overall and no unfixed no in B). B has four nos: B17.1, B17.3, B20.1, B29.1. Adopting the fixes below (about 10 nos and 25 partlies) lifts the total above 85 %.

n/a basis: one fixed bot level and no difficulty menu (B05.x, B24.1; scope, section 1); no bosses, errands, story, cutscenes, sequel, customization or per-character mechanics (original has none: B13.2, B25.1, C08, C13.2-4, C19.2, C21, C24, C27); no respawn (B14.3); no tutorial in the original (C02.3, C10, D12); no hit-stop, squash or shake patterns in a tactical shooter (D01.1, D04, G09; sections 14); no stick, ledges, side views (D05, D08, D11.1-2); fixed left-hand key set, so no remap (C20.2, J11, J03.6); one language (J02.1, J08.2); no battle track, original tunes or hardware sound (I01, I07, I08, I12, I13); hitscan, no fast projectiles (N11.2); one mode (N09.2).

## Chapter B: nos (must be fixed for the gate)
| Rule | Where in brief | Fix |
|---|---|---|
| B17.1 | Opening paragraph, section 7 | Add "Audience: players of competitive tactical shooters, keyboard and mouse, left-hand keys" and tie bot level normal, 5 v 5 and the pistol-first round to it |
| B17.3 | Section 7 bots | Add a beginner and an expert rating (1 to 5) for the main challenges: aiming, recoil control, economy, retake, with the bot level's effect on each |
| B20.1 | Opening paragraph | One sentence: competition (5 v 5 rounds), chance (random bomb carrier, side, seeded spread), imitation (bots trade and copy buys), vertigo (clutch 1vN, last seconds of the fuse) |
| B29.1 | Section 15 | Add a check: "a new player on the pistol round survives the freeze, buys, and finishes the first 3 rounds; auto-player at reaction 0.7 s completes a match" |

## Chapter B: partly
| Rule | Where | Fix |
|---|---|---|
| B01.1 | Sections 2, 14 | State that planting and retaking force entry to the site circle; time-out wins are the attackers' penalty |
| B02.1 | Section 13 | Name a stressor and a release per phase: freeze release, plant stress, round_end release |
| B02.3 | Whole brief | Add a "Why fun" line per mechanic row in section 13 or 15 |
| B04.1 | Section 1 | Name the main source of fun: the duel plus the buy decision, with the bomb clock around it |
| B06.1 | Section 5 | State that the known movement tricks (air strafe, crouch jump, spray control) are kept, not patched out |
| B07.2 | Section 8 | Add one optional tight passage per map (shed gap, stair head) that tempts a skilled player and punishes a miss |
| B10.2 | Sections 3-6 | Add a push and pull table: rule, who pushes, who pulls |
| B13.1 | Section 2 | Name the difficulty peaks and dips by economy phase: pistol round, eco, full buy, force buy, overtime |
| B14.2 | Section 13 | Add the player-death effect: 1 s greyed view and the killer's name, then spectate in 20 f |
| B19.2 | Section 7 | State what skill level the single bot tier targets (a typical player at 40 to 50 % round wins) |
| B22.1 | Section 14 | Replace the claim "each verb has reward and risk" by a table of verbs (shoot, plant, defuse, throw, buy, knife) with reward and risk |

## Chapter C: nos and partlies
| Rule | Where | Fix |
|---|---|---|
| C09.2 | Section 10 | no: add an animation key-pose list with frame numbers (reload, draw, knife swing, plant crouch, throw) |
| C25.1 | Section 9 | no: team colours teal and red are also marked by the ATK / DEF letters and the helmet versus cap shape |
| C25.2 | Section 10 | no: state that operators and interactables (bomb, kit, doors) read in greyscale against the sheet convention |
| C01.2 | Section 1 | partly: add "game speed is tied to the 60 step rate, not to render rate" |
| C02.2 | Section 1 | partly: the first control is the buy menu; state that WASD works at once inside the spawn barrier |
| C05.3 | Section 4 | partly: name the on-screen height of an enemy at 25 m in pixels |
| C07.1, C07.2 | Sections 1, 14 | partly: add a core action line with risk and reward each |
| C09.1 | Section 3 | partly: give draw, reload and knife timings in frames |
| C12.1 | Section 9 | partly: list the response to every key in each state (buy_menu, round_end, game_over, pause) |
| C15.2 | Section 13 | partly: say the reduce-shake option also turns off the 1.5 degree view nudge and weapon sway |
| C17.4 | Section 12 | partly: reveal the next achievements as old ones clear |
| C26.3, C26.4 | Section 7 | partly: state the bots' conflict priority (defuse over kill, bomb over survival) and that they leave openings (peek, reload) |
| C28.2 | Section 2 | partly: the first round shows the bomb carrier and a timed attack at once |
| C29.1 | Section 2 | partly: a pistol-round hint line under the buy grid for a first match |

## Chapter D: nos and partlies
| Rule | Where | Fix |
|---|---|---|
| D07.3 | Section 10 | no: tie the operator walk and run cycle to speed_mps by foot-planting rate |
| D18.2 | Section 6 | no: spin thrown grenades around an off-centre pivot |
| D18.3 | Section 6 | no: add a small wobble to grenade flight and bounce |
| D09.3 | Section 8 | partly: put site letters and a floor ring in the world at A and B |
| D13.4 | Section 5 | partly: seed the spread from the match clock so a restart cannot repeat it |
| D15.2 | Section 3 | partly: add a check that pistol and SMG rounds can win vs rifles through the money model |
| D18.1 | Section 6 | partly: see D18.2 and D18.3 |

## Chapter N: nos and partlies
| Rule | Where | Fix |
|---|---|---|
| N07.1 | Section 1 | no: add "Risk and reward: spend money on gear, enter the site, get paid more for each kill and round" |
| N08.3 | Section 10 | no: list the routine animations (reload, draw, plant, defuse, ladder) |
| N11.4 | Section 15 | no: add a frame-rate check on the busiest map (10 bots-free round with smoke, fire, flash together) |
| N01.2 | Section 2 | partly: tie the loss ladder to the audience line (B17.1) |
| N05.1 | Section 10 | partly: set a polish bar, since only five models are new and donors vary |
| N07.4 | Section 18 | partly: re-run balance after the final frame rate is fixed |
| N08.4 | Section 15 | partly: check fuse, defuse and round clocks on the target build |
| N10.1 | Section 2 | partly: say the pistol round and a short first round before full economy |
| N10.3 | Section 4 | partly: see C05.3 |
| N12.1 | Header | partly: one short phrase for the concept |
| N12.3 | Section 10 | partly: add per-operator needs across mechanics, animation, sound and look |

## Chapter J: nos and partlies
| Rule | Where | Fix |
|---|---|---|
| J03.1 | Section 9, 14 | no: pause lists only RESUME and key help; add VOLUME and SHAKE to the pause plate |
| J03.9 | Section 11 | no: separate music, effects and voice volume sliders on the pause plate |
| J04.1 | Section 9 | no: show a map name plate and a short bar while a match loads |
| J03.3 | Section 13 | partly: the reduce-shake option has no menu item; add it to the pause plate |
| J07.1 | Section 9 | partly: give each screen a different accent colour from the same amber palette |
| J13.1, J13.2 | Section 9 | partly: buy cell shows a one-line role (for example "close range, cheap") that does not repeat the name |
| J14.2 | Section 9 | partly: state that Enter on the title starts PLAY |

## Chapter I: nos and partlies
| Rule | Where | Fix |
|---|---|---|
| I03.1 | Section 11 | no: add a check on a small speaker for gunshot, bomb and steps |
| I03.2 | Section 11 | no: same check on good speakers |
| I09.1 | Section 11 | no: state that each impact cue peaks in its first 20 ms and is cued on the hit step |
| I09.4 | Section 11 | no: judge cues in a 10-bot busy mix, not alone |
| I05.1 | Section 11 | partly: the foley is realistic by choice; add a punch pass on headshot, hit marks and explosions |
| I06.3 | Section 12 | partly: add voice for jump, reload and knife effort |
| I09.2 | Section 11 | partly: add the one-sound-per-source rule at the bomb site |

## Rule-code re-check in counter_strike_fun.md
Checked against the book text: B14.1 (hand control back fast), D01.1 (freeze on hits and kills), D01.2 (the player's death unmistakable; checklist: tell what hit them and where, fits F14), D06.1 (cut non-playing time), H05 (screen shake), H06.1 (flashy hit marks), H06.9 (effects show rules), H10.1 (flashing for impact) are correct. G05 is wrong: it is Attack Poses; the damage flinch of F14 belongs to G10.1 (Damage Animations). Corrected in the fun file (F14 and the cross-check line). Note: F1's 6 f hit-stop on a headshot kill conflicts with brief section 14; the brief's accuracy exception wins.

## Planning re-score 1

Scored: revised brief counter_strike_brief.md (368 lines), only the checks that were no or partly in the first score. Section numbers and line numbers are the brief's. Rule text read in library/titles/guide_book/*.md.

New n/a (set aside in brief sections 1 and 14 for the owner's fixed rules, no options menu): J03.1 (was no), J03.3 (was partly), J03.9 (was no). Applicable J drops 21 to 18.

### Changed checks
| Rule | Old | New | Evidence in the revised brief |
|---|---|---|---|
| B17.1 | no | yes | Section 1 Audience line (l.11): audience, bot level, pistol round, 5 v 5 tied to it |
| B17.3 | no | yes | Section 7 ratings 1-5 beginner / expert for aim, recoil, economy, retake (l.84) |
| B20.1 | no | yes | Section 1 four forces (l.12), each with its game element |
| B29.1 | no | yes | Section 15 check 87, auto-player at reaction 0.7 s, 3 rounds (l.339) |
| B01.1 | partly | partly | l.13 forces site entry for plant and retake; shoot has no "reward only reachable inside danger" confirmation |
| B02.1 | partly | yes | l.262 stressor and release per phase |
| B02.3 | partly | partly | l.262 gives why-fun for 5 rows (F1, F4, F7, F9, F11) only, not every mechanic |
| B04.1 | partly | yes | l.10 main fun named; fall damage kept (l.56) |
| B06.1 | partly | yes | l.66 tricks kept, not patched |
| B07.2 | partly | partly | not changed; section 8 still lists chokepoints, no optional tight passage that punishes a miss |
| B10.2 | partly | partly | not changed; no push and pull table |
| B13.1 | partly | yes | l.27 peaks and dips by economy phase |
| B14.2 | partly | yes | l.262 1 s greyed view, killer's name, spectate in 20 f |
| B19.2 | partly | yes | l.83 typical player, 40 to 50 % round wins |
| B22.1 | partly | yes | section 14 verb list with reward / risk (l.265) |
| C09.2 | no | yes | l.191 key poses with frames |
| C25.1 | no | yes | l.169 ATK / DEF letters and helmet vs cap shape |
| C25.2 | no | partly | l.192 states greyscale reading but plans no greyscale screenshot check |
| C01.2 | partly | yes | l.10 |
| C02.2 | partly | yes | l.13 buy menu first, WASD at once |
| C05.3 | partly | yes | l.60 30 px at 25 m (checked: 1.83 m at 25 m, 60 deg fov, 480 px = 30 px) |
| C07.1, C07.2 | partly | yes | l.10 core action with risk and reward |
| C09.1 | partly | yes | l.48 timings in frames |
| C12.1 | partly | partly | l.169 lists four states, but "others ignored" gives no reaction, and the match state is not listed |
| C15.2 | partly | yes | l.261 option also turns off nudge and sway |
| C17.4 | partly | yes | l.250 next achievement revealed as one clears |
| C26.3, C26.4 | partly | yes | l.83 priority and openings |
| C28.2 | partly | partly | l.27 carrier named and timer line, but nothing shows the enemy as a threat early |
| C29.1 | partly | partly | l.27 hint line added; the single bot tier targets a typical player (l.83), not a forgiving start |
| D07.3 | no | yes | l.191 foot-planting rate |
| D18.1, D18.2, D18.3 | no / partly | yes | l.72 off-centre spin and wobble |
| D09.3 | partly | partly | no site letters or floor ring in the world; l.8 and l.143 only mark sites on the stage preview |
| D13.4 | partly | yes | l.66 seeded from the match clock |
| D15.2 | partly | yes | check 89, class win rate 20 to 80 % |
| N07.1 | no | yes | l.10 |
| N08.3 | no | yes | l.191 |
| N11.4 | no | partly | check 88 holds the step rate on the busiest map, but no frame-rate budget for effects and models |
| N01.2 | partly | yes | l.11 |
| N05.1 | partly | yes | l.192 polish bar 8/10 new, 7/10 donors |
| N07.4 | partly | yes | l.365 |
| N08.4 | partly | yes | check 88 |
| N10.1 | partly | partly | l.27 pistol round and short first round, but all controls (grenades, orders) are open at once |
| N10.3 | partly | yes | l.60 |
| N12.1 | partly | yes | l.10 concept phrase |
| N12.3 | partly | yes | l.192 per-operator needs (tint and cap only) |
| J03.1, J03.3, J03.9 | no / partly / no | n/a | set aside, no options menu |
| J04.1 | no | yes | l.169 map name plate and amber bar |
| J07.1 | partly | yes | l.169 accent per screen |
| J13.1, J13.2 | partly | partly | l.169 one-line role only on the buy cell; the other menu items have no help text |
| J14.2 | partly | yes | l.13 |
| I03.1, I03.2 | no | yes | packet S1 (l.364): small speaker and good speakers or headphones |
| I09.1 | no | yes | l.247 first 20 ms, cued on the hit step |
| I09.4 | no | yes | l.247 and l.364 busy 10-seat mix |
| I05.1 | partly | partly | l.247 punch pass on headshot, hit marks, explosions only; gunshots stay realistic |
| I06.3 | partly | partly | l.247 grunts at -12 dB, but no grunt rows in the cue table or voice counts |
| I09.2 | partly | partly | l.247 one-sound-per-source and ducking; no reverb tail limit |

### New per-chapter table
| Chapter | Applicable | Points | Percent |
|---|---|---|---|
| B Game Essence | 46 | 44.0 | 95.7 % |
| C Planning and Game Design | 44 | 42.0 | 95.5 % |
| D Design Specifics | 26 | 25.5 | 98.1 % |
| N Game Concepts | 32 | 31.0 | 96.9 % |
| J UI | 18 | 17.0 | 94.4 % |
| I Audio | 18 | 16.5 | 91.7 % |
| Total | 184 | 176.0 | 95.7 % |

### Remaining nos
None.

### Remaining partlies (16) with a one-line fix
| Rule | Fix |
|---|---|
| B01.1 | Add for shoot and throw: the reward (kill money, deny) is only reachable by being seen or exposed |
| B02.3 | Add a why-fun line for every mechanic row in section 15, not five rows |
| B07.2 | Add one optional tight passage per map (shed gap, stair head) that tempts a skilled player and punishes a miss |
| B10.2 | Add a rule / who pushes / who pulls table for sections 3 to 6 |
| C12.1 | List match-state keys too and give "others ignored" a small click or error cue |
| C25.2 | Add a greyscale screenshot check of each map with operators to packet C2 |
| C28.2 | Round 1 attack timer line plus a first bot contact cue that shows the defenders as the threat |
| C29.1 | Let the first match start with a lower miss_chance or longer react for rounds 1 to 3 |
| D09.3 | Put painted site letters A and B and a floor ring at each site in every map |
| N10.1 | Limit round 1 to pistols and armour in the buy grid, grenades from round 2 |
| N11.4 | Give a frame-time budget (models, effects, smokes) next to check 88 |
| J13.1, J13.2 | One-line help under PLAY, RESUME, PLAY AGAIN, MENU, not repeating the name |
| I05.1 | Extend the punch pass to gunshots and the bomb blast |
| I06.3 | Add the grunt files (jump, reload, knife) to the cue table and the voice counts |
| I09.2 | State a reverb tail cap (for example 0.3 s) for all map ambience and gunshots |

### Result
Chapter B has no no. Overall 95.7 %, above 80 %. Result: PASS.

Doubts: C05.3 (30 px is a size, no stated "large enough" bar), C02.2, D18.3 (draw-only wobble), C25.2 and N10.1 (strict partly), and the n/a for J03.x, which depends on accepting the lead's no-options-menu rule. Section 14 also says no N entry applies while sections 1 and 15 cite N rules; the N scores here follow the cited lines. Even if all 5 yes answers I am least sure of are cut to partly, the total stays above 93 %.

## Stitching score

Scored: the build as seen in work/counter_strike/captures (640 x 480 contact sheet plus the map views) and the cs: lines of work/counter_strike/c2r1/tactical_checks.txt (line numbers below are the "cs: N" check numbers), match logs c2r1/c2. Chapters G, H, F, J, I, K, B. yes 1, partly 0.5, no 0. Nothing is heard: every ear check is partly at best (files measured, not heard). A thing not visible in a capture or a log line is not a yes. Stitching-phase scoring is strict: a check with no capture or log line scores no.

| Chapter | Applicable checks | Points | Percent |
|---|---|---|---|
| G Animation | 11 of 51 | 2.5 | 22.7 % |
| H Effects | 24 of 48 | 13.0 | 54.2 % |
| F Graphics | 39 of 60 | 22.5 | 57.7 % |
| J UI | 21 of 47 | 11.5 | 54.8 % |
| I Audio | 20 of 29 | 5.0 | 25.0 % |
| K Programming and Tech | 8 of 16 | 5.0 | 62.5 % |
| B Game Essence | 47 of 62 | 40.5 | 86.2 % |
| Total | 170 of 313 | 100.0 | 58.8 % |

Result: FAIL (80 % needed; 58.8 %). Chapter B has no "no" (gate on B is met); the fail is the overall percent, pulled down by G, I, H, J, F.

n/a basis (all rules about things the original does not have or the plan set aside): B05.x, B24.1 (one bot level); B13.2, B25.1 (no bosses); B14.3 (no respawn); B18.x (no special moves); B19.1, B23.1, B11.1, B09.3; G02.3, G03.2-4, G04-G06, G07.1, G09, G12-G13, G14.2, G16-G18 (no hit-stop, no melee combos, hitscan guns, realism); H05.x, H06.8, H08.x, H10.2-4 (no shake or hit-stop, no swing trails in the original); F03.3, F07.x, F11.3-6, F14, F15.2, F19.2, F20.4/7-11 (no LOD, no sprites, no wind, no character select); I01, I07, I08, I12, I13 (no battle track, no original tunes); J02.1, J02.3, J03.2/4-8, J04.2-3, J05, J08.2, J10.2, J11, J12, J13.2, J15.2-4 (one language, no remapping, no dialogue); K01.2, K06.x, K08.2 (no knockback, no input names).

Note on J03: the brief section 13/14 says no options menu, but capture 16 and 18 (pause) list RESUME, CONTROLS, OPTIONS, AUTO-PLAYER; OPTIONS is in the build and its contents are not shown in any capture. J03.1, J03.3 and J03.9 are therefore scored, not n/a.

### Chapter B (86.2 %): no nos
| Rule | Score | Where it shows | Fix |
|---|---|---|---|
| B01.1 | partly | log 17, 45: plant forces the site, shooting does not force danger | Document and prove that kill reward is only reachable by being seen |
| B02.3 | partly | no why-fun line per mechanic in the build brief | Add a line for every row of the mechanics table |
| B04.2 | partly | log 29, 60, 68 measured, not heard | Listen pass on decoy, steps, ambience |
| B07.2 | partly | log 10, 11 doors and crates exist; no tight passage is evidenced in the lane captures | Add one tight passage per map that punishes a miss |
| B10.2 | partly | no push and pull table | Add the table |
| B13.1, B26.1 | partly | log 89 FAIL: pistol Glock wins 3 % (4 of 133), SMG 47 %, AK 99 %; team rounds 0 of 200 | Rebalance the pistol round or the economy until 20 to 80 % |
| B13.3 | partly | calm stretch only in freeze (log 42); no gather spot | Name a calm route per map |
| B14.2 | partly | log 58, 110 spectate in 20 f; no capture of the 1 s greyed death view | Capture the death view |
| B15.1 | partly | log 63, captures 14 and 15 show play again, no visible goal beyond the score | Show the next map or the best score on game over |
| B16.1 | partly | log 13, 15 spread; no damage-by-range line | Add a damage-by-range check |
| B19.2 | partly | logs 71, 72: auto-player wins 13-0 to 13-3 on every map | Tune the bot with a mid-skill player run |
| B20.2 | partly | log 107 beeps, capture 11 bomb text; no sound heard | Listen pass |

### Chapters G, H, F, J, I, K (every no or partly)
| Rule | Score | Where it shows | Fix |
|---|---|---|---|
| G01.1, G01.2, G03.1, G07.2, G08.1, G11.4 | partly (G01.2 no) | capture 05, 19: bots stand in one pose; no animation list or pose image in the build | Capture reload, draw, throw, plant frames and bot idle poses |
| G10.1, G10.2, G10.4 | no | no hit reaction pose in captures 05, 06; log 114 shows only the view nudge | Add a bot hit flinch by height |
| G14.1, G15.1 | no | no capture or log line for blends or knife swing | Capture the knife swing and a walk blend |
| H01.1, H01.2, H02.1, H06.2-4, H06.7 | partly | capture 06 hit marks small on sand; 10_fire is a flat orange plane | Add a solid dark element and a second mark part; check on dark maps |
| H03.1, H03.2, H03.4 | no | no HF explosion capture; log 25 has damage only | Capture the HF blast in stages |
| H03.3 | partly | capture 08 smoke; log 27 18 s | Capture the fade-out |
| H07.1, H07.2, H11.1 | no | no billboard or particle evidence | Capture blood puff and smoke edges |
| H10.5 | no | no check on a real display | Run a real-display check |
| F01.1, F12.3, F20.14 | no | lane captures: flat light, no distance haze | Fade saturation and contrast with distance |
| F11.7 | no | no greyscale capture | Capture greyscale of each map |
| F11.8, F17.1, F20.1, F20.2, F16.1 | no | log 11 says glass and crates break; no capture of debris, feet landing or final pass | Capture them |
| F02.2, F03.1, F04.1, F09.2, F10.1, F11.1, F11.10, F12.1, F15.1, F18.1, F19.1, F20.3, F20.5, F20.6, F20.13 | partly | captures 01 (plain title, no key art), 11 (bomb tiny), map lane views (sparse props, plain sky, blocky walls) | Add key art to the title; larger bomb marker; more props per lane |
| J02.2, J02.4 | partly | captures 03, 04: buy grid text and prices very small at 640 x 480 | Larger buy text |
| J03.1, J03.3 | partly | captures 16, 18 show OPTIONS; contents not captured | Capture OPTIONS |
| J03.9, J04.1, J09.1, J13.1, J14.1 | no | no volume sliders, no loading plate capture, no help text under menu items | Add them |
| J07.1, J10.1, J13.3, J14.2, J15.1 | partly | accents mostly amber; round end 4 s (log 110, capture 13) not skippable; buy labels truncated "HELMFLASH" capture 03 | Fix labels |
| I02.1, I02.2, I02.4, I04.1-3, I06.1, I11.1, I11.2, I14.1 | partly | logs 59, 60, 68, 39 measured, not heard | Listen pass |
| I02.3, I03.1, I03.2, I05.1, I05.2, I06.2, I06.3, I09.1, I09.2, I09.4 | no | no log or capture; no speaker or mix check | Do the speaker and busy-mix checks |
| K02.1, K02.4, K03.1, K03.2, K05.1, K05.2 | partly | log 3, 7, 16 values, hot reload not shown | Show a parameter file and a one-step reload |

### Fun mechanics F1-F14
| Row | Seen in | Status |
|---|---|---|
| F1 hit marks | log 101; capture 06 | seen (hold times logged) |
| F2 kill feed | log 102, 56; capture 06 | seen |
| F3 recoil | log 103, 16 | log only |
| F4 buy grid | log 104; captures 03, 04 | seen |
| F5 round end | log 105; captures 13, 14 | seen (MATCH POINT not in a capture) |
| F6 clutch | log 106 | log only, no capture |
| F7 bomb beeps and defuse | log 107; captures 11, 12 | seen, beeps not heard |
| F8 footsteps | log 108 | log only, not heard |
| F9 smoke and flash | log 109; captures 08, 09 | seen |
| F10 round end spectate | log 110 | log only |
| F11 ACE | log 111 | log only |
| F12 commands | log 112; capture 18 key list | seen as text |
| F13 UPSET | log 113 | log only |
| F14 damage wedge | log 114 | log only, no capture |

Not proven by a capture: F3, F6, F8, F10, F11, F13, F14 (log only). Not proven by ear: F7, F8, F12.

## Stitching re-score (10 Dec 2026)

Scored: captures 03, 06, 13, 14, 16, 20-24 and the map top, lane and site views (contact.png), work/counter_strike/c2r2/tactical_checks.txt (cs: lines 98-132), match_dusk_ii.txt. Same rules: not visible in a capture or log line is not a yes; nothing has been heard, so every ear check is partly at best.

| Chapter | Applicable | Points | Percent | Before |
|---|---|---|---|---|
| G Animation | 11 | 4.0 | 36.4 % | 22.7 % |
| H Effects | 24 | 14.5 | 60.4 % | 54.2 % |
| F Graphics | 39 | 22.5 | 57.7 % | 57.7 % |
| J UI | 19 | 11.0 | 57.9 % | 54.8 % |
| I Audio | 20 | 5.0 | 25.0 % | 25.0 % |
| K Programming and Tech | 8 | 5.0 | 62.5 % | 62.5 % |
| B Game Essence | 47 | 40.5 | 86.2 % | 86.2 % |
| Total | 168 | 102.5 | 61.0 % | 58.8 % |

Result: FAIL (80 % overall needed; 61.0 %). Chapter B has no "no": the B gate is met. The fail is the overall percent, held down by I (25 %), G, F, J, H.

### Rows that changed
| Rule | Was | Now | Evidence |
|---|---|---|---|
| G10.1, G10.2, G10.4 | no | partly | log 125: a hit seat flinches with the shared hit pose (state hit, capture 06); no capture shows a bot mid-flinch, no by-height variants |
| H03.1, H03.2, H03.4 | no | partly | log 129 HF burst (3 effects, shake 0.09); capture 20 shows only a red screen tint and a bot, no visible burst or ring, no staged frames |
| J10.1 | partly | yes | log 127, 128: skip after 1 s works, off ignores keys; capture 13 round end |
| J03.1, J03.3 | partly | n/a | capture 16 and 18 and log 67: pause is RESUME, CONTROLS, AUTO-PLAYER, no OPTIONS, matching the brief's no-options rule |
| B13.1, B26.1 | partly | partly | log 89 no longer FAIL (band withdrawn) but Glock round win rate 3 %, team rounds 0 of 200: still weak |
| F5 / B | seen | seen | log 105 MATCH POINT; capture 13 shows MVP star line and reason |

Unchanged on evidence: capture 24 and log 100 prove buy auto-open and 03 still shows tiny buy text; capture 21 shows "CLUTCH 1 VS 5" and 4K feed rows but the 20 % dim and slow motion are log only; capture 22 shows ACE banner; capture 23 shows a bot head close to the camera but no readable damage wedge; log 131 map sheets are log only (lane and site captures still plain sky, sparse props, no haze).

### Remaining no and partly (code, one-line fix)
No:
- G01.2, G14.1, G15.1: capture bot idle poses, knife swing and a walk blend.
- H07.1, H07.2, H11.1: capture blood puff and smoke edges close up.
- H10.5: run a real-display check.
- F01.1, F12.3, F20.14: add distance haze (lane captures flat).
- F11.7: capture greyscale per map.
- F11.8, F17.1, F20.1, F20.2, F16.1: capture debris, feet landing, a final pass.
- J03.9, J04.1, J09.1, J13.1, J14.1: add volume sliders, loading plate capture, help text under menu items.
- I02.3, I03.1, I03.2, I05.1, I05.2, I06.2, I06.3, I09.1, I09.2, I09.4: speaker and busy-mix checks.

Partly:
- G01.1, G03.1, G07.2, G08.1, G11.4: capture reload, draw, throw, plant frames.
- G10.x, H03.x: capture the flinch and the HF blast in stages with a visible burst.
- H01.1, H01.2, H02.1, H06.2-4, H06.7, H03.3: darker hit-mark element, capture smoke fade.
- F02.2, F03.1, F04.1, F09.2, F10.1, F11.1, F11.10, F12.1, F15.1, F18.1, F19.1, F20.3, F20.5, F20.6, F20.13: title key art, bigger bomb marker, more lane props.
- J02.2, J02.4, J07.1, J13.3, J14.2, J15.1: larger buy text, fix truncated labels.
- I02.1, I02.2, I02.4, I04.1-3, I06.1, I11.1, I11.2, I14.1: listen pass.
- K02.1, K02.4, K03.1, K03.2, K05.1, K05.2: show a parameter file and one-step reload.
- Chapter B partly (as before): B01.1, B02.3, B04.2, B07.2, B10.2, B13.1, B26.1, B13.3, B14.2, B15.1, B16.1, B19.2, B20.2.

### Fun mechanics F1-F14 (updated)
| Row | Seen in | Status |
|---|---|---|
| F1 hit marks | log 101; capture 06 | seen |
| F2 kill feed | log 102, 56; captures 06, 21 | seen (4K rows in 21) |
| F3 recoil | log 103, 16 | log only |
| F4 buy grid | log 104, 100; captures 03, 04, 24 | seen |
| F5 round end | log 105; captures 13, 14, 22 | seen (MATCH POINT log only) |
| F6 clutch | log 106; capture 21 | label seen, dim and slow motion log only |
| F7 bomb | log 107; captures 11, 12 | seen, beeps not heard |
| F8 footsteps | log 108 | log only, not heard |
| F9 smoke and flash | log 109; captures 08, 09 | seen |
| F10 round end spectate | log 110 | log only |
| F11 ACE | log 111; capture 22 | seen (banner), slow motion log only |
| F12 commands | log 112; capture 18 | seen as text, not heard |
| F13 UPSET | log 113 | log only |
| F14 damage wedge | log 114; capture 23 | log only, wedge not visible in 23 |

Still not proven by capture: F3, F8, F10, F13, F14 (and the dim and slow motion parts of F6, F11). Not proven by ear: F7, F8, F12.
