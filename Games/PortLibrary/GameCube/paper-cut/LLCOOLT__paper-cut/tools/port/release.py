#!/usr/bin/env python3
"""Build and package a release of the port (docs/RELEASING.md).

  release.py VERSION [--out DIR] [--targets LIST] [--no-android] [--publish TAG]
             [--no-refresh-seed] [--seed-from DIR ...] [--seed-min N]

Targets (--targets, comma-separated; by default this machine's):
  desktop  this machine's own build: Windows, macOS or Linux (Linux: the zip,
           Paper_Cut-VERSION-<x86_64|aarch64>.AppImage and a Flatpak,
           tools/port/linux_packages.py). On a Mac, one universal app (arm64
           and x86_64 builds joined with lipo): papercut-VERSION-macos-universal.zip,
           and the same file as papercut-VERSION-macos-arm64.zip, the name
           the updaters of releases before it look for
  windows-arm64  on Windows: the ARM64 builds, cross-compiled
           (cmake/toolchains/windows-arm64-clang.cmake), as
           papercut-VERSION-windows-arm64.zip; skipped, saying why, when
           Visual Studio's "MSVC ARM64 build tools" (its ARM64 libraries and C
           runtime) aren't installed
  android  the universal APK (debug-signed, arm64-v8a: every version's game
           library in one app, papercut-VERSION-android-arm64.apk) and the old
           JP and EU apps' bridges (papercut-VERSION-move-from-<jp|eu>-android.apk),
           with an Android SDK
  android-x86_64  optional: the universal APK for x86-64 (Intel and AMD
           Chromebooks), papercut-VERSION-android-x86_64.apk; Dawn has no
           prebuilt package for it, so it is built from source (long)
  ios      the universal unsigned .ipa (every version's game a framework) and
           the old JP and EU apps' bridges, for sideloading (on a Mac)
  linux    the Linux x86-64 build, inside a Docker container (on a Mac or
           another machine with Docker: tools/port/linux-release.Dockerfile)
  linux-arm64  the same for Linux ARM64 (Raspberry Pi 5, Asahi Linux,
           Snapdragon Linux), in the ARM64 container: native on an Apple
           silicon Mac, emulated (slow) elsewhere
  portmaster  optional, on any machine with clang and lld: the Linux ARM64
           builds, cross-compiled against a Debian sysroot
           (cmake/toolchains/linux-arm64.cmake, tools/port/arm64_sysroot.py),
           as papercut-VERSION-portmaster.zip for handhelds
           (tools/port/portmaster_package.py, docs/HANDHELDS.md)
Windows makes desktop, windows-arm64 and android; a Mac desktop, ios, linux
and linux-arm64; Linux desktop.

For each game version (JP, US, EU) and target: a build of its own
(build-release-*, -DTTYD_NO_DISC_ASSETS=ON: the stand-ins for everything
extracted from the disc), checked to hold none of the disc's data where the
extracted data is there to check against. Desktop: one package with all
three builds behind the launcher, papercut-VERSION-<platform>.zip (Paper Cut
to start, the builds, their libraries, the C runtime on Windows, README,
LICENSE, THIRD_PARTY.txt, the fonts' OFL licences, the example mods and RecompLauncher's recomplauncher.json); phones:
one app for every version too (papercut-VERSION-android-arm64.apk, papercut-VERSION-ios-unsigned.ipa) and the
old one-version apps' bridges (papercut-VERSION-move-from-<jp|eu>-*).
SHA256SUMS.txt and notes.md beside them. Each desktop package also gets
papercut-VERSION-<platform>.manifest.json (every file's SHA-256) and, with
--delta-from OLD[,OLD...], papercut-VERSION-<platform>-from-OLD.zip: only
the files that changed since OLD, for the in-game updater's smaller download
(tools/port/update_delta.py; for hand-tested packages made elsewhere,
`update_delta.py make` makes them from the zips alone). With the IPAs, altstore-source.json:
the AltStore / SideStore source for the iOS app and the old apps' bridges (docs/UPDATES.md),
uploaded with them; --altstore-source writes it alone from --out's IPAs.

--publish TAG: the files on the GitHub release TAG (gh; in the release
workflow, GITHUB_TOKEN): a new draft with the notes, or, when the release is
there already (another runner made it), added to it with their checksums.
Nothing from the disc is ever packaged.

The pipeline seed (data/initial_pipeline_cache.db, tools/port/pipeline_cache.py):
every package carries it, so a first start builds the game's pipelines on
"Preparing graphics" and not while the player walks past a note or talks to
someone. First (--refresh-seed, the default) the test pass's latest caches
(local-docs/testpass/.cache, and each --seed-from DIR) are merged into it; then
the release stops unless it is there, at the GX configuration version this
checkout's Aurora writes, with at least --seed-min GX pipelines (4000). Each
package is checked to hold that very file. It is made on the user's own disc
and holds render states only, nothing of the disc's; it is never committed.

Code signing (docs/RELEASING.md, "Code signing"), only when the environment
has its secrets, and skipped with a line saying so when it doesn't: Windows
Authenticode on the executables and the unsigned libraries
(PAPERCUT_SIGN_PFX[_BASE64] + PAPERCUT_SIGN_PFX_PASSWORD, or
PAPERCUT_SIGN_THUMBPRINT); on a Mac a Developer ID with the hardened runtime
(PAPERCUT_MACOS_SIGN_IDENTITY, PAPERCUT_MACOS_CERT_P12_BASE64 +
PAPERCUT_MACOS_CERT_PASSWORD), then notarization and stapling
(PAPERCUT_NOTARY_KEY[_BASE64] + _KEY_ID + _ISSUER, or _APPLE_ID + _PASSWORD
+ _TEAM_ID).
"""
import argparse
import glob
import hashlib
import os
import platform
import re
import shutil
import subprocess
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_no_keys
import local_ci
import pipeline_cache
import third_party

ROOT = local_ci.ROOT
VERSIONS = {"jp": "G8MJ01", "us": "G8ME01", "eu": "G8MP01"}
TOOLCHAINS = os.path.join(ROOT, "cmake", "toolchains")


SEED = os.path.join(ROOT, "data", "initial_pipeline_cache.db")
SEED_NAME = "initial_pipeline_cache.db"
# the test pass's Aurora caches (tools/port/testpass.py: one per build and runner thread)
TESTPASS_CACHES = os.path.join(ROOT, "local-docs", "testpass", ".cache")


def refresh_seed(extra):
    """The seed with every pipeline the latest test pass (and each extra folder: map sweeps' shots) built merged in;
    rows of configuration versions this checkout's Aurora doesn't write are left out"""
    missing = [d for d in extra if not os.path.exists(d)]
    if missing:
        sys.exit(f"release: --seed-from {', '.join(missing)}: not there")
    sources = [d for d in [TESTPASS_CACHES] + list(extra) if os.path.exists(d)]
    if not sources:
        print(f"pipeline seed: no test-pass caches ({TESTPASS_CACHES}) to refresh it from: left as it is")
        return
    print("pipeline seed: refreshing from " + ", ".join(sources))
    pipeline_cache.merge(SEED, ([SEED] if os.path.isfile(SEED) else []) + sources,
                         pipeline_cache.aurora_versions(ROOT))


def require_seed(minimum):
    """The seed's SHA-256, once it is one the builds' Aurora uses; else the release stops, saying how to make one"""
    why = pipeline_cache.check(SEED, minimum, pipeline_cache.aurora_versions(ROOT))
    if why:
        sys.exit(f"release: no usable pipeline seed: {why}.\n"
                 "Without it every player builds the game's pipelines while playing (a hitch at the first paper "
                 "note, talk or room). Run the test pass on this checkout's Aurora build (tools/port/testpass.py), "
                 "then release.py again: it merges local-docs/testpass/.cache into data/initial_pipeline_cache.db "
                 "(--seed-from DIR adds a map sweep's shots; docs/RELEASING.md, \"Pipeline seed\").")
    return hashlib.sha256(open(SEED, "rb").read()).hexdigest()


def check_seed_in(path, digest):
    """The package holds the seed (the very file checked before the builds): beside the builds, in the app bundle's
    resources, or in the APK's assets, stored uncompressed there (SQLite reads it in place)"""
    with zipfile.ZipFile(path) as z:
        found = [i for i in z.infolist() if os.path.basename(i.filename) == SEED_NAME]
        for info in found:
            if hashlib.sha256(z.read(info)).hexdigest() != digest:
                sys.exit(f"release: {os.path.basename(path)}: {info.filename} is not data/{SEED_NAME} as checked")
            if path.endswith(".apk") and (info.filename != f"assets/{SEED_NAME}" or
                                          info.compress_type != zipfile.ZIP_STORED):
                sys.exit(f"release: {os.path.basename(path)}: {info.filename} must be assets/{SEED_NAME}, stored "
                         "uncompressed (port/android/app/build.gradle)")
    if not found:
        sys.exit(f"release: {os.path.basename(path)} has no {SEED_NAME}: its players would build every pipeline "
                 "while playing")
    print(f"checked {os.path.basename(path)}: the pipeline seed is in it ({', '.join(i.filename for i in found)})")


def host():
    return "windows" if os.name == "nt" else "macos" if sys.platform == "darwin" else "linux"


def arch():
    return "arm64" if platform.machine().lower() in ("arm64", "aarch64") else "x64"


def default_targets():
    return {"windows": "desktop,windows-arm64,android", "macos": "desktop,ios,linux,linux-arm64",
            "linux": "desktop"}[host()]


TARGETS = ("desktop", "windows-arm64", "android", "android-x86_64", "ios", "linux", "linux-arm64", "portmaster")


def platform_name(system=None, machine=None):
    """The example mod's lib/<platform>/ folder (TTYD_MOD_PLATFORM): this machine's, or system's and machine's
    (windows-arm64...); a Mac's is macos, whichever its processor."""
    if system is None:
        return local_ci.mod_platform()
    return "macos" if system == "macos" else f"{system}-{machine}"


def package_platform():
    """The package's platform in its name: windows-x64, macos-universal, linux-x64, linux-arm64."""
    return "macos-universal" if host() == "macos" else f"{host()}-{arch()}"


def run(cmd, retry=True, env=None):
    """cmd, which must succeed. Each command here may download (CMake's
    FetchContent, Cargo, Gradle, GitHub) and is safe to repeat, so a failure
    is retried (local_ci.RETRY_WAITS) unless retry=False."""
    env = env or local_ci.ENV
    # (Windows looks a bare command up on this process's PATH, not env's)
    cmd = [shutil.which(cmd[0], path=env.get("PATH")) or cmd[0]] + list(cmd[1:])

    def attempt():
        print("$", " ".join(cmd), flush=True)
        return subprocess.run(cmd, env=env).returncode == 0
    if not (local_ci.retrying(attempt, os.path.basename(cmd[0])) if retry else attempt()):
        sys.exit(f"release: failed: {' '.join(cmd)}")


