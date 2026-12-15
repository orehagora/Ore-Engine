# F: Graphics

Source videos: 016 (F01 to F06), 017 (F07 to F13), 018 (F14 to F20).
This category is about making game art that serves the game. Art is judged by the final image the player sees, not by the single asset: light, hue variation and atmosphere make a scene; things the player can stand on or be hit by must read before the backdrop; detail goes where the player looks; scale, saturation and gloss decide whether a big thing looks big; a mixed cast is unified into one style; characters are made readable by silhouette and pose; effects and lighting must never hide fighters, platforms or projectiles. Many rules come from his supervision notes on Smash Bros. Ultimate, shown as before/after pictures.

## F01: Draw the Light, Not the Asset
Source: video 016, 00:58 to 03:35.

**F01.1 Finish an asset by painting the light it reflects in its scene, not by stopping at its flat colours.**
- Why: what we see is reflected light. A tree that is just "brown trunk, green leaves" copy-pasted many times looks flat and cheap. Coloured light, hue variation and atmosphere turn the same assets into a believable place.
- Planning: for each environment, the plan names the light direction and colour, the atmosphere (fog/haze colour and distance) and the palette spread (how far hues may drift per instance).
- Stitching: after placing repeated props (trees, rocks), apply in order: (1) coloured light/vertex shading so the group has contrast, with brighter spots where light falls, (2) small per-instance hue shifts, (3) distance haze. Cheap techniques beat heavy post-processing because fewer processing cost means more objects on screen.
- Check: Do repeated props in each scene show light direction, per-instance hue variation and distance haze, instead of identical flat copies?
- Example: forest of pasted trees, then "Add Light", "Vary Hues", "Inject Atmosphere".
![Raw pasted trees](images/016_s00122.jpg)
![Step 1: add coloured light](images/016_s00137.jpg)
![Step 2: vary hues](images/016_s00152.jpg)
![Step 3: inject atmosphere](images/016_s00164.jpg)

## F02: Emphasize Objects with Collision
Source: video 016, 03:44 to 06:01.

**F02.1 Make everything with collision stand out more than the backdrop.**
- Why: in an action game the player must always know where solid ground is. In 3D perspective, collision surfaces get hard to read, and a lavish backdrop "outshines the terrain" so players lose their footing.
- Planning: list every collision surface (floors, platforms, walls, ledges) and give each a visual rule that separates it from decoration (brighter, more contrast, a clear edge/lip, more saturated).
- Stitching: after building a level, view it in-game at play distance and confirm each walkable surface reads first; lower contrast/detail on non-collision scenery.
- Check: At normal camera distance, can a new player point to every surface they can stand on within a second?
![Collision parts of the stage marked red](images/016_s00254.jpg)
![A busy backdrop hiding the terrain edge](images/016_s00280.jpg)

**F02.2 Do not fix readability only by fogging the backdrop; balance it, giving gameplay the slight edge.**
- Why: heavy aerial perspective on everything that is not terrain makes the collision clear but ruins the look, and good visuals sell the game.
- Planning: the art target keeps the backdrop appealing; readability comes from contrast and value on the terrain, with haze used as one tool among several.
- Check: Is the backdrop still attractive while the terrain reads first (not simply washed out)?
![Fog-only fix: clear but dull](images/016_s00329.jpg)

## F03: Distinguishing Between Major and Minor Elements
Source: video 016, 06:10 to 08:44.

**F03.1 Spend detail and processing where the player actually looks; save it elsewhere.**
- Why: hardware is weaker than people think. Players look at the middle of the screen, so the part of a sky sphere in front of the camera, and the top surface of the terrain, matter more than off-screen foundations or the back of the sky.
- Planning: in the plan, rank each element (skybox front/back, terrain top/underside, characters, props) as major or minor and give each a polygon/texture budget by how much screen it fills.
- Stitching: when performance is short, cut minor elements first (the sky behind the camera, the underside of platforms).
- Check: Is the detail budget highest on what fills the centre of the screen during play, and lowest on what is rarely seen?
![Players look at the centre of the screen](images/016_s00409.jpg)

