# puyo puyo: Ore build brief (job A4, run puyo-91209)

> 14 Dec 2026 cleanup: the `*_research.md` files named below were removed (the Research phase no longer exists; git history keeps them), and the `work/` backups named below were moved to a local backup folder outside the repository (listed in `_moved.tsv`).

Title exactly "puyo puyo". Concept (N12.1): pop four, chain it, bury the rival. Sources: R = puyo_puyo_research.md (S1-S17 inside it), F = puyo_puyo_fun.md, M = library/matching/out/puyo_puyo.json. 60 steps a second, all times in frames (C01.1, C01.2). Every value not sourced is "(generated)"; the tuning values live in a data file, not code (K chapter). The well, piece, HUD and callout mechanics in engine/game/gridboard* are EXTENDED (no second copy); the tetris record's keys, pause and danger frame are reused. The second well is always AI and has no key input.

Rule set: the 1994 sequel (Tsu). Where the book and the original differ: B14.2 asks a failure effect of about 1 s; the original shows a longer loss, kept short here (section 4). C25.1 asks colour plus shape: each colour gets its own mark drawn at run time on the blob face (section 10), and brightness order is also checked in greyscale (C25.2).

Audience (B17.1, N01.2, N09.1): casual to competent puzzle players, one hand on the left keys. Stage 1 falls 36f a row with a 20 % AI misdrop and stage 2 32f with 15 %, so a casual player finishes a bout and stage 2 is the first test; the penalty (run ends, result at f90, then a continue at that stage) is short against it. Pulls (B20.1): competition (AI bouts), chance (seeded pairs), imitation (opponents counter chains), vertigo (stack height, danger frame). Concept (N07.1): build high for more, risk topping out.

Ours versus the original (C22.1):
- Auto-player proves the whole ladder; the original has none.
- 6 achievements and a kept best score; the original has an EXP table.
- One voice file pitched per speaker, not 8 voice sets.
- Tray of at most 6 icons with a "+" mark; reveal per bout with a 7-pip strip.
- Continue at the lost stage with an "EASED" label, capped at 3 steps.

## 1. Rule set
| Item | Value | Source |
|---|---|---|
| Well | 6 columns x 12 visible rows + 1 hidden row (row 13). Blobs in row 13 never pop; a group touching only row 13 waits until it falls to row 12 or lower (ghost chain) | R1 S13 S16 |
| Above row 13 | Anything pushed above row 13 is removed (generated) | R1 |
| Spawn | Column 3: pivot at row 12 (top visible), partner at row 13 (above), vertical | R1 S12; M piece-spawn-top |
| Spawn blocked / loss | Loss when cell column 3 row 12 is filled after everything settled (no pop, fall or garbage pending). Spawn needs rows 12 and 13 of column 3 free | R1 S1 S12 |
| Pair | 2 blobs, colours drawn from the stage's set (4 or 5), random, seeded (generated); next 2 pairs shown in NEXT box (M piece-shapes, next-piece-preview) | M |
| Controls | A/D move, S soft drop, Q turn counter-clockwise, E turn clockwise, 1 pause. No hard drop. No other keys (fixed left-hand set) | M; R2 |
| Move repeat | First step on press; hold repeats after 12f, then every 3f (generated) | R2 unknown |
| Soft drop | 2f a row while S held; +1 point a row (user rule; R2 gives no value) added to score and, per S13, to the next chain's garbage points. Stops while A or D is held (R2 S14 quirk; copied) | R2 |
| Fall (gravity) | f a row per stage, section 5; same for both wells in a bout | M gravity-by-level |
| Pivot rotation | Pivot blob fixed, partner steps a quarter turn around it: Q = up, left, down, right; E = reverse | R2 S12 |
| Wall kick | Turn into a wall or filled cell sideways: pair shifts 1 column away, then turns; if that cell is also blocked, quick turn applies | R2 S11 |
| Floor kick | Turn puts the partner below pivot into floor or stack: pair lifts 1 row | R2 S11 |
| Quick turn | Second tap of a turn key within N = 12f (generated; R2 gives none) when both sideways cells are blocked: pair flips 180 degrees in 6f (F12) | R2 S6 S11 |
| Lock delay | Pair resting on stack waits 12f (generated; R2 S14: none in Tsu, M lock-delay asks one); a move or turn resets it, at most 3 resets; S held ends it at once | M |
| Split pair | When one blob lands and the other has no support: split detected after 2f (pivot falls) or 3f (partner falls) (R2 S14); the loose blob falls 2f a row until it lands; no relink | R2 S14 |
| Pause | 1 key toggles; RESUME only; input and timers frozen; music silent | M |
| Hint | "A D MOVE  S DROP  Q E TURN  1 PAUSE" shown during READY/GO (72f) of stage 1 and in the pause panel; gates nothing (C02.3, C10.2, D12.1) | generated |
| Menu keys | W/S or A/D move focus, E or a mouse click confirms; Enter and Space are not used (C12.2, J09.1) | owner key set |
| Logic step | Fixed 60 Hz; rendering may skip frames, speed never changes (C01.2, D10.1) | generated |
Source column (C09.1): R/S/M/F ids are sourced and exact; "generated" is tunable in the data file. Verbs (B22.1): move (reward: place; risk: blocks a column), turn (fit; kick or quick turn error), soft drop (+1 a row; less time to fix), fire (chain score; empties the stack), offset (cancel tray; spends the chain).