DEPS_REPO = os.path.join(ROOT, "tools", "port", "deps_cache")


def deps_cache_root():
    """the shared dependency cache's folder ($PAPERCUT_DEPS, else ~/.papercut-deps), or None when
    PAPERCUT_NODEPCACHE is set"""
    if os.environ.get("PAPERCUT_NODEPCACHE", "") not in ("", "0"):
        return None
    return os.environ.get("PAPERCUT_DEPS") or os.path.join(os.path.expanduser("~"), ".papercut-deps")


def deps_cache_include():
    """the shared dependency cache's papercut-deps.cmake, or None when PAPERCUT_NODEPCACHE is set. This
    checkout's copy (tools/port/deps_cache) is installed there first when the cache's differs or is missing
    (the folder made if need be): an older copy there knew fewer targets (Windows on ARM, the Mac's Intel half,
    the containers, SDL3 from source), so those were downloaded on every run however full the cache was"""
    root = deps_cache_root()
    if root is None:
        return None
    os.makedirs(root, exist_ok=True)
    for name in ("papercut-deps.cmake", "populate.py"):
        mine, theirs = os.path.join(DEPS_REPO, name), os.path.join(root, name)
        with open(mine, "rb") as f:
            want = f.read()
        have = None
        if os.path.isfile(theirs):
            with open(theirs, "rb") as f:
                have = f.read()
        if have != want:
            tmp = theirs + ".new"
            with open(tmp, "wb") as f:
                f.write(want)
            os.replace(tmp, theirs)  # (a configure reading it meanwhile sees the old or the new)
            print(f"dependency cache: installed {theirs}")
    return os.path.join(root, "papercut-deps.cmake").replace("\\", "/")


def deps_cache_target(kind):
    """papercut-deps.cmake's _pcd_target for build()'s kind: the name its prebuilt packages are kept under"""
    if kind == "windows-arm64":
        return "windows-arm64"
    if kind == "macos-x86_64":
        return "macos-x86_64"
    if kind == "arm64":
        return "linux-aarch64"
    if kind == "ios":
        return "ios-arm64"
    on_arm = arch() == "arm64"
    return {"windows": "windows-arm64" if on_arm else "windows-amd64",
            "macos": "macos-arm64" if on_arm else "macos-x86_64",
            "linux": "linux-aarch64" if on_arm else "linux-x86_64"}[host()]


def deps_cache_fill(args):
    """populate.py (the checkout's copy) with args: whatever a configure had to download goes into the cache,
    so the next run takes it from there. Never fails the release: a dependency it refuses (or one this
    configure didn't fetch) is only downloaded again next time."""
    if deps_cache_root() is None:
        return
    r = subprocess.run([sys.executable, os.path.join(DEPS_REPO, "populate.py"), "--quiet", *args])
    if r.returncode != 0:
        print("dependency cache: not everything was stored (above); left to download next time")


def build(short, version_string, kind="desktop"):
    # (Windows keeps its folders' old names; the Mac's checkout is shared with
    # the Linux containers, so each build there has a folder of its own: the
    # ARM64 container's -linux-arm64, the x86-64 one's -linux as before)
    if kind == "desktop":
        suffix = "" if host() == "windows" else f"-{host()}-arm64" if (host(), arch()) == ("linux", "arm64") \
            else f"-{host()}"
    else:
        suffix = f"-{kind}"
    # ($PAPERCUT_BUILD_ROOT: the build folders elsewhere, as the Linux container's on another drive)
    out = os.path.join(os.environ.get("PAPERCUT_BUILD_ROOT") or ROOT, f"build-release-{short}{suffix}")
    args = ["cmake", "-S", ROOT, "-B", out, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release",
            f"-DTTYD_VERSION={VERSIONS[short]}", "-DTTYD_BACKEND=aurora", "-DTTYD_NO_DISC_ASSETS=ON",
            f"-DTTYD_PORT_VERSION={version_string}"]
    # ($PAPERCUT_COMPILER_LAUNCHER: ccache, say, which the Linux container sets for a shared cache)
    launcher = os.environ.get("PAPERCUT_COMPILER_LAUNCHER")
    if launcher:
        args += [f"-DCMAKE_C_COMPILER_LAUNCHER={launcher}", f"-DCMAKE_CXX_COMPILER_LAUNCHER={launcher}"]
    if kind == "arm64":
        # Linux ARM64 handhelds, cross-compiled (the pkg-config wrapper runs this Python)
        args += [f"--toolchain={os.path.join(TOOLCHAINS, 'linux-arm64.cmake')}",
                 f"-DPython3_EXECUTABLE={sys.executable}"]
    elif kind == "ios":
        # unsigned: AltStore, SideStore and Sideloadly sign it on install. The universal app's game as a framework
        # (port/ios/ios.cmake): package_ios puts the three into the US build's app
        args += [f"--toolchain={os.path.join(TOOLCHAINS, 'ios.cmake')}", "-DTTYD_IOS_CODESIGN_IDENTITY=",
                 "-DTTYD_IOS_UNIVERSAL=ON"]
    elif kind == "windows-arm64":
        # Windows on ARM, cross-compiled (Dawn, SDL3 and nod as their windows-arm64 packages)
        args.append(f"--toolchain={os.path.join(TOOLCHAINS, 'windows-arm64-clang.cmake')}")
    elif host() == "windows":
        args.append(f"--toolchain={os.path.join(TOOLCHAINS, 'windows-clang.cmake')}")
    elif host() == "macos":
        # one architecture per build, joined into a universal app (package_desktop, lipo). nod as its prebuilt
        # package for both (Aurora's "auto" builds nod with Rust for x86_64, which needs Rust's x86_64 target);
        # Dawn has darwin-arm64 and darwin-x86_64 packages
        args += [f"-DCMAKE_OSX_ARCHITECTURES={'x86_64' if kind == 'macos-x86_64' else 'arm64'}",
                 "-DAURORA_NOD_PROVIDER=package"]
    elif host() == "linux":
        # (the C++ runtime linked in: the packages ask only for 22.04's glibc,
        # which tools/port/linux_packages.py checks)
        args += [f"--toolchain={os.path.join(TOOLCHAINS, 'linux-clang.cmake')}", "-DTTYD_STATIC_CXX_RUNTIME=ON"]
        if arch() == "arm64":
            # nod's prebuilt linux-aarch64 package (Aurora's "auto" would build it with Rust, which the
            # container doesn't have); Dawn's linux-aarch64 one is auto's already
            args.append("-DAURORA_NOD_PROVIDER=package")
    # the shared dependency cache (tools/port/deps_cache): the FetchContent sources and prebuilt Dawn, SDL3 and
    # nod it holds for this target, so a release run (PortMaster's three cross builds included) downloads none
    # of them again; a pin the cache hasn't is downloaded this once and stored after the configure (below)
    deps = deps_cache_include()
    if deps:
        args.append(f"-DCMAKE_PROJECT_TOP_LEVEL_INCLUDES={deps}")
    # --fresh: a new cache each time, so an option set by hand in an earlier configure (a dev switch) never
    # reaches a release; the folder's top-level libraries and programs go too, so the build makes again
    # exactly the ones this configuration has (the package takes every *.dll / *.so* there: one left from an
    # earlier configuration, a dependency since linked statically, was zipped)
    run(args[:1] + ["--fresh"] + args[1:])
    if deps:
        deps_cache_fill(["--deps", os.path.join(out, "_deps"), "--aurora", os.path.join(ROOT, "extern", "aurora"),
                         "--target", deps_cache_target(kind)])
    for pattern in ("*.dll", "*.exe", "*.so", "*.so.*", "ttyd-jp", "ttyd-us", "ttyd-eu"):
        for stale in glob.glob(os.path.join(out, pattern)):
            if os.path.isfile(stale):
                os.remove(stale)
    targets = (["ttyd", "ttyd_app"] if short == "us" else ["ttyd"]) if kind == "ios" else \
        ["ttyd"] if kind == "arm64" else ["ttyd", "hello-native"]
    if (kind == "desktop" and host() == "windows" or kind == "windows-arm64") and short == "us":
        targets.append("papercut")  # Paper Cut.exe, what the player starts
    run(["ninja", "-C", out, *targets])
    return out


# --- code signing (docs/RELEASING.md, "Code signing"): only with its secrets
# in the environment; without them each step says so and the build goes on
# as before (unsigned on Windows, signed ad hoc on the Mac)

def env(name):
    value = os.environ.get(name, "").strip()
    return value or None


# decoded secrets written to disk, and this run's keychain: removed by cleanup_secrets whatever happens
# (main's finally: a failed signtool, notarization or build exits in between, and they stayed in dist/)
SECRETS = []
KEYCHAINS = []


def secret_file(dist, name, b64_var, path_var):
    """A secret file: $path_var's path, or $b64_var's base64 written to dist
    (removed by cleanup_secrets at the end). None without either."""
    if env(path_var):
        return env(path_var)
    if env(b64_var):
        import base64
        path = os.path.join(dist, f"_{name}")
        SECRETS.append(path)
        open(path, "wb").write(base64.b64decode(env(b64_var)))
        return path
    return None


def cleanup_secrets():
    for path in SECRETS:
        try:
            os.remove(path)
        except OSError:
            pass
    for keychain in KEYCHAINS:  # (deleting it also takes it off the search list)
        subprocess.run(["security", "delete-keychain", keychain], capture_output=True)
    SECRETS.clear()
    KEYCHAINS.clear()


def windows_signing(dist):
    """signtool's arguments for Authenticode, or None: a code-signing
    certificate as a .pfx (PAPERCUT_SIGN_PFX, a path, or PAPERCUT_SIGN_PFX_BASE64)
    with PAPERCUT_SIGN_PFX_PASSWORD; or one in the certificate store by its
    SHA-1 thumbprint (PAPERCUT_SIGN_THUMBPRINT: a hardware token's, as EV and
    since 2023 all OV certificates come). PAPERCUT_SIGN_TIMESTAMP: the RFC 3161
    timestamp server (DigiCert's by default)."""
    stamp = env("PAPERCUT_SIGN_TIMESTAMP") or "http://timestamp.digicert.com"
    common = ["/fd", "SHA256", "/tr", stamp, "/td", "SHA256", "/d", "Paper Cut",
              "/du", "https://github.com/LLCOOLT/paper-cut"]
    if env("PAPERCUT_SIGN_THUMBPRINT"):
        return ["sign", "/sha1", env("PAPERCUT_SIGN_THUMBPRINT"), *common]
    pfx = secret_file(dist, "sign.pfx", "PAPERCUT_SIGN_PFX_BASE64", "PAPERCUT_SIGN_PFX")
    if pfx:
        args = ["sign", "/f", pfx, *common]
        if env("PAPERCUT_SIGN_PFX_PASSWORD"):
            args[3:3] = ["/p", env("PAPERCUT_SIGN_PFX_PASSWORD")]
        return args
    return None


