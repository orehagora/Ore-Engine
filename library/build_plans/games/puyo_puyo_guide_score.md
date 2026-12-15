# puyo puyo: Guide book score

Scored: planning gate, brief puyo_puyo_brief.md (job A3, second call, run puyo-91209). Method: GUIDE_BOOK.md (yes 1, partly 0.5, no 0, n/a with reason). Chapters B, C, D, N, J, I. Section numbers are the brief's.

## Guide book score: Planning

| Chapter | Applicable checks | Points | Percent |
|---|---|---|---|
| B Game Essence | 35 of 62 | 23.0 | 65.7 % |
| C Planning and Game Design | 45 of 73 | 32.5 | 72.2 % |
| D Design Specifics | 21 of 61 | 17.0 | 81.0 % |
| N Game Concepts | 21 of 53 | 18.0 | 85.7 % |
| J UI | 20 of 47 | 15.0 | 75.0 % |
| I Audio | 19 of 29 | 13.0 | 68.4 % |
| Total | 161 of 325 | 118.5 | 73.6 % |

Result: FAIL (needs 80 % overall and no unfixed no in B). Counts: 101 yes, 34 partly, 26 no; B has 8 nos.

n/a basis (all chapters): no avatar, enemy contact, hitboxes, jumps, ledges, camera, levels, story, collectibles, shops or loadouts; fixed key set (no remap, owner rule); one language; original tunes not used (I07.2, I08.1); no selectable difficulty in this scope (B05.x, fixed ladder B13.4); no progression stats (B13.4, C17.2).

## Chapter B: nos (all must be fixed for the gate)
| Rule | Where in brief | Fix (brief text) |
|---|---|---|
| B02.3 | Whole brief; no per-mechanic reason | Add a "Why fun" column to section 13: one line each (for example chain-cascade: "one setup, one big payoff") |
| B10.2 | Sections 1-3 | Add a line to section 3: "Push and pull check: every rule listed with who pushes, who pulls" with a short table (offset, cap, counter, margin time) |
| B15.2 | Section 5 last bullets | State that a lost run restarts at stage 1 as the original does, name the shortcut: reveal skippable after 40f and stage 1-3 bouts capped by margin time, or add a stage-select unlocked by best stage reached |
| B17.1 | Opening paragraph | Add "Audience: casual to competent puzzle players, one-handed left keys" and tie fall speed and misdrop to it |
| B17.3 | Section 5 | Add a beginner rating and an expert rating per stage (1 to 5) next to the AI parameters |
| B20.1 | Opening paragraph | Add one sentence: competition (AI bouts), chance (seeded pairs), imitation (opponent counters), vertigo (stack height and danger frame) |
| B24.1 | Sections 4-5 | Add an assist after repeated loss: after 2 lost runs on the same stage, the next run starts that stage with a 10 % slower fall (labeled, clears on win) |
| B29.1 | Section 6 end | Add a test line: "a new player on stage 1-3 finishes a bout; recorded in the check list with the auto-player at delay 40" |

## Chapter B: partly
| Rule | Where in brief | Fix |
|---|---|---|
| B02.1 | Section 5 | Add a stressor and a release word per stage row (for example stage 4: release, stage 7: stress peak) |
| B02.2 | Section 5 | Say what a won bout hands to the next: one line (tray carry reset, all clear flag kept for next bout, or "nothing, by accuracy") |
| B03.2 | Sections 5, 8 | Reveal shows the opening habit as a one-word hint beside the speed and colour icons |
| B08.1 | Section 11 | Add a growth line: best stage reached and achievements shown on the title menu |
| B09.1 | Sections 5, 11 | Add a reward column to section 5: stage clear, achievements tied to it, boss: LADDER COMPLETE |
| B10.1 | Section 6 | Add one line per move (build, fire, counter, quick turn) with its weakness |
| B22.1 | Sections 1-3 | Add a verb table: move, turn, soft drop, fire, offset, with reward and risk |
| B25.1 | Section 5 row 7 | State "boss follows a set timing (12 s) with seeded freedom in placement" |

