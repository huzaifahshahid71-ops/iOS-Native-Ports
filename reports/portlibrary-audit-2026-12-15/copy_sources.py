"""Copy upstream working trees into Games/PortLibrary, excluding proprietary game material.
Usage: python3 -I copy_sources.py <repo_root> <upstream_dir> <log_json>
- Repos used by one listing  -> Games/PortLibrary/<Platform>/<slug>/<owner>__<repo>/
- Repos used by several      -> Games/PortLibrary/_shared/<owner>__<repo>/
Excluded: .git, IPA/console executables/ROMs/disc images/keys/certificates/game archives,
paths that look like recompiler output generated from game binaries, files > 45 MB.
Nothing is executed.
"""
import json, os, re, shutil, sys, collections

ROOT, UP, LOG = sys.argv[1:4]
p = json.load(open(os.path.join(ROOT, "catalog/ports.json"), encoding="utf-8"))
a = p["portlibrary_audit"]
PLAT = {"360": "Xbox360", "XBOX": "Xbox", "ONE": "XboxOne", "PS1": "PS1", "PS2": "PS2", "PS3": "PS3", "PS4": "PS4",
        "NSW": "Switch", "N64": "N64", "GC": "GameCube", "Wii": "Wii", "WiiU": "WiiU", "DS": "DS", "3DS": "3DS",
        "GB": "GameBoy", "GBC": "GameBoyColor", "GBA": "GameBoyAdvance", "SNES": "SNES", "SEGA": "Sega", "32X": "Sega32X",
        "DC": "Dreamcast", "ARC": "Arcade", "VITA": "PSVita", "PC": "PC", None: "Other"}
BAD_EXT = {".ipa", ".iso", ".xiso", ".chd", ".rvz", ".wbfs", ".gcm", ".cso", ".xex", ".xbe", ".nsp", ".xci", ".wua",
           ".z64", ".n64", ".v64", ".sfc", ".smc", ".gba", ".gbc", ".gb", ".nds", ".3ds", ".cci", ".p12",
           ".mobileprovision", ".cer", ".rsdk", ".mpq", ".wad", ".grp", ".pak", ".dol", ".rpx", ".elf", ".self", ".sprx", ".pkg"}
KEEP_PKG = re.compile(r"tolua/.*\.pkg$", re.I)
BAD_NAME = re.compile(r"^(prod\.keys|title\.keys|keys\.txt|default\.xex|default\.xbe|eboot\.bin|game\.win|data\.win|main\.dol)$", re.I)
GENERATED = re.compile(r"(ppc_recomp|ppc_func|recompiled_funcs|(^|/)funcs/|(^|/)generated/|_recomp\.(c|cpp)$|sub_[0-9A-Fa-f]{8}|rexglue_gen|xenon_recomp_out|(^|/)lifted/)")
MAX = 45 * 1024 * 1024

users = collections.defaultdict(list)
for e in a["listings"]:
    for v in e["versions"]:
        for r in v["repositories"]:
            key = r.lower()
            if (e["slug"], PLAT.get(e["platform_tag"], "Other")) not in users[key]:
                users[key].append((e["slug"], PLAT.get(e["platform_tag"], "Other")))

updirs = {d.lower().replace("__", "/"): d for d in os.listdir(UP) if not d.startswith(".")}
HEADS = {}
for line in open("/home/claude/work/heads.txt"):
    k, v = line.split()
    HEADS[k.lower().replace("__", "/")] = v
log = {}
for key, lst in sorted(users.items()):
    src_name = updirs.get(key)
    entry = {"listings": [s for s, _ in lst], "copied": 0, "excluded": collections.Counter(), "excluded_samples": []}
    log[key] = entry
    if not src_name:
        entry["status"] = "no local clone"
        continue
    src = os.path.realpath(os.path.join(UP, src_name))
    rec = p["upstream_repositories"].get(key, {})
    if rec.get("import_blocker"):
        entry["status"] = "skipped: " + rec["import_blocker"]
        continue
    if len(lst) > 1:
        dest = os.path.join(ROOT, "Games", "PortLibrary", "_shared", src_name)
    else:
        slug, plat = lst[0]
        dest = os.path.join(ROOT, "Games", "PortLibrary", plat, slug, src_name)
    entry["destination"] = os.path.relpath(dest, ROOT)
    if os.path.exists(dest):
        shutil.rmtree(dest)
    for dirpath, dirnames, filenames in os.walk(src):
        dirnames[:] = [d for d in dirnames if d != ".git"]
        rel_dir = os.path.relpath(dirpath, src)
        for fn in filenames:
            rel = os.path.normpath(os.path.join(rel_dir, fn)) if rel_dir != "." else fn
            if rel in (".checkout_done", ".checkout_err", ".checkout_fail"):
                continue
            full = os.path.join(dirpath, fn)
            ext = os.path.splitext(fn)[1].lower()
            reason = None
            if os.path.islink(full):
                reason = "symlink"
            elif ext in BAD_EXT and not KEEP_PKG.search(rel):
                reason = f"proprietary/game file type {ext}"
            elif BAD_NAME.match(fn):
                reason = "proprietary executable/key name"
            elif GENERATED.search(rel.replace(os.sep, "/")):
                reason = "possible recompiler output from game binaries"
            elif os.path.getsize(full) > MAX:
                reason = "file over 45 MB"
            if reason:
                entry["excluded"][reason] += 1
                if len(entry["excluded_samples"]) < 8:
                    entry["excluded_samples"].append(rel)
                continue
            out = os.path.join(dest, rel)
            os.makedirs(os.path.dirname(out), exist_ok=True)
            shutil.copyfile(full, out)
            entry["copied"] += 1
    head = HEADS.get(key, "")
    with open(os.path.join(dest, "UPSTREAM.md"), "w", encoding="utf-8") as f:
        f.write(f"# Vendored copy of {key}\n\nSource: https://github.com/{updirs[key].replace('__', '/')} @ `{head}` (copied 2026-12-15).\n\n"
                "Copied from the upstream repository's default branch. The upstream license file(s) in this folder apply to this code. "
                "Game files are not included; files matching proprietary game formats, keys/certificates, apparent recompiler output generated "
                "from game binaries, and files over 45 MB were excluded (see `reports/portlibrary-vendoring-2026-12-15.json`). "
                "Git submodules were not fetched.\n")
    entry["status"] = "copied"
    entry["excluded"] = dict(entry["excluded"])

for k, v in log.items():
    if isinstance(v["excluded"], collections.Counter):
        v["excluded"] = dict(v["excluded"])
json.dump(log, open(LOG, "w"), indent=1)
c = collections.Counter(v["status"][:20] for v in log.values())
print(c, sum(v["copied"] for v in log.values()))
