#!/bin/bash
# Build the named props and make one review picture:  bash tools/blender/props/_room_go.sh <review.png> name1 name2 ...
cd "$(dirname "$0")/../../.." || exit 1
out="$1"; shift
for n in "$@"; do
  blender -b --factory-startup --python "tools/blender/props/$n.py" 2>&1 | grep -E "^PROP|Error|Traceback|WARNING|File \"|assert|PAINT|failed"
done
python tools/blender/props/_room_review.py "$out" "$@"
