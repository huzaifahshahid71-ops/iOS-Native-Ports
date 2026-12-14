#!/usr/bin/env python3
"""Online relay and live game dashboard of NotBlood Chosen, Duke3D Chosen and SW Chosen (SITE=...).

Games can't reach each other directly over the internet (routers, NAT), so every player opens one
WebSocket to this server and the game's normal network traffic is passed through it:

  host game  <-- ws -->  relay  <-- ws -->  joining games

The game still runs its usual ENet (UDP) connection, only tunnelled: each WebSocket binary frame
carries one UDP datagram. Frames from the host start with the id of the player they are meant
for; frames to the host start with the id of the player they came from.

The same connection carries live game stats (players, health, weapons, positions, the level's
walls) which the dashboard at / shows in a browser.

Everything needs the server key: game and browser prove they know it by answering a random
challenge with HMAC-SHA256(key, challenge), so the key itself never crosses the network.
With PUBLIC=1 games need no key (a public server anybody can play on); lobbies can still be
private, with a password of their own. The dashboard keeps asking for the key unless
PUBLIC_DASHBOARD=1 as well.

Lobbies also carry chat, and the host's own map: a host playing a user map hands the file to the
relay, which checks it (mapcheck.py) and gives it to the players who don't have it.
"""

import asyncio
import base64
import hashlib
import hmac
import html
import json
import logging
import os
import re
import secrets
import shutil
import struct
import time
from collections import deque
from pathlib import Path

from aiohttp import WSMsgType, web

from mapcheck import MapError, check_map

PROTOCOL = 1

KEY = os.environ.get("BLOOD_KEY", os.environ.get("GAME_KEY", ""))
PUBLIC = os.environ.get("PUBLIC", "0") == "1"                      # games need no key
PUBLIC_DASHBOARD = os.environ.get("PUBLIC_DASHBOARD", "0") == "1"  # neither does the dashboard
# A public server keeps room for the people who have its key: players without it may host at most
# PUBLIC_MAX_LOBBIES lobbies and use at most PUBLIC_MAX_CONNECTIONS connections; key holders can always
# host and connect (up to MAX_LOBBIES and MAX_CONNECTIONS).
PUBLIC_MAX_LOBBIES = int(os.environ.get("PUBLIC_MAX_LOBBIES", "6"))
PUBLIC_MAX_CONNECTIONS = int(os.environ.get("PUBLIC_MAX_CONNECTIONS", "120"))
JOIN_ASK_TIMEOUT = 60  # a player asking to join a running game waits this long for the host's answer
JOIN_POLICIES = ("closed", "ask", "open")
PORT = int(os.environ.get("PORT", "8080"))
DATA_DIR = Path(os.environ.get("DATA_DIR", "/data"))
STATIC_DIR = Path(__file__).resolve().parent / "static"

MAX_CONNECTIONS = 200
MAX_CONNECTIONS_PER_IP = 24
MAX_LOBBIES = 50
MAX_GAME_FRAME = 64 * 1024
MAX_STATS = 256 * 1024
MAX_MAP = 4 * 1024 * 1024
MAX_MAP_FILE = 2 * 1024 * 1024      # a user map handed on to the players (Blood's biggest are ~0.5 MB)
MAX_MAP_FILES_TOTAL = 48 * 1024 * 1024
MAP_WAIT = 20                       # a player asking for the map before the host's upload arrived waits this long
CHAT_MAX = 120
CHAT_KEEP = 30
CHAT_PER_10S = 8
AUTH_TIMEOUT = 15
HISTORY_KEEP = 100
DASH_INTERVAL = 0.2
PING_INTERVAL = 2.0     # WebSocket ping to every game: measures its ping and notices dead connections
DEAD_AFTER = 45         # no pong for this long: the game is gone (ENet itself gives up after ~30 s)
SEND_QUEUE_MAX = 4000   # game packets waiting for one player; beyond that they are dropped (ENet resends)
PAUSE_LOG = 2.0         # a player whose packets stop for this long during a game gets a log line
# Behind Cloudflare (and Caddy) every connection comes from 127.0.0.1; with TRUST_PROXY=1 the real
# address is taken from CF-Connecting-IP, which Cloudflare sets itself. X-Forwarded-For is never
# used: its first entry is whatever the client put there.
TRUST_PROXY = os.environ.get("TRUST_PROXY", "0") == "1"

log = logging.getLogger("relay")

NAME_RE = re.compile(r"^[A-Za-z0-9 _.\-]{1,24}$")
MAP_NAME_RE = re.compile(r"^[A-Za-z0-9_.\-]{1,60}\.[Mm][Aa][Pp]$")
SHA_RE = re.compile(r"^[0-9a-f]{64}$")
WALL_CHARS = str.maketrans("", "", "0123456789,- ")


def clean_name(s, limit=24):
    s = "".join(c for c in s if c.isprintable() and c not in "\t\r\n")
    return s.strip()[:limit]


def client_ip(request):
    if TRUST_PROXY:
        ip = request.headers.get("CF-Connecting-IP", "").strip()
        if ip:
            return ip
    return request.remote or "?"


