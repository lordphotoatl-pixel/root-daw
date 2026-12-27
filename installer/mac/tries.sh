# Which kinds of double click add a machine. Sourced by check.sh while the cause is looked for.
n=0
seen() { n=$((n + 1)); sleep 2; picture "try-$n-$1"; ask 'keystroke "z" using command down'; sleep 1; }
search() { cliclick c:555,214; ask 'keystroke "a" using command down'; ask 'keystroke "OxideTape"'; sleep 1; }
cat > /tmp/twice.swift <<'S'
import CoreGraphics
import Foundation
let at = CGPoint(x: 555, y: 293), source = CGEventSource(stateID: .hidSystemState)
for n in 1...2 { for kind in [CGEventType.leftMouseDown, .leftMouseUp] { let e = CGEvent(mouseEventSource: source, mouseType: kind, mouseCursorPosition: at, mouseButton: .left)!; e.setIntegerValueField(.mouseEventClickState, value: Int64(n)); e.post(tap: .cghidEventTap); usleep(30000) } }
S
swiftc -o /tmp/twice /tmp/twice.swift
ask 'key code 20'; sleep 2
cliclick m:555,290 w:300 dc:555,293; seen plain-dc
cliclick m:555,290 w:300 c:555,293 w:90 c:555,293; seen plain-90
cliclick m:555,290 w:300 dd:555,293 w:30 du:555,293 w:60 dd:555,293 w:30 du:555,293; seen plain-parts
cliclick m:555,290 w:300 c:555,293 w:250 c:555,293; seen plain-250
/tmp/twice; seen plain-swift
search; cliclick m:555,290 w:300 dd:555,293 w:30 du:555,293 w:60 dd:555,293 w:30 du:555,293; seen search-parts
search; /tmp/twice; seen search-swift
search; cliclick m:555,290 w:300 c:555,293; sleep 1; /tmp/twice; seen search-chosen-first
cliclick c:957,391; sleep 2; /tmp/twice; seen with-one-there
sample Root 2 -file "$out/sample.txt" >/dev/null 2>&1 || true
exit 0
