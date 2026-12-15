#!/bin/sh
# Before every deploy of the relay worker: the 0.4.1 release's worker and this one, played the same
# lockstep rooms, room-list requests and every HTTPS request a 0.4.1 game makes (notes, leaderboards,
# daily, raid, bingo: compat.mjs); then this one's health counts (/health: health.mjs). Exit 0 when they
# answer the same and the counts are right.
set -e
here=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
git -C "$here" show v0.4.1:port/relay/src/index.js > "$tmp/old.mjs"
cp "$here/../src/index.js" "$tmp/new.mjs"
node "$here/compat.mjs" "$tmp/old.mjs" "$tmp/new.mjs" > "$tmp/out.txt" || { cat "$tmp/out.txt"; exit 1; }
grep -E "events|boards:|ROOM LIST|DIFFERS|FRAMED|framed host|SPLIT|split host|NOTES|GUARDS|guards:|ROGUE|rogue boards:|TAKES|takes:|CODES|codes:" "$tmp/out.txt"
node "$here/health.mjs" "$tmp/new.mjs" > "$tmp/health.txt" || { cat "$tmp/health.txt"; exit 1; }
cat "$tmp/health.txt"
# /health, /health.json and /budget read through the front door, also over a 0.6.0 relay's storage (its 1101)
node "$here/health_http.mjs" "$here/../src/index.js"
# the hub lobbies (0.6.0) and the hubs' share of the day: this worker alone (no older one has them)
node "$here/hub.mjs" "$here/../src/index.js"
# letters from friends (0.6.0): this worker alone
node "$here/mail.mjs" "$here/../src/index.js"
# paper echoes (0.6.0): this worker alone
node "$here/echoes.mjs" "$here/../src/index.js"
# the weekend goal (the next release): this worker alone
node "$here/goal.mjs" "$here/../src/index.js"
