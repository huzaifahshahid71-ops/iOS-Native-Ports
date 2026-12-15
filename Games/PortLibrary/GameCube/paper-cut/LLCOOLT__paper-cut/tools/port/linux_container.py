#!/usr/bin/env python3
"""Run a command in the Linux build container over this checkout
(tools/port/linux-release.Dockerfile; Docker or OrbStack): the release's
Linux packages (release.py) and local CI's Linux stages (ci.yml's Linux job)
both run there. x86-64 by default (emulated on Apple silicon); --arch arm64
for the linux-arm64 packages (native on Apple silicon, emulated elsewhere).

  linux_container.py [--arch amd64|arm64] [--env NAME=VALUE ...] -- COMMAND...

The checkout is mounted at /src (the working directory). $TTYD_LOCAL_DATA,
the disc images and extracted discs (tools/port/ci_link_data.py), is mounted
at its own path, so the links into it work in and out of the container.

On Windows the container runs in WSL (its Docker engine: the docker.io
package in the distro, or Docker Desktop's WSL integration), natively on an
x86-64 PC. A Windows checkout can't be mounted as it is (its .git file and
its junctions name Windows paths), so /src is a clone of it in WSL's own
file system ($PAPERCUT_WSL_CHECKOUT, default /root/papercut-linux), brought
to this checkout's commit, and Aurora to its pinned one, before each run
(committed work only: uncommitted changes aren't in it), with the pipeline
seed copied in. $PAPERCUT_WSL_DISTRO picks the distro (default: WSL's
default one).

On either host:
- $PAPERCUT_LINUX_BUILD_DIR, a folder for the build folders (release.py's
  build-release-*), is mounted at /papercut-build (PAPERCUT_BUILD_ROOT in
  there); without it they are in /src;
- a ccache folder is mounted at /papercut-ccache, and the builds compile
  through the container's ccache (PAPERCUT_COMPILER_LAUNCHER): on a Mac or
  Linux host $PAPERCUT_CCACHE_DIR (one shared with other builds; its
  ccache.conf is passed in without base_dir, which names the other system's
  paths, while the container's are the same on every run), without it none;
  on Windows always, one in WSL's own file system shared by every run from
  every checkout ($PAPERCUT_WSL_CCACHE, default /root/papercut-ccache, at
  most 5 GB). A folder on a Windows drive can't be used there: ccache's
  locks hang over WSL's mount of the drives.
"""
import argparse
import os
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
IMAGE = "ttyd-port-linux"
ARCHES = ("amd64", "arm64")
WSL_CHECKOUT = "/root/papercut-linux"
WSL_CCACHE = "/root/papercut-ccache"
SEED = os.path.join("data", "initial_pipeline_cache.db")


def image(arch):
    """The image's name: ttyd-port-linux (x86-64, as before), ttyd-port-linux-arm64."""
    return IMAGE if arch == "amd64" else f"{IMAGE}-{arch}"


def on_windows():
    return os.name == "nt"


def wsl_prefix():
    """wsl.exe's command line up to the Linux command (as root: the clone and the engine are root's)"""
    wsl = shutil.which("wsl")
    if wsl is None:
        sys.exit("linux_container: no WSL (wsl --install -d Ubuntu-24.04, then the docker.io package in it)")
    distro = os.environ.get("PAPERCUT_WSL_DISTRO")
    return [wsl] + (["-d", distro] if distro else []) + ["-u", "root", "--exec"]


def wsl_path(path):
    """A Windows path as WSL sees it (C:\\a\\b: /mnt/c/a/b, WSL's default automount root)"""
    path = os.path.abspath(path).replace("\\", "/")
    if len(path) < 2 or path[1] != ":":
        sys.exit(f"linux_container: {path} is not on a drive letter WSL mounts")
    return f"/mnt/{path[0].lower()}{path[2:]}"


def host_path(path):
    """path as the engine's host sees it (on Windows, WSL's)"""
    return wsl_path(path) if on_windows() else path


