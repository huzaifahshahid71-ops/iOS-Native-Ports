#!/usr/bin/env python3
"""Smaller update downloads (docs/UPDATES.md, "Smaller downloads"): for a desktop package
(papercut-VERSION-<platform>.zip), its manifest and its deltas.

  update_delta.py make NEW_ZIP --version V [--from OLD_ZIP ...] [--out DIR]
  update_delta.py fixture DEST [--tamper-install | --tamper-delta]   (a test's files, beside DEST)
  update_delta.py selftest

- The manifest, papercut-V-<platform>.manifest.json: every file the package unpacks to (its one top
  folder dropped, as the game's installer drops it) with its SHA-256, size and mode, or a symbolic
  link's target (the Mac's app bundle); and the deltas this release has.
- A delta, papercut-V-<platform>-from-OLD.zip: only the files that differ from release OLD's package
  (new or changed), in the same zip layout. A game on OLD downloads the manifest and that delta, puts
  the new version together beside the install from its own unchanged files and the delta's, and checks
  every file against the manifest before it is moved into place (port/settings/features/update_install.cpp);
  anything that doesn't match, and any release with no delta from it, takes the whole zip as before.

Both are release files like the zip: tools/port/release.py makes them (--delta-from) and lists their
SHA-256 in SHA256SUMS.txt and the notes, and the game checks the manifest's against those before it reads it.
"""
import argparse
import hashlib
import json
import os
import re
import shutil
import stat
import sys
import tempfile
import zipfile

MANIFEST_FORMAT = 1
PACKAGE = re.compile(r"papercut-(?P<version>.+?)-(?P<platform>(?:windows|macos|linux)-(?:x64|arm64))\.zip$")


def top_folder(names):
    """the zip's one top folder ("papercut-0.6.0-windows-x64/"), or "" (update_install.cpp's stage() rule)"""
    top = None
    for n in names:
        slash = n.find("/")
        first = n[:slash + 1] if slash >= 0 else ""
        if not first or (top is not None and first != top):
            return ""
        top = first
    return top or ""


def entries(zip_path):
    """the package's files: path (top folder dropped) -> (ZipInfo, record for the manifest)"""
    out = {}
    with zipfile.ZipFile(zip_path) as z:
        infos = z.infolist()
        top = top_folder([i.filename.replace("\\", "/") for i in infos])
        for info in infos:
            name = info.filename.replace("\\", "/")[len(top):]
            if not name or name.endswith("/"):
                continue
            data = z.read(info)
            mode = (info.external_attr >> 16) & 0xFFFF if (info.create_system == 3) else 0
            if stat.S_ISLNK(mode):
                rec = {"path": name, "link": data.decode("utf-8")}
            else:
                rec = {"path": name, "sha256": hashlib.sha256(data).hexdigest(), "size": len(data)}
                if mode & 0o777:
                    rec["mode"] = mode & 0o777
            out[name] = (info, rec)
    return out, top


def parse_package(path):
    m = PACKAGE.search(os.path.basename(path))
    if not m:
        raise SystemExit(f"update_delta: {path} isn't a desktop package's name (papercut-VERSION-<platform>.zip)")
    return m.group("version"), m.group("platform")


def same(a, b):
    return a.get("sha256") == b.get("sha256") and a.get("link") == b.get("link") and a.get("mode") == b.get("mode")


def write_delta(new_zip, old_zip, out_path):
    """the files of new_zip that old_zip hasn't (or has otherwise), in new_zip's layout; their count"""
    new, _ = entries(new_zip)
    old, _ = entries(old_zip)
    changed = [p for p, (_, rec) in sorted(new.items()) if p not in old or not same(rec, old[p][1])]
    with zipfile.ZipFile(new_zip) as src, zipfile.ZipFile(out_path, "w", zipfile.ZIP_DEFLATED) as dst:
        for p in changed:
            info = new[p][0]
            dst.writestr(info, src.read(info), compress_type=info.compress_type)  # (the same name, mode, link bit)
    return len(changed)


