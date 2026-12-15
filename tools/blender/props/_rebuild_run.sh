#!/bin/bash
# build the named rebuild-pack models ONE AT A TIME, then one coloured review strip: bash _rebuild_run.sh <strip> name ...
# (scripts of enemies and pickups live in ../creatures, the rest here)
cd "$(dirname "$0")"
strip=$1; shift
for n in "$@"; do
  f=$n.py; [ -f ../creatures/$n.py ] && f=../creatures/$n.py
  blender -b --factory-startup --python $f 2>&1 | grep -E "REBUILT|OUT OF BUDGET|Error|error|assert|Traceback|line [0-9]+" | grep -v "layout kept" || echo "$n: NO OUTPUT"
done
python _rebuild_review.py ../../../assets/_build/_rebuild_$strip.png "$@"
