#!/usr/bin/env python3
"""Package-manager definitions for a published release (docs/PLATFORMS.md, "Package managers"):

  package_managers.py VERSION [--sums SHA256SUMS.txt]

Writes, under packaging/, the files each package manager takes, every one pointing at the release's
own files on GitHub (https://github.com/LLCOOLT/paper-cut/releases/download/v<VERSION>/...) with
their SHA-256 from the release's SHA256SUMS.txt (--sums, or downloaded with `gh release download`):

  winget/manifests/l/LLCOOLT/PaperCut/<VERSION>/   winget (Windows): the three-file manifest,
                                                   laid out as microsoft/winget-pkgs has them
  scoop/paper-cut.json                             Scoop (Windows): a bucket's manifest, with
                                                   checkver/autoupdate for later releases
  homebrew/Casks/paper-cut.rb                      Homebrew (macOS; universal from 0.6.0): a cask for a
                                                   tap of Paper Cut's own (LLCOOLT/homebrew-tap)
  aur/paper-cut-bin/PKGBUILD, .SRCINFO             the AUR (Arch Linux): the Linux zip under /opt

Nothing here is submitted anywhere: the owner of the repository decides where these go. Nothing
from the game is in any package; each one says the player's own disc image is needed.
"""
import argparse
import hashlib
import os
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, "packaging")
REPO = "LLCOOLT/paper-cut"
HOME = f"https://github.com/{REPO}"
SUMMARY = "Paper Mario: The Thousand-Year Door, played natively from your own disc image"
DESCRIPTION = ("Paper Cut is a native PC port of Paper Mario: The Thousand-Year Door, built on the game's "
               "matching decompilation. It comes with nothing from the game: it plays from your own disc "
               "image (.iso, .rvz, .gcz, .ciso and more) of the GameCube game, US, Japanese or European.")
NOTE = "Paper Cut needs your own disc image of the GameCube game: nothing from the game comes with it."


def url(version, name):
    return f"{HOME}/releases/download/v{version}/{name}"


def read_sums(version, path):
    if path is None:
        tmp = tempfile.mkdtemp(prefix="papercut-sums-")
        subprocess.run(["gh", "release", "download", f"v{version}", "-R", REPO, "-p", "SHA256SUMS.txt",
                        "-D", tmp], check=True)
        path = os.path.join(tmp, "SHA256SUMS.txt")
    sums = {}
    for line in open(path, encoding="utf-8"):
        parts = line.split()
        if len(parts) == 2:
            sums[parts[1].lstrip("*")] = parts[0].lower()
    return sums


def write(rel, text):
    path = os.path.join(OUT, rel)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print("wrote", os.path.relpath(path, ROOT))


def winget(version, sums):
    zip_name = f"papercut-{version}-windows-x64.zip"
    ident = "LLCOOLT.PaperCut"
    base = f"winget/manifests/l/LLCOOLT/PaperCut/{version}/{ident}"
    head = "# yaml-language-server: $schema=https://aka.ms/winget-manifest.{kind}.1.10.0.schema.json\n\n"
    write(base + ".yaml", head.format(kind="version") + f"""PackageIdentifier: {ident}
PackageVersion: {version}
DefaultLocale: en-US
ManifestType: version
ManifestVersion: 1.10.0
""")
    # a portable zip: the whole folder is kept (the builds, their DLLs) and on PATH, the launcher as `papercut`;
    # an installer per architecture the release has (windows-arm64 since 0.6.0), each zip's own top folder
    installers = ""
    for machine in ("x64", "arm64"):
        name = f"papercut-{version}-windows-{machine}.zip"
        if name not in sums:
            continue
        installers += f"""- Architecture: {machine}
  InstallerUrl: {url(version, name)}
  InstallerSha256: {sums[name].upper()}
  NestedInstallerFiles:
  - RelativeFilePath: papercut-{version}-windows-{machine}\\Paper Cut.exe
    PortableCommandAlias: papercut
"""
    write(base + ".installer.yaml", head.format(kind="installer") + f"""PackageIdentifier: {ident}
PackageVersion: {version}
InstallerType: zip
NestedInstallerType: portable
ArchiveBinariesDependOnPath: true
Installers:
{installers}ManifestType: installer
ManifestVersion: 1.10.0
""")
    write(base + ".locale.en-US.yaml", head.format(kind="defaultLocale") + f"""PackageIdentifier: {ident}
PackageVersion: {version}
PackageLocale: en-US
Publisher: LLCOOLT
PublisherUrl: https://github.com/LLCOOLT
PublisherSupportUrl: {HOME}/issues
PackageName: Paper Cut
PackageUrl: {HOME}
License: MIT
LicenseUrl: {HOME}/blob/main/LICENSE
ShortDescription: {SUMMARY}
Description: {DESCRIPTION}
Tags:
- game
- port
- decompilation
ReleaseNotesUrl: {HOME}/releases/tag/v{version}
InstallationNotes: {NOTE}
ManifestType: defaultLocale
ManifestVersion: 1.10.0
""")


