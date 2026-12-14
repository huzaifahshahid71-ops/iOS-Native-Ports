"""
Name:        code_coverage.py
Description: the code of the 68000 program no scenario runs: the static analysis's instructions against what the
             reference executed in every scenario, in stretches by the way into each, each group with its reason
Version:     0.1.0
Created:     29-11-2026
Modified:    29-11-2026
Author:      Sebastian Toyos

Usage: python tools/code_coverage.py            (after python tools/check_scenarios.py --reference-only)
Writes build/listing/code_coverage.txt.

The instructions are the static analysis's (no traces; it takes minutes, so what this reads of it is kept in
build/cache/code_coverage_program.json and made again when the ROM set, symbols.txt or the analysis changes), the
executed addresses those of build/scenarios/NAME/executed.txt. The instructions no scenario runs are cut in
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
import hashlib
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402

ROOT = game_profile.ROOT
RESULTS = ROOT / "build" / "scenarios"
OUT = ROOT / "build" / "listing" / "code_coverage.txt"
CACHE = ROOT / "build" / "cache" / "code_coverage_program.json"
SOURCES = sorted((TOOLS / "core" / "m68000").glob("*.py")) + [
    TOOLS / "core" / "disassemble.py", TOOLS / "ssriders_rom.py", TOOLS / "game_profile.py", ROOT / "symbols.txt"]
CACHE_VERSION = 1

# the stretches known by what they are: (name, reason, {"ranges": [(first, stop)] their first instruction is in,
# "tables": [the tables of code addresses one of their ways in is an entry of]})
GROUPS = [
    ("stage 8's boss", "Sir Richard Rose's fight: the code of the object type -75 (0299C2, by the table of object "
                       "handlers at 014DD0) and of the objects it makes; the scenario takes him as fallen by pokes, "
                       "and his fall (029A6C sets 104308 and 104317) is the only one of the eight bosses' no stage runs",
     {"ranges": [(0x0299C2, 0x02AC28), (0x02AC4C, 0x02B17C)]}),
    ("objects never made", "kinds of object no scenario makes: the handlers of the tables of object handlers by the "
                           "byte at +20 (014DD0, 014F9C) never picked, and the code only they reach",
     {"tables": [0x014DD0, 0x014F9C]}),
    ("enemy states not reached", "states of the enemies (the tables of 38 or 39 by the byte at +2A: 01CB3C, 01E9FA, "
                                 "049136, 04AFC6, 04B8C8, and 0205E0 through 01CB14's dispatch) no scenario brings one "
                                 "to", {"tables": [0x01CB3C, 0x01E9FA, 0x049136, 0x04AFC6, 0x04B8C8, 0x0205E0]}),
    ("protection answers", "records of the 053990's answers (05A950, by what it gives at 1C0800) the scenarios never "
                           "get: 17 and 18", {"tables": [0x05A950]}),
    ("jobs never queued", "entries of the main loop's table of jobs (00158E, the queue at 104540) that no scenario "
                          "queues", {"tables": [0x00158E]}),
    ("bad board", "the boot's checks finding a bad RAM, ROM or chip, and their error pages; and the sprite chip "
                  "set for a flipped screen (001116, 0014F6: the EEPROM's cell 1E, at 10439E, which the scripts leave "
                  "off)", {"ranges": [(0x001000, 0x001E00)]}),
]

# the rest, by their ways in, in this order: the first that fits names the group
KINDS = [
    ("nothing reaches", "no way in from the code that runs: no instruction goes to it, no table holds it, nothing "
                        "loads its address, or only code that is itself never reached (symbols.txt's unreached_ and "
                        "unused_ code among it)"),
    ("test mode", "the test mode's: what the scripts' moves through its pages do not press or choose"),
    ("one stage's", "of code only one stage's scenario runs: its enemies, objects and events, what they do when "
                    "the players are elsewhere or do otherwise than the script"),
    ("every scenario's", "of code all the scenarios run (the boot, the frame's interrupt, the main loop): ways a "
                         "board in order never goes"),
    ("entry not picked", "an entry of a table of handlers whose code runs, never picked: a state, a kind of object "
                         "or a command the scenarios do not come to"),
    ("branch not taken", "a branch or a call of code that runs, the way no scenario goes"),
]
TEST = "test_"
STAGE = "stage"
LOADS = re.compile(r"(lea|pea)\s|move\.l\s+#")


def analyse(image):
    """What this reads of the static analysis: every instruction (address, length, flow, target, text), the
    functions, the names, the entries of the tables of code addresses"""
    from m68000 import analysis as m68k
    from m68000 import disassembler as dis
    found = m68k.Analysis(image, m68k.load_symbols(ROOT / "symbols.txt"))
    found.run()
    instructions = []
    for address in sorted(found.instructions):
        instruction = dis.decode(found.mem, address)
        instructions.append([address, instruction.length, instruction.flow, instruction.target, instruction.text])
    names = {}
    for address in found.instructions:
        symbol = found.symbols.get(address)
        if symbol is not None and symbol.kind in ("func", "code"):
            names[address] = symbol.name
        elif address in found.functions:
            names[address] = f"func_{address:06X}"
    tables = []
    for table, entries in sorted(found.code_tables.items()):
        tables += [[table, index, entry] for index, entry in enumerate(entries)]
    for (table, _), entries in sorted(found.field_tables.items()):
        tables += [[table, index, entry] for index, entry in enumerate(entries)]
    for table, entries in sorted(found.table_tables.items()):
        tables += [[table, index, entry] for index, entry in enumerate(entries)]
    return {"instructions": instructions, "functions": sorted(found.functions),
            "names": sorted(names.items()), "tables": tables}


def program():
    """analyse()'s, from the cache when it is the same program and sources"""
    image = game_profile.rom.build_program(game_profile.rom.load_set(ROOT / "rom"))
    digest = hashlib.sha1(bytes(image) + bytes([CACHE_VERSION]))
    for source in SOURCES:
        digest.update(source.read_bytes())
    key = digest.hexdigest()
    found = None
    if CACHE.exists():
        try:
            found = json.loads(CACHE.read_text(encoding="ascii"))
        except (OSError, ValueError):
            found = None
    if found is None or found.get("key") != key:
        print("analysing the program: a few minutes; kept in", CACHE)
        found = analyse(image)
        found["key"] = key
        CACHE.parent.mkdir(parents=True, exist_ok=True)
        CACHE.write_text(json.dumps(found), encoding="ascii")
    found["names"] = dict(found["names"])
    return found


