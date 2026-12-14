#!/usr/bin/env python3
"""A stand-in chat server for the Streaming tab's tests (port/settings/features/crowd_chat.cpp,
$TTYD_CROWD_SERVER): one plain ws:// server that answers as Twitch's IRC, Kick's Pusher, Pomf.tv's and
Social Stream Ninja's chat WebSockets do (and Kick's lookup, Rumble's and YouTube's APIs as plain GETs), written
from their public formats (no real channel, no network).
The game's real socket code talks to it, so a test sees the joins, the pings answered, a drop and the
reconnect, and viewers' commands arriving over a real connection. Python's standard library only.

  chat_standin_server.py LOG [--port 38400] [--seconds 600] [--spawn]
                         [--chat "viewer:text|viewer:text|..."]  what viewers say, in turn, on every chat
                         [--start S]       seconds after a chat joins before its first line (default 2)
                         [--gap S]         seconds between lines (default 1); the list goes round until the end
                         [--drop-after S]  each platform's first connection closed by the server S seconds after
                                           it joined (once; the game's reconnect then stays)
                         [--kick-bad-keys N]  Pusher answers the first N connections' app keys with error 4001
                                           (the game tries its other key)
                         [--kick-key K]    Pusher takes app key K only, as the real one takes Kick's current key
                                           only: any other is answered with error 4001 ("not in this cluster")
                         [--kick-descriptor-key K]  the Pusher app key Kick's realtime descriptor names (default
                                           --kick-key, else "standinkey0001"); "none": it names no Pusher app
                         [--ssn-session S] Social Stream Ninja's chat goes to session S only (another session's
                                           connection hears nothing, as on the real server); the connect logs
                                           whether it matched, never the session
                         [--ssn-idle-drop S]  a Social Stream Ninja connection quiet both ways for S seconds (no
                                           frame from the game, a pong included, and no chat to it) is closed, as
                                           the real server closes a quiet one after about two minutes
                         [--ping S]        a server ping every S seconds (Twitch's PING, Pusher's pusher:ping;
                                           default 5): the game's answer is logged
                         [--kick-chatroom N]  the chatroom Kick's channel lookup names (default 2915325; the
                                           channel "nosuchchannel" is a 404)
                         [--rumble-429 N]  the first N Rumble polls answered 429 (the game reads slower)
                         [--rumble-live-after S]  Rumble's stream not live until S seconds after the first poll
                         [--youtube-live-after S]  YouTube's channel search finds no live video until S seconds
                                           after the first search

Plain GETs (no Upgrade; the game's HTTPS fetches under $TTYD_CROWD_SERVER, as HTTP/1.0):
  /kick/api/v2/channels/<name>    Kick's public channel page: {"chatroom": {"id": --kick-chatroom}}
  POST /kick/api/v1/realtime/connection  Kick's realtime descriptor (web.kick.com's): {"data": {"mode":
                                  "websocket", "connections": [{"provider": "pusher", "credentials": {"app_key":
                                  --kick-descriptor-key, "cluster": "us2"}}]}}; the providers asked for are logged
  /rumble/...livestream-api...?key=K  Rumble's Live Stream API: one live stream whose chat.recent_messages hold
                                  the --chat lines said so far (a line every --gap s, the last 50), each its own
                                  created_on (the key is logged by its length only)
  /youtube/youtube/v3/...?key=K   the YouTube Data API v3 (the key logged by its length only): channels (forHandle;
                                  "@nosuchchannel" has none), search (eventType=live: the live video once
                                  --youtube-live-after has passed), videos (its activeLiveChatId), liveChat/messages
                                  (the --chat lines said so far, a line every --gap s from the first read; the
                                  nextPageToken is the count given, so a read with it gets only later ones)

WebSocket paths (the game's: <server>/<platform><the real address's path>):
  /twitch/...                     IRC over a WebSocket: PASS, NICK, JOIN #channel; 001, 353/366, PING, PRIVMSG
  /kick/app/<key>?...             Pusher: connection_established, pusher:subscribe to chatrooms.<id>.v2,
                                  subscription_succeeded, App\\Events\\ChatMessageEvent (its data JSON in a string)
  /pomf/websocket/                {"action": "connect", "roomId", "userId": "0", "apikey": "Guest"}; messages
                                  {"type": "message", "from": {"name"}, "message": HTML}; {"action": "ping"}
  /ssn/join/<session>/4           Social Stream Ninja's API: {"chatname", "chatmessage", "type"} (every other one
                                  wrapped in "overlayNinja", as some of its senders do)

LOG gets a JSON line per event: {"t": seconds, "platform", "conn": the platform's connection number, "event":
"connect" | "joined" | "said" | "client" | "pong" | "dropped" | "closed", ...}; "client" holds what the game sent
(Twitch's NICK is logged as "NICK justinfan<n>"; Social Stream Ninja's session is logged only as its length).
--spawn starts the server on its own and returns once it listens (a scenario's user_gen: LOG is the file it
makes); the server ends after --seconds.
"""
import argparse
import asyncio
import base64
import hashlib
import html
import json
import os
import socket
import struct
import subprocess
import sys
import time
import urllib.parse

