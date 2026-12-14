#!/usr/bin/env python3
"""Stress the native port and collect the crashes it produces.

Modes:
  scenes  one process per scene, each load and played for --seconds
  cycle   one process that switches through every scene every N frames
  states  one process that saves and reloads a state every 600 frames
  mixed   a cycle run with the state test enabled and the overlay actions traced
  menu    the boot menu and safehouse driven by button input, relaunched until
          --seconds have passed (the game's Quit entry ends a run normally)

Crashes are grouped by the symbols at the top of the macOS crash report, and
each run keeps the port's own log (which carries the scene, frame and recent
debug-UI actions) and a copy of the .ips report.
"""
import argparse
import io
import json
import os
import shutil
import signal
import subprocess
import sys
import time
import re
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import disc

ROOT = Path(__file__).resolve().parents[2]
GAME = ROOT / "build/port/cmake/openbloodmoney"
ISO = Path(disc.default_iso())
REPORTS = Path.home() / "Library/Logs/DiagnosticReports"
ENGINE_SCENES = {"loader_sequence", "errormessages"}
# AddressSanitizer reports the original code already produces; the port keeps
# them (see docs/development/port/stability.md).
KNOWN_ASAN = [
    ("scriptfunctionssdl.cpp:123 in PayloadToGuest", "checkinside one-REF payload"),
    ("ccom.cpp:483 in CCom::AddValOfType", "LoadZDefines over-read"),
    ("sound.cpp:478 in ZDllSound::AddEvent", "eleven-byte event-name compare"),
]

DEFAULT_INPUT = """60 1000000 cross 1 90 10
90 1000000 start 1 1500 10
120 1000000 lefty -1.0 0 0
"""
MENU_INPUT = ROOT / "tools/port/menu-input.txt"


def scene_names(iso):
    """Every loadable scene name, derived like DiscArchiveSceneName."""
    names = []
    with iso.open("rb") as stream:
        entries = [(path, size) for path, _, size in disc.walk(stream)]
        for path, _ in entries:
            upper = path.upper()
            if not upper.endswith(".ZIP") or not upper.startswith("SCENES/"):
                continue
            parts = path.split("/")
            if len(parts) not in (2, 3):
                continue
            try:
                data = disc.read_file(stream, path)
                archive = zipfile.ZipFile(io.BytesIO(data))
            except Exception:
                continue
            stem = None
            for member in archive.namelist():
                if member.upper().endswith(".SUP"):
                    stem = os.path.basename(member)[:-4]
                    break
            if not stem or stem.lower() in ENGINE_SCENES:
                continue
            name = f"{parts[1]}/{stem}" if len(parts) == 3 else stem
            if name not in names:
                names.append(name)
    names.sort()
    return names


def report_pid(path):
    try:
        text = path.read_text(errors="replace")
        _, body = text.split("\n", 1)
        return json.loads(body).get("pid")
    except Exception:
        return None


def newest_report(started, pid):
    """The crash report for this child, not for another openbloodmoney process."""
    candidates = [p for p in REPORTS.glob("openbloodmoney-*.ips")
                  if p.stat().st_mtime >= started and report_pid(p) == pid]
    return max(candidates, key=lambda p: p.stat().st_mtime) if candidates else None


def report_signature(path):
    try:
        text = path.read_text(errors="replace")
        _, body = text.split("\n", 1)
        report = json.loads(body)
        for thread in report.get("threads", []):
            if not thread.get("triggered"):
                continue
            symbols = []
            for frame in thread.get("frames", [])[:8]:
                name = frame.get("symbol") or ""
                if name and name not in symbols:
                    symbols.append(name)
            return " | ".join(symbols[:4])
    except Exception:
        pass
    return "unknown"


def log_signature(log):
    lines = log.read_text(errors="replace").splitlines() if log.exists() else []
    for line in lines:
        if line.startswith("fatal signal"):
            return line.strip()
    for line in lines:
        if "AddressSanitizer" in line or "scheduledevent:" in line or "REF wider than 32 bits" in line:
            return line.strip()
    return ""


def run_process(name, timeout, environment, extra_arguments, log_path, output, binary=GAME):
    started = time.time()
    with log_path.open("w") as log:
        process = subprocess.Popen([str(binary), str(ISO), *extra_arguments], stdout=log, stderr=subprocess.STDOUT,
                                   env=environment, cwd=str(ROOT))
        deadline = started + timeout
        while time.time() < deadline and process.poll() is None:
            time.sleep(1.0)
        crashed = False
        if process.poll() is None:
            process.send_signal(signal.SIGTERM)
            try:
                process.wait(timeout=10)
            except subprocess.TimeoutExpired:
                process.kill()
                process.wait()
            status = "ok"
        else:
            status = "crash" if process.returncode < 0 else "exit"
            crashed = process.returncode < 0
    log_text = log_path.read_text(errors="replace")
    known = None
    if "AddressSanitizer" in log_text:
        summary = re.search(r"SUMMARY: AddressSanitizer:.*", log_text)
        if summary:
            for pattern, label in KNOWN_ASAN:
                if pattern in summary.group(0):
                    known = label
                    break
    if known:
        status = "known"
        crashed = False
    elif "fatal signal" in log_text or "AddressSanitizer" in log_text:
        crashed = True
        status = "crash"
    signature = ("AddressSanitizer known: " + known) if known else log_signature(log_path)
    report = newest_report(started, process.pid)
    if report:
        copied = output / f"{name}-{report.name}"
        shutil.copy2(report, copied)
        signature = report_signature(report) or signature
    if crashed:
        (output / f"{name}-crash.txt").write_text(log_text[-40000:])
    return {"name": name, "status": status, "signature": signature, "log": str(log_path),
            "seconds": round(time.time() - started, 1), "report": report.name if report else ""}