**F03.2 Size the character budget by how big characters are on screen, but remember close-ups.**
- Why: fighters look small in play, so they need less than you think; but the same models appear in close-up menus, results and trailers.
- Planning: list every place a model is shown close (menus, win screens, cutscenes) and budget for that use, not only gameplay.
- Check: Does each character model hold up in its closest on-screen use?
![How much of the screen each element takes](images/016_s00441.jpg)

**F03.3 Use level-of-detail swaps only where the saving is worth the extra work.**
- Why: LOD (lower-poly models far from the camera) costs labour; it must pay back in performance.
- Check: Is every LOD set justified by a measured frame-time gain?
![LOD example](images/016_s00457.jpg)

**F03.4 Allow small playful details, but cut detail nobody will ever see.**
- Why: a little playfulness improves a game if it costs no deadline or frame rate, but he made the team stop the car tyres turning on a far-off road in a stage, because no one would see it.
- Check: Is there no animated or detailed element that the player can never actually see?
![Tyres turning on a distant road: toned down](images/016_s00497.jpg)

## F04: Get the Sense of Scale Right
Source: video 016, 08:54 to 12:34.

**F04.1 Make large objects look large through their surface treatment, not their shape.**
- Why: a real motorbike and a plastic scale model share shape and colour. What makes CG look like a toy is: textures painted too small or looped too tightly, too much saturation (barely touched by ambient light), and too much or too wide gloss. Big things usually end up looking small, rarely the reverse.
- Planning: for each big object (buildings, ships, bosses) the art notes state texture scale, saturation limit and specular limit.
- Stitching: check large objects from far away in the real lighting. Increase texture loop size; add off-colour spots on tiles and hue variation in grass; lower saturation on big things; limit the area and strength of shine; add dirt and mixed hues even on grey or single-colour metal; match normal-map detail to the object's real size.
- Check: Do the biggest objects in the game read as huge (low saturation, broad texture scale, limited gloss, wear) rather than as toys?
- Examples: scale model vs real motorcycle: the model is more saturated, with stronger, wider shine, and less affected by ambient light.
![Vary the hues; add off-colour spots on each tile](images/016_s00615.jpg)
![Saturated colours ignore ambient light](images/016_s00626.jpg)
![Too much gloss looks like a toy](images/016_s00650.jpg)
![Scale model vs real motorcycle](images/016_s00720.jpg)

**F04.2 Decide the game's overall atmosphere first, then tune scale details to fit it.**
- Why: realism adjustments only make sense inside a chosen style.
- Check: Were scale and material tweaks made after the overall look was fixed, and do they fit it?

## F05: Supervising Art Through Retouches
Source: video 016, 12:43 to 15:48.

**F05.1 Give art feedback as a quick retouched picture, not as words.**
- Why: colour and contrast changes are almost impossible to explain in text; his retouches took about 5 minutes, 10 at most, so they are cheaper than a long explanation.
- Planning: art reviews (Judge, owner) include a paint-over or reference image for every visual note.
- Scope: team/process (not scored)
- Example retouch steps on a dull cave: duplicate the layer, boost contrast, shift the hue, erase where the light hits so a glow appears, then balance colours. A single-hue background becomes a richer colour mix.
![Retouch steps](images/016_s00894.jpg)
![Pre- and post-retouch](images/016_s00902.jpg)

**F05.2 Avoid monochrome backgrounds; mix hues and keep bright hazards comfortable to look at.**
- Why: his retouches add colour variety to a single-colour cave, more contrast and heat to a lava path, but keep the magma from getting so bright it hurts the eyes.
- Check: Does each background use more than one hue family, with no area so bright it is tiring to look at?

## F06: An Up-Close Look at Smash Bros. Stages
Source: video 016, 15:58 to 33:23.

**F06.1 Use a varied set of stages as reference for range; each recreated world keeps its own look.**
- Why: this episode is a showcase reel of about 115 Ultimate stages, running on Switch with 8 fighters at 60 frames per second. There is no further spoken advice beyond stage names; its value is as visual reference.
- Planning: when recreating several worlds or areas, give each its own palette and mood rather than one shared look.
- Check: Does each area/level have a distinct, recognisable visual identity?
![Battlefield, an example of the reel](images/016_s01005.jpg)

## F07: The Basics of Pixel Art
Source: video 017, 00:15 to 03:00.

