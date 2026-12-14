#!/usr/bin/env python3
"""The Linux package's other two forms, made from its zip (release.py, on
Linux: in the container, tools/port/linux-release.Dockerfile):

  linux_packages.py ZIP OUTDIR

  Paper_Cut-<version>-x86_64.AppImage   one file to run (appimagetool), named
                                        as the AppImage catalog has it
                                        (data/Paper_Cut), with its .zsync
                                        beside it for AppImageUpdate
  papercut-<version>-linux-x64.AppImage the same AppImage under the name
                                        releases before 0.5.0 had, for the
                                        sites and stores that look for it,
                                        and RecompLauncher (arm64 on ARM64)
  papercut-<version>-linux-x64.flatpak  a Flatpak bundle (flatpak build-export
                                        and build-bundle; installing it takes
                                        its runtime from Flathub)
  papercut-<version>-linux-x64.tar.xz   the zip's files as a tarball, at its top
                                        (recomplauncher.json beside the
                                        programs): RecompLauncher installs it
                                        where an AppImage won't unpack

The same for papercut-<version>-linux-arm64.zip (Paper_Cut-<version>-aarch64.AppImage,
papercut-<version>-linux-arm64.AppImage, papercut-<version>-linux-arm64.flatpak, papercut-<version>-linux-arm64.tar.xz): Raspberry Pi 5, Asahi Linux, Snapdragon
Linux laptops, made in the ARM64 container (release.py's linux-arm64 target).

Both hold what the zip does: the three builds (ttyd-jp, ttyd-us, ttyd-eu, the
US build's launcher starting the disc's version), the papercut script, the
documents and the example mods, with the desktop entry and AppStream data of
port/linux. A tool that isn't installed skips its package with a note.

First the builds are checked (the release fails otherwise): no program or
library in them may ask for a newer C library (glibc) or C++ library
(libstdc++) than the oldest Ubuntu LTS still supported has (MAX_VERSIONS),
the system the AppImage catalog tests on, and each build must start
(--version) here.

The AppImage carries its update information (UPDATE_INFORMATION):
AppImageUpdate, or a software centre that knows AppImages, fetches the newest
release's AppImage through the .zsync, which the release uploads beside it.

The Flatpak's build folder is written here, not by flatpak build-init and
build-finish, so no Flatpak runtime is needed to make it: the metadata names
the runtime (org.freedesktop.Platform) and the sandbox's permissions. Those
are the whole file system (disc images and a sync folder can be anywhere,
an SD card on a Steam Deck included), every device (controllers, the GPU),
the display, sound, and the network (the update check)."""
import calendar
import os
import platform
import re
import shutil
import struct
import subprocess
import sys
import tarfile
import tempfile
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
APP_ID = "io.github.llcoolt.PaperCut"
RUNTIME_BRANCH = "25.08"  # (24.08 is end-of-life: Flathub warns at install)
FLATHUB = "https://dl.flathub.org/repo/flathub.flatpakrepo"
REPOSITORY = ("LLCOOLT", "paper-cut")
# the AppImage's name: the catalog's entry (data/Paper_Cut) and its style, App-1.0-x86_64.AppImage
APPIMAGE_NAME = "Paper_Cut"
ARCHES = {"x64": "x86_64", "arm64": "aarch64"}  # (the zip's platform: the AppImage's)
# the newest symbol versions a build may ask of the system: Ubuntu 22.04's
# (glibc 2.35, GCC 12's libstdc++), the oldest LTS in standard support. The
# release links the C++ runtime in (TTYD_STATIC_CXX_RUNTIME), so GLIBCXX and
# CXXABI should not be asked for at all.
MAX_VERSIONS = {"GLIBC": (2, 35), "GLIBCXX": (3, 4, 30), "CXXABI": (1, 3, 13)}

FLATPAK_METADATA = f"""[Application]
name={APP_ID}
runtime=org.freedesktop.Platform/@ARCH@/{RUNTIME_BRANCH}
sdk=org.freedesktop.Sdk/@ARCH@/{RUNTIME_BRANCH}
command=papercut

[Context]
shared=network;ipc;
sockets=x11;wayland;pulseaudio;
devices=all;
filesystems=host;
"""


def appimage_file(version, arch):
    """The AppImage's file name: Paper_Cut-0.5.0-x86_64.AppImage."""
    return f"{APPIMAGE_NAME}-{version}-{arch}.AppImage"