GUID = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"
PLATFORMS = ("twitch", "kick", "pomf", "ssn")  # (the WebSockets; Rumble is polled: http_answer)


async def read_message(reader, seen=None):
    """The next text message (a client's frames are masked; pings answered by the caller's loop); None once
    closed. seen(op): called for every frame, control frames too"""
    message = b""
    while True:
        h = await reader.readexactly(2)
        op, n = h[0] & 0x0F, h[1] & 0x7F
        if n == 126:
            n = struct.unpack(">H", await reader.readexactly(2))[0]
        elif n == 127:
            n = struct.unpack(">Q", await reader.readexactly(8))[0]
        mask = await reader.readexactly(4) if h[1] & 0x80 else b"\0\0\0\0"
        data = bytes(b ^ mask[i & 3] for i, b in enumerate(await reader.readexactly(n)))
        if seen is not None:
            seen(op)
        if op == 0x8:
            return None
        if op in (0x9, 0xA):
            continue
        message += data
        if h[0] & 0x80:
            return message.decode("utf-8", errors="replace")


def frame(text, op=0x1):
    data = text.encode("utf-8")
    n = len(data)
    if n < 126:
        head = bytes([0x80 | op, n])
    elif n < 65536:
        head = bytes([0x80 | op, 126]) + struct.pack(">H", n)
    else:
        head = bytes([0x80 | op, 127]) + struct.pack(">Q", n)
    return head + data


def close_frame(code=1000):
    body = struct.pack(">H", code)
    return bytes([0x88, len(body)]) + body


