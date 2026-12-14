"""
Name:        sound_code_coverage.py
Description: the code of the Z80 sound program no scenario runs: the static analysis's instructions against what the
             reference executed in every scenario, in stretches by the way into each, each group with its reason
Version:     0.1.0
Created:     29-11-2026
Modified:    29-11-2026
Author:      Sebastian Toyos

Usage: python tools/sound_code_coverage.py [--scenarios DIR] [--out FILE]   (after python tools/check_scenarios.py
       --reference-only)
Writes build/listing/sound_code_coverage.txt.

The instructions are the static analysis's (it takes seconds, so what this reads of it is computed every time), the
executed addresses those of build/scenarios/NAME/sound_executed.txt. The instructions no scenario runs are cut in
stretches: two of them are in one stretch when one goes on to the other (falls through, branches, jumps or calls),
and a stretch's ways in are the run instructions that go on to it (a branch the scenarios never take, a call they
never make), the tables of code addresses that hold one of its instructions, and the instructions that load its
address (a table runs where the instruction that loads its address runs). Each stretch is in a group: with no way
in, "nothing reaches"; else the first of GROUPS whose ranges hold its first instruction or one of whose tables holds
it; else the first of KINDS its ways in fit (the scenarios that run them: the test mode's, one stage's, all of them;
a table's entry or a branch). A stretch all of whose ways in are in code not run takes the group of the stretch
that holds them, up to one that code that runs goes to; one that never comes to such a stretch is code nothing
reaches. So every instruction not run is in a group with its reason.
"""
import re
import sys
from collections import defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402

ROOT = game_profile.ROOT
RESULTS = ROOT / "build" / "scenarios"
OUT = ROOT / "build" / "listing" / "sound_code_coverage.txt"

# the stretches known by what they are: (name, reason, {"ranges": [(first, stop)] their first instruction is in,
# "tables": [the tables of code addresses one of their ways in is an entry of]})
GROUPS = [
    ("command kinds not used", "kinds of command no effect has: sound_command reads an effect record's kind from its "
                               "first byte's low nibble and jumps through command_kinds (111B); effects 01-71 use "
                               "only the kinds 0, 1, 3, 7 and F",
     {"tables": [0x111B]}),
    ("track commands not used", "track bytes D0-FF no track of the songs or effects has (track_commands 2417, "
                                "track_commands_2 1C05, track_commands_3 4C33)",
     {"tables": [0x2417, 0x1C05, 0x4C33]}),
    ("NMI never armed", "the main loop's write to FC00, which arms the K053260's NMI, when F69C is not 0 (07C7-07D0), "
                        "and the NMI's handler (0066): nothing but 07D9's clearing writes F69C",
     {"ranges": [(0x0066, 0x0074), (0x07C7, 0x07D1)]}),
    ("sample forms not used", "a PCM sample's form of 12 bytes and a PCM sound's of 16, with a loop point (bits 0-1 of "
                              "their flags 2, or 2 and 3: 4784-47B0, 4D9A-4DBE): no sample or sound record has it",
     {"ranges": [(0x4784, 0x47B1), (0x4D9A, 0x4DBF)]}),
]

# the rest, by their ways in, in this order: the first that fits names the group
KINDS = [
    ("nothing reaches", "no way in from the code that runs: no instruction goes to it, no table holds it, nothing "
                        "loads its address, or only code that is itself never reached (sound_symbols.txt's "
                        "unreached_ functions among it)"),
    ("test mode", "the test mode's: the commands its sound page sends that the scripts do not choose"),
    ("one stage's", "of code only one stage's scenario runs: what its music and effects do otherwise"),
    ("every scenario's", "of code all the scenarios run (the reset, the main loop, the channels' routines, the "
                         "commands): a way a field of a track, a voice, a sample or a record sends the driver that "
                         "none of the scenarios' songs and effects has, or a board out of order"),
    ("entry not picked", "an entry of a table of code whose jump runs, never picked: a command or a track byte the "
                         "scenarios do not send"),
    ("branch not taken", "a branch or a call of code that runs, the way no scenario goes"),
]
TEST = "test_"
STAGE = "stage"
LOADS = re.compile(r"ld\s+(bc|de|hl|ix|iy),\$([0-9A-Fa-f]{4})$")


def analyse(image):
    """What this reads of the static analysis: every instruction (address, length, flow, target, text), the
    functions, the names, the entries of the tables of code addresses"""
    from z80 import analysis
    sound = analysis.load_program(image, ROOT / "sound_symbols.txt")
    instructions = {}
    for body in sound.bodies.values():
        for instruction in body.values():
            if instruction.address not in instructions:
                instructions[instruction.address] = [instruction.address, instruction.length, instruction.flow,
                                                     instruction.target, instruction.text]
    instructions = [[address, length, flow, target, text] for address, (address, length, flow, target, text)
                    in sorted(instructions.items())]
    functions = sorted(sound.entries)
    names = dict(sound.names)
    tables = []
    for address, symbol in sound.symbols.items():
        if symbol.kind == "jumps":
            for index in range(symbol.count):
                entry = sound.mem.r16(address + 2 * index)
                tables.append([address, index, entry])
    return {"instructions": instructions, "functions": functions, "names": names, "tables": tables}


