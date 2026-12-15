# Breakdown: Battle Chess (1988 Amiga; single player against an AI opponent, or two players at one screen)

Facts came from the Wikipedia article "Battle Chess" (developer, platforms, animation count, modes, opening library) and the
Wikipedia article "Rules of chess" (board, pieces, movement, special moves, draws). The later parts of both pages were
not read. Numbers marked "(memory)" could not be confirmed. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.
Edition: the 1988 original and its direct ports; the 1991 "Enhanced" version's extras (VGA, CD score) are noted only.

## 1. Core idea

An ordinary game of chess on an 8 x 8 board, but every piece is a small animated fighter: they walk across the board
when moved and, when one takes another, a short fight plays out with a different animation for each attacker and
victim pairing. The chess is the real chess; the fights are the show. You play one side against a computer opponent
(or a friend); you choose a piece, click a square, and watch. Remove the true chess rules, or the capture fights, and
it stops being this game.

## 2. Mechanics

### Board and pieces
- **Board**: 8 x 8 squares alternating light and dark, a light square in each player's near right corner (Wikipedia).
- **Pieces**: each side has 16: 1 king, 1 queen, 2 rooks, 2 bishops, 2 knights, 8 pawns (Wikipedia).
- **Start setup**: rooks in the corners, then knights, then bishops; the queen on the square of her own colour; the king on the last square of the back rank; pawns on the rank in front (Wikipedia).
- **Moves, king**: one square any way (Wikipedia).
- **Moves, queen**: any number of empty squares in a straight or diagonal line (Wikipedia).
- **Moves, rook**: any number of empty squares along a rank or file (Wikipedia).
- **Moves, bishop**: any number of empty diagonal squares (Wikipedia).
- **Moves, knight**: an L (two one way, one the other), jumping over pieces (Wikipedia).
- **Moves, pawn**: one forward if empty, two from its start rank if both empty, captures one diagonally forward, never moves back (Wikipedia).
- **Capture**: moving onto an enemy piece removes it; the king is never captured (Wikipedia).
- **Castling**: king moves two toward a rook and that rook jumps beside it; neither may have moved, squares between empty, the king not in check, not crossing or landing on an attacked square (Wikipedia).
- **En passant**: a pawn that has just advanced two squares past an enemy pawn may be captured as if it had advanced one, but only on the very next move (Wikipedia).
- **Promotion**: a pawn on the last rank becomes a queen, rook, bishop or knight of the player's choice (Wikipedia).
- **Check**: the king is attacked; the reply must move the king, capture the attacker or block it (Wikipedia).
- **Illegal moves**: a move that leaves or puts your own king in check is not allowed (Wikipedia).
- **Checkmate**: a checked king with no legal reply loses (Wikipedia).
- **Stalemate**: the side to move has no legal move and is not in check; a draw (Wikipedia).
- **Other draws**: dead position (no way to mate, e.g. king versus king or king and bishop versus king), agreement, and the claimable fifty-move rule (50 moves each with no pawn move or capture) and threefold repetition (Wikipedia).
- **Touch-move**: a touched piece must be moved if a legal move exists (Wikipedia; a computer version replaces it with select-then-click, memory).
- **Resignation**: either side may concede (Wikipedia).

### Animation and presentation
- **Walking pieces**: each piece is an animated character that walks to its target square instead of sliding (Wikipedia).
- **Capture fights**: when a piece captures, it fights and kills the victim; the attacker, not the defender, always wins; the victim's death plays out (Wikipedia).
- **35 capture animations**: 6 attacker types against 6 victim types gives 36 pairings; the king never captures a king, leaving 35 (Wikipedia).
- **Checkmate fight**: the piece that gives mate fights and kills the king (Wikipedia).
- **Special actions**: castling and pawn promotion have their own animations (memory; the article does not list them).
- **Humour and references**: the animations parody films; no copied clip text here (Wikipedia).
- **Views**: animated play is the main view; a 2D version with no animations can be chosen (Wikipedia).
- **Sound**: each capture has digitised sound effects (Wikipedia, DOS version note).
- **Music**: the Enhanced edition adds an orchestral score on CD (Wikipedia).
- **Speed option**: animations can be skipped or shortened in later ports (memory).

