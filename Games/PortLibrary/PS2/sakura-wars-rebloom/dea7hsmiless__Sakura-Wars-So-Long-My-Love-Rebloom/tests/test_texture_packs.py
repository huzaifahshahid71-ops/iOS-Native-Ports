#!/usr/bin/env python3
"""Checks the texture-pack install on Android and iOS before a build.

Two things are exercised here, because neither can be run on the machine that builds the
packages:

1. TexturePacks.java, the Android installer. It is written without android.* types on purpose,
   so a desktop JVM compiles and runs it. The test installs real .zip archives: flat, nested in
   assets_unpacked/ or mods/, a duplicate name, a pack with no manifest, a zip-slip archive and an
   empty one.
2. The ZIP reader in mobile/ios/ios_launcher.m. It cannot run off-device, so this builds a C++
   transcription of the same algorithm against the same zlib and compares the extracted bytes
   with Python's zipfile across the same kinds of archive.

Needs: a JDK, clang++ with zlib headers, Python 3. On this machine clang++ and zlib come from
C:\\msys64\\clang64; override CLANG, ZLIB_INCLUDE and ZLIB_LIB at the top if yours differ.

Usage:  python tests/test_texture_packs.py
Exit code 0 means everything passed.
"""
from __future__ import annotations

import os
import shutil
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ANDROID_SRC = ROOT / "mobile" / "android" / "app" / "src" / "main" / "java" / "com" / "rebloom" / "sakurawarsv"
IOS_SOURCE = ROOT / "mobile" / "ios" / "ios_launcher.m"

CLANG = Path(os.environ.get("CLANG", r"C:\msys64\clang64\bin\clang++.exe"))
ZLIB_INCLUDE = Path(os.environ.get("ZLIB_INCLUDE", r"C:\msys64\clang64\include"))
ZLIB_LIB = Path(os.environ.get("ZLIB_LIB", r"C:\msys64\clang64\lib"))
ZLIB_BIN = ZLIB_LIB.parent / "bin"


# ----------------------------------------------------------------------------- shared checks

def manifest() -> bytes:
    return b"9c1f\t128\t64\t0\t0\ttex/a.png\n"


def expected(files: dict[str, bytes]) -> dict[str, bytes]:
    """What a correct installer keeps: no folder entries, nothing that leaves the target."""
    keep = {}
    for name, data in files.items():
        if name.endswith("/"):
            continue
        if name.startswith("/") or ".." in name.split("/") or "\\" in name:
            continue
        keep[name] = data
    return keep


def make_zip(path: Path, files: dict[str, bytes], method: int = zipfile.ZIP_DEFLATED) -> Path:
    with zipfile.ZipFile(path, "w", method) as z:
        for name, data in files.items():
            z.writestr(name, data)
    return path


# ----------------------------------------------------------------------------- Android

