# tetris: Fun mechanics (F1, Researching-phase part, run tetris-71207)

Title (prompt, exact): tetris. Edition studied: NES Tetris (Nintendo, 1989, US), A-Type endless, NTSC (60.0988 fps; 1 frame = about 16.64 ms). Written 2026-12-07 by the game appeal researcher. Question owned: "What makes the player want to do this again or see what happens next?" Nothing here is a design decision; the planner and Fable decide. Accuracy to the original wins: an ADDED row never changes rules, timing or scoring.

## 0. How to read the evidence (fetch honesty)

Every web fetch this run went through the WebFetch tool, which returns a small-model summary of the page, never raw text. Quotes marked "(summary)" are the tool's wording or fragments it reported; they were not checked against raw page text. Two source researchers' files were read as local second-hand sources (they are summaries of summaries in places): `library/refs/tetris/run_71207/RULES_SOURCE_STUDY.md` (cited "RULES-STUDY C##"; the earlier file name SONNET_SOURCE_STUDY.md is the pre-run copy in `library/refs/tetris/study/`), `library/refs/tetris/run_71207/PRESENTATION_SOURCE_STUDY.md` (cited "PRES-STUDY section"), plus `library/refs/tetris/study/ENGINE_FACTS.md` (engine, not the game; only copy). The consolidated final pack is `library/refs/tetris/run_71207/SOURCE_PACK.md` (cited "PACK"); where PACK measurements contradict a row below, the row carries a "PACK correction" line (reconciled 2026-12-07, F1 Planning score). Later sections of this file still say "No video was watched": that was true of the first draft; PACK sections 2-4 and `run_71207/captures/CAPTURES.md` hold real 60 fps frame counts (NintendoComplete video, ids V01-V18). No video was watched, so there is no video timestamp anywhere in this file. Where a moment needs one it is listed under section 4 as a capture request.

| ID | Source | Method | Retrieved |
|---|---|---|---|
| W1 | https://tetris.wiki/Tetris_(NES,_Nintendo) | WebFetch summary | 2026-12-07 |
| W2 | https://meatfighter.com/nintendotetrisai/ (first 100,000 of 163,067 chars, plus offset 100000 pass) | WebFetch summary | 2026-12-07 |
| W3 | https://en.wikipedia.org/wiki/Tetris_(NES_video_game) | WebFetch summary | 2026-12-07 |
| W4 | https://tetris.wiki/Scoring (Original Nintendo section) | WebFetch summary (tool refused verbatim, paraphrase) | 2026-12-07 |
| W5 | https://www.engadget.com/teens-tetris-and-rolling-130002013.html | WebFetch summary with quoted fragments | 2026-12-07 |
| W6 | https://biggieblog.com/keeping-classic-tetris-interesting/ (biggiemac42, 30 Aug 2022) | WebFetch summary with quoted fragments | 2026-12-07 |
| W7 | https://harddrop.com/wiki/NES_Tetris (page titled Tetris (NES, Nintendo)) | WebFetch summary | 2026-12-07 |
| W8 | Web search results (tetris.com CTWC interviews, Jeffrey Moore snippet) | search snippet only; the interview page returned HTTP 404 | 2026-12-07 |
| W9 | New Yorker article (Jacob Sweet, via W3 only) | NOT fetched (tool blocked newyorker.com); only what W3 reports | n/a |

## 1. Concrete moments from the source game

Each moment: **Moment**, **Game response** (observed or sourced), **Source**, **Player account** (who says what, if anyone), **Interpretation** (mine, labelled).

### M1. Placing a piece (the main loop)
- **Moment.** A piece spawns at column 5, row 0; the player slides it, turns it with A (clockwise) or B (counter-clockwise), and optionally holds Down to drop faster. All seven pieces spawn at the top (RULES-STUDY C19, C23).
- **Game response.** A tap moves one column at once; holding gives a 16-frame pause then a step every 6 frames (W1: "DAS initial delay is 16 frames, and then every 6 frames", summary; W2 agrees). Turning is cancelled if the new shape overlaps blocks or leaves the well; no wall kicks (RULES-STUDY C24, from W2/W1). Down held for 3 frames then the piece falls every 2nd frame ("Soft drop speed is 1/2G", W1 summary). No hard drop and no hold slot ("Hard drop: No", "Hold piece: No", W1 summary). A piece locks on the first gravity tick that cannot move it; there is no lock delay (W1: "Lock delay, wall kick, and hard drop are not present", summary). After the lock, an entry delay of 10 to 18 frames (bottom two rows = 10, each higher group of four rows adds 2) before the next piece (W1 summary); a held direction keeps its charge through that delay (W1 summary; W7: "A good strategy, then, is to charge the DAS through normal play and then carefully switch directions only during ARE", summary). Lock sound and a piece-locked sound effect exist (W2 summary: "play piece locked sound effect").
- **Player account.** W5 article narration (not a speaker) says hypertapping was "designed to sidestep the game's built-in speed limit"; W3 reports Jacob Sweet (New Yorker, W9) describing hypertapping as "turning [the] thumb into a jackhammer". Both are about the same input becoming a skill.
- **Interpretation (mine).** The loop is worth repeating because every piece asks two small questions (where, which turn) and the hands have a learnable rhythm (tap, charge, turn) that improves without any menu progress. The no-kick, no-hold, no-hard-drop rules make each placement a commitment.

