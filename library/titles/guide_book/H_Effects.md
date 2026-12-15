# H: Effects

Source videos: 021, 022 (Effects episodes H01 to H11).
Effects are the abstract visual flair laid over the game: hit sparks, explosions, blade trails, flashes, particles and screen shake. Sakurai's teaching boils down to four ideas. Effects must read on any background, so mix dark and crisp shapes into bright additive glows. Effects must never bury the characters the player is watching. Every effect has a structure and a lifespan (flash, blast, smoke, end) and a size that matches the world's scale. And effects are a cost: keep particles short, big, staggered and cheap. Screen shake and hit marks are treated as core game feel, not decoration; turning effects off makes a game look plain.

## H01: Make It "Pop"
Source: video 021, 00:33 to 02:31.

**H01.1 Do not rely on additive blending alone; give every effect a crisp focal shape.**
- Why: additive blending (colours added to the background, pushing towards white) gives a decent glow cheaply, but on its own it lacks impact and contrast, and it disappears on light backgrounds. Making the whole game dark to compensate still looks lacking.
- Planning: in the effect list, each major effect names its additive glow layer and at least one solid element (a hard-edged polygon shape, a star, a simple image) that is the focus of the effect. For the PS1 look, flat-shaded polygons with hard edges are ideal for this.
- Stitching: when spawning the effect, draw the solid shape on top of the additive layer, not behind it.
- Check: Does each major effect have a solid, hard-edged element as its focus, not only additive glow?
- Example: Smash Bros. Ultimate does this for all its effects to get a clean, anime-style look.
![The same effect is hard to see on a light background](images/021_s00094.jpg)

**H01.2 Mix dark elements into bright effects so they stand out on light backgrounds.**
- Why: effects tend to be too bright for the scene; dark shapes give contrast and keep them visible against sky, snow or white floors.
- Planning: for each level, note the brightest background; any effect used there needs a dark component (dark outline, black smoke wisps, dark core spikes).
- Check: Is every hit/explosion effect still clearly visible against the brightest background in the game?
![Dark spikes added to a bright effect for contrast](images/021_s00128.jpg)

**H01.3 Use opposites to make imagery stand out.**
- Why: in any design, contrasting elements (dark against light, straight lines in a curvy design) make the image read.
- Planning: when describing an effect or a character design, name the contrast it uses (light/dark, curve/straight, warm/cool).
- Check: Does each signature effect combine at least one pair of opposites (light/dark, curved/straight)?

## H02: Let Your Characters Shine
Source: video 021, 02:44 to 04:42.

**H02.1 Never let effects bury the characters.**
- Why: the player is tracking the characters; an effect that hides them hides the game.
- Planning: in 2D, give characters higher draw priority than effects. In 3D, forcing characters on top looks wrong (depth mismatch), so design the effect shape to leave the character visible instead.
- Stitching: test each big effect (special moves, auras, explosions) with the character at its centre and confirm the character's silhouette is still visible.
- Check: During the game's biggest effects, can you still see the character who caused or received them?
- Examples: Terry's Power Dunk keeps him clear inside the crown effect; the Falcon Punch flame leaves Captain Falcon partly visible; the Final Smash aura surrounds the fighter without hiding them.
![Terry stays clear inside the crown effect](images/021_s00227.jpg)

