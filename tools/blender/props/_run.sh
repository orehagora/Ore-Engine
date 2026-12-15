#!/bin/bash
# build the named props, four at a time: bash _run.sh tree_round bush ...
cd "$(dirname "$0")"
one() { blender -b --factory-startup --python $1.py 2>&1 | grep -E "LEVELPROP|WARNING|Error|error|assert|Traceback|line [0-9]+" | grep -v "layout kept" || echo "$1: NO OUTPUT"; }
export -f one
printf '%s\n' "$@" | xargs -P 4 -I{} bash -c 'one {}'
