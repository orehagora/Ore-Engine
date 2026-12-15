#!/bin/bash
# build the named city / racing models, four at a time, then one review strip: bash _city_run.sh <strip name> car_sedan ...
cd "$(dirname "$0")"
strip=$1; shift
one() { blender -b --factory-startup --python $1.py 2>&1 | grep -E "LEVELPROP|WARNING|Error|error|assert|Traceback|line [0-9]+" | grep -v "layout kept" || echo "$1: NO OUTPUT"; }
export -f one
printf '%s\n' "$@" | xargs -P 4 -I{} bash -c 'one {}'
python _city_review.py ../../../assets/_build/_city_$strip.png "$@"