**H02.2 Shape 3D effects around the character, e.g. lower in front, taller behind.**
- Why: a ring effect that is the same height all round covers the character from the camera side.
- Planning: for ring or pillar effects around a character, make the front (camera side) part lower than the back.
- Check: Are ring/pillar effects around characters lower on the camera side?
- Example: the inner blue peaks of Chrom's Up Special are a different height front and back.
![Chrom's effect: peaks differ in height front and back](images/021_s00246.jpg)

**H02.3 Consider an outline on character models to keep them readable.**
- Why: an outline separates the character from busy effects and backgrounds.
- Planning: decide in the art plan whether characters get an outline (inverted-hull or edge line) and test it against the busiest effect.
- Check: Do characters stay readable against effects and backgrounds (outline or equivalent)?
![Outline around Mario's model](images/021_s00268.jpg)

## H03: Flash, Blast, and Smoke
Source: video 021, 04:53 to 08:05.

**H03.1 Build explosions in stages: flash, blast, smoke, conclusion.**
- Why: a single burst of fire is flat. A staged explosion reads as powerful and tells a little story.
- Planning: every explosion in the plan lists its stages:
  1. Flash: instant (a frame or so); long light rays reaching well beyond the actual blast range; mix in black elements so it shows on white; add a shockwave ring and a flare.
  2. Blast: flames leaping out from the centre, still crisp; sparks flying out that keep the momentum.
  3. Smoke: black smoke takes over while the remaining flames are drawn as waning.
  4. Conclusion: smoke lingers and fades, showing where the explosion was.
  Optional: flickering sparkles, a whole-screen flash, screen shake.
- Check: Does each explosion have a distinct flash, blast, smoke and fade-out stage?
- Example: Star Force (Tehkan, 1984) did this in only five pixel frames: flash, then smoke, then gone.
![Star Force: a five-frame explosion](images/021_s00323.jpg)
![Flash stage: light rays longer than the blast](images/021_s00357.jpg)
![Blast stage: crisp flames from the centre](images/021_s00373.jpg)
![Smoke stage: black smoke takes over](images/021_s00402.jpg)
![Conclusion: smoke shows where it happened](images/021_s00413.jpg)

**H03.2 Keep the damage window shorter than the visual blast.**
- Why: the hit registers for only part of the blast; the rest is visual follow-through.
- Planning: in the attack data, the explosion's hitbox is active for only the early part of the effect.
- Check: Is the explosion's hitbox active for less time than the visual blast lasts?

**H03.3 Let the explosion finish naturally; do not cut the smoke short.**
- Why: clearing smoke instantly is better for visibility, but a short explosion lacks impact. Showing where it happened matters.
- Check: Does the explosion's smoke play out to a visible end rather than vanishing abruptly?

**H03.4 Make separate ground and air versions of explosions where it matters.**
- Why: on the ground the blast should spread upward and the shockwave should run along the ground surface; in the air it spreads in all directions.
- Planning: list ground and air variants for bombs and explosive attacks.
- Check: Do ground explosions spread upward with a shockwave along the floor, unlike air explosions?
- Example: Young Link's bomb.
![Young Link's bomb: on ground vs in air](images/021_s00468.jpg)

**H03.5 Give each kind of explosion its own treatment.**
- Why: a slow, long-spreading smart bomb is not a quick grenade; each type needs its own look and timing.
- Check: Do different explosion types (small, large, slow-spreading) look and time differently?

## H04: Visual Effects in Slow Motion
Source: video 021, 08:14 to 19:36 (about ten minutes of Smash Ultimate effects in slow motion with backgrounds off; no narration in between).

**H04.1 Study effects frame by frame, in slow motion, on a plain background.**
- Why: effects pack a lot into an instant; careful observation is a shortcut to success. This also shows the animations clearly.
- Planning: when researching the original game, capture its main effects in slow motion (or step frames) and note their stages, colours and timing before planning ours.
- Check: Did the research phase record the original game's key effects frame by frame?

**H04.2 Fill the game with effects; without them it looks plain.**
- Why: the same scene with effects off looks bare; effects bring the game to life.
- Check: Do the core actions (hits, specials, deaths, pick-ups) each have a visible effect?
![Effects on vs effects off](images/021_s01163.jpg)

## H05: Screen Shake
Source: video 021, 19:45 to 23:13.

**H05.1 Shake the screen for big impacts, but not so much the screen becomes hard to read.**
- Why: shake is one of the best ways to convey a big impact (used since Kirby's Adventure); even a tiny amount makes attacks feel very different. Too much hurts visibility.
- Check: Do big impacts shake the screen, while the shake never makes play unreadable?
![No screen shake vs screen shake](images/021_s01374.jpg)

**H05.2 Choose how to shake: move the camera, or move the rendered image.**
- Why: moving the 3D camera means far objects barely move. Moving the finished image shakes everything clearly, including the UI, and can reveal empty space at the screen edges.
- Planning: pick one method per game. Camera shake is more common. With image shake, plan to hide the exposed edges (overscan or border).
- Check: Is the shake method chosen, and are its side effects handled (exposed edges for image shake, distance for camera shake)?
![Move the camera or move the rendered image](images/021_s01215.jpg)
![Image shake reveals empty space at the edge](images/021_s01236.jpg)

**H05.3 With camera shake, also shake the look-at (centre) point, possibly more than the camera.**
- Why: if a far-off centre point only moves a little, the shake hardly shows.
- Stitching: apply the shake offset to both the camera position and its target; scale the target's shake up when it is far away.
- Check: Does camera shake move the look-at point enough to be seen?
![Shaking the camera and the centre point](images/021_s01260.jpg)

**H05.4 Use several distinct shake patterns, not one pattern scaled.**
- Why: different strengths need different motion.
- Planning: define shake presets. Smash uses large, medium, small and extra-small: small shakes only up and down; medium adds horizontal shake; large has even more. A sustained shake (e.g. terrain rumbling) is mostly vertical and moves only a little on either axis.
- Check: Does the game have at least two shake presets with different motion (vertical-only for small, adding horizontal for big)?

**H05.5 Make the shake start strong and decay, with some randomness.**
- Why: a clean whirlpool pattern feels mechanical; a strong start that tails off with a little randomness feels nicer.
- Check: Does shake decay from strong to nothing with some randomness?

**H05.6 Scale shake to camera distance and field of view.**
- Why: a tight field of view (zoomed in) makes the same shake look huge.
- Stitching: multiply shake by a factor from camera distance/FOV; tune per stage if needed (Smash tuned Flat Zone separately).
- Check: Does shake look the same strength whether the camera is close or far?
![Close vs distant camera](images/021_s01325.jpg)

## H06: Hit Marks
Source: video 021, 23:22 to 28:01.

Hit marks are the effects shown when an attack connects (guard effects count too). Sakurai's seven criteria:

**H06.1 Make hit marks as flashy as the hit is strong.**
- Why: their purpose is clear feedback and fun; generally make them flashy. In realistic games, tone the cartoon style down (some use blood spray instead).
- Check: Do stronger hits get bigger, flashier hit marks than weak hits?

**H06.2 Keep hit marks visually balanced, not just additive glow.**
- Why: additive blending or weak contrast alone leaves the game feeling lacking (see H01).
- Check: Do hit marks include solid and dark elements as well as glow?

**H06.3 Place the hit mark where the hit actually happened.**
- Why: a hit is where attack and target hitboxes meet; if this is not computed correctly the mark appears in a strange place. Large hitboxes (zoomed-out cameras) make this harder.
- Stitching: spawn the hit mark at the overlap point of the two hitboxes, not at the attacker's or target's origin.
- Check: Does the hit mark appear at the point of contact?

**H06.4 Build hit marks from several elements.**
- Why: one effect alone looks thin. Smash adds a shockwave behind the character and an upward spray; mechanical targets also get sparks. Well-timed colour accents (red, blue, yellow, white) make them work on any background. Avoid clutter.
- Check: Is a hit mark made of more than one element (core flash plus shockwave, spray or sparks)?
![Shockwave and spray in a hit mark](images/021_s01544.jpg)
![Colour composition: red, blue, yellow, white](images/021_s01555.jpg)

**H06.5 Do not let hit marks hide the characters.**
- Why: lowering their draw priority can just leave you seeing terrain; shape and size them instead.
- Check: Can both fighters still be seen while a hit mark plays?

**H06.6 Match duration to the attack: short for rapid hits, longer for others, but resolve even long ones quickly.**
- Check: Do rapid repeated hits use short hit marks, and do all hit marks clear quickly?

**H06.7 Give hit marks contrasting brightness so they read on light and dark backgrounds.**
- Why: exclusively bright effects vanish on light backgrounds; include dark colours or a dark backdrop.
- Check: Is each hit mark clear on both the lightest and the darkest background?
![A dark backdrop added behind a hit mark](images/021_s01626.jpg)

**H06.8 Keep hit marks animating during hit stop and use that time for detail.**
- Why: in games with hit stop, the world freezes but the hit mark can keep playing; that pause is a chance to show more.
- Stitching: hit-mark animation runs on unscaled time while the fighters are frozen.
- Check: Do hit marks keep animating while hit stop freezes the characters?

**H06.9 Let effects show rules the player can act on.**
- Why: in Smash, if the hit player inputs a direction during hit stop, an effect shows the flight path they will take; their input can tweak it slightly. It is an effect born from the game's rules.
- Planning: where a mechanic has hidden state the player can influence (trajectory, timing window), consider an effect that shows it.
- Check: Where players can influence a hidden value, does an effect show it?
![Flight path shown during hit stop](images/021_s01668.jpg)

## H07: Billboards
Source: video 022, 00:15 to 02:11.

**H07.1 Use billboards (flat camera-facing quads) for intangible effects and cheap objects.**
- Why: a billboard is usually two polygons that always face the camera; 2D objects are cheap to draw and ideal for flashes of light, smoke and particles. Most particles are billboards.
- Planning: for the PS1 style, effects default to textured billboards; list which effects are billboards versus 3D meshes.
- Check: Are flashes, smoke and particles drawn as camera-facing billboards rather than heavy meshes?
- Examples: Super Mario 64's rolling iron balls are single unanimated billboard images; King Bob-omb's body is a billboard while his eyes and crown are 3D models. A Smash explosion paused and rotated shows it is flat images (plus extras such as sparks).
![King Bob-omb: billboard body, model parts](images/022_s00051.jpg)
![Smash explosion seen side-on: flat images](images/022_s00075.jpg)

**H07.2 Know the limits: billboards look odd when the camera circles them; Y-axis billboards can look too thin.**
- Why: Smash food items are billboards, so they look strange when the camera rotates around them. A Y-axis billboard (turns only around the vertical axis) can look skinny when used for effects seen from above or below.
- Stitching: use full camera-facing billboards for effects; use Y-axis billboards only for upright objects seen from roughly eye level.
- Check: Do no billboards look visibly flat or skinny from the game's normal camera angles?
![Food items are billboards; Y-axis billboards look skinny](images/022_s00110.jpg)

## H08: Blade Trails
Source: video 022, 02:19 to 06:00.

**H08.1 Give sword swings a blade trail, and extend the idea to punches and kicks.**
- Why: attacks lack oomph without them; the trail can make a big difference. Smash also gives punches and kicks a similar smear to expand their blur.
- Check: Do sword swings (and strong punches/kicks) leave a trail?

**H08.2 Build most trails as a polygon ribbon behind the blade, fading at the tail.**
- Why: like a folding fan, the sword is the leading edge and polygons are drawn behind it as it moves; the tail end is made translucent so it fades.
- Stitching: sample the blade base and tip each frame, build a quad strip from the last few samples, fade alpha towards the oldest. Because the sword moves fast, raw samples look angular, so smooth or subdivide between samples.
- Check: Is the trail a smooth curved ribbon that fades out at its tail?
![Fan-shaped trail behind the sword](images/022_s00197.jpg)

**H08.3 Adjust the swing animation so the trail is visible from the game camera.**
- Why: a trail seen edge-on is almost invisible; a plain horizontal slash often fails from the camera's angle.
- Stitching: tilt swing arcs towards the camera when linking animations to the trail.
- Check: Is each sword trail clearly visible from the default camera angle?
![Obscured vs visible slash](images/022_s00226.jpg)

**H08.4 For instant swings (done in one frame), use a single flat trail image.**
- Why: the swing ends almost at once, so a pre-drawn 2D smear is used; if it hits, hit stop holds it long enough to see.
- Check: Do one-frame swings show a pre-drawn smear image?
![A one-frame swing shown as a single flat image](images/022_s00245.jpg)

**H08.5 Give each weapon a trail that fits its character.**
- Examples: Lucina, a standard blue trail; Marth, an emphasised edge because his sword's tip is stronger; Ike, a frenzied look for a heavy sword; Young Link, rough, more strike than slash; Pit, two colours like his weapon; Shulk, an "electronic" feel; Pyra, flames on the trail; Travis's beam katana, a trail that does not fade, to show it emits light.
- Planning: each weapon in the plan lists its trail colour, shape and edge treatment.
- Check: Do different weapons have trails that reflect their weight and nature?
![Marth: emphasis on the trail's tip](images/022_s00284.jpg)

## H09: Making Effects the Right Size
Source: video 022, 06:15 to 08:06.

**H09.1 Keep the world's sense of scale in effects; avoid "candle flames".**
- Why: a flame as big as a character often looks like a candle or torch because it lacks density. This is very common.
- Planning: big fire gets more loops of flame or smaller, more detailed particles so it reads as large. Effects move fast, so they do not need fine detail; the key is to look quick and fierce. Watch texture memory.
- Check: Do large effects (fire, water, smoke) look large in scale rather than like small flames blown up?
- Example: Pyra's sword flames were submitted looking like a candle; Sakurai supplied a reference of the density he wanted; texture limits kept the final short of it.
![Submitted vs desired flame density](images/022_s00412.jpg)
![Desired appearance vs final version](images/022_s00433.jpg)

## H10: Flashing Effects
Source: video 022, 08:18 to 12:09.

**H10.1 Use flashing to emphasise impact (whole screen) and status changes (one character).**
- Why: a whole-screen flash, like screen shake, has impact because it covers a large area; a character flash signals a change to that character's state. Both are crucial. Keep flashes mild enough for modern photosensitivity rules.
- Check: Do big moments use a screen flash, and do status changes make the character flash?

**H10.2 Do not flash a character by adding white alone; keep internal contrast.**
- Why: adding one colour evenly lifts shadows and highlights equally, so the model goes flat and vanishes into a light background.
- Planning: character flashes combine light and dark: add white but also darken shadow areas (Smash Ultimate's "additive blending plus shadows"), or alternate light and dark frames (Sakurai's older games).
- Check: Is a flashing character still visible against the lightest background?
![White added evenly flattens the image](images/022_s00575.jpg)
![Kirby: flashes include a dark frame](images/022_s00598.jpg)
![Additive only: the character vanishes](images/022_s00610.jpg)
![Additive plus shadows mockup](images/022_s00616.jpg)

**H10.3 Scale flash strength with camera distance.**
- Why: up close, a strong flash covers too much of the screen; far away, it needs to be stronger to read.
- Stitching: flash intensity multiplied by a camera-distance factor.
- Check: Is a character flash readable when the camera is far, without flooding the screen up close?

**H10.4 Give each status its own flash colour or light and keep it consistent.**
- Examples: in Smash, white flashing means invulnerable (e.g. getting up); yellow means just thrown and cannot be grabbed again. Rim lighting (light from behind, outlining the body) shows some damage types and status changes such as invulnerability.
- Planning: write a table of status to flash colour; every mode uses the same table.
- Check: Does each status flash have one consistent meaning across the whole game?
![Rim lighting outlines the character](images/022_s00704.jpg)

**H10.5 Keep flashes to a brief moment, and check them on real screens.**
- Why: flashes nearly always last a single short moment; LCD response times change how they look, so test on the target display.
- Check: Are flashes brief (a moment, not sustained) and checked on a real display?

## H11: The Limitations of Particle Effects
Source: video 022, 12:23 to 16:50.

Particles are effects that scatter out in large numbers. They must look plentiful at low cost. His rules:

**H11.1 Keep particles short-lived; make up for it with speed.**
- Why: new particles must keep appearing, so old ones cannot linger.
- Check: Do particles have short lifetimes and fast motion?

**H11.2 Combine several particles into one billboard.**
- Example: the Steel Diver's bubbles are a few panels each holding several bubbles.
- Check: Are dense particle clouds made of multi-particle textures rather than one quad per particle?
![Steel Diver bubbles: panels of several bubbles](images/022_s00832.jpg)

**H11.3 Stagger spawn timing and positions.**
- Why: emitting from several objects at once multiplies the count; staggering lowers how many are on screen at once, and spreading positions avoids wasted overlap.
- Check: Are particle bursts staggered in time and position so they do not stack on top of each other?
![Staggered positions keep particles from overlapping](images/022_s00857.jpg)

**H11.4 Make particles fairly large.**
- Why: you cannot afford a mass of tiny particles, so draw each billboard large to use it well.
- Check: Are particle billboards sized large enough that few are needed?
![Large billboards for Bowser's fire](images/022_s00880.jpg)

**H11.5 Work within your game's limits and aim for the best effect possible.**
- Why: Smash cannot match Tekken 7's opulent hit effects because of hardware, camera distance and the number of impacts, especially for fast repeated hits.
- Planning: set a particle budget per scene from the frame-rate target, then design to it.
- Check: Does the busiest scene stay within the particle budget at the target frame rate?

**H11.6 On weak hardware, hand-place "particles" as animation frames.**
- Why: in Kirby's Dream Land, enemy-defeat stars and bomb explosions had no particle code: star positions were laid out by hand in each animation frame and played in order. It cost ROM but almost no processing. The inhale effect played randomly from a few set movement patterns.
- Planning: for PS1-style effects, prefer pre-made animated sequences over simulated particles where they look the same.
- Check: Are simple burst effects pre-made animations rather than simulated where that saves cost?

**H11.7 Combine black and white pixels so tiny effects show on any background.**
- Example: Kirby's inhale effect used white and black pixels together.
- Check: Do small effects use both light and dark pixels?
![White and black pixels show on any background](images/022_s00985.jpg)

## Fun-score checklist
1. H01.1 Does each major effect have a solid, hard-edged element as its focus, not only additive glow?
2. H01.2 Is every hit/explosion effect still clearly visible against the brightest background in the game?
3. H01.3 Does each signature effect combine at least one pair of opposites (light/dark, curved/straight)?
4. H02.1 During the game's biggest effects, can you still see the character who caused or received them?
5. H02.2 Are ring/pillar effects around characters lower on the camera side?
6. H02.3 Do characters stay readable against effects and backgrounds (outline or equivalent)?
7. H03.1 Does each explosion have a distinct flash, blast, smoke and fade-out stage?
8. H03.2 Is the explosion's hitbox active for less time than the visual blast lasts?
9. H03.3 Does the explosion's smoke play out to a visible end rather than vanishing abruptly?
10. H03.4 Do ground explosions spread upward with a shockwave along the floor, unlike air explosions?
11. H03.5 Do different explosion types look and time differently?
12. H04.1 Did the research phase record the original game's key effects frame by frame?
13. H04.2 Do the core actions (hits, specials, deaths, pick-ups) each have a visible effect?
14. H05.1 Do big impacts shake the screen, while the shake never makes play unreadable?
15. H05.2 Is the shake method chosen, and are its side effects handled?
16. H05.3 Does camera shake move the look-at point enough to be seen?
17. H05.4 Does the game have at least two shake presets with different motion?
18. H05.5 Does shake decay from strong to nothing with some randomness?
19. H05.6 Does shake look the same strength whether the camera is close or far?
20. H06.1 Do stronger hits get bigger, flashier hit marks than weak hits?
21. H06.2 Do hit marks include solid and dark elements as well as glow?
22. H06.3 Does the hit mark appear at the point of contact?
23. H06.4 Is a hit mark made of more than one element?
24. H06.5 Can both fighters still be seen while a hit mark plays?
25. H06.6 Do rapid repeated hits use short hit marks, and do all hit marks clear quickly?
26. H06.7 Is each hit mark clear on both the lightest and the darkest background?
27. H06.8 Do hit marks keep animating while hit stop freezes the characters?
28. H06.9 Where players can influence a hidden value, does an effect show it?
29. H07.1 Are flashes, smoke and particles drawn as camera-facing billboards?
30. H07.2 Do no billboards look visibly flat or skinny from the normal camera angles?
31. H08.1 Do sword swings (and strong punches/kicks) leave a trail?
32. H08.2 Is the trail a smooth curved ribbon that fades out at its tail?
33. H08.3 Is each sword trail clearly visible from the default camera angle?
34. H08.4 Do one-frame swings show a pre-drawn smear image?
35. H08.5 Do different weapons have trails that reflect their weight and nature?
36. H09.1 Do large effects look large in scale rather than like small flames blown up?
37. H10.1 Do big moments use a screen flash, and do status changes make the character flash?
38. H10.2 Is a flashing character still visible against the lightest background?
39. H10.3 Is a character flash readable when the camera is far, without flooding the screen up close?
40. H10.4 Does each status flash have one consistent meaning across the whole game?
41. H10.5 Are flashes brief and checked on a real display?
42. H11.1 Do particles have short lifetimes and fast motion?
43. H11.2 Are dense particle clouds made of multi-particle textures?
44. H11.3 Are particle bursts staggered in time and position?
45. H11.4 Are particle billboards sized large enough that few are needed?
46. H11.5 Does the busiest scene stay within the particle budget at the target frame rate?
47. H11.6 Are simple burst effects pre-made animations rather than simulated where that saves cost?
48. H11.7 Do small effects use both light and dark pixels?
