# J: UI

Source videos: 025, 026 (UI episodes J01 to J15).
UI here means everything drawn on screen that is not the game world: menus, text, numbers, the HUD, loading screens and settings. Sakurai's line is that a UI is a drawer: open it and things should be where you expect. Clarity and style pull against each other, and the game's tone decides the balance. His practical rules: size text for every language and the real screen; size menu items by importance; colour-code menu branches; add help text that never repeats the item's name; let a player reach the game by pressing confirm repeatedly; let them skip, pause and fast-forward anything they are not playing; offer button remapping; keep the HUD useful but out of the way; and use fonts, frames and colours to wrap the menus in the game's world.

## J01: Clarity vs. Style
Source: video 025, 00:45 to 03:20.

**J01.1 Balance clarity against style to suit the game's content and setting.**
- Why: clarity and style are close to opposite ideals. Persona 5's UI is the most stylish he knows but not clean or easy to parse; yet a plain menu would have been worse for that game. Clear UI is not always good UI, and vice versa.
- Planning: the HUD/menu plan states where the game sits between clean and stylish, taken from the original game.
- Check: Does the UI's style match the original game's tone while staying readable?
![Persona 5: stylish but dense](images/025_s00068.jpg)

**J01.2 Organise menus like a drawer: things where the player expects them.**
- Why: when you open a menu you want things sorted sensibly. Feature-heavy games need drawers inside drawers; crafting games drown players in items (Minecraft players build warehouses to sort them).
- Planning: for each menu, list its key design points: visual guidance, size of elements, window hierarchy, brightness and saturation, and typeface.
- Check: Can a new player find any menu item in a sensible place without hunting?
![Window hierarchy: windows layered in order](images/025_s00166.jpg)

## J02: Text Size
Source: video 025, 03:33 to 06:21.

**J02.1 Size text for every language the game ships in, not just English.**
- Why: Japanese/Chinese kanji pack meaning into each character, so they must be larger but fewer are needed; English letters read small but need more of them; French runs longer still. A layout made only for English leaves translated text too small.
- Planning: text boxes have room to grow; set minimum font sizes per script.
- Check: Does every text box fit its longest translation at a readable size?
![A layout designed for English: translated text gets too small](images/025_s00289.jpg)

**J02.2 Check text size on the real target screen.**
- Why: handheld games (Switch) use larger fonts because developers check them on the device and spot small text at once. But text that is too big can look unstylish.
- Check: Is all text readable on the target screen at its real size, without looking oversized?
![Animal Crossing: large text checked on a handheld](images/025_s00340.jpg)

**J02.3 Offer a text-size option where the layout allows.**
- Why: an extremely accommodating feature; easier in games with clean interfaces that have spare screen space.
- Check: Can the player change text size (where the original or layout allows)?

**J02.4 At very low resolution, simplify glyphs; players fill in the detail.**
- Example: NES games crammed kanji into 8x8 sprites and players' brains filled in the gaps.
- Check: At the game's resolution, is every glyph still legible?
![Castlevania II: kanji in 8x8 tiles](images/025_s00357.jpg)

