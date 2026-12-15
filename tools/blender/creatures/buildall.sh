#!/bin/bash
# usage: bash buildall.sh name1 name2 ...   (4 Blender runs at a time; full logs in assets/_build/_logs)
cd "$(dirname "$0")"
L="../../../assets/_build/_logs"; mkdir -p "$L"
one() {
  "blender" -b --factory-startup --python "$1.py" > "$L/$1.log" 2>&1
  grep -h "^DONE\|Error\|assert\|PS1KIT WARNING" "$L/$1.log" | tail -4 | sed "s/^/$1: /"
  grep -q "^DONE" "$L/$1.log" || echo "$1: FAILED (see $L/$1.log)"
}
export -f one; export L
printf '%s\n' "$@" | xargs -P 4 -I{} bash -c 'one {}'