class Server:
    def __init__(self, a):
        self.a = a
        self.started = time.time()
        self.conns = {p: 0 for p in PLATFORMS}
        self.dropped = set()
        self.kick_keys_turned = 0
        self.chat = [tuple(x.split(":", 1)) for x in a.chat.split("|") if ":" in x]
        self.rumble_first = None  # (the first answered poll's time: Rumble's chat runs from there)
        self.rumble_polls = 0
        self.rumble_said = set()
        self.youtube_first_search = None
        self.youtube_first_read = None  # (the first chat read's time: YouTube's chat runs from there)
        self.youtube_reads = 0

    def log(self, platform, conn, event, **more):
        with open(self.a.log, "a", encoding="utf-8") as f:
            f.write(json.dumps(dict(t=round(time.time() - self.started, 2), platform=platform, conn=conn,
                                    event=event, **more), ensure_ascii=False) + "\n")

    # --- each platform's lines ---

    @staticmethod
    def twitch_line(channel, viewer, text):
        v = viewer.lower()
        return f":{v}!{v}@{v}.tmi.twitch.tv PRIVMSG #{channel} :{text}"

    @staticmethod
    def kick_line(chatroom, n, viewer, text):
        data = {"id": f"standin-{n}", "chatroom_id": int(chatroom) if chatroom.isdigit() else 0, "content": text,
                "type": "message", "sender": {"id": 1000 + n, "username": viewer, "slug": viewer.lower()}}
        return json.dumps({"event": "App\\Events\\ChatMessageEvent", "channel": f"chatrooms.{chatroom}.v2",
                           "data": json.dumps(data)})

    @staticmethod
    def pomf_line(viewer, text):
        return json.dumps({"type": "message", "from": {"name": viewer},
                           "message": f"<span class=\"msg\">{html.escape(text)}</span>"})

    @staticmethod
    def ssn_line(n, viewer, text):
        m = {"chatname": viewer, "chatmessage": html.escape(text), "type": "youtube", "textonly": False}
        return json.dumps({"overlayNinja": m} if n % 2 else m)

    # --- the plain GETs: Kick's public channel page, Rumble's Live Stream API ---

    def rumble_messages(self):
        """Rumble's chat so far: a line every --gap seconds from --start seconds after the first poll, the last 50
        (the API's window); each with its own created_on"""
        if self.rumble_first is None:
            return []
        n = int((time.time() - self.rumble_first - self.a.start) / max(self.a.gap, 0.1)) + 1
        out = []
        for i in range(max(0, n - 50), max(0, n)):
            viewer, text = self.chat[i % len(self.chat)] if self.chat else ("", "")
            out.append({"username": viewer, "text": text, "badges": [],
                        "created_on": time.strftime("%Y-%m-%dT%H:%M:%S", time.gmtime(self.rumble_first + i)) +
                                      "+00:00"})
        return out

    def http_answer(self, platform, path, body=None):
        """(status, JSON body) for a plain GET (body: a POST's) of platform's path, logged (a Rumble key by its
        length only)"""
        where, _, query = path.partition("?")
        if platform == "kick" and where.rstrip("/").endswith("/api/v1/realtime/connection") and body is not None:
            try:
                asked = [p.get("provider") for p in json.loads(body)["capabilities"]["accepted_providers"]]
            except (ValueError, KeyError, TypeError, AttributeError):
                asked = None
            key = self.a.kick_descriptor_key or self.a.kick_key or "standinkey0001"
            self.log(platform, 0, "descriptor", providers=asked, names=key)
            conns = [] if key == "none" else [{"provider": "pusher",
                                                "credentials": {"app_key": key, "cluster": "us2"}}]
            return 200, json.dumps({"data": {"mode": "websocket", "connections": conns}})
        if platform == "kick" and "/api/" in where and "/channels/" in where:
            name = where.rstrip("/").rsplit("/", 1)[-1]
            self.log(platform, 0, "lookup", channel=name)
            if name.lower() == "nosuchchannel":
                return 404, json.dumps({"message": "Not found"})
            return 200, json.dumps({"id": 1, "slug": name.lower(), "chatroom": {"id": self.a.kick_chatroom,
                                                                                  "channel_id": 1}})
        if platform == "rumble" and "livestream-api" in where:
            key = dict(kv.partition("=")[::2] for kv in query.split("&") if kv).get("key", "")
            self.rumble_polls += 1
            self.log(platform, self.rumble_polls, "poll", key_length=len(key))
            if self.rumble_polls <= self.a.rumble_429:
                return 429, json.dumps({"error": "Too many requests"})
            if self.rumble_first is None:
                self.rumble_first = time.time()
            live = time.time() - self.rumble_first >= self.a.rumble_live_after
            msgs = self.rumble_messages() if live else []
            for m in msgs:
                if m["created_on"] not in self.rumble_said:
                    self.rumble_said.add(m["created_on"])
                    self.log(platform, self.rumble_polls, "said", viewer=m["username"], text=m["text"])
            return 200, json.dumps({"user_id": "1", "username": "papercuttest", "channel_id": None,
                                    "channel_name": None, "max_num_results": 50,
                                    "livestreams": [{"id": "standin", "title": "Paper Cut", "is_live": live,
                                                     "chat": {"recent_messages": msgs, "recent_rants": []}}]})
        if platform == "youtube" and "/youtube/v3/" in where:
            return self.youtube_answer(where.rsplit("/youtube/v3/", 1)[1], urllib.parse.parse_qs(query))
        self.log(platform or "?", 0, "not found", path=where)
        return 404, json.dumps({"message": "Not found"})

    def youtube_answer(self, call, q):
        """(status, JSON body) for a YouTube Data API v3 call (as the API's documented answers, trimmed)"""
        arg = lambda k: (q.get(k) or [""])[0]
        key = arg("key")
        self.log("youtube", 0, "call", call=call, key_length=len(key))
        if not key:
            return 400, json.dumps({"error": {"code": 400, "message": "API key not valid"}})
        if call == "channels":
            handle = arg("forHandle") or arg("id")
            self.log("youtube", 0, "lookup", channel=handle)
            items = [] if handle.lstrip("@").lower() == "nosuchchannel" else [{"kind": "youtube#channel",
                                                                            "id": "UCstandinpapercut0000000"}]
            return 200, json.dumps({"kind": "youtube#channelListResponse", "items": items})
        if call == "search":
            if self.youtube_first_search is None:
                self.youtube_first_search = time.time()
            live = time.time() - self.youtube_first_search >= self.a.youtube_live_after
            self.log("youtube", 0, "search", live=live, event_type=arg("eventType"))
            items = [{"kind": "youtube#searchResult", "id": {"kind": "youtube#video", "videoId": "STANDINvid1"}}]
            return 200, json.dumps({"kind": "youtube#searchListResponse", "items": items if live else []})
        if call == "videos":
            return 200, json.dumps({"kind": "youtube#videoListResponse", "items": [{
                "kind": "youtube#video", "id": arg("id"),
                "snippet": {"channelTitle": "PaperCutTest", "title": "Paper Cut", "liveBroadcastContent": "live"},
                "liveStreamingDetails": {"actualStartTime": "2026-11-16T12:00:00Z",
                                         "activeLiveChatId": "standin+chat/id="}}]})
        if call == "liveChat/messages":
            if arg("liveChatId") != "standin+chat/id=":
                return 404, json.dumps({"error": {"code": 404, "message": "liveChatNotFound"}})
            self.youtube_reads += 1
            if self.youtube_first_read is None:
                self.youtube_first_read = time.time()
            n = int((time.time() - self.youtube_first_read - self.a.start) / max(self.a.gap, 0.1)) + 1
            n = max(0, n)
            since = int(arg("pageToken")) if arg("pageToken").isdigit() else max(0, n - 200)
            items = []
            for i in range(since, n):
                viewer, text = self.chat[i % len(self.chat)] if self.chat else ("", "")
                items.append({"kind": "youtube#liveChatMessage", "id": f"standin{i}",
                              "snippet": {"type": "textMessageEvent", "displayMessage": text,
                                          "textMessageDetails": {"messageText": text}},
                              "authorDetails": {"channelId": f"UCviewer{i}", "displayName": viewer}})
                self.log("youtube", self.youtube_reads, "said", viewer=viewer, text=text)
            return 200, json.dumps({"kind": "youtube#liveChatMessageListResponse", "pollingIntervalMillis": 1000,
                                    "nextPageToken": str(n), "items": items})
        self.log("youtube", 0, "not found", call=call)
        return 404, json.dumps({"error": {"code": 404, "message": "Not found"}})

    async def serve_client(self, reader, writer):
        head = b""
        while b"\r\n\r\n" not in head:
            chunk = await reader.read(1024)
            if not chunk:
                writer.close()
                return
            head += chunk
        head, _, rest = head.partition(b"\r\n\r\n")
        lines = head.split(b"\r\n")
        path = lines[0].split(b" ")[1].decode("latin-1") if len(lines[0].split(b" ")) > 1 else "/"
        post = None
        if lines[0].startswith(b"POST "):
            length = next((int(l.split(b":", 1)[1]) for l in lines if l.lower().startswith(b"content-length:")), 0)
            while len(rest) < length:
                chunk = await reader.read(4096)
                if not chunk:
                    break
                rest += chunk
            post = rest[:length].decode("utf-8", errors="replace")
        platform = path.strip("/").split("/")[0] if path.strip("/") else ""
        if not any(l.lower().startswith(b"upgrade:") for l in lines):  # a plain GET: Kick's lookup, Rumble's API
            status, body = self.http_answer(platform, path, post)
            data = body.encode("utf-8")
            writer.write(f"HTTP/1.0 {status} {'OK' if status == 200 else 'Error'}\r\nContent-Type: application/json"
                         f"\r\nContent-Length: {len(data)}\r\nConnection: close\r\n\r\n".encode() + data)
            await writer.drain()
            writer.close()
            return
        if platform not in PLATFORMS:
            writer.write(b"HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n")
            await writer.drain()
            writer.close()
            return
        key = next((l.split(b":", 1)[1].strip() for l in lines if l.lower().startswith(b"sec-websocket-key")), b"")
        accept = base64.b64encode(hashlib.sha1(key + GUID.encode()).digest())
        writer.write(b"HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n"
                     b"Sec-WebSocket-Accept: " + accept + b"\r\n\r\n")
        self.conns[platform] += 1
        conn = self.conns[platform]
        where = path.split("?")[0]
        state = {"joined": False, "channel": "", "chatroom": "", "closed": False, "n": 0, "heard": time.time(),
                 "deaf": False}
        if platform == "ssn":  # (the session is a secret in real use: its length only)
            parts = where.strip("/").split("/")
            session = parts[2] if len(parts) > 2 else ""
            more = {}
            if self.a.ssn_session:
                more["session_matches"] = session == self.a.ssn_session
                state["deaf"] = session != self.a.ssn_session
            self.log(platform, conn, "connect", session_length=len(session), **more)
        else:
            self.log(platform, conn, "connect", path=where)
        tasks = []

        def send(text):
            if not state["closed"]:
                writer.write(frame(text))

        def joined():
            if state["joined"]:
                return
            state["joined"] = True
            self.log(platform, conn, "joined", channel=state["channel"] or state["chatroom"])
            if not state["deaf"]:
                tasks.append(asyncio.ensure_future(talk()))
            tasks.append(asyncio.ensure_future(pings()))
            if platform == "ssn" and self.a.ssn_idle_drop > 0:
                tasks.append(asyncio.ensure_future(idle_drop()))
            if self.a.drop_after > 0 and platform not in self.dropped:
                self.dropped.add(platform)
                tasks.append(asyncio.ensure_future(drop_later()))

        async def talk():
            await asyncio.sleep(self.a.start)
            i = 0
            while not state["closed"] and self.chat:
                viewer, text = self.chat[i % len(self.chat)]
                i += 1
                state["n"] += 1
                if platform == "twitch":
                    send(self.twitch_line(state["channel"], viewer, text))
                elif platform == "kick":
                    send(self.kick_line(state["chatroom"], state["n"], viewer, text))
                elif platform == "pomf":
                    send(self.pomf_line(viewer, text))
                else:
                    send(self.ssn_line(state["n"], viewer, text))
                    state["heard"] = time.time()  # (traffic: the connection isn't quiet)
                await writer.drain()
                self.log(platform, conn, "said", viewer=viewer, text=text)
                await asyncio.sleep(self.a.gap)

        async def pings():
            while not state["closed"] and self.a.ping > 0:
                await asyncio.sleep(self.a.ping)
                if platform == "twitch":
                    send("PING :tmi.twitch.tv")
                elif platform == "kick":
                    send(json.dumps({"event": "pusher:ping", "data": {}}))
                else:
                    continue
                await writer.drain()

        async def idle_drop():
            while not state["closed"]:
                await asyncio.sleep(0.5)
                if time.time() - state["heard"] >= self.a.ssn_idle_drop and not state["closed"]:
                    self.log(platform, conn, "idle dropped", quiet=round(time.time() - state["heard"], 1))
                    state["closed"] = True
                    writer.close()  # (the real server's: the TCP connection ends, no close frame)
                    return

        def seen(op):
            state["heard"] = time.time()
            if op == 0xA:
                self.log(platform, conn, "keep-alive")

        async def drop_later():
            await asyncio.sleep(self.a.drop_after)
            if not state["closed"]:
                self.log(platform, conn, "dropped")
                writer.write(close_frame(1001))
                await writer.drain()
                state["closed"] = True
                writer.close()

        if platform == "kick":
            parts = where.strip("/").split("/")  # kick, app, <key>
            app_key = parts[2] if len(parts) > 2 else ""
            if self.a.kick_key and app_key != self.a.kick_key:
                self.log(platform, conn, "key turned away", key=app_key)
                send(json.dumps({"event": "pusher:error", "data": {"code": 4001, "message": f"App key {app_key} not "
                                 "in this cluster. Did you forget to specify the cluster?"}}))
                writer.write(close_frame(4001))
                await writer.drain()
                writer.close()
                return
            if self.kick_keys_turned < self.a.kick_bad_keys:
                self.kick_keys_turned += 1
                self.log(platform, conn, "key turned away", key=app_key)
                send(json.dumps({"event": "pusher:error",
                                 "data": {"code": 4001, "message": f"App key {app_key} not in this cluster"}}))
                writer.write(close_frame(4001))
                await writer.drain()
                writer.close()
                return
            send(json.dumps({"event": "pusher:connection_established",
                             "data": json.dumps({"socket_id": f"{conn}.{conn}", "activity_timeout": 120})}))
        if platform == "ssn":  # (its API's channel 4 sends from the start: nothing to ask for)
            joined()
        try:
            while not state["closed"]:
                text = await read_message(reader, seen)
                if text is None:
                    break
                if platform == "twitch":
                    for ln in text.split("\r\n"):
                        if not ln:
                            continue
                        if ln.startswith("PASS "):
                            self.log(platform, conn, "client", text="PASS (a guest's)")
                            continue
                        if ln.startswith("PONG"):
                            self.log(platform, conn, "pong", text=ln)
                            continue
                        self.log(platform, conn, "client", text=ln)
                        if ln.startswith("NICK "):
                            state["nick"] = ln[5:].strip()
                        elif ln.startswith("JOIN #"):
                            state["channel"] = ln[6:].strip()
                            nick = state.get("nick", "justinfan1")
                            send(f":tmi.twitch.tv 001 {nick} :Welcome, GLHF!\r\n:tmi.twitch.tv 376 {nick} :>")
                            send(f":{nick}!{nick}@{nick}.tmi.twitch.tv JOIN #{state['channel']}\r\n"
                                 f":{nick}.tmi.twitch.tv 353 {nick} = #{state['channel']} :{nick}\r\n"
                                 f":{nick}.tmi.twitch.tv 366 {nick} #{state['channel']} :End of /NAMES list")
                            joined()
                elif platform == "kick":
                    try:
                        msg = json.loads(text)
                    except ValueError:
                        self.log(platform, conn, "client", text=text[:200])
                        continue
                    if msg.get("event") == "pusher:pong":
                        self.log(platform, conn, "pong", text=text)
                        continue
                    self.log(platform, conn, "client", text=text[:200])
                    if msg.get("event") == "pusher:subscribe":
                        channel = (msg.get("data") or {}).get("channel", "")
                        state["chatroom"] = channel.split(".")[1] if channel.count(".") >= 2 else ""
                        send(json.dumps({"event": "pusher_internal:subscription_succeeded", "channel": channel,
                                         "data": "{}"}))
                        joined()
                elif platform == "pomf":
                    try:
                        msg = json.loads(text)
                    except ValueError:
                        msg = {}
                    if msg.get("action") == "ping":
                        self.log(platform, conn, "pong", text=text)
                        continue
                    self.log(platform, conn, "client", text=text[:200])
                    if msg.get("action") == "connect":
                        state["channel"] = str(msg.get("roomId", ""))
                        joined()
                else:
                    self.log(platform, conn, "client", text=text[:200])
                await writer.drain()
        except (asyncio.IncompleteReadError, ConnectionError, OSError):
            pass
        finally:
            if not state["closed"]:
                self.log(platform, conn, "closed")
            state["closed"] = True
            for t in tasks:
                t.cancel()
            try:
                writer.close()
            except OSError:
                pass


