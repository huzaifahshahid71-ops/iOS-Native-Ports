#!/usr/bin/env python3
"""Install the hash-pinned EE GCC candidate and its local Docker runtime.

Requires Python 3.12+ and a running Docker engine with linux/amd64 and i386
execution support.
Downloads only compiler tools; the user's game is never uploaded.
"""

import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tarfile
import urllib.request

ROOT = Path(__file__).resolve().parents[1]


def sha256(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def install(name, config, downloads):
    suffix = ".tar.xz" if config["archive_url"].endswith(".tar.xz") else ".tar.gz"
    archive = downloads / (name + suffix)
    if not archive.exists():
        if shutil.disk_usage(ROOT).free < 256 * 1024 * 1024:
            raise RuntimeError("At least 256 MiB free is needed to install these tools")
        temporary = archive.with_suffix(".part")
        print(f"Downloading {config['archive_url']}", flush=True)
        request = urllib.request.Request(config["archive_url"], headers={"User-Agent": "OpenBloodMoney"})
        try:
            with urllib.request.urlopen(request, timeout=60) as source, temporary.open("wb") as dest:
                shutil.copyfileobj(source, dest)
            if sha256(temporary) != config["archive_sha256"]:
                raise RuntimeError(f"Compiler archive checksum mismatch: {name}")
            temporary.replace(archive)
        finally:
            temporary.unlink(missing_ok=True)
    if sha256(archive) != config["archive_sha256"]:
        raise RuntimeError(f"Compiler archive has changed: {archive}")
    destination = ROOT / config["directory"]
    files = {}
    with tarfile.open(archive) as tar:
        for member in tar.getmembers():
            path = Path(member.name)
            if path.is_absolute() or ".." in path.parts or not (member.isdir() or member.isfile()):
                raise RuntimeError(f"Unexpected archive entry: {member.name}")
            if member.isfile():
                files[member.name] = hashlib.sha256(tar.extractfile(member).read()).hexdigest()
        if not destination.exists():
            destination.mkdir(parents=True)
            tar.extractall(destination, filter="data")
    for path, digest in files.items():
        if not (destination / path).is_file() or sha256(destination / path) != digest:
            raise RuntimeError(f"Installed compiler file differs from pinned archive: {name} {path}")
    return {"archive_sha256": config["archive_sha256"], "files": files}


def main():
    config = json.loads((ROOT / "tools/config/toolchain.json").read_text())
    subprocess.run(["docker", "info", "--format", "{{.Architecture}}"], check=True)
    downloads = ROOT / "tools/third_party/downloads"
    downloads.mkdir(parents=True, exist_ok=True)
    integrity = install(config["id"], config, downloads)
    alternates = {name: install(name, alternate, downloads) for name, alternate in config.get("alternates", {}).items()}
    if alternates:
        integrity["alternates"] = alternates
    (ROOT / "tools/config/toolchain-files.json").write_text(json.dumps(integrity, indent=2) + "\n")
    subprocess.run([
        "docker", "build", "--platform", "linux/amd64", "-t", config["image"],
        str(ROOT / "tools/runtime")
    ], check=True)
    for compiler in [config, *config.get("alternates", {}).values()]:
        subprocess.run([
            "docker", "run", "--rm", "--platform", "linux/amd64", "--network", "none",
            "--mount", f"type=bind,src={ROOT / compiler['directory']},dst=/opt/ee,readonly",
            config["image"], "/opt/ee/" + compiler["compiler"], "-v"
        ], check=True)
    print("Toolchain verified. Run make reference and make match.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, RuntimeError, subprocess.CalledProcessError) as error:
        print(f"setup: {error}", file=sys.stderr)
        sys.exit(1)

