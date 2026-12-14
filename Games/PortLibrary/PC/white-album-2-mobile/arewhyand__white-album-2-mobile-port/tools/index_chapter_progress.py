#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build optional save progress metadata from an owned WA2 installation."""
import argparse
from collections import defaultdict
from hashlib import sha256
import importlib
import json
import math
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

SCRIPT_NAME = re.compile(r"[123]\d{3}(?:_\d+)*$")
SPLIT_SCRIPT = re.compile(r"_[234]$")
VERIFIED_PATCHES = {
    "671408427341185c1331731e4cdc0e3d793b9754beb8e4c1e77e89d3db21ddf3",
    "1eadc347e90e2886e979515e6ed855b8a5192645d4c9ac82d92fe63a817278e8",
}


def bank_from(compiler, *archives):
    result = {}
    for path in archives:
        data = path.read_bytes()
        for entry in compiler.kcap.read_index(data):
            name = entry.name.lower()
            if not entry.is_folder and (
                name == "global.vrb" or SCRIPT_NAME.fullmatch(name[:-4]) and name.endswith((".bnr", ".txt"))
            ):
                result[name] = compiler._read_pak_entry(data, entry)
    return result


def message_addresses(compiler, code, include_zero=False):
    _, start = compiler.parse_bnr_header(code)
    messages = defaultdict(set)
    for offset, instruction in compiler.decode_entry_insns(code, start, len(code)):
        if instruction not in ((4, 130), (4, 131), (4, 133)) or offset < start + 32:
            continue
        a = struct.unpack_from("<8I", code, offset - 32)
        if a[0] == 3 and a[2:4] == (5, 3) and a[5:7] == (5, 3) and int(not include_zero) <= a[4] < 4096:
            messages[a[4]].add(a[1])
    return messages


def build_sources(compiler, bank):
    variables = compiler.build_flags.parse_vrb(bank["global.vrb"])
    cfg = {"version": 1, "vars": [{"idx": i, "init": v["init"]} for i, v in enumerate(variables)], "scripts": {}}
    ids, addresses = {}, {}
    for name in sorted(bank):
        if not name.endswith(".bnr") or name[:-4] + ".txt" not in bank:
            continue
        script, code = name[:-4], bank[name]
        tokens = bank[script + ".txt"].decode("cp932", "replace").split(",")
        events, _ = compiler.parse_txt.parse_tokens(tokens)
        addresses[script] = message_addresses(compiler, code)
        unique = {next(iter(slots)): message for message, slots in addresses[script].items() if len(slots) == 1}
        ids[script] = [unique.get(e.get("tok"), 0) if e["t"] in ("say", "narrate") else 0 for e in events]
        cfg["scripts"][script] = compiler.compile_script_cfg(code, tokens, events)
    return cfg, ids, addresses


def split_story_tail(compiler, bank, original, patch_bank):
    # A script shares a separately addressable copy of its ending with the
    # revised English archives. Require an exact, ordered Japanese text match
    # before treating the copy as the same set of narrative passages.
    parent, tail = "1012_030", "1012_030_2"
    if parent not in original or tail not in original:
        return None
    def normalize(text):
        return re.sub(r"\\[kn]|\s+|<[^>]+>", "", text)

    def text_by_message(name, addresses):
        slots = bank[name + ".txt"].decode("cp932").split(",")
        return {message: normalize(slots[next(iter(indices))])
                for message, indices in addresses.items() if len(indices) == 1}

    tail_code = bank[tail + ".bnr"]
    tail_addresses = message_addresses(compiler, tail_code, include_zero=True)
    patch_addresses = message_addresses(compiler, patch_bank.get(tail + ".bnr", tail_code), include_zero=True)
    ending = text_by_message(tail, tail_addresses)
    main = text_by_message(parent, original[parent])
    if not ending or max(main) <= max(ending):
        return None
    offset = max(main) - max(ending)
    if not all(text and text == main.get(mid + offset) for mid, text in ending.items()):
        return None
    if (set(ending) != set(range(max(ending) + 1)) or
        not all(indices <= patch_addresses.get(mid, set()) if mid == 0 else indices == patch_addresses.get(mid)
                for mid, indices in tail_addresses.items())):
        return None
    return tail, parent, offset, next(iter(tail_addresses[0])), tail_addresses