def load_runs():
    """{scenario: the addresses its reference run executed}"""
    runs = {}
    for folder in sorted(path for path in RESULTS.iterdir() if (path / "executed.txt").is_file()):
        runs[folder.name] = {int(line, 16) for line in (folder / "executed.txt").read_text(encoding="ascii").splitlines()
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
            # a table runs where the instruction that loads its address runs (its dispatcher's lea); one loaded
            # from a base elsewhere (indexed below it, or a table of tables) is not known: None
            loaders = loads.get(table, [])
            ran = any(loader in run for loader in loaders) if loaders else None
            source = next((loader for loader in loaders if loader in run), loaders[0] if loaders else table)
            found.append((f"table {table:06X}[{index}]", source, ran))
        for loader in loads.get(address, ()):
            if loader not in inside:
                found.append(("address loaded", loader, loader in run))
    return found


def group_of(stretch, ways, runs_by_address, everyone):
    """The group's name: nothing reaches, else GROUPS (by the first instruction or a table it is an entry of), else
    KINDS by the ways in"""
    if not ways:
        return "nothing reaches"
    first = stretch[0]
    for name, _, places in GROUPS:
        if any(start <= first < stop for start, stop in places.get("ranges", ())):
            return name
        if any(how.startswith(f"table {table:06X}[") for how, _, _ in ways for table in places.get("tables", ())):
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
    found = program()
    code = {address: (length, flow, target, text) for address, length, flow, target, text in found["instructions"]}
    names = found["names"]
    runs = load_runs()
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
    # the instructions that load a code address as data (lea, pea, move.l #): their operands, not their targets
    # (other immediates are numbers, even where one equals the address of an instruction)
    loads = defaultdict(list)
    for address, (length, flow, target, text) in code.items():
        if not LOADS.match(text):
            continue
        for value in re.findall(r"\$([0-9a-f]+)", text):
            value = int(value, 16)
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

    lines = ["Code the scenarios do not run", "=============================", "",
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
            shown = (f"by way of {root:06X}: " if root is not None else "") + " ".join(
                f"{how} {source:06X}{'*' if ran else ''}" for how, source, ran in ways[:4])
            lines.append(f"{stretch[0]:06X} {stretch[-1]:06X} {len(stretch):6}  {where:<22} {shown}"
                         + (" ..." if len(ways) > 4 else ""))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text("\n".join(lines) + "\n", encoding="ascii")
    end = next(index for index, line in enumerate(lines) if line.endswith("total"))
    print("\n".join(lines[:end + 1]))
    print(f"\nCode coverage: {OUT}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
