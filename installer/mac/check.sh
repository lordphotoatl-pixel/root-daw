#!/bin/bash
# Installs the download the way a person would, and tries it: installer/mac/check.sh <dmg> <build folder> <folder for the pictures>
set -euo pipefail
dmg=$1 build=$2 out=$3
disk=$(hdiutil attach -nobrowse -readonly "$dmg" | sed -n 's/.*\(\/Volumes\/.*\)/\1/p' | tail -1)
ls -la "$disk"
ditto "$disk/Root.app" /Applications/Root.app
units=~/Library/Audio/Plug-Ins/Components
mkdir -p "$units"
ditto "$disk/Root Bridge.component" "$units/Root Bridge.component"
hdiutil detach "$disk" -quiet
for binary in /Applications/Root.app/Contents/MacOS/Root "$units/Root Bridge.component/Contents/MacOS/Root Bridge"; do
    lipo "$binary" -verify_arch arm64 x86_64
done
plutil -p /Applications/Root.app/Contents/Info.plist

killall -9 AudioComponentRegistrar 2>/dev/null || true
auval -v aufx Rbrg Root > "$out/auval.log" 2>&1 || { tail -40 "$out/auval.log"; echo "The Audio Unit doesn't pass Apple's own check"; exit 1; }

ask() { osascript -e 'tell application "Root" to activate' ; osascript -e "tell application \"System Events\" to tell process \"Root\" to $1"; }
picture() { screencapture -x "$out/$1.png"; }
running() { pgrep -xq Root || { echo "Root closed by itself"; cat ~/Library/Logs/DiagnosticReports/Root* 2>/dev/null | head -80; exit 1; }; }
# The machine's screen starts out smaller than Root's window.
brew install --quiet displayplacer cliclick
screen=$(displayplacer list | sed -n 's/^Persistent screen id: //p' | head -1)
displayplacer "id:$screen res:1920x1080" || displayplacer list | grep 'res:' | tail -20 || true
trap 'killall Root 2>/dev/null || true' EXIT    # a window left behind covers the next tests
open /Applications/Root.app
sleep 12
running
picture mac-first-start    # it asks for the microphone, with its window open behind
allow() {
    for _ in 1 2 3; do
        osascript -e 'tell application "System Events" to tell process "UserNotificationCenter" to click button "Allow" of window 1' 2>/dev/null || break
        sleep 2
    done
}
size() { ask "get size of window \"${1:-Root}\""; }
place() { ask "get position of window \"$1\""; }
windows() { ask 'get name of every window whose subrole is not "AXUnknown"' ; }
allow
sleep 3
running
picture mac-start
# The guide says hello on the first start. Escape ends its walk and F4 turns it off.
osascript -e 'tell application "Root" to activate'
ask 'key code 53'
sleep 1
ask 'key code 118'
sleep 1

# What Soul finds Root by, which only this person's programs may read.
remote=~/Library/"Application Support/Shenaniganz/Root/remote.json"
[ "$(stat -f %Lp "$remote")" = 600 ] || { echo "Others can read how to reach Root"; exit 1; }
hello() {
  python3 - "$remote" <<'END'
import json, socket, sys
about = json.load(open(sys.argv[1]))
line = socket.create_connection(("127.0.0.1", about["port"]), 5)
line.sendall((json.dumps({"hello": "check", "v": about["v"], "token": about["token"]}) + "\n").encode())
state = json.loads(line.makefile().readline())
print("Root answers another program:", ", ".join(state)[:200])
END
}
hello
if lsof -nP -a -c Root -iTCP -sTCP:LISTEN | tail -n +2 | grep -v 127.0.0.1; then echo "Root listens to other computers"; exit 1; fi

# A new song, and every page of it.
cliclick c:721,433
ask 'keystroke "Beta"'
cliclick c:589,488
sleep 3
allow
sleep 2
running
picture mac-song
ls ~/Documents/"Root Projects" | grep -q Beta || { echo "The new song wasn't made"; exit 1; }

# Closing a window leaves Root in front, and not the program behind it.
infront() {
  sleep 2
  local front=$(osascript -e 'tell application "System Events" to name of first process whose frontmost is true')
  echo "After $1, $front is in front"
  [ "$front" = Root ] || { echo "Root isn't in front any more"; exit 1; }
}
ask 'key code 97 using shift down'      # Kiln in a window of its own
sleep 2
ask 'keystroke "w" using command down'
infront "putting a window back"
ask 'key code 101'
sleep 2
ask 'key code 101'
infront "putting all windows back"
ask 'keystroke "f" using {command down, control down}'
sleep 4
ask 'keystroke "f" using {command down, control down}'
infront "leaving full screen"
for keys in 'key code 122' 'keystroke "p" using command down' 'keystroke "e" using command down' 'key code 122' 'keystroke "p" using command down'; do
  ask "$keys"
  sleep 1
  ask 'key code 53'
  infront "closing a panel"