def patch_aliases(compiler, patch_bank, original):
    overlay = {name[:-4]: message_addresses(compiler, code)
               for name, code in patch_bank.items() if name.endswith(".bnr")}
    effective = original | overlay
    aliases = {}
    for name, messages in overlay.items():
        base = SPLIT_SCRIPT.sub("", name)
        if len(name) <= 8 and name != base and name not in original and base in original and messages:
            if all(original[base].get(n) == slots for n, slots in messages.items()):
                aliases[name] = [base, 0, 0]
    for alias, (name, _, _) in aliases.items():
        first, second = effective[name], overlay[alias]
        effective[name] = {n: first.get(n, set()) | second.get(n, set()) for n in first.keys() | second.keys()}
    return aliases, effective


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game", type=Path, required=True, help="Read-only original game installation.")
    parser.add_argument("--web", type=Path, required=True, help="Local naczo5/white-album2-web checkout.")
    parser.add_argument("--patch", type=Path, help="Verified en.pak to validate English split scripts.")
    parser.add_argument("--output", type=Path, required=True, help="New chapter-progress.json in a separate output directory.")
    args = parser.parse_args()
    if args.output.name != "chapter-progress.json" or args.output.resolve().is_relative_to(args.game.resolve()):
        parser.error("Write chapter-progress.json outside the source installation.")

    web = args.web.resolve() / "wa2-web"
    sys.path.insert(0, str(web / "tools"))
    compiler = importlib.import_module("build_cfg")
    ic, main_archive = args.game / "IC/script.pak", args.game / "script.pak"
    bank = bank_from(compiler, ic, main_archive)
    cfg, ids, original = build_sources(compiler, bank)
    if args.patch and sha256(args.patch.read_bytes()).hexdigest() not in VERIFIED_PATCHES:
        parser.error("Pass a verified MAO or Todokanai archive to index English split scripts.")
    patch_bank = bank_from(compiler, args.patch) if args.patch else {}
    aliases, effective = patch_aliases(compiler, patch_bank, original)
    duplicate = split_story_tail(compiler, bank, original, patch_bank)
    if duplicate is not None:
        tail, parent, offset, zero_slot, tail_addresses = duplicate
        aliases[tail] = [parent, offset, zero_slot]
        # A verified English revision replaces the equivalent tail with a
        # call to the copy. The original copy keeps the same message and slot
        # addresses in both patches.
        for mid in tail_addresses:
            effective[parent][mid + offset] = original[parent][mid + offset]
    analyzer = Path(__file__).with_name("trace_chapter_progress.mjs")
    with tempfile.TemporaryDirectory(prefix="wa2-progress-") as scratch:
        source, result = Path(scratch) / "source.json", Path(scratch) / "result.json"
        source.write_text(json.dumps({"cfg": cfg, "ids": ids, "aliases": aliases}, ensure_ascii=True), encoding="utf8")
        subprocess.run(["node", "--max-old-space-size=2048", str(analyzer), str(source),
                        str(web / "web/src/engine/cfg-vm.ts"), str(result)], check=True)
        traces = json.loads(result.read_text(encoding="utf8"))

    scripts, verified = {}, []
    for chapter, report in traces.items():
        addresses = report["positions"]
        reachable = set(addresses)
        candidates = set()
        for name, messages in ids.items():
            if not name.startswith(chapter):
                continue
            canonical, offset, _ = aliases.get(name, (name, 0, 0))
            candidates.update(f"{canonical}:{mid + offset}" for mid in messages if mid)
        for address, interval in addresses.items():
            script, mid = address.split(":")
            if len(script) > 8 or not original[script][int(mid)].issubset(effective[script].get(int(mid), set())):
                continue
            lo, hi = interval
            scripts.setdefault(script, []).append([int(mid), math.floor(10000 * lo), math.floor(10000 * hi)])
        indexed = sum(len(v) for script, v in scripts.items() if script.startswith(chapter))
        complete = reachable == candidates and indexed == len(reachable)
        if complete:
            verified.append(int(chapter))
        print(f"Chapter {chapter}: {report['paths']} terminal paths, {indexed} indexed passages, exhaustive coverage {complete}.")

    result = {"version": 1, "english": args.patch is not None, "ic": sha256(ic.read_bytes()).hexdigest(),
              "main": sha256(main_archive.read_bytes()).hexdigest(),
              "aliases": {k: v for k, v in sorted(aliases.items()) if v[0] in scripts},
              "scripts": {k: sorted(v) for k, v in sorted(scripts.items())}, "verifiedCompletion": verified}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("x", encoding="utf8") as out:
        json.dump(result, out, separators=(",", ":"))


if __name__ == "__main__":
    main()