### Modes and options
- **Human vs computer**: you choose a side; the computer plays the other (Wikipedia).
- **Human vs human**: hot-seat, or over a null modem or LAN in some ports (Wikipedia).
- **Computer difficulty**: several levels of think time or depth (memory; the article does not list them).
- **Opening book**: over 30,000 moves in the book, missing on the C64 and Apple II versions (Wikipedia).
- **Take-back and hints**: undo and a hint button are common in this game (memory).
- **Save and load**: a game in progress can be stored (memory).
- **Board set-up / edit**: arrange pieces before playing (memory).

## 3. Themes and features

- Fantasy-parody theme: armies of cartoon fighters in two colours on a castle-floor board; humour comes from the fights.
- Modes: vs computer, two humans, and a plain 2D view. Optional animation off.
- The Enhanced edition has VGA art and a CD score (Wikipedia). We do not copy it.
- No levels, no story, no progression beyond the opponent's strength.
- Tone: comic, light, with a serious game underneath.

## 4. Level layout and count

- Layout style: one fixed board with a decorated backdrop; no levels.
- Counts: 1 board of 64 squares; 32 pieces at start; 6 piece types per side (Wikipedia); 35 capture animations (Wikipedia).
- Run length: a chess game: 10-60 minutes (memory).
- Progression: pick a difficulty and a side; no gating.
- Never copied: the exact backdrop, the exact fight choreography and jokes. Our fights are our own.

## 5. Everything with AI

Chess pieces are not AI themselves (they obey the player) but they are the "creatures" with animations; the one AI
thing is the computer opponent. Each piece keeps the original's movement rules and becomes a different fighter.
Two armies, each with six piece kinds. Reuse of finished models: `mushroom_walker` (pawn), `boar` (knight),
`h_healer` (bishop), `armoured_ogre` (rook), `h_mage` (queen), `knight_enemy` for Moss; and `imp`, `wolf`, `wraith`,
`stone_golem`, `gargoyle`, `orc_brute` for Ember. These models appear in WHAT_WE_HAVE; the pairs are our choice.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Pawn (8 per side) | One step forward, two from its start rank; captures diagonally; promotes; en passant. Walks, fights with a small melee clip | **Moss pawn** [`mushroom_walker`] / **Ember pawn** [`imp`] |
| E2 | Knight (2) | L-jump over pieces; animation: charges or jumps; captures by landing | **Moss knight** [`boar`] / **Ember knight** [`wolf`] |
| E3 | Bishop (2) | Diagonal slider; captures at the end of a slide; fights with a staff or spell | **Moss bishop** [`h_healer`] / **Ember bishop** [`wraith`] |
| E4 | Rook (2) | Straight slider; castling partner; fights as a heavy hitter | **Moss rook** [`armoured_ogre`] / **Ember rook** [`stone_golem`] |
| E5 | Queen (1) | Slides any line; strongest attacker; fights with swift blows | **Moss queen** [`h_mage`] / **Ember queen** [`gargoyle`] |
| E6 | King (1) | One step; never captured; castling; can be mated; fights in the mate scene | **Moss king** [`knight_enemy`] / **Ember king** [`orc_brute`] |
| E7 | Computer opponent | Searches moves; picks one by evaluation; plays within the chosen difficulty; uses the opening book for early moves; resigns or accepts draws by its rules (memory) | **Rival: Gaffer** [`h_explorer`] seated across the board, new `ai` logic |
| E8 | Capture-fight system | 35 attacker/victim animations; attacker always wins; a timed clip with a sound; the board waits until it ends | new clips, see section 9 |

