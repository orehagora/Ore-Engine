# portal: Guide book score

Scored: planning gate, brief `portal_brief.md` (job A3 part 2), with `portal_fun.md` and `portal.md`. Method: GUIDE_BOOK.md (yes 1, partly 0.5, no 0). Chapters B, C, D, N, J, I (325 checks). Section numbers are the brief's. Strict: a check the brief does not address is no.

## Planning score

| Chapter | yes / partly / no / n-a | Applicable | Points | Percent |
|---|---|---|---|---|
| B Game Essence | 19 / 14 / 7 / 22 | 40 | 26.0 | 65.0 % |
| C Planning and Game Design | 32 / 16 / 7 / 18 | 55 | 40.0 | 72.7 % |
| D Design Specifics | 15 / 8 / 5 / 33 | 28 | 19.0 | 67.9 % |
| N Game Concepts | 22 / 11 / 1 / 19 | 34 | 27.5 | 80.9 % |
| J UI | 15 / 11 / 6 / 15 | 32 | 20.5 | 64.1 % |
| I Audio | 13 / 7 / 2 / 7 | 22 | 16.5 | 75.0 % |
| Total | 116 / 67 / 28 / 114 | 211 | 149.5 | 70.9 % |

First score: FAIL (70.9 % under 80 %; chapter B has 7 nos).

### After the chapter B fixes (re-score)

| Chapter | yes / partly / no / n-a | Applicable | Points | Percent |
|---|---|---|---|---|
| B | 26 / 14 / 0 / 22 | 40 | 33.0 | 82.5 % |
| C | unchanged | 55 | 40.0 | 72.7 % |
| D | unchanged | 28 | 19.0 | 67.9 % |
| N | unchanged | 34 | 27.5 | 80.9 % |
| J | unchanged | 32 | 20.5 | 64.1 % |
| I | unchanged | 22 | 16.5 | 75.0 % |
| Total | 123 / 67 / 21 / 114 | 211 | 156.5 | 74.2 % |

Result: B gate met (no unfixed no in B); overall still FAIL (74.2 % under 80 %). Reaching 80 % needs 168.8 points: 12.3 more, for example the 21 remaining nos fixed (+21 points would give 177.5 = 84 %). Cheapest non-B fixes first: C10.2, C03.1, C09.2, C12.2, J07.1, J13.1, J14.1, J03.5, J03.9, I09.1, I09.3, N07.4, D01.1, D10.2.

## Planning re-score 1 (job A4 revision 1)

Strict: a row became yes only where the brief now states a number, label or line a coder can build. Brief additions: opening paragraph, 1.1 new rows, 1.2 `relay.key_hints`, 1.3 classes, 1.4 last paragraph, 1.5 wake row, new 1.6 timing table, section 7 rows, section 8 sound line, section 11, section 12 exceptions.

| Chapter | Applicable | Points | Percent |
|---|---|---|---|
| B | 40 | 33.0 | 82.5 % |
| C | 54 | 52.0 | 96.3 % |
| D | 28 | 27.5 | 98.2 % |
| N | 34 | 33.5 | 98.5 % |
| J | 25 | 23.5 | 94.0 % |
| I | 22 | 21.0 | 95.5 % |
| Total | 203 | 190.5 | 93.8 % |

Result: PASS (80 % needed; B has no no).

Made n-a by the lead's rulings (section 12 exceptions): J03.1, J03.3, J03.4, J03.5, J03.8, J03.9, J13.1 (approved screen list), C15.3 (no options panel). No key-set row needed an exception beyond the one line added.