def make(new_zip, version, olds, out_dir):
    """the manifest and a delta from each old package; the files written"""
    zip_version, platform = parse_package(new_zip)
    if zip_version != version:
        raise SystemExit(f"update_delta: {new_zip} is version {zip_version}, not {version}")
    files, _ = entries(new_zip)
    written = []
    deltas = {}
    for old in olds:
        old_version, old_platform = parse_package(old)
        if old_platform != platform:
            raise SystemExit(f"update_delta: {old} is for {old_platform}, not {platform}")
        name = f"papercut-{version}-{platform}-from-{old_version}.zip"
        path = os.path.join(out_dir, name)
        n = write_delta(new_zip, old, path)
        deltas[old_version] = name
        written.append(path)
        print(f"update_delta: {name}: {n} of {len(files)} files, {os.path.getsize(path) >> 10} KB "
              f"(the whole package {os.path.getsize(new_zip) >> 10} KB)")
    manifest = {"format": MANIFEST_FORMAT, "version": version, "platform": platform,
                "package": os.path.basename(new_zip), "deltas": deltas,
                "files": [rec for _, (_, rec) in sorted(files.items())]}
    path = os.path.join(out_dir, f"papercut-{version}-{platform}.manifest.json")
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        json.dump(manifest, f, indent=1, sort_keys=True)
        f.write("\n")
    written.insert(0, path)
    print(f"update_delta: {os.path.basename(path)}: {len(files)} files")
    return written


# --- tests ---

def _package(path, top, files):
    """a test package: files is path -> bytes (or ("link", target))"""
    with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED) as z:
        for name, data in files.items():
            info = zipfile.ZipInfo(f"{top}/{name}")
            info.create_system = 3
            if isinstance(data, tuple):
                info.external_attr = (stat.S_IFLNK | 0o777) << 16
                z.writestr(info, data[1].encode())
            else:
                info.external_attr = (stat.S_IFREG | (0o755 if name.endswith(".exe") or "." not in os.path.basename(name) else 0o644)) << 16
                info.compress_type = zipfile.ZIP_DEFLATED
                z.writestr(info, data)


OLD_FILES = {"ttyd-us.exe": b"old program " * 200, "SDL3.dll": b"library " * 500, "README.md": b"read me\n",
             "examples/mods/hello/mod.txt": b"hello\n", "gone.txt": b"removed in the new one\n"}
NEW_FILES = {"ttyd-us.exe": b"new program " * 200, "SDL3.dll": b"library " * 500, "README.md": b"read me\n",
             "examples/mods/hello/mod.txt": b"hello\n", "added.dll": b"a new library " * 50,
             "empty.txt": b""}


