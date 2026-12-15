"""Fill Paper Cut's dependency cache (this folder) from a freshly configured build folder.

    python populate.py --deps <build>/_deps --aurora <checkout>/extern/aurora [--target T]
    python populate.py --android <.cxx/.../arm64-v8a>/_deps
    python populate.py --install

--target names the build's prebuilt packages (Dawn, SDL3, nod), as papercut-deps.cmake's _pcd_target:
windows-amd64 (the default on Windows), windows-arm64 (release.py's cross build), macos-arm64 (the
default on a Mac), macos-x86_64 (the universal app's Intel half), linux-aarch64 (PortMaster's cross
build, cmake/toolchains/linux-arm64.cmake, from any host, and the ARM64 container), linux-x86_64 (the
x86-64 container), ios-arm64, or none (sources only). The sources are the same for every target.
tools/port/release.py runs it after each configure (--quiet), so a second run downloads nothing.

The repository keeps this script and papercut-deps.cmake in tools/port/deps_cache; --install copies
both from there into the cache folder ($PAPERCUT_DEPS, else ~/.papercut-deps). Run from the repository
copy, the cache folder is that one too; run from the cache folder, it is its own.

Copies each <name>-src FetchContent left there (downloaded and hash-checked by that configure) into
src/ or pkg/ under the names papercut-deps.cmake expects, after checking that no file is zero-filled
(a crash can leave files of the right size full of NULs) and, for git checkouts, that the tree is
clean at the pinned tag. A folder is used only once it holds .papercut-ok, written last. Existing
folders are left alone (delete one by hand to refill it; never while builds are configuring).
"""
import argparse
import hashlib
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
IN_REPO = os.path.basename(HERE) == "deps_cache"  # tools/port/deps_cache: the repository's copy
ROOT = os.environ.get("PAPERCUT_DEPS") or (os.path.join(os.path.expanduser("~"), ".papercut-deps") if IN_REPO
                                            else HERE)

# <name>-src in _deps -> folder in the cache (sources: every target's)
DESKTOP = {
    "abseil-cpp": "src/abseil-cpp-20240722.0",
    "xxhash": "src/xxhash-0.8.3",
    "fmt": "src/fmt-12.1.0",
    "png": "src/libpng-1.6.58",
    "freetype": "src/freetype-2.14.3",
    "sqlite3": "src/sqlite-amalgamation-3510300",
    "zstd": "src/zstd-1.5.7",
    "tracy": "src/tracy-0.14.1",
    "imgui": "src/imgui-1.91.9b-docking",
    "googletest": "src/googletest-1.17.0",
    "mbedtls": "src/mbedtls-3.6.7",
    "libjuice": "src/libjuice-1.7.4",
    "libarchive": "src/libarchive-3.8.1",
    "zlib": "src/zlib-ng-2.3.3",
}
# sources only some builds fetch: SDL3 from source (Aurora's "vendor" provider: Windows on ARM, the Mac,
# iOS, Linux ARM64), stored with Aurora's two patches applied (papercut-deps.cmake checks their hashes)
OPTIONAL = {
    "sdl": "src/SDL-release-3.4.10",
}
SDL_PATCHES = ("apply-sdl3-android-nintendo-auto-mapping", "apply-sdl3-android-security-exception")
# the prebuilt packages, per target (papercut-deps.cmake's _pcd_target); one a target hasn't
# (SDL3 is built from source on the Mac and on Linux ARM64) is skipped when its _deps lacks it
PACKAGES = {
    "dawn_prebuilt": "pkg/dawn-v20260807.225922-{target}",
    "sdl3_prebuilt": "pkg/sdl3-3.4.10-{target}",
    "nod_prebuilt": "pkg/nod-v2.0.0-alpha.12-{target}",
}
TARGETS = ("windows-amd64", "windows-arm64", "macos-arm64", "macos-x86_64", "linux-aarch64", "linux-x86_64",
           "ios-arm64", "none")