def signtool():
    if env("PAPERCUT_SIGNTOOL"):
        return env("PAPERCUT_SIGNTOOL")
    found = sorted(glob.glob(r"C:\Program Files (x86)\Windows Kits\10\bin\10.*\x64\signtool.exe"))
    return found[-1] if found else shutil.which("signtool")


def sign_windows(paths, dist):
    """Authenticode on Paper Cut's own executables and libraries, before
    they're zipped (and the zip's checksum taken)."""
    args = windows_signing(dist)
    if args is None:
        print("(no Windows signing certificate in the environment: the executables stay unsigned)")
        return False
    tool = signtool()
    if tool is None:
        sys.exit("release: a signing certificate is set but there's no signtool (the Windows SDK)")
    # (the password isn't echoed: run() prints the command)
    shown = ["***" if i > 0 and args[i - 1] == "/p" else a for i, a in enumerate(args)]
    print("$", tool, " ".join(shown), f"<{len(paths)} files>", flush=True)
    if subprocess.run([tool, *args, *paths], env=local_ci.ENV).returncode != 0:
        sys.exit("release: signtool failed")
    run([tool, "verify", "/pa", *paths], retry=False)
    return True


MAC_ENTITLEMENTS = """<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <!-- code mods: players' own libraries, not signed by this team (docs/MODDING.md) -->
    <key>com.apple.security.cs.disable-library-validation</key>
    <true/>
</dict>
</plist>
"""


def macos_identity():
    """The Developer ID Application identity (PAPERCUT_MACOS_SIGN_IDENTITY,
    e.g. "Developer ID Application: Name (TEAMID)"), its certificate in the
    keychain already or imported from PAPERCUT_MACOS_CERT_P12_BASE64 with
    PAPERCUT_MACOS_CERT_PASSWORD into a keychain of this run's own."""
    identity = env("PAPERCUT_MACOS_SIGN_IDENTITY")
    if identity and env("PAPERCUT_MACOS_CERT_P12_BASE64"):
        import base64
        import secrets
        keychain = os.path.join(os.path.expanduser("~"), "Library", "Keychains", "papercut-release.keychain-db")
        p12 = os.path.join(ROOT, "dist", "_cert.p12")
        os.makedirs(os.path.dirname(p12), exist_ok=True)
        SECRETS.append(p12)
        password = secrets.token_hex(16)
        subprocess.run(["security", "delete-keychain", keychain], capture_output=True)
        KEYCHAINS.append(keychain)  # (deleted at the end, whatever happens: main's cleanup)
        try:
            open(p12, "wb").write(base64.b64decode(env("PAPERCUT_MACOS_CERT_P12_BASE64")))
            run(["security", "create-keychain", "-p", password, keychain], retry=False)
            run(["security", "set-keychain-settings", "-lut", "3600", keychain], retry=False)
            run(["security", "unlock-keychain", "-p", password, keychain], retry=False)
            r = subprocess.run(["security", "import", p12, "-k", keychain, "-P",
                                env("PAPERCUT_MACOS_CERT_PASSWORD") or "", "-T", "/usr/bin/codesign"])
        finally:
            if os.path.exists(p12):
                os.remove(p12)
        if r.returncode != 0:
            sys.exit("release: the signing certificate couldn't be imported")
        run(["security", "set-key-partition-list", "-S", "apple-tool:,apple:", "-s", "-k", password, keychain],
            retry=False)
        listed = subprocess.run(["security", "list-keychains", "-d", "user"], capture_output=True, text=True).stdout
        run(["security", "list-keychains", "-d", "user", "-s", keychain,
             *[k.strip().strip('"') for k in listed.split()]], retry=False)
    return identity


def notary_args(dist):
    """notarytool's credentials, or None: an App Store Connect API key
    (PAPERCUT_NOTARY_KEY_ID, PAPERCUT_NOTARY_ISSUER, the .p8 as
    PAPERCUT_NOTARY_KEY or PAPERCUT_NOTARY_KEY_BASE64), or an Apple ID with an
    app-specific password (PAPERCUT_NOTARY_APPLE_ID, PAPERCUT_NOTARY_PASSWORD,
    PAPERCUT_NOTARY_TEAM_ID)."""
    key = secret_file(dist, "notary.p8", "PAPERCUT_NOTARY_KEY_BASE64", "PAPERCUT_NOTARY_KEY")
    if key and env("PAPERCUT_NOTARY_KEY_ID") and env("PAPERCUT_NOTARY_ISSUER"):
        return ["--key", key, "--key-id", env("PAPERCUT_NOTARY_KEY_ID"), "--issuer", env("PAPERCUT_NOTARY_ISSUER")]
    if env("PAPERCUT_NOTARY_APPLE_ID") and env("PAPERCUT_NOTARY_PASSWORD") and env("PAPERCUT_NOTARY_TEAM_ID"):
        return ["--apple-id", env("PAPERCUT_NOTARY_APPLE_ID"), "--password", env("PAPERCUT_NOTARY_PASSWORD"),
                "--team-id", env("PAPERCUT_NOTARY_TEAM_ID")]
    return None


def sign_macos(app, dist):
    """The app signed: with a Developer ID (hardened runtime, a secure
    timestamp), then notarized and stapled when notarytool's credentials are
    there too; otherwise ad hoc, as before. True when notarized."""
    identity = macos_identity()
    if identity is None:
        print("(no Developer ID in the environment: the app is signed ad hoc, not notarized)")
        run(["codesign", "--force", "--deep", "--sign", "-", app])
        return False
    ent = os.path.join(dist, "_entitlements.plist")
    open(ent, "w", encoding="utf-8").write(MAC_ENTITLEMENTS)
    # inside out: the libraries and the other builds' executables, then the bundle
    inner = [p for p in glob.glob(os.path.join(app, "Contents", "**", "*"), recursive=True)
             if os.path.isfile(p) and not os.path.islink(p) and
             (p.endswith((".dylib", ".so")) or os.path.dirname(p).endswith(os.path.join("Contents", "MacOS")))]
    for path in sorted(inner, key=len, reverse=True):
        run(["codesign", "--force", "--timestamp", "--options", "runtime", "--entitlements", ent,
             "--sign", identity, path], retry=False)
    run(["codesign", "--force", "--timestamp", "--options", "runtime", "--entitlements", ent,
         "--sign", identity, app], retry=False)
    run(["codesign", "--verify", "--deep", "--strict", "--verbose=2", app], retry=False)
    os.remove(ent)
    creds = notary_args(dist)
    if creds is None:
        print("(no notarization credentials in the environment: signed with the Developer ID, not notarized)")
        return False
    upload = os.path.join(dist, "_notarize.zip")
    run(["ditto", "-c", "-k", "--keepParent", app, upload], retry=False)
    # (the credentials aren't echoed)
    print("$ xcrun notarytool submit", os.path.basename(upload), "--wait <credentials>", flush=True)
    result = {}

    def attempt():
        import json
        r = subprocess.run(["xcrun", "notarytool", "submit", upload, "--wait", "--output-format", "json", *creds],
                           capture_output=True, text=True, env=local_ci.ENV)
        try:
            result.update(json.loads(r.stdout))
        except ValueError:
            print(r.stdout, r.stderr)
            return False  # (no answer: a network failure, tried again)
        return True
    local_ci.retrying(attempt, "notarytool")
    if result.get("status") != "Accepted":
        sys.exit(f"release: notarization: {result.get('status', 'no answer')} "
                 f"(xcrun notarytool log {result.get('id', '<id>')} says why)")
    os.remove(upload)
    run(["xcrun", "stapler", "staple", app])
    run(["spctl", "--assess", "--type", "execute", "--verbose", app], retry=False)
    return True


# --publish (set by main): a package that can't be checked for the disc's bytes, or a Linux package not made, stops it
PUBLISHING = [False]


