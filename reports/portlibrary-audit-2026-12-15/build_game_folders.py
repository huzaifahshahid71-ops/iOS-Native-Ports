"""Create link-only game folders from catalog/ports.json.
Usage: python3 -I build_game_folders.py <repo_root>
Writes Games/PortLibrary/<Platform>/<slug>/{README.md,port.json} and Games/PortLibrary/README.md.
No upstream code or game data is copied.
"""
import json, os, sys, collections

ROOT = sys.argv[1]
p = json.load(open(os.path.join(ROOT, "catalog/ports.json"), encoding="utf-8"))
a = p["portlibrary_audit"]
R = p["upstream_repositories"]
PLAT = {"360": "Xbox360", "XBOX": "Xbox", "ONE": "XboxOne", "PS1": "PS1", "PS2": "PS2", "PS3": "PS3", "PS4": "PS4",
        "NSW": "Switch", "N64": "N64", "GC": "GameCube", "Wii": "Wii", "WiiU": "WiiU", "DS": "DS", "3DS": "3DS",
        "GB": "GameBoy", "GBC": "GameBoyColor", "GBA": "GameBoyAdvance", "SNES": "SNES", "SEGA": "Sega", "32X": "Sega32X",
        "DC": "Dreamcast", "ARC": "Arcade", "VITA": "PSVita", "PC": "PC", None: "Other"}
base = os.path.join(ROOT, "Games", "PortLibrary")
index = collections.defaultdict(list)
VLOG = {}
_vl = os.path.join(ROOT, "reports", "portlibrary-vendoring-2026-12-15.json")
if os.path.exists(_vl):
    VLOG = json.load(open(_vl))


def esc(s):
    return (s or "—").replace("|", "\\|")


for e in a["listings"]:
    plat = PLAT.get(e["platform_tag"], "Other")
    d = os.path.join(base, plat, e["slug"])
    os.makedirs(d, exist_ok=True)
    repos = {}
    for v in e["versions"]:
        for r in v["repositories"]:
            repos[r.lower()] = R.get(r.lower(), {"repository": r, "reachable": False})
    with open(os.path.join(d, "port.json"), "w", encoding="utf-8") as f:
        json.dump({"listing": e, "upstream_repositories": repos,
                   "integration": "vendored" if VLOG else "link-only", "source_of_truth": "catalog/ports.json"}, f, indent=2, ensure_ascii=False)
        f.write("\n")
    L = [f"# {e['game']}\n",
         f"PortLibrary listing: <{e['url']}> · Platform: {e['platform_tag'] or 'not stated'}\n",
         ("> **Copied upstream source.** Each linked repository's code is copied into this repository at the audited commit (paths below). "
          "Excluded: game data, IPAs, ROMs, disc images, console executables, keys, certificates, apparent recompiler output generated from game binaries, files over 45 MB, git submodules. "
          "Repositories that track IPAs or console executables are not copied. Build with your own legally obtained game files. Nothing below has been built or tested by this repository's maintainers.\n") if VLOG else
         ("> **Link-only entry.** No upstream source, game data, IPA, ROM, disc image, key or certificate is stored here. "
          "Build from the upstream repository with your own legally obtained game files. "
          "Nothing below has been built or tested by this repository's maintainers.\n"),
         "## Versions\n"]
    blocked = False
    for v in e["versions"]:
        ev = v["repository_evidence"] or {}
        c = v["developer_claims"]
        L.append(f"### {v['name']}\n")
        L.append(f"- Developer: {esc(v['developer'])}")
        L.append("- Upstream: " + (", ".join(f"[{r}](https://github.com/{r})" for r in v["repositories"]) or "**no source repository linked**"))
        for r in v["repositories"]:
            vl = VLOG.get(r.lower())
            if vl and vl.get("status") == "copied":
                rel = os.path.relpath(os.path.join(ROOT, vl["destination"]), d)
                ex = sum(vl["excluded"].values())
                L.append(f"- Copied source: [`{rel}`]({rel}/) ({vl['copied']} files copied, {ex} excluded)")
            elif vl:
                L.append(f"- Source for {r}: **not copied** — {vl.get('status')}")
        rec = repos.get(v["repositories"][0].lower()) if v["repositories"] else None
        if rec and rec.get("original_upstream_per_readme"):
            o = rec["original_upstream_per_readme"]["repository"]
            L.append(f"- Original upstream (per README): [{o}](https://github.com/{o})")
        L.append(f"- Classification: `{v['classification']}` ({esc(v['technique_as_described'])})")
        L.append(f"- Listed version: {esc(v['listed_version'])}")
        if ev:
            L.append(f"- Repository license file: {esc(', '.join(ev['license_detected'] or []))}"
                     + (f" (PortLibrary states {c['license_stated_on_portlibrary']}; **mismatch**)" if ev.get("license_claim_mismatch") else ""))
            L.append(f"- Build status: {esc(ev['build_status'])}")
            if ev.get("deployment_targets_in_build_files"):
                L.append(f"- iOS deployment target(s) in build files: {', '.join(ev['deployment_targets_in_build_files'])}")
            if ev.get("import_blocker"):
                blocked = True
                L.append(f"- ⚠ {ev['import_blocker']}")
        L.append(f"- Developer claims — min iOS: {esc(c['minimum_ios'])}; architecture: {esc(c['architecture'])}; devices: {esc(c['reported_devices'])}")
        if c.get("notes"):
            L.append(f"- Notes (claimed): {esc(c['notes'])}")
        L.append("")
    L.append("Full evidence: [`port.json`](port.json) · audit: [report](../../../../reports/portlibrary-audit-2026-12-15.md)\n")
    open(os.path.join(d, "README.md"), "w", encoding="utf-8").write("\n".join(L))
    v0 = e["versions"][0]
    index[plat].append((e, v0, blocked))

