# G: Animation

Source videos: 019 (G01 to G09), 020 (G10 to G18).
This category is about character movement in action games. An attack is standby, lead-in, attack, follow-through; the lead-in snaps to a big pose on the first frame so the input is felt, the hit pose is held by hit stop and must be a strong readable silhouette, and the long follow-through sells the weight before cancel frames return control. Animation should go past what feels like enough ("too much is just right"), because CG and small on-screen characters lose information. Interpolation and blending are useful but slow things down, so key poses are reached fast. Practical rules cover damage poses, faces, mirrored animation, finger grips, keeping hitboxes in mind, joint limits and two-axis rotation. Frame counts below are at 60 frames per second (Smash Bros.).

## G01: Assigning Animations
Source: video 019, 00:40 to 04:42.

**G01.1 Write an animation list: every animation, its length and the frame the attack starts.**
- Why: it is the first communication to animators. Timings are picked at this stage with the game's push and pull in mind. Loops (idle, walk) get "Loop" or "Any".
- Planning: the game plan has an animation table per character: name, total frames, attack start frame, attack end frame, cancel frame, or Loop/Any. Example on screen: "Attack Start: Frame 16, Attack End: Frame 52" for Inkling's side smash.
- Stitching: animation length and hit frames in code are taken from this table, not guessed.
- Check: Does every character have an animation list with total frames and attack start/end frames for every move?
![Animation list with timing columns](images/019_s00071.jpg)
![Side smash timing note](images/019_s00076.jpg)

**G01.2 Give each key pose as a picture: pose a figure, photograph it, cut it out, raise contrast, and put it on a spec sheet with a text description.**
- Why: a picture of idle, movement and attack poses makes the move clear. About 70 to 80 pages of these per fighter. For moves from an original game, a screenshot of the original is used; for non-humanoid characters, text only.
- Planning: each move in the plan has a pose reference image (posed mannequin, original-game screenshot, or sketch) plus one line describing the motion.
- Check: Does every key move have a pose reference image plus a short motion description?
![Figure: photograph, cut out, contrast](images/019_s00111.jpg)
![Spec sheet](images/019_s00114.jpg)

**G01.3 Expect animators to fill the gaps; the reference is only the first step.**
- Why: figures cannot move like a model, so animators must work out the in-betweens and details. Direct all animators together so lessons are shared.
- Scope: team/process (not scored)

## G02: Too Much is Just Right
Source: video 019, 04:51 to 07:36.

**G02.1 Push attack poses past what feels like enough.**
- Why: on a small screen there is almost never "too far"; the usual problem is "not nearly far enough". Kazuya's spin kick twists until the rig is near breaking, and that is good. If you think it's OK, you can go further. Virtua Fighter even turned upper and lower body opposite ways; staying physically possible is not always best.
- Planning: animation briefs ask for exaggerated key poses (big twists, extended reach), not realistic ones.
- Stitching: do not "fix" a model that looks warped in a paused frame if it reads well in motion; correcting it kills the energy.
- Check: Are attack key poses clearly exaggerated (big twist, full extension) rather than realistic and modest?
![Uppercut: not enough](images/019_s00341.jpg)
![Uppercut: more like it](images/019_s00345.jpg)
![Upper and lower body facing opposite ways](images/019_s00414.jpg)

**G02.2 Overshoot then settle: go past the natural limit for one frame, then pull back.**
- Why: works even in simple linear animation. Kirby's Adventure Needle ability: frame 3 goes a little too far, frame 4 pulls back.
- Check: Do expanding or striking motions overshoot their final pose briefly before settling?
![Needle: frame 3 overshoots, frame 4 settles](images/019_s00449.jpg)

**G02.3 Rig for flexibility (e.g. shoulders that move forward and back).**
- Why: early Smash rigs fixed the arms to the torso; only the angle could change, which limited animation.
- Check: Can the character rigs move shoulders/clavicles, not only rotate the arms?

## G03: Breaking Down Attack Animations
Source: video 019, 07:45 to 11:08.

