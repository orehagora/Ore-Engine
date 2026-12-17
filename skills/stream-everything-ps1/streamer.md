# Streamer prompt -> avatar

**COPYRIGHT STOP — ASK THE OWNER IMMEDIATELY.** If a copyright restriction blocks any part of a request, pause that part, report the exact issue and ask the owner how to proceed. Never independently rename, replace, redesign, reinterpret, retry through another worker or change the prompt to avoid the restriction. Keep the original brief intact. Wait for an explicit choice and any required source material. Apply only a permitted option. This overrides automatic fallback and minimal-change instructions for copyright cases, including in delegated and resumed work.


The avatar sits in the room and streams: while the auto-player plays it talks (Voice Tool lines) and its hands follow the auto-player's inputs; when the human takes over (numpad +) the voice stops and it follows the human (see motion-sound-voice.md).
Use everything you know about streamers, games, films, television and other pop culture to work out what the prompt means, then build an **original** avatar with the traits that read. The prompt is shown under the avatar and stored, so the same prompt always loads the same avatar (only the Refresh button builds it again).

## What a streamer is

A ps1kit character exported as an **actor**: `assets/actors/<name>/<name>.glb` (unposed, rigid parts with joints), `<name>_grey.png` (colour-neutral texture) and `<name>.json` (parts with default colours, mouth frames, tags). `engine/core/actor.cpp` loads it, tints each part, animates it with the shared clips and IK.
Record in `library/prompts.json` under `streamer`: `{"prompt": "...", "actor": "res://assets/actors/<name>/<name>.glb", "tints": {"torso": "#a8302a", "hair": "#2f55a8"}, "swap": {...}, "persona": "cosy", "voice": "cosy streamer"}` (`tints` lists only the parts recoloured; `voice` is a Voice Tool voice name, see personas.md).