L = ["# PortLibrary games (link-only)\n",
     f"One folder per [PortLibrary](https://portlibrary.com/library/) listing ({len(a['listings'])} games), grouped by original platform. "
     "Each folder holds a `README.md` and a `port.json` record pointing to the upstream repositories.\n",
     ("Each folder holds a **copy of its upstream repositories' code** at the audited commit (repositories used by several games live in `_shared/`), with an `UPSTREAM.md` naming the source and commit. "
      "Excluded from every copy: game data, IPAs, ROMs, disc images, console executables, keys, certificates, apparent recompiler output generated from game binaries, files over 45 MB, git submodules. "
      "The 6 repositories that track IPAs or console executables are not copied. Per-repository counts: `reports/portlibrary-vendoring-2026-12-15.json`. "
      "**Licensing:** 34 copied repositories have no license file, so their authors granted no redistribution right; every copy keeps its upstream license files and each upstream's own terms apply.\n") if VLOG else
     ("These folders **do not contain upstream source code**.\n"),
     "These folders are separate from the Xbox 360 imports in `Games/` and are not touched by the `sync-upstream` workflow.\n"]
for plat in sorted(index):
    L.append(f"## {plat} ({len(index[plat])})\n")
    L.append("| Game | Main upstream | Classification | |\n|---|---|---|---|")
    for e, v, blocked in sorted(index[plat], key=lambda x: x[0]["game"].lower()):
        up = f"[{v['repositories'][0]}](https://github.com/{v['repositories'][0]})" if v["repositories"] else "none linked"
        more = f" +{len(e['versions']) - 1}" if len(e["versions"]) > 1 else ""
        L.append(f"| [{esc(e['game'])}]({plat}/{e['slug']}/) | {up}{more} | {v['classification']} | {'⚠' if blocked else ''} |")
    L.append("")
L.append("⚠ = a linked repository tracks material that must not be imported (IPAs, console executables).\n")
open(os.path.join(base, "README.md"), "w", encoding="utf-8").write("\n".join(L))
print(sum(len(v) for v in index.values()), {k: len(v) for k, v in index.items()})
