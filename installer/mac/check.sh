#!/bin/bash
# Installs the download the way a person would, and tries it: installer/mac/check.sh <dmg> <folder for the pictures>
set -euo pipefail
dmg=$1 out=$2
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
brew install --quiet displayplacer || true
screen=$(displayplacer list | sed -n 's/^Persistent screen id: //p' | head -1)
displayplacer "id:$screen res:1920x1080" || displayplacer list | grep 'res:' | tail -20 || true
open /Applications/Root.app
sleep 12
running
picture mac-first-start    # it asks for the microphone, with its window open behind
osascript -e 'tell application "System Events" to tell process "UserNotificationCenter" to click button "Allow" of window 1' || echo "Couldn't press Allow"
sleep 5
running
picture mac-start
ask "get {name, position, size} of windows"

echo '{}' > "$out/song.root"
open "$out/song.root"    # double-clicking a song opens it in Root
sleep 5
running
picture mac-song
ask "get {name, position, size} of windows"
for key in 3 4 5; do ask "keystroke \"$key\""; sleep 2; picture "mac-page-$key"; done
running
ask 'keystroke "m" using command down'
sleep 2
echo "Minimised: $(ask 'get value of attribute "AXMinimized" of windows')"
ask 'keystroke "q" using command down'
sleep 4
picture mac-quit
if pgrep -xq Root; then echo "Root is still running after Cmd+Q"; fi
rm "$out/song.root"