## Chapter C: nos
| Rule | Where in brief | Fix |
|---|---|---|
| C02.3 | Section 5 stage 1 | Add: stage 1 teaches by play only: first 8 pairs soft-drop opening, a hint line "A D move, Q E turn" on the READY screen |
| C10.2 | Sections 8-9 | Add the hint line above with the real bindings, shown 72f during READY / GO, nothing gates progress |
| C12.2 | Section 8 | Add: PLAY, RESUME, PLAY AGAIN, MENU accept E, Q, Enter and Space (fixed set plus Enter) |
| C15.1 | Section 4 (shake) | Add: well shake 2/4 px has an off setting kept in saved stats |
| C15.2 | Section 4 | Same setting: shake off and squash kept |
| C22.1 | Opening paragraph | Add a "Ours versus the original" list: auto-player, achievements, new voice pitching, 6 icons with "+" mark, ladder reveal |
| C25.1 | Opening paragraph (deviation set aside, named) | Keep the deviation but add a letter-free colour mark per colour (dot, bar, ring) on the blob sheet |

## Chapter C: partly
| Rule | Where in brief | Fix |
|---|---|---|
| C01.2 | Section 4 | Add: logic runs on a fixed 60 Hz step, rendering may skip, speed never changes |
| C02.2 | Section 8 | Say the first reveal for stage 1 is skipped or cut to the READY / GO 72f so the player is in control at once |
| C03.1 | Section 8 | Add a progress line "STAGE n of 7" with a 7-pip strip |
| C07.2 | Section 2 | Add one line each: pop (risk: building up), fire early (risk: weak chain), fire late (risk: topping out) |
| C09.1 | Sections 1, 4 | Mark each timing sourced (R2) or generated in a column; sourced ones are exact |
| C09.2 | Section 4 | Add key poses with frames for pivot turn, quick turn and lock squash |
| C12.1 | Sections 8-9 | List a cue for every button in every state (paused, ready, reveal, result) |
| C13.1 | Section 8 | As C02.2: briefing (name, taunt) overlays the READY frames |
| C17.1 | Section 11 | Add a rewards table: score, garbage, flag, achievements, with when each is earned |
| C17.4 | Section 11 | Add: achievement list shows locked names as "???" until one is earned |
| C24.2 | Section 5 | Add a one-word label per opponent (Flat, Wall, Stacker, Tall, Tight, Trap, Boss) |
| C24.3 | Section 5 | Name one mechanic only that opponent has (their ability names are only art today) |

## Chapter D: nos and partly
| Rule | Where in brief | Fix |
|---|---|---|
| D04.5 | Section 4 pop flash | Hit stop scales: 4f for 4 blobs, 6f for 6+ or chain step 4+ |
| D12.1 | Sections 4, 5 | As C02.3, C10.2: control hint during READY / GO of stage 1 |
| D14.3 | Section 5 | As B24.1: assist after repeated loss |
| D10.1 | Section 4 | As C01.2 |
| D18.1 | Section 12 F4 | Add a small arc height (24 px) and a 6 degree wobble to the garbage flight |

## Chapter N: partly
| Rule | Where in brief | Fix |
|---|---|---|
| N01.2 | Opening paragraph | Add the audience (see B17.1) and argue the penalty (run ends, 90f) against it |
| N02.2 | Section 5 | Add one line per opponent: what the player learns from beating them |
| N05.1 | Section 10 wanted list | Give the interim: portrait, voice pitch and tint are the polish set for all 8 |
| N07.1 | Opening paragraph | Extend concept line: "build high for more, risk topping out" |
| N09.1 | Section 1 | State the audience pace and the stage 1 fall (36f) as its anchor |
| N12.3 | Section 5 | Add per-opponent needs for mechanics, animation, sound, look in one table |