done

# Settings closes with its own red light.
ask 'keystroke "p" using command down'
sleep 2
picture mac-settings
IFS=', ' read -r x y <<< "$(place Settings)"
[ -n "$y" ] || { echo "Settings doesn't open"; exit 1; }
cliclick c:$((x + 22)),$((y + 22)) w:300
sleep 1
echo "After the light in Settings: $(windows)"
if windows | grep -q Settings; then echo "Settings doesn't close"; picture mac-settings-stuck; exit 1; fi

# An instrument, played from the keyboard.
ask 'key code 20'
sleep 1
cliclick c:957,391
sleep 1
ask 'key code 120'    # F2
osascript -e 'tell application "System Events" to key down "a"' -e 'delay 0.7' -e 'tell application "System Events" to key down shift' -e 'delay 0.7'
picture mac-playing
osascript -e 'tell application "System Events" to key up shift' -e 'tell application "System Events" to key up "a"'
ask 'key code 120'
ask 'keystroke "z" using command down'
sleep 1
number=0
for key in 18 19 20 21 23 22; do number=$((number + 1)); ask "key code $key"; sleep 2; picture "mac-page-$number"; done    # 1 to 6 on the keyboard
ask 'key code 122'    # F1
sleep 2
picture mac-keys
ask 'key code 53'
sleep 1

# A machine from the list, by double clicks from quick to slow. cliclick's own come too far apart to count as one.
cat > /tmp/twice.swift <<'END'
import CoreGraphics
import Foundation
let words = CommandLine.arguments.dropFirst().compactMap { Double($0) }, source = CGEventSource(stateID: .hidSystemState)    // x, y, and the milliseconds from press to press
for n in 1...2 { for kind in [CGEventType.leftMouseDown, .leftMouseUp] {
    let event = CGEvent(mouseEventSource: source, mouseType: kind, mouseCursorPosition: CGPoint(x: words[0], y: words[1]), mouseButton: .left)!
    event.setIntegerValueField(.mouseEventClickState, value: Int64(n))
    event.post(tap: .cghidEventTap)
    usleep(UInt32((kind == .leftMouseDown ? 0.35 : 0.65) * words[2] * 1000))
} }
END
swiftc -o /tmp/twice /tmp/twice.swift
ask 'key code 20'
sleep 1
for pace in 100 200 300; do
    cliclick m:555,290 w:300
    /tmp/twice 555 293 $pace
    sleep 2
    picture "mac-double-click-$pace"
    ask 'keystroke "z" using command down'
    sleep 1
done

# A plugin, and its own window.
ask "key code 20"
cliclick c:555,214
ask 'keystroke "AUDelay"'
sleep 1
cliclick m:555,290 w:300
/tmp/twice 555 293 150
sleep 6
picture mac-plugin
cliclick c:814,706
sleep 4
picture mac-plugin-window
running
ask 'keystroke "s" using command down'
sleep 1
song=$(find ~/Documents "$out" -name '*.root' | head -1)
[ -n "$song" ] || { echo "The new song wasn't made"; exit 1; }

# The edge of the window makes it smaller, and the green dot fills the screen.
before=$(size)
cliclick dd:1697,953 w:200 dm:1640,900 w:200 dm:1600,880 w:200 du:1600,880 w:400    # without the last wait, letting go sometimes gets lost
sleep 1
echo "Dragging the corner: from $before to $(size)"
[ "$before" != "$(size)" ] || { echo "The window can't be made smaller"; exit 1; }
cliclick c:291,106
sleep 4
picture mac-full-screen
full=$(size)
echo "Full screen: $full"
[ "$full" = "1920, 1080" ] || { echo "It doesn't fill the screen"; exit 1; }
cliclick c:66,25
sleep 4
echo "Back again: $(size)"

