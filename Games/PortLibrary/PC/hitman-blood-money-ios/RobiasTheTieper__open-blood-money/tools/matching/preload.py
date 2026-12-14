"""A library preloaded into the compiler container, pinned in tools/config/toolchain.json."""

import hashlib
import json
from pathlib import Path
import shutil
import subprocess

LIBRARY = "libopenblood_preload.so"


def host_compiler():
    for name in ("clang", "gcc", "cc"):
        if shutil.which(name):
            return name
    raise ValueError("compiler_preload needs clang or gcc on the host")


def build_library(library, source, flags):
    library.parent.mkdir(parents=True, exist_ok=True)
    partial = library.with_suffix(".partial")
    subprocess.run([host_compiler(), *flags, "-O1", "-shared", "-fPIC", "-nostdlib", "-fno-builtin",
                    "-o", str(partial), *source], check=True)
    partial.replace(library)


def compiler_preload(root):
    toolchain = json.loads((root / "tools/config/toolchain.json").read_text())
    preload = toolchain.get("compiler_preload")
    if not preload:
        return []
    source = root / preload["source"]
    if hashlib.sha256(source.read_bytes()).hexdigest() != preload["sha256"]:
        raise ValueError(f"{preload['source']} does not match compiler_preload.sha256 in tools/config/toolchain.json")
    directory = root / "build/runtime" / preload["sha256"][:16]
    shim = directory / "lib32" / LIBRARY
    stub = directory / "lib/x86_64-linux-gnu" / LIBRARY
    if not shim.is_file():
        build_library(shim, [str(source)], ["-m32"])
    if not stub.is_file():
        build_library(stub, ["-x", "c", "/dev/null"], [])
    return ["-e", f"LD_PRELOAD=/work/{directory.relative_to(root)}/$LIB/{LIBRARY}"]
