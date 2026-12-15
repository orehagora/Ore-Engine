#!/bin/bash
# build the named enemy-pack models ONE AT A TIME, then one coloured review strip: bash _enemy_run.sh <strip> name ...
cd "$(dirname "$0")"
strip=$1; shift
for n in "$@"; do
  blender -b --factory-startup --python $n.py 2>&1 | grep -E "REBUILT|OUT OF BUDGET|Error|error|assert|Traceback|line [0-9]+" | grep -v "layout kept" || echo "$n: NO OUTPUT"
done
python ../props/_rebuild_review.py ../../../assets/_build/_enemy_$strip.png "$@"