When the streamer is made, render its lines in its voice right away (the engine only plays lines already rendered): `$VOICE_TOOL_DIR/venv/Scripts/python tools/voice_server.py --once --persona <persona> --voice "<voice>"` from `tools/`, about 5 minutes for one personality. Skip it when the voice is empty (the owner's own voice, `assets/voice/cache/`). Voices are rendered only when a streamer or game that uses them is made, never in bulk (owner, 7 Dec 2026).

## Mixing parts between characters (customisation)

Every character is a body plus a head, hair and headwear, and those can be worn by any other body. `"swap"` on the record:

| Key | Takes from the other character | Example |
|---|---|---|
| `"head"` | the whole head: face, beard, ears, hair and headwear | a bearded face on any outfit |
| `"hair"` | its hair, fitted to this head | long hair on the cadet |
| `"hat"` | its headwear, fitted to this head; `"none"` takes headwear off | the captain's cap, the beanie, the headset |

- The body (outfit and build) is always the `actor`. Colours are still `tints`, part by part, whatever character the part came from.
- Pieces are stretched and moved by how the two heads differ in size (`engine/core/actor.cpp` `Actor::graft_onto_head`), so hair made for one head sits on another.
- The lookup is `assets/index.json`, kind `streamer_part` (`part`: hair / hat / head, `from`: the character, `tags`: the words). The words live in `tools/make_index.py` `PARTS`: add words there when a prompt should have found a part and did not, then run it.
- In the keyword engine, `Lib::compose` reads the prompt: "<word> hair" picks hair, a headwear word picks a hat, and face words (`beard`, `old`, `glasses`, `stubble`) pick a head. "no hat" takes headwear off.
- A row of mixes: `OreEngine.exe --judge sheet <preset> <preset> ...` (`engine/judging/JUDGING_SHOT.md`).
- A new hair style, hat or accessory nobody has yet: build a character (or just a head with that piece) with ps1kit, export it with `tools/make_actors.py`, tag it in `PARTS`. It is then available to every body.
- Headwear is fitted by head + hair (above eye level), so hats and headsets sit on the hair they land on.
- A hood is headwear: the hair under it is hidden. Headwear the body already wears and the prompt names stays when new hair comes in; new hair without that word takes it off.
- Hair pieces (buns, tails, braids under `hair`) take the hair's colour.
- Sidecar `"skin": [parts]`: bare skin below the head (bare arms, a creature's limbs); only a skin colour reaches them. `"neutral": [parts]`: islands made colourless by `make_actors.py` (one garment painted in two colours).

## Colours on clothes (25 Nov 2026)

- `COLOURS` are what the eye should see; `compose` stores `Lib::paint(colour)` (the colour / `PAINT_LIFT` 2.3 in linear
  light), because a tint is paint and the actor shading shows paint about 2.3x brighter. Never put a raw COLOURS hex
  in a streamer tint (it renders neon). Rooms and games still use COLOURS as they are.
- A part a colour word reaches is drawn `plain` (`engine/core/actor.cpp`): its paint keeps light and shade but loses its own
  hues, so denim panels on a "black jacket" go black too. The head and mouth never go plain. Painted accents on a
  recoloured part (a red neckerchief painted on a white collar) take the new colour.
- Clothing colour words: the table plus olive, khaki, maroon, beige. Military/field greens are "olive", not "green".
- A garment piece must start with a name its noun reaches in `GROUPS` (lapels, tunic, cardi_hem, sleeves, duster...);
  a piece that keeps its own colour starts with a name no garment noun reaches (`shirt_front`, `shirt_collar`,
  `frill_collar`). s_gent: `lapels` take the jacket colour, `shirt_front` stays white, `tie` takes "red tie".
- An island that is half garment, half skin (a puffed sleeve over a bare arm) takes the colour whole; split it into two
  parts in the build when that matters.

## Clothing pieces without a new layout

- A new plate on a painted character keeps the layout if its island is added by hand to the build folder's
  `islands.json` (rect in free sheet space, `"shares": null`) before `make_actors.py <name>`, then painted (see
  `assets/_build/actors/s_gent/shirt_tie_paint.py`), or if it `share=`s an existing island (s_chef `apron_bib` shares
  the apron's paint and colour).
- A body that differs only by paint is a wrapper build (`build_b_dress.py` runs build_s_maid.py under another name)
  plus a copied `texture.png`/`islands.json` repainted by the texture worker; `--grey` redoes the sheet.
- For atlas repaints, list the islands and rects, say "every other pixel stays", then copy every other island back from
  the backup (`texture_pre_repaint.png`) before `--grey`, so faces and mouth frames can never change.
- Held props: only children of `hand_*` in a body's own build; hidden in the stream while seated and in the pregen bust
  shots. There is no prop swap yet.

## What the game does alone (no AI)

In play (owner, 8 Dec 2026) an unseen streamer prompt builds nothing: the current streamer stays, the prompt is listed
once in `library/requests.json`, and in a real play the shell starts the Refresh route (Picture Maker picture, then a Local Modeller model;
see SKILL.md "What happens to a prompt"). The keyword engine below only runs for `--judge model "streamer:<prompt>"`,
Studio's simulator and its checks.

`engine/core/library.cpp` `Lib::compose`: picks the library actor whose `tags` match the most words of the prompt (the body), swaps in hair, headwear and face named in the prompt from other characters, applies colour words to part groups ("red jacket", "blue hair", "black boots": tables `COLOURS` and `GROUPS`), and chooses the personality and the Voice Tool voice that suit the character (`Lib::voice_for`). No tag matches -> the prompt is queued.

## Steps when a prompt reaches you

1. **Resolve the prompt.** Follow [webcam prompt resolution](../../AGENTS.md#streamer-and-room-prompt-resolution). Load the existing actor for an exact saved prompt or a linked prompt. Continue below only for an unmatched, unlinked prompt. The kit, compose and swap sections describe existing assets and customisation.
2. **Picture.** Have Ore request a quick, simple front view using the build, hair, face, clothes, accessories and colours. For Streamer Refresh, follow the temporary image cleanup rule in AGENTS.md. First run `python tools/chatters.py guide "<prompt>"`: if it prints a path, the prompt names a chatter, so attach that profile picture and add `chatters.GUIDE_TEXT` (the picture always becomes a character).
3. **Map the reference.** Inspect the Picture Maker image at full resolution. Trace facial landmarks, hairline, outer silhouette, clothing seams, accessories, shoulders, elbows and hands. Supply the coordinates, observations and sampled pixel map to Local Modeller. Record which depths and hidden surfaces are inferred.
4. **Model the actor.** Local Modeller authors the section widths, front and rear depths and part profiles. Fit custom vertices and faces to the traced contours. Give raised details such as the hat fold, moustache, overlapping beard locks, jacket placket, cuffs and fingers their own geometry where visible. Export an unposed actor with joint-local translations for `hips, torso, neck, head, uparm_L/R, forearm_L/R, hand_L/R, thigh_L/R, shin_L/R, foot_L/R`. Parent extras to the moving parts. Start with empty swaps and tints.
5. **Paint and verify.** Check solid front, three-quarter and profile views in Ore. Lock the accepted shape and [map the reference pixels](../../AGENTS.md#reference-colours-on-3d-meshes) onto padded surface patches. Check for doubled features, strand loss and colour leaking across cuffs. Compare a matched pose, then test the unposed export with Ore's typing animation and wrist targets in an isolated library. Inspect the face, sleeves and hand contact at native webcam resolution.
6. **Save the reviewed actor.** Correct the weakest differences and repeat the affected checks. Index the new actor with its sidecar and save the approved streamer record with its persona and voice. The [lighthouse keeper](../../work/local-ai/lighthouse-webcam/custom/close/webcam.png) illustrates the finish.

## Notes

- Only the top half is in view behind the desk: spend the effort on head, hair, shoulders and chest.
- Hands must exist as `hand_L` / `hand_R` and arms must hang free in the build (no hand in a pocket), or the typing IK has nothing to move.
- Skin tint is the `head`, `neck`, `hand_*`, `ears`, `mouth` parts together.

## Kit rules learned building the 31 `s_*` characters (24 Nov 2026)

Pattern to copy: `tools/blender/actors/build_s_*.py` with the shared limb builders in `_s_body.py`. `_s_preview.py` builds into a separate scene `s_build` for a look in an open Blender (the kit's own `finish()` resets Blender to factory settings, so never run a build script as-is in the owner's open file).

- **Hair extras** (ponytail, tails, buns, braid, dreads, quiff) are parented to `hair` so they move with a hair swap. Anything else under `head` counts as headwear in `engine/core/actor.cpp`, except the names in `HEAD_OWN` (`ears`, `beard`, `moustache`...). A bald character has no `hair` part.
- **Tails, locks and braids are tapering tubes** of 5-6 sides curving away from the head, never flat strips.
- **Long hair: never the kit's curtain** (`K.hair` side/back below 0 hangs a flat sheet through the shoulders). Cut the shell at the jaw (side/back about .1) and add `hair_back` / `hair_lock_L/R` tubes with `share='hair'` behind the shoulders (see build_s_queen.py; the layout is kept, no repaint).
- **`K.hair` cannot make an afro or curly mop** (its sides hang straight): build a ball of rings over the skull. Points pulled from its rim end in a cone: for a blunt fringe use a low `front` with `fringe=0`; a big quiff is its own tube.
- **`K.hat('cap')`** gives a flaring uniform crown: reshape the crown vertices for a baseball or flat cap.
- **A thin ring with a `tube` island** (crown, wreath) squeezes the paint to about 16 px: use `uv='front'`.
- **Headgear must change the silhouette** (an astronaut without a helmet reads as a man in overalls).
- Upper arm: second ring no wider than the first plus 1 cm. A tube's ring multiplier list has exactly `n` entries. With `gap=(cols, step)` the opening runs from `step` to the end of the tube.
- **Hair donors (`p_*`, 25 Nov 2026):** a new hair shape is a donor actor = `_p_hair_donor.py` (plain body, bare head)
  + ONLY the hair; sidecar `tags` EMPTY (never picked as a body), words in `hair_tags` (set by `tools/_p_hair_side.py`;
  first tag = the name the AI's vocabulary offers, so make it distinctive: "big spiky", "short messy", "long ponytail",
  "thick braid", "twin braids", "long straight", "long messy"). A tag longer than 5 letters matches anywhere in the
  prompt, so never give a donor a tag another kind of hair says ("spiky hair" also matched gordon ramsay's short spikes).
- **Spikes and tufts:** pull them out of the shell (`K.hair_spike`, sub=3 + width=2 for small tousled tufts). A
  separate cone stuck on the shell reads as a horn unless it is big and swept (the anime spikes: 9 flattened 5-sided
  cones, base radius 5-6 cm, 11-14 cm long, all swept the same way). Fringe points over the forehead: `K.hair_lock`,
  not a cone (a cone there is a knot on the brow).
- **Hairline height:** the bust shot looks straight at the face, so a high hairline (`front` .83+) reads as bald (only
  a sliver of the crown shows above the forehead). Keep `front` at .75 or lower except for a receding look.
- **Long locks hug:** a lock rooted at the ear must move IN towards the neck and BACK as it falls (the face narrows to
  the chin; a lock hanging straight down from the ear reads as a pigtail). Back mass: no backwards slope until below
  the neck, or it stands off like a tail.
- **Braids / ponytail that read from the front:** route the tube forward over the collarbone (inside the shoulder,
  about 4-5 cm out from the root, 15-17 cm forward) and down the chest; beads = alternate ring radii (.045/.027). A
  ponytail swings 18 cm to one side so it clears the cheek.
- **Graft gap:** hair whose hairline sits higher than the recipient's own shows what was under the old hair: the
  recipient's painted hairline (dark smudges on the forehead) and its skull cut away by the kit (a skin band); seen
  with p_crop / p_buzz on cadet, p_braid on t33_radio, p_topbun on t32_nurse. A thin shell (thick .13-.14) also lets
  another head's skull poke through: use .17 or more on donors.
- Before paint, `tools/blender/actors/_p_hair_look.py` renders shaded head close-ups (the kit's own renders are flat
  colour and hide the volume); `OreEngine.exe --judge model <preset>` shoots it grafted in game.
- **Texture brief:** state every design decision in the prompt or it stops to ask; if its paint lands close to a famous character's colours, have it recolour.

## Part donors `p_*` (hats, heads, glasses; 25 Nov 2026)

A part nobody has yet is a **donor**: `tools/blender/actors/build_p_<x>.py` = the shared plain body (`_p_body.py`
`body`, `head`, `short_hair`, `finish`) + ONLY the new part. Sidecar `tags: []` (never picked as a body), the words
in `hat_tags` / `face_tags` / `glasses_tags`. A head that must also be a body (the gremlin) copies that body script.
Tools: bust shots with `OreEngine.exe --judge model <preset>` or `--judge side <reference.png> <preset>`
(`engine/judging/JUDGING_SHOT.md`), `tools/_p_sheet.py` (part judging sheet), `_p_remade.py` (preset sheets), `_p_answers.py` (rewrites + `_proposed`).

- **Glasses are their own slot** `swap.glasses` (worn with any hat), from sidecar `glasses_tags`; `"glasses"` is no
  longer a FACE word, so asking for glasses never borrows a face. Part name `glasses*`, fitted by the bare head.
- **Accessories have the same kind of slot** `swap.acc` (25 Nov 2026), from sidecar `acc_tags` (index part `"acc"`):
  the donor's parts named `acc_*` are fitted by the bare head after hats and glasses, so they are worn with both. First
  one: `p_blindfold` (`acc_blindfold` band, knot, two tails; words "blindfold", "blindfolded", and "blind" through the
  dictionary; "red blindfold" tints it, GROUPS `blindfold`). One accessory at a time. Next most useful for this slot:
  eye patch, ninja headband, domino mask, clown nose, stethoscope, halo, face mask, monocle (the last two are painted on
  faces today). The pirate's eye patch stays painted on the `p_pirate` face (`face_needs`): moving it needs a new
  geometry part and a repaint of that face, not cheap; build it as an `acc_` donor when one is made.
- **Record `swap` also carries the keyword engine's looks**: `"scale": [x, y, z]` (size words: the body stretched round
  its hips so it stays on the chair; limits `SCALE_MIN`/`SCALE_MAX` in `engine/core/library.cpp`: width 0.8-1.3, height 0.85-1.12;
  the arm IK uses world lengths) and `"glow": true` (glowing, ghostly, neon: every part lit by itself).
- **The longest tag said wins, and on a tie the body's own part, then the lower tag index, then the earlier file**
  (`p_` sorts before `s_`/`t`). A new hat replacing one a body already wears needs a LONGER first tag ("wide wizard
  hat", "peaked uniform cap", "closed knight helmet", "furry cat ears") and the preset rewrites must use it.
- **Part names carry the colour**: `hat*` takes "red hat" (visor, ears: `hat_visor`, `hat_ears`); a piece that must
  keep its own colour gets another name (`visor` black, `badge`, `band`, `pink_inner`, `glass`).
- **A closed helmet hides the hair**: add a speck child of the head named `hood_*` (`engine/core/actor.cpp` hides hair under
  any `hood*` headwear). Spikes/horns on a bald head are NOT `hair` (name them e.g. `spikes`): hats fit by head + hair,
  so spikes named hair lift every hat onto their tips; as headwear they come off when a hat goes on.
- **A face with extras painted on** (an eye patch, scars, face paint) lists them in sidecar `face_needs`
  (`make_index.py` carries it as `needs`): `compose` borrows that face only when the prompt says one of those words,
  so plain "beard" prompts never get a pirate's eye patch.
- **Variants share one painted sheet** when they keep the same part names (`p_glasses_square`, `p_sunglasses`,
  `p_knighthelm_open`): copy `texture.png` + `islands.json` into the variant's build folder before building. A part
  may also be renamed after painting by renaming it in the build script AND in `islands.json` (layout kept).
- **Brims and visors vs the bust camera**: the shot looks slightly up at the face; a wide brim must lift at the front
  (`+ .03 * max(0, -cos a)`), and anything on a crown slope must sit on the slope or the overhang hides it.
- Assign atlas painting and review to AI texture workers. Keep Blender jobs serial.