## Chapter J: nos and partly
| Rule | Where in brief | Fix |
|---|---|---|
| J03.1 | Section 8 | Add a minimal options panel (volume, shake) off the title menu |
| J03.9 | Section 9 | Add separate music and sfx volume sliders in that panel |
| J10.2 | Section 8 | Say the reveal can be paused with key 1 |
| J13.1 | Section 8 | n/a if no menu beyond PLAY; with options added, add a one-line description per item |
| J14.1 | Section 8 | Add small icons to PLAY, RESUME, PLAY AGAIN, MENU |
| J07.2 | Section 8 | Name the UI palette (3 colours) apart from the backdrop tints |
| J09.1 | Section 8 | State menu navigation keys (W S or A D, E confirm) |

## Chapter I: nos and partly
| Rule | Where in brief | Fix |
|---|---|---|
| I03.1, I03.2 | Section 9 | Add: mix checked on laptop speakers; line_clear and combo_tick must stay audible |
| I07.1 | Section 9 | Add: bgm_area loops in bars so a bout of 1 to 3 minutes builds with the danger tempo rise |
| I09.1 | Section 9 | Add: line_clear peak within 2f of the pop flash start |
| I02.1 | Section 9 | Add a loudness order: line_clear and combo_tick loudest, piece_move quietest |
| I05.1, I06.3, I09.3 | Section 9 | Add layer to line_clear (6+ group exists); add win and loss voice lines; end strong sounds inside the 4f hit stop plus 12f |

## Fix summary
Fixing all 8 B nos lifts B to 31 of 35 (88 %); fixing all 26 nos lifts overall to 144.5 of 161 (about 90 %). Re-score after the brief edit.

## Guide book score: Planning, re-score 1

Only earlier no and partly checks re-answered; yes checks carried. Chapter C base recounted as 32.0 (26 yes + 6 partly points), not 32.5. Rules in "Guide book rules not applied": J03.1, J03.9, J13.1, J14.1, C15.1, C15.2 are n/a (reason: the approved screen list overrides the rule). C12.2 stays no (reason given is the owner key set, not the approved plan).

| Chapter | Applicable checks | Points | Percent |
|---|---|---|---|
| B Game Essence | 35 | 35.0 | 100.0 % |
| C Planning and Game Design | 43 | 42.0 | 97.7 % |
| D Design Specifics | 21 | 21.0 | 100.0 % |
| N Game Concepts | 21 | 20.5 | 97.6 % |
| J UI | 16 | 16.0 | 100.0 % |
| I Audio | 19 | 19.0 | 100.0 % |
| Total | 155 | 153.5 | 99.0 % |

Result: PASS (80 % overall met; chapter B has no unfixed no).

Evidence for newly yes (brief section): B02.3 s13 Why fun column; B10.2 s3 push and pull table; B15.2 and B24.1 s5 Continue with EASED; B17.1, B20.1, N01.2, N07.1, N09.1 audience and opening lines; B17.3 s5 beginner/expert column; B29.1 s6 new-player test; B02.1, B09.1, N02.2, C24.2, C24.3 s5 second table; B02.2 and B25.1 s5 bullets; B03.2 s8 reveal label; B08.1 s8 menus (BEST STAGE); B10.1 s6 moves and weakness; B22.1 s1 verbs; C02.3, C10.2, D12.1 s1 Hint row; C01.2, D10.1 s1 Logic step; C02.2, C13.1 s8 reveal note; C03.1 s8 STAGE n of 7; C07.2 s2; C09.1 s1 source line; C09.2 s4 key poses; C12.1, J07.2, J09.1 s8 menus; C17.1, C17.4 s11; C22.1 opening list; C25.1 s10 colour marks; D04.5 s4 pop flash; D14.3 s5 Continue; D18.1 s12 F4; J10.2 s8 reveal; I02.1, I03.1, I03.2, I09.3 s9 Mix; I07.1, I09.1 s9 and s4; I05.1, I06.3 s9 line_clear and voice_line.