### M2. The skilled payoff: a four-line clear (the Tetris)
- **Moment.** The player builds a stack with one open column (usually the right edge), waits for a vertical bar, and drops it in.
- **Game response.** Score for four lines is 1200 x (level + 1), against 40, 100, 300 for one, two, three (W2 summary: "base points for 0 to 4 lines are 0, 40, 100, 300, and 1200"; W4 summary: level used is the level after the clear). A four-line clear is 30 times a single (RULES-STUDY C80). Clear animation: 5 steps, each advancing "when the global frame counter modulo 4 equals 0" (W1 summary), so 20 frames, plus a line clear delay of "an additional 17~20 frames" (W1 summary). Clearing runs from the middle columns outward, sequence "04 03 02 01 00, 05 06 07 08 09" (RULES-STUDY C41, citing a RAM map; second-hand, pairing of steps unconfirmed). Distinct sound: the code has a row-completed effect and a separate "play Tetris sound effect" (W2 summary). On a Tetris the screen flashes: the background palette entry is written white while frames match (PRES-STUDY 1.9, from the disassembly via a summariser; flash count and period Unknown). W2 summary: "the screen actually will continue to flash thanks to the following code that is called by the interrupt handler."
- **Player account.** biggiemac42 (W6, summary): "The Tetris rate refers to the percentage of cleared lines, which are cleared as part of a Tetris", and "a 60% Tetris rate, sustained throughout all of a level 18 start game, will get you a maxout". So the community's yardstick for skill is how often the big payoff is hit.
- **Interpretation (mine).** The payoff is large in score, loud in sound and flash, and costs real risk: the player must leave the stack tall and a column open (see guide book B11.1). The screen flash makes the moment readable from across a room, which suits the CTWC audience setting.

### M3. The pressure curve (speed levels)
- **Moment.** Every 10 lines the level rises (start level 0: level 1 at 10 lines; to reach level X the player must clear 10X lines, W2 summary; "the level advances by 1 for every 10 lines", W1 summary). Level 19 arrives at 190 lines from a level 0 start (my arithmetic from the formula) and level 29 at 290 lines.
- **Game response.** Frames per row (NTSC): level 0 = 48, 1 = 43, 2 = 38, 3 = 33, 4 = 28, 5 = 23, 6 = 18, 7 = 13, 8 = 8, 9 = 6, 10 to 12 = 5, 13 to 15 = 4, 16 to 18 = 3, 19 to 28 = 2, 29 and up = 1 (RULES-STUDY C28, two sources W1, W2). That is about 0.80 s per row at level 0, 0.10 s at level 9, 0.05 s at level 18, 0.033 s at level 19 and 0.017 s at level 29 (my arithmetic). The block colours change per level (level mod 10, 10 palettes; PRES-STUDY section 3, from the disassembly, second-hand) and a level-up sound constant exists (PRES-STUDY section 5, second-hand, ids unresolved). Level 29 and up: "pieces fall at 1 grid cell every frame, which is too fast for almost all players" (W3 summary).
- **Player account.** biggiemac42 (W6 summary): "level 19 is really hard. Even highly skilled players have to carefully balance their risks to stay alive at that speed", and level 29 is "the game-ender". W3 reports the New Yorker's view that level 29 "seems intentionally impossible" and that the developers never intended play past the kill screen. W5 says level 29 is where the game "reaches its maximum speed"; a search snippet (W8 context) says it was widely considered impossible before hypertapping. Not quantitative: I found no playtest data on perceived pressure.
- **Interpretation (mine).** The curve is a staircase with plateaus (16 to 18 flat at 3 frames, 19 to 28 flat at 2) and cliffs (level 9 to 10 falls 6 to 5, 18 to 19 falls 3 to 2, 28 to 29 falls 2 to 1). That fits B13.1 (peaks and valleys): the player gets a plateau to master before the next cliff, and each level-up changes the colours so the player feels the step.

### M4. The near-miss recovery
- **Moment.** The stack is almost at the top; the player must place pieces safely, wait for a bar or fill a well to dig out.
- **Game response.** The game does not end until the next piece cannot spawn ("The game actually ends when it is no longer possible to spawn the next piece", W2 summary); locking some squares in the hidden top rows does not end it (RULES-STUDY C58). The music switches to a fast variant "as the well nearly fills" (VGMPF page via PRES-STUDY section 5, second-hand; the threshold height is Unknown; RULES-STUDY C67 notes the "row 15" figure found online is a community challenge rule, not a game constant). A change of music speed restarts the track (RULES-STUDY C67, from a secondary page). If the player fails, a curtain of 20 rows fills the well (RULES-STUDY C59, PRES-STUDY 1.10), and START is ignored while it lowers (PRES-STUDY 1.10).
- **Player account.** Jeffrey Moore (CTWC player) said, per a search snippet only (W8), top players "knew how to balance aggressiveness with conservative play". Adam Cornelius (CTWC co-founder) on late matches (W5 summary): "it's really just going to be this... who flinches first, who messes up first, is really all that matters". These are about tension under a tall stack, not a first-hand description of recovery. First-hand "recovered from the brink" accounts: none found, so Unknown.
- **Interpretation (mine).** The sourced facts give the player a long grace (spawn rows must be blocked) and an audible alarm, and the stakes stay clear: one more clear can turn the run. This matches the genre card's "clutch rescue" feeling and B02.1 (squeeze, then release).

### M5. Next-piece planning
- **Moment.** The player looks at the NEXT box while the current piece falls and decides where the current piece goes so the next one also fits.
- **Game response.** One piece is shown in the NEXT panel (RULES-STUDY C56); SELECT hides it and a second press brings it back (RULES-STUDY C56, manual OCR). The randomiser picks a value 0 to 7, accepts it unless it equals the previous piece or the dummy 7, otherwise rolls again from 0 to 6 ("The randomizer features a slight protection against direct repetition", W1 summary). Author-computed odds: T 14.73%, S 14.73%, J, Z, O 14.29%, L, I 13.84% (RULES-STUDY C55, one source W2). There is a STATISTICS panel with a red 3-digit count per piece type (PRES-STUDY 1.6, SEEN on a tetris.wiki screenshot) that shows how long a piece has been missing.
- **Player account.** None found for this specific behaviour. Unknown.
- **Interpretation (mine).** One preview is enough to plan one move ahead and still leaves surprise; the randomiser is not a bag, so droughts happen and the statistics panel makes a drought visible and blameable on luck, not the player (B20.1 chance, D13.2 luck must not decide alone because repeat protection and one preview cap it).

