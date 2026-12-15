#!/bin/bash
# build the named environment-pack models ONE AT A TIME, then one coloured review strip: bash _env_run.sh <strip> name ...
cd "$(dirname "$0")"
strip=$1; shift
for n in "$@"; do
  blender -b --factory-startup --python $n.py 2>&1 | grep -E "REBUILT|OUT OF BUDGET|LEVELPAINT|Error|error|assert|Traceback|line [0-9]+" | grep -v "layout kept" || echo "$n: NO OUTPUT"
done
python _rebuild_review.py ../../../assets/_build/_env_$strip.png "$@"
