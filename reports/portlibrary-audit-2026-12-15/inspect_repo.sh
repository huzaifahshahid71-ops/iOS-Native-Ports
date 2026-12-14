#!/usr/bin/env bash
# Inspect one upstream GitHub repo without executing any of its content.
# Usage: inspect_repo.sh <url> <outdir>
set -u
url="$1"; out="$2"
path=$(echo "$url" | sed -E 's#https://github.com/##')
slug=$(echo "$path" | sed 's#/#__#')
dest="/home/claude/upstream/$slug"
meta="$out/$slug"
[ -f "$meta/done" ] && exit 0
mkdir -p "$meta"
export GIT_TERMINAL_PROMPT=0
if ! timeout 60 git ls-remote --symref "$url" > "$meta/ls-remote.txt" 2> "$meta/ls-remote.err"; then
  echo "MISSING" > "$meta/status"; touch "$meta/done"; exit 0
fi
echo "OK" > "$meta/status"
branch=$(awk '/^ref:/ && $3=="HEAD"{sub("refs/heads/","",$2); print $2}' "$meta/ls-remote.txt")
echo "$branch" > "$meta/branch"
(grep 'refs/tags/' "$meta/ls-remote.txt" | grep -v '\^{}' | sed 's#.*refs/tags/##' > "$meta/tags.txt") || true
if ! git -C "$dest" rev-parse HEAD >/dev/null 2>&1; then
  rm -rf "$dest"
  timeout 300 git clone -q --depth 1 --filter=blob:none --no-checkout "$url" "$dest" 2> "$meta/clone.err" || { echo "CLONE_FAIL" > "$meta/status"; touch "$meta/done"; exit 0; }
fi
git -C "$dest" log -1 --format='%H %cI' > "$meta/head.txt" 2>/dev/null
git -C "$dest" ls-tree -r --name-only HEAD > "$meta/tree.txt" 2>/dev/null
sha=$(cut -d' ' -f1 "$meta/head.txt")
raw="https://raw.githubusercontent.com/$path/$sha"
grep -iE '^(LICEN[CS]E[^/]*|COPYING[^/]*|README[^/]*|\.gitmodules|UNLICENSE[^/]*)$' "$meta/tree.txt" | while read -r f; do
  safe=$(echo "$f" | tr '/ ' '__')
  curl -s -m 30 --max-filesize 400000 -o "$meta/file__$safe" "$raw/$(printf '%s' "$f" | sed 's/ /%20/g')"
done
grep -E '(project\.pbxproj|(^|/)CMakeLists\.txt|ios[^/]*\.cmake|Info\.plist(\.in)?|^\.github/workflows/[^/]+\.ya?ml|(^|/)project\.yml|Package\.swift)$' "$meta/tree.txt" \
  | awk -F/ '{print NF" "$0}' | sort -n | cut -d' ' -f2- | head -25 | while read -r f; do
  curl -s -m 30 --max-filesize 3000000 "$raw/$(printf '%s' "$f" | sed 's/ /%20/g')" \
   | grep -nE 'IPHONEOS_DEPLOYMENT_TARGET|CMAKE_OSX_DEPLOYMENT_TARGET|MinimumOSVersion|deploymentTarget|\.iOS\(|SDKROOT = iphoneos|CMAKE_SYSTEM_NAME.*iOS|xcodebuild|ARCHS|runs-on: *macos' \
   | head -12 | sed "s#^#$f:#" >> "$meta/buildhints.txt"
done
touch "$meta/done"
exit 0
