#!/usr/bin/env python3
"""Berserk: Millennium Falcon Hen Seima Senki no Shou (PS2) as a native iPhone and iPad app.

Native: the game's main processor code (EE), its IOP driver modules and its vector unit programs are all translated ahead of
time and compiled for ARM64. The app has no interpreter and no JIT; graphics, sound and the movie decoder are the engine's C++
and Metal implementations of the PS2 hardware.

One app plays both NTSC releases: the Japanese SLPM-65688 and the Korean SLKA-25213. Each ISO given to the build is
translated into its own namespace and the app picks the translation that matches the boot executable of the ISO the player
selects. Optional extras (widescreen, translations, HD textures) are switched in the launcher.

usage:
  port.py build --iso <NTSC-J iso> [--iso <NTSC-K iso>] --out <dir> [--workspace <dir>] [--mods <dir>] [--build <n>]
                [--probe-frames <n>] [--skip-native-check]
"""
from __future__ import annotations

import argparse
import hashlib
import importlib.util
import json
import os
import plistlib
import re
import shutil
import struct
import subprocess
import sys
import time
from dataclasses import replace
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BACKEND = ROOT.parent.parent
ENGINE = BACKEND / "engine"
sys.path.insert(0, str(BACKEND))

from builder import BuildError, MIN_IOS, TOOLS, output, run  # noqa: E402
from disc import ISOImage  # noqa: E402
from engine_source import ENGINE_REVISION, ENGINE_UPSTREAM, ENGINE_VERSION  # noqa: E402
from ios_deps import IOS_GAMEPAD_INFO, sdl_link_flags, xcode_cmake  # noqa: E402
from ipa import check_macho, export_ipa  # noqa: E402

sys.path.insert(0, str(ROOT))
import microcode  # noqa: E402

_spec = importlib.util.spec_from_file_location("ps2apple_generic_build", BACKEND / "ports/generic/build.py")
gb = importlib.util.module_from_spec(_spec)
sys.modules["ps2apple_generic_build"] = gb
_spec.loader.exec_module(gb)

APP_NAME = "Berserk"
BUNDLE_ID = "com.devz.berserk"
VERSION = "1.0.0"

# The NTSC releases the app plays. "elf" is the SHA-256 of the boot executable when it is known; a release with None is accepted by
# its serial (the Korean disc is not in the public databases).
VARIANTS = {
    "SLPM-65688": {"ns": "j", "region": "NTSC-J", "title": "Berserk Millennium Falcon Hen Seima Senki no Shou",
                   "elf": "411b14985eaeb4388c80012ce2567577d09a05a245a463d5f327661658eac8f5"},
    "SLKA-25213": {"ns": "k", "region": "NTSC-K", "title": "Berserk Cheonnyeonjeguk-ui Mae Pyeon Seongmajeongi-ui Jang",
                   "elf": None},
}

# Widescreen 16:9 (PCSX2 community patch by Arapapa, SLPM-65688 CRC 9685E636): the camera's horizontal field of view, 0.8 -> 0.6.
# The four instructions load f12 = 0.8 and f13 = 0.9375 before the projection set-up call; only the 0.8 changes. The same words are
# looked for in another revision of the executable.
WS_PATTERN = (0x3C033F4C, 0x3C023F70, 0x3463CCCD, 0x3442A3D7)
WS_WORDS = {0: 0x3C033F19, 2: 0x3463999A}
WS_ADDRESS = {"411b14985eaeb4388c80012ce2567577d09a05a245a463d5f327661658eac8f5": 0x00239AAC}
MOD_WIDESCREEN = 0  # bit of ps2::g_mod_flags

# Desktop probe. A Japanese release: circle confirms, cross cancels. The memory card prompts come first ("create game data?" with
# NO selected: circle; then "start the game anyway?", also with NO selected: left, circle). Logos and films are skipped with Start up
# to the title (about frame 3600). Title: Start; main menu (New Game, Continue (selected), Prize Box, Option): up, circle; difficulty
# (EASY selected): circle, circle. Then the opening is skipped with Start and dialogs confirmed with circle, and in the first stage the
# stick and the attack buttons are used, so that the code and VU programs of play are reached and compiled.
PROBE_END = 20000
PROBE_PRESSES = (
    "240:circle:10", "400:left:8", "460:circle:10", "700:start:10", "900:circle:10", "1100:start:10", "1300:circle:10", "1500:circle:10", "1700:start:10", "1900:circle:10", "2100:circle:10", "2300:start:10", "2500:circle:10", "2800:circle:10", "3100:start:10", "3400:circle:10", "3700:circle:10", "4000:start:10", "4150:up:8", "4250:circle:10", "4600:circle:10", "4800:circle:10", "5200:start:10", "5500:circle:10", "5800:start:10", "6100:circle:10", "6400:start:10", "6700:circle:10", "7000:start:10",
    # In the first stage: Puck's tutorial talk is advanced with circle. His "do you want to hear it?" prompt defaults to No, which he
    # answers by asking again, so left comes before every circle (Yes); outside a prompt it is a short step. Between the lines Guts
    # attacks (square, triangle) and walks, so that fighting runs.
    *(f"{f}:left:6" for f in range(7270, PROBE_END, 150)),
    *(f"{f}:circle:8" for f in range(7300, PROBE_END, 150)),
    *(f"{f}:{b}:20" for k, f in enumerate(range(7375, PROBE_END, 300)) for b in (("square", "triangle", "square", "triangle")[k % 4],)),
)
PROBE_AXES = tuple(f"{f}:{a}:{v}:120" for k, f in enumerate(range(7500, PROBE_END, 700)) for a, v in ((("lx", 0), ("ly", 0), ("lx", 255), ("ly", 255))[k % 4],))