def program():
    """analyse()'s"""
    image = game_profile.rom.build_sound(game_profile.rom.load_set(ROOT / "rom"))
    return analyse(image)


def load_runs(results):
    """{scenario: the addresses its reference run executed}"""
    runs = {}
    for folder in sorted(path for path in results.iterdir() if (path / "sound_executed.txt").is_file()):
        lines = (folder / "sound_executed.txt").read_text(encoding="ascii").splitlines()
        runs[folder.name] = {int(line, 16) for line in lines
                             if line and not line.startswith("#")}
    return runs


def successors(address, length, flow, target):
    """[(address it goes on to, how)]"""
    found = []
    if flow in ("normal", "branch", "call"):
        found.append((address + length, "falls through" if flow == "normal" else
                      "branch not taken" if flow == "branch" else "after the call"))
    if target is not None and flow in ("jump", "branch", "call"):
        found.append((target, "branch" if flow == "branch" else flow))
    return found


def stretches(code, run):
    """[(sorted addresses of a stretch)]: the instructions not run, joined where one goes on to the other"""
    parent = {address: address for address in code if address not in run}

    def root(address):
        while parent[address] != address:
            parent[address] = parent[parent[address]]
            address = parent[address]
        return address

    for address, (length, flow, target, _) in code.items():
        if address not in parent:
            continue
        for following, _ in successors(address, length, flow, target):
            if following in parent:
                parent[root(following)] = root(address)
    groups = defaultdict(list)
    for address in parent:
        groups[root(address)].append(address)
    return sorted((sorted(addresses) for addresses in groups.values()), key=lambda addresses: addresses[0])


def ways_in(stretch, predecessors, run, tables, loads):
    """[(kind, from, whether it ran)] of a stretch: run instructions that go on to it, tables, loads of its address"""
    inside = set(stretch)
    found = []
    for address in stretch:
        for source, how in predecessors.get(address, ()):
            if source not in inside:
                found.append((how, source, source in run))
    for address in stretch:
        for table, index in tables.get(address, ()):
            # a table runs where the instruction that loads its address runs (its dispatcher's ld); one loaded
            # from a base elsewhere (indexed below it, or a table of tables) is not known: None
            loaders = loads.get(table, [])
            ran = any(loader in run for loader in loaders) if loaders else None
            source = next((loader for loader in loaders if loader in run), loaders[0] if loaders else table)
            found.append((f"table {table:04X}[{index}]", source, ran))
        for loader in loads.get(address, ()):
            if loader not in inside:
                found.append(("address loaded", loader, loader in run))
    return found


def group_of(stretch, ways, runs_by_address, everyone):
    """The group's name: GROUPS by the first instruction's range (an entry point with no way in, as the NMI's handler,
    has its reason there), else nothing reaches, else GROUPS by a table it is an entry of, else KINDS by the ways in"""
    first = stretch[0]
    for name, _, places in GROUPS:
        if any(start <= first < stop for start, stop in places.get("ranges", ())):
            return name
    if not ways:
        return "nothing reaches"
    for name, _, places in GROUPS:
        if any(start <= first < stop for start, stop in places.get("ranges", ())):
            return name
        if any(how.startswith(f"table {table:04X}[") for how, _, _ in ways for table in places.get("tables", ())):
            return name
    if not any(ran or ran is None for _, _, ran in ways):
        return "only from code not run"
    scenarios = set()
    for _, source, ran in ways:
        if ran:
            scenarios |= runs_by_address.get(source, set())
    if scenarios and all(name.startswith(TEST) for name in scenarios):
        return "test mode"
    if len(scenarios) == 1 and next(iter(scenarios)).startswith(STAGE):
        return "one stage's"
    if scenarios and scenarios == everyone:
        return "every scenario's"
    if any(how.startswith("table") or how == "address loaded" for how, _, ran in ways if ran or ran is None):
        return "entry not picked"
    return "branch not taken"