def update_information(arch):
    """What AppImageUpdate reads (appimagetool -u): the newest GitHub release's
    AppImage .zsync. (Releases before 0.5.0 carried none, and were named
    papercut-<version>-linux-x64.AppImage: they are updated by hand once.)"""
    return f"gh-releases-zsync|{REPOSITORY[0]}|{REPOSITORY[1]}|latest|{APPIMAGE_NAME}-*-{arch}.AppImage.zsync"


def unpack(zpath, dest):
    """The zip's one folder, unpacked into dest (the executables' modes kept)."""
    with zipfile.ZipFile(zpath) as z:
        top = z.namelist()[0].split("/")[0]
        for info in z.infolist():
            rel = info.filename[len(top) + 1:]
            if not rel or info.is_dir():
                continue
            out = os.path.join(dest, rel)
            os.makedirs(os.path.dirname(out), exist_ok=True)
            with z.open(info) as src, open(out, "wb") as dst:
                shutil.copyfileobj(src, dst)
            mode = (info.external_attr >> 16) & 0o777
            os.chmod(out, mode or 0o644)
    return top


def needed_versions(path):
    """The symbol versions an ELF file asks of its libraries (.gnu.version_r),
    as (library, version name) pairs; None for a file that isn't a 64-bit
    little-endian ELF."""
    with open(path, "rb") as f:
        elf = f.read()
    if elf[:4] != b"\x7fELF" or elf[4] != 2 or elf[5] != 1:
        return None
    shoff = struct.unpack_from("<Q", elf, 0x28)[0]
    shentsize, shnum = struct.unpack_from("<HH", elf, 0x3A)
    sections = [struct.unpack_from("<IIQQQQIIQQ", elf, shoff + i * shentsize) for i in range(shnum)]
    out = []
    for _name, kind, _flags, _addr, offset, _size, link, info, _align, _entsize in sections:
        if kind != 0x6FFFFFFE:  # SHT_GNU_verneed
            continue
        strings = sections[link][4]

        def string(at):
            return elf[strings + at:elf.index(b"\0", strings + at)].decode()
        need = offset
        for _ in range(info):
            _version, count, file_at, aux, next_need = struct.unpack_from("<HHIII", elf, need)
            entry = need + aux
            for _ in range(count):
                _hash, _vflags, _other, name_at, next_aux = struct.unpack_from("<IHHII", elf, entry)
                out.append((string(file_at), string(name_at)))
                entry += next_aux
            need += next_need
    return out


def check_versions(folder):
    """Every ELF file under folder asks for no newer glibc or libstdc++ than
    MAX_VERSIONS; the release stops otherwise, naming each one."""
    bad, checked = [], 0
    for base, _dirs, names in os.walk(folder):
        for name in names:
            path = os.path.join(base, name)
            if os.path.islink(path) or not os.path.isfile(path):
                continue
            versions = needed_versions(path)
            if versions is None:
                continue
            checked += 1
            for library, version in versions:
                m = re.fullmatch(r"(GLIBC|GLIBCXX|CXXABI)_([0-9.]+)", version)
                if m and tuple(int(x) for x in m.group(2).split(".")) > MAX_VERSIONS[m.group(1)]:
                    bad.append(f"{os.path.relpath(path, folder)}: {version} ({library})")
    if bad:
        newest = ", ".join(f"{k} {'.'.join(map(str, v))}" for k, v in MAX_VERSIONS.items())
        sys.exit("linux_packages: these ask for more than Ubuntu 22.04 has (" + newest + "):\n  " +
                 "\n  ".join(sorted(set(bad))) +
                 "\nBuild in tools/port/linux-release.Dockerfile's container, with -DTTYD_STATIC_CXX_RUNTIME=ON.")
    print(f"linux_packages: {checked} programs and libraries ask for nothing newer than Ubuntu 22.04's")


ELF_MACHINES = {"x86_64": 62, "aarch64": 183}  # (EM_X86_64, EM_AARCH64)


