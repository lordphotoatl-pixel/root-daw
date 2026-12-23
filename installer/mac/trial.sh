#!/bin/bash
# Temporary: what holds the mouse after a drag?
out=$1; mkdir -p "$out"
disk=$(hdiutil attach -nobrowse -readonly Root-Mac-Beta.dmg | sed -n 's/.*\(\/Volumes\/.*\)/\1/p' | tail -1)
ditto "$disk/Root.app" /Applications/Root.app
brew install --quiet displayplacer cliclick
displayplacer "id:$(displayplacer list | sed -n 's/^Persistent screen id: //p' | head -1) res:1920x1080"
size() { osascript -e 'with timeout of 5 seconds' -e 'tell application "System Events" to tell process "Root" to get {position, size} of window 1' -e 'end timeout' 2>&1; }
front() { osascript -e 'tell application "System Events" to get name of first process whose frontmost is true' 2>&1; }
act() { osascript -e 'with timeout of 5 seconds' -e 'tell application "Root" to activate' -e 'end timeout' 2>&1; }
ask() { act; osascript -e "tell application \"System Events\" to tell process \"Root\" to $1"; }
stuck=0
drag() {
    IFS=', ' read -r x y w h <<< "$(size)"
    local d=1; [ $((${1##*-} % 2)) = 0 ] && d=-1
    local fx=$((x + w - 3)) fy=$((y + h - 3))
    echo "== $1: $(size), front $(front)"
    cliclick dd:$fx,$fy w:200 dm:$((fx-30*d)),$((fy-30*d)) w:200 dm:$((fx-60*d)),$((fy-50*d)) w:200 du:$((fx-60*d)),$((fy-50*d))
    sleep 1; echo "after: $(size), front $(front), activate: $(act)"
    cliclick m:900,500; sleep 1; echo "after moving away: $(size)"
    if [ -n "$(act)" ]; then
        echo "STUCK"; sample Root 2 -file "$out/sample-$1.txt" >/dev/null 2>&1
        stuck=$((stuck+1)); [ $stuck -le 2 ] && sed -n '/Call graph/,/Total number/p' "$out/sample-$1.txt" | head -90 | cut -c1-230
        cliclick c:900,500; sleep 1; echo "after a click: $(size) [$(act)]"
    fi
}
open /Applications/Root.app; sleep 12
for _ in 1 2 3; do osascript -e 'tell application "System Events" to tell process "UserNotificationCenter" to click button "Allow" of window 1' 2>/dev/null || break; sleep 2; done
cliclick c:721,433; ask 'keystroke "Beta"'; cliclick c:589,564; sleep 5
drag plain-1
ask 'key code 20'; sleep 1
for n in 1 2 3 4 5 6 7 8 9 10; do drag kiln-$n; done
IFS=', ' read -r x y w h <<< "$(size)"
cliclick c:$((x+335)),$((y+138)); ask 'keystroke "AUDelay"'; sleep 1; cliclick dc:$((x+335)),$((y+217)); sleep 6
for n in 1 2 3 4 5 6 7 8 9 10; do drag plugin-$n; done
IFS=', ' read -r x y w h <<< "$(size)"
screencapture -x "$out/a.png"
cliclick c:$((x+594)),$((y+630 + (h-880)*6/10)); sleep 4
screencapture -x "$out/b.png"
for n in 1 2 3 4 5 6; do drag "window-$n"; done
screencapture -x "$out/c.png"