**G03.1 Build every attack from four parts: standby, lead-in, attack, follow-through.**
- Why: the standby is where all others start and must be fixed first and not changed (one ground standby, one aerial standby). The lead-in (anticipation/windup) jumps to a big pose on its first frame. The attack is the key pose when the hit can register, held by hit stop. The follow-through is the uncontrollable opening after the hit, kept very distinct from standby and held as long as possible.
- Planning: every move in the plan states the four parts. He specifies four facts per animation: standby pose, attack pose, attack start frame, total frames (or time until cancel); lead-in and follow-through then fill the gaps.
- Check: Does every attack have a distinct lead-in, attack pose and follow-through, all built from a fixed standby?
![Standby, lead-in, attack, follow-through](images/019_s00482.jpg)
![Ground standby and aerial standby](images/019_s00494.jpg)
![The four parts and total frames](images/019_s00644.jpg)

**G03.2 Make the lead-in snap to a big pose on its very first frame.**
- Why: a smooth blend from standby takes too long. Jumping straight to a big pose tells the player at once their input worked, and tells the opponent to dodge.
- Check: Does every attack show a large pose change on the first frame after input?

**G03.3 Use hit stop on contact so the attack pose is firm and readable.**
- Check: Does the game freeze both characters briefly on hit so the attack pose is seen?

**G03.4 Hold the follow-through and add cancel frames before it ends.**
- Why: cancel frames let the player move, jump or attack again before returning to standby; "a little elbow room". Before cancel frames (up to Melee) control only came back at standby, which felt heavy and rigid.
- Stitching: each move has a cancel frame after which any new input interrupts the follow-through (with a short blend, see G14).
- Check: Does every attack have cancel frames that return control before the animation fully ends?
![Cancel frames](images/019_s00589.jpg)

## G04: Making Lead-ins Instant and Impactful
Source: video 019, 11:17 to 13:31.

**G04.1 Change the pose drastically between frame 0 and frame 1.**
- Why: in Smash responsiveness is key. Interpolating from standby avoids a skip but delays feedback. Lag from the network or TV cannot be removed, but the player can still see at once that the input was received. Charged smash attacks hold and shake on the lead-in pose.
- Check: Is the frame after input already a clearly different, big pose?
![Frame 0 to frame 1: big change](images/019_s00724.jpg)

**G04.2 A lead-in is optional; weigh responsiveness against impact.**
- Why: Zero Suit Samus's neutral attack hits one frame after input; Final Fight's jab is instant. But a windup helps hide online lag, and without a big windup attacks can lack impact.
- Check: Is each move's lead-in length a deliberate choice (fast jabs short, heavy moves with a visible windup)?
![Attack on frame 1, no lead-in](images/019_s00765.jpg)

## G05: Attack Poses
Source: video 019, 13:41 to 16:29.

**G05.1 Make the hit pose (the hit-stop frame) the most memorable pose of the move.**
- Why: attack animations affect fun more than any others, and the pose frozen by hit stop is what players remember. He includes it in almost every reference photo.
- Check: Is the frozen hit-stop frame of each attack a strong, deliberate pose?

**G05.2 Pose rules for hits: exaggerate; keep attacks centred on the play plane; avoid symmetry; twist rather than bend sideways; start hit stop once the sword has swung out; look good from left and right; cut a clear silhouette with all four limbs visible.**
- Why: exaggeration reads from far away; attacks that stray toward or away from the camera may not register; symmetric poses look dull unless comic; a twisted torso is more interesting than a side bend; hit stop too early in a sword swing loses the hit feeling; a side-view game lives on profile silhouettes.
- Stitching: when wiring hit stop, check the frozen frame: weapon fully out, limbs separate, silhouette clear.
- Check: In the hit-stop frame, is the pose asymmetric, twisted, centred on the play plane, with weapon swung out and all limbs readable in silhouette?
![Keep attacks centred (view from above)](images/019_s00878.jpg)
![Asymmetry](images/019_s00887.jpg)
![Avoid simply bending the torso sideways](images/019_s00901.jpg)
![Hit stop with sword swung out](images/019_s00910.jpg)
![Hit stop too early loses the hit feeling](images/019_s00916.jpg)
![Distinct silhouette](images/019_s00932.jpg)

**G05.3 A small silhouette change can transform a pose.**
- Check: Has each key pose been reviewed as a silhouette and adjusted?
![Pyra: before feedback](images/019_s00964.jpg)
![Pyra: after feedback](images/019_s00969.jpg)

