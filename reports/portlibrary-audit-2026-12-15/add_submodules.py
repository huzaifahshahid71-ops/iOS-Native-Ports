"""Register every upstream (except import-blocked ones) as a git submodule inside its game folder.
Usage: python3 -I add_submodules.py <repo_root> <heads.txt> <log_json>
Uses `git update-index --cacheinfo 160000,<sha>,<path>` plus .gitmodules entries, so nothing is downloaded or executed.
"""
import json, os, subprocess, sys, collections

ROOT, HEADS, LOG = sys.argv[1:4]
p = json.load(open(os.path.join(ROOT, "catalog/ports.json"), encoding="utf-8"))
a, R = p["portlibrary_audit"], p["upstream_repositories"]
PLAT = {"360": "Xbox360", "XBOX": "Xbox", "ONE": "XboxOne", "PS1": "PS1", "PS2": "PS2", "PS3": "PS3", "PS4": "PS4",
        "NSW": "Switch", "N64": "N64", "GC": "GameCube", "Wii": "Wii", "WiiU": "WiiU", "DS": "DS", "3DS": "3DS",
        "GB": "GameBoy", "GBC": "GameBoyColor", "GBA": "GameBoyAdvance", "SNES": "SNES", "SEGA": "Sega", "32X": "Sega32X",
        "DC": "Dreamcast", "ARC": "Arcade", "VITA": "PSVita", "PC": "PC", None: "Other"}
heads = {}
for line in open(HEADS):
    s, sha = line.split()
    heads[s.lower().replace("__", "/")] = (s, sha)

users = collections.defaultdict(list)
for e in a["listings"]:
    for v in e["versions"]:
        for r in v["repositories"]:
            t = (e["slug"], PLAT.get(e["platform_tag"], "Other"))
            if t not in users[r.lower()]:
                users[r.lower()].append(t)

log, gm = {}, []
existing = open(os.path.join(ROOT, ".gitmodules")).read() if os.path.exists(os.path.join(ROOT, ".gitmodules")) else ""
for key, lst in sorted(users.items()):
    rec = R.get(key, {})
    if rec.get("import_blocker"):
        log[key] = {"status": "skipped", "reason": rec["import_blocker"]}
        continue
    if key not in heads:
        log[key] = {"status": "skipped", "reason": "no clone"}
        continue
    s, sha = heads[key]
    if len(lst) > 1:
        path = f"Games/PortLibrary/_shared/{s}"
    else:
        path = f"Games/PortLibrary/{lst[0][1]}/{lst[0][0]}/{s}"
    url = f"https://github.com/{s.replace('__', '/', 1)}"
    subprocess.run(["git", "-C", ROOT, "update-index", "--add", "--cacheinfo", f"160000,{sha},{path}"], check=True)
    if f'[submodule "{path}"]' not in existing:
        gm.append(f'[submodule "{path}"]\n\tpath = {path}\n\turl = {url}\n\tshallow = true\n')
    log[key] = {"status": "submodule", "path": path, "url": url, "commit": sha, "listings": [x[0] for x in lst]}

with open(os.path.join(ROOT, ".gitmodules"), "a", encoding="utf-8") as f:
    f.write("".join(gm))
json.dump(log, open(LOG, "w"), indent=1)
print(collections.Counter(v["status"] for v in log.values()))
