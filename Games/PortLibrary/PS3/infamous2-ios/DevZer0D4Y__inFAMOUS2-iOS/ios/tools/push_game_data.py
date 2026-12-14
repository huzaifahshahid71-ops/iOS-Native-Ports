#!/usr/bin/env python3
"""push_game_data.py -- the game's files from a .7z dump straight into the iOS
app's Documents, with nothing large ever written on the Mac.

7-Zip extracts the chosen files in one pass to stdout (in the archive's own
order, so a solid archive is decompressed once); this cuts that stream by the
sizes the archive lists and writes each file through AFC (house_arrest
VendDocuments, which UIFileSharingEnabled allows) into
Documents/<dest>/<path inside the dump's top folder>.

    push_game_data.py --archive "Infamous 2 (...).7z" --bundle com.devz.infamous2 \
        --dest infamous2/vfs --eboot EBOOT.elf [--langs english,british] [--dry-run]

--langs keeps those <lang>.psarc / <lang>_text.psarc and skips the other
languages' (each ~400 MB). Files already on the device with the right size
are skipped (their bytes are still read from the stream and dropped), so an
interrupted push resumes. --eboot copies the decrypted EBOOT.elf to
<dest>/PS3_GAME/USRDIR/EBOOT.elf. Needs pymobiledevice3 and 7zz.
"""
import argparse
import asyncio
import os
import re
import subprocess
import sys
import time

LANG_ARCHIVE = re.compile(r"/cache/psarc/([a-z]+?)(_text)?\.psarc$")
SKIP_NAMES = {"Vimm's Lair.txt"}


def list_archive(seven, archive):
    """[(path, size)] of the files, in archive order."""
    out = subprocess.run([seven, "l", "-slt", "-ba", archive], capture_output=True, text=True, check=True).stdout
    files, cur = [], {}
    for line in out.splitlines() + [""]:
        if not line.strip():
            if cur.get("Path") and "D" not in cur.get("Attributes", "") and cur.get("Size") is not None:
                files.append((cur["Path"], int(cur["Size"])))
            cur = {}
            continue
        k, _, v = line.partition(" = ")
        cur[k] = v
    return files


class NotInstalled(Exception):
    pass


async def connect(bundle, udid):
    """pymobiledevice3 >= 9: lockdown and AFC are async."""
    from pymobiledevice3.lockdown import create_using_usbmux
    from pymobiledevice3.services.house_arrest import HouseArrestService
    lockdown = await (create_using_usbmux(serial=udid) if udid else create_using_usbmux())
    try:
        afc = await HouseArrestService.create(lockdown, bundle, documents_only=True)
    except Exception as e:
        if "NotInstalled" in type(e).__name__ or "ApplicationLookupFailed" in str(e):
            raise NotInstalled(bundle)
        raise
    root = "/Documents" if await afc.exists("/Documents") else ""
    return afc, root


async def afc_size(afc, path):
    try:
        return int((await afc.stat(path)).get("st_size", -1))
    except Exception:
        return -1


async def write_stream(afc, path, src, size, chunk=4 << 20, progress=None):
    await afc.makedirs(os.path.dirname(path))
    h = await afc.fopen(path, "w")
    try:
        left = size
        while left:
            buf = src.read(min(chunk, left))
            if not buf:
                raise IOError("archive stream ended %d bytes early in %s" % (left, path))
            await afc.fwrite(h, buf)
            left -= len(buf)
            if progress:
                progress(len(buf))
    finally:
        await afc.fclose(h)


def main():
    try:
        return asyncio.run(amain())
    except NotInstalled as e:
        print("%s is not installed on the device yet" % e, flush=True)
        return 2


async def amain():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--archive", required=True)
    ap.add_argument("--bundle", required=True)
    ap.add_argument("--dest", required=True, help="folder inside Documents, e.g. infamous2/vfs")
    ap.add_argument("--eboot", help="decrypted EBOOT.elf to put beside EBOOT.BIN")
    ap.add_argument("--langs", default="english,british", help="language archives to keep (comma list)")
    ap.add_argument("--udid")
    ap.add_argument("--seven", default="7zz")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args()

    keep_langs = {l.strip() for l in a.langs.split(",") if l.strip()}
    files = list_archive(a.seven, a.archive)
    top = os.path.commonprefix([p for p, _ in files if "/" in p]).split("/")[0]
    chosen, skipped = [], 0
    for p, sz in files:
        if os.path.basename(p) in SKIP_NAMES or not p.startswith(top + "/"):
            continue
        m = LANG_ARCHIVE.search(p)
        if m and m.group(1) not in keep_langs and m.group(1) not in ("core", "music"):
            skipped += sz
            continue
        chosen.append((p, sz))
    total = sum(sz for _, sz in chosen)
    print("%d files, %.2f GB to send (%.2f GB of other languages left out)" % (len(chosen), total / 2**30, skipped / 2**30))
    if a.dry_run:
        for p, sz in chosen:
            print("  %12d  %s" % (sz, p[len(top) + 1:]))
        return 0

    afc, root = await connect(a.bundle, a.udid)
    base = "%s/%s" % (root, a.dest.strip("/"))
    if a.eboot:
        dst = base + "/PS3_GAME/USRDIR/EBOOT.elf"
        if await afc_size(afc, dst) != os.path.getsize(a.eboot):
            with open(a.eboot, "rb") as f:
                await write_stream(afc, dst, f, os.path.getsize(a.eboot))
        print("EBOOT.elf -> %s" % dst)

    todo = [(p, sz, base + "/" + p[len(top) + 1:]) for p, sz in chosen]
    have = set()
    for p, sz, d in todo:
        if await afc_size(afc, d) == sz:
            have.add(d)
    if len(have) == len(todo):
        print("everything is already on the device")
        return 0
    print("%d already on the device, %d to send" % (len(have), len(todo) - len(have)))

    proc = subprocess.Popen([a.seven, "x", "-so", "-bd", a.archive, "--"] + [p for p, _, _ in todo],
                            stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, bufsize=0)
    src = proc.stdout
    t0, sent = time.time(), [0]

    def progress(n):
        sent[0] += n

    for i, (p, sz, d) in enumerate(todo):
        name = p[len(top) + 1:]
        if d in have:
            left = sz
            while left:
                b = src.read(min(4 << 20, left))
                if not b:
                    raise IOError("archive stream ended early in %s" % p)
                left -= len(b)
            continue
        await write_stream(afc, d, src, sz, progress=progress)
        el = max(time.time() - t0, 1e-3)
        print("[%3d/%d] %-70s %8.1f MB  (%.1f MB/s overall)" % (i + 1, len(todo), name[-70:], sz / 2**20,
                                                               sent[0] / 2**20 / el), flush=True)
    rest = src.read()
    proc.wait()
    if rest:
        print("warning: %d unexpected trailing bytes from 7-Zip" % len(rest))
    print("done: %.2f GB in %.0f s" % (sent[0] / 2**30, time.time() - t0))
    return 0


if __name__ == "__main__":
    sys.exit(main())