Behaviour patterns for the opponent (a bot needs at least these):
| # | Pattern | Rule |
|---|---|---|
| P1 | Opening book | While the position is in the book, pick a book move at random from weighted choices; leave book when the human deviates. |
| P2 | Material evaluation | Count piece values (pawn 1, knight 3, bishop 3, rook 5, queen 9 as a common convention, memory). |
| P3 | Position evaluation | Add small bonuses for centre control, piece development, king safety, passed pawns (memory). |
| P4 | Alpha-beta search | Search to a depth set by the difficulty; extend on captures and checks (memory). |
| P5 | Move ordering | Try captures and checks first (memory). |
| P6 | Time or depth limit | Stop at a think time (easy 1 s ... hard several seconds, memory). |
| P7 | Endgame knowledge | Know basic mates (king+queen vs king) (memory). |
| P8 | Draw handling | Claim or accept repetition and the fifty-move rule; avoid stalemating itself when ahead (memory). |
| P9 | Mistakes at low levels | Pick a random legal move among the top few, or miss a one-move threat (memory). |
| P10 | Promotion choice | Promote to a queen unless a knight gives immediate mate (memory). |
| P11 | Reaction to check | Choose among legal replies only (Wikipedia). |
| P12 | Resign | Give up when far behind at high levels (memory). |

## 6. Goals and achievements

- Win by checkmating the other king; lose by being mated; draw by stalemate, repetition, the fifty-move rule, dead
  position or agreement (Wikipedia).
- Achievements in our own words:
  1. Make a move.
  2. Capture a piece.
  3. Win a game.
  4. Win against the hardest level.
  5. Win as the second player.
  6. Castle.
  7. Capture en passant.
  8. Promote a pawn.
  9. Promote to a knight.
  10. Give a check.
  11. Win with a pawn finishing.
  12. Mate with a knight.
  13. Capture the queen with a pawn.
  14. Win without losing a piece.
  15. Win in under 20 moves.
  16. Draw by stalemate.
  17. Draw by repetition.
  18. Win without taking back a move.
  19. Watch every capture fight (all 35).
  20. Win two games in a row.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Battle Chess" | "Brawl Board" as the typed title |
| Its fighter designs (the rock-monster rook, the knight on a horse, the king, queen look) | Our armies in section 5 |
| The specific capture animations and film references (a swordfight parody, a knight duel gag) | New clips with our own gags, no film parody |
| The castle-hall backdrop and music | New backdrop and `sounds.json` set |
| The two colours (white and black as played) | Two tinted armies, Moss and Ember |
| Interplay title screens and fonts | Our font and menu |

Chess rules themselves are not copyrightable and stay. Not-allowed list for a builder: the original character looks,
fight choreography, jokes, music, box art; the name.

## 8. Match against what we already have