def asset_bytes(version):
    """Byte strings from the disc's assets, to look for in a release build: from the disc's own main.dol
    (orig/<version>/sys/main.dol, read as tools/port/extract_assets.py does: any runner with the disc
    linked can check, the decomp build or not), else the decomp build's includes (build/<version>). Several
    runs of varied bytes from each (start, middle, end: blank areas would match anything). [] without
    either."""
    import extract_assets
    blobs = extract_assets.disc_assets(version) or {}
    if not blobs:
        for inc in glob.glob(os.path.join(ROOT, "build", version, "include", "assets", "*.inc")):
            nums = re.findall(r"0x([0-9A-Fa-f]{2})\b", open(inc, encoding="utf-8", errors="replace").read())
            blobs[os.path.basename(inc)] = bytes(int(n, 16) for n in nums)
    found = []
    for name, data in sorted(blobs.items()):
        for start in (len(data) // 8, len(data) // 2, len(data) * 3 // 4):
            for at in range(start, len(data) - 32, 16):
                chunk = data[at:at + 32]
                if len(set(chunk)) > 12:
                    found.append((os.path.basename(name), chunk))
                    break
    return found


def check_no_disc_data(paths, version):
    """Every file given (a package's programs and libraries) holds none of the disc's bytes"""
    probes = asset_bytes(version)
    if not probes:
        if PUBLISHING[0]:
            sys.exit(f"release: nothing of the {version} disc here (orig/{version}/sys/main.dol) to check the "
                     f"package against: link the data (tools/port/ci_link_data.py) before publishing")
        print(f"(no {version} disc data here to check against: the build used stand-ins anyway)")
        return
    for path in paths:
        blob = open(path, "rb").read()
        for name, chunk in probes:
            if chunk in blob:
                sys.exit(f"release: {os.path.basename(path)} contains bytes of the disc's {name}: not releasable")
    names = sorted({n for n, _ in probes})
    print(f"checked {len(paths)} file(s): no bytes of the disc's {', '.join(names)} ({len(probes)} probes)")


def check_package(path):
    """Every file inside a package (.zip, .apk, .ipa) holds none of any version's disc bytes: the package as
    uploaded, whichever runner or container made it (the Linux zip from the Mac's container, the Mac's app)"""
    probes = [(v, n, c) for v in VERSIONS.values() for n, c in asset_bytes(v)]
    have = {v for v, _, _ in probes}
    lacking = [v for v in VERSIONS.values() if v not in have]
    if lacking and PUBLISHING[0]:
        sys.exit(f"release: no disc data for {', '.join(lacking)} here (orig/<id>/sys/main.dol) to check "
                 f"{os.path.basename(path)} against: link it (tools/port/ci_link_data.py) before publishing")
    if not probes:
        print(f"(no disc data here to check {os.path.basename(path)} against)")
    count = 0
    with zipfile.ZipFile(path) as z:
        for info in z.infolist():
            if info.is_dir():
                continue
            blob = z.read(info)
            count += 1
            for v, name, chunk in probes:
                if chunk in blob:
                    sys.exit(f"release: {os.path.basename(path)}: {info.filename} contains bytes of the {v} disc's "
                             f"{name}: not releasable")
            # and no console keys (nod's Wii common keys: cmake/NodNoKeys.cmake zeroes them; tools/port/check_no_keys.py)
            keys = check_no_keys.check_blob(f"{os.path.basename(path)}: {info.filename}", blob)
            if keys:
                sys.exit("release: console keys found, not releasable: " + "; ".join(keys))
    if probes:
        print(f"checked {os.path.basename(path)}: {count} files, no bytes of the {', '.join(sorted(have))} discs")
    print(f"checked {os.path.basename(path)}: {count} files, no console keys")


def binaries(folder):
    """The programs and libraries in a folder, to check (an app bundle's, a stage's)"""
    out = []
    for p in glob.glob(os.path.join(folder, "**", "*"), recursive=True):
        if os.path.isfile(p) and not os.path.islink(p) and (
                p.endswith((".dll", ".exe", ".so", ".dylib")) or ".so." in os.path.basename(p) or
                os.path.basename(os.path.dirname(p)) == "MacOS" or os.access(p, os.X_OK) and os.name != "nt"):
            out.append(p)
    return out


def tracked_files(folder):
    """The files git tracks under folder (relative to ROOT, with /), as they are in the checkout"""
    r = subprocess.run(["git", "-C", ROOT, "ls-files", "-z", "--", folder], capture_output=True)
    if r.returncode != 0:
        sys.exit(f"release: git ls-files {folder} failed: {r.stderr.decode(errors='replace').strip()}")
    return sorted(p for p in r.stdout.decode("utf-8").split("\0") if p and os.path.isfile(os.path.join(ROOT, p)))


def visual_studios():
    """Every Visual Studio or Build Tools folder: in either Program Files (as the toolchain finds MSVC,
    cmake/toolchains/windows-clang.cmake), and vswhere's"""
    found = []
    for pf in (os.environ.get("ProgramFiles(x86)"), os.environ.get("ProgramFiles")):
        if pf:
            found += glob.glob(os.path.join(pf, "Microsoft Visual Studio", "*", "*"))
    vswhere = os.path.join(os.environ.get("ProgramFiles(x86)") or r"C:\Program Files (x86)", "Microsoft Visual Studio",
                           "Installer", "vswhere.exe")
    if os.path.exists(vswhere):
        r = subprocess.run([vswhere, "-all", "-products", "*", "-property", "installationPath"],
                           capture_output=True, text=True)
        found += [p.strip() for p in r.stdout.splitlines() if p.strip()]
    return list(dict.fromkeys(os.path.normpath(p) for p in found))


def windows_arm64_missing():
    """Why the ARM64 Windows builds can't be made here, or None: they need Visual Studio's "MSVC v143 - VS 2022
    C++ ARM64/ARM64EC build tools" component (the newest MSVC's lib/arm64, which the toolchain links against,
    and the ARM64 C runtime to ship) and the Windows SDK's ARM64 libraries."""
    if host() != "windows":
        return "not on Windows"
    if arch() == "arm64":
        return "this is an ARM64 PC: its desktop package is the windows-arm64 one"

    def number(path):
        return tuple(int(n) for n in re.findall(r"\d+", os.path.basename(path)))
    msvcs = [d for vs in visual_studios() for d in glob.glob(os.path.join(vs, "VC", "Tools", "MSVC", "*"))]
    if not msvcs:
        return "no Visual Studio or Build Tools (MSVC) found"
    # (the toolchain takes the newest MSVC on disk: its ARM64 libraries are the ones that count)
    newest = max(msvcs, key=number)
    if not os.path.isfile(os.path.join(newest, "lib", "arm64", "msvcrt.lib")):
        return (f"MSVC {os.path.basename(newest)} has no ARM64 libraries (lib\\arm64\\msvcrt.lib): install the "
                f"Visual Studio Installer component \"MSVC v143 - VS 2022 C++ ARM64/ARM64EC build tools\"")
    if not glob.glob(os.path.join(os.environ.get("ProgramFiles(x86)") or r"C:\Program Files (x86)", "Windows Kits",
                                  "10", "Lib", "10.*", "um", "arm64", "kernel32.lib")):
        return "the Windows SDK has no ARM64 libraries (Lib\\10.*\\um\\arm64): add them in the Visual Studio Installer"
    if not crt_folders("arm64"):
        return ("no ARM64 Visual C++ runtime to ship (VC\\Redist\\MSVC\\14.*\\arm64\\Microsoft.VC14x.CRT): it comes "
                "with the same \"C++ ARM64/ARM64EC build tools\" component")
    return None


def crt_folders(machine):
    """The Visual C++ runtimes' folders for machine (x64, arm64): Microsoft.VC14x.CRT with its DLLs"""
    roots = []
    if env("PAPERCUT_VC_REDIST"):
        roots.append(env("PAPERCUT_VC_REDIST"))
    roots += [os.path.join(vs, "VC", "Redist", "MSVC") for vs in visual_studios()]
    found = [d for root in dict.fromkeys(roots)
             for d in glob.glob(os.path.join(root, "14.*", machine, "Microsoft.VC14*.CRT"))]
    return [d for d in found if glob.glob(os.path.join(d, "vcruntime140*.dll"))]


def c_runtime(machine=None):
    """The newest Visual C++ runtime's DLLs to ship beside the builds (Microsoft.VC14x.CRT), for machine (x64 or
    arm64; this one's by default): from any Visual Studio or Build Tools edition and version
    (visual_studios); $PAPERCUT_VC_REDIST, a ...\\VC\\Redist\\MSVC folder, over all of them. Stops the release
    when none is found: a zip without it fails to start."""
    machine = machine or ("arm64" if arch() == "arm64" else "x64")

    def version(path):  # (14.44.35112 and so on: by number, not by text)
        return tuple(int(n) for n in re.findall(r"\d+", os.path.basename(os.path.dirname(os.path.dirname(path)))))
    found = crt_folders(machine)
    if not found:
        sys.exit(f"release: no Visual C++ runtime ({machine}, Microsoft.VC14x.CRT) in any Visual Studio's "
                 f"VC\\Redist\\MSVC (or $PAPERCUT_VC_REDIST): the package would not start without the "
                 f"VC++ redistributable")
    crt = max(found, key=version)
    print("the C runtime from", crt)
    return sorted(glob.glob(os.path.join(crt, "*.dll")))


MACHO = (b"\xcf\xfa\xed\xfe", b"\xca\xfe\xba\xbe")  # (a 64-bit Mach-O, little-endian; a universal one)


def is_macho(path):
    if os.path.islink(path) or not os.path.isfile(path):
        return False
    with open(path, "rb") as f:
        return f.read(4) in MACHO


def lipo_into(arm, intel, out):
    """out: one universal Mach-O of arm's arm64 and intel's x86_64"""
    run(["lipo", "-create", arm, intel, "-output", out], retry=False)
    run(["lipo", out, "-verify_arch", "arm64", "x86_64"], retry=False)


def universal_app(arm_app, intel_app):
    """arm_app made universal in place: each Mach-O in it (the executables, any dylib or REL module) joined
    with the same file of the x86_64 build's app. A Mach-O that only one of the two has stops the release
    (the app would not run on the other kind of Mac)."""
    def machos(app):
        return {os.path.relpath(os.path.join(base, n), app)
                for base, _dirs, names in os.walk(app) for n in names if is_macho(os.path.join(base, n))}
    arm, intel = machos(arm_app), machos(intel_app)
    if arm != intel:
        sys.exit(f"release: the arm64 and x86_64 apps differ in their programs and libraries: "
                 f"{', '.join(sorted(arm ^ intel))}")
    for rel in sorted(arm):
        path = os.path.join(arm_app, rel)
        merged = path + ".universal"
        lipo_into(path, os.path.join(intel_app, rel), merged)
        shutil.copymode(path, merged)
        os.replace(merged, path)
    print(f"universal: {len(arm)} programs and libraries (arm64 + x86_64)")


def package_desktop(outs, version_string, dist, machine=None, intel_outs=None):
    """One package with every version's build (outs: short -> build folder):
    the player starts Paper Cut, which shows the launcher of the US build;
    a disc of another version starts that version's build beside it
    (port/settings/launcher_ui.cpp). The builds keep their names (ttyd-jp,
    ttyd-us, ttyd-eu): code mods are linked against them. machine: another
    processor's builds than this machine's (arm64: Windows on ARM). On a Mac,
    intel_outs: the x86_64 builds, joined with outs' arm64 ones into one
    universal app (lipo)."""
    machine = machine or arch()
    plat = platform_name(host(), machine) if machine != arch() else platform_name()
    name = f"papercut-{version_string}-{package_platform() if machine == arch() else f'{host()}-{machine}'}"
    us = outs["us"]
    files = []  # (source, path in the package); a source folder is copied whole
    notarized = False
    if host() == "windows":
        files.append((os.path.join(us, "Paper Cut.exe"), "Paper Cut.exe"))
        for short, out in outs.items():
            exe = os.path.join(out, f"ttyd-{short}.exe")
            check_no_disc_data([exe], VERSIONS[short])
            files.append((exe, f"ttyd-{short}.exe"))
        # the libraries: the same set in every build (the US build's)
        files += [(p, os.path.basename(p)) for p in sorted(glob.glob(os.path.join(us, "*.dll")))]
        # the app-local C runtime: no separate VC++ redistributable install needed (the builds use the DLL
        # runtime, so without it the zip doesn't start on a PC that lacks the redistributable)
        files += [(p, os.path.basename(p)) for p in c_runtime(machine)]
    elif host() == "macos":
        # one app: the US build's bundle as cmake --install leaves it (its
        # non-system libraries copied in), the other builds' executables
        # beside its own in Contents/MacOS, then signed again (sign_macos: with
        # a Developer ID and notarized when the environment has them, else ad
        # hoc: Open Anyway once). With the x86_64 builds, the same app made of
        # those, and each of its programs and libraries joined (universal_app)
        def make_app(builds, where):
            stages = {}
            for short, out in builds.items():
                stage = os.path.join(out, "stage")
                shutil.rmtree(stage, ignore_errors=True)
                run(["cmake", "--install", out, "--prefix", stage])
                stages[short] = os.path.join(stage, f"ttyd-{short}.app")
                check_no_disc_data([os.path.join(stages[short], "Contents", "MacOS", f"ttyd-{short}")],
                                   VERSIONS[short])
            made = os.path.join(dist, where, "Paper Cut.app")
            shutil.rmtree(os.path.dirname(made), ignore_errors=True)
            shutil.copytree(stages["us"], made, symlinks=True)
            for short in builds:
                if short != "us":
                    shutil.copy2(os.path.join(stages[short], "Contents", "MacOS", f"ttyd-{short}"),
                                 os.path.join(made, "Contents", "MacOS", f"ttyd-{short}"))
            return made
        app = make_app(outs, "_app")
        if intel_outs:
            intel_app = make_app(intel_outs, "_app_x86_64")
            universal_app(app, intel_app)
            shutil.rmtree(os.path.dirname(intel_app), ignore_errors=True)
        notarized = sign_macos(app, dist)  # (ad hoc without a Developer ID in the environment)
        files.append((app, "Paper Cut.app"))
    else:
        for short, out in outs.items():
            exe = os.path.join(out, f"ttyd-{short}")
            check_no_disc_data([exe], VERSIONS[short])
            files.append((exe, f"ttyd-{short}"))
        files += [(p, os.path.basename(p)) for p in sorted(glob.glob(os.path.join(us, "*.so*")))]
        files.append((os.path.join(ROOT, "port", "assets", "icon", "papercut-256.png"), "papercut.png"))
    if host() != "macos":
        # Aurora's pipeline seed, beside the executables where Aurora reads it (CMakeLists.txt copies
        # data/initial_pipeline_cache.db there when the checkout has it; the Mac's app has it in Resources).
        # require_seed has checked it before the builds; check_seed_in checks the zip holds it. The Linux
        # AppImage and Flatpak unpack the whole zip, so they carry it too.
        seed = os.path.join(us, SEED_NAME)
        if os.path.exists(SEED) and not os.path.exists(seed):
            sys.exit("release: data/initial_pipeline_cache.db wasn't copied beside the US build")
        if os.path.exists(seed):
            check_no_disc_data([seed], VERSIONS["us"])
            files.append((seed, SEED_NAME))
    # the third-party notices: every component the builds embed and link, with
    # its licence text (tools/port/third_party.py), and the font's licence
    notices = os.path.join(dist, f"_{name}_THIRD_PARTY.txt")
    open(notices, "w", encoding="utf-8", newline="\n").write(third_party.text(us))
    # RecompLauncher's profile (recomplauncher.json: the disc it asks for, how it starts the game, where the saves
    # and settings are), at the package's top beside the program as its guide asks; the Linux AppImage carries it
    # at its root too (tools/port/linux_packages.py)
    files.append((os.path.join(ROOT, "recomplauncher.json"), "recomplauncher.json"))
    files += [(os.path.join(ROOT, "README.md"), "README.md"), (os.path.join(ROOT, "LICENSE"), "LICENSE.txt"),
              (notices, "THIRD_PARTY.txt"), (os.path.join(ROOT, "port", "assets", "fonts", "OFL.txt"), "OFL.txt"),
              (os.path.join(ROOT, "port", "assets", "fonts", "OFL-AtkinsonHyperlegible.txt"),
               "OFL-AtkinsonHyperlegible.txt"),
              (os.path.join(ROOT, "port", "assets", "fonts", "OFL-NotoSans.txt"), "OFL-NotoSans.txt"),
              (os.path.join(ROOT, "port", "assets", "fonts", "OFL-NotoSansCJK.txt"), "OFL-NotoSansCJK.txt"),
              (os.path.join(ROOT, "docs", "MODDING.md"), "docs/MODDING.md"),
              (os.path.join(ROOT, "docs", "LUA_MODDING.md"), "docs/LUA_MODDING.md"),
              (os.path.join(ROOT, "docs", "MOD_SDK.md"), "docs/MOD_SDK.md")]
    # (the checkout's own files only: a local build or notes left untracked in examples/mods is not shipped)
    for rel in tracked_files("examples/mods"):
        files.append((os.path.join(ROOT, rel), rel))
    # the mod SDK (docs/MOD_SDK.md): header, CMake module, template and build scripts, as mod_sdk/
    for rel in tracked_files("tools/mod_sdk"):
        files.append((os.path.join(ROOT, rel), "mod_sdk/" + rel[len("tools/mod_sdk/"):]))
    # the example code mod: on the stable mod API, one library for every version (lib/<platform>/,
    # port/mods/mods.cpp), the first version's
    def mod_lib(out):
        return next((p for p in sorted(glob.glob(os.path.join(out, "mods", "hello-native.*")))
                     if os.path.splitext(p)[1] in (".dll", ".so", ".dylib")), None)
    merged_libs = []
    for short, out in outs.items():
        lib = mod_lib(out)
        if lib is None:
            continue
        arc = f"examples/mods/hello-native/lib/{plat}/{os.path.basename(lib)}"
        if intel_outs:
            # (universal, as the app is: the x86_64 build's library joined in)
            intel_lib = mod_lib(intel_outs[short])
            if intel_lib is None:
                sys.exit(f"release: the x86_64 {short} build has no hello-native library")
            merged = os.path.join(dist, f"_{short}_{os.path.basename(lib)}")
            lipo_into(lib, intel_lib, merged)
            merged_libs.append(merged)
            lib = merged
        files.append((lib, arc))
        break  # (one is enough)
    if host() == "windows":
        # Authenticode, with a certificate in the environment: the executables, and the
        # libraries no one signed yet (Microsoft's keep their own signature)
        if windows_signing(dist) is not None and signtool() is not None:
            def unsigned(path):
                return subprocess.run([signtool(), "verify", "/pa", "/q", path], capture_output=True).returncode != 0
            sign_windows([src for src, _ in files if src.endswith(".exe") or (src.endswith(".dll") and unsigned(src))],
                         dist)
        else:
            sign_windows([], dist)  # (says why not)
    zpath = os.path.join(dist, name + ".zip")
    if host() == "macos":
        # ditto keeps the bundle's symlinks, permissions and signature (its
        # files, not extended attributes: without them, no __MACOSX/ beside)
        tree = os.path.join(dist, "_" + name, name)
        shutil.rmtree(os.path.dirname(tree), ignore_errors=True)
        for src, arc in files:
            dst = os.path.join(tree, arc)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            if os.path.isdir(src):
                shutil.copytree(src, dst, symlinks=True)
            else:
                shutil.copy2(src, dst)
        open(os.path.join(tree, "HOW TO PLAY.txt"), "w", encoding="utf-8").write(how_to_play(notarized))
        run(["ditto", "-c", "-k", "--norsrc", "--noextattr", "--noqtn", "--keepParent", tree, zpath])
        shutil.rmtree(os.path.dirname(tree))
        shutil.rmtree(os.path.dirname(app), ignore_errors=True)
    else:
        with zipfile.ZipFile(zpath, "w", zipfile.ZIP_DEFLATED) as z:
            for src, arc in files:
                z.write(src, f"{name}/{arc}")  # (keeps the file's mode: the Linux executables stay ones)
            info = zipfile.ZipInfo(f"{name}/HOW TO PLAY.txt")
            info.compress_type, info.external_attr = zipfile.ZIP_DEFLATED, 0o644 << 16  # (rw-r--r--)
            z.writestr(info, how_to_play(notarized))
            if host() == "linux":
                # what the player starts: the US build, whose launcher starts the disc's version
                info = zipfile.ZipInfo(f"{name}/papercut")
                info.compress_type, info.external_attr = zipfile.ZIP_DEFLATED, 0o755 << 16  # (rwxr-xr-x)
                z.writestr(info, '#!/bin/sh\n# Paper Cut: the launcher (the US build), which starts the disc\'s '
                                 'version\nexec "$(dirname "$0")/ttyd-us" "$@"\n')
    os.remove(notices)
    for merged in merged_libs:
        os.remove(merged)
    print("wrote", zpath)
    return zpath


def how_to_play(notarized=False):
    start = {"windows": "Paper Cut.exe (if Windows says \"Windows protected your PC\":\nMore info > Run anyway)",
             "macos": "Paper Cut.app" if notarized else "Paper Cut.app (the first time macOS blocks it: System Settings >\n"
                      "Privacy & Security > Open Anyway; before macOS 15, right-click > Open)",
             "linux": "papercut"}[host()]
    user = {"windows": "%APPDATA%\\ttyd",
            "macos": "~/Library/Application Support/ttyd",
            "linux": "~/.local/share/ttyd (start_linux.txt there says how far a start got)"}[host()]
    return f"""Paper Cut: Paper Mario: The Thousand-Year Door, native

This package holds no game data. You need your own copy of the game: a disc
image of the Japanese, US or European release (.iso, .rvz, .gcm, .ciso, .gcz,
.wia, ...).

Start {start}. Add your disc image on the Play tab; Paper Cut names
its version and plays it with that version's build (ttyd-jp, ttyd-us or
ttyd-eu, all in this package). The list remembers your discs.
F1 (or a controller's Back/Select) opens the settings page in the game.

Keys (change them in Settings > Controls):
  Move        W A S D or the arrow keys
  A           Space
  B           E
  X / Y       R / F
  Z           Q
  L / R       1 / 3
  Start       Enter
  Settings    F1
A controller works as soon as it is plugged in.

If it crashes or won't start: the next start offers to copy the crash
report, last_crash.txt, in your user folder:
  {user}
Settings > General > Updates and help > Report a problem gathers it all.

Help: https://discord.gg/qkSQuRPzcQ
Bugs: https://github.com/LLCOOLT/paper-cut/issues

Mods go in the mods folder (Settings > Games and mods > Mods); the
examples/ folder here has some to try: data and code mods (docs/MODDING.md)
and Lua mods (docs/LUA_MODDING.md).
"""


ANDROID_ABIS = {"arm64-v8a": "arm64", "x86_64": "x86_64"}  # (Gradle's ABI: the APK's name)
ANDROID = os.path.join(ROOT, "port", "android")


def android_apk(module, variant):
    """the APK Gradle wrote for module's variant ("release", "jpRelease"...)"""
    flavor = variant[:-len("Release")] if variant != "release" else ""
    found = sorted(glob.glob(os.path.join(ANDROID, module, "build", "outputs", "apk", *( [flavor] if flavor else []),
                                          "release", "*.apk")))
    if not found:
        sys.exit(f"release: no APK from :{module}:assemble{variant[0].upper() + variant[1:]}")
    return found[0]


def is_bridge(path):
    """a bridge package (an old app's move to the universal one), or an old app's updater name for one"""
    name = os.path.basename(path)
    return "-move-from-" in name or bool(re.search(r"-(jp|eu)-android-[a-z0-9_]+\.apk$", name)) or \
        bool(re.search(r"-(jp|eu)-ios-unsigned\.ipa$", name))


def check_universal_apk(path, abi):
    """The universal APK: every version's game library, compressed (the download) and checked for disc bytes as
    the desktop builds are, and the small libraries beside them in lib/<abi>/, but no libmain.so there"""
    with zipfile.ZipFile(path) as z:
        names = z.namelist()
        game = {f"lib/{abi}/libmain.so"} | {f"lib/{abi}/libmain_{v}.so" for v in ("jp", "us", "eu")}
        if any(n in game for n in names):  # (libmain_hook.so is the GPU driver's hook, not a game library)
            sys.exit(f"release: {os.path.basename(path)} has a game library in lib/{abi}/ (they go in assets/native)")
        for short, version in VERSIONS.items():
            entry = f"assets/native/{abi}/libmain_{short}.lib"
            if entry not in names:
                sys.exit(f"release: {os.path.basename(path)} has no {entry}")
            info = z.getinfo(entry)
            if info.compress_type == zipfile.ZIP_STORED:
                sys.exit(f"release: {os.path.basename(path)}: {entry} is stored uncompressed (the download triples)")
            tmp = os.path.join(os.path.dirname(path), f"_{short}_libmain.so")
            open(tmp, "wb").write(z.read(entry))
            try:
                check_no_disc_data([tmp], version)
            finally:
                os.remove(tmp)
            print(f"  {entry}: {info.file_size} bytes, {info.compress_size} in the APK")


def check_bridge_apk(path):
    """A bridge holds no native code and nothing of the game"""
    with zipfile.ZipFile(path) as z:
        native = [n for n in z.namelist() if n.startswith("lib/") or n.startswith("assets/native/")]
    if native:
        sys.exit(f"release: the bridge {os.path.basename(path)} has native code: {', '.join(native)}")


def package_android(dist, version_string, abi="arm64-v8a", per_region=False, old_app_names=False):
    """The universal APK for abi (port/android/universal: the JP, US and EU game libraries in one app,
    dev.ttyd.port.us) and, for arm64-v8a, the two bridges (port/android/bridge: the old Paper Cut (JP) and (EU)
    apps updated in place to move their files into it; no native code, so any device's). abi: arm64-v8a, or
    x86_64 for Intel and AMD Chromebooks (its Dawn built from source: no prebuilt package for it).
    per_region: also the old one-version APKs (tests). old_app_names: the universal APK also as
    papercut-VERSION-us-android-<abi>.apk and the bridges as -jp- and -eu-, the names the in-app updaters of
    the one-version apps (0.6.x, the 0.7.0 playtests) ask for, so each old app updates itself to the right one."""
    sdk_home = os.path.join(os.path.expanduser("~"), "Android")
    gradle = shutil.which("gradle") or next(iter(sorted(glob.glob(os.path.join(
        sdk_home, "gradle-*", "bin", "gradle.bat" if os.name == "nt" else "gradle")))), None)
    if gradle is None:
        print("no gradle: the APKs are skipped")
        return []
    env = dict(local_ci.ENV)
    env.setdefault("ANDROID_HOME", os.path.join(sdk_home, "sdk"))
    if not env.get("JAVA_HOME"):
        jdk = sorted(glob.glob(os.path.join(sdk_home, "jdk-17*")))
        if jdk:
            env["JAVA_HOME"] = jdk[-1]
    # the release variant: the native code optimized and built with NDEBUG, as the desktop builds are.
    # The debug variant kept Aurora's internal checks, and one of them (GXBegin without a GXEnd, which
    # the game's own code does: sysDummyDraw) aborted the first frame. All are signed with the same
    # (debug) key (port/android/app/build.gradle), so an update installs over an earlier APK, and the
    # universal app and the bridges over the old one-version apps.
    # (each ABI's run writes the same APK paths: they are copied out before the next run)
    deps_cache_include()  # (the checkout's papercut-deps.cmake into the cache, which build.gradle reads)
    tasks = [":universal:assembleRelease"]
    if abi == "arm64-v8a":
        tasks += [":bridge:assembleJpRelease", ":bridge:assembleEuRelease"]
    if per_region:
        tasks += [":app:assembleJpRelease", ":app:assembleUsRelease", ":app:assembleEuRelease"]
    run([gradle, "--no-daemon", "-p", ANDROID, "-PnoDiscAssets", f"-Pttyd.abis={abi}",
         f"-PTTYD_PORT_VERSION={version_string}"] + tasks, env=env)
    if abi == "arm64-v8a":  # (what its configures downloaded, into the dependency cache: populate.py --android)
        # (the newest configure's only: older .cxx folders may hold an earlier pin's packages)
        found = glob.glob(os.path.join(ANDROID, "app", ".cxx", "*", "*", abi, "_deps"))
        if found:
            deps_cache_fill(["--android", max(found, key=os.path.getmtime)])
    out = []
    dst = os.path.join(dist, f"papercut-{version_string}-android-{ANDROID_ABIS[abi]}.apk")
    shutil.copy(android_apk("universal", "release"), dst)
    check_universal_apk(dst, abi)
    out.append(dst)
    print("wrote", dst)
    if old_app_names:
        legacy = os.path.join(dist, f"papercut-{version_string}-us-android-{ANDROID_ABIS[abi]}.apk")
        shutil.copy2(dst, legacy)
        out.append(legacy)
        print("wrote", legacy, "(the same APK, for the US app's updater)")
    if abi == "arm64-v8a":
        for short in ("jp", "eu"):
            bridge = os.path.join(dist, f"papercut-{version_string}-move-from-{short}-android.apk")
            shutil.copy(android_apk("bridge", f"{short}Release"), bridge)
            check_bridge_apk(bridge)
            out.append(bridge)
            print("wrote", bridge)
            if old_app_names:
                for a in ANDROID_ABIS.values():
                    legacy = os.path.join(dist, f"papercut-{version_string}-{short}-android-{a}.apk")
                    shutil.copy2(bridge, legacy)
                    out.append(legacy)
                    print("wrote", legacy, f"(the {short} bridge, for that app's updater)")
    if per_region:
        for short in ("jp", "us", "eu"):
            apk = os.path.join(dist, f"papercut-{version_string}-{short}-only-android-{ANDROID_ABIS[abi]}.apk")
            shutil.copy(android_apk("app", f"{short}Release"), apk)
            with zipfile.ZipFile(apk) as z:  # the native library, checked like the desktop builds
                libs = [n for n in z.namelist() if n.endswith("libmain.so") and f"/{abi}/" in n]
                if not libs:
                    sys.exit(f"release: the {short} APK has no lib/{abi}/libmain.so")
                tmp = os.path.join(dist, f"_{short}_libmain.so")
                open(tmp, "wb").write(z.read(libs[0]))
            check_no_disc_data([tmp], VERSIONS[short])
            os.remove(tmp)
            out.append(apk)
            print("wrote", apk)
    return out


def package_ios(outs, version_string, dist, old_app_names=False):
    """The universal IPA (port/ios/ios.cmake, TTYD_IOS_UNIVERSAL): the US build's app (PaperCut.app: the small
    launcher, ios_stub.m, and its own ttyd_us.framework) with the JP and EU builds' frameworks added to its
    Frameworks folder; unsigned (AltStore, SideStore and Sideloadly sign it, each framework too, on install).
    old_app_names: also as papercut-VERSION-us-ios-unsigned.ipa (the US app's updater asks for that name)."""
    stage = os.path.join(dist, "_ios")
    shutil.rmtree(stage, ignore_errors=True)
    app = os.path.join(stage, "Payload", "PaperCut.app")
    shutil.copytree(os.path.join(outs["us"], "PaperCut.app"), app, symlinks=True)
    for short, out in outs.items():
        fw = os.path.join(app, "Frameworks", f"ttyd_{short}.framework")
        if short != "us":
            shutil.rmtree(fw, ignore_errors=True)
            shutil.copytree(os.path.join(out, f"ttyd_{short}.framework"), fw, symlinks=True)
        for stub in glob.glob(os.path.join(fw, "*.tbd")):  # (the linker's text stub: for linking against, not run)
            os.remove(stub)
        binary = os.path.join(fw, f"ttyd_{short}")
        if not os.path.isfile(binary):
            sys.exit(f"release: the universal app has no {binary}")
        check_no_disc_data([binary], VERSIONS[short])
    dst = os.path.join(dist, f"papercut-{version_string}-ios-unsigned.ipa")
    with zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for folder, _, names in os.walk(os.path.join(stage, "Payload")):
            for n in sorted(names):
                p = os.path.join(folder, n)
                info = zipfile.ZipInfo.from_file(p, os.path.relpath(p, stage).replace(os.sep, "/"))
                info.compress_type = zipfile.ZIP_DEFLATED
                with open(p, "rb") as f:
                    z.writestr(info, f.read(), compresslevel=9)
    shutil.rmtree(stage, ignore_errors=True)
    print("wrote", dst)
    out = [dst]
    if old_app_names:
        legacy = os.path.join(dist, f"papercut-{version_string}-us-ios-unsigned.ipa")
        shutil.copy2(dst, legacy)
        out.append(legacy)
    return out


def package_ios_bridges(version_string, dist, old_app_names=False):
    """The iOS bridges (port/ios/bridge: the old Paper Cut (JP) and (EU) apps' last update, which exports their
    saves for the universal app), unsigned, as papercut-VERSION-move-from-<jp|eu>-ios-unsigned.ipa"""
    out = []
    for short in ("jp", "eu"):
        build_dir = os.path.join(os.environ.get("PAPERCUT_BUILD_ROOT") or ROOT, f"build-bridge-{short}")
        run(["cmake", "--fresh", "-S", os.path.join(ROOT, "port", "ios", "bridge"), "-B", build_dir, "-G", "Ninja",
             f"--toolchain={os.path.join(TOOLCHAINS, 'ios.cmake')}", "-DCMAKE_BUILD_TYPE=Release",
             f"-DBRIDGE_FROM={short}", f"-DTTYD_PORT_VERSION={version_string}"])
        run(["ninja", "-C", build_dir, "bridge_ipa"])
        dst = os.path.join(dist, f"papercut-{version_string}-move-from-{short}-ios-unsigned.ipa")
        shutil.copy(os.path.join(build_dir, f"bridge-{short}.ipa"), dst)
        print("wrote", dst)
        out.append(dst)
        if old_app_names:
            legacy = os.path.join(dist, f"papercut-{version_string}-{short}-ios-unsigned.ipa")
            shutil.copy2(dst, legacy)
            out.append(legacy)
    return out


def package_linux_container(version_string, dist, machine="x64"):
    """The Linux packages (the zip, the AppImage and the Flatpak) for machine
    (x64 or arm64), built by this script inside an Ubuntu container of that
    architecture over this checkout (Docker, OrbStack...; on Apple silicon
    the x86-64 container runs emulated, the ARM64 one natively)."""
    import linux_container
    folder = "dist-linux" if machine == "x64" else f"dist-linux-{machine}"
    # (the seed is refreshed and checked out here: the container's run checks the same file. The packages go
    # to this checkout's folder, mounted: on Windows the container's /src is a copy of the checkout in WSL)
    if linux_container.run(["python3", "tools/port/release.py", version_string, "--targets", "desktop",
                            "--out", "/papercut-dist", "--no-refresh-seed"],
                           arch="amd64" if machine == "x64" else machine,
                           mounts=[(os.path.join(ROOT, folder), "/papercut-dist")]) != 0:
        sys.exit(f"release: the Linux {machine} packages' build failed (in the container)")
    out = []
    for z in linux_package_files(os.path.join(ROOT, folder), version_string, machine):
        out.append(shutil.copy(z, dist))
        print("wrote", out[-1])
    return out


def linux_package_files(folder, version_string, machine=None):
    """This version's Linux packages for machine (x64, arm64; this one's by
    default) in folder: the zip, the AppImage
    (Paper_Cut-<version>-<x86_64|aarch64>.AppImage, tools/port/linux_packages.py) and
    its .zsync, the same AppImage under the old name
    (papercut-<version>-linux-<x64|arm64>.AppImage, which mirrors and RecompLauncher look for), the
    Flatpak and the tarball (.tar.xz, RecompLauncher's); not an earlier release's left there."""
    machine = machine or arch()
    appimage_arch = {"x64": "x86_64", "arm64": "aarch64"}[machine]
    out = []
    patterns = [f"papercut-{version_string}-linux-{machine}.zip", f"Paper_Cut-{version_string}-{appimage_arch}.AppImage",
                f"Paper_Cut-{version_string}-{appimage_arch}.AppImage.zsync",
                f"papercut-{version_string}-linux-{machine}.flatpak",
                f"papercut-{version_string}-linux-{machine}.tar.xz",
                f"papercut-{version_string}-linux-{machine}.AppImage"]
    for pattern in patterns:
        found = sorted(glob.glob(os.path.join(folder, pattern)))
        if not found and PUBLISHING[0]:
            # (a published release without its AppImage, .zsync or Flatpak leaves those players on the last
            # one: the AppImage's update information points at the newest release)
            sys.exit(f"release: no {pattern} in {folder} (linux_packages.py's tool missing?): not published")
        out += found
    return out


REPOSITORY = "LLCOOLT/paper-cut"
ALTSTORE_SOURCE = "altstore-source.json"
NAMES = {"jp": ("JP", "Japanese", "G8MJ01"), "us": ("US", "US", "G8ME01"), "eu": ("EU", "European", "G8MP01")}


def highlights(version_string):
    """The release notes' Highlights bullets (docs/release_notes/VERSION.md), as lines"""
    path = os.path.join(ROOT, "docs", "release_notes", f"{version_string}.md")
    if not os.path.exists(path):
        return []
    out, inside = [], False
    for line in open(path, encoding="utf-8").read().splitlines():
        if line.startswith("**"):
            inside = line.strip().strip("*").strip().lower() == "highlights"
        elif inside and line.startswith("- "):
            out.append(line[2:].strip())
    return out


def altstore_source(dist, version_string, tag=None):
    """altstore-source.json, an AltStore / SideStore source (https://faq.altstore.io/developers/make-a-source)
    for the IPAs in dist: the one app that plays every game version (plus the old JP and EU apps' bridge entries), this release's IPA as its version. Uploaded with the
    release, so releases/latest/download/altstore-source.json is always the newest (docs/UPDATES.md); the
    game's iOS notice adds it (port/settings/features/update_check.cpp). None when dist has no IPAs."""
    import datetime
    import json
    import plistlib
    tag = tag or f"v{version_string}"
    date = datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")
    notes = "\n".join("- " + h for h in highlights(version_string)) or f"Paper Cut {version_string}."
    icon = f"https://raw.githubusercontent.com/{REPOSITORY}/main/port/assets/icon/papercut-512.png"
    apps = []
    # the universal app (one for every version, the US app's bundle id), then the old JP and EU apps' entries,
    # whose update is now their bridge (it exports their saves for the universal app)
    for short in [None, "jp", "eu"]:
        name = f"papercut-{version_string}-ios-unsigned.ipa" if short is None else \
            f"papercut-{version_string}-move-from-{short}-ios-unsigned.ipa"
        ipa = os.path.join(dist, name)
        if not os.path.exists(ipa):
            continue
        with zipfile.ZipFile(ipa) as z:
            plists = [n for n in z.namelist() if re.fullmatch(r"Payload/[^/]+\.app/Info\.plist", n)]
            if not plists:
                sys.exit(f"release: {name} has no Payload/*.app/Info.plist")
            info = plistlib.loads(z.read(plists[0]))
        url = f"https://github.com/{REPOSITORY}/releases/download/{tag}/{name}"
        size = os.path.getsize(ipa)
        version = {"version": info["CFBundleShortVersionString"], "buildVersion": info["CFBundleVersion"],
                   "date": date, "localizedDescription": notes, "downloadURL": url, "size": size,
                   "minOSVersion": info.get("MinimumOSVersion", "14.0")}
        if short is None:
            title, subtitle = "Paper Cut", "The Thousand-Year Door: Japanese, US and European discs"
            about = ("Paper Cut plays Paper Mario: The Thousand-Year Door (the Japanese, US and European releases) "
                     "from the game's C decompilation, with no emulator. It includes no game data: add a disc image "
                     "made from your own disc in the Files app. A fan project, not affiliated with or endorsed by "
                     "Nintendo.")
        else:
            label = NAMES[short][0]
            title, subtitle = f"Paper Cut ({label})", "Moves its saves to Paper Cut"
            about = (f"Paper Cut is one app for every release now. This last update of Paper Cut ({label}) exports "
                     "its saves and settings into one file for Paper Cut to import (Settings > Saves > Move from an "
                     "older Paper Cut). Nothing in it is changed or removed.")
        apps.append({
            "name": title,
            "bundleIdentifier": info["CFBundleIdentifier"],
            "developerName": "Paper Cut",
            "subtitle": subtitle,
            "localizedDescription": about,
            "iconURL": icon,
            "tintColor": "#CF7017",
            "category": "games",
            "screenshots": [],
            "versions": [version],
            # (older AltStore and SideStore read these)
            "version": version["version"], "versionDate": date, "versionDescription": notes,
            "downloadURL": url, "size": size,
            "appPermissions": {
                "entitlements": [],
                "privacy": {k: v for k, v in info.items() if k.startswith("NS") and k.endswith("UsageDescription")},
            },
        })
    if not apps:
        return None
    source = {
        "name": "Paper Cut",
        "subtitle": "Paper Mario: The Thousand-Year Door, from its decompilation",
        "description": "Paper Cut's iOS and iPadOS app, one for every game version (and the old one-version apps' "
                       "last updates, which move their saves into it). Each release adds its version here.",
        "identifier": "io.github.ttyd-port.source",
        "sourceURL": f"https://github.com/{REPOSITORY}/releases/latest/download/{ALTSTORE_SOURCE}",
        "iconURL": icon,
        "website": f"https://github.com/{REPOSITORY}",
        "tintColor": "#CF7017",
        "nsfw": False,
        "featuredApps": [a["bundleIdentifier"] for a in apps[:1]],
        "apps": apps,
        "news": [],
    }
    path = os.path.join(dist, ALTSTORE_SOURCE)
    open(path, "w", encoding="utf-8", newline="\n").write(json.dumps(source, indent=2, ensure_ascii=False) + "\n")
    print("wrote", path)
    return path


def checksums(files):
    return [f"{hashlib.sha256(open(f, 'rb').read()).hexdigest()}  {os.path.basename(f)}" for f in files]


def tested_on(version_string):
    """docs/tested_on.json's rows for this release as a Markdown table, or ""
    when none has it (a row that lists the release; "not yet" rows too)."""
    import json
    path = os.path.join(ROOT, "docs", "tested_on.json")
    if not os.path.exists(path):
        return ""
    data = json.load(open(path, encoding="utf-8"))
    levels = data.get("levels", [])
    rows = [d for d in data.get("devices", []) if version_string in d.get("releases", [])]
    if not rows:
        return ""
    rows.sort(key=lambda d: levels.index(d["how"]) if d.get("how") in levels else len(levels))
    out = ["**Tested on**", "", "| Device | System | Versions | How far | |", "|---|---|---|---|---|"]
    for d in rows:
        cells = [d.get("device", ""), d.get("system", ""), ", ".join(d.get("versions", [])), d.get("how", ""),
                 d.get("what", "")]
        out.append("| " + " | ".join(c.replace("|", "\\|") for c in cells) + " |")
    return "\n".join(out) + "\n"


def notes(version_string, sums):
    template = os.path.join(ROOT, "docs", "release_notes", f"{version_string}.md")
    body = open(template, encoding="utf-8").read() if os.path.exists(template) else f"Release {version_string}.\n"
    # what it was run on (docs/tested_on.json), unless the notes have their own
    table = tested_on(version_string)
    if table and "**Tested on**" not in body:
        body = body.rstrip("\n") + "\n\n" + table
    body += "\n**No game data is included.** You need your own disc image of the matching version.\n"
    body += "\nSHA-256:\n```\n" + "\n".join(sums) + "\n```\n"
    return body


def gh_out(gh, args):
    """gh's output, or None when it fails (retried: GitHub's API fails now
    and then too)."""
    out = []

    def attempt():
        r = subprocess.run([gh, *args], capture_output=True, text=True, env=local_ci.ENV)
        out[:] = [r]
        return r.returncode == 0
    local_ci.retrying(attempt, "gh " + args[0])
    return out[0].stdout if out[0].returncode == 0 else None


def publish(tag, version_string, files, sums, dist):
    gh = shutil.which("gh", path=local_ci.ENV.get("PATH")) or "gh"
    # (whether the release is there: `gh release view` fails for "not
    # found" as for an error, so the list of releases is asked instead)
    tags = gh_out(gh, ["release", "list", "--limit", "100", "--json", "tagName", "-q", ".[].tagName"])
    if tags is None:
        sys.exit("release: can't list the repository's releases")
    if tag not in tags.split():
        # a new draft (created once: it isn't retried, the uploads are)
        run([gh, "release", "create", tag, "--draft", "--title", f"Paper Cut {version_string}",
             "--notes-file", os.path.join(dist, "notes.md")], retry=False)
    # the files (in place of the same names from an earlier run, or beside another runner's), then the
    # checksums of what the release really holds now: SHA256SUMS.txt and the notes' SHA-256 block made again
    # from its files as uploaded, every runner's and every run's (a re-run's rebuilt zip and APKs hash
    # differently: the first run's sums stayed, and `sha256sum -c` failed for players)
    run([gh, "release", "upload", tag, "--clobber", *files])
    sums = release_checksums(gh, tag, dist)
    open(os.path.join(dist, "SHA256SUMS.txt"), "w", encoding="utf-8", newline="\n").write("\n".join(sums) + "\n")
    run([gh, "release", "upload", tag, "--clobber", os.path.join(dist, "SHA256SUMS.txt")])
    for old in release_assets(gh, tag):  # (per-runner sums files from before: all in SHA256SUMS.txt now)
        if re.fullmatch(r"SHA256SUMS-\w+\.txt", old):
            run([gh, "release", "delete-asset", tag, old, "-y"])
    body = gh_out(gh, ["release", "view", tag, "--json", "body", "-q", ".body"])
    if body is None:
        sys.exit("release: can't read the release's notes")
    path = os.path.join(dist, "notes-added.md")
    open(path, "w", encoding="utf-8", newline="\n").write(with_sums(body, sums))
    run([gh, "release", "edit", tag, "--notes-file", path])


SUMS_BLOCK = re.compile(r"\n*SHA-256( \([^)\n]*\))?:\n```\n.*?```\n?", re.S)


def with_sums(body, sums):
    """the notes with one SHA-256 block, these sums, in place of every one there was (the first run's, the
    per-runner blocks of earlier versions of this script)"""
    body = SUMS_BLOCK.sub("", body).rstrip("\n")
    return body + "\n\nSHA-256:\n```\n" + "\n".join(sums) + "\n```\n"


def release_assets(gh, tag):
    names = gh_out(gh, ["release", "view", tag, "--json", "assets", "-q", ".assets[].name"])
    if names is None:
        sys.exit(f"release: can't list release {tag}'s files")
    return [n for n in names.splitlines() if n.strip()]


def release_checksums(gh, tag, dist):
    """SHA-256 of every file on the release (but the sums and the AltStore source), downloaded back"""
    names = [n for n in release_assets(gh, tag) if not n.startswith("SHA256SUMS") and n != ALTSTORE_SOURCE]
    got = os.path.join(dist, "_release_files")
    shutil.rmtree(got, ignore_errors=True)
    os.makedirs(got)
    try:
        args = [gh, "release", "download", tag, "--dir", got, "--clobber"]
        for n in names:
            args += ["--pattern", n]
        run(args)
        missing = [n for n in names if not os.path.isfile(os.path.join(got, n))]
        if missing:
            sys.exit(f"release: {', '.join(missing)} didn't download from release {tag}")
        return checksums([os.path.join(got, n) for n in sorted(names)])
    finally:
        shutil.rmtree(got, ignore_errors=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("version", help="e.g. 0.1.0")
    ap.add_argument("--out", default=os.path.join(ROOT, "dist"))
    ap.add_argument("--targets", default=default_targets(), help=",".join(TARGETS))
    ap.add_argument("--no-android", action="store_true")
    ap.add_argument("--per-region", action="store_true",
                    help="android: also the old one-version APKs, papercut-VERSION-<jp|us|eu>-only-android-*.apk (tests)")
    ap.add_argument("--old-app-names", action="store_true",
                    help="android and ios: the universal app and the bridges also under the names the one-version "
                         "apps' updaters ask for (papercut-VERSION-<jp|us|eu>-android-arm64.apk, "
                         "-<jp|us|eu>-ios-unsigned.ipa), so each old app updates itself to the right one")
    ap.add_argument("--delta-from", metavar="VERSIONS",
                    help="earlier releases (comma-separated, e.g. 0.5.1,0.5.0) each desktop package gets a delta from, "
                         "for the in-game updater's smaller download (tools/port/update_delta.py); their packages "
                         "come from --previous-dir or their GitHub releases")
    ap.add_argument("--previous-dir", help="where the earlier releases' packages are (papercut-OLD-<platform>.zip)")
    ap.add_argument("--publish", metavar="TAG", help="the files on the GitHub release TAG (a draft if new)")
    ap.add_argument("--tested-on", action="store_true",
                    help="only print the release's 'Tested on' table (docs/tested_on.json), for the README")
    ap.add_argument("--altstore-source", action="store_true",
                    help="only write altstore-source.json from the IPAs already in --out (TAG from --publish, "
                         "else vVERSION); nothing is built, removed or uploaded")
    ap.add_argument("--refresh-seed", action=argparse.BooleanOptionalAction, default=True,
                    help="merge the test pass's latest Aurora caches (local-docs/testpass/.cache) and each "
                         "--seed-from into data/initial_pipeline_cache.db before building (default: on)")
    ap.add_argument("--seed-from", action="append", default=[], metavar="DIR",
                    help="another folder of pipeline caches to merge into the seed (a map sweep's shots)")
    ap.add_argument("--seed-min", type=int, default=pipeline_cache.MIN_GX_PIPELINES, metavar="N",
                    help="the fewest GX pipelines the seed may have (default %(default)s)")
    a = ap.parse_args()
    if a.tested_on:
        print(tested_on(a.version) or f"(docs/tested_on.json has no rows for {a.version})")
        return 0
    if a.altstore_source:
        return 0 if altstore_source(a.out, a.version, a.publish) else f"release: no IPAs in {a.out}"
    targets = [t for t in a.targets.split(",") if t and not (a.no_android and t.startswith("android"))]
    unknown = set(targets) - set(TARGETS)
    if unknown:
        sys.exit(f"release: unknown target(s) {', '.join(sorted(unknown))}")
    if a.publish:
        PUBLISHING[0] = True  # (an upload is never unchecked for the disc's bytes)
        # the checkout as the tag has it: the runners keep their folders between runs (clean: false, for the
        # links to the disc data and the builds), so a file changed by hand there would be built in
        # (a submodule's own working tree is left out: the build applies port/patches/aurora to Aurora's)
        changed = subprocess.run(["git", "-C", ROOT, "status", "--porcelain", "--untracked-files=no",
                                  "--ignore-submodules=dirty"],
                                 capture_output=True, text=True).stdout.strip()
        if changed:
            sys.exit("release: the checkout has changes the tag hasn't; not published:\n" + changed)
    shutil.rmtree(a.out, ignore_errors=True)
    os.makedirs(a.out, exist_ok=True)  # (exist_ok: a mounted folder, the Linux container's, stays)
    try:
        return make(a, targets)
    finally:
        cleanup_secrets()  # (a decoded .pfx/.p8/.p12 and the release keychain never outlive the run)


def previous_package(version, platform, a):
    """release VERSION's desktop package for platform: from --previous-dir, else downloaded from its GitHub
    release (gh) into the output's _previous folder; None when neither has it"""
    name = f"papercut-{version}-{platform}.zip"
    if a.previous_dir and os.path.isfile(os.path.join(a.previous_dir, name)):
        return os.path.join(a.previous_dir, name)
    gh = shutil.which("gh", path=local_ci.ENV.get("PATH"))
    if gh is None:
        return None
    folder = os.path.join(a.out, "_previous")
    os.makedirs(folder, exist_ok=True)
    if gh_out(gh, ["release", "download", f"v{version}", "--dir", folder, "--clobber", "--pattern", name]) is None:
        return None
    path = os.path.join(folder, name)
    return path if os.path.isfile(path) else None


def update_files(files, a):
    """smaller update downloads (tools/port/update_delta.py, docs/UPDATES.md): for each desktop package, its
    manifest, and with --delta-from its delta from each of those releases (a release whose package can't be
    had gets none: its players download the whole zip, as before)"""
    import update_delta
    out = []
    olds = [v for v in (a.delta_from or "").split(",") if v]
    for f in files:
        m = update_delta.PACKAGE.search(os.path.basename(f))
        if not m or m.group("version") != a.version:
            continue
        previous = []
        for old in olds:
            p = previous_package(old, m.group("platform"), a)
            if p is None:
                print(f"release: no {old} package for {m.group('platform')}: no delta from it")
            else:
                previous.append(p)
        out += update_delta.make(f, a.version, previous, os.path.dirname(f))
    shutil.rmtree(os.path.join(a.out, "_previous"), ignore_errors=True)
    return out


def make(a, targets):
    # the pipeline seed first: refreshed from the latest test pass, then required (every package carries it)
    if a.refresh_seed:
        refresh_seed(a.seed_from)
    seed_digest = require_seed(a.seed_min)
    files = []
    if "desktop" in targets:
        # one package: every version's build, behind the launcher
        outs = {short: build(short, a.version) for short in VERSIONS}
        if host() == "macos":
            # universal: the x86_64 builds too, each joined with its arm64 one
            intel = {short: build(short, a.version, "macos-x86_64") for short in VERSIONS}
            files.append(package_desktop(outs, a.version, a.out, intel_outs=intel))
            # the same zip under the name the updaters of the releases before it ask for (macos-arm64: their
            # port/settings/features/update_install.cpp), so those Macs update to it too
            legacy = os.path.join(a.out, f"papercut-{a.version}-macos-arm64.zip")
            shutil.copy2(files[-1], legacy)
            print("wrote", legacy)
            files.append(legacy)
        else:
            files.append(package_desktop(outs, a.version, a.out))
        if host() == "linux":
            # the AppImage (with its .zsync) and the Flatpak, from the zip
            # (tools/port/linux_packages.py), which first checks the builds run on Ubuntu 22.04
            run([sys.executable, os.path.join(ROOT, "tools", "port", "linux_packages.py"), files[-1], a.out],
                retry=False)
            files += [p for p in linux_package_files(a.out, a.version) if not p.endswith(".zip")]
    if "ios" in targets:
        # one app: each version's game a framework of its own, the launcher loads one a process
        outs = {short: build(short, a.version, "ios") for short in VERSIONS}
        files += package_ios(outs, a.version, a.out, old_app_names=a.old_app_names)
        files += package_ios_bridges(a.version, a.out, old_app_names=a.old_app_names)
    if "windows-arm64" in targets:
        # Windows on ARM, cross-compiled here (needs Visual Studio's ARM64 build tools: skipped without them)
        why = windows_arm64_missing()
        if why:
            print(f"release: windows-arm64 skipped: {why}")
        else:
            outs = {short: build(short, a.version, "windows-arm64") for short in VERSIONS}
            files.append(package_desktop(outs, a.version, a.out, machine="arm64"))
    if "android" in targets:
        files += package_android(a.out, a.version, per_region=a.per_region, old_app_names=a.old_app_names)
    if "android-x86_64" in targets:
        files += package_android(a.out, a.version, "x86_64", per_region=a.per_region,
                                 old_app_names=a.old_app_names)
    if "linux" in targets:
        files += package_linux_container(a.version, a.out)
    if "linux-arm64" in targets:
        files += package_linux_container(a.version, a.out, "arm64")
    if "portmaster" in targets:
        # Linux ARM64 handhelds (not in the release workflow yet): the sysroot, the three builds, the port
        run([sys.executable, os.path.join(ROOT, "tools", "port", "arm64_sysroot.py")])
        import portmaster_package
        builds = {short: os.path.join(build(short, a.version, "arm64"), f"ttyd-{short}") for short in VERSIONS}
        files.append(portmaster_package.write(os.path.join(a.out, f"papercut-{a.version}-portmaster.zip"),
                                              a.version, builds))
    files += update_files(files, a)
    cleanup_secrets()  # (before anything is uploaded from the folder they're in)
    for f in files:  # (each package as it will be uploaded, every file in it)
        if f.endswith((".zip", ".apk", ".ipa")):
            check_package(f)
            if not is_bridge(f):  # (a bridge has no game in it: nothing to seed)
                check_seed_in(f, seed_digest)
    sums = checksums(files)
    # the AltStore / SideStore source, beside the IPAs (the Mac's run): uploaded with them, not in the sums
    if "ios" in targets and altstore_source(a.out, a.version, a.publish):
        files.append(os.path.join(a.out, ALTSTORE_SOURCE))
    # (LF line endings, written on Windows too: `sha256sum -c` takes a CR as
    # part of the file's name)
    open(os.path.join(a.out, "SHA256SUMS.txt"), "w", encoding="utf-8", newline="\n").write("\n".join(sums) + "\n")
    open(os.path.join(a.out, "notes.md"), "w", encoding="utf-8", newline="\n").write(notes(a.version, sums))
    if a.publish:
        publish(a.publish, a.version, files, sums, a.out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