def fixture(dest, tamper_install=False, tamper_delta=False):
    """beside dest: install/ (release 0.0.1 unpacked), manifest.json and delta.zip (0.0.2 from 0.0.1): what
    the game's TTYD_UPDATE_DELTA_TEST stages into stage/new"""
    base = os.path.dirname(os.path.abspath(dest))
    os.makedirs(base, exist_ok=True)
    tmp = tempfile.mkdtemp(prefix="update_delta_")
    try:
        old = os.path.join(tmp, "papercut-0.0.1-windows-x64.zip")
        new = os.path.join(tmp, "papercut-0.0.2-windows-x64.zip")
        _package(old, "papercut-0.0.1-windows-x64", OLD_FILES)
        _package(new, "papercut-0.0.2-windows-x64", NEW_FILES)
        written = make(new, "0.0.2", [old], tmp)
        shutil.copyfile(written[0], os.path.join(base, "manifest.json"))
        shutil.copyfile(written[1], os.path.join(base, "delta.zip"))
        install = os.path.join(base, "install")
        for name, data in OLD_FILES.items():
            p = os.path.join(install, *name.split("/"))
            os.makedirs(os.path.dirname(p), exist_ok=True)
            open(p, "wb").write(data)
        if tamper_install:  # a kept file changed on this computer: it no longer matches the manifest
            open(os.path.join(install, "SDL3.dll"), "ab").write(b"changed")
        if tamper_delta:  # the delta holds another file than the manifest says (its CRC is still right)
            with zipfile.ZipFile(os.path.join(base, "delta.zip"), "w", zipfile.ZIP_DEFLATED) as z:
                z.writestr("papercut-0.0.2-windows-x64/ttyd-us.exe", b"not the program")
                z.writestr("papercut-0.0.2-windows-x64/added.dll", NEW_FILES["added.dll"])
                z.writestr("papercut-0.0.2-windows-x64/empty.txt", b"")
        open(dest, "w").write("update delta fixture\n")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def selftest():
    tmp = tempfile.mkdtemp(prefix="update_delta_test_")
    try:
        old = os.path.join(tmp, "papercut-0.0.1-macos-arm64.zip")
        new = os.path.join(tmp, "papercut-0.0.2-macos-arm64.zip")
        app = "Paper Cut.app/Contents"
        _package(old, "papercut-0.0.1-macos-arm64", {f"{app}/MacOS/ttyd-us": b"old", f"{app}/Info.plist": b"plist",
                                                     f"{app}/Frameworks/A.framework/A": ("link", "Versions/A/A"),
                                                     f"{app}/Frameworks/A.framework/Versions/A/A": b"lib"})
        _package(new, "papercut-0.0.2-macos-arm64", {f"{app}/MacOS/ttyd-us": b"new", f"{app}/Info.plist": b"plist",
                                                     f"{app}/Frameworks/A.framework/A": ("link", "Versions/A/A"),
                                                     f"{app}/Frameworks/A.framework/Versions/A/A": b"lib",
                                                     "HOW TO PLAY.txt": b"play"})
        written = make(new, "0.0.2", [old], tmp)
        manifest = json.load(open(written[0]))
        assert manifest["deltas"] == {"0.0.1": "papercut-0.0.2-macos-arm64-from-0.0.1.zip"}, manifest["deltas"]
        paths = {f["path"]: f for f in manifest["files"]}
        assert set(paths) == {f"{app}/MacOS/ttyd-us", f"{app}/Info.plist", f"{app}/Frameworks/A.framework/A",
                              f"{app}/Frameworks/A.framework/Versions/A/A", "HOW TO PLAY.txt"}, paths
        assert paths[f"{app}/Frameworks/A.framework/A"] == {"path": f"{app}/Frameworks/A.framework/A",
                                                            "link": "Versions/A/A"}
        assert paths[f"{app}/MacOS/ttyd-us"]["mode"] == 0o755
        with zipfile.ZipFile(written[1]) as z:
            names = sorted(z.namelist())
        assert names == ["papercut-0.0.2-macos-arm64/HOW TO PLAY.txt",
                         f"papercut-0.0.2-macos-arm64/{app}/MacOS/ttyd-us"], names
        # put together as the game does: the old package's unchanged files, the delta's changed ones
        old_files, _ = entries(old)
        delta_files, _ = entries(written[1])
        with zipfile.ZipFile(old) as zo, zipfile.ZipFile(written[1]) as zd:
            for f in manifest["files"]:
                p = f["path"]
                src, info = (zd, delta_files[p][0]) if p in delta_files else (zo, old_files[p][0])
                data = src.read(info)
                if "link" in f:
                    assert data.decode() == f["link"], p
                else:
                    assert hashlib.sha256(data).hexdigest() == f["sha256"], p
        fixture(os.path.join(tmp, "fx", "fixture.txt"))
        m = json.load(open(os.path.join(tmp, "fx", "manifest.json")))
        assert len(m["files"]) == len(NEW_FILES), m
        with zipfile.ZipFile(os.path.join(tmp, "fx", "delta.zip")) as z:
            assert sorted(z.namelist()) == ["papercut-0.0.2-windows-x64/added.dll", "papercut-0.0.2-windows-x64/empty.txt",
                                            "papercut-0.0.2-windows-x64/ttyd-us.exe"], z.namelist()
        print("update_delta selftest: ok")
        return 0
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    m = sub.add_parser("make")
    m.add_argument("new_zip")
    m.add_argument("--version", required=True)
    m.add_argument("--from", dest="olds", action="append", default=[], help="an earlier release's package")
    m.add_argument("--out", help="default: beside NEW_ZIP")
    fx = sub.add_parser("fixture")
    fx.add_argument("dest")
    fx.add_argument("--tamper-install", action="store_true")
    fx.add_argument("--tamper-delta", action="store_true")
    sub.add_parser("selftest")
    a = ap.parse_args()
    if a.cmd == "make":
        make(a.new_zip, a.version, a.olds, a.out or os.path.dirname(os.path.abspath(a.new_zip)))
        return 0
    if a.cmd == "fixture":
        fixture(a.dest, a.tamper_install, a.tamper_delta)
        return 0
    return selftest()


if __name__ == "__main__":
    sys.exit(main())
