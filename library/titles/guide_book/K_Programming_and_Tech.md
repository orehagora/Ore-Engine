# K: Programming & Tech

Source videos: 027, 028 (episodes K01 to K09).
This category is about the technical side of making a game: how files and moves are named, how every tunable number is kept out of the code so it can be tuned quickly, how specs say which numbers are tunable, how knockback in Smash is built from a few parameters, and which developer tools (debug mode, transparency, hiding display layers) pay for themselves. Most rules here shape how a game is built and tuned rather than what the player sees, but the knockback episode (K06) and the tuning rules (K02, K03) decide directly how a game feels.

## K01: Name Files Logically
Source: video 027, 00:55 to 04:55.

**K01.1 Name every action by a fixed scheme: category first, then direction, then strength or order.**
- Why: anyone can read a name and know which move it is, and a sorted list stays grouped. Smash uses "Attack" for A-button moves and "Special" for B-button moves; direction is N (neutral), Hi (up), S (side), Lw (down); "Air" marks aerial moves; numbers give strength (Attack1 neutral, Attack3 tilt, Attack4 smash) and combo order (Attack11, Attack12, Attack13). A side smash is AttackS4, forward air is AttackAirF, up special is SpecialHi.
- Planning: the game plan lists every move/animation with a label built from one scheme (category, then air/ground, then direction, then number). Write the scheme down once at the top of the move list.
- Stitching: animation clips, hitbox data and code states for the same move share the same label, so linking a clip to a mechanic is a name match, not a guess.
- Check: does every move in the plan carry a label from one written naming scheme that sorts the moves into their groups?
- Putting the direction first (SAttack, HiAttack) or using words for strength scatters the list when sorted; he shows this as a mess.
![Smash move files sorted by name: all Attack moves group together, ordered neutral to tilt to smash](images/027_s00170.jpg)

**K01.2 Internal names may differ from player-facing names; the player-facing name follows the input order.**
- Why: the player tilts up, then presses special, so in-game it is an "Up Special", while the file is SpecialHi. The menu name should match how the move is performed.
- Planning: keep two columns in the move list: internal label and the name shown to players (in input order).
- Check: are move names shown to the player written in the order the player performs the input?

**K01.3 Keep labels short but clear, and in the team's shared language.**
- Why: a newcomer should know at a glance what a file is for. Too short is easy to type but unreadable. He warns against romanised Japanese in names because overseas staff cannot read it.
- Scope: team/process (not scored)

## K02: Making Your Game Easy to Tune
Source: video 027, 05:04 to 08:52.

**K02.1 Keep every value you might tune (power, speed, timings) out of the code, in a separate parameter table.**
- Why: code is the bones, parameters are the muscles. The same code behaves very differently when its numbers change, and getting it to "feel just right" takes many tries. If 10 is written into the code, every tweak means opening the code.
- Planning: the plan lists each mechanic's tunable numbers by name (attack power, walk speed, jump height, startup frames) as parameters, not as fixed facts in the code brief.
- Stitching: when wiring a mechanic to a character, read its numbers from that character's parameter table; never hard-code them in the linking code.
- Check: can every feel-related number in the game (speeds, damage, timings) be changed without editing code?
![Same arm (code), different muscle values (parameters)](images/027_s00385.jpg)

**K02.2 Hide parameters that are rarely changed so the important ones are easy to find.**
- Why: a single Smash attack has many parameters; hiding the rarely touched ones cuts human error and makes the key values stand out.
- Planning: mark each parameter as "main" or "rare" in the table.
- Scope: team/process (not scored)

**K02.3 Let parameters refer to each other with formulas to keep relative balance.**
- Why: you can make one move always half as strong as another, and the balance holds when the base value changes.
- Planning: where a value is defined relative to another (a weak version of a move, a slower variant), write it as a formula of the base value, not a separate number.
- Check: are variant values (weaker/faster versions of a move or enemy) defined as ratios of a base value rather than as unrelated numbers?