## J03: Modern Quality of Life Features
Source: video 025, 06:31 to 17:35 (a walk through The Last of Us Part I's options on PS5).

**J03.1 Make settings generous and user-friendly; let players set the game up their way.**
- Why: early Nintendo games could rely on a fixed control scheme, but controllers are complex now and players arrive with different needs, so let them adjust. Even picking a few of these features is worth it.
- Planning: the options plan picks the relevant features from the list below.
- Check: Does the game have an options menu covering controls, display/HUD, subtitles and audio?

**J03.2 Accessibility and visual aids: HUD scale, HUD background darkness, HUD colour, colourblind mode, high-contrast display, screen magnifier.**
- Why: the right HUD size depends on taste and TV. High contrast (toggled by a touchpad swipe) makes enemies, allies and items stand out.
- Stitching: show a live preview of each option next to it (a "quality-of-life feature within the quality-of-life features").
- Check: Do display options show a preview of their effect?
![Options with a live preview window](images/025_s00479.jpg)

**J03.3 Motion-sickness options for 3D: camera shake strength, motion blur, camera distance, field of view, full-screen effects, a persistent centre dot.**
- Why: toning down screen movement reduces motion sickness even at the cost of presentation.
- Check: In 3D games, can the player reduce camera shake and motion blur, or add a centre dot?
![Motion sickness options](images/025_s00530.jpg)

**J03.4 Navigation and difficulty aids: arrows to the destination, ledge-edge rumble, enhanced scan, infinite breath, puzzle skip; lock difficulty-changing options behind an extra "enable" step.**
- Why: the player sees only a small part of the world and realistic worlds are hard to read. The unlock step stops players changing major options by accident. Even near-invincibility is fine because there is more to the game than fighting.
- Check: Are options that lower difficulty behind a deliberate enable step?
![Combat accessibility options, locked until enabled](images/025_s00682.jpg)

**J03.5 Audio aids: screen reader, cinematic descriptions, traversal/combat audio cues, speech to vibration.**
- Why: traversal cues play a sound near jumpable spots or pickups; combat cues add information. (Sakurai tried matching HD Rumble to the frequency of impact sounds.)
- Check: Are key interactable spots announced by an audio cue option?

**J03.6 Control remapping done safely: name custom schemes; confirm a change by holding a button (short presses still navigate); show the default binding next to each action; allow orientation and stick-swap options.**
- Why: holding to confirm lets the d-pad be both a menu control and a bindable button; showing defaults lets players undo mistakes. Remapping covers every context (aiming, swimming, minigames, menus).
- Check: Does the remap screen show default bindings and avoid accidental reassignments?
![Hold to assign; default shown beside the action](images/025_s00813.jpg)

**J03.7 Controller feedback options, including a toggle for cutscene vibration.**
- Why: a controller left on the table buzzing during a cutscene is annoying.
- Check: Can vibration be reduced or turned off, including in cutscenes?

**J03.8 Subtitle options: size, background, speaker names (with colours), direction arrow for off-screen speakers, subtitle colour.**
- Check: Can subtitle size and background be changed, and do subtitles show who is speaking?
![Subtitle direction: arrow shows where the voice comes from](images/025_s00934.jpg)

**J03.9 Display and audio options: performance vs fidelity mode, brightness set against both a dark and a bright reference image, separate volume sliders, mono, dynamic-range presets.**
- Check: Does the brightness screen show both dark and bright reference images, and are volumes adjustable separately?
![Brightness set against dark and bright scenes](images/025_s00974.jpg)

## J04: Loading Screens
Source: video 025, 17:48 to 20:00.

**J04.1 Hide loading inside presentation if you can do it well; otherwise clearly show that the game is loading.**
- Why: nobody likes waiting with "Loading" on screen. Resident Evil's door animation hid loading and its length could even hint at what was in the next room; a loading icon there would ruin the illusion. Modern players expect speed, and it is easier to accept a wait if you show the game is loading.
- Planning: list every load point and decide: disguised (transition animation) or indicator.
- Check: Is every load either disguised by a transition or marked by a loading indicator, never a silent freeze?
![Resident Evil door: slow vs fast loading](images/025_s01102.jpg)

**J04.2 Do not tie load-hiding presentation to the load length during development.**
- Why: load times usually get shorter by release, so a sequence built around a dev-build load may end up too long.
- Check: Do transitions still feel right when loading is fast?
![Load times drop between development and release](images/025_s01165.jpg)

**J04.3 Keep loading indicators simple, elegant, ready to show at any time, and in the game's style.**
- Examples: Katamari Damacy, Okami, Portal 2, Human: Fall Flat, Sekiro, Detroit: Become Human, Watch Dogs: Legion all use indicators that fit their worlds.
- Check: Does the loading indicator match the game's look?

## J05: Emphasizing Text
Source: video 025, 20:12 to 22:33.

**J05.1 In text-heavy games, use text effects (size, colour, animation, font) to carry emotion.**
- Why: changing how a word is shown conveys a character's feelings and adds flavour to plain presentation (Ace Attorney's huge "Not"). Japanese comics culture (kakimoji: sound effects drawn into the art; manpu: sweat drops, vein marks) shows how much expression fits in small space. Serious titles may use fewer.
- Check: In dialogue-heavy games, do key emotional words get visual emphasis?
![Ace Attorney: emphasised text](images/025_s01247.jpg)

**J05.2 Drive text effects with markup in the text, editable by translators.**
- Why: languages emphasise differently; native speakers should decide, so translators must be able to change the effect tags themselves rather than developers.
- Stitching: dialogue strings carry effect tags (colour, size, shake) parsed at display time, stored with the localised text.
- Check: Are text effects stored as tags in the localised strings rather than hard-coded?
![French translation with its own colour emphasis](images/025_s01277.jpg)

## J06: Menus Define Your World
Source: video 025, 22:48 to 24:34.