## 2. Pop, chain and score
- Pop: 4+ same-colour blobs joined up, down, left or right; no diagonals; row 13 never counts (R3).
- Garbage (grey) never pops in a group; each garbage blob orthogonally next to a popping group is cleared with it (R3 S1).
- After a pop: blobs above fall (F13), a new group pops = next chain step. Risks (C07.2): pop early (small chain), fire early (weak chain), fire late (tops out).
- Score per chain step = 10 x PC x clamp(CP + CB + GB, 1, 999). PC = blobs popped that step (garbage cleared counts 0). CB from number of colours that popped that step; GB summed over each group that step (R4 S2 S8).

| Chain step | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19+ |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| CP (Tsu, S8 only) | 0 | 8 | 16 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 256 | 288 | 320 | 352 | 384 | 416 | 448 | 480 | 512 |

| Colours popped | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| CB (S2, S8) | 0 | 3 | 6 | 12 | 24 |

| Group size | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11+ |
|---|---|---|---|---|---|---|---|---|
| GB (S2, S8) | 0 | 2 | 3 | 4 | 5 | 6 | 7 | 10 |

- Worked 3-chain (generated example): step 1, four red: 10 x 4 x clamp(0+0+0 -> 1) = 40. Step 2, four green: 10 x 4 x (8+0+0) = 320. Step 3, five blue: 10 x 5 x (16+0+2) = 900. Chain total 1260 (plus soft-drop points). Garbage by section 3: 40 -> 0 carry 40; 360 -> 5 carry 10; 910 -> 13 carry 0; total 18.
- Score counts up on screen point by point over at most 30f (C23.2); best score kept in saved stats; HUD HIGH SCORE and SCORE plates.
- All clear: well empty after the last pop step: +30 garbage added to the player's next chain (R5 S3, equal to 2100 points at 70; the sequel's all-clear value), gold star flag by the tray until used, ALL CLEAR banner 90f (F8), sfx perfect_clear.

## 3. Garbage
| Item | Value | Source |
|---|---|---|
| Rate | 70 points per garbage blob. Computed per chain step: (step score + carry) / 70 rounded down, remainder kept as carry for the next step and chain of that player; carry reset at bout start (generated carry) | R5 S3 S7 |
| Offset | Garbage a chain makes first removes the maker's own tray count one for one; only the surplus is sent. Tray never goes negative | R5 S3 S6; F6 |
| Cap | At most 30 garbage fall in one turn (5 rows of 6); more stays in the tray for later turns | R5 S15 |
| When it falls | After the receiver's pair settles with no pop pending and tray above 0, only if the receiver's last settle made no pop. Tray pulse 12f first (F5) | R5 unknown; F5 |
| Columns | Full rows fill all 6 columns; a part row (1-5 blobs) lands in distinct random columns (seeded) (generated; R5 unknown) | generated |
| Tray icons | small 1, large 6, rock 30, star 180, moon 360, crown 720; shown largest first, at most 6 icons; any count above what 6 icons show is kept and the last icon gets a "+" mark | R5 S15; M |
| Margin time | Starts at 96 s of bout time (S3 infobox; units unclear, R5). Then target points 70 x 0.75, rounded down, and again every 16 s: 52, 39, 29, 21, 15, 11, 8, 6, 4, 3, 2, 1 | R5 S4; start generated |
| Garbage in cascade | Garbage that falls while chain pops are pending waits until the cascade ends | generated |
Push and pull check (B10.2):
| Rule | Pushes | Pulls / lets back in |
|---|---|---|
| Offset | the maker: own tray shrinks first | the rival: only the surplus is sent |
| Cap 30 | the receiver: 5 rows a turn at most | the rest waits in the tray, time to answer |
| Counters (stages 3, 5, 7) | the AI fires at its tray threshold | the player's big chain can be cancelled |
| Margin time | both sides: target points fall 25 % per 16 s, small chains send | a trailing side gets garbage out sooner |
| All clear | +30 garbage on the next chain | the player who wiped the well is back in |