**K02.4 Make applying a tuning change take one step and seconds, not minutes.**
- Why: tuning is where you iterate most. In the first Smash and Melee each "conversion" took ten minutes plus a reboot, and he typed every parameter in text files himself. Since Smash for Wii U/3DS, one button in an Excel add-in pushes new values to all dev kits, so more people tune more values more deeply.
- Planning: the plan names how parameter changes reach the running game (hot reload or one command) for the build.
- Check: can a parameter change be seen in the running game in one quick step, without a long rebuild?

## K03: Put Parameters in Brackets
Source: video 027, 09:01 to 13:53.

**K03.1 In spec sheets, mark every tunable value in brackets, written as a plain-language sentence, with O standing for the number.**
- Why: the programmer knows exactly what to turn into a parameter, and anyone tuning later knows what each value means. He used to write bare names like "X-velocity", but plain sentences leave no room for misreading.
- Planning: in the game plan, each move or mechanic spec reads like "Start moving at [Special startup X-velocity is O]; at the same time slow down by [Special X-deceleration is O/F]" (F = frame). Anything in brackets becomes a parameter.
- Stitching: build the parameter list straight from the bracketed text, keeping the same wording as the parameter's name.
- Check: does every mechanic spec in the plan mark its tunable values in brackets with plain-language meaning?
![Bracket notation in a spec sheet](images/027_s00742.jpg)