Rows changed (new score = yes unless noted; earning line):
| Rows | Brief line |
|---|---|
| C03.1 | section 7 HUD: progress `07 / 22` 240 f at stage start and in pause |
| C09.2, N12.3 | 1.1 "Actor animation": Chel1 key poses with frames, per-actor rows |
| C10.2, D12.2 | 1.2 `relay.key_hints`: 240 f lines at 00, 01, 02, Q and R in KEYS |
| C12.1, C12.2, J14.1, J14.2, J07.1 | section 7 menu row: button states, click confirm, icons, default focus, accent per page |
| C25.1, C25.2, D10.2, N07.4, N11.4, I09.4 | section 11: greyscale and colour-blind captures, route re-test, tuning pass, boss fps, cue list in play |
| C26.3, C26.4, D01.1, D01.2, D18.1, D18.3, I09.1, I09.3, N01.3, N11.2 | 1.6 timing table and its footer (frames, hit stop, shake, wobble, pulse, peaks within 2 f, 2 s cooldown, priority) |
| C28.2, C22.1, N05.1 (stays partly), N06.2 | 1.4 last paragraph |
| C01.2, D10.1, N04.6, N07.1, N09.1, D07.2, N01.2 | opening paragraph |
| C02.2, C28.1 | 1.5 wake row: 3.0 s for returning players |
| C05.3, N10.3, C24.2 | 1.1 "Sizes" and "Labels" rows |
| C06.1 | 1.3 control classes |
| C15.1 | 1.6 footer: shakes obey `fp.camera_fx` |
| D03.1, D08.1, D08.3, D08.4 | 1.1 "Fall, ledges, jump" row |
| D03.2 | partly now (jump arc re-tuned after capture, no number) |
| J03.6, J10.2, J11.4, J11.5 | section 7 pause row |
| I01.2, I02.4, I04.2, I07.1 | section 8 added line; I05.1, I11.2 stay partly (described, not measurable) |

Still fails (partly, nothing buildable can fix without a decision): B partly rows (B01.1, B01.5, B02.2, B02.3, B03.2, B04.2, B09.1, B13.3, B14.3, B15.1, B15.2, B17.2, B22.1, B25.1: B was not in this job), C05.1 (frame outside lower right third), C09.1, C13.1, C27.2, D03.2, J08.1 (PLAY smaller than CHAMBER SELECT, output layout), J10.1 (ending skip after 10 s, exception), J11.2, N05.1, I05.1, I11.2. Rows scored no: none.

## Chapter B edits made in `portal_brief.md` (only these)

| Rule | Where | Text added |
|---|---|---|
| B17.1 | opening paragraph (line 3), end | "Audience (B17.1): casual to competent puzzle players on keyboard and mouse; ..." tied to walk speed, no fall damage, 2.0 s retry, regeneration |
| B20.1 | opening paragraph, end | competition (best time), chance (none, 60 % bullet roll), imitation (none), vertigo (pits, shafts, gas) |
| B06.1 | section 1.4, after "Stuck help" | "Exploits kept (B06.1): nothing is patched out; chained flings may skip the route in 06, 08, 12 (F14) ..." |
| B07.2 | section 1.4, same added line | optional tight passage: expert chained fling 15 s against 45 s, spare 0.6 to 1.0 m, miss = pit |
| B10.2 | section 1.4, same added line | push and pull listed for fling, cube, ball, Turrat, gas, water, regeneration, hint, refused surfaces |
| B17.3 | section 1.4, new line | beginner / expert rating per stage group (generated) |
| B29.1 | section 11, after the Fun checks line | new-player test: chambers 00-05 within 25 min, result in the check list |

Re-scored: B06.1, B07.2, B10.2, B17.1, B17.3, B20.1, B29.1 all no to yes.

## Every no and partly

