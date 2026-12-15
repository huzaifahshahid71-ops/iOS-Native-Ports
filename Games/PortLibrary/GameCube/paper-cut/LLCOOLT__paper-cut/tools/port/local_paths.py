"""This machine's own paths for the dev tools, from a git-ignored settings file (paths.env).

Importing this module reads the first paths.env it finds and sets os.environ for each of its keys that is not
already set (a variable set in the shell always wins), so the tool and every process it starts see the same
values. Search order:
  1. $PAPERCUT_LOCAL_ENV (a file)
  2. <this checkout>/local-docs/paths.env
  3. <the main checkout>/local-docs/paths.env (found with git rev-parse --git-common-dir, so every worktree
     shares one file)
No file: nothing happens. local-docs/ is git-ignored, so the file is never committed.

paths.env: KEY=VALUE lines; blank lines and lines starting with # are skipped; a value may be quoted.
The keys the tools read: PAPERCUT_DOCS, PAPERCUT_GOLDEN_DIR, TTYD_REMAKE_ROMFS, TTYD_REMAKE_DUMP,
PAPERCUT_REMAKE_DIR, PAPERCUT_TEST_MODS, PAPERCUT_GIFSICLE, PAPERCUT_REVIEW_QUEUE, TTYD_ISO,
REMAKE_GATES_TESTPASS (each tool's help says what it is for)."""
import os
import subprocess

_HERE = os.path.dirname(os.path.abspath(__file__))
_REPO = os.path.normpath(os.path.join(_HERE, "..", ".."))


def _main_checkout():
    try:
        out = subprocess.run(["git", "-C", _REPO, "rev-parse", "--path-format=absolute", "--git-common-dir"],
                             capture_output=True, text=True, timeout=10)
    except (OSError, subprocess.SubprocessError):
        return None
    common = out.stdout.strip() if out.returncode == 0 else ""
    return os.path.dirname(os.path.normpath(common)) if common else None


def _candidates():
    env = os.environ.get("PAPERCUT_LOCAL_ENV", "")
    if env:
        yield env
    yield os.path.join(_REPO, "local-docs", "paths.env")
    main = _main_checkout()
    if main:
        yield os.path.join(main, "local-docs", "paths.env")


def _read(path):
    values = {}
    with open(path, encoding="utf-8-sig") as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("#") or "=" not in line:
                continue
            key, value = line.split("=", 1)
            key, value = key.strip(), value.strip()
            if len(value) >= 2 and value[0] == value[-1] and value[0] in "\"'":
                value = value[1:-1]
            if key:
                values[key] = value
    return values


def load():
    """the file read (or None); sets only keys not already in os.environ"""
    for path in _candidates():
        if os.path.isfile(path):
            for key, value in _read(path).items():
                if key not in os.environ:
                    os.environ[key] = value
            return path
    return None


LOADED = load()
