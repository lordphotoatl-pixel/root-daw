#!/bin/bash
# Installs Soul's download the way a person would, and tries it: installer/mac/soul-check.sh <dmg> <folder for the pictures>
set -euo pipefail
trap 'killall Soul 2>/dev/null || true' EXIT
dmg=$1 out=$2
disk=$(hdiutil attach -nobrowse -readonly "$dmg" | sed -n 's/.*\(\/Volumes\/.*\)/\1/p' | tail -1)
ls -la "$disk"
ditto "$disk/Soul.app" /Applications/Soul.app
plugins=~/Library/Audio/Plug-Ins
mkdir -p "$plugins/VST3" "$plugins/Components"
ditto "$disk/Soul.vst3" "$plugins/VST3/Soul.vst3"
ditto "$disk/Soul.component" "$plugins/Components/Soul.component"
hdiutil detach "$disk" -quiet
app=/Applications/Soul.app/Contents
for binary in $app/MacOS/Soul $app/Helpers/node $app/Helpers/cloudflared "$plugins/VST3/Soul.vst3/Contents/MacOS/Soul" "$plugins/Components/Soul.component/Contents/MacOS/Soul"; do
    lipo "$binary" -verify_arch arm64 x86_64
    vtool -show-build "$binary" | grep -E 'architecture|minos'
done
$app/Helpers/node --version
arch -x86_64 $app/Helpers/node --version || echo "The Intel half of Node.js didn't start here"
$app/Helpers/cloudflared --version
plutil -p $app/Info.plist
# The server that people can run on their own Mac.
$app/Helpers/node $app/Resources/server/soul-server.mjs --host=0.0.0.0 --port=8787 --client=$app/Resources/server/pages --data="$(mktemp -d)" > "$out/soul-server.txt" 2>&1 &
server=$!
for i in $(seq 1 60); do curl -fs http://127.0.0.1:8787/api/hello && break; sleep 0.5; done
echo " after about $((i / 2)) seconds"
cat "$out/soul-server.txt"
curl -fs http://127.0.0.1:8787/ | grep -q "<title>" || { echo "The server has no pages for friends"; exit 1; }
kill $server

killall -9 AudioComponentRegistrar 2>/dev/null || true
auval -v aufx Soul Dktl > "$out/soul-auval.log" 2>&1 || { tail -40 "$out/soul-auval.log"; echo "The Audio Unit doesn't pass Apple's own check"; exit 1; }
echo "The Audio Unit passes Apple's own check"

ask() { osascript -e 'tell application "Soul" to activate' ; osascript -e "tell application \"System Events\" to tell process \"Soul\" to $1"; }
picture() { screencapture -x "$out/$1.png"; }
running() { pgrep -xq Soul || { echo "Soul closed by itself"; cat ~/Library/Logs/DiagnosticReports/Soul* 2>/dev/null | head -80; exit 1; }; }
size() { ask 'get size of window "Soul"'; }
place() { ask 'get position of window "Soul"'; }
brew install --quiet displayplacer cliclick
screen=$(displayplacer list | sed -n 's/^Persistent screen id: //p' | head -1)
displayplacer "id:$screen res:1920x1080" || true
open /Applications/Soul.app
sleep 12
running
picture soul-start
ps -Ao %cpu,rss,comm | grep -E 'Soul|WebKit' || true

first=$(size)
IFS=', ' read -r x y <<< "$(place)"
echo "The window: $first at $x, $y"
cliclick dd:$((x + 300)),$((y + 18)) w:300 dm:$((x + 280)),$((y + 40)) w:200 dm:$((x + 260)),$((y + 60)) w:200 dm:$((x + 240)),$((y + 68)) w:200 du:$((x + 240)),$((y + 68)) w:400
sleep 1
echo "Dragged by its top to $(place)"
[ "$(place)" != "$x, $y" ] || { picture soul-stuck; echo "The window can't be moved"; exit 1; }
IFS=', ' read -r x y <<< "$(place)"
cliclick dc:$((x + 300)),$((y + 18)) w:400
sleep 2
picture soul-filled
echo "Double-clicked: $(size)"
[ "$(size)" != "$first" ] || { echo "A double click doesn't fill the screen"; exit 1; }
ask 'keystroke "f" using {command down, control down}'
sleep 2
echo "Back again: $(size)"
[ "$(size)" = "$first" ] || { echo "It doesn't go back to its size"; exit 1; }
IFS=', ' read -r x y <<< "$(place)"
IFS=', ' read -r w h <<< "$(size)"
cliclick dd:$((x + w - 2)),$((y + h - 2)) w:200 dm:$((x + w - 60)),$((y + h - 40)) w:200 dm:$((x + w - 120)),$((y + h - 80)) w:200 du:$((x + w - 120)),$((y + h - 80)) w:400
sleep 1
echo "Dragged by its corner: $(size)"
[ "$(size)" != "$first" ] || { echo "The window can't be made smaller"; exit 1; }
picture soul-smaller
ask 'keystroke "m" using command down'
sleep 2
[ "$(osascript -e 'tell application "System Events" to tell process "Soul" to get value of attribute "AXMinimized" of window "Soul"')" = true ] || echo "Cmd+M didn't minimise it"
osascript -e 'tell application "System Events" to tell process "Soul" to set value of attribute "AXMinimized" of window "Soul" to false'
sleep 2
running
ask 'keystroke "w" using command down'
sleep 4
if pgrep -xq Soul; then picture soul-quit; echo "Soul is still running after Cmd+W, with no plugin open"; exit 1; fi
# An invite clicked in a browser, with Soul closed. macOS looks up by itself which program such a link belongs to, so the copy that was just built steps aside.
register=/System/Library/Frameworks/CoreServices.framework/Frameworks/LaunchServices.framework/Support/lsregister
find "$PWD" -type d -name Soul.app -prune -exec $register -u {} \; || true
$register -f /Applications/Soul.app
open 'soulstudio://join/https/some-words.trycloudflare.com/Ab_-5678901234567890/pin'
sleep 12
running
[ "$(ps -Ao comm | grep -c '/Applications/Soul.app/Contents/MacOS/Soul$')" = 1 ] || { ps -Ao comm | grep Soul; echo "The link didn't open the installed Soul"; exit 1; }
picture soul-invite
ask 'keystroke "w" using command down'
sleep 4
echo "Everything a person does first works"