### Chapter B (partly rows unchanged after edits; the 7 no rows are fixed above)
| Rule | Score | What the brief says or lacks | Smallest wording fix |
|---|---|---|---|
| B06.1 | no, fixed | no mention of original exploits | added (section 1.4) |
| B07.2 | no, fixed | no optional tight passage listed | added (section 1.4) |
| B10.2 | no, fixed | risk table only | added (section 1.4) |
| B17.1 | no, fixed | no audience (opening) | added (opening) |
| B17.3 | no, fixed | one difficulty curve only | added (section 1.4) |
| B20.1 | no, fixed | not stated | added (opening) |
| B29.1 | no, fixed | no new-player test (section 11) | added (section 11) |
| B01.1 | partly | Turrat is beaten from cover with 0 damage (1.4), only boss requires standing in sight | Add "Turrat: the portal must be placed within its 14 m cone, so the player is seen once" |
| B01.5 | partly | original numbers unknown, many generated (1.1) | Add "kept exactly: one-hit ball, 360 s gas, four bulbs" |
| B02.2 | partly | carry-over rule, device tiers (1.4, 3), no choice | Add "what a clear hands on: the next chamber's idea plus the pair; no choice" |
| B02.3 | partly | reasons live in portal_fun.md F1-F15, not in the brief | Add a "Why fun" column to 1.2 rows (one line each) |
| B03.2 | partly | voice hint "be rude to it" (8, line 33) only | Add "Turrat leans and its lamp turns amber before a burst" |
| B04.2 | partly | camera_swivel, drip layer (8) | Add "distant machinery loop in ambience_area" |
| B09.1 | partly | reward table covers chambers, boss (1.4); Turrat, ball give none | Add a reward per Turrat tip and ball catch (door, achievement) |
| B13.3 | partly | dips in the curve (1.4); no gather-extra place | Add "optional T1-T3 tips and best times are the extra gain" |
| B14.3 | partly | restart at stage start; no safe window stated (1.1) | Add "Turrat and ball held for 2 s after control" |
| B15.1 | partly | lift ding, best times (1.4); no forward goal shown | Add "exit lift visible from the start cell on retry (F7)" |
| B15.2 | partly | boss restart repeats about 4 min (5) | Add "boss restart skips the lift ride and phase 1 intro after one death" |
| B17.2 | partly | smart path is safer for the same reward (1.4) | Add "risky chained fling earns the best-time mark only" |
| B22.1 | partly | verb table lacks jump, crouch, E, clear portals (1.4) | Add two rows: jump/crouch, clear portals |
| B25.1 | partly | boss phases listed (5), no statement | Add "boss: set strategy per phase, free placement of portals" |

### Chapter C
| Rule | Score | What the brief says or lacks | Smallest wording fix |
|---|---|---|---|
| C03.1 | no | no progress indicator in play | Add "STAGE nn of 22" line in the HUD caption row |
| C09.2 | no | no key poses for Chel1 (9) | Add key poses with frames (idle, walk, crouch, fall) |
| C10.2 | no | no prompt text with bindings (1.3) | Add "first-use hint line with the real key, 72 f, gates nothing" |
| C12.2 | no | confirm E only (7) | Add click as second confirm, or owner waiver |
| C25.2 | no | no greyscale check | Add "greyscale capture of 01 shows white vs mid-grey panels" |
| C26.3 | no | Turrat conflict priority not stated (1.2) | Add "tipped state beats spot; spot beats burst" |
| C28.2 | no | threat arrives at chamber 15 (3) | Add "a Turrat seen behind glass in 00" |
| C01.2 | partly | 60 steps a second; no drop rule (opening) | Add "logic fixed 60 Hz; render may skip" |
| C02.2 | partly | wake 6.0 s, skip after 1.0 s (1.5) | Add "control in 3 s for returning players" |
| C05.1 | partly | icon frame 60 px right of crosshair (7, exception) | Add "frame inside the lower right third" |
| C05.3 | partly | Turrat size not stated (9) | Add Turrat height 1.4 m and Sentri size |
| C06.1 | partly | controls listed, not classed (1.3) | Add class per control (tap, hold) |
| C09.1 | partly | timings generated, original unknown (1.1) | Mark "sourced / generated" column |
| C12.1 | partly | menu and pause cues (8), not every state | Add cue per button per state |
| C13.1 | partly | 5.0 s lift ride between stages (1.5) | Add "voice entry line speaks during the ride" |
| C15.1 | partly | bob and shake off with a switch (1.5); ending shake 1.5 s has none | Add "ending and explosion shake obey the camera_fx switch" |
| C15.3 | partly | record switch, not player option | Add "shown in KEYS page" |
| C22.1 | partly | no list of what ours adds | Add "Ours versus the original" list (result, chamber select, hint, health) |
| C24.2 | partly | names only | Add one-word labels (Guard, Rocket, Ball, Overseer) |
| C25.1 | partly | marks filled / hollow (7); no filter check | Add colour-blind capture of blue / orange |
| C26.4 | partly | one burst per 1.0 s (1.2); no deliberate gap | Add "2 s cooldown after a 3-burst miss" |
| C27.2 | partly | ending skip only after 10 s (12 exception) | Add "credits skip from 0 s" |
| C28.1 | partly | calm 6 s wake (1.5) | Add "first portal by 0:30" is kept; shorten wake to 3 s |