def docker():
    """The engine's command line up to docker's arguments"""
    if on_windows():
        return wsl_prefix() + ["docker"]
    found = shutil.which("docker")
    if found is None:
        sys.exit("linux_container: no docker (install Docker or OrbStack)")
    return [found]


def git(*args, cwd=ROOT):
    return subprocess.run(["git", "-C", cwd, *args], capture_output=True, text=True, check=True).stdout.strip()


def wsl_checkout():
    """The WSL clone at this checkout's commit, with Aurora at its pinned one and the seed copied in (the
    clone's path). The commits are fetched from the repositories' own git folders (a worktree's .git file and
    a junctioned Aurora name Windows paths, which git in WSL can't follow)."""
    dest = os.environ.get("PAPERCUT_WSL_CHECKOUT") or WSL_CHECKOUT
    head = git("rev-parse", "HEAD")
    pin = git("rev-parse", "HEAD:extern/aurora")
    repo = git("rev-parse", "--path-format=absolute", "--git-common-dir")
    aurora = git("rev-parse", "--path-format=absolute", "--git-common-dir", cwd=os.path.join(ROOT, "extern", "aurora"))
    if git("status", "--porcelain", "--untracked-files=no", "--ignore-submodules=all"):
        print(f"linux_container: this checkout has uncommitted changes; the Linux build is of its commit "
              f"{head[:12]} only", flush=True)
    # (reset and cleaned each time: a build leaves nothing in it but Aurora's applied patches, which the
    # configure applies again, and the build folders, kept: build-*)
    script = r"""set -e
dest=$1 repo=$2 head=$3 aurora=$4 pin=$5 seed=$6
[ -d "$dest/.git" ] || git init -q "$dest"
cd "$dest"
git fetch -q --no-tags "$repo" "$head"
git -c advice.detachedHead=false checkout -q --force --detach "$head"
git clean -q -ffdx -e '/build-*'
[ -d extern/aurora/.git ] || { rm -rf extern/aurora; git init -q extern/aurora; }
git -C extern/aurora fetch -q --no-tags "$aurora" "$pin"
git -C extern/aurora -c advice.detachedHead=false checkout -q --force --detach "$pin"
git -C extern/aurora clean -q -ffdx
if [ -f "$seed" ]; then mkdir -p data && cp "$seed" data/; fi
echo "linux_container: $dest at $(git rev-parse --short HEAD), Aurora at $(git -C extern/aurora rev-parse --short HEAD)"
"""
    cmd = wsl_prefix() + ["bash", "-s", "--", dest, wsl_path(repo), head, wsl_path(aurora), pin,
                          wsl_path(os.path.join(ROOT, SEED))]
    if subprocess.run(cmd, input=script.encode()).returncode != 0:
        sys.exit("linux_container: the WSL checkout couldn't be brought to this commit (git in WSL: "
                 "apt-get install git)")
    return dest


def build_image(arch="amd64", root=ROOT):
    """The image (Ubuntu's packages: apt downloads, retried as local CI's
    downloading steps are)."""
    import local_ci
    port = f"{root}/tools/port"
    cmd = docker() + ["build", "--platform", f"linux/{arch}", "-t", image(arch),
                      "-f", f"{port}/linux-release.Dockerfile", port]
    if not local_ci.retrying(lambda: subprocess.run(cmd).returncode == 0, "docker build"):
        sys.exit("linux_container: the image's build failed")


def ccache_config(cache):
    """The cache's ccache.conf without base_dir, as a temporary file: a base_dir names the other system's
    paths, and the container's ccache stops at one that isn't absolute there"""
    conf = os.path.join(cache, "ccache.conf")
    lines = []
    if os.path.isfile(conf):
        with open(conf, encoding="utf-8") as f:
            lines = [ln for ln in f if ln.split("=")[0].strip() != "base_dir"]
    fd, path = tempfile.mkstemp(prefix="papercut-ccache-", suffix=".conf")
    with os.fdopen(fd, "w", encoding="utf-8", newline="\n") as f:
        f.writelines(ln.rstrip("\r\n") + "\n" for ln in lines)
    return path


