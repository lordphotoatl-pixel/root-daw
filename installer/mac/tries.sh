# When adding a machine with a double click works, and when it stops. Sourced by check.sh while the cause is looked for.
number_of_try=0
try_it() {
  number_of_try=$((number_of_try + 1))
  ask 'key code 20'; sleep 1
  cliclick c:555,214; ask 'keystroke "a" using command down'; ask 'keystroke "OxideTape"'; sleep 1
  cliclick m:555,290 w:300 c:555,293 w:90 c:555,293 w:100
  picture "try-$number_of_try-$1-at-once"; sleep 2; picture "try-$number_of_try-$1"
  ask 'key code 53'; sleep 1
}