## 4. State and timing for one turn (frames)
| State | Frames | Notes |
|---|---|---|
| Ready / go | 72 (READY 0-35, GO 36-71, cue ready_go); input live from 72 | M ready_go 1.2 s |
| Spawn | 0 added; pair appears the frame after the last phase ends; input live that frame (F1, F11) | R9; F1 |
| Fall | stage f a row; soft drop 2f a row | section 5 |
| Lock delay | 12, resets max 3 | generated |
| Lock squash | 8 (3 down to 85 % h, 5 back, overshoot 104 %); visual only, no input delay (F11) | F11 |
| Split fall | 2-3f detect, then 2f a row | R2 S14 |
| Pop flash | 6 (white tint, scale to 110 %), hit stop at its start: 4 for a group of 4-5, 6 for 6+ blobs or chain step 4+ (D04.5); line_clear peaks within 2f of the flash start (I09.1) | F1 |
| Pop and shards | 14 more (20f from landing to gone) | F1 |
| Cascade fall | starts 2f after pop ends; 8 px per f squared per blob; join highlight 4f | F13 |
| Step gap | next step pops at least 24f after the previous pop started | F2 |
| Garbage warning | 12 (tray pulse, well top row 10 % red) | F5 |
| Garbage fall | cascade rule; landing squash 8; shake 2 px (1 row) or 4 px (3+ rows) for 8f, well only | F5 |
| Chain counter | punch 8f, held 40f after last pop, fade 12f | F2 |
| Next spawn | frame after all of the above is idle | |
| Danger (F7) | frame pulse 1 per 30f, X blink 20f; on when any column reaches row 10 or column 3 reaches row 11 | F7 |
| Win bout | loser's blobs grey and fall out 40f, freeze 8f, YOU WIN banner 90f, reveal starts at f120 | F9 |
| Loss | red flash 10f, grey cascade 20f, YOU LOSE banner, result screen opens at f90 (B14.1, B14.2: about a second; F9 said 120) | F9 changed |
| Ladder win | boss win: ending 240f (F14), then result screen | F14 |
| Reveal | section 8 | F10 |
Key poses (C09.2, generated): pivot turn partner at 0, 45, 90 degrees on frames 0, 2, 4; quick turn 0, 90, 180 degrees over 6f; lock squash height 100 % f0, 85 % f3, 104 % f8, 100 % f10.

## 5. The ladder (rule codes: B13.1 peaks and valleys, B13.2 boss, B13.4 fixed ladder, N07.3 each stage changes the rules)
Arlo is the player (no stage). 7 opponents; F10 says "8 opponents", but the output has 7 plus the player: 7 bouts, reveal for each. Breathers: stages 4 and 6 (F10), easier than the stage before them.
| Stage | Name | Colours | Fall f/row (start -> floor) | AI delay f / moves per s cap / target chain / misdrop / counters / opening | Tune id | Backdrop tint |
|---|---|---|---|---|---|---|
| 1 | Suketoudaro | 4 | 36 -> 30 | 40 / 3 / 2 / 20 % / no / flat four-row opening (R7 S10): first 8 pairs soft-dropped to fill 4 full rows evenly | area_1, 126 bpm | #4A6FA5 |
| 2 | Harpie | 4 | 32 -> 26 | 34 / 4 / 2 / 15 % / no / lines the left and right columns first (R7 S10): first 6 pairs to columns 1 and 6 | area_2, 130 bpm | #C9A227 |
| 3 | Rulua | 4 | 28 -> 22 | 26 / 5 / 3 / 10 % / yes (tray 6+) / stacks columns 1-2, keeps column 3 low | area_3, 134 bpm | #8A5A44 |
| 4 | Drako (breather) | 4 | 34 -> 28 | 44 / 3 / 3 / 18 % / no / tall vertical stacks in columns 1 and 2 | area_4, 128 bpm | #D2691E |
| 5 | Schezu | 5 | 24 -> 18 | 18 / 6 / 4 / 6 % / yes (tray 1+) / flat 2 rows, then tight stack | area_5, 139 bpm | #6B5B95 |
| 6 | Witsh (breather) | 4 | 30 -> 24 | 36 / 4 / 4 / 22 % / no / one tall trap column (column 6) | area_6, 132 bpm | #B87333 |
| 7 | Satam (boss) | 5 | 20 -> 14 | 12 / 7 / 5 / 2 % / yes (tray 1+) / flat 2 rows then left ladder; fires about every 12 s (F14) | area_7, 160 bpm | #3A3A3A |
(All AI values and speeds generated; only the two openings are sourced, R7.) Stage 1 teaches by play only: the hint line and the soft-drop opening (C02.3).
| Stage | Label | Learns (N02.2) | Stress / release | Beginner / expert (1-5) | Reward | Own mechanic (C24.3, generated) |
|---|---|---|---|---|---|---|
| 1 | Flat | build a flat base, pop fours | release | 2 / 1 | stage clear, FIRST POP | Fan Dance: 30f tray pulse before each fire |
| 2 | Wall | keep the middle clear | rising | 3 / 1 | stage clear | Gale Song: sent part rows fill columns 1 and 6 first |
| 3 | Stacker | offset a counter | stress | 4 / 2 | stage clear, TRIPLE | Blizzar: counter shown by a frost flash 8f on its tray |
| 4 | Tall | watch the danger frame | release | 3 / 2 | stage clear | Drako Roar: first fire of a bout sends +6 garbage |
| 5 | Tight | five colours, fast chains | stress | 5 / 3 | stage clear, FIVE CHAIN | Dark Shade: player's second NEXT pair is a silhouette 10 s after its fire |
| 6 | Trap | avoid the deep column | release | 4 / 3 | stage clear | Hexa Trap: sent part rows always include column 3 |
| 7 | Boss | fire timing under pressure | stress peak | 5 / 4 | LADDER COMPLETE, LADDER DONE | Dark Verdict: a 12 s fire timer bar by its tray |
- All seven need the same polish set (N05.1, N12.3): portrait, backdrop tint, voice pitch (section 9), reveal card, tray pulse; only the last column differs. A won bout hands the next stage only the score; wells, trays, carry and flags reset (B02.2). The boss follows a set 12 s timing with seeded freedom in placement (B25.1).
- Within a bout the fall interval drops 1f every 15 s until the floor (R6: speed rises within a stage, S9). Player and opponent share it.
- Start garbage: none (R6 gives 2 rows only for Tsu Easy/Very Hard).
- Continue (B15.2, B24.1; R7 S5, S9: the original continues and lowers speed): losing a bout opens the result screen (YOU LOSE, PLAY AGAIN highlighted). PLAY AGAIN continues at the stage that was lost, score reset to 0, new seed. Each continue on a stage slows that stage's fall 10 % (fall f x (1 + 0.1 x n), rounded, n at most 3), shown as a small "EASED" label by STAGE n; n clears when that stage is won. PLAY from the title always begins at stage 1. Beating Satam opens the result screen with LADDER COMPLETE, which records whether continues were used. MENU returns to the title.
- Bout tunes: one base tune bgm_area, each opponent gets its own variation (tempo and key shift in code); boss is +15 % over stage 5 (F14, I01.1); other stages stay under the output's 140 bpm note, accepted over its "140 to 160" because F14 asks the boss highest (I01.2 does not apply: tempo carries progress).