def environment_for(args, extra=None):
    environment = dict(os.environ)
    environment["OPENBLOOD_DEBUG_UI"] = "0" if not args.overlay else "1"
    environment["OPENBLOOD_DEBUG_UI_TRACE"] = "1"
    environment["OPENBLOOD_INPUT_SCRIPT"] = str(args.input)
    if extra:
        environment.update(extra)
    return environment


def main():
    parser = argparse.ArgumentParser(description="Stress the native port and collect crashes")
    parser.add_argument("mode", choices=["scenes", "cycle", "states", "mixed", "menu"])
    parser.add_argument("--seconds", type=float, default=75.0)
    parser.add_argument("--scene", action="append", default=[])
    parser.add_argument("--input", type=Path, default=None)
    parser.add_argument("--output", type=Path, default=None)
    parser.add_argument("--overlay", action="store_true")
    parser.add_argument("--period", type=int, default=600, help="frames per scene in cycle mode")
    parser.add_argument("--resume", type=Path, default=None)
    parser.add_argument("--binary", type=Path, default=None, help="openbloodmoney executable (default build/port/cmake)")
    arguments = parser.parse_args()

    binary = arguments.binary or GAME
    if not binary.exists():
        return "the port is not built"
    if arguments.input is None and arguments.mode == "menu":
        arguments.input = MENU_INPUT
    if arguments.input is None:
        arguments.input = ROOT / "build/port/stress-input.txt"
        arguments.input.parent.mkdir(parents=True, exist_ok=True)
        arguments.input.write_text(DEFAULT_INPUT)
    scenes = arguments.scene or scene_names(ISO)

    results = {}
    if arguments.resume and (arguments.resume / "summary.json").exists():
        for row in json.loads((arguments.resume / "summary.json").read_text())["results"]:
            results[row["name"]] = row
    output = arguments.output or arguments.resume or (ROOT / "build/port/stress" / time.strftime("%Y%m%d-%H%M%S"))
    output.mkdir(parents=True, exist_ok=True)

    if arguments.mode == "menu":
        # The game leaves the process on its own Quit entry, so keep relaunching
        # until the time budget is spent; only a crash ends the loop early.
        environment = environment_for(arguments)
        started = time.time()
        iteration = 0
        while time.time() - started < arguments.seconds:
            iteration += 1
            name = f"menu-{iteration}"
            row = run_process(name, min(600.0, arguments.seconds - (time.time() - started)), environment, [],
                              output / f"{name}.log", output, binary)
            results[name] = row
            print(f"[{iteration}] {row['status']} {row['signature']}", flush=True)
            if row["status"] in ("crash", "known"):
                break
    elif arguments.mode in ("cycle", "mixed", "states"):
        environment = environment_for(arguments, {
            "OPENBLOOD_DEBUG_SCENE_TEST": ",".join(scenes),
            "OPENBLOOD_DEBUG_SCENE_TEST_FRAMES": str(arguments.period),
            "OPENBLOOD_DEBUG_STATE_TEST": "cycle" if arguments.mode in ("states", "mixed") else "",
            "OPENBLOOD_DEBUG_ITEM_TEST": "1" if arguments.mode in ("mixed",) else "",
            "OPENBLOOD_DEBUG_WEAPON_TEST": "1" if arguments.mode in ("mixed",) else "",
        })
        row = run_process(arguments.mode, arguments.seconds, environment, [], output / f"{arguments.mode}.log", output,
                          binary)
        results[arguments.mode] = row
        print(json.dumps(row, indent=1))
    else:
        for index, scene in enumerate(scenes):
            if results.get(scene, {}).get("status") == "ok":
                continue
            safe = scene.replace("/", "-")
            environment = environment_for(arguments)
            row = run_process(safe, arguments.seconds, environment, [f"DefaultScene={scene}"],
                              output / f"{safe}.log", output, binary)
            results[scene] = row
            print(f"[{index + 1}/{len(scenes)}] {scene}: {row['status']} {row['signature']}", flush=True)

    summary = {"mode": arguments.mode, "seconds": arguments.seconds, "scenes": scenes,
               "results": list(results.values())}
    (output / "summary.json").write_text(json.dumps(summary, indent=1))
    crashes = [row for row in results.values() if row["status"] == "crash"]
    print(f"{len(crashes)} crash(es) of {len(results)} run(s); output {output}")
    for row in crashes:
        print(f"  {row['name']}: {row['signature']}")
    return None


if __name__ == "__main__":
    sys.exit(main())