def host_target():
    import platform
    if sys.platform == "darwin":
        return "macos-arm64"
    if os.name == "nt":
        return "windows-amd64"
    return "linux-aarch64" if platform.machine().lower() in ("aarch64", "arm64") else None


def nod_download(deps):
    """the nod package a configure downloaded: cmake/NodNoKeys.cmake takes it into _deps/nod-nokeys/upstream-pkg-<hash>
    (never nod_prebuilt-src: the build folder's own nod is a keyless copy of it), so that is what the cache stores"""
    import glob
    found = [p for p in glob.glob(os.path.join(deps, "nod-nokeys", "upstream-pkg-*"))
             if os.path.isfile(os.path.join(p, "include", "nod.h"))]
    return found[0] if len(found) == 1 else os.path.join(deps, "nod_prebuilt-src")


def patch_sha256(path):
    """PatchZlib.cmake's hash, of its text with LF line endings: the same from a Windows checkout (CRLF)
    and a Mac's (LF). papercut-deps.cmake compares it so, and takes the older CRLF-or-LF raw hashes too."""
    with open(path, "rb") as f:
        return hashlib.sha256(f.read().replace(b"\r\n", b"\n")).hexdigest()


def sdl_patches_sha256(aurora):
    """Aurora's SDL patch scripts' hashes (LF text), "<hash>;<hash>", as papercut-deps.cmake builds them"""
    out = []
    for name in SDL_PATCHES:
        path = os.path.join(aurora, "cmake", "patches", name + ".cmake")
        out.append(patch_sha256(path) if os.path.isfile(path) else "missing")
    return ";".join(out)


def install():
    """this copy of papercut-deps.cmake and populate.py into the cache folder"""
    if not IN_REPO:
        sys.exit("--install: run the repository's copy (tools/port/deps_cache/populate.py)")
    os.makedirs(ROOT, exist_ok=True)
    for name in ("papercut-deps.cmake", "populate.py"):
        tmp = os.path.join(ROOT, name + ".new")
        shutil.copyfile(os.path.join(HERE, name), tmp)
        os.replace(tmp, os.path.join(ROOT, name))  # (a configure reading it meanwhile sees the old or the new)
        print(f"  installed {os.path.join(ROOT, name)}")
ANDROID = {
    "dawn_prebuilt": "pkg/dawn-v20260807.225922-android-aarch64",
    "aurora_nod": ("src/nod-v2.0.0-alpha.12", "v2.0.0-alpha.12"),
    "corrosion": ("src/corrosion-v0.6.1", "v0.6.1"),
    # a GPU driver of the player's own (CMakeLists.txt, arm64): libadrenotools with liblinkernsbypass in it
    "adrenotools": ("src/libadrenotools-8fae8ce2", "8fae8ce254dfc1344527e05301e43f37dea2df80"),
}


# files that are all zeros in the upstream archives themselves
ALLOW_ZERO = {("zlib-src", "test/GH-364/test.bin")}


def zero_filled(path):
    size = os.path.getsize(path)
    if size == 0:
        return False
    with open(path, "rb") as f:
        while chunk := f.read(1 << 20):
            if chunk.strip(b"\0"):
                return False
    return True


def check_tree(src, key):
    bad, files, total = [], 0, 0
    for d, _, names in os.walk(src):
        for n in names:
            p = os.path.join(d, n)
            files += 1
            total += os.path.getsize(p)
            rel = os.path.relpath(p, src).replace(os.sep, "/")
            if (key, rel) not in ALLOW_ZERO and zero_filled(p):
                bad.append(p)
    return bad, files, total


def git_ok(src, tag):
    def git(*a):
        return subprocess.run(["git", "-C", src, *a], capture_output=True, text=True).stdout.strip()
    head = git("rev-parse", "HEAD^{commit}")
    want = git("rev-parse", f"{tag}^{{commit}}")
    dirty = git("status", "--porcelain", "--untracked-files=no")
    return head and head == want and not dirty, f"HEAD {head[:12]} tag {want[:12] or '?'} dirty={bool(dirty)}"


