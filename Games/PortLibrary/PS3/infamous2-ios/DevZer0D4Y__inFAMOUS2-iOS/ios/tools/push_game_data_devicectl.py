#!/usr/bin/env python3
"""push_game_data_devicectl.py -- the game's files into the iOS app's Documents
with `xcrun devicectl` (works over Wi-Fi as well as USB, unlike AFC).

devicectl copies whole files, so each file comes from --local (a folder that
already holds the dump's files, e.g. the Mac test copy) when it is there with
the right size, else it is extracted from --archive into --tmp first (in
batches of at most --batch-gb, deleted as they are sent). Files already on the
device with the right size are skipped, so a rerun resumes.

    push_game_data_devicectl.py --archive dump.7z --local <dir holding PS3_GAME> \
        --bundle com.devz.infamous2 --dest infamous2/vfs --eboot EBOOT.elf --udid <udid>
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time

LANG_ARCHIVE = re.compile(r"/cache/psarc/([a-z]+?)(_text)?\.psarc$")


def list_archive(seven, archive):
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


def device_sizes(udid, bundle, sub):
    with tempfile.NamedTemporaryFile(suffix=".json", delete=False) as t:
        jp = t.name
    try:
        subprocess.run(["xcrun", "devicectl", "device", "info", "files", "--device", udid,
                        "--domain-type", "appDataContainer", "--domain-identifier", bundle,
                        "--subdirectory", sub, "--recurse", "--json-output", jp],
                       capture_output=True, timeout=600)
        d = json.load(open(jp))
        return {f["relativePath"]: f["metadata"].get("size", -1)
                for f in d.get("result", {}).get("files", []) if not f["resources"].get("isDirectory")}
    except Exception:
        return {}
    finally:
        os.unlink(jp)


def push(udid, bundle, src, dst, tries=6):
    for t in range(tries):
        r = subprocess.run(["xcrun", "devicectl", "device", "copy", "to", "--device", udid,
                            "--domain-type", "appDataContainer", "--domain-identifier", bundle,
                            "--source", src, "--destination", dst], capture_output=True, text=True)
        if r.returncode == 0:
            return True
        if "error code 28" in r.stderr + r.stdout:
            print("  the device is out of storage (POSIX error 28)", flush=True)
            return False
        lines = [l.strip() for l in (r.stderr + r.stdout).splitlines()
                 if "Description" in l or "rror" in l or "Reason" in l]
        print("  retry %d: %s" % (t + 1, "; ".join(lines[:3]) or "devicectl exit %d" % r.returncode), flush=True)
        time.sleep(20)
    return False


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--archive", required=True)
    ap.add_argument("--local", help="folder holding PS3_GAME/... already extracted")
    ap.add_argument("--bundle", required=True)
    ap.add_argument("--dest", required=True)
    ap.add_argument("--eboot")
    ap.add_argument("--udid", required=True)
    ap.add_argument("--langs", default="english", help="dubs to send (english is the fallback for the rest)")
    ap.add_argument("--tmp", default=os.path.join(os.getcwd(), "push-tmp"))
    ap.add_argument("--batch-gb", type=float, default=1.5)
    ap.add_argument("--seven", default="7zz")
    ap.add_argument("--max-mb", type=float, help="only send files up to this size (e.g. small ones first)")
    a = ap.parse_args()

    keep = {l.strip() for l in a.langs.split(",") if l.strip()}
    files = list_archive(a.seven, a.archive)
    top = os.path.commonprefix([p for p, _ in files if "/" in p]).split("/")[0]
    chosen = []
    for p, sz in files:
        if not p.startswith(top + "/") or sz == 0:
            continue
        m = LANG_ARCHIVE.search(p)
        # every language's subtitles (0.1 MB each: menus and subtitles follow
        # the device language); the dubs (~380 MB each) only for --langs
        if m and not m.group(2) and m.group(1) not in keep and m.group(1) not in ("core", "music"):
            continue
        chosen.append((p, sz, p[len(top) + 1:]))
    dest = a.dest.strip("/")
    have = device_sizes(a.udid, a.bundle, "Documents/" + dest)
    todo = [(p, sz, rel) for p, sz, rel in chosen if have.get(rel) != sz]
    if a.max_mb:
        todo = [t for t in todo if t[1] <= a.max_mb * 2**20]
    total = sum(sz for _, sz, _ in todo)
    print("%d files to send (%.2f GB), %d already on the device" % (len(todo), total / 2**30, len(chosen) - len(todo)), flush=True)

    if a.eboot and have.get("PS3_GAME/USRDIR/EBOOT.elf") != os.path.getsize(a.eboot):
        push(a.udid, a.bundle, a.eboot, "Documents/%s/PS3_GAME/USRDIR/EBOOT.elf" % dest)
        print("EBOOT.elf sent", flush=True)

    t0, sent, n = time.time(), 0, 0
    local, extract = [], []
    for p, sz, rel in todo:
        lp = os.path.join(a.local, rel) if a.local else None
        (local if lp and os.path.isfile(lp) and os.path.getsize(lp) == sz else extract).append((p, sz, rel))

    def send(srcpath, sz, rel):
        nonlocal sent, n
        ok = push(a.udid, a.bundle, srcpath, "Documents/%s/%s" % (dest, rel))
        n += 1
        if ok:
            sent += sz
        el = max(time.time() - t0, 1e-3)
        print("[%3d/%d] %s %-64s %8.1f MB  (%.1f MB/s)" % (n, len(todo), "ok  " if ok else "FAIL", rel[-64:],
                                                        sz / 2**20, sent / 2**20 / el), flush=True)

    for p, sz, rel in sorted(local, key=lambda x: x[1]):
        send(os.path.join(a.local, rel), sz, rel)

    # the rest: extracted in batches that fit the --batch-gb budget
    batch, bsz = [], 0
    batches = []
    for item in extract:
        if batch and bsz + item[1] > a.batch_gb * 2**30:
            batches.append(batch); batch, bsz = [], 0
        batch.append(item); bsz += item[1]
    if batch:
        batches.append(batch)
    for b in batches:
        os.makedirs(a.tmp, exist_ok=True)
        lst = os.path.join(a.tmp, "list.txt")
        open(lst, "w").write("\n".join(p for p, _, _ in b) + "\n")
        subprocess.run([a.seven, "x", "-y", a.archive, "-o" + a.tmp, "@" + lst], capture_output=True)
        for p, sz, rel in b:
            fp = os.path.join(a.tmp, p)
            if os.path.isfile(fp):
                send(fp, sz, rel)
                os.unlink(fp)
            else:
                print("  not extracted: %s" % p, flush=True)
        shutil.rmtree(os.path.join(a.tmp, top), ignore_errors=True)
    print("done: %.2f GB in %.0f s" % (sent / 2**30, time.time() - t0), flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