def scoop(version, sums):
    zip_name = f"papercut-{version}-windows-x64.zip"
    # Windows on ARM: its own zip when the release has one (0.6.0 on)
    arm_name = f"papercut-{version}-windows-arm64.zip"
    arm64 = arm64_auto = ""
    if arm_name in sums:
        arm64 = f""",
        "arm64": {{
            "url": "{url(version, arm_name)}",
            "hash": "{sums[arm_name]}",
            "extract_dir": "papercut-{version}-windows-arm64"
        }}"""
        arm64_auto = f""",
            "arm64": {{
                "url": "{HOME}/releases/download/v$version/papercut-$version-windows-arm64.zip",
                "extract_dir": "papercut-$version-windows-arm64"
            }}"""
    write("scoop/paper-cut.json", f"""{{
    "version": "{version}",
    "description": "{SUMMARY}",
    "homepage": "{HOME}",
    "license": "MIT",
    "notes": "{NOTE}",
    "architecture": {{
        "64bit": {{
            "url": "{url(version, zip_name)}",
            "hash": "{sums[zip_name]}",
            "extract_dir": "papercut-{version}-windows-x64"
        }}{arm64}
    }},
    "bin": [
        [
            "Paper Cut.exe",
            "papercut"
        ]
    ],
    "shortcuts": [
        [
            "Paper Cut.exe",
            "Paper Cut"
        ]
    ],
    "checkver": {{
        "github": "{HOME}"
    }},
    "autoupdate": {{
        "architecture": {{
            "64bit": {{
                "url": "{HOME}/releases/download/v$version/papercut-$version-windows-x64.zip",
                "extract_dir": "papercut-$version-windows-x64"
            }}{arm64_auto}
        }},
        "hash": {{
            "url": "$baseurl/SHA256SUMS.txt"
        }}
    }}
}}
""")


def homebrew(version, sums):
    # the universal app (Apple silicon and Intel, 0.6.0 on); an earlier release's Apple silicon one
    platform = "macos-universal" if f"papercut-{version}-macos-universal.zip" in sums else "macos-arm64"
    zip_name = f"papercut-{version}-{platform}.zip"
    arch_line = "" if platform == "macos-universal" else "  depends_on arch: :arm64\n"
    # auto_updates: Paper Cut updates itself (docs/UPDATES.md), so brew leaves an install it updated alone.
    # No zap: the user folder holds the player's saves.
    write("homebrew/Casks/paper-cut.rb", f"""cask "paper-cut" do
  version "{version}"
  sha256 "{sums[zip_name]}"

  url "{HOME}/releases/download/v#{{version}}/papercut-#{{version}}-{platform}.zip"
  name "Paper Cut"
  desc "Native port of Paper Mario: The Thousand-Year Door, played from your own disc"
  homepage "{HOME}"

  livecheck do
    url :url
    strategy :github_latest
  end

  auto_updates true
{arch_line}  depends_on macos: ">= :monterey"

  app "papercut-#{{version}}-{platform}/Paper Cut.app"

  caveats <<~EOS
    {NOTE}
    The first start of a release that isn't notarized needs Open Anyway, once,
    in System Settings > Privacy & Security.
  EOS
end
""")


def tagged_sum(version, path):
    """The SHA-256 of a file of the repository at the release's tag (what raw.githubusercontent.com
    serves), or SKIP when the tag isn't here."""
    r = subprocess.run(["git", "-C", ROOT, "show", f"v{version}:{path}"], capture_output=True)
    return hashlib.sha256(r.stdout).hexdigest() if r.returncode == 0 else "SKIP"