**F07.1 Draw small round shapes on odd-numbered grids so they have a centre line.**
- Why: a 15x15 circle looks rounder than a 16x16 one because it has a clear median line. The same holds for block building games: odd widths give a centre.
- Planning: sprite, icon and HUD shape sizes are odd-numbered where a symmetric round shape is needed.
- Check: Do round or symmetric pixel shapes use odd dimensions with a clear centre pixel?
![16x16 vs 15x15 circle](images/017_s00082.jpg)
![The 15x15 circle has median lines](images/017_s00086.jpg)

**F07.2 With very few colours, show material through outline, highlight, dither pattern and one extra edge colour.**
- Why: with only black and white, an outline plus highlight is a bubble, a dither mesh is flat (and flipping the mesh changes the feel), solid black plus highlight is a cannonball. One more colour lets you soften edges (anti-alias) and show a floor reflection, which suits shiny materials, though it depends on the background colour.
- Planning: for PS1-style low-colour textures and HUD icons, define the palette count and use the extra colour for edge softening and reflection.
- Check: Are low-colour sprites/icons using soft edge pixels and highlights to show material, not just flat fills?
![Dither mesh reads flat](images/017_s00116.jpg)
![Third colour for soft edges and reflection](images/017_s00145.jpg)

**F07.3 Let a state change also change the character's shape and colour a little.**
- Why: in Kirby's Adventure Kirby is a bit plumper and his colour shifts when he holds a copy ability, so the state is visible.
- Check: Do important player states (power-up, ability held) show on the character model itself?
![Normal vs copy-ability Kirby](images/017_s00171.jpg)

## F08: Unifying Visual Style
Source: video 017, 03:10 to 05:42.

**F08.1 Unify the whole game's look from a few image boards made by the strongest artist.**
- Why: everyone on a team must produce the same style whatever their personal strength. A small set of image boards (world, scenery, characters, items) is the shared target; models and lighting are then built from them, ironing out differences in skill and style.
- Planning: each game plan names its style references (one image-board sheet per world, character type and item set) before modelling starts; every model and level is judged against them.
- Stitching: when placing models made by different agents, compare them side by side under the game's lighting and pull outliers to the board.
- Check: Do all characters, props and levels in the build look like they came from one style sheet?
![Realistic and cartoony fighters must share a style](images/017_s00419.jpg)

**F08.2 Start from one visual concept, then carry it out with skilled art.**
- Why: a single visual concept executed well is how countless games come together; the more advanced the hardware, the more costly unifying becomes, but it is still necessary.
- Check: Can the game's visual concept be stated in one sentence that every asset follows?

## F09: A Fight Between Live Action and Animation
Source: video 017, 05:51 to 10:09.

**F09.1 When mixing characters from different styles, meet in the middle: pale the loud colours, texture the flat ones, simplify the detailed ones.**
- Why: if each character just matched its official design the cast would look like live action fighting animation. Smash does five things: (1) primary colours are made slightly paler and more affected by light, since pure red looks the same under any light and clashes with subdued palettes; (2) single-colour cartoon characters get more material detail (denim on Mario's overalls) while realistic ones get lighter textures; (3) proportions are tweaked so match-ups look consistent (Bayonetta, Olimar); (4) details and information are added to old designs so they feel modern (R.O.B., Ice Climbers' spiked boots with snow); (5) features are made to behave as if real (Donkey Kong's and Yoshi's eyelids close instead of only the pupils).
- Planning: if the game mixes characters (owner characters, guests, enemies), the plan lists for each one its saturation, texture level and proportion changes needed to fit the house style.
- Stitching: place every character together in one scene under game lighting and compare.
- Check: Do all characters look like they belong to the same world when shown side by side?
![Bright colours made paler and light-reactive](images/017_s00419.jpg)
![Flat cartoon vs detailed realistic](images/017_s00445.jpg)
![Proportions adjusted to fit](images/017_s00470.jpg)
![Eyelids close as if real](images/017_s00553.jpg)

**F09.2 Apply the same unifying to animation, effects and audio.**
- Why: he says the same rule extends beyond graphics.
- Check: Do animation, effects and sounds share one consistent style across the cast?

## F10: Do Graphics Impact Fun?
Source: video 017, 10:18 to 12:56.

