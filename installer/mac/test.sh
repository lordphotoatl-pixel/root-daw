#!/bin/bash
# Runs every engine test on a Mac, a few at a time: installer/mac/test.sh <build folder> <folder for the results>
set -uo pipefail
export tests out=$2
tests=$(find "$1" -type f -name RootTests -perm +111 -print -quit)
alone="real time|thread handover|recording|late playing"    # these are about time, so nothing else may run beside them
names=$(sed -nE 's/^ *\{ "([a-z ]+)", +\[&\].*/\1/p' tests/EngineTests.cpp)
if [ -n "${ONLY:-}" ]; then names=$(echo "$names" | grep -xE "$ONLY"); fi
run() {
    local log="$out/test-${1// /-}${2:-}.log"
    if ${2:+arch -$2} "$tests" "$1" > "$log" 2>&1; then echo "passed: $1 ${2:-}, $(tail -1 "$log")"
    else echo "FAILED: $1 ${2:-}"; tail -25 "$log"; return 1; fi
}
export -f run
result=0
echo "$names" | grep -vxE "$alone" | tr '\n' '\0' | xargs -0 -P 3 -I{} bash -c 'run "{}"' || result=1
while read -r name; do run "$name" < /dev/null || result=1; done < <(echo "$names" | grep -xE "$alone")
# The Intel half of the same program.
printf '%s\0' "every effect" "instruments" "stomp" | xargs -0 -P 3 -I{} bash -c 'run "{}" x86_64' || result=1
exit $result
