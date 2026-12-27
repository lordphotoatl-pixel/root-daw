# Which way of adding a machine works. Sourced by check.sh while the cause is looked for.
find_it() { cliclick c:555,214; ask 'keystroke "a" using command down'; ask "keystroke \"$1\""; sleep 1; }
twice() { cliclick m:555,290 w:300 c:555,293 w:90 c:555,293; sleep 3; }
twice; picture try-1-again
find_it OxideTape; twice; picture try-2-own-machine
ask 'keystroke "z" using command down'
find_it AUDelay; twice; picture try-3-plugin-after-own
cliclick c:555,293; sleep 1; ask 'key code 36'; sleep 4; picture try-4-return
ask 'key code 18'; sleep 1; cliclick c:480,300; sleep 1; ask 'key code 20'; sleep 1; find_it AUDelay; twice; picture try-5-track
cliclick dd:555,293 w:200 dm:700,600 w:200 dm:1000,700 w:200 dm:1010,700 w:200 du:1010,700 w:400; sleep 4; picture try-6-dragged