**F10.1 Design so the gameplay gives the graphics meaning, and the graphics multiply the fun.**
- Why: environments are only polygons with no collision or gravity unless added, yet gameplay gives them presence. In a game where you die often (Dark Souls, Sekiro) the player studies every corner, so the scenery matters; the same scenery flashing past in a fast game leaves a different impression. Also, on crowded stores a game's banner/visuals decide whether anyone tries it.
- Planning: the plan states how the core loop makes the player look at the world (slow and careful vs fast) and sets the art detail level to match; the title/store image and first screen must look appealing.
- Check: Does the art detail level match how closely the gameplay makes the player look at the world, and is the first impression visually appealing?
![Store banners decide what gets played](images/017_s00745.jpg)

## F11: Odds and Ends of Supervising
Source: video 017, 13:05 to 24:45.

A gallery of his before/after notes on Smash Ultimate DLC fighters (Steve, Sephiroth, Pyra/Mythra, Kazuya) and stages. The playable lessons:

**F11.1 Keep key objects visible through vignettes, darkness and night lighting.**
- Why: a block Steve stood on vanished in the Castlevania stage's vignette; the night Minecraft stage was too dark, so he asked for brighter torchlight with darker surroundings, like the original.
- Check: Are player-placed or gameplay objects clearly visible in every lighting state (night, vignette, shadow)?
![Block lost in vignette](images/017_s00856.jpg)
![Night: brighter around the torch](images/017_s00866.jpg)

**F11.2 Draw the fighter in front of scenery and effects (display priority).**
- Check: Is the player character never hidden behind its own effects or props it uses?
![Display priority: fighter in front](images/017_s00892.jpg)

**F11.3 Make a move's visual arc match where it can hit.**
- Why: Steve's grab arc could not catch opponents close to him; Pyra's forward air seemed to hit after its collision ended, so the collision time was shortened; Mythra's slash had to follow the diagonal of its hit area, otherwise "the hit won't feel right"; a sideways blade would pass through opponents, so it was raised slightly. Attacks that look like they should hit but don't are a common problem: fix both collision and animation.
- Stitching: overlay hitboxes on the animation frame by frame; the visible weapon/trail must cover the active hitbox and stop when it stops.
- Check: For every attack, does the visible swing/trail line up with the hitbox in both space and time?
![Grab arc moved closer](images/017_s00847.jpg)
![Collision lasted too long after the visual](images/017_s01025.jpg)
![Slash aligned to the diagonal](images/017_s01043.jpg)