def main():
    import argparse
    parser = argparse.ArgumentParser()
    parser.add_argument("--scenarios", type=Path, default=RESULTS)
    parser.add_argument("--out", type=Path, default=OUT)
    args = parser.parse_args()
    results = args.scenarios
    out = args.out

    found = program()
    code = {address: (length, flow, target, text) for address, length, flow, target, text in found["instructions"]}
    names = found["names"]
    runs = load_runs(results)
    executed = set().union(*runs.values()) if runs else set()
    run = executed & code.keys()
    missing = executed - code.keys()
    runs_by_address = defaultdict(set)
    for scenario, addresses in runs.items():
        for address in addresses & code.keys():
            runs_by_address[address].add(scenario)

    tables = defaultdict(list)
    for table, index, entry in found["tables"]:
        tables[entry].append((table, index))
    # the instructions that load a code address as data (ld with 16-bit register pair and immediate): their operands,
    # not their targets (other immediates are numbers, even where one equals the address of an instruction)
    loads = defaultdict(list)
    for address, (length, flow, target, text) in code.items():
        match = LOADS.match(text)
        if match is None:
            continue
        value = int(match.group(2), 16)
        if value != target:     # (a code address or a table's)
            loads[value].append(address)

    predecessors = defaultdict(list)
    for address, (length, flow, target, _) in code.items():
        for following, how in successors(address, length, flow, target):
            predecessors[following].append((address, how))
    # the function an instruction is in: the last function start at or before it
    function_of = {}
    current = None
    functions = set(found["functions"])
    for address in sorted(code):
        if address in functions:
            current = address
        function_of[address] = current

    rows = []
    for stretch in stretches(code, run):
        ways = ways_in(stretch, predecessors, run, tables, loads)
        rows.append([group_of(stretch, ways, runs_by_address, set(runs)), stretch, ways, None])
    # a stretch whose ways in are all in code not run takes the group of the stretches that hold them (a handler of
    # a table whose dispatcher does not run either, a routine only code not run calls), up to one with a way in
    # from code that runs; those that never come to one are code nothing reaches
    holder = {address: index for index, (_, stretch, _, _) in enumerate(rows) for address in stretch}
    for row in rows:
        if row[0] != "only from code not run":
            continue
        seen, queue = set(), [row]
        while queue:
            current = queue.pop(0)
            for _, source, _ in current[2]:
                index = holder.get(source)
                if index is None or index in seen:
                    continue
                seen.add(index)
                if rows[index][0] != "only from code not run":
                    row[0] = rows[index][0]
                    row[3] = rows[index][3] if rows[index][3] is not None else rows[index][1][0]
                    queue = []
                    break
                queue.append(rows[index])
    for row in rows:
        if row[0] == "only from code not run":
            row[0] = "nothing reaches"
    counts = defaultdict(lambda: [0, 0])
    for group, stretch, _, _ in rows:
        counts[group][0] += 1
        counts[group][1] += len(stretch)

    lines = ["Code of the sound program the scenarios do not run",
             "=" * len("Code of the sound program the scenarios do not run"), "",
             f"scenarios: {len(runs)} ({', '.join(runs)})",
             f"instructions the static analysis finds: {len(code)}",
             f"  run by the scenarios: {len(run)} ({100 * len(run) / len(code):.1f}%)",
             f"  not run: {len(code) - len(run)}, in {len(rows)} stretches",
             f"executed addresses the analysis does not find: {len(missing)}"]
    entered = {function_of[address] for address in run}
    lines.append(f"functions: {len(functions)}, entered by a scenario: {len(entered & functions)}, "
                 f"not entered: {len(functions - entered)}")
    title = "Groups: instructions not run, stretches, reason"
    lines += ["", title, "-" * len(title)]
    for name, reason in [(name, reason) for name, reason, _ in GROUPS] + KINDS:
        instructions, number = counts[name][1], counts[name][0]
        lines.append(f"{instructions:6} {number:5}  {name:<24} {reason}")
    lines.append(f"{sum(count[1] for count in counts.values()):6} {len(rows):5}  total")

    order = [name for name, _, _ in GROUPS] + [name for name, _ in KINDS]
    for name in order:
        chosen = [row for row in rows if row[0] == name]
        if not chosen:
            continue
        title = f"{name}: stretches by address"
        lines += ["", title, "-" * len(title),
                  f"{'first':<7}{'last':<7}{'instr':>6}  {'in':<22} ways in (* ran)"]
        for _, stretch, ways, root in chosen:
            where = names.get(function_of[stretch[0]], "")
            shown = (f"by way of {root:04X}: " if root is not None else "") + " ".join(
                f"{how} {source:04X}{'*' if ran else ''}" for how, source, ran in ways[:4])
            lines.append(f"{stretch[0]:04X} {stretch[-1]:04X} {len(stretch):6}  {where:<22} {shown}"
                         + (" ..." if len(ways) > 4 else ""))
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(lines) + "\n", encoding="ascii")
    end = next(index for index, line in enumerate(lines) if line.endswith("total"))
    print("\n".join(lines[:end + 1]))
    print(f"\nSound code coverage: {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
