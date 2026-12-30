#!/bin/bash
# Changes only the page about installing in a finished download, so its tested programs stay as they are:
# installer/mac/repack.sh <Root|Soul> <old dmg> <its sha256> <new dmg>
set -euo pipefail
name=$1 old=$2 new=$4 here=$(cd "$(dirname "$0")" && pwd)
echo "$3  $old" | shasum -a 256 -c
page=$here/READ-ME-FIRST.txt; [ "$name" = Soul ] && page=$here/SOUL-READ-ME-FIRST.txt
mounted() { hdiutil attach -nobrowse -readonly "$1" | sed -n 's/.*\(\/Volumes\/.*\)/\1/p' | tail -1; }
work=$(mktemp -d) disk=$(mounted "$old")
ditto "$disk" "$work"
hdiutil detach "$disk" -quiet
rm -rf "$work/.Trashes" "$work/.fseventsd"
cp "$page" "$work/READ-ME-FIRST.txt"
rm -f "$new"
hdiutil create -volname "$name Beta" -srcfolder "$work" -format UDZO -ov -quiet "$new"

before=$(mounted "$old") after=$(mounted "$new")
differ=$(diff -rq --no-dereference "$before" "$after" | grep -v 'Trashes\|fseventsd' || true)
echo "$differ"
[ "$(echo "$differ" | wc -l)" -eq 1 ] && [[ $differ == *READ-ME-FIRST.txt* ]] || { echo "More than the page is different"; exit 1; }
for item in "$after"/*.app "$after"/*.vst3 "$after"/*.component; do codesign --verify --deep --strict "$item"; done
if grep -rIil 'dark tools' "$after"/*.txt "$after"/Licences "$after"/*.app/Contents/Info.plist; then echo "The old name is still there"; exit 1; fi
head -2 "$after/READ-ME-FIRST.txt"
hdiutil detach "$before" -quiet; hdiutil detach "$after" -quiet
shasum -a 256 "$new"
