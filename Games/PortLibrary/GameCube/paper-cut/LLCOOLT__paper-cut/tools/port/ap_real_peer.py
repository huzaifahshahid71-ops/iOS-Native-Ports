#!/usr/bin/env python3
"""Another player in a REAL Archipelago room (tools/port/ap_real_server.py), for the ap_real_* rows: connects as a
slot, does what it is told and writes what the server sent to DEST (one JSON object per line). Python's standard
library only (its own small WebSocket client).

  ap_real_peer.py DEST --slot Checker --game ChecksFinder [--port 38281] [--tags DeathLink]
                       [--do ACTION ...] [--wait SECONDS]

ACTIONs, in order:
  checks           send every location this slot still has missing (its finds go to whoever's items they hold)
  deathlink        a DeathLink bounce, from this slot
  say:TEXT         a chat line / server command ("say:!hint Fire Flower")
  sleep:SECONDS    wait
After the actions the peer listens --wait seconds (default 2) and leaves."""
import argparse, base64, json, os, socket, struct, sys, time, uuid


class WS:
    def __init__(self, host, port):
        self.s = socket.create_connection((host, port), timeout=10)
        key = base64.b64encode(os.urandom(16)).decode()
        self.s.sendall((f"GET / HTTP/1.1\r\nHost: {host}:{port}\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n"
                        f"Sec-WebSocket-Key: {key}\r\nSec-WebSocket-Version: 13\r\n\r\n").encode())
        head = b""
        while b"\r\n\r\n" not in head:
            c = self.s.recv(1)
            if not c:
                raise OSError("no handshake")
            head += c
        if b" 101 " not in head.split(b"\r\n")[0]:
            raise OSError("handshake refused: " + head.split(b"\r\n")[0].decode())
        self.buf = b""

    def send(self, text):
        data = text.encode()
        n = len(data)
        hdr = bytes([0x81])
        hdr += bytes([0x80 | n]) if n < 126 else (bytes([0x80 | 126]) + struct.pack(">H", n) if n < 65536
                                                    else bytes([0x80 | 127]) + struct.pack(">Q", n))
        mask = os.urandom(4)
        self.s.sendall(hdr + mask + bytes(b ^ mask[i % 4] for i, b in enumerate(data)))

    def _read(self, n):
        while len(self.buf) < n:
            c = self.s.recv(65536)
            if not c:
                raise EOFError
            self.buf += c
        out, self.buf = self.buf[:n], self.buf[n:]
        return out

    def recv(self, timeout):
        """one text message, or None after timeout"""
        self.s.settimeout(timeout)
        text = b""
        try:
            while True:
                b0, b1 = self._read(2)
                n = b1 & 0x7F
                if n == 126:
                    n = struct.unpack(">H", self._read(2))[0]
                elif n == 127:
                    n = struct.unpack(">Q", self._read(8))[0]
                data = self._read(n)
                op = b0 & 0x0F
                if op == 9:  # ping
                    self.s.sendall(bytes([0x8A, 0x80 | len(data)]) + b"\0\0\0\0" + data)
                    continue
                if op == 8:
                    raise EOFError
                text += data
                if b0 & 0x80:
                    return text.decode()
        except socket.timeout:
            return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("dest")
    ap.add_argument("--slot", required=True)
    ap.add_argument("--game", required=True)
    ap.add_argument("--port", type=int, default=38281)
    ap.add_argument("--tags", default="")
    ap.add_argument("--do", action="append", default=[])
    ap.add_argument("--wait", type=float, default=2.0)
    a = ap.parse_args()
    log = open(a.dest, "a", encoding="utf-8")
    ws = WS("127.0.0.1", a.port)
    state = {"missing": [], "connected": False}

    def pump(timeout):
        end = time.time() + timeout
        while True:
            left = end - time.time()
            m = ws.recv(max(0.05, left))
            if m is None:
                return
            for p in json.loads(m):
                log.write(json.dumps({"peer": a.slot, **p}) + "\n")
                log.flush()
                if p["cmd"] == "Connected":
                    state["connected"] = True
                    state["missing"] = p["missing_locations"]
                if p["cmd"] == "ConnectionRefused":
                    raise SystemExit("refused: " + json.dumps(p))
            if time.time() >= end:
                return

    pump(1.0)  # RoomInfo
    tags = ["AP"] + [t for t in a.tags.split(",") if t]
    ws.send(json.dumps([{"cmd": "Connect", "password": "", "game": a.game, "name": a.slot, "uuid": str(uuid.uuid4()),
                         "version": {"major": 0, "minor": 6, "build": 8, "class": "Version"}, "items_handling": 0,
                         "tags": tags, "slot_data": False}]))
    pump(1.5)
    if not state["connected"]:
        raise SystemExit("not connected")
    for act in a.do:
        if act == "checks":
            ws.send(json.dumps([{"cmd": "LocationChecks", "locations": state["missing"]}]))
        elif act == "deathlink":
            ws.send(json.dumps([{"cmd": "Bounce", "tags": ["DeathLink"], "data": {
                "time": time.time(), "source": a.slot, "cause": f"{a.slot} fell (the ap_real peer)"}}]))
        elif act.startswith("say:"):
            ws.send(json.dumps([{"cmd": "Say", "text": act[4:]}]))
        elif act.startswith("sleep:"):
            pump(float(act[6:]))
            continue
        else:
            raise SystemExit("unknown action " + act)
        pump(0.5)
    pump(a.wait)
    return 0


if __name__ == "__main__":
    sys.exit(main())
