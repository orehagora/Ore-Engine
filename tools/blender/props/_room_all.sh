#!/bin/bash
# Rebuild every ROOM prop and the contact sheet:  bash tools/blender/props/_room_all.sh
cd "$(dirname "$0")/../../.." || exit 1
N="desk office_chair gaming_chair crt_monitor flat_monitor keyboard mouse_and_pad microphone_stand boom_mic_arm headphones webcam pc_tower speaker game_console gamepad bed pillow bookshelf book_stack bedside_table table_lamp floor_lamp ceiling_light window_frame door rug potted_plant mug soda_can pizza_box trash_bin cardboard_box wall_shelf picture_frame wall_clock neon_sign sofa beanbag guitar plush_toy"
S=""
for n in $N; do
  blender -b --factory-startup --python "tools/blender/props/$n.py" 2>&1 | grep -E "^PROP|Error|Traceback|WARNING|failed"
  S="$S assets/props/$n/sheet.png"
done
magick montage $S -tile 6x -geometry 320x240+4+4 -background "#1e1e1e" assets/_build/contact_room.png