def berserk_probe(frames: int) -> "gb.GameplayProbe":
    checkpoints = tuple(sorted({180, 600, 1200, 1800, 2600, 3600, 4800, 6200, 7200, *range(8400, frames, 1200), frames}))
    presses = tuple(p for p in PROBE_PRESSES if int(p.split(":")[0]) < frames)
    axes = tuple(a for a in PROBE_AXES if int(a.split(":")[0]) < frames)
    return gb.GameplayProbe((checkpoints,), presses, axes)


def log(text: str):
    print(text, flush=True)


def sha256(path: Path) -> str:
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


# ---------------------------------------------------------------------------------------------------------------- disc and patches


def identify(iso: Path, stage: Path) -> tuple[str, Path, str]:
    with ISOImage(iso) as image:
        serial, entry = image.boot()
        if serial not in VARIANTS:
            raise BuildError(f"{iso.name} is {serial}. This port plays {', '.join(VARIANTS)}.")
        elf = stage / "boot.elf"
        image.extract_boot(entry, elf)
    digest = sha256(elf)
    known = VARIANTS[serial]["elf"]
    if known and digest != known:
        raise BuildError(f"{serial} boot executable SHA-256 is {digest}; this port was made for {known}.")
    return serial, elf, digest


def widescreen_toggles(elf: Path, target: Path, digest: str) -> int | None:
    data = elf.read_bytes()
    phoff, = struct.unpack_from("<I", data, 28)
    phentsize, phnum = struct.unpack_from("<HH", data, 42)
    words_at = []
    for i in range(phnum):
        kind, offset, vaddr, _, filesz, _ = struct.unpack_from("<6I", data, phoff + i * phentsize)
        if kind != 1:
            continue
        for at in range(offset, offset + filesz - 16, 4):
            if struct.unpack_from("<4I", data, at) == WS_PATTERN:
                words_at.append(vaddr + at - offset)
    # The pattern is in three camera set-ups; the patch changes the third (its comment says so), the one gameplay uses.
    known = WS_ADDRESS.get(digest)
    if known is not None and known in words_at:
        address = known
    elif len(words_at) == 3:
        address = words_at[2]
    else:
        target.write_text("", encoding="ascii")
        return None
    lines = [f"{address + 4 * k:08X} {word:08X} FFFF{MOD_WIDESCREEN:04X} 1  # widescreen 16:9\n" for k, word in WS_WORDS.items()]
    target.write_text("".join(lines), encoding="ascii")
    return address


# Cheats (the Mods tab), of two kinds:
# - "patch": changes to game code, compiled in as host switches like the widescreen patch (codegen toggle, condition FFFF00nn = bit nn
#   of ps2::g_mod_flags, set by ios/main.mm from the tab's "flag"). Compiled only into a release whose executable holds the original
#   instructions at its addresses and around them ("context").
# - "poke": (pointer, offset, value): every frame the host writes value to the word at offset from the address stored at pointer,
#   as a CodeBreaker pointer code does. ios/main.mm writes it only while the game's code holds the "verify" words, which pin down
#   that layout (the release where they differ is never touched).
CHEATS = (
    # gamehacking.org, SLPM_656.88 "infinite health" 201FACE8 00000000: the gauge subtract (0x1FACE0: lw v1,0(a0); subu v1,v1,a1;
    # sw v1,0(a0); then the clamp at 0) keeps the value. Its callers (0x1AB0E0, 0x1AFB24) take damage off the health gauge at +920.
    {"key": "cheat_infinite_health", "title": "Cheat · Infinite health", "flag": 4,
     "note": "Damage no longer lowers Guts' health (code 201FACE8 00000000 from gamehacking.org).",
     "context": ((0x001FACE0, 0x8C830000), (0x001FACE4, 0x00651823), (0x001FACEC, 0x8C830000)),
     "patch": ((0x001FACE8, 0xAC830000, 0x00000000),)},
    # EXP: the HUD prints "%dEXP" (0x1F9998) from 0x2FBA50, which copies the 44-byte record at +8416 of the progress block whose
    # address is at 0x35CD10 and returns its word at +24, so EXP = *(*0x35CD10 + 0x20F8). Found on the Mac (record set at a new
    # game; EXP rises with kills). Held at 999999: whatever the level-up menu spends comes back on the next frame.
    {"key": "cheat_infinite_exp", "title": "Cheat · Infinite EXP",
     "note": "EXP stays at 999,999, so every level-up can be bought. Turn it off to go back to earning EXP.",
     "verify": ((0x002FBA50, 0x3C010036), (0x002FBA58, 0x8C23CD10), (0x002FBA88, 0xC46120F8), (0x002FBAB8, 0x8FA20018)),
     "poke": (0x0035CD10, 0x20F8, 999999)},
)