def check_starts(folder, arch):
    """Each build starts here (--version: no window, no network), so the
    system's loader takes it. On a machine of another architecture (no
    emulation to count on) each is only checked to be an executable for
    arch."""
    here = {"amd64": "x86_64", "arm64": "aarch64"}.get(platform.machine().lower(), platform.machine().lower())
    for name in ("ttyd-jp", "ttyd-us", "ttyd-eu"):
        exe = os.path.join(folder, name)
        if not os.path.exists(exe):  # (a zip without one of the three is no release: never skipped unchecked)
            sys.exit(f"linux_packages: the zip has no {name}")
        with open(exe, "rb") as f:
            head = f.read(20)
        if head[:4] != b"\x7fELF" or int.from_bytes(head[18:20], "little") != ELF_MACHINES[arch]:
            sys.exit(f"linux_packages: {name} is not a Linux {arch} executable")
        if here != arch:
            print(f"linux_packages: {name}: an {arch} executable (not started: this machine is {here})")
            continue
        r = subprocess.run([exe, "--version"], capture_output=True, text=True, timeout=120)
        if r.returncode != 0:
            sys.exit(f"linux_packages: {name} --version failed ({r.returncode}):\n{r.stdout}{r.stderr}")
        print(f"linux_packages: {name}: {r.stdout.strip()}")


# the Desktop Entry keys desktop-file-validate knows (spec 1.5); others must start X-
DESKTOP_KEYS = {"Type", "Version", "Name", "GenericName", "NoDisplay", "Comment", "Icon", "Hidden", "OnlyShowIn",
                "NotShowIn", "DBusActivatable", "TryExec", "Exec", "Path", "Terminal", "Actions", "MimeType",
                "Categories", "Implements", "Keywords", "StartupNotify", "StartupWMClass", "URL",
                "PrefersNonDefaultGPU", "SingleMainWindow"}
DESKTOP_LISTS = {"OnlyShowIn", "NotShowIn", "Actions", "MimeType", "Categories", "Implements", "Keywords"}
DESKTOP_MAIN_CATEGORIES = {"AudioVideo", "Audio", "Video", "Development", "Education", "Game", "Graphics",
                           "Network", "Office", "Science", "Settings", "System", "Utility"}


def check_desktop_entry(path):
    """The desktop entry checked as desktop-file-validate does (its errors), and
    as Flatpak's install takes it: a plain "Exec=papercut %u" (Flatpak rewrites
    it on install and refuses one holding its own @@ forwarding markers)."""
    errors = []
    keys = {}
    group = None
    for n, line in enumerate(open(path, encoding="utf-8").read().split("\n"), 1):
        if line.endswith("\r"):
            errors.append(f"line {n}: CR line ending")
            line = line[:-1]
        if not line or line.startswith("#"):
            continue
        if line.startswith("["):
            if not line.endswith("]"):
                errors.append(f"line {n}: not a group header: {line}")
            elif group is None and line != "[Desktop Entry]":
                errors.append(f"line {n}: the first group must be [Desktop Entry]: {line}")
            group = line
            continue
        if group is None:
            errors.append(f"line {n}: a key before the first group")
            continue
        m = re.fullmatch(r"([A-Za-z0-9-]+)(\[[A-Za-z_@.]+\])? *= *(.*)", line)
        if m is None:
            errors.append(f"line {n}: not a key=value line: {line}")
            continue
        if group != "[Desktop Entry]":
            continue
        key, locale, value = m.group(1), m.group(2) or "", m.group(3)
        if key + locale in keys:
            errors.append(f"line {n}: {key + locale} given twice")
        keys[key + locale] = value
        if key not in DESKTOP_KEYS and not key.startswith("X-"):
            errors.append(f"line {n}: unknown key {key}")
        if key in DESKTOP_LISTS and value and not value.endswith(";"):
            errors.append(f"line {n}: the list {key} must end with ';'")
    for key in ("Type", "Name"):
        if key not in keys:
            errors.append(f"no {key}")
    if keys.get("Type") == "Application" and "Exec" not in keys:
        errors.append("an Application with no Exec")
    if keys.get("Version", "1.5") not in ("1.0", "1.1", "1.2", "1.3", "1.4", "1.5"):
        errors.append(f"Version {keys['Version']} isn't a spec version")
    for key in ("Terminal", "NoDisplay", "Hidden", "StartupNotify", "PrefersNonDefaultGPU", "DBusActivatable"):
        if key in keys and keys[key] not in ("true", "false"):
            errors.append(f"{key} isn't true or false")
    if "Categories" in keys and not DESKTOP_MAIN_CATEGORIES & set(keys["Categories"].split(";")):
        errors.append("no main category in Categories")
    if keys.get("Icon") != APP_ID:
        errors.append(f"Icon isn't {APP_ID} (Flatpak exports only icons named for the app)")
    if keys.get("Exec") != "papercut %u":
        errors.append(f"Exec is {keys.get('Exec')!r}, not 'papercut %u' (Flatpak's install makes it flatpak run)")
    if "X-Flatpak" in keys or "@@" in keys.get("Exec", ""):
        errors.append("already rewritten for Flatpak: its install would fail ('Invalid Exec argument @@u')")
    if errors:
        sys.exit(f"linux_packages: {path}:\n  " + "\n  ".join(errors))