### Chapter D
| Rule | Score | What the brief says or lacks | Smallest wording fix |
|---|---|---|---|
| D01.1 | no | no hit stop (1.2) | Add "hit stop 4 f on damage, 6 f on boss hit" |
| D03.2 | no | jump numbers ours, original unknown (12) | Add "jump arc re-tuned after capture of the original" |
| D10.2 | no | no re-test after final performance change (11) | Add "re-run route test after the last perf change" |
| D18.1 | no | rocket straight, ball straight (1.2) | Add "rocket 4 degree wobble, smoke trail" |
| D18.3 | no | same | Add "ball pulse and rocket spin" |
| D01.2 | partly | red flash; no direction (1.2) | Add "edge flash on the hit side" |
| D03.1 | partly | no max fall speed (1.1) | Add "max fall speed 30 m/s" |
| D07.2 | partly | speeds, no reason (1.1) | Add "stride 2.25 m at 4.5 m/s" |
| D08.1 | partly | no per-action ledge rule | Add "walk off ledges deliberately; no auto-stop" |
| D08.3 | partly | same | same line |
| D08.4 | partly | pits unguarded, original same | Add "no rail at pits, as the original" |
| D10.1 | partly | as C01.2 | as C01.2 |
| D12.2 | partly | voice lines only (8) | Add key hint at the first use (as C10.2) |

### Chapter N
| Rule | Score | What the brief says or lacks | Smallest wording fix |
|---|---|---|---|
| N07.4 | no | no balance re-tune after performance settings | Add "tuning pass after portal view fps is final" |
| N01.2 | partly | penalty stated (1.1), audience now stated | Add one clause arguing 2 s retry against the audience |
| N01.3 | partly | lift ding and praise (1.4, 8); no music cue | Add "2 s jingle on each lift arrival" |
| N04.6 | partly | no genre-difference note | Add "unlike shooters, no weapon fires, only doors open" |
| N05.1 | partly | wanted list (9) | Add interim polish set |
| N06.2 | partly | one designed route per chamber (3.2) | Add "second route noted for 06, 08, 12 (chained fling)" |
| N07.1 | partly | concept line lacks risk (opening) | Extend with "risk the pit, win the lift" |
| N09.1 | partly | audience now stated | Tie 4.5 m/s to it |
| N10.3 | partly | Turrat size not stated | as C05.3 |
| N11.2 | partly | ball 6 m/s, rocket 8 m/s at 640x480 untested | Add "trail length 1 m" |
| N11.4 | partly | fps check only for portal views (11) | Add "fps check in the boss, 30 fps" |
| N12.3 | partly | needs only Chel1 animation (9) | Add per-actor row (Turrat, Sentri, GLaD0S) |