Remaining nos and partlys:
| Rule | Status | One-line fix |
|---|---|---|
| C12.2 | no | Menus confirm only with E or a click; either add Enter and Space as extra confirm keys, or get the owner to waive C12.2 in writing so it can be scored n/a |
| N12.3 | partly | Add per-opponent needs for animation and sound (not just the shared polish set and own mechanic) in one table row each |

## Guide book score: Stitching

Scored: job A3 third call, run puyo-91209, build as captured (15 captures in work/puyo_puyo/captures, logs in work/puyo_puyo/c2, record "puyo puyo" in library/prompts.json). Nobody has listened: sound checks scored from bindings only, "partly" where an ear is needed. Chapters G, H, F, J, I, K, B. n/a: no avatar, no enemy contact, no camera, no levels or story, no hitboxes, no animated characters (portraits are static), no options or remap (brief "Guide book rules not applied"), no hit marks or weapon trails, plan-only checks already scored at the planning gate (B02.3, B10.2, B17.1, B17.3, B20.1), original tunes not used (I07.2, I08.1).

| Chapter | Applicable | Points | Percent |
|---|---|---|---|
| G Animation | 8 | 4.5 | 56.3 % |
| H Effects | 18 | 14.0 | 77.8 % |
| F Graphics | 27 | 21.5 | 79.6 % |
| J UI | 14 | 12.5 | 89.3 % |
| I Audio | 20 | 12.0 | 60.0 % |
| K Programming | 4 | 3.0 | 75.0 % |
| B Game Essence | 27 | 23.5 | 87.0 % |
| Total | 118 | 91.0 | 77.1 % |

Result: FAIL (77.1 % is under 80 %). Chapter B has no no (6 partly), so the B gate is met; the overall mark is the failing part. Fixing the two G nos (G09.1, G09.3) alone gives 93.0 of 118 = 78.8 %; with the first four fixes below it passes.

### Nos (most valuable first)
| Rule | Evidence | Fix for the coder |
|---|---|---|
| G09.1, G09.3 | gridboard.cpp has no squash or scale code (only fx_lock brighten, line 1218; shards at 1554-1563); brief F11 and F1 scale to 110 % not drawn | Draw the landing squash (85 % h, 112 % w over 3f, back over 5f) and the 110 % pop scale in the puyo cell draw |
| I03.1, I03.2 | no small-speaker mix check recorded anywhere | Render the cue mix to mono 8 kHz, check line_clear, combo_tick and garbage_send stay above piece_move, log it as a `puyo:` check |
| F07.1 | cells 16 px (even), blob art has no centre pixel (captures 03, 11) | Draw blobs on 15 or 17 px cells, or centre the star on a 1 px column |

