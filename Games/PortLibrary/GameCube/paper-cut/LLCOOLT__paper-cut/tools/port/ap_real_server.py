#!/usr/bin/env python3
"""Starts a REAL Archipelago server (MultiServer.py from Archipelago's source release, in the ap-rig folder beside the
checkout: ap-rig/run_server.py, VERSIONS.md says which release) on a generated seed, for the testpass rows ap_real_*.
Used as a user_gen script: ap_real_server.py DEST --seed NAME [--port 38281] [--seconds 300]
  DEST         the server's log (the user folder's ap_server.log, a row's file_must reads it)
  --seed       a folder under ap-rig/out/ (made by ap-rig/gen.sh), its newest AP_*.zip is hosted
  --seconds    the server stops by itself after this long

The ap-rig folder is $AP_RIG, else ../ap-rig beside this checkout. Nothing of the rig, no seed and no Archipelago file
is ever committed: a row that names them says "needs_ap_rig": [seed, ...] and is skipped when they aren't there.
Server the port already has (an earlier row's, spawned by this script): stopped first, by its pid file."""
import argparse, glob, os, socket, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))


def rig_dir():
    return os.environ.get("AP_RIG") or os.path.join(os.path.dirname(REPO), "ap-rig")


def listening(port):
    try:
        with socket.create_connection(("127.0.0.1", port), timeout=0.5):
            return True
    except OSError:
        return False


def newest_seed(rig, seed):
    zips = sorted(glob.glob(os.path.join(rig, "out", seed, "AP_*.zip")), key=os.path.getmtime)
    return zips[-1] if zips else None


def stop_old(pidfile, port):
    try:
        pid = int(open(pidfile).read().strip())
    except (OSError, ValueError):
        return
    if os.name == "nt":
        subprocess.run(["taskkill", "/F", "/T", "/PID", str(pid)], capture_output=True)
    else:
        try:
            os.kill(pid, 9)
        except OSError:
            pass
    for _ in range(50):
        if not listening(port):
            break
        time.sleep(0.1)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("log")
    ap.add_argument("--seed", required=True)
    ap.add_argument("--port", type=int, default=38281)
    ap.add_argument("--seconds", type=float, default=300)
    ap.add_argument("--run", action="store_true", help="(inside: the detached wrapper)")
    ap.add_argument("--extra", default="", help="more MultiServer.py arguments")
    a = ap.parse_args()
    rig = rig_dir()
    data = newest_seed(rig, a.seed)
    if not data:
        print(f"no seed {a.seed} under {rig}/out (ap-rig/gen.sh {a.seed})", file=sys.stderr)
        return 1
    py = os.path.join(rig, "venv", "Scripts" if os.name == "nt" else "bin", "python" + (".exe" if os.name == "nt" else ""))
    cmd = [py, "-u", os.path.join(rig, "run_server.py"), data, "--port", str(a.port)] + (["--"] + a.extra.split() if a.extra else [])
    pidfile = os.path.join(rig, f"server_{a.port}.pid")
    if a.run:
        with open(a.log, "ab") as log:
            p = subprocess.Popen(cmd, stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT)
            open(pidfile, "w").write(str(p.pid))
            try:
                p.wait(timeout=a.seconds)
            except subprocess.TimeoutExpired:
                pass
            if os.name == "nt":
                subprocess.run(["taskkill", "/F", "/T", "/PID", str(p.pid)], capture_output=True)
            else:
                p.kill()
        return 0
    if listening(a.port):
        stop_old(pidfile, a.port)
        if listening(a.port):
            print(f"port {a.port} is taken by something that isn't the rig's server", file=sys.stderr)
            return 1
    open(a.log, "wb").close()
    args = [sys.executable, os.path.abspath(__file__), a.log, "--seed", a.seed, "--port", str(a.port), "--seconds",
            str(a.seconds), "--run"] + (["--extra", a.extra] if a.extra else [])
    flags = {}
    if os.name == "nt":
        flags["creationflags"] = subprocess.DETACHED_PROCESS | subprocess.CREATE_NEW_PROCESS_GROUP
    else:
        flags["start_new_session"] = True
    subprocess.Popen(args, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, **flags)
    for _ in range(300):
        if listening(a.port):
            return 0
        time.sleep(0.1)
    print(f"the server didn't start on port {a.port}: see {a.log}", file=sys.stderr)
    return 1


if __name__ == "__main__":
    sys.exit(main())
