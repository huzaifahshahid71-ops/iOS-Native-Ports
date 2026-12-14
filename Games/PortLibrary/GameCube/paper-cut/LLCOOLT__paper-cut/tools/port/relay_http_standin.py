#!/usr/bin/env python3
"""Starts the relay's web side as a local stand-in for one test (a scenario's user_gen):

  relay_http_standin.py LOG --port P [--seconds S] [--fill BOARD=N ...] [--fill-daily N]

runs tools/port/relay_http_standin.mjs (the real worker, port/relay/src/index.js, under node) on
http://127.0.0.1:P on its own, its lines ("[relay-standin] GET /board?... -> 200 board 3") into LOG (the
test's user folder: a scenario's file_must reads them), and returns once it listens. The game is pointed at it
with $TTYD_RELAY_HTTP=http://127.0.0.1:P. It stops by itself after S seconds (default 900)."""
import argparse
import os
import shutil
import socket
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))


def listening(port):
    try:
        with socket.create_connection(("127.0.0.1", port), timeout=0.2):
            return True
    except OSError:
        return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("log")
    ap.add_argument("--port", type=int, required=True)
    ap.add_argument("--seconds", type=int, default=900)
    ap.add_argument("--fill", action="append", default=[])
    ap.add_argument("--fill-daily", type=int, default=0)
    a = ap.parse_args()
    node = shutil.which("node")
    if node is None:
        print("no node on PATH (the stand-in runs the relay worker under node)", file=sys.stderr)
        return 1
    if listening(a.port):
        print(f"port {a.port} is taken already", file=sys.stderr)
        return 1
    args = [node, os.path.join(HERE, "relay_http_standin.mjs"), str(a.port), "--seconds", str(a.seconds)]
    for f in a.fill:
        args += ["--fill", f]
    if a.fill_daily > 0:
        args += ["--fill-daily", str(a.fill_daily)]
    flags = {}
    if os.name == "nt":
        flags["creationflags"] = subprocess.DETACHED_PROCESS | subprocess.CREATE_NEW_PROCESS_GROUP
    else:
        flags["start_new_session"] = True
    log = open(a.log, "ab")
    subprocess.Popen(args, stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT, **flags)
    for _ in range(100):
        if listening(a.port):
            return 0
        time.sleep(0.1)
    print(f"the relay stand-in didn't start on port {a.port}", file=sys.stderr)
    return 1


if __name__ == "__main__":
    sys.exit(main())
