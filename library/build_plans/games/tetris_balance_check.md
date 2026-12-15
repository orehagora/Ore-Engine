# Balance Check: tetris difficulty and scoring (run tetris-71207, assignment K1)

Checklist: `.claude/skills/balance-check/SKILL.md`, run by hand. Its startup line (`yaml-helper.sh resolve_config --keys automation`) was run without the skill wrapper and printed only its usage text; no automation config was resolved, so the run was treated as autonomous (Phase 6's question to the user is skipped; this file is the saved report).

Every number below comes from `scratch tetris_balance.py` (computed, not estimated). The script copies the values of the brief and asserts the brief's own tables before computing.

## Data Sources Analyzed
- `library/build_plans/games/tetris.md`: section 1, section 2 (DC01-DC11), section 3 (spawn, piece table), section 4.1 (`grid_board` record), 4.2 (EA02, EA04-EA07, EA10, EA11, EA14, EA18), SC05, SC06, SC08 (ending tiers), section 10 (achievements, route), section 11 (11.1-11.3 and its machine-readable copy).
- `library/refs/tetris/run_71207/RULES_SOURCE_STUDY.md` rows #13-#47 (the targets: the original's own values).
- Inputs the skill names that are ABSENT here: `assets/data/`, `design/balance/`, `design/registry/entities.yaml`, `design/gdd/`. The targets are taken from the source study instead (the plan's stated authority for "correct").

## Input check
| Input | State |
|---|---|
| Gravity table, DAS, soft drop, entry delay, clear timing, points, cap, level rule | FOUND (brief 4.1, 11; source #13-#41) |
| Danger thresholds | FOUND in the brief; no source target (U04) |
| Ending tiers | FOUND in the brief; source target only from code comments (U11) |
| Achievements | FOUND (brief 10.1); the original has none, so there is no target to match |
| Garbage rows, combos, back-to-back, spins | NOT PRESENT: neither the original nor the plan has them (W06 "no garbage rows"; B-card "spins excluded"; scoring #37 "no other point sources") |

## Health Summary: CONCERNS
No item is FAIL. The four-row clear dominates every other scoring choice and play at level 29 is not survivable with held DAS alone; both are the original's own behaviour and the plan names the first as its core risk and reward (section 1), so they are flagged, not fixed, and are not ranked as "degenerate". The remaining concerns are accuracy gaps and wording.

## Verdict table
| # | Item | Verdict |
|---|---|---|
| 1 | Gravity by level (frames and s a row, 11.1) | PASS |
| 2 | Start-level rule and lines to each level (EA02, 11.3) | PASS |
| 3 | DC07 acceptance wording "LEVEL 11 at 116" | CONCERN |
| 4 | Scoring 40/100/300/1200 x (L+1), L = level after the clear (11.2) | PASS |
| 5 | Dominant strategy: four-row clears | CONCERN (original's behaviour, intended) |
| 6 | Dominant strategy: start level 19 (+10) for score | CONCERN (original's behaviour) |
| 7 | Soft-drop points (EA07, 11.2) | CONCERN |
| 8 | Entry delay by lock height (EA04) | PASS |
| 9 | Line-clear timing (EA05) | PASS |
| 10 | DAS 16/6 reach at each gravity (walls reachable?) | CONCERN (original's behaviour) |
| 11 | Play past level 29 / can a run never end | CONCERN |
| 12 | Score cap 999,999 | PASS |
| 13 | Level and lines overflow | PASS |
| 14 | Danger thresholds 16 on / 14 off: logic | PASS |
| 15 | Danger thresholds: accuracy to the original | NOT ASSESSED (no source value, U04) |
| 16 | Ending score tiers 30k/50k/70k/100k/120k | PASS (exact compare lines rest on U11) |
| 17 | Achievements AC01-AC07 reachable, none impossible | PASS |
| 18 | AC05 "Beat the Top" name vs fixed 10,000 condition | CONCERN |
| 19 | Steady-play time per level and the 100% route times (10.3) | PASS |
| 20 | Garbage | NOT ASSESSED (not present in the game) |
| 21 | Combo / back-to-back | NOT ASSESSED (not present in the game) |
| 22 | Outliers against GDD/registry targets (skill Phase 3) | NOT ASSESSED (no registry or GDD; targets taken from the source study instead) |

## Outliers Detected
| Item/Value | Expected (source) | Actual (plan) | Issue |
|---|---|---|---|
| Soft-drop credit minimum | points added only when the count is at least 2 (source #35, R07) | 1 point a row from the first row | not reproduced, not listed as [G] |
| Soft-drop credit at level 29+ | only every other row credits, max about 8 a piece (source #15, #36) | "at most 19 a piece" at any level (11.2) | the level-29 cap is not mentioned |
| Kill screen | crash at about 1550 lines / level 155 (source #44) | no crash, level grows without end (EA10 [G]) | deliberate [G]; changes "can a run end" (item 11) |
| Lines / piece counters past 999 | non-digit tiles from 1000 (source #45) | clamp at 999 (EA10 [G]) | deliberate [G] |

All other values (gravity 30 entries, DAS 16/6, soft 3 then 2, entry 10-18, clear 5 steps 4 apart, points, cap, first level-up 20 values) match the source study exactly; the script asserts the brief's 11.3 table and DC07 levels against the formula.

## Computed results

### 1. Gravity (PASS)
Recomputed every row of 11.1 from frames/60: all s/row and 20-row fall times match the table (0.800 s at L0 to 0.017 s at L29; 16.0 s to 0.33 s for 20 rows). Plateaus 10-12, 13-15, 16-18, 19-28 and cliffs 9>10, 18>19, 28>29 confirmed. Soft drop (2 frames/row) equals gravity from 19 and is slower at 29.

### 2. Start levels and lines to levels (PASS)
`F = min(10s+10, max(100, 10s-50))` gives 10,20,...,100,100,100,100,100,100,100,110,120,130,140 for s = 0-19, equal to the machine-readable copy and source #41. Lines to 10/19/29 equal every row of 11.3 (start 0-9: 100/190/290; start 15-19: 230 to 29). Start 9 reads level 10 at 100, 11 at 110-119, 19 at 190.

### 3. DC07 wording (CONCERN)
"From start level 9 LEVEL reads 10 at 100 lines, 11 at 116" is true (116 lies in 110-119) but the threshold is 110; a check written as "11 at 116" passes even if the level-up came late. Suggest the check also asserts level 10 at 109 lines and 11 at 110.

### 4-5. Scoring and the four-row dominance (PASS / CONCERN)
Points per line: single 40, double 50, triple 100, four 300 (x (L+1)); a four is 7.5 times a single per line, 30 times per clear.
Score on reaching level 29 (line points only, uncapped / capped):

| Start | singles | doubles | triples | fours |
|---|---|---|---|---|
| 0 | 175,160 | 220,400 | 443,700 | 1,348,800 / 999,999 |
| 9 | 192,800 | 242,000 | 486,900 | 1,476,000 / 999,999 |
| 18 | 197,240 | 247,100 | 497,100 | 1,503,600 / 999,999 |
| 19 | 202,400 | 253,500 | 510,000 | 1,542,000 / 999,999 |

Four-row clears strictly dominate every other clear size for score at every level. This is the original's scoring (source #33) and the plan's stated risk/reward (section 1: the open column and tall stack bring the top-out closer as speed rises). Flagged, not changed.

### 6. Start-level choice (CONCERN, original's behaviour)
Start 19 reaches the cap after 168 lines of fours (level 22); start 0 after 252 lines (level 25). With singles, start 19 earns 202,400 by level 29 against 175,160 from start 0, in 230 lines instead of 290. Starting high is score-dominant for a player who survives the speed; the delayed first level-up for starts 10-19 (F = 100-140) is the original's way of making that a trade. Original behaviour; no change.

### 7. Soft-drop points (CONCERN)
At level 0 a player who soft-drops every piece from spawn to floor earns up to 45 points a line (2.5 pieces x 18 rows) against 40 for a single: soft drop out-earns singles at level 0 only; by level 19 a single is 800 and soft drop is noise. Not an exploit (credited once at lock, only the last press). Concern is accuracy only: the source's "at least 2" credit rule and the level-29 every-other-row cap are absent and not marked [G] (see Outliers).

### 8-9. Entry delay and clear timing (PASS)
`entry_by_row` has 20 entries matching EA04's bands (rows 19-20 = 18 is [G], source #20). Clear: first erase step at the first t >= lock+2 with t mod 4 = 0 gives t in lock+2..lock+5, spawn at t+22, so lock-to-spawn is 24-27 frames, as 11.3 states, inside the source's "17-20 extra frames" over a 10-frame entry.

### 10. DAS reach (CONCERN, original's behaviour)
Model: frame 0 = first controllable frame; per frame shift, turn, then gravity; gravity tick k on frame k*g-1; a piece falling D rows locks on tick D+1, so it can shift on (D+1)*g frames. Fresh press moves on 0,16,22,...; a charge carried through the entry delay moves on 0,6,12,... Spawn origin column 5; columns needed to reach the left/right wall: Ih 3/3, T 4/3, O 4/4, vertical I (an edge well) 5/4.

| Level | Stack | Frames to lock (r_low 1) | Fresh DAS moves | Charged DAS moves | Tap 10 Hz | Tap 15 Hz | Tap 30 Hz |
|---|---|---|---|---|---|---|---|
| 18 | empty | 57 | 8 | 10 | 10 | 15 | 29 |
| 18 | height 10 | 27 | 3 | 5 | 5 | 7 | 14 |
| 19 | empty | 38 | 5 | 7 | 7 | 10 | 19 |
| 19 | height 10 | 18 | 2 | 3 | 3 | 5 | 9 |
| 29 | empty | 19 | 2 | 4 | 4 | 5 | 10 |
| 29 | height 10 | 9 | 1 | 2 | 2 | 3 | 5 |

- Level 19, empty well: every shape reaches both walls, even from a fresh press (vertical I needs 5, gets exactly 5).
- Level 19, stack 10: fresh DAS reaches 2 columns; charged DAS 3 (T, O and a vertical I cannot reach either wall). Edge placement needs a pre-charged DAS or tapping.
- Level 29, empty well: fresh DAS 2 columns, charged 4 (vertical I cannot reach column 0).
- Level 29, stack 10: 1-2 columns with DAS; only 15 Hz+ tapping reaches 3, 30 Hz reaches 5.
This is the original's "level 29" wall for DAS players. The plan keeps tapping (B06.1), which is also the original's.

### 11. Play past 29 / a run that never ends (CONCERN)
With held DAS alone, play at level 29 cannot place pieces at the walls once the stack is mid-height, so the run ends: the DAS-limited auto-player (EA18) will always top out, which matches EA18's "human tops out before level 29". With tapping at 30 Hz (press every other frame, possible for a scripted input or turbo pad) a piece reaches 10 columns on an empty well and 5 on a stack of 10, so long survival is possible; because the plan drops the original's crash at level 155 (EA10 [G]) and caps the score, such a run has no end state other than top-out and its score stops changing at 999,999. Not infinite in any loop sense (each piece still falls in at most 20 frames at L29), but unbounded in length. Suggest the plan says whether a top-out-only ending is intended for that case; no change proposed (accuracy wins; the original's crash is a defect, not a rule).

### 12-13. Cap and overflow (PASS)
The cap is reachable before level 29 with fours from every start (252 lines from 0, 168 from 19); source #38 confirms the original caps at 999,999. Level and lines are only limited by display clamps (2 and 3 digits, EA10 [G]); gravity index clamps at 29; no wrap at any reachable count (the original's 1-byte level is not reproduced).

### 14-15. Danger thresholds (PASS / NOT ASSESSED)
On at height >= 16, off at <= 14: the 2-row hysteresis stops the music flipping on each single clear near the line; it leaves 3-4 rows above the trigger before spawn rows 19-20 fill. Accuracy cannot be judged: the source gives no height (U04).

### 16. Ending tiers (PASS)
30,000 / 50,000 / 70,000 / 100,000 / 120,000, contiguous with no gaps (SC08). Lines needed from start 0: 30,000 = 117 lines of singles (level 11) or 40 lines of fours (level 4); all five tiers are well under the cap. Compare points rest on code comments (U11).

### 17-18. Achievements (PASS / CONCERN)
| ID | Condition | Lines needed from start 0 | Verdict |
|---|---|---|---|
| AC01 | lines >= 1 | 1 | PASS (intended introduction; trivially earned by design) |
| AC02 | tetrises >= 1 | 4 | PASS |
| AC03 | level_ups >= 5 | 50 (start 19: 180) | PASS |
| AC04 | lines >= 100 | 100 | PASS |
| AC05 | score >= 10,000 | 65 singles (level 6) or 20 in fours (level 2) | CONCERN: named "Beat the Top" but fixed at 10,000; once a saved rank-1 score is higher, the name is wrong. Rename or document |
| AC06 | tetrises >= 4 | 16 | PASS |
| AC07 | score >= 30,000 | 117 singles or 40 in fours | PASS (equals the ES1 threshold; the 29,990 near-miss test is meaningful) |

None is impossible: all are reachable from start 0 with held DAS at gravity 48-5. None needs a start level. All read existing or EA10 vars, so the auto-player can earn each in a sim.

### 19. Steady-play time (PASS)
Model: think and move 40 frames under gravity, then soft drop (3, then 2 a row) where faster than gravity; average stack 6 (singles) or 9 (fours); entry delay by lock row; 25.5 frames per clear. This is a fast, steady player (the bot's `bot_think` 20-40).

| Start | Clears | Minutes to level 29 | Level 10 at | Level 19 at |
|---|---|---|---|---|
| 0 | singles | 13.8 | 5.7 min | 9.7 min |
| 0 | fours | 12.5 | 5.0 | 8.7 |
| 9 | singles | 13.2 | 5.1 | 9.1 |
| 19 | singles | 9.4 | - | - |

Level 5 (AC03) at about 2.9 minutes in this model; section 10.3's "about 5 minutes" fits a slower human. The 15-minute first-clear budget covers AC07 (117 lines of singles at about 6.5 minutes in the model). No dead zone: each level is 0.4-0.6 minutes.

## Degenerate Strategies Found
- Four-row clears dominate every other clear size (7.5x points a line). Original's behaviour and the plan's core risk/reward. Keep.
- High start level (19 via +10) dominates for score if the player survives. Original's. Keep.
- Soft drop out-earns singles at level 0 only (45 vs 40 a line, at most). Original's, negligible from level 1 up.

## Recommendations
| Priority | Issue | Suggested fix | Impact |
|---|---|---|---|
| 1 | Soft-drop credit: source's count >= 2 rule and level-29 every-other-row credit absent, not marked [G] | Either add them to EA07 or list them in section 19 as [G] omissions | accuracy, small score effect |
| 2 | Endless run at 30 Hz tapping with no crash | State in EA10 that top-out is the only end and that 30 Hz input is allowed or limited | design clarity |
| 3 | AC05 name vs condition | Rename (e.g. "Ten Thousand") or say the default TOP is meant | player clarity |
| 4 | DC07 "11 at 116" | Add "10 at 109, 11 at 110" to the check | test strength |

## Values That Need Attention
- `danger.on_height` 16 / `off_height` 14: no stated range in any source (U04), not judged for accuracy.
- `entry_by_row` rows 19-20 = 18: [G], not stated by the source.
- `ending_min_score`: compare points from code comments only (U11).