def elf_word(data: bytes, address: int) -> int | None:
    phoff, = struct.unpack_from("<I", data, 28)
    phentsize, phnum = struct.unpack_from("<HH", data, 42)
    for i in range(phnum):
        kind, offset, vaddr, _, filesz, _ = struct.unpack_from("<6I", data, phoff + i * phentsize)
        if kind == 1 and vaddr <= address < vaddr + filesz - 3:
            return struct.unpack_from("<I", data, offset + address - vaddr)[0]
    return None


def cheat_toggles(elf: Path, target: Path) -> list[str]:
    """Adds the cheats whose instructions this executable has to its toggles file; returns their keys."""
    data = elf.read_bytes()
    lines, keys = [], []
    for cheat in CHEATS:
        if "poke" in cheat:
            if all(elf_word(data, a) == w for a, w in cheat["verify"]):
                keys.append(cheat["key"])
            else:
                log(f"{cheat['key']}: this executable's code differs at its addresses: not offered")
            continue
        checks = list(cheat["context"]) + [(a, old) for a, old, _ in cheat["patch"]]
        if all(elf_word(data, a) == w for a, w in checks):
            lines += [f"{a:08X} {new:08X} FFFF{cheat['flag']:04X} 1  # {cheat['key']}\n" for a, _, new in cheat["patch"]]
            keys.append(cheat["key"])
        else:
            log(f"{cheat['key']}: this executable's code differs at its addresses: not compiled in")
    with target.open("a", encoding="ascii") as stream:
        stream.write("".join(lines))
    return keys


# ----------------------------------------------------------------------------------------------------- releases without their disc


def signature_words(words: list[int]) -> list[int]:
    """Instructions with their address-dependent fields cleared: jump targets and 16-bit immediates (lui/addiu/ori/loads/stores)."""
    out = []
    for w in words:
        op = w >> 26
        if op in (2, 3):
            out.append(w & 0xFC000000)
        elif op != 0 and op not in (0x10, 0x11, 0x12, 0x1C):
            out.append(w & 0xFFFF0000)
        else:
            out.append(w)
    return out


def code_words(elf: bytes) -> tuple[int, list[int]]:
    phoff, = struct.unpack_from("<I", elf, 28)
    phentsize, phnum = struct.unpack_from("<HH", elf, 42)
    for i in range(phnum):
        kind, offset, vaddr, _, filesz, _ = struct.unpack_from("<6I", elf, phoff + i * phentsize)
        if kind == 1 and filesz:
            return vaddr, list(struct.unpack_from(f"<{filesz // 4}I", elf, offset))
    raise BuildError("the executable has no loadable segment")