def run(command, env=(), arch="amd64", mounts=()):
    """The command's exit status, run in the container (built if need be). mounts: (host folder, container
    path) pairs, mounted too."""
    if arch not in ARCHES:
        sys.exit(f"linux_container: no {arch} container (only {', '.join(ARCHES)})")
    src = wsl_checkout() if on_windows() else ROOT
    build_image(arch, src)
    args = docker() + ["run", "--rm", "--platform", f"linux/{arch}", "-v", f"{src}:/src", "-w", "/src"]
    for host, path in mounts:
        os.makedirs(host, exist_ok=True)
        args += ["-v", f"{host_path(host)}:{path}"]
    data = os.environ.get("TTYD_LOCAL_DATA")
    if data and os.path.isdir(data):
        data = host_path(data)
        args += ["-v", f"{data}:{data}", "-e", f"TTYD_LOCAL_DATA={data}"]
    # the host's shared dependency cache (tools/port/deps_cache) at /papercut-deps, so the builds in here
    # take their FetchContent sources and packages from it (and release.py stores what they had to download)
    # instead of downloading them all on every run; PAPERCUT_NODEPCACHE passes through
    if os.environ.get("PAPERCUT_NODEPCACHE", "") in ("", "0"):
        deps = os.environ.get("PAPERCUT_DEPS") or os.path.join(os.path.expanduser("~"), ".papercut-deps")
        os.makedirs(deps, exist_ok=True)
        args += ["-v", f"{host_path(deps)}:/papercut-deps", "-e", "PAPERCUT_DEPS=/papercut-deps"]
    else:
        args += ["-e", f"PAPERCUT_NODEPCACHE={os.environ['PAPERCUT_NODEPCACHE']}"]
    builds = os.environ.get("PAPERCUT_LINUX_BUILD_DIR")
    if builds:
        os.makedirs(builds, exist_ok=True)
        args += ["-v", f"{host_path(builds)}:/papercut-build", "-e", "PAPERCUT_BUILD_ROOT=/papercut-build"]
    cache = os.environ.get("PAPERCUT_CCACHE_DIR")
    conf = None
    if on_windows():
        if cache:
            print("linux_container: $PAPERCUT_CCACHE_DIR left out on Windows (ccache hangs on a Windows drive "
                  "in WSL); the container's ccache is in WSL", flush=True)
        cache = None
        args += ["-v", f"{os.environ.get('PAPERCUT_WSL_CCACHE') or WSL_CCACHE}:/papercut-ccache",
                 "-e", "CCACHE_DIR=/papercut-ccache", "-e", "CCACHE_MAXSIZE=5G",
                 "-e", "PAPERCUT_COMPILER_LAUNCHER=ccache"]
    if cache:
        os.makedirs(cache, exist_ok=True)
        conf = ccache_config(cache)
        args += ["-v", f"{host_path(cache)}:/papercut-ccache", "-v", f"{host_path(conf)}:/etc/papercut-ccache.conf:ro",
                 "-e", "CCACHE_DIR=/papercut-ccache", "-e", "CCACHE_CONFIGPATH=/etc/papercut-ccache.conf",
                 "-e", "PAPERCUT_COMPILER_LAUNCHER=ccache"]
    for e in env:
        args += ["-e", e]
    print("$", " ".join(args + [image(arch)] + list(command)), flush=True)
    try:
        return subprocess.run(args + [image(arch)] + list(command)).returncode
    finally:
        if conf:
            os.remove(conf)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--arch", choices=ARCHES, default="amd64", help="the container's architecture")
    ap.add_argument("--env", action="append", default=[], help="NAME=VALUE in the container")
    ap.add_argument("command", nargs=argparse.REMAINDER)
    a = ap.parse_args()
    command = a.command[1:] if a.command[:1] == ["--"] else a.command
    if not command:
        ap.error("no command")
    return run(command, a.env, a.arch)


if __name__ == "__main__":
    sys.exit(main())
