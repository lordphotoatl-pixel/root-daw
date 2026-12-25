#!/bin/bash
# Makes Root-Mac-Beta.dmg from a finished build: installer/mac/package.sh <build folder>
set -euo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
build=$(cd "$1" && pwd)
disk=$(mktemp -d)/Root
mkdir "$disk"

copy() {
    local made
    made=$(find "$build" -type d -name "$1" -path '*_artefacts*' -print -quit)
    [ -e "$made/Contents/MacOS/${1%.*}" ] || { echo "$1 wasn't built"; exit 1; }
    ditto "$made" "$disk/$1"
}
copy "Root.app"
copy "Root Bridge.vst3"
copy "Root Bridge.component"
# The names of functions inside, which nobody needs, take up a third of it.
helper="Root.app/Contents/Helpers/Root Plugins.app"
strip -x "$disk/Root.app/Contents/MacOS/Root" "$disk/$helper/Contents/MacOS/Root Plugins" 2>/dev/null
# Not signed with an Apple developer account. Apple chips still want a signature of some kind.
for item in "$helper" "Root.app" "Root Bridge.vst3" "Root Bridge.component"; do
    codesign --force --deep --sign - "$disk/$item"
    codesign --verify --deep --strict "$disk/$item"
done

cp "$here/installer/mac/READ-ME-FIRST.txt" "$here/LICENSE" "$disk/"
mv "$disk/LICENSE" "$disk/LICENSE.txt"
mkdir "$disk/Licences"
cp "$here/assets/fonts/OFL.txt" "$disk/Licences/Inter font.txt"
cp "$here/third_party/lame/COPYING" "$disk/Licences/LAME.txt"
cp "$here/third_party/alac/LICENSE" "$disk/Licences/ALAC.txt"
cp "$here/third_party/opus/COPYING" "$disk/Licences/Opus.txt"
cp "$here/third_party/faad2/COPYING" "$disk/Licences/FAAD2.txt"
cp "$here/third_party/LICENCES.txt" "$disk/Licences/Open-source parts.txt"
# The guide is written for Windows. Its shortcuts and its first page differ on a Mac.
sed -e '/^Run Root-Setup.exe/,/^Choose "More info"/c\
The Mac version is a beta. READ-ME-FIRST.txt has how to install it.' \
    -e '/^ *ASIO gives the shortest delay/d' \
    -e '/^ *AAC uses the encoder in Windows/d' \
    -e 's/Ctrl+Tab to the next panel/Control+Tab to the next panel/' \
    -e 's/^F5 to F8  .*/&\
On a Mac laptop, hold fn for the F keys (fn+F2 to play from the keyboard). fn with an arrow is Page Up, Page Down, Home and End./' \
    -e 's/Ctrl+Z \/ Y   Undo \/ redo/Cmd+Z        Undo (with Shift: redo)/' \
    -e 's/Ctrl+wheel     /Cmd+wheel      /; s/Ctrl+\([^ ]*\( \/ [A-Z]\)*\)  /Cmd+\1   /g; s/Ctrl+/Cmd+/g; s/Hold Alt/Hold Option/' \
    -e 's/VST3 plugins on your computer/VST3 and Audio Unit plugins on your Mac/' \
    "$here/GUIDE.txt" > "$disk/GUIDE.txt"
if grep -nE 'Ctrl|ASIO|\.exe|Windows( [0-9]|'"'"'s?|[.,])|[a-z] Windows' "$disk/GUIDE.txt"; then echo "The guide still talks about Windows"; exit 1; fi

ln -s /Applications "$disk/Applications"
ln -s /Library/Audio/Plug-Ins/VST3 "$disk/VST3 folder"
ln -s /Library/Audio/Plug-Ins/Components "$disk/Components folder"
rm -f Root-Mac-Beta.dmg
hdiutil create -volname "Root Beta" -srcfolder "$disk" -format UDZO -ov -quiet Root-Mac-Beta.dmg