def share(prefix):
    """The desktop entry, icon and AppStream data under prefix/share."""
    linux = os.path.join(ROOT, "port", "linux")
    for sub, src, name in (("applications", f"{APP_ID}.desktop", f"{APP_ID}.desktop"),
                           ("metainfo", f"{APP_ID}.metainfo.xml", f"{APP_ID}.metainfo.xml"),
                           ("icons/hicolor/256x256/apps", None, f"{APP_ID}.png")):
        os.makedirs(os.path.join(prefix, "share", sub), exist_ok=True)
        dst = os.path.join(prefix, "share", sub, name)
        if src is None:
            shutil.copy(os.path.join(ROOT, "port", "assets", "icon", "papercut-256.png"), dst)
            continue
        # LF only: a Windows checkout has these with CRLF, and appimagetool refuses such a desktop entry
        with open(os.path.join(linux, src), "rb") as f, open(dst, "wb") as out:
            out.write(f.read().replace(b"\r\n", b"\n"))


def appimage(zpath, outdir, version, arch, work, top):
    tool = os.environ.get("APPIMAGETOOL") or shutil.which("appimagetool")
    if tool is None:
        print("linux_packages: no appimagetool: no AppImage")
        return []
    appdir = os.path.join(work, "AppDir")
    unpack(zpath, os.path.join(appdir, "usr", "bin"))
    share(os.path.join(appdir, "usr"))
    shutil.copy(os.path.join(appdir, "usr", "share", "applications", f"{APP_ID}.desktop"), appdir)
    shutil.copy(os.path.join(appdir, "usr", "share", "icons", "hicolor", "256x256", "apps", f"{APP_ID}.png"), appdir)
    # RecompLauncher reads its profile from the AppImage's root (/recomplauncher.json), never from usr/bin: the
    # zip's copy, beside the programs there
    profile = os.path.join(appdir, "usr", "bin", "recomplauncher.json")
    if not os.path.exists(profile):
        sys.exit("linux_packages: the zip has no recomplauncher.json")
    shutil.copy(profile, appdir)
    run = os.path.join(appdir, "AppRun")
    with open(run, "w", newline="\n") as f:
        f.write('#!/bin/sh\n# Paper Cut: the launcher (the US build), which starts the disc\'s version\n'
                'HERE="$(dirname "$(readlink -f "$0")")"\nexec "$HERE/usr/bin/ttyd-us" "$@"\n')
    os.chmod(run, 0o755)
    out = os.path.join(outdir, appimage_file(version, arch))
    for old in (out, out + ".zsync"):
        if os.path.exists(old):
            os.remove(old)
    env = dict(os.environ, ARCH=arch, APPIMAGE_EXTRACT_AND_RUN="1")  # (no FUSE in a container)
    # (run in outdir: the .zsync is written beside the AppImage)
    if subprocess.run([tool, "--no-appstream", "-u", update_information(arch), appdir, out], env=env,
                      cwd=outdir).returncode != 0:
        sys.exit("linux_packages: appimagetool failed")
    print("wrote", out)
    made = [out]
    if os.path.exists(out + ".zsync"):
        print("wrote", out + ".zsync")
        made.append(out + ".zsync")
    else:
        print("linux_packages: appimagetool wrote no .zsync: AppImageUpdate won't find this release")
    # the same file as papercut-<version>-linux-<x64|arm64>.AppImage: the name releases before 0.5.0 had
    # (mirrors and stores that look for it find this release too), and the one whose processor RecompLauncher
    # reads (its guide: ARM builds say arm64, which aarch64 doesn't). No .zsync of its own: its update
    # information is the new name's.
    legacy = os.path.join(outdir, f"{top}.AppImage")
    if os.path.exists(legacy):
        os.remove(legacy)
    shutil.copy2(out, legacy)
    print("wrote", legacy)
    made.append(legacy)
    return made