### Partly (rule, evidence, fix)
| Rule | Evidence | Fix |
|---|---|---|
| G03.3, H01.1 | hit stop 4/6f only in code (gridboard.cpp 566, 594), no log line, pop flash seen once (capture 04) | Log `hitstop frames=<n>` and add a white outline frame on the popping group |
| G07.1, G14.1, H06.1 | CHAIN text size same at every step (code 1592); no scale with step | Size text and shards by chain step, 24 px at step 2 up to 36 px at 7 |
| H05.1, H05.4, H05.5 | shake only for all clear (event perfect_clear, code 1217), none on garbage landing (capture 06) | Add well shake 2 px 8f on garbage land, 4 px on all clear, with a random sign each frame |
| H10.1, H10.5, H11.7 | all clear has banner and sparkles but no screen flash (capture 05); shards single colour squares | Add a 4f whole-screen white wash at 20 percent for 5+ chains, add dark outline pixel to shards |
| F06.1, F08.1, F09.1, F09.2 | one backdrop for all 7 stages (captures 03, 11, 12); toast (teal flat) and reveal panel (olive) clash with purple bevel UI; Satam portrait style differs | Tint the backdrop per stage with the record tint, give toast and reveal the purple frame |
| F11.2 | danger X draws over the falling pair (capture 07) | Draw the X on the spawn cell column 3 row 11 only, behind the pair, or at 40 % alpha |
| F17.1, F20.11, F18.2, F19.1 | shards are identical squares; only 4 of 7 portraits seen (captures 02, 10, 11, 12) | Vary shard sizes and add a seed rotation; capture portraits 3, 4, 6 and silhouette them |
| J02.2 | reveal taunt text overruns its box (capture 10, line passes the box edge x 360); toast covers STYLE row | Wrap taunt in the box, move toast above the panel during reveal |
| J07.2, J08.1, J10.2 | olive reveal and teal toast beside purple UI; PLAY AGAIN and MENU same size (capture 13); pause in reveal not proven | One 3-colour UI palette, enlarge PLAY AGAIN by 10 percent, add a check for pause during reveal |
| I01.1, I02.1, I04.1, I04.2, I04.3, I05.1, I09.1, I09.3, I09.4 | bindings only (prompts.json sound_feedback, music_by); need an ear | Owner listens once and signs the mix; measure each cue peak time and length in the checks |
| I06.2, I06.3, I07.1 | rival voice shares clip ids with own voice (board_rival_voice_n); no win or loss voice binding; one detuned tune per stage | Drop rival voice while own voice plays; add voice_win and voice_lose cues; add a 2 bar build on the bgm |
| K02.3, K02.4 | ladder fall frames are absolute per stage; record reload not shown | Store fall as base times stage ratio; add a check that a record edit changes the next bout |
| B02.2, B04.2 | nothing carried between bouts; rival voice and tray sounds unheard | State "nothing, by accuracy" in the brief; owner listens to board_rival cues |
| B09.1 | LADDER COMPLETE shows FINAL SCORE 0 after a continue (capture 14) | Keep the run total across continues on the ladder-complete screen |
| B19.2, B24.1, B29.1 | human seed 3 lost 4 times at stage 3 Rulua and ended at stage 2 despite EASED (human_seed3.txt, `LADDER ENDED: 2 of 7`); human seeds 1 and 2 also lost once at Rulua | Soften Rulua (counter 6, delay 26) to counter 3, delay 30, or let EASED also lower the opponent speed |
| B20.2 | tray pulse and icons seen (captures 04, 05); "painful" sound unheard | Owner listens to garbage_land and garbage_send |

### F1-F14 against their acceptance checks
| F | Status | Evidence |
|---|---|---|
| F1 | seen, scale missing | log `pop group=4 chain=1 frame=740` (grid_board_bot_7); flash capture 04; hit stop code 566 and 594; 110 % scale not drawn; 20f landing-to-flash not measured |
| F2 | seen | log `chain step=2 pitch=2` to `step=5 pitch=8`; capture 04 "2 CHAIN FYRE" |
| F3 | bound but unseen | log `voice step=2 clip=voice_line actor=arlo` seen; unheard, pitch per speaker in record |
| F4 | seen, wobble missing | log `garbage sent=4 chain=2`; capture 04 and 05 grey squares in flight; arc code 1572, no 6 degree wobble |
| F5 | seen, shake missing | log `garbage land rows=5 remaining=38`; capture 06 rows landed; no shake for garbage land |
| F6 | seen in log only | `offset cancelled` 99 lines across c2; no capture of the gold flash or "-N" |
| F7 | seen | `danger on opponent` and `danger on player`; capture 07 red frame and X; music_by danger_n rows |
| F8 | seen | `allclear bonus=30` (human_seed2); capture 05 ALL CLEAR banner and sparkles; 8f freeze unproven |
| F9 | seen | `bout end result=win/lose`; captures 09 YOU WIN, 13 YOU LOSE with PLAY AGAIN focus; grey cascade unseen |
| F10 | seen | `reveal opponent=harpie speed=32 colours=4`; capture 10; reveal_skip 40 in record; stage 4 and 6 fall slower than predecessor in record |
| F11 | missing | no squash code; fx_lock brighten only; no first-frame control log |
| F12 | seen | capture 03 two next pairs, second dimmed; checks lines for 6f shift and quick turn ok |
| F13 | bound but unseen | `fall settled` appears in no c2 log; check lines for gravity and 24f gap ok; no white joiner outline captured |
| F14 | seen | `boss chain=5 at=1052`, `boss chain=8 at=1391`; capture 12 and 14; ending_frames 240, danger_7 +1.65; note `boss chain=1 at=881` fires a 1-chain when forced after 12 s |