**F11.4 Honour the original's feeling rather than copying it exactly.**
- Why: he compares with the source game to keep its feel (Kazuya's knockdown chosen to match his original game) but does not just copy.
- Check: Where the original's look is followed, does it serve the feeling of the move?
![Knockdown pose like the original game](images/017_s01196.jpg)

**F11.5 Give quick motions enough frames to register.**
- Why: Kazuya's wings retracted in just two frames on landing (shown at frames 39 to 40), so he asked for more frames to give them impact; wing beats should visibly catch and release air.
- Check: Do large secondary parts (wings, capes) take enough frames to be seen, rather than snapping in 1 to 2 frames?
![Wings retract in two frames, 39F to 40F](images/017_s01248.jpg)
![Wings should push the air](images/017_s01226.jpg)

**F11.6 Enter the damage pose immediately when hit.**
- Check: Does every character switch to its damage pose on the first hit frame?
![Should immediately enter damage animation](images/017_s01276.jpg)

**F11.7 Keep fighters readable in shadow; test the image desaturated.**
- Why: fighters in Mishima Dojo's shadows were hard to see; a desaturated copy of the image shows value contrast plainly.
- Stitching: take a greyscale screenshot of each level; characters and platforms must separate from the background by value alone.
- Check: In a greyscale screenshot, do characters and platforms still separate clearly from the background?
![Desaturated check](images/017_s01315.jpg)

**F11.8 Scatter debris and detail naturally; do not bunch it.**
- Why: dojo debris was too clumped, so it was spread out; ceiling pieces needed more presence to read as fallen; light shafts were added under the broken roof.
- Check: Is scattered debris spread with natural spacing and readable as what it is?
![Debris too bunched](images/017_s01339.jpg)

**F11.9 Look at everything from above and from every angle.**
- Why: he scrutinised floors top-down and checked moves from camera angles where they could not be seen (Blazing End). Also check that mechanical details follow physics (windmills turned against the wind; Cloud Sea rocked too much).
- Check: Has every level and move been viewed from above and from all gameplay camera angles?

**F11.10 Use radial action lines and sharp contrast in promotional images.**
- Why: banner notes: radial background speed lines, rough-ripped tear edges, clean edges, controlled rim light, wider field of view.
- Check: Do title/key-art images use strong contrast and composition that draws the eye?
![Radial action lines](images/017_s01439.jpg)

## F12: Making Things Look Miniature
Source: video 017, 24:54 to 27:10.

**F12.1 Know the miniature recipe so you can avoid it: shallow depth of field, high saturation, little blue haze.**
- Why: an overhead photo with blurred top and bottom, more saturation and less blue looks like a toy town. So big things lose their size through these same three factors.
- Planning: large-scale scenes avoid strong depth-of-field blur, keep saturation low for distant/large objects and keep blue aerial perspective.
- Check: Do large scenes avoid the miniature look (no heavy top/bottom blur, distant things less saturated and bluer)?
![Before](images/017_s01538.jpg)
![After: miniature look](images/017_s01541.jpg)

**F12.2 Avoid depth-of-field blur except in very specific spots.**
- Why: people look at different parts of the picture, and focusing on something blurry can be physically uncomfortable; he had a focus shift removed from Sora's reveal.
- Check: Is depth-of-field blur absent from gameplay, or used only where the player cannot need to look?

**F12.3 The closer an object, the higher its saturation; the farther or bigger, the lower.**
- Check: Does saturation fall off with distance in every level?
![Saturation balance](images/017_s01600.jpg)

**F12.4 Judge the final image as a whole, not each material on its own.**
- Check: Has each level been reviewed as complete screenshots, not only asset by asset?

## F13: Dealing With Color Disparity
Source: video 017, 27:19 to 29:35.

**F13.1 Check colour on one shared reference screen under neutral light, and test on an ordinary TV/monitor.**
- Why: monitors differ even within one model; one shows a shadow another hides. Players use everyday TVs, so calibration tools are of limited use. His team set up one shared monitor everyone could see and calibrated by eye. Warm yellow office lights made art come out bluish.
- Planning: all screenshot judging uses the same display settings (fixed gamma, a neutral background), and important shadows/contrasts are checked on a second, cheaper display.
- Scope: team/process (not scored)
![Same image on two monitors](images/017_s01723.jpg)
![Yellow room light gave bluish art](images/017_s01766.jpg)

**F13.2 Do not rely on subtle shadow detail for gameplay information.**
- Why: on some screens that shadow simply disappears and the contrast drops.
- Check: Is every gameplay-relevant shape readable without fine shadow detail?

## F14: Motion Blur
Source: video 018, 00:15 to 02:35.

**F14.1 Use blur to fill the gap between fast frames, often just by swapping a pre-blurred texture.**
- Why: blur shows the afterimage of motion and makes animation feel less stop-and-start. He regrets not giving Kirby Air Ride's Wheel star a spin blur; Spirit Train's wheels and rails have blur painted in. Swapping the texture while moving is cheap, which suits low-power hardware.
- Planning: list fast-spinning or fast-moving parts (wheels, propellers, fans, swung weapons) and give each a blurred texture or smear frame.
- Stitching: swap to the blurred texture above a speed threshold.
- Check: Do fast-spinning parts and fast swings use blur textures or smear frames instead of strobing?
![Wheel star should have spin blur](images/018_s00034.jpg)
![With and without motion blur](images/018_s00067.jpg)

**F14.2 Never overdo blur; if it is strong, let players adjust it.**
- Why: too fuzzy and the player cannot tell what is happening; natural blur is believable and uncomfortable blur is not.
- Check: Is the action always readable with blur on, and is strong blur adjustable?
![Excessive motion blur](images/018_s00114.jpg)

## F15: Making the Imaginary Feel Real
Source: video 018, 02:42 to 05:01.

**F15.1 Make each asset show texture, light, weight, use and placement, not just its shape.**
- Why: game worlds are mirages with no mass; sound, programming, parameters and visuals together make them feel real. A table is not real because it is table-shaped; a miniature table has the same shape. How it is presented and arranged makes it believable.
- Planning: prop lists note for each prop its material, weight (does it fall, roll, break), use and where it sits naturally.
- Check: Do props look used and placed with purpose (weight, wear, logical arrangement)?

**F15.2 Show invisible forces such as wind.**
- Why: airflow is easy to forget because we cannot see it. Smash makes environmental wind flutter cloth and hair, and adds small gusts around explosions.
- Stitching: cloth, hair, grass and flags react to environment wind and to nearby explosions.
- Check: Do cloth, hair and foliage react to wind and to explosions?
![Wind makes clothes flutter](images/018_s00290.jpg)

## F16: Final Output
Source: video 018, 05:10 to 07:27.

**F16.1 Judge and polish the final framebuffer image, not individual models.**
- Why: the frame is built in the framebuffer and post-processing is applied before it reaches the screen. Melee had each object in its own separate colour; Ultimate's same stage blends hues together, with water reflections, for a better final picture. What matters now is how everything comes together.
- Planning: every level has a final-look pass (colour grade, fog, reflections, light blending) as its own task.
- Check: Has each level had a final-look pass where colours blend into one image rather than separate coloured objects?
![Melee: separate colours](images/018_s00370.jpg)
![Ultimate: hues blended in the final image](images/018_s00379.jpg)

## F17: All to Destroy One Wall
Source: video 018, 07:38 to 11:49.

**F17.1 Make broken things look actually broken: irregular, jagged, not sawn or evenly spaced.**
- Why: a destructible wall's boards looked sawn with flat cross-sections, bent outward like metal, had evenly spaced teeth, rounded "stalactite" ends and a square hole from afar. Fixes: jagged fronts and backs, keep the board flat on one axis with jags only on the other two, erratic spacing and heights, vary the remaining beams, no copy-pasted patterns.
- Planning: breakable objects get a break-shape reference.
- Check: Do broken objects have irregular, non-repeating break edges and an irregular overall outline?
![Sawn cut (x) vs jagged break (o)](images/018_s00514.jpg)
![Keep X flat, jag Y and Z](images/018_s00530.jpg)
![Too even spacing](images/018_s00537.jpg)
![Problems listed on the mid-dev wall](images/018_s00563.jpg)

**F17.2 Keep decoration out of the player's path.**
- Why: wall splinters hung down into the fighters' traversal path, so they were raised.
- Check: Is no decorative geometry intruding into the space the player moves through?

**F17.3 When feedback stops improving a piece, accept it and move on.**
- Why: you hope for a full step and get half; overcorrecting flips direction each round. Shipping it as-is is often the right call.
- Scope: team/process (not scored)

## F18: Manga-like Visuals
Source: video 018, 11:58 to 14:51.

**F18.1 Use expressive cartoon cheats (mouth moved to the side in profile, squeeze and stretch) where they read better than realism.**
- Why: Mega Man Legends and Sonic move the mouth to the side of the face in profile: unnatural but expressive, and it lets you swap mouth shapes without animating a jaw. Kirby's and Jigglypuff's mouths were redrawn to read better in profile.
- Planning: for stylised characters, decide which cartoon cheats to use (profile mouth, eye shapes, squash and stretch).
- Check: Are character faces/mouths readable from the main gameplay angle, using cartoon cheats where needed?
![Mouth on the side of the face](images/018_s00752.jpg)
![Mouth shape requested for profile](images/018_s00872.jpg)

**F18.2 Do not take default depictions for granted; look for an exaggerated way to express it.**
- Check: Has each character's look been pushed beyond its default model toward clear expression?

## F19: Establishing Characters Through Their Design
Source: video 018, 15:00 to 17:27.

**F19.1 Give every character a distinct, exaggerated silhouette.**
- Why: Nakoruru (1993) is memorable through emphasised hair, ribbon, gloves and legs; Sonic through a large head and skinny limbs. A silhouette that is unclear or confusable with another character is not good enough. The first Nakoruru Mii costume matched a design but missed her character.
- Planning: each character plan states its signature silhouette features; check the black silhouette of the model.
- Check: Filled solid black, is each character recognisable and different from the others?
![Silhouettes filled black](images/018_s01001.jpg)
![Before and after fix](images/018_s00928.jpg)

**F19.2 Pose characters well; the same model reads completely differently by pose.**
- Check: Do menu, select and idle poses show the character's personality?
![Same figure, different poses](images/018_s01019.jpg)

## F20: Odds and Ends of Supervising: Sora Edition
Source: video 018, 17:36 to 27:20.

**F20.1 Keep feet planted; fix any position drift on landing.**
- Check: Do characters land without their feet sliding or the model jumping position?
![Foot moved on landing](images/018_s01097.jpg)

**F20.2 Hide pop-in moments at a later, less noticeable frame.**
- Why: on a back throw, the Keyblade's disappearance at frame 8 was too noticeable; frame 15 was right.
- Check: Do props appear or vanish at moments when the eye is elsewhere?
![Frame 8 too noticeable, frame 15 like this](images/018_s01126.jpg)

**F20.3 Pose for the camera view; side-view games need side-readable poses.**
- Why: a follow-through pose that works in 3D was moved for a side view; upper-body twist adds information; follow through fully on landing.
- Check: Are poses chosen to read from the game's actual camera angle?
![Pose for a side view](images/018_s01139.jpg)
![Twist adds information (figure reference)](images/018_s01155.jpg)

**F20.4 Bend wrists for energy; straight wrists look limp.**
- Check: Do energetic gestures bend the wrists rather than keeping them in line with the arm?
![Bend in the wrists](images/018_s01196.jpg)

**F20.5 Never let layered effects hide the fighters.**
- Check: During the busiest effect moments, are the characters still visible?
![Layered effects covering fighters](images/018_s01180.jpg)

**F20.6 Mix dark elements into bright effects so they show on bright stages.**
- Check: Is every effect visible on both the brightest and darkest level?
![Blizzaga with darker elements](images/018_s01266.jpg)

**F20.7 Check ground and air versions of each special move.**
- Why: Sonic Blade's poses differed wildly between ground and air; its upward distance was also wrongly reduced (a bug).
- Check: Have both ground and aerial versions of every move been checked for matching pose and reach?

**F20.8 Pull straight into the key pose; cut slow wind-ups.**
- Why: Sonic Blade's windup felt slow: "Make the pose after frame 6 like the one after frame 12." Its rotation axis was also too far back on the body.
- Check: Does each special reach its key pose without slow drifting frames?
![Frame 6 should look like frame 12](images/018_s01300.jpg)

**F20.9 Make the final hit look like it punches through.**
- Check: Does each final hit of a combo look like it drives through the target?
![Punch-through final hit (after frame 2)](images/018_s01327.jpg)

**F20.10 Reduce background atmosphere where it fights with effects; add smoke to sell explosions.**
- Check: Do special-move backgrounds stay calm enough for effects to stand out?
![Cut atmosphere in the upper area](images/018_s01336.jpg)

**F20.11 Spread hit-effect particles so they are not hidden behind bodies.**
- Check: Do hit sparks fly clear of the bodies so they are visible?
![Stars should fly farther](images/018_s01385.jpg)

**F20.12 Light characters enough on every stage.**
- Check: Are characters lit brightly enough on every level?
![Character lighting too dark](images/018_s01425.jpg)

**F20.13 Balance information density across the backdrop (not symmetry).**
- Check: Is distant scenery evenly dense, with no half far busier than the other?
![Cloud density unbalanced](images/018_s01436.jpg)

**F20.14 Same material: strong contrast up close, weak contrast far away.**
- Why: Hollow Bastion pipes were backwards (strong in the background) and the background overpowered the foreground.
- Check: Does contrast fall off with distance for the same material?
![Strong in front, weaker behind](images/018_s01465.jpg)

**F20.15 Make platforms contrast with the background and keep their colour stable as they move.**
- Why: fighters blended into the stained glass, drop-through platforms were hard to see, platforms changed hue with screen position due to reflections, and a bright floor hid small projectiles.
- Check: Are platforms and projectiles clearly separated from the floor and background, with stable colour across the screen?
![Platform contrast retouch](images/018_s01530.jpg)
![Platform hue changing by position](images/018_s01541.jpg)
![Floor too bright for projectiles](images/018_s01557.jpg)

**F20.16 Point out tiny errors as soon as you see them, and keep polishing.**
- Why: a tiny extra mark on a costume face is easy to miss later; quality comes from fine-tuning over and over.
- Scope: team/process (not scored)

## Fun-score checklist
1. F01.1 Do repeated props show light direction, per-instance hue variation and distance haze?
2. F02.1 At normal camera distance, can a new player point to every standable surface within a second?
3. F02.2 Is the backdrop still attractive while the terrain reads first?
4. F03.1 Is the detail budget highest on what fills the screen centre during play?
5. F03.2 Does each character model hold up in its closest on-screen use?
6. F03.3 Is every LOD set justified by a measured frame-time gain?
7. F03.4 Is there no detailed or animated element the player can never see?
8. F04.1 Do the biggest objects read as huge rather than as toys?
9. F04.2 Were scale and material tweaks made after the overall look was fixed?
10. F05.2 Does each background use more than one hue family, with nothing tiringly bright?
11. F06.1 Does each area have a distinct visual identity?
12. F07.1 Do round/symmetric pixel shapes use odd dimensions with a centre pixel?
13. F07.2 Do low-colour sprites/icons use soft edges and highlights to show material?
14. F07.3 Do important player states show on the character model?
15. F08.1 Do all assets look like they came from one style sheet?
16. F08.2 Can the visual concept be stated in one sentence every asset follows?
17. F09.1 Do all characters look like they belong to the same world side by side?
18. F09.2 Do animation, effects and sounds share one style across the cast?
19. F10.1 Does art detail match how closely gameplay makes the player look, and is the first impression appealing?
20. F11.1 Are gameplay objects visible in every lighting state?
21. F11.2 Is the player character never hidden behind its own effects or props?
22. F11.3 Does every attack's visible swing line up with its hitbox in space and time?
23. F11.4 Where the original is followed, does it serve the move's feeling?
24. F11.5 Do large secondary parts take enough frames to be seen?
25. F11.6 Does every character enter its damage pose on the first hit frame?
26. F11.7 In greyscale, do characters and platforms separate from the background?
27. F11.8 Is debris spread naturally and readable?
28. F11.9 Has every level and move been viewed from above and all gameplay angles?
29. F11.10 Do title/key-art images use strong contrast and composition?
30. F12.1 Do large scenes avoid the miniature look?
31. F12.2 Is depth-of-field blur absent from gameplay or limited to unneeded areas?
32. F12.3 Does saturation fall off with distance?
33. F12.4 Has each level been reviewed as full screenshots?
34. F13.2 Is gameplay info readable without fine shadow detail?
35. F14.1 Do fast-spinning parts and swings use blur textures or smears?
36. F14.2 Is action readable with blur on, and strong blur adjustable?
37. F15.1 Do props look used and placed with purpose?
38. F15.2 Do cloth, hair and foliage react to wind and explosions?
39. F16.1 Has each level had a final-look pass blending colours into one image?
40. F17.1 Do broken objects have irregular break edges and outlines?
41. F17.2 Is no decoration intruding into the player's path?
42. F18.1 Are faces/mouths readable from the gameplay angle?
43. F18.2 Has each character's look been pushed toward clear expression?
44. F19.1 Is each character recognisable as a black silhouette?
45. F19.2 Do menu/select/idle poses show personality?
46. F20.1 Do characters land without foot sliding?
47. F20.2 Do props appear/vanish at unnoticeable moments?
48. F20.3 Are poses chosen to read from the game's camera angle?
49. F20.4 Do energetic gestures bend the wrists?
50. F20.5 Are characters visible during the busiest effects?
51. F20.6 Is every effect visible on the brightest and darkest level?
52. F20.7 Have ground and aerial versions of every move been checked?
53. F20.8 Does each special reach its key pose without slow drifting frames?
54. F20.9 Does each final hit look like it drives through the target?
55. F20.10 Do special-move backgrounds stay calm enough for effects?
56. F20.11 Do hit sparks fly clear of bodies?
57. F20.12 Are characters lit brightly enough on every level?
58. F20.13 Is distant scenery evenly dense?
59. F20.14 Does contrast fall off with distance for the same material?
60. F20.15 Are platforms and projectiles separated from background, with stable colour?