**K03.2 Keep a separate list of all bracketed parameters with their current values.**
- Why: tuning becomes just editing that list. His Samus missile example lists firing angle, initial velocity, homing start, max vertical homing angle, deceleration, minimum velocity, how long it stays (in frames).
- Planning: the plan ends each character or mechanic with its parameter list (bracket text plus starting value).
- Check: does each character/mechanic have one parameter list holding every bracketed value with a starting number?
![Parameter list for Samus's missile, each value in plain words](images/027_s00769.jpg)

**K03.3 Use the workflow: spec by planner, implementation by programmer, then the planner keeps tuning to the end.**
- Why: the programmer's job ends once it works without bugs; balance tuning goes on until release, by the person who wrote the spec.
- Planning: the plan has a tuning pass after a mechanic is built, owned by the plan's author, not the coder.
- Note: the bracket method suits character-specific specs; game-wide values (general attack power) are better handled as in K02.
- Scope: team/process (not scored)

## K04: Using Tickets to Manage Tasks
Source: video 027, 14:03 to 17:09.

**K04.1 Turn every task into a ticket with one owner, a status and a due date.**
- Why: it is always clear who holds the work, nothing slips through, and a leader can see delays coming. Statuses include in progress, complete, on hold and rescinded. Bug reports are written in the ticket and routed by a section leader; tickets can be reassigned.
- Planning: each character goes through spec, model and rig, animation, programming, effects, sound, balance; each is a ticket passed down the line.
- Scope: team/process (not scored)

**K04.2 Avoid lining up dependent tasks back to back.**
- Why: an animator cannot work until the model is ready; when work runs late, the next person starts on partial work. Better to plan so downstream jobs are not waiting directly on upstream ones.
- Scope: team/process (not scored)

## K05: Family BASIC
Source: video 027, 17:18 to 29:16.

Mostly a personal history: Family BASIC (1984) turned his Famicom into a computer and is why he became a game maker. He demonstrates a six-line MOVE program and a controller-driven sprite with inertia.

**K05.1 Learn and test game feel by playing with movement code directly (for example, adding inertia) and seeing how changes alter the feel.**
- Why: toying with inertia in Family BASIC taught him how small changes alter the feel of a game, knowledge he used on Kirby's Dream Land.
- Planning: when a movement mechanic is planned, note its feel parameters (acceleration, inertia/slide, top speed) so they can be tried at several values.
- Check: does the player movement have tunable acceleration/inertia values, tried at more than one setting before being fixed?

**K05.2 Know the colour limits of the hardware style you copy, and place objects to suit them.**
- Why: Famicom palettes are shared per 16x16 area, so placing an inkwell on the ground turned the ground the wrong colour; you had to shift the object a space to keep both right.
- Planning: when copying a retro look, list its real limits (palette per area, sprite size) and place art inside them rather than breaking them by accident.
- Check: does the art follow the target look's colour and tile limits without visible clashes?
![Famicom attribute clash: the ground takes the inkwell's colours](images/027_s01598.jpg)

**K05.3 The first step to making games is to sit down and make one.**
- Scope: team/process (not scored)

## K06: Knockback in Super Smash Bros.
Source: video 028, 00:15 to 03:25.

**K06.1 When hits launch the target, scale the launch by both the attack's damage and the damage the target has already taken.**
- Why: knockback, not health loss, is the heart of Smash. More damage dealt and more damage held both mean flying further.
- Planning: for a game with launch-style hits, the hit spec lists damage and the target's accumulated damage as the two inputs to launch distance.
- Stitching: the hit reaction reads the target's current damage at the moment of the hit.
- Check: if the original game has launch knockback, does launch distance grow with both attack damage and the target's accumulated damage?
![Same hit at 0% and 100% target damage](images/028_s00050.jpg)

**K06.2 Give each attack its own launch direction (any angle), with an optional modifier that follows the attacker's movement.**
- Why: free angles allow any reaction; a modifier that follows the attacker's direction (for example, pushing down when the attacker is moving down) keeps more of an aerial combo's hits connecting.
- Planning: each attack's spec includes a launch angle, and multi-hit aerials state whether they follow the attacker's motion.
- Check: does every attack have its own launch angle, and do multi-hit moves keep the target with the attacker so all hits land?
![Launch vectors](images/028_s00061.jpg)
![Downward modifier follows the attacker's direction](images/028_s00080.jpg)

**K06.3 Let the target's weight and fall speed change the launch arc.**
- Why: with all else equal, a heavy fighter and a light fighter fly differently, which gives each character its own feel.
- Planning: each character has a weight and fall speed parameter that the knockback formula uses.
- Check: do characters of different weight fly different distances from the same hit?
![Same hit, two fighters of different weight](images/028_s00090.jpg)

**K06.4 Tune knockback separately from damage with a multiplier.**
- Why: a strong hit can push only a little and a weak hit can launch far, giving fine control of each move's role.
- Planning: each attack has a damage value and a separate knockback multiplier.
- Check: can each attack's knockback be tuned without changing its damage?
![Weak attack with big knockback next to strong attack with small knockback](images/028_s00111.jpg)

**K06.5 Give launching attacks a base (minimum) knockback, and use knockback scaling so the minimum does not make high-damage launches too big.**
- Why: at low damage the target should still visibly react to a launcher, but adding a flat minimum on top makes launches too far later; scaling flattens the curve.
- Planning: each launching attack has base knockback and knockback scaling as two parameters.
- Check: do launching attacks always cause a visible reaction at 0% damage, without launching too far at high damage?
![Base knockback with scaling flattens the curve](images/028_s00143.jpg)

**K06.6 Use fixed knockback for the early hits of a multi-hit move, and normal knockback only on the final hit.**
- Why: fixed knockback reacts the same at any damage, so the hits of a combo move (Mario's Super Jump Punch) always link; if early hits scaled with damage, later hits would miss at low or high damage.
- Planning: multi-hit moves mark which hits use fixed knockback.
- Stitching: when linking a multi-hit move's hitboxes, set every hit but the last to fixed knockback.
- Check: do all hits of each multi-hit move connect at both 0% and high damage?
![Fixed knockback: the same reaction at 0% and 100%](images/028_s00155.jpg)
![Successive hits of the Super Jump Punch use fixed knockback](images/028_s00168.jpg)

## K07: How Multiple People Work on One File
Source: video 028, 03:31 to 05:56.

**K07.1 Keep all files in a version-managed store that locks a file while someone edits it, merges clashing edits, and keeps every old version.**
- Why: large games have up to millions of files and many editors. Lock, edit, upload, unlock; if two edits clash, the tool merges them or someone fixes it by hand. Edits sometimes vanish ("reversion"), so having every past version lets you recover them.
- Scope: team/process (not scored)

## K08: Debug Mode
Source: video 028, 06:08 to 08:35.

**K08.1 Build a debug mode early with the tools the team needs to test fast (set damage, pause, free camera, turn characters).**
- Why: without features like "set all fighters to a given damage", the team wastes time on workarounds (in Smash 64 they made Fox's forward tilt deal 100%). His debug mode let him pause, turn fighters, zoom and angle the camera for screenshots.
- Planning: the plan lists the debug tools each mechanic needs to be tested (for example: set health, spawn enemy, jump to a level, pause and step frames).
- Stitching: add the debug hooks while linking each mechanic, so the stitched game can be tested at once.
- Scope: team/process (not scored)

**K08.2 A debug view that explains the game to the player can become a feature.**
- Why: Training Mode's trajectory line started as a debug tool he asked for; he worried it showed too much, but kept it because it is easy to understand.
- Planning: when a debug display (launch path, hit boxes, timing) is easy to read, consider showing it in a practice or training mode, if the original game has one.
- Check: if the game has a practice/training mode, does it show helpful readouts (such as launch paths) that make the rules easy to understand?
![Trajectory guide in Training Mode began as a debug feature](images/028_s00429.jpg)

**K08.3 Put debug controls on the same controller as gameplay (button combinations), not on a second controller.**
- Why: hunting down a second controller every time is a pain.
- Note for this repo: the owner's fixed player key set must stay free for play, so debug combos must not clash with it.
- Scope: team/process (not scored)
![Gameplay and debug controls on one controller](images/028_s00478.jpg)

**K08.4 Keep the debug mode organised and pruned; strip it from the shipped game.**
- Why: debug modes bloat easily; a tidy one has a big effect on team productivity.
- Scope: team/process (not scored)

## K09: Transparency Features
Source: video 028, 08:49 to 10:55.

**K09.1 Add a developer option to make chosen parts of a model see-through or hidden, to check animation.**
- Why: a cape hides a character's poses. Before, they scaled the cape down or removed it; making it transparent is quicker and also helps checks outside the team. Another studio disabled clothes and swaying parts for the same reason.
- Planning: models with capes, cloaks, long hair or held items get a part-hide option in the model/animation check.
- Stitching: when checking linked animations, hide covering parts to confirm the body poses are right.
- Scope: team/process (not scored)
![No transparency: the cape hides the pose](images/028_s00560.jpg)
![Transparent cape: the pose is visible](images/028_s00567.jpg)

**K09.2 Add a switch to turn each display element (each player, weapon, UI) on or off.**
- Why: he calls it a must-have; it was used often, for checks and clean screenshots.
- Scope: team/process (not scored)
![Normal view next to the same frame with player 1 hidden](images/028_s00624.jpg)

## Fun-score checklist

1. K01.1 Does every move in the plan carry a label from one written naming scheme that sorts the moves into their groups?
2. K01.2 Are move names shown to the player written in the order the player performs the input?
3. K02.1 Can every feel-related number in the game (speeds, damage, timings) be changed without editing code?
4. K02.3 Are variant values (weaker/faster versions of a move or enemy) defined as ratios of a base value rather than as unrelated numbers?
5. K02.4 Can a parameter change be seen in the running game in one quick step, without a long rebuild?
6. K03.1 Does every mechanic spec in the plan mark its tunable values in brackets with plain-language meaning?
7. K03.2 Does each character/mechanic have one parameter list holding every bracketed value with a starting number?
8. K05.1 Does the player movement have tunable acceleration/inertia values, tried at more than one setting before being fixed?
9. K05.2 Does the art follow the target look's colour and tile limits without visible clashes?
10. K06.1 If the original game has launch knockback, does launch distance grow with both attack damage and the target's accumulated damage?
11. K06.2 Does every attack have its own launch angle, and do multi-hit moves keep the target with the attacker so all hits land?
12. K06.3 Do characters of different weight fly different distances from the same hit?
13. K06.4 Can each attack's knockback be tuned without changing its damage?
14. K06.5 Do launching attacks always cause a visible reaction at 0% damage, without launching too far at high damage?
15. K06.6 Do all hits of each multi-hit move connect at both 0% and high damage?
16. K08.2 If the game has a practice/training mode, does it show helpful readouts (such as launch paths) that make the rules easy to understand?