## G06: Follow-Throughs Make the Impact
Source: video 019, 16:38 to 20:45.

**G06.1 Keep the time before the hit short and the time after it long.**
- Why: the follow-through (recovery) fills most of the screen time. Strong attacks need proportionally long vulnerability, or the push and pull feels unrefined. Standard attacks finish in under a second (60 frames); even smash attacks almost never pass one second. The hit registers about a quarter to a third of the way in, fast ones about a fifth.
- Planning: the move table keeps attack start at about 1/5 to 1/3 of total frames, total under 60 frames for normal attacks; stronger moves have longer recovery.
- Check: For each attack, does the hit come within the first third and the recovery scale with the move's strength?
- Examples shown in Smash (frame 0 = input; attack registers; recovery ends):

| Fighter | Attack registers | Recovery ends |
|---|---|---|
| Mario | 15 | 48 |
| Marth | 8 | 34 |
| Ike | 31 | 84 |
| Rosalina & Luma | 7 | 38 |
| Donkey Kong | 22 | 55 |
| Diddy Kong | 6 | 30 |
| Inkling | 8 | 35 |
| R.O.B. | 15 | 55 |
| Toon Link | 11 | 43 |
| Mii Gunner | 8 | 41 |
| Villager | 9 | 50 |
| Little Mac | 10 | 43 |
| Palutena | 18 | 64 |

(Ike, Rosalina and Diddy names read from the frames; the subtitle headings mislabel them.) Some attacks stay active for several frames; "recovery ends" is where cancel frames begin.
![Mario: registers frame 15, recovery ends frame 48](images/019_s01089.jpg)
![Ike: registers 31, ends 84](images/019_s01102.jpg)
![Donkey Kong: registers 22, ends 55](images/019_s01112.jpg)
![Palutena: registers 18, ends 64](images/019_s01154.jpg)

