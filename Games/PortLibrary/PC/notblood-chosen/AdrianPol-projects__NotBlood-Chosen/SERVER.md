# Running your own NotBlood Chosen server

NotBlood Chosen can play over the internet **without port forwarding** on the players' side. For that you run a small server, the **relay**, on any machine that's always on and reachable: a Raspberry Pi, a home server, a NAS with Docker, or a cheap VPS. The same server also hosts a **live dashboard** that shows the running games in a web browser, and **the game itself for web browsers** at `/play/`.

A server is **private** (everybody enters its address and key in the game) or **public** (`PUBLIC=1`: anybody can play without a key, see [A public server](#a-public-server)). A game build can have a public server built in (`CHOSEN_PUBLIC_SERVER` in `source/blood/src/chosen.h`); then players who leave SERVER empty use that one.

## How it works

```
 host's game  ──WebSocket──►  relay  ◄──WebSocket──  joining players' games
                               │
                               └──►  dashboard in a web browser (same key)
```

- **Lobbies:**
  - The host's game opens a WebSocket connection to the relay and creates a **lobby**.
  - The other games ask the relay for the lobby list and join one.
  - Every game makes only an outgoing connection, so no router needs open ports except the server's own.
- **Game traffic:**
  - The game still uses its normal network code (ENet, the same as LAN games), but every UDP packet is wrapped in a WebSocket message and passed through the relay.
  - Packets from the host carry the number of the player they're meant for. Packets to the host carry the number of the player they came from. The relay only forwards them and doesn't run the game.
- **Bots:** in online games the host's computer plays the bots, and their moves travel with the host's own. The server doesn't know or care about bots.
- **The key:**
  - Everything needs the **server key**.
  - The game and the browser prove they know it by answering a random challenge with HMAC-SHA256(key, challenge), so the key itself is never sent.
  - After 10 wrong keys in 10 minutes, that address is locked out until the 10 minutes are over.
- **The dashboard:**
  - Games send small stats messages: players, health, armor, weapons, keys, positions and the level's walls.
  - The dashboard draws lobbies, player cards, a live map (like the in-game Tab map) and an event list.
  - It has a big-screen mode and a "Blood" look.
  - Finished games go into a history.
- **LAN games on the dashboard:** a LAN game can show up on the dashboard too. In MULTIPLAYER > ONLINE, turn on SHOW MY LAN GAMES ON THE DASHBOARD on the host's machine.

The relay is one Python file (`server/relay.py`, using aiohttp) and the dashboard is three static files (`server/static/`). It needs very little memory and CPU: a Raspberry Pi 3 or 4 is plenty.

## The web version at /play/

The relay also serves NotBlood Chosen for web browsers: open `http://<server>/play/` on an iPad, a phone or any computer.

- **Installing:** it installs like an app (iPad: Share → Add to Home Screen) and then works offline.
- **Game files:** players pick their own Blood files once, and the files stay in their browser.
- **Online play:** works like in the other versions, through this server and with its key, and plays together with PC, Mac, Android and iPad players.
- **LAN games:** not possible in a browser.

The relay downloads the web build by itself:
- **When:** when it starts, every hour, and when someone opens the page (at most every 10 minutes).
- **When:** when it starts and every hour.
- **What:** the `-web.zip` of the newest release of NotBlood-Chosen on GitHub. Nothing to do when a new version comes out.
- **Where:** it's kept in the data volume, next to the history.
- **Without it:** the page is the only part that needs no key. To turn it off, set `WEB_UPDATE_HOURS=0` and delete `web/` from the volume.

Pages and installing as an app need **https**. A Cloudflare tunnel or Caddy with a real domain gives you that; plain `http://` on a home network works for playing in a tab. See [platform/Web/README.md](platform/Web/README.md) for how the port works.

## The map editor at /mapmaker

`http://<server>/mapmaker` is Blood Map Maker, a map editor that works in any browser, phones included ([tools/mapeditor](tools/mapeditor/README.md)). It needs no key: it's only a page, the maps stay on the player's device.

## Map Studio at /mapstudio

`http://<server>/mapstudio` is Blood Map Studio ([tools/mapstudio](tools/mapstudio/README.md)): maps described as rooms, doors, links and templates, checked, walked in 3D. Its **In the game** button hands the map to the browser version of the game on the same server (`/play/?testmap=1`), which starts it with your Blood files already in that browser. Like the map maker it needs no key.

## Map Studio for AI agents at /mcp

`https://<server>/mcp` is Map Studio's MCP server, for AI agents that make maps (Claude Code, Claude Desktop, or
any client that speaks MCP over HTTP). Add it once instead of setting up the tools on every computer:

```sh
claude mcp add --transport http blood-maps https://<server>/mcp
```

- **Files:** it never reads or writes the server's files. Scripts and maps come in the request, and what it
  builds is kept in memory for two hours behind download links (`/mcp/files/...`).
- **Load on the server:** 120 requests a minute from one address, at most 4 MB a request. Node.js runs it inside
  the relay's container.
- **A token:** put `MSMAP_MCP_TOKEN=<token>` in `server.env` to require one, then add the server with
  `--header "Authorization: Bearer <token>"`.
- **Turning it off:** `MAPSTUDIO_MCP=0` in `server.env`.



- A machine that stays on: Linux, macOS, Windows with WSL, or a Raspberry Pi.
- **Docker** with the compose plugin (recommended), or Python 3.10+ with `pip install aiohttp`.
- A way for players to reach it. Pick one:
  - **Only your home network:** nothing more is needed.
  - **Internet, port forwarding on the server's router:** forward one TCP port to the server.
  - **Internet, no port forwarding at all:** a Cloudflare Tunnel (free) with your own domain.
  - **A VPS:** it already has a public address.

The game talks plain `ws://` (no TLS), so the game connection has to be reachable over plain HTTP. The dashboard works over both http and https.

## Setup with Docker (recommended)

1. Get the server files:
   ```sh
   git clone --depth 1 https://github.com/AdrianPol-projects/NotBlood-Chosen.git
   cd NotBlood-Chosen/server
   ```
2. Make a key. Anything works; short is easier to type on a phone:
   ```sh
   echo "BLOOD_KEY=$(openssl rand -hex 6)" > server.env
   cat server.env
   ```
3. Choose who can reach it. `docker-compose.yml` publishes the relay on `127.0.0.1:8099`, which only works for a reverse proxy on the same machine (see the internet options below). For a home network without a proxy, change the `ports:` line to:
   ```yaml
       ports:
         - "8099:8080"
   ```
4. Start it:
   ```sh
   docker compose up -d --build
   docker logs -f notblood-relay
   ```
   It restarts by itself after a reboot (`restart: unless-stopped`). The history of games is kept in the Docker volume `relay-data`.
5. Check it: open `http://<server-address>:8099/` in a browser and enter the key. You should see the empty dashboard.

### Without Docker

```sh
cd NotBlood-Chosen/server
python3 -m pip install aiohttp
mkdir -p data
BLOOD_KEY=yourkey PORT=8099 DATA_DIR=./data python3 relay.py
```

To keep it running, use a systemd service, `tmux`, or the Windows task scheduler.

## A public server

Add to `server.env`:
```sh
PUBLIC=1             # games need no key: anybody can host and join lobbies
PUBLIC_DASHBOARD=0   # 1: the dashboard needs no key either (everybody can watch every game)
```
Keep `BLOOD_KEY` set: it's what opens the dashboard while `PUBLIC_DASHBOARD=0`.

**Room for the key holders.** A public server is free for anybody, but to keep the machine fast it
limits the games of players without the key, and whoever has the key always gets in:

```sh
PUBLIC_MAX_LOBBIES=6        # lobbies hosted without the key at the same time (then: "try again later")
PUBLIC_MAX_CONNECTIONS=120  # games connected without the key (of 200); the rest stay free for key holders
```

A player enters the key in MULTIPLAYER > ONLINE > KEY (on a public server it is optional). Their
lobbies don't count against the limit, and players without the key can still join them.

**Joining a running game.** The host's lobby says who may join once the game runs: `open`
(anybody), `ask` (the host is asked and says yes or no; the player waits up to a minute) or `closed`
(only before the game starts). Games that don't say get the site's default: `open` for `SITE=duke3d`
(EDuke32 takes players at any time), `closed` otherwise (`DROP_IN=1` makes it `open`). Blood's and
Shadow Warrior's network games have a fixed set of players, so their lobbies close when the game starts.

On a public server:
- **Private lobbies:** a host who fills in LOBBY PASSWORD gets a lobby only players with the same password can join. The server only ever sees a hash of the password, and 10 wrong passwords lock an address out for 10 minutes, like wrong keys.
- **Chat:** everybody in a lobby can chat on the waiting screen. At most 8 lines per 10 seconds per player.
- **Shared maps:** the user map of a game is uploaded to the server when the game starts (at most 2 MB per map, 48 MB for all lobbies together) and checked by `mapcheck.py` before anybody gets it. It's forgotten when the lobby closes.
- **Limits:** 200 connections, 24 per address, 50 lobbies (the constants at the top of `relay.py`). A Raspberry Pi 4 handles that easily; the game traffic is small (a few KB/s per player).

`python3 mapcheck.py FILE.MAP` checks maps by hand.

## Connecting from the game

MULTIPLAYER > ONLINE:

| Field | What to enter |
| --- | --- |
| SERVER | `192.168.1.20:8099` (home network), `my.domain.com` (proxy or tunnel on port 80) or `ws://host:port/ws`. Without a port the game uses 80. |
| SERVER KEY | the `BLOOD_KEY` from `server.env` (anything on a public server) |
| LOBBY NAME | any name for your game |
| LOBBY PASSWORD | empty for an open lobby; the host's password makes it private, joining players type the same |
| PLAYERS | how many people the lobby waits for |

The host picks **HOST A LOBBY** and sets up the game as usual: map, mode, BOTS, teams. The others pick **FIND LOBBIES** or **JOIN LOBBY BY NAME**. The game remembers the server and key.

Everybody needs the same NotBlood Chosen version (the lobby list shows each lobby's version and mod), the same Blood files, and the same add-ons and mods.

## Reaching it from the internet

**Option A: port forwarding on the server's router.**
1. Publish the port on all addresses (`"8099:8080"`, as in step 3 above).
2. Forward TCP 8099 on the router to the server.
3. Players enter `your-public-ip:8099`, or a dynamic DNS name such as DuckDNS.

**Option B: a reverse proxy (Caddy or nginx) on the same machine.** Keep `127.0.0.1:8099` and pass a hostname through. WebSockets must be passed through, and `/ws` has to work over plain http.

Caddy (`http://` in front keeps it on plain HTTP; Caddy passes WebSockets through by itself):
```
http://blood.example.com {
    reverse_proxy 127.0.0.1:8099
}
```

nginx:
```nginx
server {
    listen 80;
    server_name blood.example.com;
    location / {
        proxy_pass http://127.0.0.1:8099;
        proxy_http_version 1.1;
        proxy_set_header Upgrade $http_upgrade;
        proxy_set_header Connection "upgrade";
        proxy_read_timeout 120s;
    }
}
```

**Option C: Cloudflare Tunnel, no open ports at all.**
1. Install `cloudflared` and create a tunnel: `cloudflared tunnel create blood`.
2. Add an ingress rule (`hostname: blood.example.com`, `service: http://127.0.0.1:8099`) and route the DNS name: `cloudflared tunnel route dns blood blood.example.com`.
3. In the Cloudflare dashboard, leave **Always Use HTTPS** off for that hostname, because the game uses plain `ws://`.
4. Add `TRUST_PROXY=1` to `server.env` and run `docker compose up -d`. Behind the tunnel every connection comes from 127.0.0.1, and with this setting the relay uses Cloudflare's `CF-Connecting-IP` header for the per-address limits and the wrong-key lockout. **Only** set it when the relay can't be reached except through Cloudflare, or anyone could fake their address.

## Settings

In `server.env`:

| Variable | Default | Meaning |
| --- | --- | --- |
| `BLOOD_KEY` | (none, required) | the server key for games and the dashboard |
| `TRUST_PROXY` | `0` | `1`: use `CF-Connecting-IP` (Cloudflare only) |
| `PORT` | `8080` | the port inside the container (or of `relay.py`) |
| `DATA_DIR` | `/data` | where the game history (and the web version) is kept |
| `WEB_UPDATE_HOURS` | `1` | how often to look for a new web version; `0`: never download it |
| `WEB_PAGE_CHECK_MINUTES` | `10` | how often opening the page may also look for one; `0`: only on the timer |
| `WEB_REPO` | `AdrianPol-projects/NotBlood-Chosen` | the GitHub repository whose newest release has the web version |
| `WEB_DIR` | `$DATA_DIR/web` | where the web version is kept |
| `PUBLIC` | `0` | `1`: games need no key ([A public server](#a-public-server)) |
| `PUBLIC_DASHBOARD` | `0` | `1`: the dashboard needs no key either |
| `SITE` | `blood` | which game's site: `blood`, `duke3d` ([Duke3D Chosen](https://github.com/AdrianPol-projects/Duke3D-Chosen)) or `sw` ([SW Chosen](https://github.com/AdrianPol-projects/ShadowWarrior-Chosen)): the name, the dashboard's weapons and keys, and whose web version `/play/` serves |
| `DROP_IN` | `1` for `duke3d`, else `0` | the join policy of lobbies whose game doesn't send one: `1` open, `0` closed |
| `PUBLIC_MAX_LOBBIES` | `6` | public server: lobbies hosted without the key at the same time |
| `PUBLIC_MAX_CONNECTIONS` | `120` | public server: games connected without the key |
| `GITHUB_TOKEN` | (none) | a token that may read `WEB_REPO`, when that repository is private |

Built-in limits: 200 connections, 24 per address, 50 lobbies. A player who doesn't answer for 45 seconds is dropped.

To change the key, edit `server.env` and run `docker compose up -d`. Players then enter the new key.

## Updating

```sh
cd NotBlood-Chosen && git pull && cd server && docker compose up -d --build
```

You can automate this with a cron job or systemd timer that runs the same commands every few minutes. Rebuild only when `git pull` brought changes in `server/`.

## Logs and troubleshooting

- `docker logs notblood-relay` has a line for every lobby and player. When a player leaves, it says why (left, connection lost, no answer for 45 s, the host left), how long they played, their ping (average and worst), and pauses longer than a second.
- `http://<server>/healthz` answers `{"ok": true, ...}` with the number of lobbies when the relay runs.
- **"Connecting..." never finishes:** check the address and port, and that `/ws` is reachable over plain http (not forced to https).
- **Wrong key:** after 10 wrong tries in 10 minutes that address is locked out for the rest of the 10 minutes. Wait, or restart the container.
- **Versions differ:** everybody needs the same NotBlood Chosen version.
- **Lag:** the relay adds the trip to the server and back. A server close to the players (same country) keeps it low, and the dashboard can show each player's ping (settings: "Ping to the server").
- **Testing:** `server/test_relay.py` tests the protocol against a running server, and `server/simulate.py` sends a fake game so the dashboard has something to show.

## Security notes

- The container runs as an unprivileged user with a read-only file system, no Linux capabilities and 256 MB of memory at most.
- Only people with the key can create or join lobbies or see the dashboard. Treat the key like a password for your friends.
- The game connection isn't encrypted (plain WebSocket). Nothing secret is sent: the key itself never crosses the network, only the answer to a one-time challenge.