**J06.1 Use fonts, frames, colours and decoration to make menus part of the world.**
- Why: the same options screen can target adults, children, horror fans or a historical setting just by changing font and frame; this is much cheaper than new characters or environments. Fonts and UI are the package the world is wrapped in. Keep legibility while designing immersive visuals, even with today's minimalist trend.
- Planning: menu style (font, frame, colour, icons) is taken from the original game's world and listed in the HUD plan.
- Check: Do the menus' font and frames clearly belong to this game's world?
![The same menu, slick](images/025_s01385.jpg)
![The same menu, horror](images/025_s01393.jpg)
![The same menu, Chinese style](images/025_s01412.jpg)

## J07: Color-Coding Your Game
Source: video 025, 24:47 to 26:56.

**J07.1 Colour-code menu branches so the player always knows where they are.**
- Why: in Smash Ultimate, "Smash" is red and all its submenus are red; "Spirits" is green, and so on. Pictures and colour are understood faster and more intuitively than words.
- Planning: assign each top-level menu a colour and carry it through its submenus.
- Check: Does each menu branch keep one identifying colour through its submenus?
![Smash: the red branch](images/025_s01507.jpg)

**J07.2 Do not mishmash colours on one screen; match colour use to the game's tone.**
- Why: lots of colour can make a game feel aimed at children; every game has its own tone, which comes first. A jumble of colours usually looks messy (large character art panels are an exception: the images themselves become memorable).
- Check: Does each screen use a controlled palette that fits the game's tone?
![Don't mishmash colours](images/025_s01551.jpg)

## J08: Make Important Elements Bigger
Source: video 025, 27:10 to 29:17.

**J08.1 Size menu items by importance: most-used modes biggest.**
- Why: ease of access. Since Meteos, his menus are icons of varying size; big ones are used often, small ones rarely. The GameCube controller does the same: a big A button, small X and Y, so you feel which to press.
- Planning: rank menu items by expected use and size their tiles accordingly.
- Check: Is the most-used menu option the largest and easiest to reach?
![Brawl: icon size shows priority](images/025_s01663.jpg)
![GameCube pad: big A, small X and Y](images/025_s01681.jpg)

**J08.2 Know the costs: weighted layouts lose versatility and are harder to localise.**
- Why: when all choices are equally important, weighted sizes make things harder; icon layouts that suit Japanese struggle with wider languages.
- Check: Do weighted menu tiles still fit every shipped language?
![Spanish labels squeezed into the icon layout](images/025_s01733.jpg)

## J09: I Want to Choose Fast!
Source: video 026, 00:15 to 02:45.

**J09.1 Make menu selection fast and pleasant to the touch.**
- Why: menu choices should be over in a flash. He repeatedly asked for a scroll wheel (jog dial) with a clicky feel on controllers; tapping an analog stick feels unsatisfying, while a d-pad feels nice and clicky.
- Stitching: menus accept the d-pad (or keys) with clear step-by-step movement; holding a direction repeats.
- Check: Can the player move through menus quickly with a precise, step-wise input?
![The jog dial he proposed for Melee](images/026_s00040.jpg)

**J09.2 Re-examine assumptions and use new input devices for the UI, but keep shortcuts optional.**
- Why: advanced shortcuts are skipped by inexperienced players and can narrow the UI's appeal.
- Check: Do shortcuts speed up experts without being required?

## J10: Let Them Skip, Let Them Pause
Source: video 026, 03:01 to 05:04.

**J10.1 Let players skip anything they are not playing: logos, openings, intermissions, cutscenes; all at once if possible.**
- Why: no save data does not mean it is their first time seeing it. Not being able to skip is as inconvenient as a video you cannot fast-forward.
- Planning: every non-interactive sequence in the plan has a skip input; offer "skip all" where scenes chain.
- Check: Can every cutscene, logo and intermission be skipped?
![Odin Sphere: Skip and Skip All](images/026_s00195.jpg)

**J10.2 Let players pause cutscenes, not just skip them.**
- Why: phone calls, visitors, dinner: players get pulled away mid-scene.
- Check: Can the game be paused during cutscenes?
![Skippable but not pausable is not modern design](images/026_s00266.jpg)

## J11: Button Settings
Source: video 026, 05:19 to 08:28.

**J11.1 Every game, however simple, should allow button remapping.**
- Why: some players need it. It is work for developers, but necessary.
- Check: Can the player remap buttons?

**J11.2 Show the controller as a picture and assign by choosing a button, then an action.**
- Why: a vertical list of actions is easy to build but hard to keep track of which button does what. Choosing a button with the cursor and then picking its action avoids the problem where the "exit" button itself starts a reassignment (as in press-the-button-to-assign schemes).
- Check: Does the remap screen show the controller layout, and can the player always exit it?
![Vertical list: hard to track which button does what](images/026_s00380.jpg)
![Smash: pick a button on the controller picture](images/026_s00387.jpg)

**J11.3 Allow several buttons to share one action.**
- Example: Smash has two jump buttons by default; either can be reassigned.
- Check: Can more than one button map to the same action?
![Two jump buttons](images/026_s00418.jpg)

**J11.4 Save button settings under a profile name selectable before play.**
- Why: helps guest players switch to their own controls quickly; Smash even stores settings on the controller.
- Check: Can control settings be saved and reloaded as a named profile?
![Choosing a control profile name before the fight](images/026_s00432.jpg)

**J11.5 Follow the platform's confirm/cancel convention.**
- Why: Japan used O to confirm on PlayStation until PS5 switched to X like the rest of the world, PC and Xbox; Switch remains reversed. System-wide remaps can leave a game with unmapped actions.
- Stitching: confirm/back buttons follow the target platform; no action can be left unbound.
- Check: Do confirm and cancel match the platform convention, with no action left without a button?

## J12: Advancing Text
Source: video 026, 08:38 to 11:15.

**J12.1 Let players read text as fast as they want.**
- Why: people read on-screen text quickly and it feels good to zip through. Fully performed cutscenes are like film and cannot go at reading speed, so let them fast-forward as much as possible.
- Stitching: a press completes the current line instantly; the next press advances.
- Check: Can the player finish the current text line instantly and advance at their own pace?

**J12.2 Let players skip voiced lines one at a time.**
- Why: jumping to the start of the next line is a breeze (Like a Dragon: Infinite Wealth).
- Check: In voiced scenes, can the player skip to the next line?

**J12.3 Or deliver dialogue while the player keeps playing.**
- Why: people now want to enjoy as much as possible in little time (playback speed on video services); support both slow and fast viewing. Ask whether slow scenes still suit the times.
- Check: Is long dialogue either skippable line by line or delivered during play?

## J13: Adding Help Text to Menus
Source: video 026, 11:32 to 13:42.

**J13.1 Add help text that explains what each menu item does.**
- Why: menu items are one or two words and often unclear; a short description (often at the screen bottom) helps. He considers it vital.
- Check: Does every menu item show a short description when highlighted?

**J13.2 Never explain an item with its own name.**
- Why: "Options: Go to the Options" helps nobody. Write it in different words: "Adjust a variety of game settings."
- Check: Does no help text just repeat the item's name?
![Never explain in the same words](images/026_s00744.jpg)
![Options: rewrite the description](images/026_s00777.jpg)

**J13.3 Cut help text to the most important point; translate meaning, not words; avoid jargon.**
- Why: polish until it is as clear as possible; name modes plainly ("Play Solo", not "1P Mode"); not everyone knows "config" or "key repeat".
- Check: Are menu names and help texts plain words without technical jargon?
![Solo and Group instead of 1P mode](images/026_s00814.jpg)

## J14: Making Things Clear, Even Without Words
Source: video 026, 14:00 to 16:13.

**J14.1 Put pictures or characters on menu icons so they read without the language.**
- Why: more fun to look at and helps players who cannot read the text (test by switching to a language you cannot read, e.g. Korean).
- Check: Could a player who cannot read the language guess each main menu item from its picture?
![Smash menu in Korean: pictures still guide](images/026_s00874.jpg)

**J14.2 Let the player reach the main game by pressing confirm repeatedly from the title screen.**
- Why: games should be playable without reading a word. Smash Ultimate's default path lands on Smash mode's fighter select; Kirby Air Ride lands in the first Air Ride stage; Kirby Super Star starts the first scenario with its tutorial. He sets this up deliberately.
- Stitching: every menu's default cursor position points along the path to play.
- Check: Does pressing only confirm from the title screen start the main game?
![Confirm repeatedly: straight to fighter select](images/026_s00929.jpg)

## J15: HUDs
Source: video 026, 16:30 to 19:42.

**J15.1 Design the HUD to be both easy and fun; give it character.**
- Why: a HUD is everything overlaid at the front of the game screen. Japanese games tend to show a lot, Western games less for immersion; some let you hide it (he keeps it all on). Useful, but it crowds the screen.
- Planning: the HUD plan lists each element, its position, and how it saves space or adds appeal.
- Check: Does the HUD show what the player needs while leaving the play area clear?
![HUD elements on a game screen](images/026_s01030.jpg)

**J15.2 Use character faces and motion in the HUD to add appeal.**
- Why: since Brawl, Smash shows fighters' faces in the HUD, facing the viewer, because fighters can be tiny on screen; patterned backgrounds scroll upward (UV scrolling) so they look like they are fighting with burning spirit, rather than a flat static image.
- Check: Does the HUD include a character portrait or living detail where the original does?
![Faces in the HUD](images/026_s01091.jpg)
![Scrolling pattern behind each portrait](images/026_s01099.jpg)

**J15.3 Make HUD elements go semi-transparent when a character is behind them.**
- Check: Does a HUD element fade when a character moves behind it?
![Fighter behind the HUD: HUD becomes see-through](images/026_s01111.jpg)

**J15.4 Hide overhead markers when they are not needed.**
- Why: always-on player cursors over heads would be an eyesore; Smash hides them automatically by distance and situation.
- Check: Do overhead player markers hide themselves when the player is easy to see?
![Player markers shown only when needed](images/026_s01121.jpg)

**J15.5 Make the HUD react to game state and show what 3D makes hard to see.**
- Examples: Kirby Air Ride shows a different meter for each copy ability, and the meter breaks when your machine is destroyed; opponents you have hit or defeated appear as icons, since in 3D it is hard to tell how many you have damaged. In Meteos, the alien head beside the screen spins, faster when the Speeder is active.
- Check: Does the HUD change with the player's state and track hard-to-see information (e.g. enemies hit)?
![Kirby Air Ride: icons of opponents hit](images/026_s01137.jpg)

## Fun-score checklist
1. J01.1 Does the UI's style match the original game's tone while staying readable?
2. J01.2 Can a new player find any menu item in a sensible place without hunting?
3. J02.1 Does every text box fit its longest translation at a readable size?
4. J02.2 Is all text readable on the target screen at its real size, without looking oversized?
5. J02.3 Can the player change text size (where the original or layout allows)?
6. J02.4 At the game's resolution, is every glyph still legible?
7. J03.1 Does the game have an options menu covering controls, display/HUD, subtitles and audio?
8. J03.2 Do display options show a preview of their effect?
9. J03.3 In 3D games, can the player reduce camera shake and motion blur, or add a centre dot?
10. J03.4 Are options that lower difficulty behind a deliberate enable step?
11. J03.5 Are key interactable spots announced by an audio cue option?
12. J03.6 Does the remap screen show default bindings and avoid accidental reassignments?
13. J03.7 Can vibration be reduced or turned off, including in cutscenes?
14. J03.8 Can subtitle size and background be changed, and do subtitles show who is speaking?
15. J03.9 Does the brightness screen show dark and bright references, and are volumes adjustable separately?
16. J04.1 Is every load either disguised by a transition or marked by a loading indicator?
17. J04.2 Do transitions still feel right when loading is fast?
18. J04.3 Does the loading indicator match the game's look?
19. J05.1 In dialogue-heavy games, do key emotional words get visual emphasis?
20. J05.2 Are text effects stored as tags in the localised strings rather than hard-coded?
21. J06.1 Do the menus' font and frames clearly belong to this game's world?
22. J07.1 Does each menu branch keep one identifying colour through its submenus?
23. J07.2 Does each screen use a controlled palette that fits the game's tone?
24. J08.1 Is the most-used menu option the largest and easiest to reach?
25. J08.2 Do weighted menu tiles still fit every shipped language?
26. J09.1 Can the player move through menus quickly with a precise, step-wise input?
27. J09.2 Do shortcuts speed up experts without being required?
28. J10.1 Can every cutscene, logo and intermission be skipped?
29. J10.2 Can the game be paused during cutscenes?
30. J11.1 Can the player remap buttons?
31. J11.2 Does the remap screen show the controller layout, and can the player always exit it?
32. J11.3 Can more than one button map to the same action?
33. J11.4 Can control settings be saved and reloaded as a named profile?
34. J11.5 Do confirm and cancel match the platform convention, with no action left without a button?
35. J12.1 Can the player finish the current text line instantly and advance at their own pace?
36. J12.2 In voiced scenes, can the player skip to the next line?
37. J12.3 Is long dialogue either skippable line by line or delivered during play?
38. J13.1 Does every menu item show a short description when highlighted?
39. J13.2 Does no help text just repeat the item's name?
40. J13.3 Are menu names and help texts plain words without technical jargon?
41. J14.1 Could a player who cannot read the language guess each main menu item from its picture?
42. J14.2 Does pressing only confirm from the title screen start the main game?
43. J15.1 Does the HUD show what the player needs while leaving the play area clear?
44. J15.2 Does the HUD include a character portrait or living detail where the original does?
45. J15.3 Does a HUD element fade when a character moves behind it?
46. J15.4 Do overhead player markers hide themselves when the player is easy to see?
47. J15.5 Does the HUD change with the player's state and track hard-to-see information?
