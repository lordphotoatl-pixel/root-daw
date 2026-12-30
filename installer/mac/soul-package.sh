#!/bin/bash
# Makes Soul-Mac-Beta.dmg from a finished build: installer/mac/soul-package.sh <build folder>
set -euo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
build=$(cd "$1" && pwd)
work=$(mktemp -d)
disk=$work/Soul
mkdir "$disk"

copy() {
    local made
    made=$(find "$build" -type d -name "$1" -path '*_artefacts*' -print -quit)
    [ -e "$made/Contents/MacOS/${1%.*}" ] || { echo "$1 wasn't built"; exit 1; }
    ditto "$made" "$disk/$1"
}
for item in Soul.app Soul.vst3 Soul.component; do
    copy $item
    strip -x "$disk/$item/Contents/MacOS/Soul" 2>/dev/null
done

# Node.js, for the server that people can run on their own Mac. Nodejs.org has one for each kind of chip.
version=$(curl -fsSL https://nodejs.org/dist/index.json | python3 -c 'import json, sys; print(next(n["version"] for n in json.load(sys.stdin) if n["version"].startswith("v24.")))')
curl -fsSL "https://nodejs.org/dist/$version/SHASUMS256.txt" -o "$work/sums"
for chip in arm64 x64; do
    name=node-$version-darwin-$chip
    curl -fsSL "https://nodejs.org/dist/$version/$name.tar.gz" -o "$work/$name.tar.gz"
    (cd "$work" && grep " $name.tar.gz\$" sums | shasum -a 256 -c -)
    tar -xzf "$work/$name.tar.gz" -C "$work" "$name/bin/node"
done
mkdir -p "$disk/Soul.app/Contents/Helpers" "$disk/Soul.app/Contents/Resources/server"
lipo -create "$work"/node-*/bin/node -output "$disk/Soul.app/Contents/Helpers/node"
strip -x "$disk/Soul.app/Contents/Helpers/node" 2>/dev/null
cp "$here/soul/dist-server/soul-server.mjs" "$disk/Soul.app/Contents/Resources/server/"
cp -R "$here/soul/dist" "$disk/Soul.app/Contents/Resources/server/pages"    # what friends get who only have a browser

# Cloudflare's program that makes a link to a studio on this Mac: the version in soul/native/cloudflared.ps1, only if it's exactly what
# it was when it was chosen, and still with Cloudflare's own signature.
version=$(sed -n "s/^\$version = '\([0-9.]*\)'.*/\1/p" "$here/soul/native/cloudflared.ps1")
[ "$version" = 2026.12.2 ] || { echo "cloudflared is $version now: put its Mac sums here too"; exit 1; }
for chip in arm64:9a01239dc2fbdb1af4b7ea7230db612069ae2e6a2ca4466ee70e18b04b7156e3 amd64:f64432dc7b116f78f70853900cc2bb2fd8bc2d9b38acd704b23dcdce2cacfa97; do
    name=cloudflared-darwin-${chip%:*}
    mkdir "$work/$name"
    curl -fsSL "https://github.com/cloudflare/cloudflared/releases/download/$version/$name.tgz" -o "$work/$name.tgz"
    echo "${chip#*:}  $work/$name.tgz" | shasum -a 256 -c -
    tar -xzf "$work/$name.tgz" -C "$work/$name" cloudflared
    codesign --verify --strict -R='anchor apple generic and certificate leaf[subject.OU] = "68WVV388M8"' "$work/$name/cloudflared"
done
lipo -create "$work"/cloudflared-*/cloudflared -output "$disk/Soul.app/Contents/Helpers/cloudflared"
chmod 755 "$disk/Soul.app/Contents/Helpers/cloudflared"

# Not signed with an Apple developer account. Apple chips still want a signature of some kind.
codesign --force --sign - "$disk/Soul.app/Contents/Helpers/node"
for item in Soul.app Soul.vst3 Soul.component; do
    codesign --force --sign - "$disk/$item"
    codesign --verify --deep --strict "$disk/$item"
done

cp "$here/installer/mac/SOUL-READ-ME-FIRST.txt" "$disk/READ-ME-FIRST.txt"
cp "$here/LICENSE" "$disk/LICENSE.txt"
cp -R "$here/soul/native/licences" "$disk/Licences"
sed -i '' '/WebView2/d' "$disk/Licences/README.txt"
# The guide is written for Windows.
sed -e 's/^1\. Start Soul from the Start menu\./1. Open Soul from Applications (READ-ME-FIRST.txt has how to install it)./' \
    -e 's/F11 fills your whole/Full screen fills your whole/' \
    -e "s/It's a VST3 effect\./It's a VST3 effect and an Audio Unit./" \
    -e "/^- Windows may warn you about the installer/c\\
- The Mac version is a beta." \
    -e '/^Windows Settings, Apps, Soul, Uninstall/,$c\
Drag Soul from Applications to the Trash, and Soul.vst3 and Soul.component from Library/Audio/Plug-Ins. Your account'"'"'s sign-in\
stays in the Library folder of your home folder, in Shenaniganz/Soul, and projects you opened stay in Documents/Soul,\
until you delete them.' \
    "$here/soul/GUIDE.txt" > "$disk/GUIDE.txt"
if grep -nE 'Windows|Ctrl|F11|APPDATA|Start menu|\.exe' "$disk/GUIDE.txt"; then echo "The guide still talks about Windows"; exit 1; fi

ln -s /Applications "$disk/Applications"
ln -s /Library/Audio/Plug-Ins/VST3 "$disk/VST3 folder"
ln -s /Library/Audio/Plug-Ins/Components "$disk/Components folder"
rm -f Soul-Mac-Beta.dmg
hdiutil create -volname "Soul Beta" -srcfolder "$disk" -format UDZO -ov -quiet Soul-Mac-Beta.dmg
