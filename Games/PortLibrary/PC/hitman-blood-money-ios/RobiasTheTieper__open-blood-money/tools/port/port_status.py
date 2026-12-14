#!/usr/bin/env python3
import argparse
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import time

sys.path.insert(0, str(Path(__file__).resolve().parent))
from port_units import ROOT, load_port_config, port_engine_sources, port_units

DIAGNOSTIC = re.compile(r"^(?P<file>[^:\s][^:]*):(?P<line>\d+):\d+: (?P<kind>error|fatal error): (?P<message>.*)$")
QUOTED = re.compile(r"'[^']*'")
NUMBER = re.compile(r"\b\d+\b")


def compile_command(config, source, target, syntax_only):
    is_cxx = source.endswith(".cpp")
    command = ["clang++" if is_cxx else "clang"]
    if target:
        command.append(f"--target={target}")
    command += config["flags"]
    command += config["cxx_flags"] if is_cxx else config["c_flags"]
    for define in config["defines"]:
        command.append(f"-D{define}")
    command += ["-Isrc", "-w", "-ferror-limit=0", "-fno-color-diagnostics", "-fno-caret-diagnostics"]
    imgui = ROOT / f"tools/third_party/port/imgui-{config['imgui']['version']}"
    if imgui.exists():
        command += [f"-I{imgui}", f"-I{imgui}/backends"]
    command += ["-fsyntax-only"] if syntax_only else ["-c", "-o", os.devnull]
    command.append(source)
    return command


def log_path(source):
    return ROOT / "build/port/logs" / (source + ".log")


def start_job(config, source, target, syntax_only):
    command = compile_command(config, source, target, syntax_only)
    log = log_path(source)
    log.parent.mkdir(parents=True, exist_ok=True)
    with log.open("w") as stream:
        return subprocess.Popen(command, cwd=ROOT, stdout=subprocess.DEVNULL, stderr=stream)


def run_all(config, sources, target, syntax_only, jobs):
    pending = list(sources)
    running = {}
    results = {}
    while pending or running:
        while pending and len(running) < jobs:
            source = pending.pop(0)
            running[source] = start_job(config, source, target, syntax_only)
        finished = []
        for source, process in running.items():
            if process.poll() is not None:
                finished.append(source)
        for source in finished:
            process = running.pop(source)
            results[source] = {"returncode": process.returncode, "stderr": log_path(source).read_text(errors="replace")}
        if not finished:
            time.sleep(0.02)
    return results


def parse_errors(stderr):
    errors = []
    for line in stderr.splitlines():
        match = DIAGNOSTIC.match(line)
        if match:
            errors.append(match.groupdict())
    return errors


def normalise(message):
    return NUMBER.sub("N", QUOTED.sub("'…'", message))


def summarise(results):
    units = {}
    sites = {}
    for source, result in sorted(results.items()):
        errors = parse_errors(result["stderr"])
        units[source] = {"ok": result["returncode"] == 0, "errors": len(errors)}
        if errors:
            units[source]["first_error"] = f"{errors[0]['file']}:{errors[0]['line']}: {errors[0]['message']}"
        for error in errors:
            key = f"{error['file']}:{error['line']}: {error['message']}"
            sites[key] = normalise(error["message"])
    categories = {}
    for message in sites.values():
        categories[message] = categories.get(message, 0) + 1
    return units, sites, categories


def count_passing(units):
    passing = 0
    for unit in units.values():
        if unit["ok"]:
            passing += 1
    return passing


def site_files(sites):
    counts = {}
    for key in sites:
        path = key.split(":", 1)[0]
        counts[path] = counts.get(path, 0) + 1
    return counts


def print_ranked(title, counts, limit):
    print(title)
    ranked = sorted(counts.items(), key=lambda item: (-item[1], item[0]))
    for name, count in ranked[:limit]:
        print(f"  {count:6}  {name}")


def main():
    parser = argparse.ArgumentParser(description="Compile every port game unit with the host clang and report failures")
    parser.add_argument("--target", help="clang target triple, for example arm64-apple-macos14")
    parser.add_argument("--syntax-only", action="store_true")
    parser.add_argument("--jobs", type=int, default=os.cpu_count())
    parser.add_argument("--top", type=int, default=30)
    parser.add_argument("units", nargs="*")
    arguments = parser.parse_args()
    config = load_port_config()
    sources = arguments.units or port_units(config)
    engine_sources = [] if arguments.units else port_engine_sources()
    results = run_all(config, sources + engine_sources, arguments.target, arguments.syntax_only, arguments.jobs)
    engine_results = {}
    for source in engine_sources:
        engine_results[source] = results.pop(source)
    units, sites, categories = summarise(results)
    engine_units, engine_sites, _ = summarise(engine_results)
    output = ROOT / "build/port/status.json"
    output.parent.mkdir(parents=True, exist_ok=True)
    report = {"target": arguments.target or "host", "units": units, "sites": sites,
              "port_engine": engine_units, "port_engine_sites": engine_sites}
    output.write_text(json.dumps(report, indent=1, sort_keys=True))
    print(f"{count_passing(units)} of {len(units)} units compile ({report['target']}); {len(sites)} distinct error sites")
    if engine_units:
        print(f"{count_passing(engine_units)} of {len(engine_units)} port engine sources compile; "
              f"{len(engine_sites)} distinct error sites")
    print_ranked("Error kinds by distinct site:", categories, arguments.top)
    print_ranked("Files with the most error sites:", site_files(sites), arguments.top)
    print(f"Details: {output.relative_to(ROOT)}")
    failed = (len(units) - count_passing(units)) + (len(engine_units) - count_passing(engine_units))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