async def serve(a):
    srv = Server(a)

    async def client(reader, writer):
        await srv.serve_client(reader, writer)

    server = await asyncio.start_server(client, "127.0.0.1", a.port)
    async with server:
        await asyncio.sleep(a.seconds)


def listening(port):
    with socket.socket() as s:
        s.settimeout(0.5)
        return s.connect_ex(("127.0.0.1", port)) == 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("log")
    ap.add_argument("--port", type=int, default=38400)
    ap.add_argument("--seconds", type=float, default=600)
    ap.add_argument("--chat", default="viewer1:!gift|viewer2:!star|viewer3:!cheer")
    ap.add_argument("--start", type=float, default=2)
    ap.add_argument("--gap", type=float, default=1)
    ap.add_argument("--drop-after", type=float, default=0)
    ap.add_argument("--kick-bad-keys", type=int, default=0)
    ap.add_argument("--ping", type=float, default=5)
    ap.add_argument("--kick-chatroom", type=int, default=2915325)
    ap.add_argument("--kick-key", default="")
    ap.add_argument("--kick-descriptor-key", default="")
    ap.add_argument("--ssn-session", default="")
    ap.add_argument("--ssn-idle-drop", type=float, default=0)
    ap.add_argument("--rumble-429", type=int, default=0)
    ap.add_argument("--rumble-live-after", type=float, default=0)
    ap.add_argument("--youtube-live-after", type=float, default=0)
    ap.add_argument("--spawn", action="store_true")
    a = ap.parse_args()
    if a.spawn:
        args = [sys.executable, os.path.abspath(__file__)] + [x for x in sys.argv[1:] if x != "--spawn"]
        flags = {}
        if os.name == "nt":
            flags["creationflags"] = subprocess.DETACHED_PROCESS | subprocess.CREATE_NEW_PROCESS_GROUP
        else:
            flags["start_new_session"] = True
        subprocess.Popen(args, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, **flags)
        for _ in range(100):
            if listening(a.port):
                return 0
            time.sleep(0.1)
        print(f"the stand-in chat server didn't start on port {a.port}", file=sys.stderr)
        return 1
    open(a.log, "a").close()
    asyncio.run(serve(a))
    return 0


if __name__ == "__main__":
    sys.exit(main())