def map_entries(reference_elf: Path, reference_entries: Path, target_elf: Path) -> list[str]:
    """The entry points the reference release's desktop probe found (code reached only through pointers), looked for in another
    release's executable by a 16-instruction signature that ignores addresses. Each one found once becomes an entry of that release."""
    rbase, rwords = code_words(reference_elf.read_bytes())
    tbase, twords = code_words(target_elf.read_bytes())
    tsig = signature_words(twords)
    index: dict[tuple, list[int]] = {}
    span = 16
    for k in range(len(tsig) - span):
        index.setdefault(tuple(tsig[k:k + span]), []).append(k)
    found = []
    for line in reference_entries.read_text().split():
        token = line.split(":")
        try:
            address = int(token[0], 16) if len(token) == 1 else int(token[0].split("_")[0], 16) + int(token[1], 16)
        except ValueError:
            continue
        k = (address - rbase) // 4
        if not 0 <= k < len(rwords) - span:
            continue
        hits = index.get(tuple(signature_words(rwords[k:k + span])), [])
        # Ambiguous: compare longer stretches (up to 256 instructions) among the candidates, and also the instructions before the entry.
        for longer in (32, 64, 128, 256):
            if len(hits) <= 1:
                break
            back = min(longer // 2, k)
            want = signature_words(rwords[k - back:k + longer])
            hits = [h for h in hits if h >= back and signature_words(twords[h - back:h + longer]) == want]
        if len(hits) == 1:
            found.append(f"{tbase + 4 * hits[0]:x}")
    return found


def build_from_elf(deps, elf_path: Path, work: Path, reference: dict | None) -> dict:
    """A release given only as its boot executable (no disc to run): translated statically, with the reference release's probe
    entries mapped onto it. Its VU programs and IOP modules are matched by content at run time, so the reference release's compiled ones
    serve it when they are the same; anything that is not compiled stops the game with its address."""
    elf_bytes = elf_path.read_bytes()
    digest = hashlib.sha256(elf_bytes).hexdigest()
    m = re.search(r"([A-Z]{4})_(\d{3})\.(\d{2})", elf_path.name.upper())
    serial = f"{m[1]}-{m[2]}{m[3]}" if m else None
    if serial not in VARIANTS:
        raise BuildError(f"{elf_path.name}: name it as on the disc (e.g. SLKA_252.13); this port plays {', '.join(VARIANTS)}")
    stage = work / f"{serial}-{digest[:12]}"
    if stage.exists():
        shutil.rmtree(stage)
    code = stage / "code"
    for d in (code / "Generated", code / "Modules", code / "Overlays"):
        d.mkdir(parents=True)
    elf = stage / "boot.elf"
    shutil.copyfile(elf_path, elf)
    toggles = stage / "toggles.txt"
    ws = widescreen_toggles(elf, toggles, digest)
    cheats = cheat_toggles(elf, toggles)
    entries = map_entries(reference["elf_path"], reference["entries"], elf) if reference else []
    (code / "entries.txt").write_text("".join(f"{e}\n" for e in entries), encoding="ascii")
    log(f"{serial} (boot executable only): {len(entries)} probe entries mapped from {reference['serial'] if reference else 'none'}; "
        f"widescreen {'at 0x%08X' % ws if ws is not None else 'not found'}")
    gb.translate(deps, elf, code / "Generated", code / "entries.txt", code / "Modules", code / "Overlays", toggles=toggles)
    signature = code_signature(deps, elf, code, toggles)
    vu_dir = stage / "vu-snapshots"
    pieces, images = microcode.write_snapshots(elf, vu_dir)
    log(f"{serial}: {pieces} pieces of VU microcode in the executable, {images} memory images to compile")
    return {"serial": serial, "ns": VARIANTS[serial]["ns"], "elf": digest, "ws": ws, "signature": signature,
            "generated": code / "Generated", "verified": False, "vu": vu_dir, "cheats": cheats}


# ----------------------------------------------------------------------------------------------------------------- code generation


def rename_ee(generated: Path, ns: str, target: Path) -> int:
    """Copies the EE translation of one release into `target` under namespace gen_<ns>, so two releases link into one app."""
    count = 0
    for path in sorted(generated.iterdir()):
        if path.name.startswith("vu1_") or path.suffix not in (".cpp", ".hpp"):
            continue
        text = path.read_text(encoding="utf-8")
        text = text.replace('#include "units.hpp"', f'#include "units_{ns}.hpp"')
        text = re.sub(r"\bnamespace gen \{", f"namespace gen_{ns} {{", text)
        text = re.sub(r"\bgen::", f"gen_{ns}::", text)
        text = text.replace("void register_generated_code()", f"void register_generated_code_{ns}()")
        name = f"units_{ns}.hpp" if path.name == "units.hpp" else f"{ns}_{path.name}"
        (target / name).write_text(text, encoding="utf-8")
        count += 1
    return count


def fnv64(data: bytes) -> int:
    h = 0xCBF29CE484222325
    for b in data:
        h = ((h ^ b) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h


def elf_image(elf: bytes, base: int, end: int) -> bytes:
    """The bytes the loader puts at [base, end): every loadable segment's file contents, zeros elsewhere."""
    image = bytearray(end - base)
    phoff, = struct.unpack_from("<I", elf, 28)
    phentsize, phnum = struct.unpack_from("<HH", elf, 42)
    for i in range(phnum):
        kind, offset, vaddr, _, filesz, _ = struct.unpack_from("<6I", elf, phoff + i * phentsize)
        if kind != 1 or not filesz:
            continue
        lo, hi = max(base, vaddr), min(end, vaddr + filesz)
        if lo < hi:
            image[lo - base:hi - base] = elf[offset + lo - vaddr:offset + hi - vaddr]
    return bytes(image)


def code_signature(deps, elf: Path, code: Path, toggles: Path) -> dict:
    """Where the translated code lies in the executable, as runs of 64-byte blocks with their hash: another revision of the executable
    whose runs are all the same runs on this translation (ios/main.mm, compatible_variant)."""
    cmap = code / "code-map.bin"
    run([deps.host_tool("eerecomp"), elf, "--entries", code / "entries.txt", "--modules", code / "Modules",
         "--overlays", code / "Overlays", "--toggles", toggles, "--code-map", cmap])
    data = cmap.read_bytes()
    magic, base, end, block = struct.unpack_from("<4I", data, 0)
    bits = data[16:]
    if magic != 0x50414D43:
        raise BuildError("eerecomp wrote no code map")
    blocks = (end - base + block - 1) // block
    runs, k = [], 0
    while k < blocks:
        if not bits[k // 8] >> (k % 8) & 1:
            k += 1
            continue
        start = k
        while k < blocks and bits[k // 8] >> (k % 8) & 1 and k - start < 1024:
            k += 1
        runs.append((base + start * block, (k - start) * block))
    raw = elf.read_bytes()
    image = elf_image(raw, base, end + block)
    entry, = struct.unpack_from("<I", raw, 24)
    return {"entry": entry, "runs": [(a, n, fnv64(image[a - base:a - base + n])) for a, n in runs]}


def variants_source(built: list[dict]) -> str:
    decls = "".join(f"void register_generated_code_{v['ns']}();\n" for v in built)
    tables = ""
    for v in built:
        sig = v["signature"]
        cells = ",\n".join(f"    {{0x{a:08X}u, {n}u, 0x{h:016X}ull}}" for a, n, h in sig["runs"])
        tables += f"static const BerserkCodeRun kRuns_{v['ns']}[] = {{\n{cells}\n}};\n"
    rows = ",\n".join(f'    {{"{v["serial"]}", "{v["elf"]}", &register_generated_code_{v["ns"]}, {v["ws"] if v["ws"] is not None else 0}u, '
                      f'0x{v["signature"]["entry"]:08X}u, kRuns_{v["ns"]}, {len(v["signature"]["runs"])}u}}'
                      for v in built)
    return f"""// Generated by ports/berserk/port.py: the releases this app was built with.
#include <cstdint>
{decls}
struct BerserkCodeRun {{
    std::uint32_t address, size;
    std::uint64_t fnv64;  // of the executable's bytes there, as loaded
}};

struct BerserkVariant {{
    const char *serial;
    const char *elf_sha256;
    void (*register_code)();
    std::uint32_t widescreen_at;  // 0: this release has no widescreen switch
    std::uint32_t entry;
    const BerserkCodeRun *code;   // where the translated code lies: another executable with the same code here runs on it
    std::uint32_t code_runs;
}};

{tables}
extern const BerserkVariant kBerserkVariants[] = {{
{rows}
}};
extern const unsigned kBerserkVariantCount = {len(built)}u;
"""


def compile_vu(deps, recordings: list[Path], snapshots: list[Path], out: Path):
    merged = out.parent / (out.name + "-vu-merged")
    if merged.exists():
        shutil.rmtree(merged)
    vu1, vu0, snap = merged / "vu1", merged / "vu0", merged / "snapshots"
    for d in (vu1, vu0, snap):
        d.mkdir(parents=True)
    for stage in recordings:
        for unit, target in (("vu1", vu1), ("vu0", vu0)):
            for f in (stage / unit).glob("*.bin"):
                shutil.copyfile(f, target / f.name)
    entries = []
    for s in snapshots:
        for f in s.glob("vu*_*.bin"):
            shutil.copyfile(f, snap / f.name)
        uploads = s / "uploads.txt"
        if uploads.is_file():
            for line in uploads.read_text().splitlines():
                parts = line.split()
                if len(parts) >= 2:
                    entries.append(f"{parts[0]} {parts[1]}")
        listed = s / "entries.txt"  # microcode.py: the starts of every piece and routine in the executable's microcode
        if listed.is_file():
            entries += [line.strip() for line in listed.read_text().splitlines() if line.strip()]
    (snap / "entries.txt").write_text("\n".join(sorted(set(entries))) + "\n", encoding="ascii")
    out.mkdir(parents=True, exist_ok=True)
    run([deps.host_tool("vurecomp"), vu1, out, "--vu0-dir", vu0, "--snapshots", snap])


def compile_iop(captures: list[Path], out: Path) -> int:
    merged = out.parent / (out.name + "-merged")
    if merged.exists():
        shutil.rmtree(merged)
    merged.mkdir(parents=True)
    seen = {}
    for c in captures:
        for f in c.glob("*@*.bin"):
            digest = hashlib.sha256(f.read_bytes()).hexdigest()
            if digest in seen.values():
                continue
            name = f.name if f.name not in seen else f.stem.replace("@", f"_{digest[:6]}@") + ".bin"
            seen[name] = digest
            shutil.copyfile(f, merged / name)
    run([TOOLS["python@3.12"], "-I", ENGINE / "recomp/iop_recomp.py", merged, out])
    return len(seen)


def native_check(deps, iso: Path, stage: Path, generated: Path, iop: Path, gameplay) -> list[str]:
    """Runs the desktop probe built like the device: IOP and VU only as compiled code. Returns the problems it reported."""
    saved = list(gb.EXTRA_PROBE_FLAGS), dict(gb.EXTRA_PROBE_ENV)
    gb.EXTRA_PROBE_FLAGS[:] = ["-DPS2_IOP_NATIVE=ON", f"-DPS2_IOP_GENERATED={iop}", "-DPS2_VU_NATIVE=ON"]
    gb.EXTRA_PROBE_ENV.clear()
    try:
        executable = deps.make_probe(stage / "Native Check", generated, gameplay)
        result = gb.probe(executable, iso, stage, gameplay.phases[-1], check_windows=True, gameplay=gameplay)
    finally:
        gb.EXTRA_PROBE_FLAGS[:] = saved[0]
        gb.EXTRA_PROBE_ENV.clear()
        gb.EXTRA_PROBE_ENV.update(saved[1])
    problems = []
    for line in (stage / "probe.log").read_text(errors="replace").splitlines():
        if line.startswith(("[iop-native] no compiled", "[vu-native]", "[iop] fault", "[ee] no translated code")):
            problems.append(line)
    if not result.complete:
        problems.append(result.detail)
    return problems


def compile_ios(deps, generated: Path, iop: Path, build: Path) -> Path:
    flags = sdl_link_flags(deps.sdl / "lib/pkgconfig/sdl3.pc")
    config = {"IOS_HOST": ROOT / "ios", "SHARED_IOS": BACKEND / "ios", "SDL": deps.sdl / "lib/libSDL3.a",
              "SDL_INCLUDE": deps.sdl / "include", "SDL_FLAGS": ";".join(flags)}
    run([TOOLS["cmake"], "-S", ENGINE, "-B", build, *xcode_cmake(deps.sdk),
         "-DPS2_AOT_ONLY=ON", "-DPS2_IOP_NATIVE=ON", f"-DPS2_IOP_GENERATED={iop}", "-DPS2_VU_NATIVE=ON",
         "-DCMAKE_DISABLE_FIND_PACKAGE_SDL2=ON", "-DPS2APPLE_WINDOWS_KIT=OFF",
         f"-DPS2_GENERATED={generated}", f"-DPS2_WGPU_DIR={deps.wgpu}",
         *[f"-DPS2APPLE_{key}={value}" for key, value in config.items()]])
    run([TOOLS["cmake"], "--build", build, "--target", "PS2Game", "--parallel", str(gb.JOBS)])
    executable = build / "PS2Game.app" / "PS2Game"
    with executable.open("rb") as stream:
        check_macho(stream)
    return executable


# ---------------------------------------------------------------------------------------------------------------------- app bundle


def mods_manifest(mods: Path | None, has_ws: bool, cheats: set[str] = frozenset()) -> tuple[list[dict], list[tuple[Path, str]]]:
    """The launcher's Mods tab (Info.plist PS2AppleMods) and the files the bundle carries for them."""
    items, files = [], []
    if has_ws:
        items.append({"key": "mod_widescreen", "type": "toggle", "title": "Widescreen 16:9", "default": "1",
                      "note": "Wider field of view, shown at 16:9 without stretching the 3D view. Films stay 4:3."})
        items.append({"key": "mod_widescreen_2d", "type": "toggle", "title": "Keep menus and HUD at 4:3", "default": "1",
                      "note": "With widescreen on, text, menus and the HUD keep their shape instead of being stretched to 16:9."})
    languages = [("jp", "As on your disc")]
    if mods:
        for code, label, name in (("en", "English · Wesker90 v1.1", "eng.bkov"), ("it", "Italiano · Wesker90 v1.1", "ita.bkov")):
            overlay = mods / name
            if overlay.is_file():
                languages.append((code, label))
                files.append((overlay, f"Mods/{name}"))
    if len(languages) > 1:
        items.append({"key": "mod_language", "type": "choice", "title": "Translation", "default": "jp",
                      "values": [c for c, _ in languages], "labels": [l for _, l in languages],
                      "note": "Fan translations by Wesker90 (berserkdarkness.altervista.org). Japanese disc only."})
    textures = mods / "Textures" if mods else None
    items.append({"key": "mod_resolution", "type": "choice", "title": "Internal resolution", "default": "1",
                  "values": ["1", "2", "3"], "labels": ["1× · coolest", "2× · recommended", "3× · runs hot"],
                  "note": "The PS2 picture is drawn at this multiple of 640x448, all on the GPU: 2× is about 3.5× the work of 1×, and 3× "
                          "about 8× (measured in the first stage). 2× holds 30 FPS on recent iPhones; 3× drops below 30 FPS in combat and "
                          "heats the phone. HD textures cost almost nothing extra at any setting."})
    if textures and (textures / "index.json").is_file():
        items.append({"key": "mod_hd_textures", "type": "toggle", "title": "HD texture pack", "default": "0",
                      "note": "Community HD textures (PCSX2 format). Uses more memory, but not more GPU time."})
        for f in sorted(textures.iterdir()):
            if f.is_file():
                files.append((f, f"Mods/Textures/{f.name}"))
    for cheat in CHEATS:
        if cheat["key"] in cheats:
            item = {"key": cheat["key"], "type": "toggle", "title": cheat["title"], "default": "0", "note": cheat["note"]}
            if "poke" in cheat:
                item["poke"] = list(cheat["poke"])
                item["verify"] = [list(pair) for pair in cheat["verify"]]
            else:
                item["flag"] = cheat["flag"]
            items.append(item)
    return items, files


def bundle_info(built: list[dict], mods: list[dict], build_number: str) -> dict:
    landscape = ["UIInterfaceOrientationLandscapeLeft", "UIInterfaceOrientationLandscapeRight"]
    first = built[0]
    return {
        **IOS_GAMEPAD_INFO,
        "CFBundleExecutable": "PS2Game", "CFBundleIdentifier": BUNDLE_ID, "CFBundlePackageType": "APPL",
        "CFBundleName": APP_NAME, "CFBundleDisplayName": APP_NAME,
        "CFBundleShortVersionString": VERSION, "CFBundleVersion": build_number,
        "CFBundleSupportedPlatforms": ["iPhoneOS"], "MinimumOSVersion": MIN_IOS,
        "LSRequiresIPhoneOS": True, "UIDeviceFamily": [1, 2], "UIFileSharingEnabled": True,
        "LSSupportsOpeningDocumentsInPlace": True, "UILaunchScreen": {}, "UIRequiresFullScreen": True,
        "UISupportedInterfaceOrientations": landscape, "UISupportedInterfaceOrientations~ipad": landscape,
        "PS2DiscSerial": " / ".join(v["serial"] for v in built), "PS2BootSHA256": first["elf"],
        "PS2BootVariants": [{"serial": v["serial"], "sha256": v["elf"], "region": VARIANTS[v["serial"]]["region"]} for v in built],
        "PS2AcceptedSerials": list(VARIANTS),
        "PS2AppleEngineVersion": ENGINE_VERSION, "PS2AppleHalfRefresh": True, "PS2AppleFixedFPS": 30, "PS2AppleCheckEEWindows": True,
        "PS2AppleNativeOnly": True,
        "PS2AppleMods": mods,
        "UIApplicationSceneManifest": {
            "UIApplicationSupportsMultipleScenes": False,
            "UISceneConfigurations": {"UIWindowSceneSessionRoleApplication": [{
                "UISceneConfigurationName": "SDLSceneConfiguration", "UISceneDelegateClassName": "SDLUIKitSceneDelegate"
            }]},
        },
    }


def stage_icon(app: Path, icon: Path):
    import tempfile
    info_path = app / "Info.plist"
    with info_path.open("rb") as stream:
        info = plistlib.load(stream)
    name = "BerserkAppIcon"
    with tempfile.TemporaryDirectory(prefix="icon-", dir=app.parent) as temporary:
        stage = Path(temporary)
        icon_set = stage / "Brand.xcassets" / f"{name}.appiconset"
        icon_set.mkdir(parents=True)
        shutil.copyfile(icon, icon_set / "Icon.png")
        (icon_set / "Contents.json").write_text(json.dumps({
            "images": [{"filename": "Icon.png", "idiom": "universal", "platform": "ios", "size": "1024x1024"}],
            "info": {"author": "xcode", "version": 1}}), encoding="utf-8")
        compiled, partial = stage / "compiled", stage / "Icon.plist"
        compiled.mkdir()
        run(["/usr/bin/xcrun", "--sdk", "iphoneos", "actool", "--compile", compiled, "--platform", "iphoneos",
             "--minimum-deployment-target", MIN_IOS, "--target-device", "iphone", "--target-device", "ipad",
             "--app-icon", name, "--output-partial-info-plist", partial, stage / "Brand.xcassets"])
        for f in compiled.iterdir():
            shutil.copy2(f, app / f.name)
        with partial.open("rb") as stream:
            info.update(plistlib.load(stream))
    with info_path.open("wb") as stream:
        plistlib.dump(info, stream)


def make_app(deps, executable: Path, app: Path, built: list[dict], mods: Path | None, build_number: str, report: str):
    if app.exists():
        shutil.rmtree(app)
    app.mkdir(parents=True)
    shutil.copy2(executable, app / "PS2Game")
    # The debug map names the object files the linker read, with the build machine's paths: not needed on the device.
    run(["/usr/bin/xcrun", "strip", "-S", app / "PS2Game"])
    items, files = mods_manifest(mods, any(v["ws"] is not None for v in built), {k for v in built for k in v.get("cheats", [])})
    with (app / "Info.plist").open("wb") as stream:
        plistlib.dump(bundle_info(built, items, build_number), stream)
    shutil.copytree(ROOT / "ios" / "Licenses", app / "Licenses")
    shutil.copy2(ENGINE / "LICENSE", app / "Licenses" / "ps2-native-recomp.txt")
    shutil.copy2(ENGINE / "runtime/src/ipu/NOTICE", app / "Licenses" / "Play-MPEG.txt")
    for source, name in files:
        target = app / name
        target.parent.mkdir(parents=True, exist_ok=True)
        # An APFS clone: the pack is hundreds of MB and the copy would only be read once, into the IPA.
        if subprocess.run(["/bin/cp", "-c", str(source), str(target)], capture_output=True).returncode:
            shutil.copyfile(source, target)
    (app / "PortSource.txt").write_text(
        f"Berserk native iOS port, built with PS2Apple's engine {ENGINE_VERSION}\n"
        f"Upstream MIT source: https://github.com/{ENGINE_UPSTREAM}/tree/{ENGINE_REVISION}\n{report}\n", encoding="utf-8")
    icon = ROOT / "ios" / "AppIcon.png"
    stage_icon(app, icon if icon.is_file() else BACKEND / "ios/PS2AppleIcon.png")
    if icon.is_file():  # the launcher's cover (ios/main.mm, PS2ShowLauncher artwork)
        shutil.copyfile(icon, app / "BerserkCover.png")


# --------------------------------------------------------------------------------------------------------------------------- build


def build(args) -> int:
    workspace = args.workspace.resolve()
    cache = workspace / "Ports" / "generic" / ENGINE_REVISION
    work = workspace / "Berserk"
    work.mkdir(parents=True, exist_ok=True)
    log("Preparing the compilers, SDL3 and the Metal shader runtime")
    deps = gb.prepare(cache, desktop_metal=True)
    gameplay = berserk_probe(args.probe_frames)
    built = []
    reports = []
    generated = work / "Generated"
    if generated.exists():
        shutil.rmtree(generated)
    generated.mkdir()
    recordings, snapshots, captures = [], [], []
    for iso in args.iso:
        iso = iso.resolve()
        probe_stage = work / "disc-probe"
        if probe_stage.exists():
            shutil.rmtree(probe_stage)
        probe_stage.mkdir()
        serial, elf, digest = identify(iso, probe_stage)
        ns = VARIANTS[serial]["ns"]
        stage = work / f"{serial}-{digest[:12]}"
        if stage.exists():
            shutil.rmtree(stage)
        stage.mkdir()
        shutil.move(elf, stage / "boot.elf")
        elf = stage / "boot.elf"
        log(f"{serial} ({VARIANTS[serial]['region']}): boot executable {digest}")
        toggles = stage / "toggles.txt"
        ws = widescreen_toggles(elf, toggles, digest)
        log(f"Widescreen switch at 0x{ws:08X}" if ws is not None else "No widescreen pattern in this executable: no widescreen switch")
        cheats = cheat_toggles(elf, toggles)
        log(f"{serial}: cheats compiled in: {', '.join(cheats) or 'none'}")
        iop_dir, vu_dir = stage / "iop-captures", stage / "vu-snapshots"
        iop_dir.mkdir()
        vu_dir.mkdir()
        pieces, images = microcode.write_snapshots(elf, vu_dir)
        log(f"{serial}: {pieces} pieces of VU microcode in the executable, {images} memory images to compile")
        gb.EXTRA_PROBE_ENV.clear()
        gb.EXTRA_PROBE_ENV.update(PS2_IOP_CAPTURE=str(iop_dir), PS2_VU_SNAPSHOT=str(vu_dir))
        code = stage / "code"
        code.mkdir()
        gen, report = gb.prepare_game_code(deps, iso, elf, code, general_probe=True, disc_id=(serial, digest),
                                           toggles=toggles, gameplay_override=gameplay)
        gb.EXTRA_PROBE_ENV.clear()
        reports.append(f"{serial}:\n{report}")
        # Every VU program the probe called or uploaded, and every IOP module it linked, compiled for this release; then the same
        # probe again with no interpreter at all.
        compile_vu(deps, [code], [vu_dir], gen)
        iop_out = stage / "iop"
        modules = compile_iop([iop_dir], iop_out)
        log(f"{serial}: {modules} IOP modules compiled")
        if not args.skip_native_check:
            log(f"{serial}: checking the build with no IOP or VU interpreter on the desktop")
            problems = native_check(deps, iso, code, gen, iop_out, replace(gameplay, metal=deps.desktop_wgpu is not None))
            if problems:
                raise BuildError(f"{serial}: the native-only desktop check found guest code without compiled code:\n" + "\n".join(problems[:20]))
            log(f"{serial}: native-only desktop check passed")
        signature = code_signature(deps, elf, code, toggles)
        log(f"{serial}: {len(signature['runs'])} runs of translated code recorded for revision matching")
        rename_ee(gen, ns, generated)
        recordings.append(code)
        snapshots.append(vu_dir)
        captures.append(iop_dir)
        built.append({"serial": serial, "ns": ns, "elf": digest, "ws": ws, "signature": signature, "verified": True,
                      "elf_path": elf, "entries": code / "entries.txt", "cheats": cheats})
    for elf_path in args.elf or []:
        reference = next((v for v in built if v["verified"]), None)
        extra = build_from_elf(deps, elf_path.resolve(), work, reference)
        if any(v["ns"] == extra["ns"] for v in built):
            raise BuildError(f"{extra['serial']} is given twice")
        rename_ee(extra["generated"], extra["ns"], generated)
        snapshots.append(extra["vu"])
        reports.append(f"{extra['serial']}: translated from its boot executable alone; not run on the desktop (no disc)")
        built.append(extra)
    if not built:
        raise BuildError("Give at least one --iso or --elf")
    log("Compiling the VU programs and IOP modules of every release")
    compile_vu(deps, recordings, snapshots, generated)
    iop = work / "iop"
    compile_iop(captures, iop)
    (generated / "variants.cpp").write_text(variants_source(built), encoding="utf-8")
    log("Linking the game for iPhoneOS ARM64")
    executable = compile_ios(deps, generated, iop, work / "iPhoneOS")
    app = work / f"{APP_NAME}.app"
    make_app(deps, executable, app, built, args.mods.resolve() if args.mods else None, str(args.build), "\n".join(reports))
    args.out.mkdir(parents=True, exist_ok=True)
    stamp = time.strftime("%Y%m%d-%H%M")
    target = args.out / f"Berserk-iOS-{VERSION}-{args.build}-{stamp}.ipa"
    export_ipa(app, target, BUNDLE_ID)
    log(f"IPA: {target}")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="action", required=True)
    b = sub.add_parser("build")
    b.add_argument("--iso", type=Path, action="append", default=[])
    b.add_argument("--elf", type=Path, action="append", default=[],
                   help="a release's boot executable (e.g. SLKA_252.13) when its disc is not available: compiled without a desktop run")
    b.add_argument("--out", type=Path, required=True)
    b.add_argument("--workspace", type=Path, default=Path.home() / "Library/Application Support/PS2 Native Easy Builder")
    b.add_argument("--mods", type=Path)
    b.add_argument("--build", type=int, default=1)
    b.add_argument("--probe-frames", type=int, default=PROBE_END)
    b.add_argument("--skip-native-check", action="store_true")
    args = parser.parse_args()
    try:
        return build(args)
    except (BuildError, OSError, ValueError) as error:
        print(f"ERROR: {error}", file=sys.stderr, flush=True)
        return 1


if __name__ == "__main__":
    sys.exit(main())