def flatpak(zpath, outdir, top, work, arch="x86_64"):
    """the Flatpak bundle, for the zip's architecture (x86_64, aarch64: the runtime, the export and the entry)"""
    tool = shutil.which("flatpak")
    if tool is None:
        print("linux_packages: no flatpak: no Flatpak bundle")
        return []
    build = os.path.join(work, "flatpak")
    unpack(zpath, os.path.join(build, "files", "bin"))
    share(os.path.join(build, "files"))
    # what the host's menus and software centres see (as build-finish exports):
    # the desktop entry as it is, "Exec=papercut %u". Flatpak itself rewrites it
    # when the bundle is installed (to "flatpak run ... --file-forwarding <id>
    # @@u %u @@", with X-Flatpak), and refuses an entry already rewritten: an
    # Exec holding "@@u" fails the install with "Invalid Exec argument @@u"
    share(os.path.join(build, "export"))
    entry = os.path.join(build, "export", "share", "applications", f"{APP_ID}.desktop")
    check_desktop_entry(entry)
    with open(os.path.join(build, "metadata"), "w", newline="\n") as f:
        f.write(FLATPAK_METADATA.replace("@ARCH@", arch))
    # (the repository in a temporary folder, not beside the output: ostree
    # refuses to write when the output's drive has less than 3% free, which
    # a big, well-filled drive mounted into the container can have)
    repo = tempfile.mkdtemp(prefix="papercut-flatpak-repo-")
    out = os.path.join(outdir, f"{top}.flatpak")
    # (--disable-sandbox: the icon's check runs without bwrap, which a
    # container can't start)
    try:
        for cmd in ([tool, "build-export", "--disable-sandbox", f"--arch={arch}", repo, build, "stable"],
                    [tool, "build-bundle", f"--arch={arch}", f"--runtime-repo={FLATHUB}", repo, out, APP_ID,
                     "stable"]):
            if subprocess.run(cmd).returncode != 0:
                sys.exit(f"linux_packages: failed: {' '.join(cmd)}")
    finally:
        shutil.rmtree(repo, ignore_errors=True)
    print("wrote", out)
    return [out]


def tarball(zpath, outdir, top):
    """The zip's files as papercut-<version>-linux-<x64|arm64>.tar.xz, at its top (no folder around them):
    RecompLauncher reads recomplauncher.json there, beside the programs, and installs the tarball where the
    AppImage won't unpack. Straight from the zip: its modes (the executables stay ones), owner root, its order."""
    out = os.path.join(outdir, f"{top}.tar.xz")
    if os.path.exists(out):
        os.remove(out)
    with zipfile.ZipFile(zpath) as z, tarfile.open(out, "w:xz", format=tarfile.PAX_FORMAT) as t:
        names = [i.filename[len(top) + 1:] for i in z.infolist()]
        if "recomplauncher.json" not in names:
            sys.exit("linux_packages: the zip has no recomplauncher.json")
        for info in z.infolist():
            rel = info.filename[len(top) + 1:]
            if not rel or info.is_dir():
                continue
            entry = tarfile.TarInfo(rel)
            entry.size = info.file_size
            entry.mode = (info.external_attr >> 16) & 0o777 or 0o644
            entry.mtime = calendar.timegm(info.date_time + (0, 0, 0))
            entry.uid = entry.gid = 0
            entry.uname = entry.gname = "root"
            with z.open(info) as src:
                t.addfile(entry, src)
    print("wrote", out)
    return [out]


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    zpath, outdir = sys.argv[1], os.path.abspath(sys.argv[2])
    top = os.path.basename(zpath)[:-len(".zip")]
    m = re.fullmatch(r"papercut-(.+)-linux-(x64|arm64)", top)
    if m is None:
        sys.exit(f"linux_packages: {top}.zip isn't papercut-<version>-linux-<x64|arm64>.zip")
    version, arch = m.group(1), ARCHES[m.group(2)]
    check_desktop_entry(os.path.join(ROOT, "port", "linux", f"{APP_ID}.desktop"))
    work = os.path.join(outdir, f"_{top}_linux")
    shutil.rmtree(work, ignore_errors=True)
    builds = os.path.join(work, "check")
    unpack(zpath, builds)
    check_versions(builds)
    check_starts(builds, arch)
    shutil.rmtree(builds)
    made = (appimage(zpath, outdir, version, arch, work, top) + flatpak(zpath, outdir, top, work, arch) +
            tarball(zpath, outdir, top))
    shutil.rmtree(work, ignore_errors=True)
    if not made:
        print("linux_packages: neither package made")
    return 0


if __name__ == "__main__":
    sys.exit(main())