## 6. Opponent AI (C26.1 data, C26.2 human limits, C26.4 aggressive and beatable) - one implementation, parameters per row of section 5
1. After a pair spawns, wait the delay (decision delay f); input rate then capped at the moves-per-second value.
2. Candidate placements: 22 = 6 columns x 2 vertical orientations + 5 column pairs x 2 horizontal orientations. Reject any whose path needs a blocked move or turn.
3. For each, simulate drop, lock, pops and cascade on a copy. Score = groups made x w1 + kept chain potential (chain length reachable by the best 1-pair completion, 2 pairs ahead from NEXT) x w2 - height x w3 - column 3 danger (-1000 if column 3 row 11+ filled, rising from row 8) - waiting garbage x w4 + offset value when counters is yes and tray is above its threshold. Weights are the same for all; character differences are only section 5 parameters and the opening habit.
4. Opening habit: for its first N pairs (4 to 8), the placement set is restricted by the habit (flat rows; left/right columns; stacks); then the scored search takes over.
5. Fire rule: a chain placement is fired when its simulated chain length >= target chain length, or when forced: tray garbage would fill past row 10, or the well is above row 10 anywhere. Stage 7 also fires on a 12 s average timer if its chain >= 5.
6. Counter: if counters is yes and tray >= its threshold, fire the longest available chain now (offset).
7. Misdrop: per pair, with probability misdrop (seeded random), choose the best of a random 3 of the 22 candidates instead of the best, or turn one quarter wrongly. One misdrop at most per 4 pairs.
8. Deterministic from a seed: pairs, misdrops, part-row garbage columns, and the speed rise all use one seeded generator; same seed gives the same bout.
- Auto-player for the human's well: the same code with parameters delay 14, 6 moves a second, target chain 3 (stages 1-4) or 4 (stages 5-7), misdrop 0, counters yes (tray 1+). It acts on the board by logic and calls the same placement result, never key presses. Success = the whole ladder cleared in one run with a fixed seed (retune seed or target, not code, if a stage is lost).
- New-player test (B29.1): the same code with a weak human-pace profile: delay 30f, 3 moves a second, target chain 1-2, misdrop 10 %, counters no; it must clear stages 1-3.
- Moves and weakness (B10.1): build (slow, exposed to garbage), fire (spends the stack), counter (only at its tray threshold, small chain), quick turn and misdrop (human error).

