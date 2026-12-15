# Tetris sound cues (run tetris-71207, SND1)

Generated and measured by `tools/tetris_sounds.py` (numpy synthesis, fixed seeds, no audio read, nothing played). Files: `assets/sounds/tetris/`. All files: PCM WAV, mono, 16-bit, 44100 Hz (the format of the engine's other sounds). Looping tracks carry a `smpl` loop chunk over the whole file.

**Listening: pending (owner or a worker with real audio) for every cue.** Nothing here was heard; intelligibility over music, mix on three setups, loop seams by ear and ducking depth are all pending. Checks below are numeric only.

## Music

| ID | File | Trigger | Playback | BPM | Frames | Duration s | Plan s | Peak | RMS dB | Clip | SHA-256 | Status |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| mus_tetris_1 | assets/sounds/tetris/mus_tetris_1.wav | play when TRACK 1 is selected | loop (seamless, seam jump 0.0x mean step) | 132 | 3528000 | 80.000 | 80.0 | 0.452 | -18.2 | 0 | 486ebb06e625820854649c469e8e8ac87ddf217e308053c42af70e0941094cd1 | numeric checks PASS; listening: pending |
| mus_tetris_1_fast | assets/sounds/tetris/mus_tetris_1_fast.wav | danger 0 to 1 on TRACK 1 (EA11); back to mus_tetris_1 when danger clears | loop (seamless, seam jump 0.0x mean step) | 182 | 2558769 | 58.022 | 58.0 | 0.417 | -18.2 | 0 | d883af228ac0542269d6d79e7ce6afb23853eb2f8fd790dbb31f2563b6d4889a | numeric checks PASS; listening: pending |
| mus_tetris_2 | assets/sounds/tetris/mus_tetris_2.wav | play when TRACK 2 is selected | loop (seamless, seam jump 0.0x mean step) | 140 | 2872800 | 65.143 | 65.0 | 0.486 | -18.2 | 0 | cb3d677557a1e2b2d92af7f5347ebf08adaf7e6e26b4384cf4663a62dd31e858 | numeric checks PASS; listening: pending |
| mus_tetris_2_fast | assets/sounds/tetris/mus_tetris_2_fast.wav | danger 0 to 1 on TRACK 2 | loop (seamless, seam jump 0.0x mean step) | 190 | 2116800 | 48.000 | 48.0 | 0.464 | -18.2 | 0 | 79ab2dee1417427e17165541cefec1a8e886ac54547d8e6919c60dc059c2c9b8 | numeric checks PASS; listening: pending |
| mus_tetris_3 | assets/sounds/tetris/mus_tetris_3.wav | play when TRACK 3 is selected | loop (seamless, seam jump 0.1x mean step) | 112 | 2457000 | 55.714 | 56.0 | 0.463 | -18.2 | 0 | d82d2523b3d8fb39308102b9dad83a42d569006825d96e8ea1a64e9b5d1a20bc | numeric checks PASS; listening: pending |
| mus_tetris_3_fast | assets/sounds/tetris/mus_tetris_3_fast.wav | danger 0 to 1 on TRACK 3 | loop (seamless, seam jump 0.1x mean step) | 152 | 1810421 | 41.053 | 41.0 | 0.439 | -18.2 | 0 | 283995d071ee2a31d4fd9af981d4c84d4c50f9b770e2bd0e67270d032a69cd1f | numeric checks PASS; listening: pending |
| mus_tetris_hi | assets/sounds/tetris/mus_tetris_hi.wav | SC11 name entry | loop (seamless, seam jump 0.3x mean step) | 120 | 1764000 | 40.000 | 40.0 | 0.430 | -18.2 | 0 | 0ee6dae7bae262342611ae774457fb588756cb9d13df8fb5b6cbde4ade6bc2f4 | numeric checks PASS; listening: pending |
| mus_tetris_end | assets/sounds/tetris/mus_tetris_end.wav | SC08 ending | one shot; stop at end | 126 | 485100 | 11.000 | 11.0 | 0.449 | -18.2 | 0 | c87839e6eb90b31a9da75ce4786994f7ba13ab947000808d3ce62540bf8155b4 | numeric checks PASS; listening: pending |

Fast variants re-render the same piece at the faster tempo (the engine restarts the track from the start in the fast file when `danger` goes 0 to 1 and restarts normal when it clears; each file carries its own loop point).

| Track | BPM normal to fast | tempo ratio | length ratio normal/fast | detected onsets per second ratio fast/normal |
|---|---|---|---|---|
| 1 | 132 to 182 | 1.379 | 1.379 | 1.243 |
| 2 | 140 to 190 | 1.357 | 1.357 | 1.303 |
| 3 | 112 to 152 | 1.357 | 1.357 | 1.154 |

Silence cues (no file): SC01 and SC02 title: no music. SC07 curtain: only sfx_ttr_curtain. SC09 paused: music stopped; sfx_ttr_pause plays as it opens, sfx_ttr_resume as it closes and the track resumes. OFF setting: no music, effects stay. Track choice persists for the session. sfx_ttr_danger: no sound by plan (the track change is the signal), no file, length 0.

Priority ducking (engine side, not baked in): music ducks 6 dB under sfx_ttr_four and sfx_ttr_level for their length; when two effects overlap the higher priority wins.

## Effects

| ID | File | Trigger | Playback | Prio | Frames | Duration ms | Plan ms | Peak | Clip | Centroid Hz | SHA-256 | Status |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| sfx_ttr_move | assets/sounds/tetris/sfx_ttr_move.wav | focus change on a menu | one shot, no loop | 3 | 1764 | 40.0 | 40 | 0.620 | 0 | 6982 | 0f656d18b0b5cbd4422aa5f8fa4edae4887106160142ee31cd1b34cf80e9ac7d | numeric checks PASS; listening: pending |
| sfx_ttr_ok | assets/sounds/tetris/sfx_ttr_ok.wav | confirm, name accept | one shot, no loop | 4 | 4851 | 110.0 | 110 | 0.660 | 0 | 6407 | 248d48c0d2b94d57b465d59c013f185b4ed9e62d75a1775d7209001a21dcaf8b | numeric checks PASS; listening: pending |
| sfx_ttr_back | assets/sounds/tetris/sfx_ttr_back.wav | back | one shot, no loop | 4 | 3969 | 90.0 | 90 | 0.660 | 0 | 6712 | 63af50fefc021f6b8d4a8ae65e8af33a7352836c00607dc760c3c1fb8dfadae1 | numeric checks PASS; listening: pending |
| sfx_ttr_shift | assets/sounds/tetris/sfx_ttr_shift.wav | every successful column move | one shot, no loop | 2 | 1102 | 25.0 | 25 | 0.580 | 0 | 8175 | a6537378514791c8a6ba9fbdbb209bd90ad8becc85b2f12c2ccbcdef256aac3a | numeric checks PASS; listening: pending |
| sfx_ttr_turn | assets/sounds/tetris/sfx_ttr_turn.wav | every successful turn | one shot, no loop | 3 | 1544 | 35.0 | 35 | 0.620 | 0 | 7144 | 6f4eecf95c97b7860b599acb6bb6324ce55639fe549f73ff27d3fdbc320c5f81 | numeric checks PASS; listening: pending |
| sfx_ttr_blocked | assets/sounds/tetris/sfx_ttr_blocked.wav | a turn refused | one shot, no loop | 1 | 882 | 20.0 | 20 | 0.200 | 0 | 678 | 44dd55e272c13156d9af6bdad7a45abd843d98f7549f2bb24a78b56d526da157 | numeric checks PASS; listening: pending |
| sfx_ttr_lock | assets/sounds/tetris/sfx_ttr_lock.wav | piece locks, no row | one shot, no loop | 5 | 3087 | 70.0 | 70 | 0.700 | 0 | 960 | e138e95b18436a5fdfb42e1f17a9f53656ff3da98de319df22bb90f60c84e01e | numeric checks PASS; listening: pending |
| sfx_ttr_clear | assets/sounds/tetris/sfx_ttr_clear.wav | 1-3 rows, at frame L+1 | one shot, no loop | 7 | 14553 | 330.0 | 330 | 0.780 | 0 | 9659 | a31022f68ffb126db8aec22fa6f8a66bed7df3546b08f1fc1de2ca08b2a61505 | numeric checks PASS; listening: pending |
| sfx_ttr_four | assets/sounds/tetris/sfx_ttr_four.wav | 4 rows, at frame L+1 | one shot, no loop | 9 | 22932 | 520.0 | 520 | 0.860 | 0 | 7631 | 37f9a8c77a29fc39f8ce11507667457abe9e013ff78fcbaba8878c681d9ff145 | numeric checks PASS; listening: pending |
| sfx_ttr_level | assets/sounds/tetris/sfx_ttr_level.wav | the frame the level changes | one shot, no loop | 8 | 18522 | 420.0 | 420 | 0.820 | 0 | 5821 | 8388de5fcfce82ec137c3cc5b29b02bc071e4fd722a6866860e96f13e3ab8d55 | numeric checks PASS; listening: pending |
| sfx_ttr_curtain | assets/sounds/tetris/sfx_ttr_curtain.wav | SC07 start (frame 16) | one shot, no loop | 6 | 58653 | 1330.0 | 1330 | 0.740 | 0 | 4075 | 0b3b89b9e4ab2dd7216762054451080e09744f2f9105564250107c889e5fb486 | numeric checks PASS; listening: pending |
| sfx_ttr_liftoff | assets/sounds/tetris/sfx_ttr_liftoff.wav | SC08 frame 128 | one shot, no loop | 6 | 167580 | 3800.0 | 3800 | 0.740 | 0 | 9446 | 3b7b5172b75e24fa993539a74967735d2d197f638b9da54262ba789be34da0b0 | numeric checks PASS; listening: pending |
| sfx_ttr_pause | assets/sounds/tetris/sfx_ttr_pause.wav | open SC09 (pause) | one shot, no loop | 5 | 6615 | 150.0 | 150 | 0.700 | 0 | 5723 | 2922632f68cae9e165b706d2659ab6b51aca5123fe94a9df0910305cfcf54735 | numeric checks PASS; listening: pending |
| sfx_ttr_resume | assets/sounds/tetris/sfx_ttr_resume.wav | leave SC09 (resume) | one shot, no loop | 5 | 5733 | 130.0 | 130 | 0.700 | 0 | 5432 | aaaaec44410d576ef7059c09d9f715d1bf481058c7142fc423d24148350d7657 | numeric checks PASS; listening: pending |
| sfx_ttr_letter | assets/sounds/tetris/sfx_ttr_letter.wav | name-entry change | one shot, no loop | 2 | 1323 | 30.0 | 30 | 0.580 | 0 | 1894 | 41dc938b1edccb98bf01336af716fa7c3693cc163606b581606766129063779c | numeric checks PASS; listening: pending |
| sfx_ttr_danger | none | `danger` 0 to 1 | no sound by plan | none | 0 | 0 | 0 | | | | | not produced by design |

## Distinguishability of effects (numbers)

Cosine similarity of 24-band log spectra and of 40-bin amplitude envelopes, five most similar pairs (1.0 = identical; lower is more distinct). Pause and resume are specified as the same blip a third apart, so they are expected to be the closest.

| Pair | spectral cos | envelope cos | length diff ms |
|---|---|---|---|
| sfx_ttr_blocked / sfx_ttr_liftoff | 0.917 | 0.439 | 3780 |
| sfx_ttr_lock / sfx_ttr_liftoff | 0.898 | 0.342 | 3730 |
| sfx_ttr_blocked / sfx_ttr_lock | 0.897 | 0.774 | 50 |
| sfx_ttr_ok / sfx_ttr_resume | 0.837 | 0.746 | 20 |
| sfx_ttr_clear / sfx_ttr_level | 0.821 | 0.892 | 90 |

Dominant frequencies (Hz): move 1200, ok 0, back 878, shift 800, turn 0, blocked 200, lock 114, clear 536, four 0, level 0, curtain 481, liftoff 125, pause 0, resume 0, letter 1000.