# Every program in its own window, joined by their magnets.
cliclick c:299,350
sleep 5
picture mac-apart
for name in Root Kiln Echo Stomp; do echo "$name: at $(place $name), $(size $name)"; done
root=$(place Root)
IFS=', ' read -r x y <<< "$(place Kiln)"
cliclick dd:$((x + 250)),$((y + 20)) w:200 dm:$((x + 230)),$((y + 40)) w:200 dm:$((x + 210)),$((y + 60)) w:200 du:$((x + 210)),$((y + 60)) w:400
sleep 1
picture mac-apart-moved
echo "Dragging Kiln: Root from $root to $(place Root), Kiln from $x, $y to $(place Kiln)"
[ "$root" != "$(place Root)" ] || { echo "Joined windows don't move together"; exit 1; }
IFS=', ' read -r x y <<< "$(place Root)"
cliclick c:$((x + 200)),$((y + 20))
sleep 1
away() { for name in Root Kiln Echo Stomp; do ask "get value of attribute \"AXMinimized\" of window \"$name\""; done | tr '\n' ' '; }
ask 'keystroke "m" using command down'
sleep 4
echo "Put away with Root: $(away)"
osascript -e 'tell application "System Events" to tell process "Root" to set value of attribute "AXMinimized" of window "Root" to false'
sleep 4
echo "And back: $(away)"
picture mac-apart-back
IFS=', ' read -r x y <<< "$(place Kiln)"
cliclick c:$((x + 250)),$((y + 20))
sleep 1
osascript -e 'tell application "System Events" to keystroke "w" using command down'
sleep 2
running
echo "After closing Kiln: $(windows)"
picture mac-closed-one
# From a window that fills the screen.
IFS=', ' read -r x y <<< "$(place Root)"
cliclick c:$((x + 50)),$((y + 20))
sleep 4
picture mac-apart-full
cliclick c:72,268
sleep 6
echo "Side by side again: $(windows)"
for name in Root Kiln Echo Stomp; do echo "$name: at $(place $name), $(size $name)"; done || true
picture mac-apart-again
IFS=', ' read -r x y <<< "$(place Root)"
cliclick c:$((x + 60)),$((y + 191))
sleep 3
if windows | grep -q Kiln; then cliclick c:$((x + 60)),$((y + 170)); sleep 3; fi    # the rows are lower in a small window
if windows | grep -q Kiln; then echo "They don't come back together"; picture mac-not-together; exit 1; fi
echo "All in one: $(windows)"
picture mac-together
ask 'keystroke "m" using command down'
sleep 2
[ "$(ask 'get value of attribute "AXMinimized" of window "Root"')" = true ] || echo "Cmd+M didn't minimise it"
ask 'keystroke "q" using command down'
sleep 4
if pgrep -xq Root; then echo "Root is still running after Cmd+Q"; picture mac-quit; exit 1; fi
[ ! -e "$remote" ] || { echo "Root left its way in behind"; exit 1; }

echo "Opening $song"
open "$song"    # double-clicking a song opens it in Root
sleep 8
running
picture mac-opened

# Root opens once. `open -n` is somebody starting a second copy on purpose.
number() { pgrep -x Root | wc -l | tr -d ' '; }
one() {
    for _ in $(seq 1 25); do [ "$(number)" = 1 ] && break; sleep 1; done
    [ "$(number)" = 1 ] || { echo "$(number) Roots are open after $1"; picture mac-not-once; exit 1; }
    echo "One Root is open after $1"
}
first=$(pgrep -x Root)
osascript -e 'tell application "System Events" to tell process "Root" to set value of attribute "AXMinimized" of window 1 to true'
osascript -e 'tell application "Finder" to activate'
sleep 3
open -n /Applications/Root.app
sleep 3
one "starting it again while it's put away"
[ "$(pgrep -x Root)" = "$first" ] || { echo "The second Root took the place of the first"; exit 1; }
[ "$(ask 'get value of attribute "AXMinimized" of window 1')" = false ] || { echo "Starting Root again leaves its window put away"; picture mac-not-once; exit 1; }
infront "starting it again"
picture mac-started-again
open -n /Applications/Root.app --args --program=kiln
sleep 3
one "starting it for Kiln"
picture mac-started-for-kiln
ask 'keystroke "q" using command down'
open -n /Applications/Root.app    # before the first has gone
sleep 6
one "closing it and starting it straight away"
[ "$(pgrep -x Root)" != "$first" ] || { echo "Root didn't close"; exit 1; }
running
# Two at the same moment.
killall Root; sleep 3
open -n /Applications/Root.app & open -n /Applications/Root.app & wait
sleep 6
one "starting it twice at once"
sleep 3
osascript -e 'tell application "System Events" to count windows of process "Root"'
killall Root

# Plugins, run by the app itself rather than by the tests.
tests=$(find "$build" -name RootTests -type f -perm +111 -print -quit 2>/dev/null || true)
[ -n "$tests" ] || exit 0
ROOT_APP="/Applications/Root.app/Contents/Helpers/Root Plugins.app/Contents/MacOS/Root Plugins" "$tests" "audio units"