## 7. Chain callout and names
On-screen text: counter box shows "N CHAIN" for steps 1 to 8+ (F2); steps 2-7 add the spell name under it for 40f (F3). Voice: one voice_line at a time, step 1 silent (I06.1, I06.2, F3), steps 8+ reuse the 7 call. Order is generated (R8 gives none); spell list from R8 S17.
| Step | Original spell | Ours (one character changed) |
|---|---|---|
| 1 | none | none |
| 2 | Fire | Fyre (output) |
| 3 | Ice Storm | Ice Storn |
| 4 | Diacute | Diacule |
| 5 | Brain Dumbed | Brain Dunbed |
| 6 | Jugem | Jugen |
| 7+ | Bayoen | Bayoan (output) |
Opponent abilities use the output's single name: Rulua Blizzar, Drako Drako Roar, Schezu Dark Shade, Harpie Gale Song, Witsh Hexa Trap, Suketoudaro Fan Dance, Satam Dark Verdict, Arlo Fyre and Bayoan. An opponent's chain shows its ability name instead of the step spell, steps 2+.

Not-allowed list (what the original has, and the replacement; the owner changes these by hand):
| Avoided original | Replacement | Where |
|---|---|---|
| Puyo, Puyo Puyo name for the pieces | "blob" | all text |
| Ojama / nuisance / garbage icons from the series art | grey jelly blob and plain icons | blob_garbage sheet, tray |
| Arle, Rulue, Schezo, Satan, Harpy, Draco, Suketoudara, Witch | Arlo, Rulua, Schezu, Satam, Harpie, Drako, Suketoudaro, Witsh | character names |
| Fire, Ice Storm, Diacute, Brain Dumbed, Jugem, Bayoen | table above | callout |
| Round eyed faced blobs | squarish gems with star mark | blob model |
| Carbuncle, Skeleton T and other roster members, original portraits, tunes, logos | not used; all art and tunes original | everywhere |
| Title of the series logo and menu look | text title "puyo puyo" in M menu | menu |
Game title stays exactly "puyo puyo".