QUIET = False


def put(src, dest_rel, tag=None, extra=None):
    dest = os.path.join(ROOT, dest_rel)
    if os.path.exists(os.path.join(dest, ".papercut-ok")):
        if not QUIET:
            print(f"  have  {dest_rel}")
        return True
    if not os.path.isdir(src):  # (this configure didn't fetch it, or took it from the cache)
        if not QUIET:
            print(f"  MISSING {src}")
        return QUIET  # (release.py's run: not an error, nothing to store)
    if tag:
        ok, why = git_ok(src, tag)
        if not ok:
            print(f"  BAD   {src}: not clean at {tag} ({why})")
            return False
    key = os.path.basename(os.path.normpath(src))
    bad, files, total = check_tree(src, key)
    if bad or files == 0:
        print(f"  BAD   {src}: {len(bad)} zero-filled files {bad[:3]}, {files} files")
        return False
    tmp = dest + ".partial"
    if os.path.exists(tmp):
        shutil.rmtree(tmp)
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    shutil.copytree(src, tmp, symlinks=True)
    bad2, files2, total2 = check_tree(tmp, key)
    if bad2 or (files2, total2) != (files, total):
        print(f"  BAD   copy of {src} differs")
        shutil.rmtree(tmp)
        return False
    for name, text in (extra or {}).items():
        with open(os.path.join(tmp, name), "w") as f:
            f.write(text + "\n")
    if os.path.exists(dest):
        shutil.rmtree(dest)
    os.rename(tmp, dest)
    with open(os.path.join(dest, ".papercut-ok"), "w") as f:
        f.write(f"from {src}\n{files} files, {total} bytes\n")
    print(f"  added {dest_rel} ({files} files, {total >> 20} MB)")
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--deps", help="a fresh desktop (or PortMaster) build folder's _deps")
    ap.add_argument("--target", choices=TARGETS, help="its prebuilt packages' target (default: this host's)")
    ap.add_argument("--aurora", help="extern/aurora of the checkout that configured it (for zlib's patch)")
    ap.add_argument("--android", help="a fresh Android build's _deps (.cxx/<config>/<hash>/arm64-v8a/_deps)")
    ap.add_argument("--install", action="store_true", help="the repository's papercut-deps.cmake and populate.py "
                                                           "into the cache folder")
    ap.add_argument("--quiet", action="store_true", help="say only what is added or refused")
    a = ap.parse_args()
    global QUIET
    QUIET = a.quiet
    ok = True
    if a.install:
        install()
    if a.deps:
        if not a.aurora:
            sys.exit("--aurora is needed with --deps (zlib-ng is stored patched)")
        patch = os.path.join(a.aurora, "cmake", "PatchZlib.cmake")
        patch_sha = patch_sha256(patch)
        for name, dest in DESKTOP.items():
            extra = {".patch-sha256": patch_sha} if name == "zlib" else None
            ok &= put(os.path.join(a.deps, f"{name}-src"), dest, extra=extra)
        for name, dest in OPTIONAL.items():
            src = os.path.join(a.deps, f"{name}-src")
            if os.path.isdir(src):
                extra = {".patch-sha256": sdl_patches_sha256(a.aurora)} if name == "sdl" else None
                ok &= put(src, dest, extra=extra)
        target = a.target or host_target()
        if target is None:
            sys.exit("--target is needed on this host (its prebuilt packages' target)")
        for name, dest in PACKAGES.items():
            src = os.path.join(a.deps, f"{name}-src")
            if name == "nod_prebuilt" and not os.path.isdir(src):
                src = nod_download(a.deps)
            if target != "none" and os.path.isdir(src):
                ok &= put(src, dest.format(target=target))
    if a.android:
        for name, dest in ANDROID.items():
            tag = None
            if isinstance(dest, tuple):
                dest, tag = dest
            ok &= put(os.path.join(a.android, f"{name}-src"), dest, tag=tag)
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