### Chapter J
| Rule | Score | What the brief says or lacks | Smallest wording fix |
|---|---|---|---|
| J03.5 | no | no audio cue option | Add "pickup chime option" |
| J03.9 | no | no brightness or volume sliders | Add music and sfx volume in the pause panel |
| J07.1 | no | no per-branch colour (7) | Add one accent per page |
| J11.4 | no | no saved profile | Add "KEYS profile saved in relay_keys.json" (named) |
| J13.1 | no | no menu descriptions (7) | Add one line under each item |
| J14.1 | no | words only (7) | Add icons to PLAY, CHAMBER SELECT |
| J03.1 | partly | pause has KEYS only (7) | Add volume and subtitles |
| J03.3 | partly | crosshair kept; shake record switch | Add player switch |
| J03.4 | partly | hint off by default (1.2) | Add an enable step in the pause panel |
| J03.6 | partly | KEYS page proven by coder (1.3) | Add defaults shown |
| J03.8 | partly | speaker prefix (7); no size change | Add subtitle size two levels |
| J08.1 | partly | PLAY box smaller than CHAMBER SELECT (7) | Enlarge PLAY |
| J10.1 | partly | ending skip after 10 s (12) | accepted exception, add reason |
| J10.2 | partly | pause key 1; cutscene not named | Add "pause works in all scenes" |
| J11.2 | partly | no layout picture | Add layout |
| J11.5 | partly | E confirm, BACK; no cancel key | Add "Q = back" |
| J14.2 | partly | default focus not stated | Add "PLAY has focus on open" |

### Chapter I
| Rule | Score | What the brief says or lacks | Smallest wording fix |
|---|---|---|---|
| I09.1 | no | no impact peak timing (8) | Add "gunshot and explosion peak within 2 f" |
| I09.3 | no | burst of 3 at 0.12 s (1.2), no sound rule | Add "gunshot under 100 ms, three distinct" |
| I01.2 | partly | original unknown (boss 120 BPM) | Add "tempo +10 % at 60 s of gas" |
| I02.4 | partly | ladder only | Add footstep audible level |
| I04.2 | partly | per-band tunes | Add "one motif shared" |
| I05.1 | partly | no exaggeration spec | Add layer and a punchy tail |
| I07.1 | partly | boss loop only | Add "build with phases" |
| I09.4 | partly | ladder, three setups | Add "cue list checked in play" |
| I11.2 | partly | drip layer, gas hiss | Add natural textures |

## n/a rows and reasons

| Chapter | n/a rows | Reason |
|---|---|---|
| B | B01.4, B05.1-3, B08.2, B09.2, B09.3, B11.1, B12.1, B16.1, B16.2, B18.1-4, B19.1, B19.2, B23.1, B26.1, B27.1, B27.2, B28.1 | no power-ups, difficulty choice (exceptions table: original has none), collectibles or economy, competition, weapons, special moves, ranking, units, score |
| C | C03.2, C08.1-5, C13.4, C14.1, C14.2, C17.3, C19.2, C21.1-5, C23.2, C24.1 | no upgrades, errands, companions, spectating, customization, sequel, point score, character roster |
| D | D02.2, D02.3, D03.3-5, D04.1-8, D05.1-3, D07.3, D08.2, D09.2, D11.1, D11.2, D12.3, D13.1-4, D14.1, D14.2, D15.1, D15.2, D17.3, D17.4, D18.2 | one character, keyboard and mouse, no melee hit stop, first-person camera, deterministic puzzles, no flip screens |
| N | N02.4, N02.5, N03.1, N03.3, N03.4, N04.2-5, N05.2, N09.2-5, N10.6, N10.7, N11.3, N12.4, N12.5 | no side games, helper, versus play, collection mode, loadouts, team mode, power-ups |
| J | J02.1, J02.3, J03.2, J03.7, J05.1, J05.2, J08.2, J11.3, J12.1, J12.2, J13.2, J13.3, J15.2-4 | one language, no vibration, no dialogue text box, fixed key set (1.3, one key per action), no portrait |
| I | I03.4, I06.3, I07.2, I08.1, I09.2, I12.1, I13.1 | original tunes not used, player character silent, no hit crowd, no reference track |