ANDROID_TEST = r"""
package com.rebloom.sakurawarsv;

import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.util.zip.ZipFile;

public class PackCheck {
    static int failures = 0;
    static void check(String what, boolean ok) {
        System.out.println((ok ? "ok   " : "FAIL ") + what);
        if (!ok) failures++;
    }
    static File install(File zip, File packs) throws IOException {
        try (ZipFile ignored = new ZipFile(zip)) { }   // make sure it really is a zip
        return TexturePacks.installZip(new FileInputStream(zip), zip.getName(), packs);
    }
    public static void main(String[] args) throws Exception {
        File root = new File(args[0]);
        File packs = new File(root, "textures");
        packs.mkdirs();

        File flat = install(new File(root, "flat.zip"), packs);
        check("flat: installed under the archive name", flat.getName().equals("flat"));
        check("flat: manifest at the root", new File(flat, "textures_index.tsv").isFile());
        check("flat: payload copied", new File(flat, "tex/a.png").isFile());
        check("flat: one textured entry", TexturePacks.textureCount(flat) == 1);
        check("flat: is a manifest root", flat.equals(TexturePacks.manifestRoot(flat)));

        File nested = install(new File(root, "nested.zip"), packs);
        check("nested: flattened to the pack root", new File(nested, "textures_index.tsv").isFile());
        check("nested: payload flattened", new File(nested, "tex/a.png").isFile());

        File mods = install(new File(root, "mods.zip"), packs);
        check("mods: flattened to the pack root", new File(mods, "textures_index.tsv").isFile());

        File twice = install(new File(root, "flat.zip"), packs);
        check("duplicate: renamed, not overwritten", twice.getName().equals("flat (2)"));
        check("duplicate: original still there", new File(packs, "flat").isDirectory());

        String noManifest = "";
        try { install(new File(root, "no-manifest.zip"), packs); }
        catch (TexturePacks.PackException e) { noManifest = e.getMessage(); }
        check("no manifest: refused", noManifest.contains("textures_index.tsv"));
        check("no manifest: nothing installed", !new File(packs, "no-manifest").exists());
        check("no manifest: no staging left", !hasStaging(packs));

        File slip = install(new File(root, "slip.zip"), packs);
        check("slip: the real payload survives", new File(slip, "tex/a.png").isFile());
        check("slip: nothing escaped the pack", !new File(root, "escaped.txt").exists());
        check("slip: no absolute file", !new File(packs, "absolute.txt").exists());
        check("slip: a name merely containing dots is kept", new File(slip, "tex/my..pack.png").isFile());

        try { install(new File(root, "empty.zip"), packs); check("empty: refused", false); }
        catch (TexturePacks.PackException e) { check("empty: refused", true); }

        File folder = new File(root, "My Pack");
        new File(folder, "tex").mkdirs();
        write(new File(folder, "textures_index.tsv"));
        write(new File(folder, "tex/a.png"));
        File copied = TexturePacks.installFolder(folder, packs);
        check("folder: installed", copied.isDirectory());
        check("folder: keeps its name", copied.getName().equals("My Pack"));
        check("folder: the source is untouched", new File(folder, "textures_index.tsv").isFile());

        File pngs = new File(root, "pngs");
        pngs.mkdirs();
        write(new File(pngs, "a.png"));
        try { TexturePacks.installFolder(pngs, packs); check("folder without manifest: refused", false); }
        catch (TexturePacks.PackException e) { check("folder without manifest: refused", true); }
        check("folder without manifest: no half copy", !new File(packs, "pngs").exists());

        check("name: extension dropped", TexturePacks.packName("Sakura HD.ZIP").equals("Sakura HD"));
        check("name: fallback for an empty name", TexturePacks.packName(".zip").equals("texture pack"));
        check("name: separators replaced", TexturePacks.packName("a/b.zip").indexOf('/') < 0);

        System.out.println(failures == 0 ? "android: ALL OK" : "android: " + failures + " FAILURE(S)");
        System.exit(failures == 0 ? 0 : 1);
    }
    static void write(File file) throws IOException {
        try (java.io.FileOutputStream out = new java.io.FileOutputStream(file)) { out.write("x".getBytes()); }
    }
    static boolean hasStaging(File packs) {
        String[] names = packs.list();
        if (names == null) return false;
        for (String name : names) if (name.startsWith(".incoming-") || name.startsWith(".flat-")) return true;
        return false;
    }
}
"""


def run_android(root: Path) -> bool:
    work = root / "android"
    pkg = work / "com" / "rebloom" / "sakurawarsv"
    pkg.mkdir(parents=True)
    shutil.copy2(ANDROID_SRC / "TexturePacks.java", pkg / "TexturePacks.java")
    (pkg / "PackCheck.java").write_text(ANDROID_TEST, encoding="utf-8")

    data = work / "data"
    data.mkdir(parents=True)
    payload = bytes(range(256)) * 8
    make_zip(data / "flat.zip", {"textures_index.tsv": manifest(), "tex/a.png": payload})
    make_zip(data / "nested.zip", {"assets_unpacked/textures_index.tsv": manifest(),
                                   "assets_unpacked/tex/a.png": payload})
    make_zip(data / "mods.zip", {"mods/textures_index.tsv": manifest(), "mods/tex/a.png": payload})
    make_zip(data / "no-manifest.zip", {"readme.txt": b"loose pngs only"})
    make_zip(data / "slip.zip", {"textures_index.tsv": manifest(), "tex/a.png": payload,
                                 "../../escaped.txt": b"pwned", "/absolute.txt": b"pwned",
                                 "tex/my..pack.png": b"legit"})
    make_zip(data / "empty.zip", {})

    compiled = subprocess.run(
        ["javac", "-encoding", "UTF-8", "-d", str(work / "out"),
         str(pkg / "TexturePacks.java"), str(pkg / "PackCheck.java")],
        capture_output=True, text=True)
    if compiled.returncode:
        print("FAIL android: does not compile\n" + compiled.stdout + compiled.stderr)
        return False
    run = subprocess.run(["java", "-cp", str(work / "out"), "com.rebloom.sakurawarsv.PackCheck", str(data)],
                         capture_output=True, text=True)
    print(run.stdout.rstrip())
    if run.returncode:
        print(run.stderr.rstrip())
    return run.returncode == 0


# ----------------------------------------------------------------------------- iOS

