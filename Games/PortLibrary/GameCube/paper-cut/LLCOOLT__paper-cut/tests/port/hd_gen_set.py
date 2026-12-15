#!/usr/bin/env python3
"""A testpass user_gen script (tests/port/testpass/hd_textures_*.json): an HD textures set made at test time from
the tester's own disc by tests/port/hd_tool, the game's own preparing code without a window, into the fresh user
folder (nothing from the disc is committed).

  hd_gen_set.py DEST TREE MODE SCALE ONLY
      DEST   the set's folder (textures/_hd/<set>)
      TREE   the checkout whose build runs ({tree}): its build-pc-us-aurora/hd_tool and orig/G8ME01's disc image
      MODE   classic or hd (hd: the network on the GPU, with the checkout's weights)
      SCALE  2 or 4
      ONLY   disc path prefixes, comma-separated (a/a_mario,m/gor_01/)

A set is made once per hd_tool build, disc, mode, scale and ONLY, kept in local-docs/testpass/.hdset-cache (git-ignored;
$TTYD_HD_SET_CACHE elsewhere) and copied from there for the rows after it: a large set (every character's textures,
the skipzess_*hd rows) takes minutes to make.
"""
import glob
import hashlib
import os
import shutil
import subprocess
import sys


def main():
    if len(sys.argv) != 6:
        sys.exit(__doc__)
    dest, tree, mode, scale, only = sys.argv[1:]
    # $TTYD_HD_TOOL, else the newest hd_tool of the tree's US Aurora builds (build-pc-us-aurora, -b, a staged
    # -bs_<hash>...): it is EXCLUDE_FROM_ALL, so a build dir has it only once `ninja hd_tool` ran there
    name = "hd_tool.exe" if os.name == "nt" else "hd_tool"
    exe = os.environ.get("TTYD_HD_TOOL", "")
    if not exe:
        found = glob.glob(os.path.join(tree, "build-pc-us-aurora*", name))
        exe = max(found, key=os.path.getmtime) if found else os.path.join(tree, "build-pc-us-aurora", name)
    if not os.path.isfile(exe):
        sys.exit(f"no {exe}: build it first (ninja -C build-pc-us-aurora-b hd_tool, or set TTYD_HD_TOOL)")
    isos = sorted(glob.glob(os.path.join(tree, "orig", "G8ME01", "*.iso")))
    if not isos:
        sys.exit("no US disc image in orig/G8ME01")
    key = hashlib.sha1("|".join([os.path.abspath(exe), str(os.path.getmtime(exe)), os.path.abspath(isos[0]), mode,
                                 scale, only]).encode()).hexdigest()[:16]
    here = os.path.dirname(os.path.abspath(__file__))
    cache_root = os.environ.get("TTYD_HD_SET_CACHE") or os.path.join(here, "..", "..", "local-docs", "testpass",
                                                                     ".hdset-cache")
    cached = os.path.join(cache_root, key)
    if os.path.isfile(os.path.join(cached, ".done")):
        shutil.copytree(cached, dest, dirs_exist_ok=True, ignore=shutil.ignore_patterns(".done"))
        print(f"hd set from the cache {cached}")
        return
    made = cached + f".making{os.getpid()}"
    os.makedirs(made, exist_ok=True)
    cmd = [exe, "build", isos[0], made, mode, scale, "--only", only]
    if mode == "hd":
        cmd += ["--weights", os.path.join(tree, "port", "assets", "hd", "realesr-animevideov3.pcsr")]
    r = subprocess.run(cmd, capture_output=True, text=True)
    print(r.stdout.strip())
    if r.returncode != 0 or not any(f.startswith("tex1_") for f in os.listdir(made)):
        sys.exit(f"hd_tool build failed: {(r.stderr or r.stdout).strip()[-300:]}")
    open(os.path.join(made, ".done"), "w").close()
    try:
        os.replace(made, cached)  # (two rows making the same set at once: the first one in is kept)
    except OSError:
        cached = made
    shutil.copytree(cached, dest, dirs_exist_ok=True, ignore=shutil.ignore_patterns(".done"))


if __name__ == "__main__":
    main()