Base: neither. We have no turn-based game, no board, no click-to-move on a grid. Free actors (`h_*` and creature models)
and the stream renderer exist.

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 8 x 8 board | none (voxel ground) | 25 | A flat 8 x 8 of block squares, or fixed level items |
| M2 32 pieces setup | none | 0 | New |
| M3 Piece move rules (6 kinds) | none | 0 | New move generator |
| M4 Capture rule | none | 0 | New |
| M5 Castling | none | 0 | New |
| M6 En passant | none | 0 | New |
| M7 Promotion with choice | none | 0 | New with a menu |
| M8 Check detection | none | 0 | New |
| M9 Illegal-move filter | none | 0 | New |
| M10 Checkmate | none | 0 | New |
| M11 Stalemate and draws | none | 0 | New |
| M12 Select then click square | cursor-only screens only in sandbox | 25 | New board cursor and a ray pick (Mobs::pick style) |
| M13 Pieces walk on the board | actors walk clips | 50 | Move pieces with the walk clip along a path |
| M14 Capture fight animations | creature hit clips only | 10 | Clips do not exist; need 35 |
| M15 Checkmate fight | none | 0 | New |
| M16 2D alternative view | 2D drawing | 40 | Draw the board flat |
| M17 Sound effects per capture | hit/die sounds | 60 | Reuse swing, hit, die |
| M18 Opening book | none | 0 | New data |
| M19 Difficulty levels | none | 0 | New |
| M20 Two-player at one screen | none | 0 | New |
| M21 Take-back and hints | none | 0 | New |
| M22 Save and resume | sandbox save | 35 | New record |
| M23 Resignation/draw offers | pause menu | 30 | New buttons |
| M24 Turn state machine | none (real time) | 5 | New |
| M25 Camera over a board | third person fixed offset | 55 | Fixed angled camera over the board |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Pawn | `mushroom_walker` model | 70 | Model fine; move rule new |
| E1b Pawn alt | `imp` | 70 | |
| E2 Knight | `boar`, `wolf` | 70 | Jump clip needed |
| E3 Bishop | `h_healer`, `wraith` | 70 | |
| E4 Rook | `armoured_ogre`, `stone_golem` | 70 | |
| E5 Queen | `h_mage`, `gargoyle` | 70 | |
| E6 King | `knight_enemy`, `orc_brute` | 70 | |
| E7 Computer opponent | none (creature AI is not a search) | 0 | New engine |
| E8 Capture fight system | none | 0 | New |
| P1 Opening book | none | 0 | New |
| P2 Material evaluation | none | 0 | New |
| P3 Positional eval | none | 0 | New |
| P4 Alpha-beta search | A* only | 5 | New |
| P5 Move ordering | none | 0 | New |
| P6 Time limit | none | 0 | New |
| P7 Endgame knowledge | none | 0 | New |
| P8 Draw handling | none | 0 | New |
| P9 Low-level mistakes | none | 0 | New |
| P10 Promotion choice | none | 0 | New |
| P11 Check replies | none | 0 | New |
| P12 Resign | none | 0 | New |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Single board screen | fixed level | 45 | A fixed level record |
| F2 Menu with side and level | main menu | 55 | Extra choices |
| F3 Achievements | `achievements.cpp` | 50 | New counters |
| F4 Auto-player on human side | sandbox bot | 10 | Use the same engine |
| F5 Backdrop | props like `fountain`, `stone_wall_segment` | 70 | Compose a hall |
| F6 Streamer reactions | events | 60 | Add capture events |

Counts: 25 mechanics + 21 AI rows + 6 features = 52 rows; at 80 or more: 0 of 52 (0%). The nearest are the model rows at 70.

## 9. To build (everything under 80)

### Code
1. **Chess rules engine** (move generation, check, mate, draws, castling, en passant, promotion): M2-M11.
2. **Search-based opponent with difficulty levels, book and evaluation**: E7, P1-P12.
3. **Turn-based board interface** (cursor pick, selection, highlights, undo, hint, resign): M12, M20-M24.
4. **Board animation director** (walk along a path, jump for knights, hold while a fight plays): M13, E1-E6.
5. **Capture fight library and director** (35 pairings, checkmate fight, castling and promotion clips): M14, M15, E8.

### Model / art
1. Fight clips: attack, hit-react, death per piece (new clips on the existing models).
2. A board with 64 squares and a hall backdrop; two tints for the armies.
3. Chess icons for the 2D mode.

picture wanted: a still of two armies lined up on the board and a mid-fight frame, to settle the camera angle.

## 10. Not verified

- **Looked up**: Wikipedia Battle Chess (Interplay, 1988 Amiga, ports, 35 animations, over 30,000 opening moves, 2D version, modes, Enhanced edition); Wikipedia Rules of chess (board, pieces, movement, castling, en passant, promotion, check rules, draws, fifty-move rule, threefold repetition, touch-move).
- **From memory**: the AI difficulty levels and engine origin (the article does not give them), the piece values 1/3/3/5/9, evaluation terms, search details, think times, whether take-back and hints exist, castling and promotion animations, average game length, save feature, speed option.
- **Our project**: WHAT_WE_HAVE only; the model pairings for pieces are our choice and were not rendered.
- **Owner decision flagged**: the capture-fight comedy is the game's trademark; we kept the idea (every capture plays a fight) and changed all look, jokes and names.