**G06.2 Do not just interpolate back to standby; use the follow-through to show the weight of the attack.**
- Why: the hit is over in a fraction of a second, so the follow-through must tell what happened. Keep it going as long as possible, with big movement, expressive to the end.
- Check: Does each follow-through have its own big, weighty motion rather than a plain blend back to standby?
![Don't just interpolate](images/019_s01199.jpg)

**G06.3 Place cancel frames where players expect to get control back.**
- Check: Do cancel frames start at a point that feels natural to the player (not too early, not too late)?

## G07: Exaggerate to Make up for Information Loss
Source: video 019, 20:55 to 23:11.

**G07.1 Exaggerate performances because CG characters lose the information real people give.**
- Why: film director Kinji Fukasaku, directing Clock Tower 3 (2002), said polygon characters lose much of a real human's range, so performances must be big. Motion capture cannot be dropped in raw; going big generally looks best.
- Planning: cutscene and gameplay animation briefs ask for larger-than-life acting; mocap or reference is pushed further.
- Check: Are cutscene and gameplay performances visibly bigger than real life?

**G07.2 The smaller the character on screen, the bigger the animation must be.**
- Why: what works up close looks far too understated when the character is small or distant. A sword swing that is "just a sword swing" falls short.
- Check: Do animations still read clearly at the character's normal on-screen size?
![Far-away character: too understated](images/019_s01343.jpg)

## G08: Posing Suggestions
Source: video 019, 23:20 to 26:17.

**G08.1 Pose characters with these figure tips: no symmetry, not facing straight on, chin down, head angled, torso/hips/legs on different lines (S curve), show cloth flowing, shoulders squared and slightly raised, arms at different angles and bent for silhouette but near the torso, wrists bent slightly forward, centre of gravity off-centre, feet angled out and at different distances from camera, wings with physical presence.**
- Why: a figure stood straight is dull; the same figure posed this way looks dashing. There is no formula; it is about what looks good, and handling a physical figure trains the eye.
- Planning: idle, select-screen and victory poses for each character are checked against this list.
- Check: Do idle and showcase poses avoid symmetry and use an S curve, bent wrists and off-centre weight?
![Pre-posing vs post-posing](images/019_s01459.jpg)
![S curve](images/019_s01484.jpg)
![Wrists not straight extensions of the arms](images/019_s01512.jpg)

## G09: Squashing and Scaling
Source: video 019, 26:26 to 29:04.

**G09.1 Use scaling (squash and stretch) to give objects life, keeping mass constant.**
- Why: rotation and translation are common, scaling is underused, yet a bouncing ball with squash feels like you could touch it. Squash vertically, stretch horizontally to match. Kirby squashes on crouch and landing since the Game Boy era.
- Stitching: landings, jumps and impacts apply squash/stretch with volume preserved.
- Check: Do bouncy or soft objects squash and stretch on impact while keeping volume?
![Bouncing ball with squash](images/019_s01643.jpg)
![Squash down, stretch out](images/019_s01669.jpg)

**G09.2 Squash with shape, not just scale: keep volume at the sides like an oval track.**
- Why: a plain vertical scale makes a dull oval and loses presence; he asked for Kirby's squash to follow the pixel art, with straight sides and rounded ends like an oval race track (possibly via blend shapes).
- Check: Do squashed characters keep their bulk at the sides rather than becoming a thin ellipse?
![Oval-track squash](images/019_s01698.jpg)

**G09.3 Scale body parts for emphasis too (Mario's fist grows on a punch).**
- Why: he notes this is exaggeration rather than squash and stretch, but the same scaling tool.
- Check: Are key striking parts enlarged during hits where it adds punch?

## G10: Damage Animations
Source: video 020, 00:15 to 04:15.

**G10.1 Make the damage pose extreme and nothing like standby.**
- Why: the first damage frame is held by hit stop, so it must express pain; an extreme pose reads from far away.
- Check: Is each character's damage pose clearly different from its standby at a glance?
![Standby vs damage pose](images/020_s00055.jpg)

**G10.2 Blend quickly (a few frames) from the pose at impact into the damage pose, rather than snapping.**
- Why: on screen the transition runs from frame 1 to frame 3 into the first damage frame: "just a quick segue".
- Stitching: on hit, interpolate about 3 frames from the current pose to damage frame 1.
- Check: Does the hit transition reach the damage pose within about 3 frames?
![Frame 1 of the transition](images/020_s00069.jpg)
![Frame 3: damage pose reached](images/020_s00071.jpg)

**G10.3 Keep the root (top node) in place when the stance changes, so hits do not push targets out of combos.**
- Why: a damage stance moved Marth's model backwards so the rest of a combo missed; the cause was the top node position.
- Check: Does entering a damage pose keep the character's root position, so combos connect?

**G10.4 Choose damage reactions by hit height and strength.**
- Why: Smash picks high, middle or low by the impact point, times small, medium or large on the ground: nine reactions; knockback has its own set. Non-humanoid and weapon-holding characters cannot share animations, so each fighter adds a lot of work.
- Planning: list the reaction set per character (height x strength, plus knockback).
- Check: Do hit reactions vary by where and how hard the hit lands?
![High, mid, low](images/020_s00140.jpg)
![Nine reactions: height x small/medium/large](images/020_s00152.jpg)

**G10.5 Break symmetry and twist the body in damage and knockback so limbs read.**
- Check: In knockback, is the body twisted so arms and legs read clearly in silhouette?
![Twisted knockback silhouette](images/020_s00214.jpg)

## G11: The Perils of Interpolation
Source: video 020, 04:24 to 08:32.

**G11.1 Reach key poses fast; spend frames on lead-in and attack, not on in-betweens.**
- Why: tool interpolation makes animations feel slow even with the original's poses and timing. A recreated 2D kick that hits on frame 8 still felt too slow; the release version also hits on frame 8 but feels snappy because it reaches the key poses quickly.
- Planning: animation briefs mark key frames and state that in-betweens are short.
- Stitching: when converting reference poses to engine animation, avoid long linear/eased blends between key poses; hold key poses and move fast between them.
- Check: Do attacks spend most frames on held lead-in and attack poses, with very short in-betweens?
![KOF '95 lead-in and attack poses](images/020_s00306.jpg)
![Pre-adjustment: frame 8 still feels slow](images/020_s00335.jpg)
![Pre-adjustment vs release](images/020_s00347.jpg)
![Lead-in, short in-between, attack](images/020_s00374.jpg)

**G11.2 Give poses more energy than the original key frames.**
- Why: Ryu's Street Fighter II uppercut has just three poses played forward then back. In Smash the arm is pulled back more, the anticipation is held relatively long, and the three original key poses appear for only one frame each, yet stay memorable when the hit lands.
- Check: When recreating a known move, are its key poses present and pushed further than the source?
![SF II: three poses](images/020_s00394.jpg)
![Smash: key poses on screen one frame each](images/020_s00439.jpg)

**G11.3 Give the follow-through its own path; never end on a copy of standby.**
- Why: Ryu's recovery takes a different trajectory from the original's reverse playback.
- Check: Does each follow-through take a path different from the lead-in played backwards?
![Different follow-through path](images/020_s00461.jpg)

**G11.4 Match speed and exaggeration to the game; not every game needs fast animation.**
- Check: Have animation speed and exaggeration been checked against the game's intended pace?

## G12: Facial Animations
Source: video 020, 08:42 to 10:51.

**G12.1 Make facial expressions bigger than feels finished.**
- Why: even small on-screen faces were animated carefully. Art submitted usually had too-small changes; Wolf's damage face was opened wider to fit a wolf's jaw. Get it done, then make it bigger. Both realistic and cartoon styles lose information in CG.
- Check: Are key expressions (damage, attack, win) strong enough to read at gameplay size?
![Wolf: pre and post retouch](images/020_s00582.jpg)

**G12.2 Detail tips: show eye white above and below in wide eyes; offset upper and lower teeth.**
- Check: Do shocked/angry faces show eye white above and below and offset teeth?
![Wide eyes show white top and bottom](images/020_s00593.jpg)

**G12.3 Respect the source: if the original has almost no face (Steve only blinks), carry emotion with body movement.**
- Check: Where faces are limited, does body motion carry the emotion?

## G13: Flipped Animation
Source: video 020, 10:54 to 13:51.

**G13.1 In side-view games, mirror characters so they face the camera whichever way they face.**
- Why: without mirroring, the character on the right faces away and we lose his expression. Street Fighter II mirrored sprites; Street Fighter IV keeps the mirroring with polygons. Smash does it since after Brawl. Kirby runs angled toward the camera so his face is always visible; in old games, run seen straight from the side hid his face half the time.
- Planning: for side-view or 2.5D games, decide per character whether the model is mirrored on turn (default yes for symmetric characters).
- Stitching: turning flips the model (scale -1 on the side axis) instead of rotating 180 degrees; poses lean slightly toward camera.
- Check: In a side view, is each character's face visible whichever way they face?
![Without mirroring, one faces away](images/020_s00742.jpg)
![Release: both face us](images/020_s00752.jpg)
![Side view vs straight-on: run angled to the camera](images/020_s00772.jpg)

**G13.2 Handle the costs of mirroring: handedness swaps, items change hands; avoid it for asymmetric or sword characters.**
- Why: a right straight punch becomes a left one; items must switch hands; characters without left-right symmetry (sword fighters) suit it poorly. Design symmetric details: Dee Jay's "MAXIMUM" pants and the Maxim Tomato's "M" read the same mirrored.
- Check: Do mirrored characters have no text or asymmetric markings that look wrong when flipped?
![MAXIMUM reads the same mirrored](images/020_s00811.jpg)

## G14: Animation Blending
Source: video 020, 14:00 to 16:53.

**G14.1 Blend from the cancelled pose into the next action, but keep blends short.**
- Why: cancelling an attack into a walk blends the two; the walk is the same, but the start pose differs. Blend strength and duration can be set, but long blends reduce rhythm and impact and can distort the model.
- Stitching: transitions on cancel use a short blend (a few frames) from the current pose.
- Check: Are transition blends short and snappy, with no visible floaty or distorted in-between?
![Idle to walk vs attack to walk](images/020_s00907.jpg)
![Keep the blend short](images/020_s00947.jpg)

**G14.2 Use richer blending (upper/lower body split, foot placement on slopes) in fully 3D games.**
- Why: shield shifting in Smash blends a circle of movement with a fixed centre stance, but blending matters more in full 3D games (separate upper and lower body, legs adjusting to terrain).
- Check: In 3D games, do characters' feet sit on slopes and can the upper body act while the legs move?

## G15: Portraying Fingers
Source: video 020, 17:02 to 19:01.

**G15.1 Grip held objects diagonally when they swing with the forearm.**
- Why: a grip at right angles to the fingers looks like an action figure. A swung object lies diagonally across the fingers.
- Check: Do swung weapons sit diagonally in the hand, not straight across it?
![Wrong grip vs diagonal grip](images/020_s01045.jpg)
![Bad example: action-figure grip](images/020_s01053.jpg)

**G15.2 Simplify fingers first when over budget: fixed hand shapes or swapped hand poses.**
- Why: fingers are complex for their size; on screens with many characters, full finger bones cost a lot. Lock them, or make several hand poses and swap them in.
- Planning: PS1-style characters use a few swappable hand shapes (open, fist, grip) instead of finger bones.
- Check: Are hands built from a small set of swappable poses, within the game's budget?
![Complex vs simplified hand](images/020_s01073.jpg)

## G16: Always Keep Attack Collision in Mind
Source: video 020, 19:10 to 21:39.

**G16.1 Make attack collision wider than the weapon so attacks land.**
- Why: with fast, coordinate-based movement, collision mapped tightly to the sword or fist makes attacks miss and stresses players.
- Stitching: hitboxes are bigger than the visible weapon, especially along the play line.
- Check: Are attack hitboxes generous compared to the visible weapon?
![Collision covers a wider area than the sword](images/020_s01178.jpg)

**G16.2 Animate attacks through the median line (the play plane) so they can hit.**
- Why: an attack that never crosses the median line struggles to land. Collision can be placed anywhere, but a big gap between visual and hitbox feels broken.
- Check: Does every attack's visual pass through the character's median line in the play plane?
![Attack missing the median line](images/020_s01203.jpg)

**G16.3 Start collision when the pose is strong; for swords, once the swing is partway through.**
- Why: the clean-hit pose is where hit stop freezes; on a finishing blow the screen stops completely. A weak pose there is no good.
- Check: Is the first active hitbox frame on a strong pose (sword already partway through its swing)?
![Hit stop happens here](images/020_s01245.jpg)
![Collision starts partway through the swing](images/020_s01268.jpg)

**G16.4 Animators must know when and where collision happens.**
- Why: animation shapes how the game feels, so everyone keeps gameplay in mind.
- Stitching: the animation and hitbox data for a move are reviewed together, with hitboxes drawn over the frames.
- Check: Has each attack's animation been reviewed with its hitboxes overlaid?

## G17: The Limitations of Skeletons
Source: video 020, 21:48 to 24:47.

**G17.1 Do not let the rig's realistic joint limits stop exaggerated poses.**
- Why: FK (forward kinematics) sets a hand by moving shoulder, elbow, wrist in order; IK (inverse kinematics) places the hand and solves the joints, which helps align limbs to the ground. Joints stop at 180 degrees, but for oomph he wants an arm to bend a little past straight. Extra joints can do it, at the cost of processing and cartoon-minded animators; it was not solved on Smash.
- Planning: if the art style is cartoony, consider rigs that allow beyond-straight bends (extra joints or scale tricks) for key poses.
- Check: Do key poses push past normal joint limits where the style allows?
![Current limit vs wanted bend](images/020_s01404.jpg)
![Push beyond the straight arm](images/020_s01408.jpg)

**G17.2 Do not let convenient tools set your limits; push beyond what seems possible.**
- Check: Has at least one signature move been pushed beyond what the default rig/tools give easily?

## G18: Rotation on Two Axes
Source: video 020, 24:56 to 28:10.

**G18.1 Rotate organic things on two axes, never one.**
- Why: a head turn on only the vertical (Y) axis looks mechanical. Look down while turning (X + Y) or tilt while turning (Z + Y). A wrist turned on one axis looks like a drill; tilt first.
- Stitching: procedural head-look and turns add a small tilt or nod on a second axis.
- Check: Do head turns, wrist turns and body turns include a second-axis tilt?
![Rotation on one axis](images/020_s01533.jpg)
![X and Y](images/020_s01555.jpg)
![Z and Y](images/020_s01564.jpg)

**G18.2 Move connected parts along with a twist (shoulder and collarbone follow the wrist).**
- Check: When a hand twists hard (e.g. revving a bike), do the shoulder and collarbone move too?

**G18.3 Offset the two axes' curves in time and add the odd counter-motion.**
- Why: the software's function curves can work, but slightly offsetting the two rotations, or adding a small counter-movement, looks more alive. The same end rotation shows different personality turning downward, upward or straight across.
- Check: Do two-axis rotations start and end at slightly different times rather than in lock-step?
![Offset curves](images/020_s01621.jpg)
![Downward, upward, sideways rotation](images/020_s01658.jpg)

**G18.4 Plan head turns with the eyes; once eyes move, the head turns less.**
- Check: Are head turns sized with eye movement in mind, not as full head rotations alone?

## Fun-score checklist
1. G01.1 Does every character have an animation list with total frames and attack start/end frames?
2. G01.2 Does every key move have a pose reference image plus a motion description?
3. G02.1 Are attack key poses clearly exaggerated rather than realistic and modest?
4. G02.2 Do striking motions overshoot their final pose briefly before settling?
5. G02.3 Can rigs move shoulders/clavicles, not only rotate the arms?
6. G03.1 Does every attack have distinct lead-in, attack and follow-through from a fixed standby?
7. G03.2 Does every attack show a large pose change on the first frame after input?
8. G03.3 Does the game freeze both characters briefly on hit (hit stop)?
9. G03.4 Does every attack have cancel frames before the animation ends?
10. G04.1 Is the frame after input already a clearly different, big pose?
11. G04.2 Is each move's lead-in length a deliberate choice?
12. G05.1 Is the hit-stop frame of each attack a strong, deliberate pose?
13. G05.2 Is the hit-stop pose asymmetric, twisted, centred on the play plane, weapon out, limbs readable?
14. G05.3 Has each key pose been reviewed and adjusted as a silhouette?
15. G06.1 Does the hit come within the first third, with recovery scaled to the move's strength?
16. G06.2 Does each follow-through have its own weighty motion rather than a plain blend to standby?
17. G06.3 Do cancel frames start where control feels natural to return?
18. G07.1 Are performances visibly bigger than real life?
19. G07.2 Do animations read at the character's normal on-screen size?
20. G08.1 Do idle and showcase poses avoid symmetry and use S curve, bent wrists, off-centre weight?
21. G09.1 Do soft or bouncy objects squash and stretch while keeping volume?
22. G09.2 Do squashed characters keep their bulk at the sides?
23. G09.3 Are striking parts enlarged during hits where it adds punch?
24. G10.1 Is each damage pose clearly different from standby?
25. G10.2 Does the hit transition reach the damage pose within about 3 frames?
26. G10.3 Does entering a damage pose keep the root in place so combos connect?
27. G10.4 Do hit reactions vary by hit height and strength?
28. G10.5 In knockback, is the body twisted so limbs read?
29. G11.1 Do attacks spend most frames on held key poses with very short in-betweens?
30. G11.2 Are recreated moves' key poses present and pushed further than the source?
31. G11.3 Does each follow-through take a path different from the lead-in reversed?
32. G11.4 Have animation speed and exaggeration been checked against the game's pace?
33. G12.1 Are key expressions strong enough to read at gameplay size?
34. G12.2 Do shocked/angry faces show eye white above and below and offset teeth?
35. G12.3 Where faces are limited, does body motion carry emotion?
36. G13.1 In side view, is each character's face visible whichever way they face?
37. G13.2 Do mirrored characters have no markings that look wrong flipped?
38. G14.1 Are transition blends short with no floaty or distorted in-between?
39. G14.2 In 3D games, do feet sit on slopes and can upper and lower body act separately?
40. G15.1 Do swung weapons sit diagonally in the hand?
41. G15.2 Are hands built from a small set of swappable poses within budget?
42. G16.1 Are attack hitboxes generous compared to the visible weapon?
43. G16.2 Does every attack pass through the median line in the play plane?
44. G16.3 Is the first active hitbox frame on a strong pose?
45. G16.4 Has each attack been reviewed with hitboxes overlaid on the animation?
46. G17.1 Do key poses push past normal joint limits where the style allows?
47. G17.2 Has at least one signature move been pushed beyond the default rig's easy range?
48. G18.1 Do head, wrist and body turns include a second-axis tilt?
49. G18.2 When a hand twists hard, do shoulder and collarbone move too?
50. G18.3 Do two-axis rotations start and end at slightly offset times?
51. G18.4 Are head turns sized with eye movement in mind?
