# Room prompt -> the streamer's surroundings

**COPYRIGHT STOP — ASK THE OWNER IMMEDIATELY.** If a copyright restriction blocks any part of a request, pause that part, report the exact issue and ask the owner how to proceed. Never independently rename, replace, redesign, reinterpret, retry through another worker or change the prompt to avoid the restriction. Keep the original brief intact. Wait for an explicit choice and any required source material. Apply only a permitted option. This overrides automatic fallback and minimal-change instructions for copyright cases, including in delegated and resumed work.


The room is what the webcam sees behind and around the streamer. It is its own 3D world, always loaded beside the game.

## Rules

- **Resolve the room first.** Follow [webcam prompt resolution](../../AGENTS.md#streamer-and-room-prompt-resolution). Load an exact saved room or its existing prompt link. Only an unmatched, unlinked prompt starts the Local Modeller workflow below.
- **Always a closed space.** A forest becomes a small clearing walled in by trunks and rock; a beach becomes a hut with one window on the sea; space becomes a cabin with a porthole. Never model past what the camera can see: floor, back wall, two side walls (or their stand-ins), ceiling if in shot.
- The streamer is at the origin facing +z, sitting (`"seat": [0, 0, 0]`, chair seat about 0.5 m). Place the facecam near the front-left edge of the desk at seated eye level, aimed at the seat. Use a slight angle so the streamer will still be seen clearly from the front. The desk carries only the keyboard, the mouse and the microphone: **no computer monitor is shown** (owner, 8 Dec 2026; the webcam stands where the monitor would be). Keep the microphone at the side with a clear sightline to the seat. The desk edge, keyboard and mouse sit at the bottom of the picture (`keyboard` and `mouse` in the record are the wrist targets, just above them).
- Anything the character model holds in its hands is hidden while seated.
- Target: under 1,500 triangles, textures 256x256 or smaller.

## Reference image prompt

Before building in Ore, use this exact prompt for each room. Replace only `insert prompt here` with the full room prompt. Use the generated image throughout the job and follow the webcam cleanup rule in AGENTS.md.

```text
Room description: insert prompt here

Create a single 4:3 reference image for building the streaming room described above. Use the room description to determine the setting, architecture or terrain, materials, colors, and lighting. Make the room’s layout and the placement of the streaming equipment easy to reproduce in 3D.

Show the exact view from the streamer's facecam, positioned at seated eye level near the front-left edge of the desk and aimed diagonally at the empty seat. Center the seat, show the room or environment behind it, and keep the top of the desk visible across the lower foreground. The streamer and the facecam are out of frame.

Show exactly three peripherals on the desk and no computer monitor or screen. Put a full-size keyboard with distinct rows of keys across the lower center and a separate wired two-button mouse on the seated person's right (the left side of the webcam image). Aim both peripherals away from the chair toward the camera. The keyboard's long spacebar and the mouse's rounded palm rest are closest to the chair. The function-key row and the mouse buttons, scroll wheel and cable exit are closest to the camera, along the bottom of the image. The key legends read upright from the chair and upside down from the camera. The numeric keypad is on the same side as the mouse. Add a small microphone on a boom arm near the edge of the shot.

Build the desk, chair, keyboard, mouse, and microphone arm from materials and shapes that belong in the described setting. Keep each piece recognizable. Preserve enough visible floor, walls or terrain, and background landmarks to guide the room build from this camera angle.

Render the entire scene as a direct capture from a late-1990s PlayStation 1 game. Use a 320×240 look with nearest-neighbor scaling, low-poly geometry, jagged silhouettes, low-resolution textures, subtle affine texture distortion, 15-bit color dithering, and simple vertex lighting. Apply the same PS1 treatment to the room and every object. No people, hands, HUD, text overlays, or modern post-processing.
```

## Build in Ore

**Check orientation in the reference and the Ore capture.** From the webcam, the spacebar and mouse palm rest sit above the function keys and cable exit. If either device faces the chair, correct its orientation before accepting the image. Keep the wrist targets at the chair-facing edges.

1. **List the objects** visible in the reference image with their approximate position, orientation and size. Include the desk, seat, keyboard, mouse, microphone and the landmarks that frame the shot.
2. **Build the geometry from the image.** Give Local Modeller the reference observations, measured contours and sampled colour map. Have it author profiles, thicknesses and recesses for the architecture, furniture and peripherals. Fit the camera to the reference and project the measured corners onto the correct depth planes. Model the walls, floor, chair, desk, keys, mouse shell, cable, boom and visible landmarks from scratch. Check the space from a second angle for open seams, floating supports and missing depth.
3. **Paint the approved solid model.** Follow the [reference surface workflow](../../AGENTS.md#reference-colours-on-3d-meshes). Give trim, upholstery, keys, recesses and raised details separate padded patches. Match grain direction, preserve fine texture and infer hidden surfaces from adjacent material. Check corresponding interior pixels against the native capture.
4. **Assemble in Ore.** Stage the new textured GLB and sidecar in an isolated library with its own camera, lighting, seat and wrist targets. A record can reference one custom scene GLB or several custom meshes.
   ```json
   {"prompt": "...", "by": "local_modeller", "seat": [0, 0, 0],
    "sky": "#78b4e8", "ambient": "#bdbdbd", "sun": [-40, -35],
    "keyboard": [0.188, 0.76, 0.475], "mouse": [-0.302, 0.753, 0.446],
    "cam": {"p": [0.13, 1.5, 1.81], "look": [0.13, 1.23, 0.85], "fov": 43},
    "items": [{"glb": "res://assets/props/<room>/<room>.glb", "p": [0, 0, 0], "scale": 1, "yaw": 0, "c": {}}]}
   ```
5. **Test both views.** Compare the [empty room](../../work/local-ai/lighthouse-webcam/custom/watch_room/empty-view.png) to the reference. Then check the [seated typing pose](../../work/local-ai/lighthouse-webcam/custom/watch_room/webcam.png) at native resolution. Verify chair clearance, face visibility, microphone placement, peripheral orientation and both hands reaching the controls. Adjust the physical positions and wrist targets together. Repeat the affected checks after each correction. Save the approved room in `library/prompts.json` under its requested prompt.