## 8. Screens (96 x 27 grid; hud code art in M; drawn into open backdrop, boxes are not painted)
The three output screens stay as drawn (title-menu, hud, game_over). At 640 x 480 the 16:9 images are fitted to the content region and each box rectangle is read from the final image (boxes.json), not from the art (tetris C2 note). Cell size = well interior width / 6 (about 20 px; F's 32 px values scale by cell/32). Smallest font height 12 px (J02.2, J02.4); all HUD text 12 px or larger; headings 16-24 px.
| Element | Position (col x row, 96 x 27 grid) | Content |
|---|---|---|
| Player tray row | cols 13-24, row 4 (above left well, between HIGH SCORE and well) | 6 icon slots, 2 cols each |
| Opponent tray row | cols 71-82, row 4 | same |
| Chain counter box | cols 28-37, rows 12-14 (right of player's well, under NEXT) | "N CHAIN", spell name below, ALL CLEAR star flag |
| Opponent portrait | cols 43-52, rows 6-10 | 128 px portrait drawn at about 64 px |
| Opponent name | row 12, centred on col 48 | name, 16 px |
| STAGE n | row 14, centred on col 48 | "STAGE n of 7" with a 7-pip strip (C03.1), 16 px, small "EASED" label beside it after a continue; score nowhere here |
| Danger mark | player well column 3 = interior cols 17-18, top visible row 6; opponent well cols 75-76 | red X 8 px, blink 20f (F7) |
| Well interior | left cols 13-24, rows 6-17; right cols 71-82, rows 6-17 | live board; hidden row not drawn except the partner blob shown at 50 % in the top border row 5 |
| NEXT boxes | left cols 29-36, right cols 59-66, rows 6-10 | next pair 100 %, second 70 %, shift 6f (F12; in the NEXT box, not "top margin") |
| Pause panel | cols 34-62, rows 10-16, same frame style as the HUD | PAUSED, the controls hint line and a single RESUME button; key 1 resumes |
| Between-bout reveal | full screen (F10, J04.1) | below |
Reveal (the only loading-style transition, hides asset switching; J04.1, J04.2: timing fixed, not tied to load time): departure 20f (wells slide out, old portrait leaves left), hold 110f (portrait slides in 20f from the right, name, taunt line, speed and colour icons), arrival 20f (wells slide in) = 150f; skippable with any key after 40f (J10.1); key 1 pauses it too (J10.2); the opening habit shows as a one-word label (Flat, Wall, ...) beside the speed and colour icons (B03.2). None before stage 1 on a PLAY from the title: the opponent name and taunt show over the READY frames instead (C02.2, C13.1); a continue at a later stage and every later stage get the reveal. Boss: departure 30f, hold 150f, arrival 30f = 210f, no skip before 60f. Backdrop tint switches here.
Result screen texts: banner "YOU LOSE" (loss) or "LADDER COMPLETE" (boss beaten); "YOU WIN" appears as the in-well banner after each non-boss bout, not on the result screen. FINAL SCORE and HIGH SCORE filled; new_high_score jingle if beaten; LADDER COMPLETE adds "CONTINUES USED: n" or "NO CONTINUES"; PLAY AGAIN highlighted on loss (B14.1); confirm from title reaches play with PLAY pressed once (J14.2).
Menus (C12.2, J09.1, J07.2, C12.1, B08.1): every button (PLAY, RESUME, PLAY AGAIN, MENU) confirms with E or a mouse click, W/S or A/D move focus; focus move plays menu_move, confirm menu_select in every state (title, pause, result; READY and reveal have no buttons). UI palette, apart from backdrop tints (generated): panel #1B1B2F, text #F2E9D8, focus #FFC93C. Title shows BEST STAGE and achievements earned n of 6.

## 9. Sound binding (style chiptune_16bit; dummy audio in automated runs)
| Cue id | Event | Rule |
|---|---|---|
| bgm_menu | title menu | loops |
| bgm_area | each bout, variation by section 5 tune id | loops in whole bars so a bout of 1 to 3 minutes builds with the danger tempo rise (I07.1); silent while paused; stops at bout end |
| jingle_victory | non-boss bout won | at banner start |
| jingle_game_over | loss, result screen opens | |
| new_high_score | result screen, final score above best | |
| menu_move | menu focus change | |
| menu_select | button confirm | |
| pause | pause pressed (and resume) | |
| ready_go | bout start | |
| piece_move | each column slide (pitch fixed; blocked move plays it at -6 dB, C12.1) | |
| piece_rotate | Q or E (E higher by a fifth; Q the reverse falls) | |
| soft_drop | each row while S held | |
| piece_lock | each blob landing, pitch +/-1 semitone random (I02.3) | |
| line_clear | each popped group; group of 6+ adds second layer | |
| combo_tick | each chain step: +2 semitones a step, step 1 = 0, to step 8 = +14, then stays | F2 |
| perfect_clear | all clear | |
| garbage_land | garbage lands, one thud per row, each -1 semitone | F5 |
| garbage_send | sent surplus, with the arc of F4 | |
| garbage_offset | chain cancels tray garbage | no landing sound if fully offset |
| voice_line | chain step 2 up and bout win or loss (winner's pitch, I06.3): one voice file, pitch by speaker: Arlo 0, Suketoudaro -2, Harpie +4, Rulua -1, Drako -5, Schezu +2, Witsh +6, Satam -7 semitones (generated); +1 semitone per step from 2 to 7; voice ducks chime 6 dB | I06.2 |
| danger_warning | danger on, loops lightly | music tempo +10 % while on |
| top_out | bout lost at spawn block | then jingle_game_over |
Mix (I02.1, I03.1, I03.2, I09.3): loudness order line_clear and combo_tick loudest, voice, garbage sounds, piece_lock, piece_rotate, piece_move quietest. Small-speaker check: every sfx has energy above 300 Hz; music sits 6 dB under sfx. Strong sounds end within the hit stop plus 12f.
Silence rules: paused = no music; bout end = music stops (a fault found in tetris C2). Voice per chain size from per-character voice sets is not built; one shared file is pitched.

## 10. Assets
| Asset | Spec |
|---|---|
| Blob model | 1 shared model (M blob, about 200 triangles, bridges to same-colour neighbours) |
| 6 sheets | blob_red, blob_green, blob_blue, blob_yellow, blob_purple, blob_garbage, 64x64 (M); stages 1-4 and 6 use red, green, blue, yellow; stages 5 and 7 add purple |
| Colour marks (C25.1) | Drawn at run time on the blob face, one per colour: red dot, green bar, blue ring, yellow triangle, purple diamond; garbage keeps its cross dent; no new sheets |
| Connection drawing rule | neighbour same colour: draw bridge toward it (run-time tint and shape, no new sheets, M sheet_rule); pop flash is tint; garbage never bridges |
| Portraits | 7 opponent squares 128x128 + Arlo = 8, from M portrait_icon prompts, 2D only |
| Screens | menu, hud, game_over images from M code art and prompts (3) |
| Music and sfx | 22 cues from M sound |
Wanted, not built (Fable decision: token cost; HUD shows portraits only):
| Item | Who needs it |
|---|---|
| 8 character body models (about 400 triangles each) and 8 body sheets (128x128) | the reveal and HUD side, if bodies are wanted later |
| 8 per-character voice sets (calls 1-7, win, loss, taunt) | chain callout, F3, F9 |
| Per-opponent backdrop art | stage reveal, F10 |

## 11. Achievements (6, bottom-right compact icon toasts, C17.4, N06.3)
| Name | Condition (game stats) |
|---|---|
| FIRST POP | first group popped in a run |
| TRIPLE | chain step 3 reached in one chain |
| FIVE CHAIN | chain step 5 reached |
| WIPED CLEAN | all clear achieved |
| FULL BLOCK | an offset that clears a tray of 12 or more garbage and leaves it at 0 |
| LADDER DONE | boss beaten (continues allowed) |
Locked achievements show "???" until earned (C17.4). Rewards (C17.1): score each pop step; garbage each chain step with a surplus; star flag on all clear until used; stage clear each won bout; achievement toast when its stat is met. Growth (B08.1): best stage and achievements earned show on the title.

## 12. Fun mechanics (F1-F14 from F; fixed values as in section 4)
| id | Response | Check |
|---|---|---|
| F1 | White flash 6f, scale to 110 %, hit stop 4f, 6 shards a blob over 14f | log `pop group=<n> chain=1 frame=<f>`; flash within 20f of landing |
| F2 | Chime +2 semitones a step (cap +14), N CHAIN box punch 8f held 40f fade 12f, gap 24f | log `chain step=<n> pitch=<semitones>` |
| F3 | Voice at step 2-7 only, clip max 36f, one at a time, spell text 40f | log `voice step=<n> clip=<id> actor=<id>` |
| F4 | Grey blobs arc to opponent tray over 30f, stagger 2f, arc height 24 px, 6 degree wobble (D18.1); amounts from section 3 rate 70 (NOT F4's 1/6/12/24/36/48 table); tray icons of section 3 | log `garbage sent=<n> chain=<c>` |
| F5 | Max 30 per turn, tray pulse 12f, thud per row, shake 2/4 px 8f | log `garbage land rows=<r> remaining=<n>` |
| F6 | Offset: tray flashes gold 8f, "-N" 30f, puffs, no landing; surplus launches after 10f | log `offset cancelled=<n> surplus=<m>` |
| F7 | Danger: red frame pulse, X blink 20f, music +10 % | log `danger on` / `danger off` |
| F8 | ALL CLEAR banner 90f, 12 sparkles, +30 garbage flag, freeze 8f | log `allclear bonus=<n>` |
| F9 | Win: YOU WIN, loser grey-out 40f, reveal at f120. Loss: red flash 10f, grey cascade 20f, YOU LOSE, goes straight to the result screen with PLAY AGAIN highlighted, which continues at that stage (no Retry menu, B14.1) | log `bout end result=<win/lose> opponent=<id> frames=<n>` |
| F10 | Reveal 150f (boss 210f), portrait slide 20f, speed and colour icons, skip after 40f; stages 4 and 6 slower than their predecessors | log `reveal opponent=<id> speed=<v> colours=<c>` |
| F11 | Landing squash 85 % h / 112 % w over 3f, back over 5f, no input delay | next pair controllable on its first frame |
| F12 | Next two pairs at 100 % and 70 %, 6f shift; quick turn flips 180 degrees in 6f | capture of 6f shift |
| F13 | Fall 8 px per f squared, starts 2f after pop ends, 4f white outline on joiners | log `fall settled=<n> next_group=<k>` |
| F14 | Boss fires 5+ chains about every 12 s, fastest fall, tray icons 120 %, music +15 %, ending 240f | log `boss chain=<n> at=<t>` |

## 13. Mechanic checklist (check line `puyo: <proven>`; library rows are extended, still re-proved)
| Mechanic id | Section | Check line | Why fun (B02.3) |
|---|---|---|---|
| falling-blocks | 1 | `puyo: pair falls and locks at its stage speed` | steady beat of decisions |
| well-grid | 1 | `puyo: 6x12 well plus a hidden row that never pops` | small board, readable at a glance |
| single-screen | 8 | `puyo: both wells on one fixed screen` | rival's stack always in view |
| no-avatar | 1 | `puyo: no body, only the pair is steered` | pure puzzle focus |
| piece-shapes | 1 | `puyo: pairs use 4 colours then 5` | more colours, harder matching |
| piece-spawn-top | 1 | `puyo: spawn at column 3 pivot row 12, partner row 13` | fair, same start every time |
| piece-slide-repeat | 1 | `puyo: A/D slide, hold repeats after 12f then every 3f` | quick, precise steering |
| piece-rotate | 1 | `puyo: Q and E turn around the pivot` | easy to aim, hard to master |
| soft-drop | 1 | `puyo: S adds 1 point a row, no hard drop` | speed up at a risk |
| gravity-by-level | 5 | `puyo: fall frames per stage fall 36 to 20 and rise within a bout` | pressure rises with progress |
| next-piece-preview | 8 | `puyo: next two pairs shown, shift 6f` | plan ahead |
| lock-delay | 1 | `puyo: 12f lock delay, 3 resets` | time for a last fix |
| rotate-wall-kick | 1 | `puyo: wall and floor kick on blocked turn` | turns never feel stuck |
| new:quick-turn | 1 | `puyo: double tap within 12f flips a boxed pair` | a skill move that saves a pair |
| new:split-pair-drop | 1 | `puyo: loose blob falls on its own` | clever stacking pays off |
| new:connected-group-pop | 2 | `puyo: 4 touching pop, 3 do not, row 13 never pops` | clear match rule, satisfying pop |
| new:chain-cascade | 2 | `puyo: gravity then next group pops with 24f step gap` | one setup, one big payoff |
| new:chain-power-score | 2 | `puyo: 3-chain example scores 1260` | long chains are worth far more |
| score | 2 | `puyo: score adds pop and soft-drop points` | a number to beat |
| score-counter | 8 | `puyo: counter counts up and shows under the well` | feedback on every pop |
| high-score-stats | 8 | `puyo: best score kept across runs` | a reason to play again |
| new:garbage-sending | 3 | `puyo: chain sends floor(points/70) with carry` | big chains hurt the rival |
| new:garbage-offset | 3 | `puyo: own chain cancels tray before sending` | defence and attack in one move |
| new:incoming-garbage-tray | 3, 8 | `puyo: tray icons 1/6/30/180/360/720, max 6, largest first` | threat shown before it lands |
| new:versus-opponent-well | 8 | `puyo: second well AI-driven, no key input` | a rival to beat |
| new:puzzle-opponent-ai | 6 | `puyo: AI searches 22 placements and fires at its target chain` | a rival that plays back |
| new:opponent-ladder | 5 | `puyo: 7 stages in order, boss last, loss ends run` | rising goals, a boss at the end |
| top-out-game-over | 1 | `puyo: column 3 row 12 filled after settle loses` | clear stakes |
| danger-warning | 4 | `puyo: danger at row 10 or column 3 row 11` | tension before a loss |
| perfect-clear-bonus | 2 | `puyo: all clear adds 30 garbage to next chain` | rare, big reward |
| new:chain-callout | 7 | `puyo: spell text and voice for steps 2-7` | celebrates a good chain |
| title-menu | 8 | `puyo: title shows puyo puyo and PLAY` | one press to play |
| game-over | 8 | `puyo: result screen shows final, best, PLAY AGAIN, MENU` | quick retry |
| pause-menu | 1, 8 | `puyo: key 1 pauses, RESUME only, music silent` | a safe break |
| music-ambience | 9 | `puyo: menu tune, one tune per opponent, stops at bout end` | each rival feels different |
| won bout (added) | 4, 5 | `puyo: bout won advances to next stage after reveal` | steady progress |
| lost bout (added) | 4, 5 | `puyo: bout lost opens result, PLAY AGAIN continues at that stage with score 0, EASED slows its fall 10 % per continue to 3, clears on a win` | a loss costs a little, not everything |
| new-player test (added) | 6 | `puyo: weak auto-player (delay 30f, 3 moves a second, chain 1-2, misdrop 10 %) clears stages 1-3` | first minutes are winnable |
| hint (added) | 1 | `puyo: control hint shows in READY/GO of stage 1 and in the pause panel` | no manual needed |
| ladder completed by auto-player (added) | 5, 6 | `puyo: auto-player clears all 7 stages and opens LADDER COMPLETE` | the goal is reachable |
| achievements (added) | 11 | `puyo: six achievements fire on their stats` | side goals |

## Choices
- Ladder order: Suketoudaro, Harpie, Rulua, Drako, Schezu, Witsh, Satam (the sourced openings put the two opening-habit characters first; breathers at 4 and 6 per F10, 7 bouts not 8).
- Tsu rules for tables (CP from S8), 4 colours stages 1-4 and 6, 5 colours stages 5 and 7.
- Soft-drop points also feed the next chain's garbage (S13).
- Lock delay 12f with 3 resets despite Tsu having none (the output lists it); quick turn window 12f.
- Chain counter shown from step 1 (F2) though step 1 is silent (F3).
- Bout tempos 126-139 bpm with boss 160, below the output's 140 note, to keep the boss +15 % (F14).
- Loss goes to the result screen at f90 (B14.1, B14.2) instead of F9's f120.
- Voices: one shared voice_line pitched per speaker, spell names in text; per-character voice sets not built.
- YOU WIN is an in-well banner; the result screen shows YOU LOSE or LADDER COMPLETE.
- Margin time start 96 s taken from S3 (unit unclear, R5).
- Loss continues at the lost stage with score 0 and an EASED fall (R7 continue), not at stage 1.
- Open for evidence: [92] values, Tsu frame data page, real chain callout order (R8, R9 unknown).

## Guide book rules not applied
| Rules | Reason |
|---|---|
| J03.1, J03.9, J13.1, C15.1, C15.2 (options panel, volume sliders, shake-off setting) | Approved screens are only title with PLAY, HUD, pause panel with RESUME, result screen; exact menus win. Shake stays at most 4 px, well only, 8f |
| J14.1 (icons on menu buttons) | Approved screen art is text buttons |
| Enter and Space as confirm keys (C12.2 fix) | Owner's fixed left-hand key set; E or a mouse click confirms |
