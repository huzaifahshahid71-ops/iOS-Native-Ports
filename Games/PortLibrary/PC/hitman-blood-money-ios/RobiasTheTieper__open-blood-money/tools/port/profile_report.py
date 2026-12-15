#!/usr/bin/env python3
"""Fold an OPENBLOOD_PROFILE file (port/engine/debug/_sdl/profilersdl.cpp) into a report.

  profile_report.py PROFILE --exe openbloodmoney.exe                 self and inclusive time
  profile_report.py PROFILE --exe openbloodmoney.exe --callees NAME  what NAME's time went to
  profile_report.py PROFILE --exe openbloodmoney.exe --callers NAME  who called NAME
  profile_report.py PROFILE --exe openbloodmoney.exe --lines NAME    NAME's own samples by source line
  profile_report.py PROFILE --exe openbloodmoney.exe --frames 3967-3969,4210
                                        only the samples of those game frames (the perf log's hitches)

The profile names the executable's addresses by offset; llvm-symbolizer names
them from the executable and the PDB beside it, which must be the build that
was profiled. NAME matches any function whose name contains it.
"""
import argparse
import collections
import shutil
import subprocess
import sys


def read_profile(path):
    header, names, samples = "", {}, []
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            if line.startswith("#"):
                header = line.strip()
            elif line.startswith("S "):
                _, key, name = line.rstrip("\n").split(" ", 2)
                names[key] = name
            elif line.strip():
                words = line.split()
                # Samples start with their game frame ("F1234", never a lowercase hex key); older files have none.
                frame = int(words.pop(0)[1:]) if words[0].startswith("F") else None
                samples.append((frame, words))
    return header, names, samples


def symbolize(symbolizer, exe, offsets, extra):
    """One block of llvm-symbolizer output per offset: function, file:line, [inlined callers]."""
    if not offsets:
        return []
    out = subprocess.run([symbolizer, "--relative-address", "--demangle", f"--obj={exe}", *extra],
                         input="".join(f"0x{o}\n" for o in offsets), capture_output=True, text=True, check=True).stdout
    return out.strip("\n").split("\n\n")


def parse_frames(text):
    """"3967-3969,4210" as a set of frame numbers."""
    frames = set()
    for part in text.split(","):
        first, _, last = part.strip().partition("-")
        frames.update(range(int(first), int(last or first) + 1))
    return frames


def short(name, width=100):
    return name if len(name) <= width else name[: width - 3] + "..."


def table(title, counter, total, top):
    print(f"\n== {title}")
    for name, count in counter.most_common(top):
        print(f"{100.0 * count / total:6.2f}% {count:7d}  {short(name)}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("profile")
    parser.add_argument("--exe", required=True, help="the openbloodmoney.exe that was profiled (its PDB beside it)")
    parser.add_argument("--top", type=int, default=40)
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--callees")
    group.add_argument("--callers")
    group.add_argument("--lines")
    parser.add_argument("--frames", help="keep only these game frames: comma-separated numbers and A-B ranges")
    arguments = parser.parse_args()
    symbolizer = shutil.which("llvm-symbolizer")
    if not symbolizer:
        sys.exit("llvm-symbolizer is not on PATH")
    header, names, tagged = read_profile(arguments.profile)
    if arguments.frames:
        wanted = parse_frames(arguments.frames)
        tagged = [(frame, words) for frame, words in tagged if frame is not None and frame in wanted]
    samples = [words for _, words in tagged]
    offsets = {k: n[5:] for k, n in names.items() if n.startswith("@exe+")}
    exe_keys = list(offsets)
    for key, block in zip(exe_keys, symbolize(symbolizer, arguments.exe, list(offsets.values()), ["--no-inlines"])):
        function = block.split("\n")[0].strip()
        if function and function != "??":
            names[key] = function
    total = len(samples)
    print(f"{header}\n{total} samples")

    if arguments.lines:
        # Self samples of the matching function, by the innermost inlined
        # function and line, with the line of the function it was inlined into.
        leaf = collections.Counter(s[0] for s in samples if arguments.lines in names.get(s[0], ""))
        keys = [k for k in leaf if k in offsets]
        rows = collections.Counter()
        for key, block in zip(keys, symbolize(symbolizer, arguments.exe, [offsets[k] for k in keys], [])):
            parts = block.split("\n")
            inner = f"{parts[0]}  {parts[1].rsplit('/', 1)[-1]}"
            rows[f"{inner}  <- {parts[-1].rsplit('/', 1)[-1]}" if len(parts) > 2 else inner] += leaf[key]
        table(f"self samples in {arguments.lines} by line", rows, total, arguments.top)
        return

    named = [[names.get(k, k) for k in s] for s in samples]
    if arguments.callees or arguments.callers:
        target = arguments.callees or arguments.callers
        counter = collections.Counter()
        for stack in named:
            seen = set()
            for i, name in enumerate(stack):
                if target not in name:
                    continue
                other = (stack[i - 1] if i else "<self>") if arguments.callees else (stack[i + 1] if i + 1 < len(stack) else "<root>")
                if other not in seen:
                    seen.add(other)
                    counter[other] += 1
        table(f"{'callees' if arguments.callees else 'callers'} of {target} (inclusive)", counter, total, arguments.top)
        return

    table("self", collections.Counter(s[0] for s in named if s), total, arguments.top)
    table("inclusive", collections.Counter(n for s in named for n in set(s)), total, arguments.top)


if __name__ == "__main__":
    main()