UNZIP_HARNESS = r"""
// The ZIP reader from mobile/ios/ios_launcher.m, transcribed to C++ so it can be run off-device.
// Keep this in step with that file: the offsets, the raw-deflate setup and the traversal guard.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <filesystem>
#include <zlib.h>

namespace fs = std::filesystem;

static std::uint16_t LE16(const std::uint8_t *p) { return (std::uint16_t)(p[0] | (p[1] << 8)); }
static std::uint32_t LE32(const std::uint8_t *p) {
    return (std::uint32_t)p[0] | ((std::uint32_t)p[1] << 8) | ((std::uint32_t)p[2] << 16) | ((std::uint32_t)p[3] << 24);
}

static bool UnpackEntry(const std::uint8_t *data, std::size_t length, std::uint16_t method,
                        std::uint32_t packed, std::uint32_t unpacked, std::vector<std::uint8_t> &out) {
    if (packed > length) return false;
    if (method == 0) { out.insert(out.end(), data, data + packed); return true; }
    if (method != 8) return false;
    z_stream stream{};
    if (inflateInit2(&stream, -15) != Z_OK) return false;
    std::size_t room = unpacked ? static_cast<std::size_t>(unpacked) + 64 : static_cast<std::size_t>(packed) * 4 + 4096;
    bool ok = false;
    for (int attempt = 0; attempt < 6; ++attempt) {
        std::vector<std::uint8_t> grown(room);
        if (attempt > 0) inflateReset(&stream);
        stream.next_out = grown.data();
        stream.avail_out = static_cast<uInt>(room);
        stream.next_in = const_cast<Bytef *>(data);
        stream.avail_in = packed;
        int zr = inflate(&stream, Z_FINISH);
        if (zr == Z_STREAM_END) {
            out.insert(out.end(), grown.data(), grown.data() + stream.total_out);
            ok = true;
            break;
        }
        if (zr != Z_BUF_ERROR && zr != Z_OK) break;
        room *= 4;
        if (room > (static_cast<std::size_t>(512) << 20)) break;
    }
    inflateEnd(&stream);
    return ok;
}

static bool UnzipInto(const std::vector<std::uint8_t> &zip, const fs::path &target) {
    const std::uint8_t *base = zip.data();
    std::size_t length = zip.size();
    if (length < 22) return false;
    std::size_t floor = length > 65557 ? length - 65557 : 0;
    std::int64_t eocd = -1;
    for (std::int64_t i = static_cast<std::int64_t>(length) - 22; i >= static_cast<std::int64_t>(floor); --i)
        if (LE32(base + i) == 0x06054b50u) { eocd = i; break; }
    if (eocd < 0) return false;
    std::uint16_t entries = LE16(base + eocd + 10);
    std::uint32_t directory = LE32(base + eocd + 16);
    if (directory >= length) return false;
    std::string root = fs::absolute(target).generic_string() + "/";
    std::size_t at = directory;
    for (std::uint16_t n = 0; n < entries; ++n) {
        if (at + 46 > length || LE32(base + at) != 0x02014b50u) return false;
        std::uint16_t method = LE16(base + at + 10);
        std::uint32_t packed = LE32(base + at + 20);
        std::uint32_t unpacked = LE32(base + at + 24);
        std::uint16_t nameLen = LE16(base + at + 28);
        std::uint16_t extraLen = LE16(base + at + 30);
        std::uint16_t commentLen = LE16(base + at + 32);
        std::uint32_t local = LE32(base + at + 42);
        if (at + 46 + nameLen > length) return false;
        std::string name(reinterpret_cast<const char *>(base + at + 46), nameLen);
        at += 46u + nameLen + extraLen + commentLen;
        if (name.empty() || name.back() == '/') continue;
        if (name[0] == '/' || name.find('\\') != std::string::npos) continue;
        bool escapes = false;
        std::size_t start = 0;
        while (start <= name.size()) {
            std::size_t slash = name.find('/', start);
            std::string part = name.substr(start, slash == std::string::npos ? std::string::npos : slash - start);
            if (part == "..") { escapes = true; break; }
            if (slash == std::string::npos) break;
            start = slash + 1;
        }
        if (escapes) continue;
        if (local + 30 > length || LE32(base + local) != 0x04034b50u) continue;
        std::uint16_t localName = LE16(base + local + 26);
        std::uint16_t localExtra = LE16(base + local + 28);
        std::size_t dataAt = local + 30u + localName + localExtra;
        if (dataAt + packed > length) continue;
        std::vector<std::uint8_t> content;
        if (!UnpackEntry(base + dataAt, length - dataAt, method, packed, unpacked, content)) continue;
        fs::path path = target / name;
        if (fs::absolute(path).generic_string().rfind(root, 0) != 0) continue;
        fs::create_directories(path.parent_path());
        std::FILE *f = std::fopen(path.string().c_str(), "wb");
        if (!f) continue;
        std::fwrite(content.data(), 1, content.size(), f);
        std::fclose(f);
    }
    return true;
}

static std::vector<std::uint8_t> Read(const fs::path &p) {
    std::FILE *f = std::fopen(p.string().c_str(), "rb");
    if (!f) return {};
    std::fseek(f, 0, SEEK_END);
    long n = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    std::vector<std::uint8_t> data(static_cast<std::size_t>(n));
    if (std::fread(data.data(), 1, data.size(), f) != data.size()) data.clear();
    std::fclose(f);
    return data;
}

int main(int argc, char **argv) {
    if (argc < 3) { std::printf("usage: unzip_check <zip> <outdir>\n"); return 2; }
    fs::path out = argv[2];
    fs::remove_all(out);
    fs::create_directories(out);
    auto zip = Read(argv[1]);
    if (zip.empty()) { std::printf("unreadable\n"); return 1; }
    if (!UnzipInto(zip, out)) { std::printf("not a zip\n"); return 1; }
    return 0;
}
"""