### M6. "One more game": choosing a start level and beating TOP
- **Moment.** After game over the player returns to the level screen, picks a start level (0 to 9, or 10 to 19 by holding A while pressing START), sees the TOP score and starts again.
- **Game response.** Level select is Left/Right by 1, Up/Down by 5, A+START adds 10 (PRES-STUDY 1.4, from disassembly and manual transcription); the TOP score is shown on the level screen and in the HUD (PRES-STUDY 1.4, 1.6); a top-three table with names of up to six letters is kept until power-off, separately for A-Type and B-Type (RULES-STUDY C60, manual OCR); the score caps at 999,999 (W3 summary: "maxout"). The game goes START, curtain, high-score entry if it qualifies, then level screen (PRES-STUDY section 0).
- **Player account.** biggiemac42 (W6 summary) says the short games produce a "one more game" effect, "where you start again. And again." (summary fragments, not verified raw). Same author (W6 summary): "Compared to the past 3 decades, the optimal strategy has become defensive, careful, and anticlimactic" (a criticism of high-level maxout play, not of the rules at ordinary level).
- **Interpretation (mine).** Fast return to the level screen plus a visible TOP number is the retry hook (B14.1, B15.1, B19.1). Choosing the start level is the player's own difficulty setting.

### M7. The ending that rewards a high score
- **Moment.** The player's A-Type run ends with a score of at least 30,000.
- **Game response.** An ending scene is picked from the score: 30,000 / 50,000 / 70,000 / 100,000 / 120,000 give five different scenes (rocket launch, then the cathedral lifting off with a UFO for the top tier) (RULES-STUDY C62, from disassembly via W2 summary; rocket names are secondary; PRES-STUDY 1.14 SEEN a TV photo of the top ending with "SCORE 288320"). Below 30,000 there is no ending (RULES-STUDY C62).
- **Player account.** None.
- **Interpretation (mine).** This is the original's "see what happens next" for a run that has no level ladder: five score thresholds each unlock a picture (B15.1). The planner must decide whether endings are in scope; I list it here because it is the strongest "next" hook that is source-true.

### M8. Danger and relief by sound (music speed-up)
- **Moment.** The stack rises past the music's threshold, and the tune speeds up; clearing lines brings it back (return behaviour Unknown).
- **Game response.** Each of the three tunes has a fast variant (VGMPF page via PRES-STUDY section 5: Music 1 1:59, Music 1 Fast 1:04, and so on). The restart on a change is in RULES-STUDY C67 (secondary). Trigger height Unknown. Whether it returns to slow on clearing lines: Unknown.
- **Player account.** None.
- **Interpretation (mine).** The player hears the squeeze before they see the crisis (B02.1).

### M9. First piece wait (breath before the run)
- **Moment.** Play starts; the first piece waits about 1.6 s at the spawn point; Down ends the wait early (RULES-STUDY C26, C89, from W2).
- **Game response.** The player can read the board, and the music plays. No other response sourced.
- **Player account.** None. **Interpretation (mine).** A small breath that the original allows the player to skip.

### M10. Pause and select (SELECT hides NEXT)
- **Moment.** SELECT in play hides or shows NEXT (RULES-STUDY C56/C82). START pauses (manual via PRES-STUDY 1.8). What the pause screen looks like: Unknown.
- **Interpretation (mine).** A handicap switch: hiding the preview is a self-chosen harder rule.

## 2. Fun mechanics list

Priority: P0 = the build is not Tetris without it, P1 = strong appeal, P2 = polish. Frames are NTSC frames (about 16.64 ms; Ore steps at 1/60 s so use frame counts, not ms). Guide book codes are from `library/titles/guide_book/B_Game_Essence.md` and D_Design_Specifics.md headings; where a rule does not apply to the original I say so. "Catalogue" = `library/titles/EXTRA_FUN_MECHANICS.md` section and name.

### SOURCE rows (the original does this)

**F01. Charged sideways slide.** Catalogue: none (genre card feel "sharp-shift"). Codes: D02.1 (the response sets how a button feels), B21.1. Evidence: M1, W1, W2. Why it fits: a tap places, a hold slides, and charge kept through the entry delay is the skill that top players build on. Screen: the well. Trigger: Left or Right. Response: move one column on the press frame; keep holding for 16 frames, then move every 6 frames; the counter is not reset when the pad returns to neutral, only when a direction is first pressed; a tap that is blocked sets the counter to 16 immediately (wall charge); the counter continues through entry delay and line clear (W1 summary, RULES-STUDY C38, C39). Priority P0. Acceptance: with a piece at column 5 held right, it moves on frame 0, 16, 22, 28... (counted in a frame-stepped run); a blocked tap then a hold moves with no 16-frame pause; a direction held through the entry delay moves the next piece on its first frame of control.

**F02. Turns with no kicks.** Catalogue: none. Codes: B21.1. Evidence: M1, W1/W2/RULES-STUDY C22-C24. Why: a turn must be planned; being cancelled by walls is the cost. Trigger: A (clockwise), B (counter-clockwise) mapped to Ore's fixed keys by the planner. Response: apply the next orientation in the table (T, J, L four states; S, Z, I two; O one) if no overlap and inside the well, otherwise do nothing (no kick, no sound? Unknown whether a failed turn is silent; a rotate sound exists, ids Unknown). Priority P0. Acceptance: a piece against the wall cannot turn if the next shape needs a column outside; the same piece turns in open space; nothing shifts it.