## Guide book score: Stitching, re-score 1

Scored: job A3, run puyo-91209, after correction batch c2r1. Evidence: captures 06, 07, 10, 16, 17, 18; c2r1 grid_board_checks.txt (`puyo:` lines 181-187), grid_board_bot_7.txt (102 `fall settled=` lines), human_seed1-3 and auto_seed1-5 (LADDER lines); c2/speaker_check.txt. Only earlier no and partly answers re-asked, each at 0.5 for partly. Unchanged by decision: F07.1 (16 px cells), one backdrop, all audio unheard. B09.1 is n/a (score reset on continue matches the original), so B has 26 applicable.

| Chapter | Applicable | Points | Percent |
|---|---|---|---|
| G Animation | 8 | 6.5 | 81.3 % |
| H Effects | 18 | 15.5 | 86.1 % |
| F Graphics | 27 | 22.0 | 81.5 % |
| J UI | 14 | 13.0 | 92.9 % |
| I Audio | 20 | 14.0 | 70.0 % |
| K Programming | 4 | 3.0 | 75.0 % |
| B Game Essence | 26 | 23.0 | 88.5 % |
| Total | 117 | 97.0 | 82.9 % |

Result: PASS (82.9 % is over 80 %; chapter B has no no). Changed to yes: G09.1, G09.3 (checks 181, 183), H01.1 (check 183, captures 16, 17), H05.1 and H05.5 (check 185), F11.2 (capture 07: small X on the spawn cell, pair drawn clear of it), J02.2 (capture 10: taunt wrapped in box, no toast during reveal), I03.1, I03.2 (speaker_check all PASS). H05.4 stays partly (all-clear shake and random sign unproven).

### Remaining no
| Rule | Fix |
|---|---|
| F07.1 | Centre the blob star on a 1 px column or use 15 or 17 px cells (decided: not changed) |

### Remaining partly (rule, one-line fix)
- G03.3: log `hitstop frames=<n>`. G07.1, G14.1, H06.1: scale CHAIN text and shards with step (capture 16 and 17 same size).
- H05.4: prove 4 px all-clear shake. H10.1, H10.5, H11.7: 4f white wash for 5+ chains, dark shard outline.
- F06.1, F09.1, F09.2: tint backdrop per stage; Satam portrait style unseen. F08.1: toast still flat teal (capture 06, 07), give it the purple frame.
- F17.1, F20.11, F18.2, F19.1: vary shard size and rotation; capture portraits 3, 4, 6.
- J07.2: same teal toast. J08.1: enlarge PLAY AGAIN 10 percent. J10.2: check pause during reveal.
- I01.1, I02.1, I04.1-3, I05.1, I09.1, I09.3, I09.4: need an ear. I06.2, I06.3, I07.1: voice clip split, win and lose voice, bgm build.
- K02.3, K02.4: fall as base times ratio; record-edit check.
- B02.2, B04.2, B20.2: owner listens to rival and garbage cues.
- B19.2, B24.1, B29.1: human pace now completes seeds 1 and 2 (3 continues each) but seed 3 ends 6 of 7 at Satam; soften stage 7 or EASED on opponent speed.

### F1-F14 status
F1 seen (pop 110 % and flash, captures 16, 17, checks 181, 183; hit stop unlogged). F2 seen. F3 bound but unseen. F4 seen, wobble missing. F5 seen (check 185, capture 06). F6 seen (capture 16 "-5", gold flash unproven). F7 seen (capture 07). F8 seen, 8f freeze unproven. F9 seen. F10 seen (capture 10 now purple framed). F11 seen (check 181, capture 18). F12 seen. F13 seen (102 `fall settled=` lines, outline check 187). F14 seen.
