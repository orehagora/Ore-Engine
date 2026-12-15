# D: Design Specifics

Source videos: 012, 013 (episodes D01 to D18).
This category is about the small, hands-on details that decide how a game feels once it is built: stop effects and hit stop, how buttons feel "heavy" or "light", jump arcs, camera framing, speed units, what happens at ledges, maps, tutorials, randomness, handicaps, balance, screen transitions and giving simple motions some personality. Most rules here are stitching and game-feel rules: they are applied when animations, physics, camera and effects are linked together, and they can be checked by playing.

## D01: Stop for Big Moments!
Source: video 012, 00:35 to 04:23.

**D01.1 Freeze the action for a moment on every important hit, kill, boss defeat and player death.**
- Why: a brief stop is what makes a hit feel heavy and lets the player register what just happened. Without it, big moments slide past unnoticed.
- Planning: list the game's big moments (player hit, player death, boss defeat, finishing blow, big pickup) and give each a stop length in the plan.
- Stitching: hook a global "freeze" call into the damage, death and boss-defeat events; it pauses movement and animation for a few frames, then resumes.
- Check: Does the game briefly freeze on hits, player death and boss defeat?
- Examples: Kirby's Adventure (NES) stops and flashes the screen when a boss dies ("boss stop") and stops when Kirby loses a life; Smash Ultimate's Finish Zoom is an extension of the idea.
![Hit stop on and off, same hit](images/012_s00062.jpg)
![Kirby's Adventure boss stop: the screen freezes and flashes](images/012_s00103.jpg)

**D01.2 Make the player's own death unmistakable.**
- Why: if a player dies and wonders "wait, did I get hit?", the game has failed them. The point of impact should be clear and give an "oh no!" feeling.
- Planning: every way the player can be hit or killed gets a readable reaction (stop, flash, sound).
- Stitching: on player damage, stop the screen first, then play the death or hurt animation.
- Check: Can a first-time player always tell what hit them and where?
- Examples: Fantasy Zone (1986) freezes the screen for a second at the moment you are hit; Defender (1980) already had a stop in its hit effect. Many scrolling shooters lack this and players die without noticing.

**D01.3 Layer stop, shake and slow motion for the biggest moments.**
- Why: stop alone works, but stop plus screen shake plus slow motion builds a much stronger moment. These are cheap to add.
- Planning: define a tier of effects: small hit = stop; big hit = stop + shake; kill or boss defeat = stop + shake + slow motion.
- Stitching: implement the three as reusable effects the event system can combine.
- Check: Do the biggest moments use more than one effect (stop, shake, slow motion) together?
- Examples: he shows two shooters four times each: no effects, stop, stop + shake, stop + shake + slow motion. Each step reads stronger.
![Comparison: stop + shake + slow motion on an explosion](images/012_s00228.jpg)

## D02: Giving "Weight" to Buttons
Source: video 012, 04:28 to 06:43.

**D02.1 Tune how the on-screen response makes each button feel heavy or light.**
- Why: the same physical button feels different depending on what the game does with it. Speed, inertia, jump physics, input lag and frame rate all change how "heavy" a control feels. Players feel feedback in their hands even though input is one-way.
- Planning: for each controllable character or vehicle, write down the intended feel (light and quick, heavy and slow) and the numbers that create it (speed, acceleration, inertia, startup lag).
- Stitching: when linking input to movement, tune those numbers by playing, not by spreadsheet.
- Check: Does each controllable character have a deliberate, noticeable control feel?

**D02.2 Make characters feel different in the hands, not only on paper.**
- Why: differences in movement speed, vulnerability and animation flair create push and pull in versus play and make each fighter feel unique to control.
- Planning: give each playable character distinct movement speed and animation style, not only different stats.
- Check: If you swap characters, does the control feel change noticeably?

**D02.3 Set the analog stick's minimum tilt (dead zone) per platform.**
- Why: every console's stick differs; the smallest tilt that counts as input has to be configured each time.
- Stitching: expose the stick dead zone as a tuned value and test it on the target controller.
- Check: Is the stick dead zone set so small accidental tilts do nothing but light deliberate tilts register?

## D03: Jump Physics
Source: video 012, 06:47 to 11:32.

**D03.1 Build jumps from an initial upward velocity plus a per-frame downward acceleration.**
- Why: this is the standard model. Example: start at +5 velocity, add 1 downward each frame (5, 4, 3, 2, 1, 0, -1, -2...). On flat ground the character lands when the fall speed equals the start speed. Horizontal speed usually stays constant or slows a little.
- Planning: the plan lists jump start velocity, gravity, maximum fall speed and air horizontal control for each character.
- Stitching: implement jump as data-driven parameters so they can be tuned without code changes.
- Check: Are jump arc values (start velocity, gravity, max fall speed, air control) parameters that can be tuned?
![Fall speed is applied every airborne frame](images/012_s00432.jpg)

**D03.2 Shape the jump to the game's goal; copy the original game's jump feel.**
- Why: jump arcs carry the game's identity. Super Mario Bros. rises gently, then gravity jumps up at the peak and Mario falls faster than he rose; holding the button longer makes a higher jump. Metroid's Samus rises and falls slowly, almost floating, which helps with shooting at the right height. Ghosts 'n Goblins has a low jump with no mid-air steering: you know where you will land the moment you jump, so every jump must be planned, and you can attack while jumping backwards.
- Planning: in research, note the original's jump: rise vs fall speed, variable height by hold time, mid-air steering or none.
- Stitching: set separate rise and fall gravity if the original falls faster than it rises.
- Check: Does the jump match the original game's arc (rise/fall speed, hold-for-height, air steering)?
![Super Mario Bros.: gentle rise, fast fall](images/012_s00525.jpg)

**D03.3 Change speed, not path, to change the impact of a move.**
- Why: the same trajectory feels very different at different speeds. From Street Fighter II Turbo on, Zangief's Spinning Pile Driver falls faster than it rises, so the slam hits harder.
- Stitching: for slams and drops, make the downward part faster than the upward part.
- Check: Do slam-type moves come down faster than they go up?
![Zangief: SFII vs SFII Turbo pile driver timing](images/012_s00580.jpg)

**D03.4 Keep a short jump windup when an up-input also does an attack.**
- Why: Smash has a few frames of windup before leaving the ground (now the same for all fighters); without it, players would jump before they could input an up-smash.
- Stitching: if up on the stick both jumps and starts an attack, add a short ground windup before takeoff.
- Check: Where jump and an upward attack share an input, can the player reliably do both?

**D03.5 Consider a strong-start, quick-stop jump so late reactions still escape.**
- Why: Smash Ultimate (and Kirby Super Star before it) apply a very strong upward velocity, then for a few frames greatly raise downward acceleration, then return it to normal. The jump gets off the ground fast, so a player who reacts late can still escape. It adds parameters and bug risk, but players benefit without noticing.
- Planning: optional technique for action games where dodging by jumping matters.
- Check: (if used) Does the jump leave the ground fast enough to escape late?
![Smash Ultimate jump: strong start, quickly decreasing](images/012_s00660.jpg)

**D03.6 Question even the jump; re-tune physics for each game.**
- Why: he asks at the start of every Smash whether a jump is needed at all; the answer is always yes, but the physics change every time.
- Planning: decide jump physics fresh for each game; do not paste another game's values.
- Check: Were the jump values chosen for this game rather than copied from a default template?

## D04: Eight Hit Stop Techniques
Source: video 012, 11:35 to 17:02.

**D04.1 Hit stop is never just a freeze: add shake, and shake the receiver more than the attacker.**
- Why: both fighters stop, but the one taking damage shakes more and the attacker shakes less. This shows who got hurt. Some games shake only one side or neither.
- Stitching: on hit, freeze both, apply a shake offset with a bigger amplitude to the victim.
- Check: During hit stop, does the victim visibly shake more than the attacker?
- Examples: Final Fight's striking hit stop made a lasting impression on him; the game would be very different without it.
![Technique 1: less shake for the attacker, more for the receiver](images/012_s00768.jpg)

**D04.2 Shake only the model, never the hit box.**
- Why: if the hit box shakes with the model, attacks that should connect will miss.
- Stitching: apply the shake to the visual mesh offset only; collision stays still.
- Check: Is hit stop shake applied to the visual model only, with collision boxes unmoved?
![Technique 2: the hit box stays still while the model shakes](images/012_s00790.jpg)

**D04.3 Shake side to side on the ground, in all directions in the air.**
- Why: vertical shake on the ground would push legs through the floor; in the air there is no floor to clip.
- Stitching: pick the shake axes from the grounded state.
- Check: Does grounded hit stop shake only horizontally, and aerial hit stop shake in all directions?
![Technique 3: ground shake vs aerial shake](images/012_s00808.jpg)

**D04.4 Start the shake big and let it fade over the stop.**
- Why: a fixed shake looks mechanical. Because the stop length is known when it starts, the shake can shrink to zero exactly when the stop ends.
- Stitching: shake amplitude = start amplitude x (remaining stop frames / total stop frames).
- Check: Does hit stop shake shrink to nothing by the end of the stop?

**D04.5 Scale hit stop with attack strength, plus a per-move multiplier.**
- Why: stronger hits stop longer, and a separate multiplier lets special hits feel stronger than their damage alone. Marth's sword tip feels much heavier than the base. Ryu's hit stops are made bigger and Kazuya's smaller to match their home games. Lightning attacks get longer stops; multiplayer battles get shorter stops.
- Planning: each attack in the move list gets damage and a hit stop multiplier.
- Stitching: hit stop frames = f(damage) x move multiplier (x mode multiplier).
- Check: Do stronger or "sweet spot" hits freeze noticeably longer than weak hits?
![Technique 5: Marth's sword base vs sword tip](images/012_s00868.jpg)

**D04.6 Blend into the damage pose over a few frames instead of snapping or freezing.**
- Why: many games freeze the victim or snap them straight to one pose. Smash blends to the damage pose across about four frames, which is fluid and satisfying.
- Stitching: on hit, start a ~4 frame interpolation to the hurt pose, even while the stop is running.
- Check: Does the victim blend into the hurt pose over a few frames rather than snap?
![Technique 6: interpolating into the damage pose](images/012_s00905.jpg)

**D04.7 Keep the attacker's animation creeping forward very slowly during the stop (sword cuts).**
- Why: the sword tip still inches forward during the freeze, so it looks like it is actually cutting. The animation runs so slowly it does not move every frame, then resumes normally. It is a per-attack toggle; some attacks look better without it.
- Stitching: per-move flag; during hit stop play the attacker at a tiny fraction of speed.
- Check: (for blade attacks) Does the attacker's weapon keep moving slightly during hit stop?
![Technique 7: the sword tip keeps inching upward during the stop](images/012_s00940.jpg)

**D04.8 Shake more when the camera is far away.**
- Why: so the impact looks the same whether the camera is close or zoomed out.
- Stitching: multiply shake amplitude by camera distance (or by the inverse of screen size of the character).
- Check: Does hit shake still read clearly when the camera is zoomed out?
![Technique 8: shake scaled by camera distance](images/012_s00993.jpg)

## D05: Don't Anchor Your Center Point
Source: video 012, 17:06 to 19:49.

**D05.1 Do not lock the camera's center point to the character, especially vertically.**
- Why: if the camera tracks the character exactly, the character never moves on screen, so the player cannot feel a jump's height or how they are moving. Super Mario 64 keeps Mario centered horizontally but lets him rise up the screen when he jumps.
- Planning: write the camera rule: how much it follows on X, Y and Z, and with what lag.
- Stitching: camera target = character position with reduced or delayed vertical tracking.
- Check: When the player jumps, does the character visibly rise on screen?
![Super Mario 64: horizontal movement stays centered, vertical movement does not](images/012_s01086.jpg)
![Smash Ultimate with the camera locked to the fighter: no sense of height](images/012_s01114.jpg)

**D05.2 Let the character drift off center to show speed, dodges and input.**
- Why: in Armored Core the mech moves away from screen center when it moves, so you see the bullets you dodged. In Kirby Air Ride the machine slides off center during a drift so the player feels the input and the walls rushing past.
- Stitching: offset the camera target opposite to strafe or drift input, then let it catch up.
- Check: Does fast or sideways movement move the character away from screen center for a moment?
![Armored Core: the mech leaves the center as it moves](images/012_s01133.jpg)
![Kirby Air Ride: the machine shifts off center in a drift](images/012_s01155.jpg)

**D05.3 Fit the camera to the gameplay: show more ahead, or lock tightly only when realism needs it.**
- Why: side-scrollers like Dead Cells move the camera to show more of the space ahead. A tightly anchored camera can suit realistic third-person racers (Forza Horizon 5).
- Planning: pick the camera behavior from the genre and the original game, not by default.
- Check: Does the camera show more space in the direction the player is heading (where the genre needs it)?
![Dead Cells: wider view ahead](images/012_s01170.jpg)

## D06: Say No to Slow!
Source: video 012, 19:52 to 22:55.

**D06.1 Cut time the player spends not playing.**
- Why: tastes differ, but nobody loves a slow game. The worst slowness is not slow characters but waiting: long loads, long stretches with nothing to do, time without control. "To make players wait is a sin."
- Planning: list every non-control moment (boot, menus, loads, cutscenes, respawn, transitions) and give each a time budget.
- Stitching: measure time-to-control from boot, after death and between levels.
- Check: Is the player in control for nearly all of the session, with no needless waits?
![Measure time with control vs no control](images/012_s01350.jpg)

**D06.2 If a wait cannot be removed, do not let it feel like a mistake.**
- Why: a wait that feels like someone dropped the ball in development is irritating.
- Stitching: hide unavoidable loads behind something purposeful (see D17.2).
- Check: Do unavoidable waits look intentional rather than like stalls?

**D06.3 Keep cutscenes lean; use them as palate cleansers, not padding.**
- Why: cutscenes can rest the player and are better than keeping them busy every second, but needless ones should be tightened. Leaner cutscenes suit games today.
- Planning: each cutscene has a purpose and a length cap; all are skippable or short.
- Check: Are cutscenes short and each there for a reason?

## D07: Units of Speed
Source: video 012, 22:57 to 25:57.

**D07.1 State speeds in clear units the whole team shares.**
- Why: speed = distance / time. Sprite games used pixels per frame (p/f); Mario in Mario Bros. runs about 1 p/f, so crossing the 256-pixel NES screen takes 256 frames. Since screen sizes differ by hardware, the same p/f gives different results. 3D games can use real units (km/h) if the world is built to real scale. Without agreed units, specs and parameters cannot convey speed.
- Planning: the game plan fixes the unit (metres, metres per second or per frame) and the world scale, and writes every speed in it.
- Check: Does the plan give all movement speeds in one stated unit with a stated world scale?
![Mario Bros.: 1 pixel per frame = 256 frames to cross the screen](images/012_s01438.jpg)

**D07.2 Judge speed relative to the character's size.**
- Why: Kirby in Kirby Air Ride is only about 20 cm across, so low-looking km/h values are actually very fast for him.
- Planning: when copying speeds from the original, convert them relative to character size and the PS1 world scale.
- Check: Do speeds feel right relative to the character's size?

**D07.3 When a character moves faster than a walk cycle can match, change the animation.**
- Why: Pit in Kid Icarus: Uprising moves very fast; normal walking legs would not keep up, so he was given a bounding motion and slides along the ground.
- Stitching: match animation stride to movement speed; if impossible, use a bounding or sliding animation instead of foot-skating.
- Check: Do the feet match the ground speed (or is a deliberate bound/slide used)?

**D07.4 Train your sense of speed so first estimates are close.**
- Why: when your estimates hit the mark, writing parameters goes much faster.
- Scope: team/process (not scored).

## D08: Behavior at Ledges
Source: video 012, 26:00 to 28:24.

**D08.1 Do not let characters fall off ledges unconditionally.**
- Why: many old games let you fall whenever you stepped off, often to their detriment (Super Mario Land 2, Castlevania: Rondo of Blood, Mega Man 2 shown).
- Planning: the plan states ledge behavior for walking, running, each attack, dodge and dash.
- Check: Does the plan define ledge behavior per action rather than "always falls"?
![Ledge behavior options: fall unconditionally, or fall during movement but not during actions](images/012_s01579.jpg)

**D08.2 Do not let an action's forward step push the player off an edge.**
- Why: falling because an attack nudged you forward feels like your input was cancelled. Attacks that step forward should stop at the ledge (Tribes of Midgard shown).
- Stitching: clamp forward root motion of attacks at ledges.
- Check: Do stepping attacks stop at ledges instead of dropping the player?

**D08.3 Decide per action which ones can carry you over the edge, including by speed.**
- Why: this is the approach he recommends: e.g. forward dodges stop at the edge, rushing attacks can go over. Account for momentum or players fly off too easily. In Smash, Fox Illusion stops at the ledge; Falcon Kick goes over, unless you reach the ledge near the end of the move; Drill Rush likewise; Egg Roll has a speed threshold above which Yoshi flies off.
- Stitching: each move has a "stops at ledge" flag, optionally a late-move window and a speed threshold.
- Check: Does each action follow a defined ledge rule (stop, go over, or go over above a speed)?

**D08.4 Use softer ledge rules for exploration games: push to fall, steer along edges, or auto-jump.**
- Why: some games need you to push against a ledge to fall (Wild Hearts). Another good technique bends the movement direction to run along the ledge when the stick points nearly parallel to it (Ghost of Tsushima). Some games auto-jump at ledges (Zelda: Ocarina of Time, Kingdom Hearts II).
- Stitching: test ledge feel in playtests and choose the rule that fits; match the original game's rule.
- Check: Does ledge behavior match the original game and avoid accidental falls?
![Ghost of Tsushima: stick direction vs adjusted movement direction along a ledge](images/012_s01677.jpg)
![Ocarina of Time: automatic jump at a ledge](images/012_s01692.jpg)

## D09: Maps Are Game Screens, Too
Source: video 013, 00:09 to 02:29.

**D09.1 Do not make the player watch the mini-map instead of the world.**
- Why: in big 3D games he often ends up staring at the corner map instead of the beautiful scene, which is a waste. Opening and closing a full-screen map constantly is also frustrating (Subnautica's 3D verticality is hard to show).
- Planning: decide how the player navigates and make sure the main view carries most of the information.
- Check: Can the player navigate mostly by looking at the game world rather than the mini-map?

**D09.2 Consider a see-through map over the play screen, with a button to show only the map.**
- Why: the Mystery Dungeon series (Shiren the Wanderer) shows a translucent map over the whole screen so you can play while reading it, and one button hides the gameplay to show only the map.
- Planning: for dungeon or maze games, plan an overlay map option.
- Check: (dungeon/maze games) Can the map be read while still playing?
![Shiren the Wanderer: translucent map over the game screen](images/013_s00082.jpg)

**D09.3 Put guidance in the world: track markers, overlays and terrain that leads the eye.**
- Why: Forza's on-track guidance shows how tight a corner is without the map; Hogwarts Legacy overlays guidance on the screen; terrain can be shaped to steer players around corners and into interesting areas. Think about where players look and what they will be thinking.
- Planning: level layouts note where the player's eye is led; racing tracks get corner markers.
- Stitching: add in-world guides (arrows, paths, landmarks) at turns and goals.
- Check: Do in-world cues show the way at turns and goals?
![Forza Horizon: corner guidance on the track](images/013_s00110.jpg)

## D10: Unexpected Results
Source: video 013, 02:30 to 06:30.

**D10.1 Never tie game speed to processing speed.**
- Why: in Meteos the game sped up when processing was optimized near release, because game speed followed processing speed; this made the game harder than he tuned it. In Mushiking the Mushi got hungry faster on the real device than on the dev board. Smash Ultimate's CPUs felt too hard at launch, possibly for a similar reason.
- Planning: all timers, hunger, spawn rates and difficulty run on a fixed game timestep, not frame or CPU speed.
- Stitching: run gameplay on a fixed tick; never use frame count as time unless the frame rate is locked.
- Check: Does gameplay speed stay the same when the frame rate changes?
![Meteos: faster processing raised the difficulty curve](images/013_s00215.jpg)

**D10.2 Tune on the real target and re-check balance after any late performance change.**
- Why: the final hardware behaved differently from the tuning setup each time; testing on real hardware late is what catches it.
- Stitching: after optimisation passes, replay the difficulty checkpoints on the target build.
- Check: Was difficulty re-tested on the final build after the last performance change?

**D10.3 Expect surprises; there is no checklist that catches them all.**
- Why: computers can produce unexpected results; even good outcomes may be close to failure.
- Scope: team/process (not scored).

## D11: Flick Input
Source: video 013, 06:35 to 08:55.

**D11.1 Use stick speed (a flick) as an input, not just direction and tilt.**
- Why: he looked at the time it takes a stick to reach its edge, not only its direction. A quick flick dashes or does a smash attack in one motion, replacing the old double-tap or "hold B to run". It gives the controls physicality and is a defining feature of Smash.
- Planning: if the original uses flick inputs (dash, smash, dodge), plan them as their own input.
- Stitching: detect a flick as "stick went from near center to edge within a few frames"; expose the sensitivity.
- Check: (if the original uses it) Does a quick stick flick reliably trigger dash/smash, separate from a slow tilt?

**D11.2 Map analog tilt to walk speed so players feel and understand the controls.**
- Why: in Smash, slight tilt = slowest walk, more tilt = faster walk, flick = dash then run. Downside: accidental dashes, so let players adjust flick sensitivity.
- Stitching: walk speed proportional to tilt; flick threshold as a setting.
- Check: Does partial stick tilt give a slower walk than full tilt?
![Smash Ultimate: tilt amount sets walk speed](images/013_s00464.jpg)

**D11.3 Use new hardware features only where they fit the game.**
- Why: Kid Icarus: Uprising uses flicks for dash and dodge, which suits its risk-and-reward of drawing in attacks and keeps controls simple. But Brawl did not try to use every possible Wii Nunchuk or pointer function.
- Planning: for PS1 versions, map the original's controls to the fixed key set; do not add features just because the input allows them.
- Check: Is every control in the plan there because the game needs it?

## D12: Teaching Players How to Play
Source: video 013, 08:57 to 11:12.

**D12.1 Teach by letting players play, not by text walls or a separate training room.**
- Why: long instruction text is the worst approach; a lifeless training area is better but still makes players think "get on with it". Players should learn while playing the real game.
- Planning: the first level teaches each core control in context, one at a time.
- Check: Does the opening teach the controls during real play, without long text or a separate tutorial room?

**D12.2 For simple controls, place short prompts along the opening path.**
- Why: GetsuFumaDen: Undying Moon posts text along the first stage path so players read it then do it. This works for simple controls but not every genre.
- Stitching: prompt triggers placed in level 1 next to the obstacle that needs that move.
- Check: Is each prompt placed right where the player needs that action?

**D12.3 Design a hands-on challenge that teaches each character's controls.**
- Why: Break the Targets! in the first Smash was built to teach each fighter's moves, which is why each character had a different layout. His biggest regret on Ultimate is cutting a hands-on teaching mode. He feels strongly that players must understand the controls, without feeling restricted.
- Planning: if the original has a training or target mode, keep it; otherwise teach through level 1.
- Check: Is there a playable way to learn each character's moves?

## D13: Randomness Spices Games Up
Source: video 013, 11:15 to 15:04.

**D13.1 Use randomness to keep repeated play fresh and to demand adaptable strategy.**
- Why: games repeat the same content; randomness makes each run play out differently and asks players to handle varied situations, which adds to strategy rather than removing it (Mario Kart 8 item odds).
- Planning: list which elements vary run to run (items, spawns, drops) and which are fixed.
- Check: Does repeated play of the same level produce noticeably different situations?

**D13.2 Do not let luck alone decide the outcome; players must feel responsible for failure.**
- Why: randomness is not fair; losing only through bad luck is hard to accept. "Luck" stats (since Wizardry, 1981) soften this but are often ignored. Keep randomness out of strict competitions and sports. Smash removed randomness from some moves (Peach's smash can now be chosen with up/down) but kept it where skill still matters (Hero's random command list still needs skill to use).
- Planning: for every random element, note what skill still affects the result.
- Check: Is every random element one the player can still influence with skill?

**D13.3 Use randomness to close skill gaps in party play.**
- Why: Smash items still carry lots of randomness so anyone can come back; good players still use items better.
- Check: (party games) Do random items give weaker players a real chance?

**D13.4 Seed random numbers from something players cannot control.**
- Why: computers are not truly random; players may reset or act in set ways to force results. Mix in an indefinite value such as the system clock.
- Stitching: seed the RNG from time at start-up (keep a fixed seed only for tests and replays).
- Check: Do random results differ between runs, so they cannot be forced by resetting?

## D14: Handicap Systems
Source: video 013, 15:07 to 18:40.

**D14.1 In casual competitive games, help trailing players catch up.**
- Why: a match is most fun when anyone can win; if the best player wins every time, it is not fun. Most racers give speed boosts to trailing players; Mario Kart also uses items to level the field. Not fair, but a must for casual games played at home.
- Planning: decide whether the game is casual (rubber-banding allowed) or skill-based; copy the original's catch-up rules exactly.
- Stitching: catch-up hooks read race position or score; the AI opponents follow the same rules.
- Check: (casual games) Does a trailing player get some help to catch up?

**D14.2 In skill-based games, keep handicaps light and global, and push chaos into optional content.**
- Why: Smash does not raise attack power or reduce knockback for trailing players. Its only global handicap: the leader has a harder time getting the Smash Ball, and the Final Smash Meter charges faster for the losing player. Items, stages and Final Smashes supply the chaos and are optional.
- Planning: list handicaps and whether each can be turned off.
- Check: Are handicaps small, clearly defined and optional where skill matters?
![Smash: the leader finds it harder to get the Smash Ball](images/013_s01017.jpg)

**D14.3 Offer an automatic handicap option based on past results.**
- Why: Smash has an Auto damage handicap: the last round's winner starts with damage that grows with consecutive wins. Human handicapping (letting a child get the Smash Ball) is the most effective handicap of all, and local play lets people settle house rules.
- Planning: optional setting for local versus modes (here: versus AI difficulty).
- Check: Is there an option that eases the game for whoever keeps losing?
![Smash: automatic damage handicap setting](images/013_s01110.jpg)

## D15: Average and Mediocre Are the Same Thing
Source: video 013, 18:42 to 22:14.

**D15.1 Balance by amplifying weaknesses to offset strengths, not by flattening everyone to average.**
- Why: balancing purely on strength trims advantages and patches weaknesses until every character is average, and average is mediocre. Mario vs. Mario has no balance problems but is no fun. Distinct sides create far more varied push and pull. Without individuality, a big roster is pointless.
- Planning: each character, weapon or vehicle gets a clear strength and a matching clear weakness.
- Stitching: when tuning, if something is too strong, increase its weakness before cutting its strength.
- Check: Does every playable option have a clear strength and a clear weakness?

**D15.2 Distinct characters can still be balanced.**
- Why: Smash Ultimate's worldwide online win rates for all 87 fighters fall between 47.18% and 51.43%, so any fighter can win. Win rates are not everything; how each fighter feels matters most.
- Check: Can every playable option win in fair play (no option far below the rest)?
![Smash Ultimate win rates: 47.18% to 51.43%](images/013_s01315.jpg)

## D16: Online Updates
Source: video 013, 22:17 to 26:10.

**D16.1 Ship the game in its best possible state; patches cannot win back players who quit.**
- Why: modern games are hugely complex, developers barely get to play the final build (each fix restarts checking), and the market finds 1-in-1000 bugs testers miss. Updates help, and balance or quality-of-life updates are a free bonus, but if players have given up, no patch matters.
- Planning: plan time to play the finished build end to end before calling it done.
- Check: Was the finished build played through end to end before release?

**D16.2 Fix crash bugs first; treat balance tweaks and new features as extras.**
- Why: fatal bugs must be fixed; balance changes and new features are a bonus that ties up key staff.
- Scope: team/process (not scored).

## D17: Speedy Screen Transitions
Source: video 013, 26:13 to 28:48.

**D17.1 Make screen transitions quick; it is almost impossible to make them too fast.**
- Why: slow fades and long black screens take control away and waste the player's time. Removing transitions entirely is jarring, but they should be hasty.
- Planning: give each transition (fade, wipe, door, level change) a short duration in the plan.
- Stitching: fades of a fraction of a second; no extra black hold.
- Check: Are all screen transitions short, with no long black screens?

**D17.2 When a transition hides loading, make it part of the game.**
- Why: Resident Evil's door animations hid loading and also built fear; doors opened slower if zombies were behind them.
- Stitching: if PS1-style loading needs cover, use an in-world animation that fits the theme.
- Check: Do load-covering transitions fit the game's theme?
![Resident Evil doors: slow vs fast loading](images/013_s01640.jpg)

**D17.3 Use transitions that help the player understand the map.**
- Why: The Legend of Zelda's edge-of-screen scrolling works with a fixed camera and shows how screens connect. Today it could be smoother and faster.
- Stitching: for flip-screen games, scroll between rooms quickly rather than cutting to black.
- Check: (flip-screen games) Does the room change show how the rooms connect?
![The Legend of Zelda: screen-edge scrolling](images/013_s01652.jpg)

**D17.4 Theme your wipes to the game, at an acceptable speed.**
- Why: wipes are usually plain fades, but themed wipes (Super Mario Party clouds, Persona 5 paper tear, Super Mario World's key exit, Smash Ultimate's random victory wipes) add flavour and sense of place.
- Check: Do wipes match the game's theme while staying fast?

## D18: What Happens When You Shift the Center of Gravity?
Source: video 013, 28:49 to 31:28.

**D18.1 Add a small wobble to straight, mechanical motion.**
- Why: the Kirby cannon Shotzo fires "wobbly cannonballs": the sprite shifts through a six-frame loop (up, right-up, right-down, down, left-down, left-up) as it flies. A straight cannonball looks dull; the wobbly one feels completely different.
- Stitching: add a small looping position offset to projectiles and moving props.
- Check: Do projectiles and moving objects have some wobble or character, not just straight motion?
![Wobbly cannonball offset sequence (one step)](images/013_s01776.jpg)
![Wobbly vs straight cannonball](images/013_s01785.jpg)

**D18.2 Rotate spinning objects around an off-center axis.**
- Why: Smash Ultimate's thrown bomb spins around a point slightly off its center, so it looks a little erratic and organic. Pyra's Blazing End sword first spun around the grip; shifting the axis gave it much better expression.
- Stitching: set the pivot of spinning props and thrown weapons slightly off their geometric center.
- Check: Do spinning thrown objects rotate around an off-center pivot?
![Bomb throw with an off-center spin axis](images/013_s01813.jpg)
![Pyra's Blazing End: requested fix to the rotation axis](images/013_s01838.jpg)

**D18.3 Do not settle for the software's default straight lines and perfect circles.**
- Why: animation means putting a soul into something unmoving; game-design defaults lead to bland motion. Anything works if it feels right.
- Check: Has default linear or centered motion been replaced with motion that has personality?

## Fun-score checklist
1. D01.1 Does the game briefly freeze on hits, player death and boss defeat?
2. D01.2 Can a first-time player always tell what hit them and where?
3. D01.3 Do the biggest moments use more than one effect (stop, shake, slow motion) together?
4. D02.1 Does each controllable character have a deliberate, noticeable control feel?
5. D02.2 If you swap characters, does the control feel change noticeably?
6. D02.3 Is the stick dead zone set so small accidental tilts do nothing but light deliberate tilts register?
7. D03.1 Are jump arc values (start velocity, gravity, max fall speed, air control) parameters that can be tuned?
8. D03.2 Does the jump match the original game's arc (rise/fall speed, hold-for-height, air steering)?
9. D03.3 Do slam-type moves come down faster than they go up?
10. D03.4 Where jump and an upward attack share an input, can the player reliably do both?
11. D03.5 (if used) Does the jump leave the ground fast enough to escape late?
12. D03.6 Were the jump values chosen for this game rather than copied from a default template?
13. D04.1 During hit stop, does the victim visibly shake more than the attacker?
14. D04.2 Is hit stop shake applied to the visual model only, with collision boxes unmoved?
15. D04.3 Does grounded hit stop shake only horizontally, and aerial hit stop shake in all directions?
16. D04.4 Does hit stop shake shrink to nothing by the end of the stop?
17. D04.5 Do stronger or "sweet spot" hits freeze noticeably longer than weak hits?
18. D04.6 Does the victim blend into the hurt pose over a few frames rather than snap?
19. D04.7 (blade attacks) Does the attacker's weapon keep moving slightly during hit stop?
20. D04.8 Does hit shake still read clearly when the camera is zoomed out?
21. D05.1 When the player jumps, does the character visibly rise on screen?
22. D05.2 Does fast or sideways movement move the character away from screen center for a moment?
23. D05.3 Does the camera show more space in the direction the player is heading (where the genre needs it)?
24. D06.1 Is the player in control for nearly all of the session, with no needless waits?
25. D06.2 Do unavoidable waits look intentional rather than like stalls?
26. D06.3 Are cutscenes short and each there for a reason?
27. D07.1 Does the plan give all movement speeds in one stated unit with a stated world scale?
28. D07.2 Do speeds feel right relative to the character's size?
29. D07.3 Do the feet match the ground speed (or is a deliberate bound/slide used)?
30. D08.1 Does the plan define ledge behavior per action rather than "always falls"?
31. D08.2 Do stepping attacks stop at ledges instead of dropping the player?
32. D08.3 Does each action follow a defined ledge rule (stop, go over, or go over above a speed)?
33. D08.4 Does ledge behavior match the original game and avoid accidental falls?
34. D09.1 Can the player navigate mostly by looking at the game world rather than the mini-map?
35. D09.2 (dungeon/maze games) Can the map be read while still playing?
36. D09.3 Do in-world cues show the way at turns and goals?
37. D10.1 Does gameplay speed stay the same when the frame rate changes?
38. D10.2 Was difficulty re-tested on the final build after the last performance change?
39. D11.1 (if the original uses it) Does a quick stick flick reliably trigger dash/smash, separate from a slow tilt?
40. D11.2 Does partial stick tilt give a slower walk than full tilt?
41. D11.3 Is every control in the plan there because the game needs it?
42. D12.1 Does the opening teach the controls during real play, without long text or a separate tutorial room?
43. D12.2 Is each prompt placed right where the player needs that action?
44. D12.3 Is there a playable way to learn each character's moves?
45. D13.1 Does repeated play of the same level produce noticeably different situations?
46. D13.2 Is every random element one the player can still influence with skill?
47. D13.3 (party games) Do random items give weaker players a real chance?
48. D13.4 Do random results differ between runs, so they cannot be forced by resetting?
49. D14.1 (casual games) Does a trailing player get some help to catch up?
50. D14.2 Are handicaps small, clearly defined and optional where skill matters?
51. D14.3 Is there an option that eases the game for whoever keeps losing?
52. D15.1 Does every playable option have a clear strength and a clear weakness?
53. D15.2 Can every playable option win in fair play (no option far below the rest)?
54. D16.1 Was the finished build played through end to end before release?
55. D17.1 Are all screen transitions short, with no long black screens?
56. D17.2 Do load-covering transitions fit the game's theme?
57. D17.3 (flip-screen games) Does the room change show how the rooms connect?
58. D17.4 Do wipes match the game's theme while staying fast?
59. D18.1 Do projectiles and moving objects have some wobble or character, not just straight motion?
60. D18.2 Do spinning thrown objects rotate around an off-center pivot?
61. D18.3 Has default linear or centered motion been replaced with motion that has personality?