def aur(version, sums):
    # ARM64 too (Raspberry Pi, Asahi Linux, Snapdragon laptops) when the release has its zip (0.6.0 on)
    machines = {"x86_64": "x64"}
    if f"papercut-{version}-linux-arm64.zip" in sums:
        machines["aarch64"] = "arm64"
    arches = " ".join(f"'{m}'" for m in machines)
    zip_sources = "\n".join(f"source_{m}=(\"{url('$pkgver', f'papercut-$pkgver-linux-{z}.zip')}\")\n"
                            f"sha256sums_{m}=('{sums[f'papercut-{version}-linux-{z}.zip']}')"
                            for m, z in machines.items())
    zip_srcinfo = "".join(f"\tsource_{m} = {url(version, f'papercut-{version}-linux-{z}.zip')}\n"
                          f"\tsha256sums_{m} = {sums[f'papercut-{version}-linux-{z}.zip']}\n"
                          for m, z in machines.items())
    arch_srcinfo = "".join(f"\tarch = {m}\n" for m in machines)
    app_id = "io.github.llcoolt.PaperCut"
    desktop_sum = tagged_sum(version, f"port/linux/{app_id}.desktop")
    metainfo_sum = tagged_sum(version, f"port/linux/{app_id}.metainfo.xml")
    raw = f"https://raw.githubusercontent.com/{REPO}/v$pkgver/port/linux"
    write("aur/paper-cut-bin/PKGBUILD", f"""# Maintainer: LLCOOLT <114613597+LLCOOLT@users.noreply.github.com>
# {NOTE}
pkgname=paper-cut-bin
pkgver={version}
pkgrel=1
pkgdesc="{SUMMARY}"
arch=({arches})
url="{HOME}"
license=('MIT')
depends=('glibc' 'vulkan-icd-loader' 'hicolor-icon-theme')
optdepends=('libpulse: sound through PulseAudio or PipeWire'
            'wayland: Wayland sessions'
            'libx11: X11 sessions'
            'libdecor: window decorations on GNOME Wayland')
provides=('paper-cut')
conflicts=('paper-cut')
options=('!strip' '!debug')
source=("{app_id}-$pkgver.desktop::{raw}/{app_id}.desktop"
        "{app_id}-$pkgver.metainfo.xml::{raw}/{app_id}.metainfo.xml")
sha256sums=('{desktop_sum}'
            '{metainfo_sum}')
{zip_sources}

package() {{
  local dir="papercut-$pkgver-linux-x64"
  [ "$CARCH" = aarch64 ] && dir="papercut-$pkgver-linux-arm64"
  install -d "$pkgdir/opt/paper-cut"
  cp -a "$dir/." "$pkgdir/opt/paper-cut/"
  # what the player starts: the US build, whose launcher starts the disc's version
  install -d "$pkgdir/usr/bin"
  printf '#!/bin/sh\\nexec /opt/paper-cut/ttyd-us "$@"\\n' > "$pkgdir/usr/bin/papercut"
  chmod 755 "$pkgdir/usr/bin/papercut"
  install -Dm644 "{app_id}-$pkgver.desktop" "$pkgdir/usr/share/applications/{app_id}.desktop"
  install -Dm644 "{app_id}-$pkgver.metainfo.xml" "$pkgdir/usr/share/metainfo/{app_id}.metainfo.xml"
  install -Dm644 "$dir/papercut.png" "$pkgdir/usr/share/icons/hicolor/256x256/apps/{app_id}.png"
  install -Dm644 "$dir/LICENSE.txt" "$pkgdir/usr/share/licenses/$pkgname/LICENSE"
  install -Dm644 "$dir/THIRD_PARTY.txt" "$pkgdir/usr/share/licenses/$pkgname/THIRD_PARTY.txt"
}}
""")
    # (what `makepkg --printsrcinfo` writes for the PKGBUILD above)
    write("aur/paper-cut-bin/.SRCINFO", f"""pkgbase = paper-cut-bin
\tpkgdesc = {SUMMARY}
\tpkgver = {version}
\tpkgrel = 1
\turl = {HOME}
{arch_srcinfo}\tlicense = MIT
\tdepends = glibc
\tdepends = vulkan-icd-loader
\tdepends = hicolor-icon-theme
\toptdepends = libpulse: sound through PulseAudio or PipeWire
\toptdepends = wayland: Wayland sessions
\toptdepends = libx11: X11 sessions
\toptdepends = libdecor: window decorations on GNOME Wayland
\tprovides = paper-cut
\tconflicts = paper-cut
\toptions = !strip
\toptions = !debug
\tsource = {app_id}-{version}.desktop::{raw.replace('$pkgver', version)}/{app_id}.desktop
\tsource = {app_id}-{version}.metainfo.xml::{raw.replace('$pkgver', version)}/{app_id}.metainfo.xml
\tsha256sums = {desktop_sum}
\tsha256sums = {metainfo_sum}
{zip_srcinfo}
pkgname = paper-cut-bin
""")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("version")
    ap.add_argument("--sums", help="the release's SHA256SUMS.txt (default: downloaded with gh)")
    a = ap.parse_args()
    sums = read_sums(a.version, a.sums)
    missing = [n for n in (f"papercut-{a.version}-{p}.zip" for p in ("windows-x64", "macos-arm64", "linux-x64"))
               if n not in sums]
    if missing:
        sys.exit(f"package_managers: no SHA-256 for {', '.join(missing)}")
    winget(a.version, sums)
    scoop(a.version, sums)
    homebrew(a.version, sums)
    aur(a.version, sums)
    return 0


if __name__ == "__main__":
    sys.exit(main())