def fmt_duration(sec):
    sec = int(sec)
    return "%dh%02dm" % (sec // 3600, sec % 3600 // 60) if sec >= 3600 else "%dm%02ds" % (sec // 60, sec % 60)


class Guard:
    """Connection counting and failed-key lockout, per IP."""

    def __init__(self):
        self.conns = {}
        self.total = 0
        self.failures = {}

    def locked(self, ip):
        now = time.time()
        f = [t for t in self.failures.get(ip, []) if now - t < 600]
        self.failures[ip] = f
        return len(f) >= 10

    def fail(self, ip):
        self.failures.setdefault(ip, []).append(time.time())

    def enter(self, ip):
        if self.total >= MAX_CONNECTIONS or self.conns.get(ip, 0) >= MAX_CONNECTIONS_PER_IP:
            return False
        self.total += 1
        self.conns[ip] = self.conns.get(ip, 0) + 1
        return True

    def leave(self, ip):
        self.total -= 1
        self.conns[ip] -= 1
        if not self.conns[ip]:
            del self.conns[ip]


guard = Guard()


class Lobby:
    def __init__(self, name, kind, host, max_players, host_name, mod, version):
        self.name = name
        self.kind = kind  # "online": joinable through the relay; "lan": stats only
        self.host = host
        self.max_players = max_players
        self.host_name = host_name
        self.mod = mod
        self.version = version
        self.clients = {}  # id -> Conn
        self.next_id = 1
        self.state = "waiting"
        self.created = time.time()
        self.started = None
        self.stats = None
        self.stats_time = 0
        self.map = None
        self.map_id = None
        self.levels = []
        self.player_names = set()
        self.net_log = {}  # player name -> connection summary of players who left (for the history)
        self.password = ""  # sha256 of the lobby password (hex), "" for an open lobby
        self.bots = 0
        self.chat = deque(maxlen=CHAT_KEEP)  # (time, name, text)
        self.map_file = None  # (file name, sha256, bytes) of the host's user map
        self.trusted = False  # hosted by someone with the server key
        # joining while the game runs: "closed" (only before it starts), "ask" (the host decides), "open"
        self.join_policy = "open" if DROP_IN else "closed"
        self.join_requests = {}  # request id -> (Conn, player name)
        self.next_request = 1

    def conns(self):
        return ([self.host] if self.host else []) + list(self.clients.values())

    def net(self):
        """Ping of each player to this server, for the dashboard (online lobbies only)."""
        if self.kind != "online":
            return None
        return {c.player_name: c.net_summary() for c in self.conns() if c.rtt_n}

    def summary(self):
        return {
            "name": self.name,
            "kind": self.kind,
            "host": self.host_name,
            "players": [self.host_name] + [c.player_name for c in self.clients.values()],
            "bots": self.bots,
            "private": bool(self.password),
            "priority": self.trusted,
            "join": self.join_policy,
            "user_map": self.map_file[0] if self.map_file else None,
            "chat": [list(c) for c in self.chat],
            "max": self.max_players,
            "state": self.state,
            "mod": self.mod,
            "version": self.version,
            "created": self.created,
            "started": self.started,
            "map_id": self.map_id,
            "stats": self.stats,
            "stats_age": round(time.time() - self.stats_time, 1) if self.stats_time else None,
            "net": self.net(),
        }


class Relay:
    def __init__(self):
        self.lobbies = {}  # lower case name -> Lobby
        self.dashboards = set()
        self.public_conns = 0  # games connected without the key (public server)
        self.history = []
        self.history_file = DATA_DIR / "history.json"
        try:
            self.history = json.loads(self.history_file.read_text())[-HISTORY_KEEP:]
        except Exception:
            self.history = []

    def save_history(self):
        try:
            DATA_DIR.mkdir(parents=True, exist_ok=True)
            tmp = self.history_file.with_suffix(".tmp")
            tmp.write_text(json.dumps(self.history))
            tmp.replace(self.history_file)
        except Exception as e:
            log.warning("could not save history: %s", e)

    def map_files_size(self):
        return sum(len(l.map_file[2]) for l in self.lobbies.values() if l.map_file)

    def close_lobby(self, lobby):
        lobby.map_file = None
        if self.lobbies.get(lobby.name.lower()) is lobby:
            del self.lobbies[lobby.name.lower()]
        if lobby.started:
            players = sorted(lobby.player_names)
            net = dict(lobby.net_log)
            if lobby.kind == "online":
                for c in lobby.conns():
                    net.setdefault(c.player_name, c.net_summary(final=True))
            self.history.append({
                "name": lobby.name, "kind": lobby.kind, "host": lobby.host_name, "players": players,
                "mod": lobby.mod, "started": lobby.started, "ended": time.time(),
                "levels": lobby.levels[-20:],
                "final": lobby.stats,
                "net": net or None,
            })
            self.history = self.history[-HISTORY_KEEP:]
            self.save_history()
        log.info("lobby %r closed", lobby.name)

    def snapshot(self, with_key=True):
        """with_key False: what the public page shows (the lobbies hosted with the key stay hidden)."""
        return {
            "op": "state",
            "time": time.time(),
            "lobbies": [l.summary() for l in self.lobbies.values() if with_key or not l.trusted],
        }


relay = Relay()


class Conn:
    """One game's WebSocket.

    Everything sent to a game goes through its own queue and writer task, so a slow or stalled
    player never holds up the loop that reads (and passes on) another player's packets."""

    def __init__(self, ws, ip):
        self.ws = ws
        self.ip = ip
        self.lobby = None
        self.lobby_name = None
        self.peer_id = 0
        self.player_name = ""
        self.is_host = False
        self.trusted = False         # knows the server key (priority on a public server)
        self.counted_public = False
        self.join_request = None     # (lobby, request id) while waiting for a host to let it in
        self.queue = deque()
        self.wake = asyncio.Event()
        self.closing = False
        self.writer = asyncio.create_task(self.write_loop())
        # connection quality, logged when the game leaves and kept in the game history
        self.opened = time.time()
        self.reason = "connection closed"
        self.frames_in = self.frames_out = self.bytes_in = self.bytes_out = 0
        self.dropped = 0
        self.last_frame = None
        self.max_pause = 0.0
        self.pauses = 0
        self.rtt = 0.0
        self.rtt_sum = 0.0
        self.rtt_n = 0
        self.rtt_max = 0.0
        self.last_pong = time.monotonic()
        self.chat_times = deque(maxlen=CHAT_PER_10S)

    def push(self, item):
        if not self.closing:
            self.queue.append(item)
            self.wake.set()

    async def text(self, *fields):
        self.push("\t".join(str(f) for f in fields))

    async def binary(self, data):
        if len(self.queue) >= SEND_QUEUE_MAX:
            self.dropped += 1  # this game stopped reading; ENet sends lost packets again
            return
        self.frames_out += 1
        self.bytes_out += len(data)
        self.push(data)

    async def write_loop(self):
        try:
            while True:
                while not self.queue:
                    self.wake.clear()
                    if self.closing:
                        return
                    await self.wake.wait()
                item = self.queue.popleft()
                if isinstance(item, (bytes, bytearray)):
                    await self.ws.send_bytes(item)
                else:
                    await self.ws.send_str(item)
        except Exception:
            pass  # the connection is gone; its reader notices

    async def finish(self):
        """Send what is still queued (like host_left), then stop the writer."""
        self.closing = True
        self.wake.set()
        try:
            await asyncio.wait_for(asyncio.shield(self.writer), 5)
        except Exception:
            self.writer.cancel()

    def got_frame(self, size, playing):
        now = time.monotonic()
        self.frames_in += 1
        self.bytes_in += size
        if playing and self.last_frame is not None:
            pause = now - self.last_frame
            if pause >= 1.0:
                self.pauses += 1
                if pause > self.max_pause:
                    self.max_pause = pause
                if pause >= PAUSE_LOG:
                    log.info("%s: no game packets for %.1f s (lobby %r)", self.player_name, pause, self.lobby_name)
        self.last_frame = now

    def got_pong(self, data):
        now = time.monotonic()
        self.last_pong = now
        if len(data) == 8:
            rtt = (now - struct.unpack("!d", data)[0]) * 1000
            if 0 <= rtt < 60000:
                self.rtt = rtt
                self.rtt_sum += rtt
                self.rtt_n += 1
                self.rtt_max = max(self.rtt_max, rtt)

    def net_summary(self, final=False):
        d = {"ping": round(self.rtt), "avg": round(self.rtt_sum / self.rtt_n) if self.rtt_n else None,
             "max": round(self.rtt_max), "pauses": self.pauses, "dropped": self.dropped}
        if final:
            d.update(reason=self.reason, online=round(time.time() - self.opened),
                     longest_pause=round(self.max_pause, 1), packets_in=self.frames_in, packets_out=self.frames_out)
        return d

    def describe(self):
        parts = ["online %s" % fmt_duration(time.time() - self.opened)]
        if self.rtt_n:
            parts.append("ping avg %d ms, max %d ms" % (self.rtt_sum / self.rtt_n, self.rtt_max))
        parts.append("%d packets in, %d out" % (self.frames_in, self.frames_out))
        if self.pauses:
            parts.append("%d pauses over 1 s, longest %.1f s" % (self.pauses, self.max_pause))
        if self.dropped:
            parts.append("%d packets dropped because the game stopped reading" % self.dropped)
        return ", ".join(parts)


async def ping_loop(conn):
    while not conn.ws.closed:
        await asyncio.sleep(PING_INTERVAL)
        if time.monotonic() - conn.last_pong > DEAD_AFTER:
            conn.reason = "no answer for %d s" % DEAD_AFTER
            await conn.ws.close(code=1001, message=b"no answer")
            return
        try:
            await conn.ws.ping(struct.pack("!d", time.monotonic()))
        except Exception:
            return


async def authenticate(ws, ip, public=False):
    """Challenge/response with the server key. Returns (the rest of the answer, whether the peer knows
    the key) when it may come in (on a public server anybody may), None when not."""
    nonce = secrets.token_hex(16)
    await ws.send_str("challenge\t" + nonce + ("\tpublic" if public else ""))
    try:
        msg = await ws.receive(timeout=AUTH_TIMEOUT)
    except asyncio.TimeoutError:
        return None
    if msg.type != WSMsgType.TEXT:
        return None
    fields = msg.data.split("\t")
    if len(fields) < 2 or fields[0] != "auth":
        return None
    want = hmac.new(KEY.encode(), nonce.encode(), hashlib.sha256).hexdigest()
    knows_key = bool(KEY) and hmac.compare_digest(want, fields[1].strip().lower())
    if public:
        # anybody may play; who knows the key gets priority (see PUBLIC_MAX_LOBBIES)
        return fields[2:], knows_key
    if not knows_key:
        guard.fail(ip)
        await ws.send_str("error\tWrong server key")
        return None
    return fields[2:], True


async def game_ws(request):
    ip = client_ip(request)
    if guard.locked(ip) or not guard.enter(ip):
        raise web.HTTPTooManyRequests()
    # autoping off: pongs are read below to measure each game's ping
    ws = web.WebSocketResponse(max_msg_size=MAX_MAP + 1024, heartbeat=None, autoping=False)
    await ws.prepare(request)
    conn = Conn(ws, ip)
    pinger = None
    try:
        auth = await authenticate(ws, ip, PUBLIC)
        if auth is None:
            return ws
        extra, conn.trusted = auth
        proto = extra[0] if extra else ""
        if not conn.trusted and relay.public_conns >= PUBLIC_MAX_CONNECTIONS:
            await conn.text("error", "The public server is busy right now - try again in a while")
            return ws
        if not conn.trusted:
            relay.public_conns += 1
            conn.counted_public = True
        if proto != str(PROTOCOL):
            await conn.text("error", "Server protocol %d, game protocol %s - update the game or the server" % (PROTOCOL, proto))
            return ws
        await conn.text("ok", PROTOCOL)
        pinger = asyncio.create_task(ping_loop(conn))
        async for msg in ws:
            if msg.type == WSMsgType.BINARY:
                await on_game_binary(conn, msg.data)
            elif msg.type == WSMsgType.TEXT:
                if not await on_game_text(conn, msg.data):
                    conn.reason = "left the game"
                    break
            elif msg.type == WSMsgType.PONG:
                conn.got_pong(msg.data)
            elif msg.type == WSMsgType.PING:
                await ws.pong(msg.data)
            elif msg.type == WSMsgType.ERROR:
                conn.reason = "connection error: %s" % (ws.exception() or "unknown")
                break
            else:
                break
        if conn.reason == "connection closed" and ws.close_code is not None:
            conn.reason = ("closed by the game" if ws.close_code in (1000, 1001)
                           else "connection lost (code %s)" % ws.close_code)
    except Exception as e:
        conn.reason = "connection error: %s" % e
    finally:
        if pinger:
            pinger.cancel()
        if conn.counted_public:
            relay.public_conns -= 1
        await drop_conn(conn)
        await conn.finish()
        guard.leave(ip)
    return ws


async def drop_conn(conn):
    if conn.join_request:  # was waiting for a host's answer
        wanted, rid = conn.join_request
        conn.join_request = None
        if wanted.join_requests.pop(rid, None) and wanted.host:
            await wanted.host.text("join_cancel", rid)
    lobby = conn.lobby
    if not lobby:
        if conn.lobby_name:  # its lobby was closed by the host leaving
            log.info("%s disconnected from lobby %r: %s; %s", conn.player_name, conn.lobby_name, conn.reason, conn.describe())
        return
    conn.lobby = None
    if conn.is_host:
        log.info("%s (host) left lobby %r: %s; %s", conn.player_name, lobby.name, conn.reason, conn.describe())
        relay.close_lobby(lobby)
        for waiting, _ in list(lobby.join_requests.values()):
            waiting.join_request = None
            await waiting.text("error", "The host left")
        lobby.join_requests.clear()
        for c in list(lobby.clients.values()):
            c.lobby = None
            c.reason = "the host left"
            await c.text("host_left")
            asyncio.create_task(close_after_flush(c))
    else:
        lobby.clients.pop(conn.peer_id, None)
        if lobby.kind == "online":
            lobby.net_log[conn.player_name] = conn.net_summary(final=True)
        if lobby.host:
            await lobby.host.text("peer_leave", conn.peer_id)
        log.info("%s left lobby %r: %s; %s", conn.player_name, lobby.name, conn.reason, conn.describe())


async def complete_join(lobby, conn, player):
    while lobby.next_id in lobby.clients or lobby.next_id == 0:
        lobby.next_id = lobby.next_id % 255 + 1
    conn.peer_id = lobby.next_id
    lobby.next_id = lobby.next_id % 255 + 1
    conn.lobby, conn.player_name, conn.lobby_name = lobby, player, lobby.name
    lobby.clients[conn.peer_id] = conn
    lobby.player_names.add(player)
    log.info("%s joined lobby %r as %d%s", player, lobby.name, conn.peer_id, " (game running)" if lobby.state != "waiting" else "")
    await lobby.host.text("peer_join", conn.peer_id, player)
    await conn.text("joined", lobby.name, conn.peer_id, lobby.host_name)


async def join_request_timeout(lobby, rid):
    await asyncio.sleep(JOIN_ASK_TIMEOUT)
    req = lobby.join_requests.pop(rid, None)
    if req:
        req[0].join_request = None
        if lobby.host:
            await lobby.host.text("join_cancel", rid)
        await req[0].text("error", "The host didn't answer")


async def close_after_flush(conn):
    await conn.finish()
    await conn.ws.close()


async def on_game_binary(conn, data):
    lobby = conn.lobby
    if not lobby or lobby.kind != "online" or len(data) > MAX_GAME_FRAME:
        return
    conn.got_frame(len(data), lobby.state == "playing")
    if conn.is_host:
        if len(data) < 2:
            return
        target = lobby.clients.get(data[0])
        if target:
            await target.binary(data[1:])
    else:
        await lobby.host.binary(bytes([conn.peer_id]) + data)


async def on_game_text(conn, text):
    f = text.split("\t")
    cmd = f[0]
    lobby = conn.lobby

    if cmd == "list":
        lines = ["lobbies"]
        for l in relay.lobbies.values():
            if l.kind != "online":
                continue
            # players are people only; bots are counted on their own (older games read the first 7 fields)
            lines.append("\t".join(str(x) for x in (
                l.name, l.host_name, 1 + len(l.clients), l.max_players, l.state, l.mod, l.version,
                l.bots, 1 if l.password else 0, l.map_file[0] if l.map_file else "", l.join_policy)))
        conn.push("\n".join(lines))

    elif cmd in ("host", "report") and not lobby:
        # host <lobby> <max players> <player name> <mod> <game version>
        if len(f) < 6:
            await conn.text("error", "Bad request")
            return True
        name, player, mod, version = clean_name(f[1]), clean_name(f[3], 16), clean_name(f[4], 64), clean_name(f[5], 64)
        try:
            max_players = max(2, min(8, int(f[2])))
        except ValueError:
            max_players = 2
        if not NAME_RE.match(name):
            await conn.text("error", "Lobby names can use letters, digits, space, _ . -")
            return True
        if name.lower() in relay.lobbies:
            await conn.text("error", "A lobby called '%s' already exists" % name)
            return True
        if len(relay.lobbies) >= MAX_LOBBIES:
            await conn.text("error", "Too many lobbies on this server")
            return True
        if PUBLIC and not conn.trusted and sum(1 for l in relay.lobbies.values() if not l.trusted) >= PUBLIC_MAX_LOBBIES:
            await conn.text("error", "The public server has %d games running, its most - try again later "
                            "(or enter the server key: key holders can always host)" % PUBLIC_MAX_LOBBIES)
            return True
        password = f[6].strip().lower() if len(f) > 6 and cmd == "host" else ""
        if password and not SHA_RE.match(password):
            await conn.text("error", "Bad request")
            return True
        lobby = Lobby(name, "online" if cmd == "host" else "lan", conn, max_players, player or "Host", mod, version)
        lobby.player_names.add(lobby.host_name)
        lobby.password = password
        lobby.trusted = conn.trusted
        # host ... <password hash> <joining while it runs: closed|ask|open> (older games: the site's default)
        if len(f) > 7 and f[7].strip().lower() in JOIN_POLICIES:
            lobby.join_policy = f[7].strip().lower()
        relay.lobbies[name.lower()] = lobby
        conn.lobby, conn.is_host, conn.player_name, conn.lobby_name = lobby, True, lobby.host_name, lobby.name
        log.info("%s %s %slobby %r (%d players, mod %r, %s) from %s", lobby.host_name,
                 "hosts" if cmd == "host" else "reports", "private " if password else "", name, max_players, mod, version, conn.ip)
        await conn.text("hosted", name)

    elif cmd == "join" and not lobby:
        # join <lobby> <player name> <mod> <game version>
        if len(f) < 5:
            await conn.text("error", "Bad request")
            return True
        lobby = relay.lobbies.get(clean_name(f[1]).lower())
        player, mod, version = clean_name(f[2], 16) or "Player", clean_name(f[3], 64), clean_name(f[4], 64)
        if not lobby or lobby.kind != "online":
            await conn.text("error", "No lobby called '%s'" % clean_name(f[1]))
            return True
        if version != lobby.version:
            await conn.text("error", "The host runs %s, you run %s - everybody needs the same version" % (lobby.version, version))
            return True
        if mod != lobby.mod:
            await conn.text("error", "The host plays with mod '%s', you have '%s'" % (lobby.mod or "none", mod or "none"))
            return True
        running = lobby.state != "waiting"
        if running and lobby.join_policy == "closed":
            await conn.text("error", "That game has already started (its host doesn't take players during the game)")
            return True
        if 1 + len(lobby.clients) >= lobby.max_players:
            await conn.text("error", "That lobby is full")
            return True
        if lobby.password:
            given = f[5].strip().lower() if len(f) > 5 else ""
            if not given:
                await conn.text("error", "This lobby is private - enter its password")
                return True
            if not hmac.compare_digest(given, lobby.password):
                guard.fail(conn.ip)
                await conn.text("error", "Wrong lobby password")
                return True
        if running and lobby.join_policy == "ask":
            if conn.join_request:
                return True
            # the host decides (join_request / join_answer); the player waits for "joined" or an error
            rid = lobby.next_request
            lobby.next_request = lobby.next_request % 9999 + 1
            lobby.join_requests[rid] = (conn, player)
            conn.join_request = (lobby, rid)
            log.info("%s asks to join the running game in lobby %r", player, lobby.name)
            await lobby.host.text("join_request", rid, player)
            await conn.text("join_wait", lobby.name, JOIN_ASK_TIMEOUT)
            asyncio.create_task(join_request_timeout(lobby, rid))
            return True
        await complete_join(lobby, conn, player)

    elif cmd == "join_answer" and lobby and conn.is_host and len(f) >= 3:
        # join_answer <request id> yes|no
        try:
            rid = int(f[1])
        except ValueError:
            return True
        req = lobby.join_requests.pop(rid, None)
        if not req:
            return True
        player_conn, player = req
        player_conn.join_request = None
        if f[2].strip().lower() != "yes":
            log.info("%s: the host of %r said no", player, lobby.name)
            await player_conn.text("error", "The host didn't let you in")
        elif 1 + len(lobby.clients) >= lobby.max_players:
            await player_conn.text("error", "That lobby is full")
        else:
            await complete_join(lobby, player_conn, player)

    elif cmd == "join_policy" and lobby and conn.is_host and len(f) >= 2:
        if f[1].strip().lower() in JOIN_POLICIES:
            lobby.join_policy = f[1].strip().lower()

    elif cmd == "state" and lobby and conn.is_host and len(f) >= 2:
        state = clean_name(f[1], 32)
        if state == "playing" and not lobby.started:
            lobby.started = time.time()
        lobby.state = state

    elif cmd == "stats" and lobby and conn.is_host and len(f) >= 2:
        if len(f[1]) <= MAX_STATS:
            try:
                stats = json.loads(f[1])
            except ValueError:
                return True
            if isinstance(stats, dict):
                lobby.stats = stats
                lobby.stats_time = time.time()
                if not lobby.started:
                    lobby.started = time.time()
                for p in stats.get("players", []):
                    if isinstance(p, dict) and isinstance(p.get("name"), str):
                        lobby.player_names.add(p["name"][:16])
                level = stats.get("level")
                if isinstance(level, str) and (not lobby.levels or lobby.levels[-1] != level):
                    lobby.levels.append(level[:64])

    elif cmd == "map" and lobby and conn.is_host and len(f) >= 3:
        # a flat list of numbers; checked without parsing it, which would hold up the packets
        # of every game for a moment on a big level
        walls = f[2]
        if len(walls) <= MAX_MAP and walls[:1] == "[" and walls[-1:] == "]" and not walls[1:-1].translate(WALL_CHARS):
            lobby.map = walls
            lobby.map_id = clean_name(f[1], 64)
            for d in list(relay.dashboards):
                if d.watching == lobby.name:
                    asyncio.create_task(d.send_map(lobby))

    elif cmd == "bots" and lobby and conn.is_host and len(f) >= 2:
        try:
            lobby.bots = max(0, min(7, int(f[1])))
        except ValueError:
            pass

    elif cmd == "chat" and lobby and len(f) >= 2:
        text = "".join(ch for ch in f[1] if ch >= " ")[:CHAT_MAX].strip()
        now = time.monotonic()
        if not text:
            return True
        if len(conn.chat_times) == CHAT_PER_10S and now - conn.chat_times[0] < 10:
            await conn.text("chat", "", "(slow down - wait a moment)")
            return True
        conn.chat_times.append(now)
        lobby.chat.append((round(time.time()), conn.player_name, text))
        for c in lobby.conns():
            await c.text("chat", conn.player_name, text)

    elif cmd == "mapfile" and lobby and lobby.kind == "online" and len(f) >= 4:
        # mapfile <file name> <sha256> <base64>: the user map of the game about to start
        await store_map_file(conn, lobby, f[1], f[2].lower(), f[3])

    elif cmd == "getmap" and lobby and lobby.kind == "online" and len(f) >= 2:
        # getmap <file name> [<sha256 of the player's own copy>]
        asyncio.create_task(send_map_file(conn, lobby, f[1], f[2].lower() if len(f) > 2 else ""))

    elif cmd == "ping":
        await conn.text("pong", *f[1:2])

    elif cmd == "bye":
        return False

    return True


async def store_map_file(conn, lobby, name, sha, data64):
    if not MAP_NAME_RE.match(name) or not SHA_RE.match(sha) or len(data64) > (MAX_MAP_FILE * 4) // 3 + 8:
        await conn.text("mapfile_error", name, "This map can't be shared (name or size)")
        return
    if lobby.map_file and lobby.map_file[0].lower() == name.lower() and lobby.map_file[1] == sha:
        await conn.text("mapfile_ok", name)
        return
    try:
        data = base64.b64decode(data64, validate=True)
    except ValueError:
        await conn.text("mapfile_error", name, "Bad request")
        return
    if hashlib.sha256(data).hexdigest() != sha:
        await conn.text("mapfile_error", name, "The map arrived damaged")
        return
    old = len(lobby.map_file[2]) if lobby.map_file else 0
    if relay.map_files_size() - old + len(data) > MAX_MAP_FILES_TOTAL:
        await conn.text("mapfile_error", name, "The server has no room for more maps right now")
        return
    try:
        # off the event loop: other games' packets keep flowing while a big map is checked
        summary = await asyncio.get_running_loop().run_in_executor(None, check_map, data)
    except MapError as e:
        log.info("%s's map %s refused: %s", conn.player_name, name, e)
        await conn.text("mapfile_error", name, "The map is damaged: %s" % e)
        return
    if conn.lobby is not lobby:
        return
    lobby.map_file = (name, sha, data)
    log.info("%s shares map %s in lobby %r (%d bytes, %s)", conn.player_name, name, lobby.name, len(data), summary)
    await conn.text("mapfile_ok", name)


async def send_map_file(conn, lobby, name, have_sha):
    deadline = time.monotonic() + MAP_WAIT
    while not (lobby.map_file and lobby.map_file[0].lower() == name.lower()):
        if time.monotonic() > deadline or conn.lobby is not lobby:
            await conn.text("map_none", name)
            return
        await asyncio.sleep(0.25)
    fname, sha, data = lobby.map_file
    if have_sha == sha:
        await conn.text("map_same", fname)
        return
    log.info("sending map %s to %s (lobby %r)", fname, conn.player_name, lobby.name)
    await conn.text("map_data", fname, sha, base64.b64encode(data).decode())


class Dash:
    def __init__(self, ws):
        self.ws = ws
        self.watching = None
        self.sent_map = None
        self.busy = False  # an update is still on its way to this browser
        self.trusted = False  # knows the server key: also sees the lobbies hosted with it

    async def send_str(self, text, timeout=10):
        if not self.ws.closed:
            try:
                await asyncio.wait_for(self.ws.send_str(text), timeout)
            except asyncio.TimeoutError:
                await self.ws.close()  # a browser that can't keep up reconnects on its own
            except Exception:
                pass

    async def send(self, obj):
        await self.send_str(json.dumps(obj, separators=(",", ":")))

    async def send_map(self, lobby):
        if lobby.map and self.sent_map != (lobby.name, lobby.map_id) and not self.ws.closed:
            self.sent_map = (lobby.name, lobby.map_id)
            await self.send_str('{"op":"map","lobby":%s,"map_id":%s,"walls":%s}' % (
                json.dumps(lobby.name), json.dumps(lobby.map_id), lobby.map), timeout=60)

    async def push(self, snap):
        try:
            await self.send_str(snap, timeout=5)
            if self.watching:
                lobby = relay.lobbies.get(str(self.watching).lower())
                if lobby and (self.trusted or not lobby.trusted):
                    await self.send_map(lobby)
        finally:
            self.busy = False


async def dash_ws(request):
    ip = client_ip(request)
    if guard.locked(ip) or not guard.enter(ip):
        raise web.HTTPTooManyRequests()
    ws = web.WebSocketResponse(max_msg_size=64 * 1024, heartbeat=30)
    await ws.prepare(request)
    dash = Dash(ws)
    try:
        auth = await authenticate(ws, ip, PUBLIC_DASHBOARD)
        if auth is None:
            return ws
        dash.trusted = auth[1]
        await dash.send({"op": "ok", "key": dash.trusted, "history": relay.history[-30:]})
        relay.dashboards.add(dash)
        async for msg in ws:
            if msg.type != WSMsgType.TEXT:
                continue
            try:
                req = json.loads(msg.data)
            except ValueError:
                continue
            if req.get("op") == "watch":
                dash.watching = req.get("lobby")
                dash.sent_map = None
                lobby = relay.lobbies.get(str(dash.watching).lower())
                if lobby and (dash.trusted or not lobby.trusted):
                    await dash.send_map(lobby)
            elif req.get("op") == "history":
                await dash.send({"op": "history", "history": relay.history[-30:]})
    finally:
        relay.dashboards.discard(dash)
        guard.leave(ip)
    return ws


async def dash_pusher(app):
    async def loop():
        while True:
            await asyncio.sleep(DASH_INTERVAL)
            if not relay.dashboards:
                continue
            snaps = {k: json.dumps(relay.snapshot(k), separators=(",", ":")) for k in (True, False)}
            # each browser on its own: a slow one (a phone on a bad network) skips updates
            # instead of holding up the others
            for d in list(relay.dashboards):
                if not d.ws.closed and not d.busy:
                    d.busy = True
                    asyncio.create_task(d.push(snaps[d.trusted]))
    task = asyncio.create_task(loop())
    yield
    task.cancel()


def asset_version():
    """Changes with the dashboard files, so caches (Cloudflare keeps .js for hours) never serve old ones."""
    h = hashlib.sha256()
    for name in ("app.js", "style.css"):
        h.update((STATIC_DIR / name).read_bytes())
    return h.hexdigest()[:12]


INDEX_HTML = None

# One relay program serves the sites of all the Chosen games. SITE picks the name, the download
# links, the dashboard's weapon and key names and (unless WEB_REPO says otherwise) where the web
# version comes from; the game traffic and the stats work the same way for all of them.
SITES = {
    "blood": {"name": "NotBlood", "brand": "NOTBLOOD", "repo": "AdrianPol-projects/NotBlood-Chosen",
              "files": "Blood files", "game": "NotBlood", "drop_in": False},
    "duke3d": {"name": "Duke3D Chosen", "brand": "DUKE3D", "repo": "AdrianPol-projects/Duke3D-Chosen",
               "files": "DUKE3D.GRP", "game": "Duke Nukem 3D", "drop_in": True},
    "sw": {"name": "SW Chosen", "brand": "SHADOW WARRIOR", "repo": "AdrianPol-projects/ShadowWarrior-Chosen",
           "files": "SW.GRP", "game": "Shadow Warrior", "drop_in": False},
    "halflife": {"name": "Half-Life Chosen", "brand": "HALF-LIFE", "repo": "AdrianPol-projects/Halflife-chosen",
                 "files": "valve folder", "game": "Half-Life", "drop_in": True},
    "doom": {"name": "Doom Chosen", "brand": "DOOM", "repo": "AdrianPol-projects/Doom-Chosen",
             "files": "IWAD", "game": "Doom", "drop_in": False,
             "how": "Options &rsaquo; Multiplayer &rsaquo; Create Game with <em>Online Lobby</em> on."},
    "quake": {"name": "Quake Chosen", "brand": "QUAKE", "repo": "AdrianPol-projects/Quake-Chosen",
              "files": "Quake files", "game": "Quake", "drop_in": True,
              "how": "Quake III: main menu &rsaquo; ONLINE; Quake and Quake II: the console, <code>online_host</code>."},
    "doom3": {"name": "Doom 3 Chosen", "brand": "DOOM 3", "repo": "AdrianPol-projects/Doom3-Chosen",
              "files": "base folder", "game": "Doom 3", "drop_in": False,
              "how": "the console: <code>online_password</code> (private lobbies only), then <code>online_host</code>."},
}
SITE = os.environ.get("SITE", "blood").strip().lower()
if SITE == "duke":   # the retired Duke Chosen site name
    SITE = "duke3d"
if SITE not in SITES:
    SITE = "blood"
SITE_INFO = SITES[SITE]
# 1: players may join a lobby whose game already runs (EDuke32 lets them; Blood and Shadow Warrior
# games have a fixed set of players)
DROP_IN = os.environ.get("DROP_IN", "1" if SITE_INFO["drop_in"] else "0") == "1"


def site_page(html):
    if SITE == "blood":
        return html
    i = SITE_INFO
    return (html.replace("<title>NotBlood Live</title>", "<title>%s Live</title>" % i["name"])
            .replace("NOTBLOOD <em>LIVE</em>", "%s <em>LIVE</em>" % i["brand"])
            .replace('<span class="g">NotBlood</span>', '<span class="g">%s</span>' % i["game"])
            .replace('<span class="f">Blood files</span>', '<span class="f">%s</span>' % i["files"])
            .replace("AdrianPol-projects/NotBlood-Chosen/releases", "%s/releases" % i["repo"])
            .replace('MULTIPLAYER &rsaquo; ONLINE, or <a href="play/">play in your browser</a>.',
                     'MULTIPLAYER &rsaquo; ONLINE, or <a href="play/">play in your browser</a>.' if i.get("web", True)
                     else i.get("how", 'its console: <code>online_host</code>.'))
            .replace("<html lang=\"en\">", "<html lang=\"en\" data-site=\"%s\">" % SITE))


async def index(request):
    global INDEX_HTML
    if INDEX_HTML is None:
        v = asset_version()
        INDEX_HTML = (site_page((STATIC_DIR / "index.html").read_text())
                      .replace('static/app.js"', 'static/app.js?v=%s"' % v)
                      .replace('static/style.css"', 'static/style.css?v=%s"' % v))
    return web.Response(text=INDEX_HTML, content_type="text/html", headers={"Cache-Control": "no-cache"})


async def mapmaker(request):
    # the map editor (tools/mapeditor, made into one file by its build.py); no key needed, it's only a page
    return web.FileResponse(STATIC_DIR / "mapmaker.html", headers={"Cache-Control": "no-cache"})


async def mapstudio(request):
    # Map Studio (tools/mapstudio, made into one file by its build.js): maps from descriptions, a 3D walk,
    # and "Play in the game" hands the map to /play/ on this server. No key needed, it's only a page.
    return web.FileResponse(STATIC_DIR / "mapstudio.html", headers={"Cache-Control": "no-cache"})


# ---- /mcp: Map Studio's MCP server for AI agents -------------------------------------------------------------
# tools/mapstudio/bin/msmap-mcp.js (copied to server/mcp by tools/mapstudio/build.js) runs next to the relay
# on 127.0.0.1 and the relay passes /mcp to it: an agent adds https://<server>/mcp as an MCP server (HTTP).
# It takes scripts and maps in the request and keeps what it builds in memory behind /mcp/files/ links; it
# never reads or writes the server's files. MSMAP_MCP_TOKEN in server.env makes it need a token; MAPSTUDIO_MCP=0
# turns it off.
MCP_ENABLED = os.environ.get("MAPSTUDIO_MCP", "1") != "0"
MCP_PORT = int(os.environ.get("MAPSTUDIO_MCP_PORT", "8091"))
MCP_SCRIPT = Path(__file__).resolve().parent / "mcp" / "mapstudio" / "bin" / "msmap-mcp.js"
MCP_MAX_BODY = 4 * 1024 * 1024
MCP_RATE = 120            # requests a minute from one address
mcp_hits = {}


async def mcp_keep_running(app):
    while True:
        try:
            proc = await asyncio.create_subprocess_exec("node", str(MCP_SCRIPT), "--http", str(MCP_PORT), "--host", "127.0.0.1",
                                                        stdin=asyncio.subprocess.DEVNULL, stdout=asyncio.subprocess.DEVNULL)
            app["mcp"]["proc"] = proc
            code = await proc.wait()
            logging.warning("Map Studio MCP server stopped (exit %s); starting it again", code)
        except asyncio.CancelledError:
            raise
        except Exception as e:  # noqa: BLE001 - keep the relay running whatever happens to it
            logging.warning("Map Studio MCP server could not start: %s", e)
        await asyncio.sleep(5)


async def mcp_start(app):
    if not MCP_ENABLED:
        return
    if not MCP_SCRIPT.is_file() or not shutil.which("node"):
        logging.info("Map Studio MCP server off: %s", "no node" if MCP_SCRIPT.is_file() else "no server/mcp")
        return
    import aiohttp
    app["mcp"]["http"] = aiohttp.ClientSession(timeout=aiohttp.ClientTimeout(total=60))
    app["mcp"]["task"] = asyncio.create_task(mcp_keep_running(app))
    logging.info("Map Studio MCP server at /mcp")


async def mcp_stop(app):
    m = app["mcp"]
    if m.get("task"):
        m["task"].cancel()
    if m.get("proc") and m["proc"].returncode is None:
        m["proc"].terminate()
    if m.get("http"):
        await m["http"].close()


async def mcp_proxy(request):
    http = request.app["mcp"].get("http")
    if not http:
        raise web.HTTPNotFound()
    ip, now = client_ip(request), time.monotonic()
    hits = [t for t in mcp_hits.get(ip, []) if now - t < 60]
    if len(hits) >= MCP_RATE:
        return web.Response(status=429, text="too many requests, wait a minute")
    hits.append(now)
    mcp_hits[ip] = hits
    if len(mcp_hits) > 10000:
        mcp_hits.clear()
    body = None
    if request.method == "POST":
        body = await request.content.read(MCP_MAX_BODY + 1)
        if len(body) > MCP_MAX_BODY:
            return web.Response(status=413, text="too big")
    headers = {k: v for k, v in request.headers.items()
               if k.lower() in ("content-type", "accept", "authorization", "mcp-session-id", "mcp-protocol-version")}
    headers["X-Forwarded-Host"] = request.host
    headers["X-Forwarded-Proto"] = "https" if request.secure or request.headers.get("X-Forwarded-Proto") == "https" else "http"
    try:
        async with http.request(request.method, "http://127.0.0.1:%d%s" % (MCP_PORT, request.path_qs), data=body, headers=headers) as r:
            data = await r.read()
            out = {k: v for k, v in r.headers.items()
                   if k.lower() in ("content-type", "content-disposition", "cache-control", "www-authenticate", "allow", "mcp-session-id")}
            return web.Response(status=r.status, body=data, headers=out)
    except Exception:  # noqa: BLE001 - the MCP server is (re)starting
        return web.Response(status=503, text="the map server is starting, try again in a few seconds")


async def health(request):
    return web.json_response({"ok": True, "lobbies": len(relay.lobbies), "protocol": PROTOCOL, "public": PUBLIC,
                              "site": SITE})


# ---- the web version of the game (/play) -----------------------------------------------------------
#
# The relay also serves NotBlood Chosen for web browsers at /play/: the page, the game (WebAssembly)
# and its offline cache. It downloads the web build itself, from the newest release of WEB_REPO on
# GitHub (the asset ending in -web.zip), when it starts, every WEB_UPDATE_HOURS and when someone opens
# the page (at most every WEB_PAGE_CHECK_MINUTES), into WEB_DIR/current. Players bring their own Blood files
# (only /playnow/, below, can hold the owner's, behind a password).

WEB_DIR = Path(os.environ.get("WEB_DIR", str(DATA_DIR / "web")))
WEB_REPO = os.environ.get("WEB_REPO", SITE_INFO["repo"])
WEB_UPDATE_HOURS = float(os.environ.get("WEB_UPDATE_HOURS", "1" if SITE_INFO.get("web", True) else "0"))  # 0: never download
WEB_PAGE_CHECK_MINUTES = float(os.environ.get("WEB_PAGE_CHECK_MINUTES", "10"))  # 0: only on the timer
WEB_MAX_ZIP = 200 * 1024 * 1024
WEB_TYPES = {
    ".html": "text/html", ".js": "text/javascript", ".css": "text/css", ".wasm": "application/wasm",
    ".data": "application/octet-stream", ".webmanifest": "application/manifest+json", ".png": "image/png",
    ".woff2": "font/woff2", ".txt": "text/plain", ".pk3": "application/octet-stream", ".pak": "application/octet-stream",
    ".so": "application/wasm",
}
WEB_MISSING_HTML = """<!doctype html><meta charset="utf-8"><meta name="viewport" content="width=device-width">
<title>%s</title><body style="background:#070202;color:#e8dcd6;font:18px system-ui;padding:2em">
<p>The web version isn't on this server yet. It is downloaded automatically; try again in a few minutes.</p>""" % (
    "NotBlood Chosen" if SITE == "blood" else SITE_INFO["name"])


async def play_redirect(request):
    raise web.HTTPFound("/play/")


async def play(request):
    name = request.match_info.get("path", "") or "index.html"
    root = (WEB_DIR / "current").resolve()
    try:
        path = (root / name).resolve()
        path.relative_to(root)
    except (ValueError, OSError):
        raise web.HTTPNotFound()
    if path.is_dir():
        # a game's own page in a sub-folder (Quake Chosen: quake1/, quake3/)
        if not name.endswith("/"):
            raise web.HTTPFound("/play/" + name + "/")
        path = path / "index.html"
    if not path.is_file():
        if name == "index.html":
            return web.Response(text=WEB_MISSING_HTML, content_type="text/html", status=503,
                                headers={"Cache-Control": "no-cache"})
        raise web.HTTPNotFound()
    if name == "index.html":
        web_check_soon()
    headers = {"Cache-Control": "no-cache"}  # always checked with the server; the page's own cache works offline
    ctype = WEB_TYPES.get(path.suffix)
    if ctype:
        headers["Content-Type"] = ctype
    # FileResponse sends notblood.wasm.gz etc. instead when the browser takes gzip
    return web.FileResponse(path, headers=headers)


# ---- /playnow/: the owner's own Blood files behind a password ---------------------------------------
#
# /files/ is the short way: the password, then straight into the game.
# For testing on other devices: after PLAYNOW_PASSWORD the page plays the full game in the browser
# without picking files (play/?import=/playnow/blood.zip, once per browser) or downloads blood.zip for
# a native build. Off unless PLAYNOW_PASSWORD is set. The zip is uploaded with PLAYNOW_UPLOAD_TOKEN:
#   curl -T blood.zip -H "Authorization: Bearer TOKEN" https://blood.pi-mole.com/playnow/blood.zip
# Wrong passwords count in the same per-IP lockout as wrong keys (10 in 10 minutes).

PLAYNOW_PASSWORD = os.environ.get("PLAYNOW_PASSWORD", "").strip()
PLAYNOW_UPLOAD_TOKEN = os.environ.get("PLAYNOW_UPLOAD_TOKEN", "").strip()
PLAYNOW_ZIP = DATA_DIR / "playnow" / "blood.zip"
PLAYNOW_MAX_ZIP = 500 * 1024 * 1024
PLAYNOW_HTML = """<!doctype html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1"><meta name="color-scheme" content="dark">
<title>NotBlood: play now</title><link rel="stylesheet" href="/static/style.css">
<style>
/* big and high-contrast on every device: phones too, and Safari's own colours for form fields */
body { font-size: 18px; }
.login-box { width: min(440px, 100%%); padding: 24px 20px; gap: .8em; }
.brand.big { white-space: normal; flex-wrap: wrap; text-align: center; font-size: 1.5em; line-height: 1.2; }
.login-box label { font-weight: 600; color: #fff; }
.login-box input[type=password], .login-box input[type=text] {
  width: 100%%; font-size: 20px; padding: .6em .7em; border: 2px solid #9a8c87; border-radius: 8px;
  background: #fff; color: #111; -webkit-text-fill-color: #111; caret-color: #111; letter-spacing: .05em; }
.login-box button, .login-box .play-btn { width: 100%%; font-size: 20px; padding: .7em; color: #fff;
  -webkit-text-fill-color: #fff; text-align: center; border-radius: 8px; }
.login-box label.show { display: flex; gap: .5em; align-items: center; font-weight: 400; color: #e0d6d2; }
.login-box label.show input { width: 1.3em; height: 1.3em; }
.login-box .error { min-height: 0; font-weight: 600; }
.login-box p { color: #ece4e0; line-height: 1.5; }
.login-box .muted { color: #c2b5b0; font-size: .85em; }
</style></head><body>
<div class="screen"><div class="login-box">
<div class="brand big"><span class="drop"></span>NOTBLOOD <em>PLAY NOW</em></div>
%s
</div></div></body></html>"""


def playnow_cookie():
    # changes with the password (and the token): a new password signs every device out
    return hmac.new((PLAYNOW_UPLOAD_TOKEN + "\t" + PLAYNOW_PASSWORD).encode(), b"playnow", hashlib.sha256).hexdigest()


def playnow_allowed(request):
    return bool(PLAYNOW_PASSWORD) and hmac.compare_digest(request.cookies.get("playnow", ""), playnow_cookie())


def playnow_page(body, status=200):
    return web.Response(text=PLAYNOW_HTML % body, content_type="text/html", status=status,
                        headers={"Cache-Control": "private, no-store"})


def playnow_login_page(error="", action="/playnow/"):
    return playnow_page('''<form method="post" action="''' + action + '''">
<label for="pw">Password</label>
<input id="pw" name="password" type="password" autocomplete="current-password" autocapitalize="off"
 autocorrect="off" spellcheck="false" required autofocus>
<label class="show"><input type="checkbox" onclick="document.getElementById('pw').type = this.checked ? 'text' : 'password'">
Show the password</label>
<button type="submit">Open</button>
<p class="error" role="alert">%s</p></form>''' % html.escape(error), 403 if error else 200)


PLAYNOW_GAME = "/play/?import=/playnow/blood.zip"


def playnow_login(request, form, done, action):
    """The password from the form: a cookie for this browser and on to `done`, or the form again."""
    ip = client_ip(request)
    if guard.locked(ip):
        return playnow_login_page("Too many wrong passwords: try again in 10 minutes", action)
    if not hmac.compare_digest(str(form.get("password", "")).strip().encode(), PLAYNOW_PASSWORD.encode()):
        guard.fail(ip)
        return playnow_login_page("Wrong password", action)
    resp = web.Response(status=303, headers={"Location": done, "Cache-Control": "no-store"})
    # the whole site: /playnow/ and /files/ both read it, and /playnow/blood.zip needs it
    resp.set_cookie("playnow", playnow_cookie(), max_age=180 * 86400, path="/", httponly=True, samesite="Lax",
                    secure=request.secure or request.headers.get("X-Forwarded-Proto") == "https")
    return resp


async def files_redirect(request):
    raise web.HTTPFound("/files/")


# /files/: the password, then straight into the game (it downloads the files into the browser the first
# time); with the password already given, straight into the game
async def files(request):
    if not PLAYNOW_PASSWORD:
        raise web.HTTPNotFound()
    if request.method == "POST":
        return playnow_login(request, await request.post(), "/files/", "/files/")
    if not playnow_allowed(request):
        return playnow_login_page(action="/files/")
    if not PLAYNOW_ZIP.is_file():
        return playnow_page('<p>blood.zip isn\'t on the server yet.</p>')
    return playnow_page(FILES_START % (PLAYNOW_GAME, json.dumps(PLAYNOW_GAME)))


# A browser that played before keeps the game in its offline cache, and its old copy can be one that doesn't
# fetch the files (or Safari takes a while to switch to the new one). This page is outside /play/, so the old
# copy doesn't answer for it: it drops offline copies that aren't the current build, then opens the game.
FILES_START = """<p id="msg">Starting the game&hellip;</p>
<p><a class="play-btn" id="go" href="%s">Play</a></p>
<p class="muted">The first time the Blood files download into this browser; after that it starts right away.</p>
<script>
(async function () {
    var game = %s, gone = false;
    function go() { if (!gone) { gone = true; location.replace(game); } }
    setTimeout(go, 6000);
    try {
        var r = await fetch('/play/sw.js', { cache: 'no-store' });
        var m = /var CACHE = '([^']+)'/.exec(await r.text());
        if (m && window.caches) {
            var stale = (await caches.keys()).filter(function (k) { return k.indexOf('notblood-') === 0 && k !== m[1]; });
            if (stale.length) {
                document.getElementById('msg').textContent = 'Updating the game\u2026';
                await Promise.all(stale.map(function (k) { return caches.delete(k); }));
                if (navigator.serviceWorker) {
                    var regs = await navigator.serviceWorker.getRegistrations();
                    await Promise.all(regs.filter(function (g) { return g.scope.indexOf('/play/') >= 0; })
                        .map(function (g) { return g.unregister(); }));
                }
            }
        }
    } catch (e) { console.warn(e); }
    go();
})();
</script>"""


async def playnow_redirect(request):
    raise web.HTTPFound("/playnow/")


async def playnow(request):
    if not PLAYNOW_PASSWORD:
        raise web.HTTPNotFound()
    if request.method == "POST":
        return playnow_login(request, await request.post(), "/playnow/", "/playnow/")
    if not playnow_allowed(request):
        return playnow_login_page()
    if not PLAYNOW_ZIP.is_file():
        return playnow_page('<p>blood.zip isn\'t on the server yet.</p>')
    mb = round(PLAYNOW_ZIP.stat().st_size / 1048576)
    return playnow_page('''<p><a class="play-btn" href="/files/">Play Blood in this browser</a></p>
<p class="muted">The first time the game files download into this browser (%d MB); after that the game starts
right away. Already has Blood files: they stay.</p>
<p><a class="play-btn" href="/playnow/blood.zip" download>Download blood.zip (%d MB)</a></p>
<p class="muted">For a native build: unpack it into the game's folder.</p>''' % (mb, mb))


async def playnow_zip(request):
    if not PLAYNOW_PASSWORD or not PLAYNOW_ZIP.is_file():
        raise web.HTTPNotFound()
    if not playnow_allowed(request):
        # the game shows a link to /files/ for this
        raise web.HTTPForbidden(headers={"Cache-Control": "no-store"})
    # private: Cloudflare caches .zip files by default, and would hand it to anyone
    return web.FileResponse(PLAYNOW_ZIP, headers={"Cache-Control": "private, no-store", "Content-Type": "application/zip",
                                                  "Content-Disposition": 'attachment; filename="blood.zip"'})


async def playnow_upload(request):
    ip = client_ip(request)
    want = "Bearer " + PLAYNOW_UPLOAD_TOKEN
    if not PLAYNOW_UPLOAD_TOKEN or guard.locked(ip) or not hmac.compare_digest(request.headers.get("Authorization", ""), want):
        guard.fail(ip)
        raise web.HTTPForbidden()
    PLAYNOW_ZIP.parent.mkdir(parents=True, exist_ok=True)
    tmp = PLAYNOW_ZIP.with_suffix(".tmp")
    size = 0
    try:
        with open(tmp, "wb") as f:
            async for chunk in request.content.iter_chunked(1 << 20):
                size += len(chunk)
                if size > PLAYNOW_MAX_ZIP:
                    raise web.HTTPRequestEntityTooLarge(PLAYNOW_MAX_ZIP, size)
                f.write(chunk)
        with open(tmp, "rb") as f:
            if f.read(4) != b"PK\x03\x04":
                raise web.HTTPBadRequest(text="not a zip file")
        tmp.replace(PLAYNOW_ZIP)
    finally:
        tmp.unlink(missing_ok=True)
    log.info("playnow: blood.zip uploaded (%d bytes)", size)
    return web.json_response({"ok": True, "size": size})

def web_installed():
    try:
        return (WEB_DIR / "installed.txt").read_text().strip()
    except OSError:
        return ""


def web_unpack(zip_path, marker):
    """Unpacks a downloaded web build next to the current one and swaps them (runs in a thread)."""
    import shutil
    import zipfile
    new, cur, old = WEB_DIR / "new", WEB_DIR / "current", WEB_DIR / "old"
    for d in (new, old):
        shutil.rmtree(d, ignore_errors=True)
    new.mkdir(parents=True)
    with zipfile.ZipFile(zip_path) as z:
        names = z.namelist()
        if "index.html" not in names or not any(n.endswith(".wasm") for n in names):
            raise ValueError("not a web build of the game")
        for n in names:
            if n.startswith("/") or ".." in n.split("/"):
                raise ValueError("bad file name in the zip: %r" % n)
        z.extractall(new)
    if cur.exists():
        cur.rename(old)
    new.rename(cur)
    shutil.rmtree(old, ignore_errors=True)
    (WEB_DIR / "installed.txt").write_text(marker + "\n")
    zip_path.unlink()


async def web_update_once():
    import aiohttp
    WEB_DIR.mkdir(parents=True, exist_ok=True)
    gh = {"User-Agent": "chosen-relay", "Accept": "application/vnd.github+json"}
    if os.environ.get("GITHUB_TOKEN"):
        # a private repository's releases need a token that may read it (fine-grained: Contents read)
        gh["Authorization"] = "Bearer " + os.environ["GITHUB_TOKEN"]
    timeout = aiohttp.ClientTimeout(total=900)
    async with aiohttp.ClientSession(timeout=timeout, headers=gh) as http:
        async with http.get("https://api.github.com/repos/%s/releases/latest" % WEB_REPO) as r:
            if r.status != 200:
                log.warning("web version: GitHub answered %d", r.status)
                return
            release = await r.json()
        asset = next((a for a in release.get("assets", []) if a.get("name", "").endswith("-web.zip")), None)
        if not asset:
            return
        marker = "%s %s %s" % (release.get("tag_name"), asset.get("id"), asset.get("updated_at"))
        if marker == web_installed() and (WEB_DIR / "current" / "index.html").is_file():
            return
        if asset.get("size", 0) > WEB_MAX_ZIP:
            log.warning("web version: %s is too big", asset.get("name"))
            return
        zip_path = WEB_DIR / "download.zip"
        got = 0
        # with a token (private repository) through the API, which redirects to the file
        url = asset["url"] if os.environ.get("GITHUB_TOKEN") else asset["browser_download_url"]
        async with http.get(url, headers={"Accept": "application/octet-stream"}) as r:
            if r.status != 200:
                log.warning("web version: download answered %d", r.status)
                return
            with open(zip_path, "wb") as f:
                async for chunk in r.content.iter_chunked(1 << 16):
                    got += len(chunk)
                    if got > WEB_MAX_ZIP:
                        raise ValueError("download too big")
                    f.write(chunk)
    await asyncio.to_thread(web_unpack, zip_path, marker)
    log.info("web version: installed %s (%s, %d KB)", asset.get("name"), release.get("tag_name"), got // 1024)


web_checking = None    # the running check (one at a time)
web_last_check = 0.0   # time.monotonic() of the last one


async def web_check():
    global web_last_check
    web_last_check = time.monotonic()
    try:
        await web_update_once()
    except Exception as e:  # network trouble, GitHub limits: try again next time
        log.warning("web version: update failed: %s", e)


def web_check_soon():
    """Someone opened the page: look for a new web version in the background, if it's been a while.
    That player gets it on their next start; the page's offline cache picks it up meanwhile."""
    global web_checking
    if WEB_UPDATE_HOURS <= 0 or WEB_PAGE_CHECK_MINUTES <= 0:
        return
    if (web_checking and not web_checking.done()) or time.monotonic() - web_last_check < WEB_PAGE_CHECK_MINUTES * 60:
        return
    web_checking = asyncio.create_task(web_check())


async def web_updater(app):
    async def loop():
        global web_checking
        await asyncio.sleep(3)
        while True:
            if web_checking and not web_checking.done():
                await web_checking
            else:
                web_checking = asyncio.create_task(web_check())
                await web_checking
            # not there yet (the release is still being built): look again soon
            have = (WEB_DIR / "current" / "index.html").is_file()
            await asyncio.sleep(WEB_UPDATE_HOURS * 3600 if have else 600)
    task = asyncio.create_task(loop()) if WEB_UPDATE_HOURS > 0 else None
    yield
    if task:
        task.cancel()


@web.middleware
async def security_headers(request, handler):
    resp = await handler(request)
    resp.headers.setdefault("X-Content-Type-Options", "nosniff")
    resp.headers.setdefault("Referrer-Policy", "no-referrer")
    resp.headers.setdefault("X-Frame-Options", "DENY")
    if request.path.startswith("/static/"):
        # versioned by the page (?v=...), so they may be kept for long
        resp.headers["Cache-Control"] = "public, max-age=31536000, immutable" if request.query.get("v") else "no-cache"
    return resp


def make_app():
    app = web.Application(middlewares=[security_headers], client_max_size=64 * 1024)
    app.router.add_get("/", index)
    app.router.add_get("/ws", game_ws)
    app.router.add_get("/dash", dash_ws)
    app.router.add_get("/healthz", health)
    app.router.add_get("/mapmaker", mapmaker)
    app.router.add_get("/mapstudio", mapstudio)
    app.router.add_route("*", "/mcp", mcp_proxy)
    app.router.add_route("*", "/mcp/{tail:.*}", mcp_proxy)
    app["mcp"] = {}  # the MCP server's process and HTTP session, filled in at start-up
    app.on_startup.append(mcp_start)
    app.on_cleanup.append(mcp_stop)
    app.router.add_static("/static/", STATIC_DIR, show_index=False)
    app.router.add_get("/play", play_redirect)
    app.router.add_get("/play/{path:.*}", play)
    app.router.add_get("/playnow", playnow_redirect)
    app.router.add_route("*", "/playnow/", playnow)
    app.router.add_get("/playnow/blood.zip", playnow_zip)
    app.router.add_put("/playnow/blood.zip", playnow_upload)
    app.router.add_get("/files", files_redirect)
    app.router.add_route("*", "/files/", files)
    app.cleanup_ctx.append(dash_pusher)
    app.cleanup_ctx.append(web_updater)
    return app


if __name__ == "__main__":
    logging.basicConfig(level=logging.INFO, format="%(asctime)s %(levelname)s %(message)s")
    if PUBLIC:
        log.info("public server: games need no key%s", "" if PUBLIC_DASHBOARD else " (the dashboard does)")
    if not KEY and not (PUBLIC and PUBLIC_DASHBOARD):
        log.warning("BLOOD_KEY is not set - %s", "the dashboard can't be opened" if PUBLIC else "nobody can connect")
    web.run_app(make_app(), port=PORT, access_log=None)