def run_ios(root: Path) -> bool:
    work = root / "ios"
    work.mkdir(parents=True)
    harness = work / "unzip_check.cpp"
    harness.write_text(UNZIP_HARNESS, encoding="utf-8")
    exe = work / "unzip_check.exe"
    built = subprocess.run([str(CLANG), "-std=c++20", "-O1", str(harness), "-o", str(exe),
                            "-I", str(ZLIB_INCLUDE), "-L", str(ZLIB_LIB), "-lz"],
                           capture_output=True, text=True)
    if built.returncode:
        print("FAIL ios: harness does not build\n" + built.stdout + built.stderr)
        return False

    payload = bytes(range(256)) * 8
    big = b"A" * 40000
    cases = {
        "flat": {"textures_index.tsv": manifest(), "tex/a.png": payload},
        "nested": {"assets_unpacked/textures_index.tsv": manifest(),
                   "assets_unpacked/tex/a.png": payload},
        "mods": {"mods/textures_index.tsv": manifest(), "mods/tex/a.png": payload},
        "big": {"textures_index.tsv": manifest(), "tex/a.png": big},
        "slip": {"textures_index.tsv": manifest(), "tex/a.png": payload,
                 "../../escaped.txt": b"pwned", "/absolute.txt": b"pwned",
                 "tex/my..pack.png": b"legit"},
    }
    ok = True
    for name, files in cases.items():
        for method, label in ((zipfile.ZIP_DEFLATED, "deflated"), (zipfile.ZIP_STORED, "stored")):
            archive = work / f"{name}-{label}.zip"
            make_zip(archive, files, method)
            out = work / f"{name}-{label}-out"
            code = subprocess.run([str(exe), str(archive), str(out)], capture_output=True).returncode
            got = {p.relative_to(out).as_posix(): p.read_bytes()
                   for p in out.rglob("*") if p.is_file()}
            want = expected(files)
            good = code == 0 and got == want and not (work / "escaped.txt").exists()
            print(("ok   " if good else "FAIL ") + f"ios: {name} {label}")
            if not good:
                print(f"     exit {code}; got {sorted(got)} want {sorted(want)}")
                ok = False

    empty = work / "empty.zip"
    make_zip(empty, {})
    out = work / "empty-out"
    code = subprocess.run([str(exe), str(empty), str(out)], capture_output=True).returncode
    nothing = not any(out.rglob("*"))
    print(("ok   " if code == 0 and nothing else "FAIL ") + "ios: empty archive is readable and empty")
    ok = ok and code == 0 and nothing

    garbage = work / "garbage.zip"
    garbage.write_bytes(b"not a zip" * 20)
    code = subprocess.run([str(exe), str(garbage), str(work / "garbage-out")], capture_output=True).returncode
    print(("ok   " if code != 0 else "FAIL ") + "ios: garbage refused")
    ok = ok and code != 0

    truncated = work / "truncated.zip"
    data = (work / "flat-deflated.zip").read_bytes()
    truncated.write_bytes(data[: len(data) // 2])
    code = subprocess.run([str(exe), str(truncated), str(work / "trunc-out")], capture_output=True).returncode
    print(("ok   " if code != 0 else "FAIL ") + "ios: truncated archive refused")
    ok = ok and code != 0

    print("ios: ALL OK" if ok else "ios: FAILURE(S)")
    return ok


def main() -> int:
    if str(ZLIB_BIN) not in os.environ.get("PATH", ""):
        os.environ["PATH"] = str(ZLIB_BIN) + os.pathsep + os.environ.get("PATH", "")
    if not IOS_SOURCE.is_file():
        print(f"missing {IOS_SOURCE}")
        return 2
    root = Path(tempfile.mkdtemp(prefix="rebloom-packs-"))
    try:
        android_ok = run_android(root)
        ios_ok = run_ios(root)
    finally:
        shutil.rmtree(root, ignore_errors=True)
    if android_ok and ios_ok:
        print("ALL OK")
        return 0
    print("FAILED")
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