**F03. Soft drop with points.** Catalogue: none. Codes: B01.1 (risk next to reward), B27.1. Evidence: W1 ("1/2G"), RULES-STUDY C30, C31, C32. Response: after 3 frames of Down the piece falls every 2nd frame; points 1 per row of the final continuous soft drop, not scaled by level, reset when Down is released, counted only if Down is the last act before the lock (the original's BCD bug that inflates the award is a choice for the planner; the research does not specify it as appealing). Priority P0. Acceptance: a piece held down from the top of an empty well falls with 3 frames start-up then a 2-frame step; releasing before the lock gives no drop points.

**F04. Lock-on-tick and entry delay rhythm.** Catalogue: none. Codes: B11.1 ("clinging to life invites more risk" applies to later ports, not this one: the NES has no lock delay, so this is the stricter version), B21.1. Evidence: W1 ("Lock delay ... not present"), RULES-STUDY C36, C40. Response: the piece locks on the first gravity tick it cannot move; then 10 to 18 frames of entry delay (10 for the bottom two rows, plus 2 for each higher group of four rows) before the next spawn; the NEXT piece shows during it. Priority P0. Acceptance: at level 0 a resting piece stays up to 48 frames before locking (its gravity tick); at level 18 it locks within 3 frames; the next piece appears 10 to 18 frames after the lock according to the height.

**F05. One preview and repeat-protected random pieces.** Catalogue: none (genre card default "next-and-fair"; the original is only "slightly" fair). Codes: B20.1, D13.1, D13.2. Evidence: M5, W1, RULES-STUDY C54, C55, C56. Response: show one NEXT piece; roll 0 to 7, reroll once from 0 to 6 if it equals the previous piece or 7; SELECT toggles the NEXT display. Priority P0. Acceptance: in a long run no piece shows up twice in a row more often than the reroll allows (repeat is possible after the second roll, W1 summary "slight protection"), the NEXT panel always matches the following spawn, and SELECT hides and restores it.

**F06. Statistics panel.** Catalogue: none. Codes: B27.1 (information to judge luck). Evidence: PRES-STUDY 1.6 (SEEN). Response: seven piece icons with a red 3-digit count each, incremented on spawn (increment moment: Unknown; the disassembly updates it with the next-piece step per W2 summary "updateStatisticsAndNext"). Priority P1. Acceptance: after N spawns the seven counts add up to N (or N+1 if the preview piece is counted: confirm in capture).
PACK correction (SOURCE_PACK section 3; V05, V06): SEEN, now not only a wiki screenshot: icon order T J Z O S L I, red 3-digit counts, unchanged border across levels; increment moment still not measured. Plan: ACCEPTED, counted at spawn (EA10, DC08).

**F07. Line-clear sequence.** Catalogue: Animation, "Resolve a chain in order" (Cards section 4; used here for the five-step opening, not a chain). Codes: H and D01 do not apply to the original; nothing added. Evidence: M2, W1, W2, RULES-STUDY C41. Response: on a lock that completes rows, play the row-completed effect; run 5 animation steps, one every 4 frames (20 frames), clearing cells from the two middle columns outward; then rows above fall; additional delay of 17 to 20 frames from the lock as in W1. Priority P0. Acceptance: a four-row clear shows the cells vanishing outward from the middle in 5 steps and the stack dropping after; no next piece appears until the sequence and entry delay are over.
PACK correction (SOURCE_PACK section 4, R5, R6; V07b, V08c): the five erase steps are MEASURED 4 frames apart, 2 cells per row per step, centre outward; first erase step to next spawn is 22 frames in 83 of 97 clears (same for 1 to 4 rows); rest-to-first-step is 7 to 14 frames; the rows drop over 3 to 4 redraw frames. The "17 to 20 extra frames" is the wiki's definition and is neither confirmed nor refuted. Plan: ACCEPTED (EA05, AN02).

**F08. Four-line (Tetris) flash and sound.** Catalogue: Hits and impact, "Finishing-hit accent". Codes: B11.1 (large clears need risk), B27.1 (riskier actions earn proportionally more: 1200 vs 40). Evidence: M2, W2 summary, PRES-STUDY 1.9. Response: when four rows clear, play a distinct sound and flash the background to white (flash count and period Unknown; a capture is needed); award 1200 x (level + 1). Priority P0. Acceptance: a single, double and triple play only the row-completed sound with no flash; a four-row clear flashes the screen and plays a different sound; score rises by exactly 1200 x (level after clear + 1) (a Tetris that takes a level-0 run from 6 to 10 lines scores 1200 x 2 = 2400, because the level after the clear is used, W4 summary).
PACK correction (SOURCE_PACK sections 4 and 7, R7; V07b, V08, V08c): the flash count and period are no longer Unknown. A four-row clear gives 5 flashes of 1 frame each, on the same frames as the 5 erase steps (4 apart); only the grey maze surround goes white, not the whole screen or the well; none for 1 to 3 rows. Plan: ACCEPTED (EA05, AN03, sfx_ttr_four). The "Tetris sound" is still Unknown (U01).

**F09. Score and top score in the HUD.** Catalogue: none. Codes: B19.1, B27.1. Evidence: W3, PRES-STUDY 1.6. Response: SCORE six digits, TOP six digits, LINES (3 digits, "LINES-008"), LEVEL (2 digits), A-TYPE box; the digits add exactly as the scoring table and the line-clear step update. Cap 999,999. Priority P0. Acceptance: all five boxes present and updating; scoring matches F08, F03.

**F10. Speed staircase with colour change.** Catalogue: none. Codes: B13.1, B02.1, B01.1. Evidence: M3, W1, W2, RULES-STUDY C28, C45. Response: gravity table above; level +1 every 10 lines (first level-up at min(start x 10 + 10, max(100, start x 10 - 50)) lines for start levels 0 to 9: 10 x (start + 1); start 10 to 19 differ, see RULES-STUDY C45); block palette changes at each level (10 palettes, level mod 10); a level-up sound. Priority P0. Acceptance: a frame-stepped run shows 48 frames per row at level 0, 3 at level 18, 2 at level 19, 1 at level 29; the colours change on the line that raises the level.

**F11. Fast music near the top.** Catalogue: Horror, stealth and tension, "Light signals a change" (an audio version). Codes: B02.1. Evidence: M8, PRES-STUDY section 5, RULES-STUDY C67. Response: when the stack passes the threshold row (Unknown from the sources, planner must choose or request capture), switch to the fast variant of the chosen track, restarting it; return rule Unknown. Priority P1. Acceptance: filling the well to the chosen row makes the music speed up audibly; clearing back below it follows the chosen return rule.
PACK status (SOURCE_PACK section 8, U02, U04): still no audio captured and trigger height still Unknown. Plan: ACCEPTED with generated heights (on 16, off 14; EA11, CH15).

**F12. Game over curtain, then retry loop.** Catalogue: Rewards, "Show how close you came" (only if A03 is accepted). Codes: B14.1 and B14.2 (quick retry, effect about one second): the original's curtain fills 20 rows and ignores START while lowering (PRES-STUDY 1.10), the step period is Unknown, so B14.2's one second may be overridden by accuracy: record the measured period before judging. Evidence: M4, M6, PRES-STUDY 1.10, section 0. Response: when the next piece cannot spawn, a tile curtain fills the 20 rows from the top; START ignored while it moves; then name entry if the score ranks top three; then START returns to the level screen. Priority P0. Acceptance: top-out shows the curtain and then the level screen with no unskippable screen beyond the curtain and the name entry; time from top-out to the level screen is recorded in frames.
PACK correction (SOURCE_PACK section 2 steps 6-9, R1-R4; V09, V09b, V10, V15, V16): MEASURED order after top-out is curtain (one row per 4 frames, 20 rows = 80 frames, curtain then held full 133 frames), then the ending scene if score >= 30,000, then name entry if ranked, then level select (cursor on the last level played). It never returns to the title. Delay before the first curtain row: CODE says 16 frames, frames show 94-100 from the last well change (different start events, R4 NOT RECONCILED). Game over below 30,000: not captured (U14). Plan: ACCEPTED (EA14, DC09, SC07, SC08, SC11; CH11 chooses 16).

**F13. Level select and music select.** Catalogue: none. Codes: B24.1 (the player chooses the difficulty). Evidence: M6, PRES-STUDY 1.3, 1.4. Response: game type then music (MUSIC-1, MUSIC-2, MUSIC-3, OFF; preview plays), level 0 to 9 (Left/Right 1, Up/Down 5), A+START adds 10; TOP score shown; START begins. Priority P1. Acceptance: all start levels 0 to 19 reachable; the level chosen sets the gravity row and the first level-up line count.

**F14. Top-three score table with names.** Catalogue: none. Codes: B19.1. Evidence: RULES-STUDY C60, PRES-STUDY 1.11. Response: top three names (up to six letters) and scores per game type, shown on the level screen; name entry screen after a ranked run (up/down letter, left/right cursor). Whether the original saved beyond power-off: no (erased at power-off, RULES-STUDY C60); Ore saving is a planner decision. Priority P1. Acceptance: after a ranked run a name can be entered and appears on the level screen.

**F15. Score-gated endings (A-Type).** Catalogue: Rewards, "Rare reward reveal". Codes: B15.1 (something to look forward to). Evidence: M7. Response: when the run ends with a score of at least 30,000 / 50,000 / 70,000 / 100,000 / 120,000, show the matching ending scene; none below 30,000. Scene contents are secondary-sourced (only the top tier has a SEEN photo). Priority P1 for the planner to scope (not P0, since the preplan's mode is endless marathon). Acceptance: each threshold produces a different scene; just below 30,000 shows none.
PACK correction (SOURCE_PACK section 9, R9, R15; V10-V14, Q05): five tiers SEEN at 030235, 050763, 075059, 108293 and 299025 (rocket, bigger red rocket, shuttle with flame, cathedral with saucer); boundaries 30k/50k/70k/100k/120k are from code comments (U11). Scene duration 12.97-13.82 s from curtain cut to name entry, including the 133-frame curtain hold. Plan: ACCEPTED, art replaced by original scenes (SC08).

### ADDED rows (game feel the original lacks; none of them changes rules, timing or scoring)

**A01. Lock flash on the landing cells.** Catalogue: Animation and visual effects, "Contact particles". Codes: H (effects) generally; not scored here. Evidence: none from the source; the original has a lock sound only (W2 summary). Why it fits: the placement is the repeated action; a one-frame brighten answers "did that lock?" at any speed. Screen: well. Trigger: the lock. Response: the four locked cells draw at full white for 2 frames during the entry delay (10 to 18 frames), then the normal colour; no extra frame is added to the entry delay and no input is blocked. Priority P2. Acceptance: on every lock the four cells flash for 2 frames inside the existing delay; the next piece appears on exactly the same frame as without it (checked by a frame-stepped comparison).

**A02. Score pulse on a Tetris.** Catalogue: Rewards, "Build to a score payoff". Evidence: none from the source. Why: gives the biggest payoff a readable number. Screen: SCORE box. Trigger: a four-row clear. Response: the SCORE digits draw white for the same frames as the F08 flash; the number itself updates exactly when F08 says. Priority P2. Acceptance: the score changes on the same frame as in the original timing; only the colour of the digits differs. Does not change scoring.

**A03. Gap to TOP on the game over panel.** Catalogue: Rewards, "Show how close you came". Evidence: none from the source; the original shows TOP in the HUD (PRES-STUDY 1.6). Why: a near miss gives a reason to try again (B15.1, B19.1). Screen: after the curtain and name entry, before or on the level screen. Trigger: top-out. Response: a one-line "SCORE x, TOP y, short by z" (or "NEW TOP"), shown without lengthening the time before control returns. Priority P2. Acceptance: after a game over the line shows the right numbers and START is accepted with no added wait.

**A04. Danger tint on the well border.** Catalogue: Horror, stealth and tension, "Light signals a change". Evidence: none (the original uses music only). Why: supports F11 for players who play muted (the owner's tests run silent). Screen: well border. Trigger: the same condition as F11. Response: border shifts toward red while the fast music variant is playing, returns when it stops; no change to input or timing. Priority P2. Acceptance: the border colour changes exactly when the music variant changes.

**A05. Last level remembered on retry.** Catalogue: Controls and timing, "Fast retry". Evidence: unknown whether the original keeps the last start level on the level screen (not in any source read). Why: one fewer step on a retry. Screen: level screen. Trigger: START after a game over. Response: the cursor starts on the last chosen level; the player still presses START. Priority P2. Acceptance: after a run at level 9, the cursor is on 9. Does not change rules.
PACK correction (SOURCE_PACK section 2 step 9, V16): the original DOES keep the last level (cursor on 9 after a level-9 run). A05 is therefore a SOURCE row, not ADDED. Plan: DROPPED as an addition (tetris.md section 12: "not added: the original already does it"); the behaviour is built as part of SC04.

## 3. What would damage the appeal if changed

The planner should not "improve" these; they are the appeal (B21.1 faithfulness; B11.1 the stack is the risk):
1. Adding a ghost piece, a hold slot or a hard drop. The original has none (W1 summary), and each lowers the risk that makes the 4-row clear valuable.
2. Adding lock delay with resets, wall kicks or floor kicks. The original locks on the first tick that cannot fall (W1, RULES-STUDY C24, C36); kicks and resets change what a tight stack means.
3. Replacing the repeat-protected random pick with a 7-bag. The original can drought (M5); the statistics panel exists because of it.
4. Showing more than one NEXT piece.
5. Smoothing, rounding or compressing the gravity table (48 down to 1 frame per row, with plateaus); in particular merging 19 to 28 into the slope, or making level 29 survivable.
6. Changing the scoring ratio (40, 100, 300, 1200 x (level + 1)) or making the four-line clear a smaller multiple.
7. Shortening or removing the entry delay or the 17 to 20 frame line-clear delay, or letting the next piece spawn during the clear animation. This changes how a Tetris plays.
8. Adding input buffering or initial rotation during the entry delay. The sources do not say the original buffers a turn (Unknown); the sourced behaviour is that the DAS charge (not turns) carries through the delay.
9. Changing DAS from 16 then 6 (e.g. to a faster standard), or resetting the charge when the pad returns to neutral.
10. Making the game-over curtain longer or more elaborate, or adding unskippable screens before the level screen (B14.1).
11. Giving the player levels beyond 29 as a smooth difficulty ladder; the original ends the game at the kill screen as designed (W3 summary).
12. Replacing the speed-up music with a constant track, or loud effects that cover the line-clear and Tetris sounds (the guide book's "extra effects must preserve responsive controls" in PLAN_FAST_GAMES goals).

## 4. Unknown, unverified, and capture requests

[Reconciled 2026-12-07 with SOURCE_PACK: CLOSED by the pack are the flash count and period (5 x 1 frame), the curtain step period (4 frames a row), level screen keeps the last level, ghost absent (about 20 min), pause look (black, blue PAUSE). Still open: sound character and event mapping (U01-U03, U16), music trigger height and return (U04), turn buffering, NEXT-hidden look (U10).] Unknown (no source read stated it): the flash count and period of the Tetris flash; the music-speed trigger height and return behaviour; the curtain step period; the lock, move, rotate, pause and level-up sound character and event mapping (ids partly in the disassembly, unresolved); whether a failed turn is silent; whether input is buffered during entry delay for turns; whether the level screen keeps the last level; ghost piece (no source read mentions it, so absent is assumed from W1 only); pause screen look; the exact top of the stack at which the fast music starts; per-level palette colour names. Unverified: every web quote above is from a tool summary; a re-fetch of raw text of W1, W2, W6 would confirm wording. W9 and the CTWC interview pages were not read.

Capture requests for Fable (to resolve the above): NES Tetris US NTSC, A-Type, level 0 and level 19, (1) a Tetris clear at 60 fps frame by frame for the flash and sound, (2) a stack rising to the top for the music change, (3) a top-out curtain with the START press, (4) a level-up line (10 lines) for colour and sound, (5) the level screen after game over. Candidate sources: the CTWC 2018 final and "NES Longplay - Tetris - 999999 Points" (https://www.youtube.com/watch?v=QwgGjHDBQwI, not viewed, no timestamps known). [Superseded: the captures now exist in `library/refs/tetris/run_71207/captures/`.]

## 5. Plan acceptance status (reconciled with tetris.md section 12, 2026-12-07)

| Rows | Plan decision | Note |
|---|---|---|
| F01, F04, F05, F06, F07, F08, F09, F10, F12, F13 | accepted as written | built in EA01-EA14, EA19, SC03-SC07 |
| F02 | accepted, plus a quiet tick on a refused turn (an ADDED sound; the source does not say whether the original is silent) | sfx_ttr_blocked |
| F03 | accepted WITHOUT the original's BCD point inflation (planner choice CH12) | EA07 |
| F11 | accepted with generated stack heights (on 16, off 14) because the source gives none | EA11 |
| F14 | accepted, scores persist across launches (the original forgets at power-off; generated, CH09) | EA15 |
| F15 | accepted, five tiers, original scene art replaced | SC08 |
| A01 | accepted but only on locks that clear no row, so it never overlaps the erase steps | AN04 |
| A02, A03, A04 | accepted (A03 shown on the level screen, adds no wait) | AN03, SC04, AN07 |
| A05 | DROPPED as an addition: the original already keeps the last level (V16), so it is a source behaviour built in SC04 | PACK section 2 step 9 |
| What would damage the appeal, items 1-12 | all kept as the not-to-change list | plan section 12 last line |

Dropped rows: only A05, for the reason above. Nothing from the SOURCE rows was dropped.

## Guide book score: Planning (run tetris-71207)

Scored 2026-12-07 by the fun monitor against `tetris.md` (718 lines, read in full). Every question in the Fun-score checklists of chapters B, C, D, N, J and I was answered (325 checks): yes = 1, partly = 0.5, no = 0, n/a with reason. The check questions and the plan text were read in full; the long rule bodies were read only where a question was not self-explanatory (they were not opened for most checks, so a few partly scores lean on the question wording).

| Chapter | Applicable checks | n/a | Points | Percentage |
|---|---|---|---|---|
| B Game Essence | 33 | 29 | 29.0 | 87.9% |
| C Planning and Game Design | 38 | 35 | 33.5 | 88.2% |
| D Design Specifics | 17 | 44 | 16.0 | 94.1% |
| N Game Concepts | 25 | 28 | 21.5 | 86.0% |
| J UI | 28 | 19 | 21.5 | 76.8% |
| I Audio | 17 | 12 | 14.0 | 82.4% |
| **Overall** | **158** | 167 | **135.5** | **85.8%** |

**Result: PASS** (85.8% is at or above 80%, and chapter B has no "no": its eight partlys are listed below, none is a zero). Chapter J is under 80% by itself; it is the weakest chapter and the first to fix.

### Every no (score 0)

| Rule | Where in the plan | Fix | Owner |
|---|---|---|---|
| C23.2 count the score up | section 13 C23.1 note claims "the original updates at once" but no capture or pack row states it (pack section 6: "Score check against the frames was not made") | cite a capture frame pair (V07 against V07b/V08) for the original's update timing; if it updates at once, mark n/a with that citation, else add a count-up [A] that ends by the end of the clear sequence | planner |
| N04.6 explain how the game differs from genre expectations | sections 4.3, 6 SC10 | add one line on the Keys page and SC03 or SC04 help text: "NO HOLD, NO GHOST, NO HARD DROP" (a line of text, no tutorial) | planner (text), UI |
| J03.9 volume and brightness settings | section 6 SC09/SC10 list only RESUME, KEYS, QUIT | add a SOUND item to SC09 with separate music and effects volume steps (or state the engine's global settings page and link it) | UI, coder |
| J10.2 pause during cutscenes | TR06 pauses only from SC06; SC08 (660 frames) has no pause | allow R to pause on SC08 (freeze the scene and its track) | UI |
| J11.4 control profiles | section 4.3 mentions only the Keys page | state that remaps persist and reload through the engine's settings file; no named profiles (the engine has none) or add one | coder |
| I07.2 recognise the arrangement by melody | section 9 rules and section 17 | DELIBERATE, an owner rule (do not quote the original's three tunes), not a source fact. Accept as a known loss; note it in the owner's not-allowed list. Counted 0 on purpose | none (owner decision) |
| I08.1 keep the original melody and quirks | section 9, section 17 | same as I07.2 | none (owner decision) |

### Every partly (score 0.5)

| Rule | Where | Fix | Owner |
|---|---|---|---|
| B02.2 a win helps against the next challenge, with some choice | section 13 B02 row | add one sentence: a clear lowers the stack (more room), and the player chooses which rows to clear, trading height for a bigger clear | planner |
| B02.3 one-line fun reason per mechanic | section 4 rows carry source and check but not a fun line | copy the "Why it fits" line of each F row into section 12's table | planner |
| B05.1 failure eases difficulty without humiliation | section 13 B05.1 | the original offers none; add that the level screen opens on the last level and shows the "LOWER LEVEL = SLOWER BLOCKS" line after a run; no automatic easing (accuracy: SOURCE_PACK section 10, level select only) | planner |
| B13.3 calm stretches and a place to gather extra gains | section 11.1 plateaus | name the calm stretch (levels 0-8, 48 to 8 frames a row) and the gains place (build one open column at the slow levels for four-row clears) in section 13 | planner |
| B17.3 rate the challenges for a beginner and an expert | section 1 target player | add a two-line table: beginner (start level 0, safe stacking, survives to about 100 lines), expert (level 18 and up, tetris hunting) | planner |
| B21.1 invented only where the original gives nothing to copy | CH13 (re-press Down after a lock, UNVERIFIED from memory), CH09 (saved scores), A-rows | CH13: verify against a capture or set `release_after_lock` false by default; the rest are labelled additions and are fine | planner, coder |
| B24.1 and D14.3 help for a player who keeps losing | section 13 B24.1 | only the start level exists (level 0 is the floor); add after three top-outs under 5,000 a line on SC04: "TRY THE NEXT BOX FOR A SLOWER START" is not possible at 0, so accept the original (pack section 10) and record it as an accuracy partly; no change required | planner (record) |
| B29.1 tested with a new or handicapped player | section 13 B29.1 (bot at reduced skill only) | add to section 14 AB06 a run at `bot_skill` "novice" from level 0 that reaches 100 lines; note the plan has no human tester | planner, coder |
| C01.2 same speed if the frame rate drops | section 1 (60 Hz fixed step) | state that the engine's step accumulator runs 0-N whole steps a frame so speed holds at low frame rates, and add a check | coder |
| C03.1 meter to the next reward | section 13 C03.1 | the original shows LINES, LEVEL and TOP only (SOURCE_PACK section 3); partly by accuracy. Optional [A]: none planned | planner (record) |
| C12.1 every press answers in every state | SC01 first 255 frames, SC07 before full | original ignores them (pack steps 1 and 6); add a very quiet tick or a blink so the ignored press shows, or record as accuracy | UI, sound |
| C17.4 optional goals revealing new ones | section 10.1 shows all seven at once | show achievements with the next unmet one highlighted; no locked-secret list needed | UI |
| C20.2 and J11.1, J03.6 remap and default bindings | section 4.3 "if the engine does not support board rows it is a known limit" | confirm in EA13 that the Keys page remaps the board rows and shows defaults; else add the rows | coder |
| C27.2 every cutscene and credits skippable | credits first 255 frames locked (section 5.1) | override J10.1 is stated with the original's lock (V01 7.0 s shown, CODE 255-frame waits); change `credit.lock_frames` to 0 if the owner prefers skipping | planner (owner choice CH07) |
| C28.2 opening makes the main threat clear | section 13 C13.1 timeline | the threat (a rising stack) is not shown until the stack grows; the first piece hang and NEXT help; accept, or add to the SC04 help line "KEEP THE STACK LOW" | planner |
| D10.2 re-test difficulty after the last performance change | section 14 AB06 | add a final run of the key frame checks (EA05, EA06, balance json) after the last performance change | coder |
| I02.2 every action has a sound | section 9.2 | soft drop steps and the first-piece hang end have no sound; add a quiet tick every 2nd soft step or record as accuracy (the original's soft-drop sound is Unknown, U01) | sound |
| I04.1 music only as loud as the visual style supports, ambience fills the world | section 9 says ambient none (accuracy) | the original has none (pack section 8); partly by accuracy, no change | sound (record) |
| J03.1 options menu covering controls, display, audio | SC09 | see J03.9: SOUND item; display and subtitle options do not exist in this game | UI |
| J10.1 every logo and intermission skippable | SC01 first 255 frames | same as C27.2 | planner |
| J11.2 remap screen shows the controller layout and an exit | SC10 | add pad button names beside keys (already planned) and state Back exits | UI |
| J13.1 each menu item has a description when highlighted | SC09, SC03, SC04 | add one line of help per highlighted item in SC09 (RESUME, KEYS, QUIT TO TITLE), SC03 (track names) | UI |
| J14.1 menu items guessable from pictures | SC09 text only | add small icons beside RESUME, KEYS, QUIT (code-drawn) | UI |
| N01.3 stage start and end with a short cue and a clear celebration | section 9.2 | a level-up arpeggio exists; add a short cue when a run ends (the curtain noise only); optional | sound |
| N05.1 same polish in every area | section 14 AB02 judges art only | give AB04 sound the same judge pass (Fable 8/10) | planner |
| N07.4 balance tuned after final performance settings | section 14 AB06 | same as D10.2 | coder |
| N11.2 fast pieces readable at the target resolution | section 6 | add a capture check at level 29 (1 frame a row) that the piece stays readable at 640x480; no change to speed (accuracy) | coder |
| N11.4 holds the target frame rate in the busiest scene | section 13 N11.4 | add a frame-time check to AB05 for the four-row clear with the ending background and the full HUD | coder |

### Every n/a and its reason

- **B (29)**: B01.1, B01.2, B01.4, B03.2, B13.2, B16.1, B16.2, B18.1-B18.4, B20.2, B25.1, B26.1, B28.1 (no enemies, bosses, weapons, units or special moves; the pieces and the stack are the only actors, SOURCE_PACK section 1); B04.2 (no world to suggest life); B05.3 (difficulty is fixed per run); B07.1-B07.3 (no movement powers or levels); B08.2, B09.1-B09.3 (no collectibles, missions, currency); B13.4 (no player growth; the game has no items or stats); B14.2 (accuracy: the original's curtain is 80 frames after a 16-frame delay, V09/V09b, SOURCE_PACK R3, so the effect is 1.6 s); B19.2 (no AI opponent; the auto-player is a test tool); B23.1 (the game has real risk); B26.2 (no random hit/miss rolls; the deal's chance is covered by B20.1 and D13.2).
- **C (35)**: C02.2 and C28.1 (accuracy: the original opens on a legal screen locked about 255 frames, then title and two menus before play, SOURCE_PACK section 2 steps 1-4); C02.3, C10.1-C10.4 (accuracy: the original has no tutorial; its flow is steps 1-9 of section 2, no teaching screen); C03.2, C17.2, C08.1-C08.5, C13.1-C13.4 (no upgrades, errands, stages or story); C14.1, C14.2 (no spectating, no random rewards); C15.1-C15.3 (no camera, bob or shake: fixed 2D screen); C21.1-C21.5 (no customisation); C24.1-C24.3 (no characters, pieces only); C26.1-C26.4 (no CPU opponent).
- **D (44)**: D01.1, D01.2 and D04.1-D04.8 (accuracy: the original has no hit stop or shake; its clear sequence is the only pause, V07b, V08c; no hits exist); D02.2, D02.3 (no character swap, no analog stick); D03.1-D03.6 (no jumping); D05.1-D05.3, D09.1-D09.3 (no camera, no map); D07.2, D07.3 (no character or feet); D08.1-D08.4 (no ledges); D11.1, D11.2 (no stick); D12.1-D12.3 (accuracy: no tutorial in the original; no characters); D13.3 (not a party game); D14.1 (not a casual catch-up game); D15.1, D15.2 (no playable options); D17.2, D17.3 (no loading, no flip screens); D18.1-D18.3 (no projectiles).
- **N (28)**: N01.1, N02.2-N02.5, N03.1, N03.3, N03.4, N04.2, N04.4, N05.2 (the original has no collection mode), N06.4, N07.3, N08.2-N08.4, N09.2-N09.4, N10.1, N10.3-N10.7, N11.3, N12.3, N12.4 (no enemies, characters, helpers, stages, summons, power-ups, collectibles; one mode only).
- **J (19)**: J02.3 (accuracy: the original has one fixed text size); J03.2, J03.4, J03.5, J03.7, J03.8 (no display options, no easing options behind a switch, no spots to announce, no vibration, no speech); J03.3 (2D); J04.2, J04.3 (no loading is planned, section 5.1); J05.1, J05.2 (no dialogue); J08.1, J08.2 (menus are single-path lists with the confirm cell first, no weighted tiles); J12.1-J12.3 (no dialogue); J15.2-J15.4 (no portrait, no character behind the HUD, no overhead markers).
- **I (12)**: I02.3, I02.4, I05.2 (no footsteps or materials); I03.4 (no original sounds are used; the not-allowed list replaces them, section 17); I06.1-I06.3 (no voice); I07.1 (no battle rounds; the run is endless); I09.2, I09.3 (no simultaneous or rapid hits); I11.1, I11.2 (accuracy: the original has no ambience, SOURCE_PACK section 8).

### NOT ASSESSED

None. (Every check had a plan section or a source fact to answer against. Checks whose answer rested on a source fact the pack lacks, such as C23.2, were scored as a no with the fix "cite or add", not left unscored.)

### Changes for the planner (tetris.md is not edited here)

1. Section 13: add the B02.2, B02.3, B13.3, B17.3, B05.1 and C28.2 sentences above; cite a capture for the C23.2 claim or mark it.
2. Section 6 and 12: add "NO HOLD, NO GHOST, NO HARD DROP" to the Keys page, SC03 or SC04 help text (N04.6); add a SOUND item to SC09 (J03.9, J03.1); allow pause on SC08 (J10.2); add one help line per SC09 and SC03 item (J13.1).
3. Section 14: add a novice-bot run (B29.1), a frame-time check (N11.4, N11.2), a final difficulty re-run after the last performance change (D10.2, N07.4), the sound judge pass (N05.1).
4. CH13: verify "release Down after a lock" against a capture or default it off (B21.1).
5. Section 12 table: A05 is a source behaviour, not an accepted addition; keep as written.

