#!/bin/sh
# Measures every machine with MoreTool, each in a process of its own: tools/more/measure.sh <MoreTool> <folder for the results> [source]
tool=$1; to=$2; mkdir -p "$to"
"$tool" dry > "$to/dry.json"
"$tool" keys | grep "^${3:-}" | xargs -P"$(nproc)" -L1 sh -c 'timeout 60 "$0" "$2" "$3" > "$1/$2.$3.json" 2> /dev/null || echo "$2 $3 stopped with $?"' "$tool" "$to"
