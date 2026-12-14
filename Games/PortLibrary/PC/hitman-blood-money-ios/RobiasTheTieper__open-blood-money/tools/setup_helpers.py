#!/usr/bin/env python3
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tarfile
import urllib.request

ROOT = Path(__file__).resolve().parents[1]
HELPERS = ROOT / "tools/third_party/helpers"
VENV = ROOT / "tools/third_party/venv"


def sha256(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def download(url, destination, expected):
    if destination.exists() and sha256(destination) == expected:
        return
    partial = destination.with_suffix(".part")
    request = urllib.request.Request(url, headers={"User-Agent": "OpenBloodMoney"})
    with urllib.request.urlopen(request, timeout=60) as source, partial.open("wb") as target:
        shutil.copyfileobj(source, target)
    if sha256(partial) != expected:
        partial.unlink()
        raise RuntimeError(f"Checksum mismatch for {url}")
    partial.replace(destination)


def install_uv(config):
    archive = HELPERS / "uv.tar.gz"
    download(config["uv_url"], archive, config["uv_sha256"])
    with tarfile.open(archive) as tar:
        tar.extractall(HELPERS, filter="data")
    return next(HELPERS.glob("uv-*/uv"))


def uv_environment():
    return dict(os.environ, UV_CACHE_DIR=str(HELPERS / "uv-cache"),
                UV_PYTHON_INSTALL_DIR=str(HELPERS / "python"))


def install_venv(uv, config):
    environment = uv_environment()
    if not (VENV / "bin/python").exists():
        subprocess.run([str(uv), "venv", "-q", "--python", config["python"], str(VENV)], check=True, env=environment)
    subprocess.run([str(uv), "pip", "install", "-q", "--python", str(VENV / "bin/python"), *config["packages"],
                    "-r", str(ROOT / "tools/docs-requirements.txt")], check=True, env=environment)


def install_m2c(config):
    checkout = HELPERS / "m2c"
    if not checkout.exists():
        subprocess.run(["git", "clone", "-q", config["m2c_url"], str(checkout)], check=True)
    subprocess.run(["git", "-C", str(checkout), "fetch", "-q", "origin"], check=True)
    subprocess.run(["git", "-C", str(checkout), "checkout", "-q", config["m2c_commit"]], check=True)


def main():
    config = json.loads((ROOT / "tools/config/helpers.json").read_text())
    HELPERS.mkdir(parents=True, exist_ok=True)
    install_venv(install_uv(config), config)
    install_m2c(config)
    subprocess.run([str(VENV / "bin/python"), "-c", "import rabbitizer, pycparser, capstone"], check=True)
    print(f"Helpers ready: {VENV / 'bin/python'} and {HELPERS / 'm2c'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
