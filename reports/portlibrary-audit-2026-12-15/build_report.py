"""Render the PortLibrary audit report (Markdown) from catalog/ports.json.
Usage: python3 -I build_report.py <ports.json> <report.md> <suitable.json>
"""
import json, sys, collections

P, OUT, SUIT = sys.argv[1:4]
p = json.load(open(P, encoding="utf-8"))
a = p["portlibrary_audit"]
R = p["upstream_repositories"]


def esc(s):
    return (s or "").replace("|", "\\|").replace("\n", " ")


def repo_link(r):
    return f"[{r}](https://github.com/{r})"


def lic(rec):
    if not rec or not rec.get("reachable"):
        return "n/a"
    return ", ".join(rec["license"]["detected_from_license_text"])


def short_build(s):
    return {
        "source with iOS build files and macOS CI workflow (CI results not checked)": "src + iOS build + macOS CI",
        "source with iOS build files (manual build; not reproduced here)": "src + iOS build files",
        "build scripts/overlay over separately fetched upstream (not reproduced here)": "overlay/scripts over upstream",
        "source present but no iOS project/toolchain files detected": "src, no iOS build files found",
        "no-source-build (no build source in repository)": "no buildable source",
        "no-source-build (prebuilt IPAs only)": "prebuilt IPAs only",
        "patch-only (requires a separate upstream and toolchain)": "patch only",
        "repository-unavailable": "unavailable",
        "CI workflow builds upstream source (workflow not run here)": "CI builder for upstream",
    }.get(s, s)


L = []
w = L.append
cls = a["classification_counts"]
versions = [(e, v) for e in a["listings"] for v in e["versions"]]
reach = [r for r in R.values() if r.get("reachable")]
w("# PortLibrary full audit — 2026-12-15\n")
w("Source: <https://portlibrary.com/library/>. Machine-readable data: [`catalog/ports.json`](../catalog/ports.json) "
  "(`portlibrary_audit` and `upstream_repositories`).\n")
w("> **Nothing in this audit was built or run on an iOS device.** Every device, performance, minimum-iOS and "
  "compatibility statement below is a developer or PortLibrary claim unless it is labelled as repository evidence "
  "(read from the upstream repository's own files). `independently_verified` is `false` for every entry.\n")
w("## Summary\n")
w(f"- Website listings: **{a['listing_count']}**; listed versions/variants: **{a['version_count']}**.")
w(f"- Versions with a linked source repository: **{sum(1 for _, v in versions if v['source_available'])}**; without one: "
  f"**{sum(1 for _, v in versions if not v['source_available'])}**.")
w(f"- Distinct upstream repositories inspected: **{len(R)}** (all reachable: {len(reach) == len(R)}).")
w("- Classification of versions: " + ", ".join(f"{k} {v}" for k, v in sorted(cls.items(), key=lambda x: -x[1])) + ".")
bs = collections.Counter(short_build(v["repository_evidence"]["build_status"]) for _, v in versions if v["repository_evidence"])
w("- Build status of linked repositories (by version): " + ", ".join(f"{k} {v}" for k, v in bs.most_common()) + ".")
w("- Integration decision for every entry: **link-only**. No submodules were added (see [Integration decision](#integration-decision)).\n")

w("## Classification key\n")
w("| Value | Meaning in this audit |\n|---|---|")
w("| native-ios-port | Existing open-source engine/game source compiled for iOS (source port). |")
w("| static-recompilation | Original console/PC machine code translated ahead of time to C/C++ (XenonRecomp, ReXGlue, N64Recomp, PS2Recomp, ps3recomp, xboxrecomp …). |")
w("| decompilation | Game rebuilt from a matching or functional decompilation (e.g. HarbourMasters ports, OpenGOAL, zeldaret). |")
w("| engine-reimplementation | Clean-room or reverse-engineered replacement engine using user-supplied data (OpenMW, VCMI, ScummVM …). |")
w("| compatibility-runtime | Runs original binaries/data through a runtime layer: NXNative-style Switch runtimes, FEXCore/shadPS4, embedded emulator cores (MAME, PCSX ReARMed, Flycast, LakeSnes), GameMaker runner. |")
w("| experimental-proof-of-concept | Self-described proof of concept, or the linked repository has no buildable source (README-only or IPA-only). |\n")
w("Classification follows the technique described on PortLibrary and in the upstream README; it was not established by reading the code.\n")

w("## Complete inventory\n")
w("Min iOS: **claim** = PortLibrary/developer statement; **build** = deployment target found in the repository's build files. "
  "License = text of the repository's top-level license file (code only, never the game). Where several build-file targets are listed, all distinct values found are shown; some may belong to bundled dependencies.\n")
w("| # | Game | Plat. | Version / project | Developer | Upstream repository | Class | License (detected) | Build status | Min iOS claim / build |")
w("|---|---|---|---|---|---|---|---|---|---|")
n = 0
for e in a["listings"]:
    for v in e["versions"]:
        n += 1
        ev = v["repository_evidence"]
        rec = R.get(v["repositories"][0].lower()) if v["repositories"] else None
        repo = "<br>".join(repo_link(r) for r in v["repositories"]) if v["repositories"] else "**none linked**"
        build = short_build(ev["build_status"]) if ev else "no source"
        if ev and ev.get("import_blocker"):
            build += " ⚠"
        mi = v["developer_claims"]["minimum_ios"] or "—"
        bt = ", ".join(ev["deployment_targets_in_build_files"]) if ev and ev.get("deployment_targets_in_build_files") else "—"
        w(f"| {n} | [{esc(e['game'])}]({e['url']}) | {esc(e['platform_tag'] or '—')} | {esc(v['name'])} | {esc(v['developer'] or '—')} | "
          f"{repo} | {v['classification']} | {esc(lic(rec))} | {build} | {esc(mi)} / {esc(bt)} |")
w("\n⚠ = the repository tracks files that must never be imported here (see the license audit).\n")

# ---------------- license audit
w("## License audit\n")
lc = collections.Counter(", ".join(r["license"]["detected_from_license_text"]) for r in reach)
w("### Licenses detected across the inspected repositories\n")
w("| License (from license-file text) | Repositories |\n|---|---|")
for k, v in lc.most_common():
    w(f"| {esc(k)} | {v} |")
w("\n`none-found` means no top-level LICENSE/COPYING/UNLICENSE file exists; without one, no redistribution or modification right is granted. "
  "`unrecognised-text` means a license file exists but did not match a standard text and needs manual reading.\n")
none = sorted(r["repository"] for r in reach if r["license"]["detected_from_license_text"] == ["none-found"])
w(f"### Repositories with no license file ({len(none)})\n")
w(", ".join(repo_link(r) for r in none) + "\n")
nc = sorted(r["repository"] for r in reach if r["license"]["noncommercial_terms_present"])
w("### Non-OSI or non-commercial terms present in the license file\n")
w(", ".join(repo_link(r) for r in nc) + "\n")
w("Fallout 1/2 CE use the Sustainable Use License; DevilutionX's license file carries additional terms for Blizzard-derived material; "
  "OpenD2K's license file also includes CC BY-NC text. These are not plain OSI licenses and need case-by-case review.\n")
w("### PortLibrary license claims that disagree with the repository\n")
w("| Listing | PortLibrary states | Repository license file |\n|---|---|---|")
for e, v in versions:
    ev = v["repository_evidence"]
    if ev and ev.get("license_claim_mismatch"):
        w(f"| {esc(e['game'])} — {esc(v['name'])} | {esc(v['developer_claims']['license_stated_on_portlibrary'])} | {esc(', '.join(ev['license_detected']))} |")
w("")
w("### Third-party dependencies\n")
subs = [(r["repository"], r["dependencies"]["git_submodules"]) for r in reach if r["dependencies"]["git_submodules"]]
w(f"{len(subs)} repositories declare git submodules; {sum(1 for r in reach if r['license']['nested_license_files'])} contain nested license files "
  "(vendored third-party code). The per-repository lists are in `upstream_repositories[*].dependencies` and `license.nested_license_files`. "
  "Most static recompilations depend on a recompiler/runtime (ReXGlue SDK, XenonRecomp, N64Recomp/N64ModernRuntime, RT64, PS2Recomp, ps3recomp), "
  "MoltenVK, SDL and ImGui, each under its own license.\n")
w("| Repository | Submodules |\n|---|---|")
for repo, s in sorted(subs):
    w(f"| {repo_link(repo)} | {esc(', '.join(x.replace('https://github.com/', '') for x in s[:8]))}{' …' if len(s) > 8 else ''} |")
w("")
w("### Content blockers — never import\n")
w("These repositories track IPA files, console executables or similar material in their git tree. They stay link-only and are not suitable as submodules.\n")
w("| Repository | Flagged paths (sample) |\n|---|---|")
for r in sorted(reach, key=lambda x: x["repository"].lower()):
    if r.get("import_blocker"):
        w(f"| {repo_link(r['repository'])} | {esc(', '.join(r['content_risk']['high_risk_files'][:4]))} |")
w("\nRepositories whose tree contains many paths that look like recompiler output (possible generated proprietary game code): " +
  ", ".join(repo_link(r["repository"]) for r in sorted(reach, key=lambda x: x["repository"].lower()) if r["content_risk"]["generated_code_note"]) +
  ". This is a path heuristic and needs manual confirmation.\n")

# ---------------- missing
w("## Missing or unavailable repositories\n")
w("| Listing / repository | Developer | Reason |\n|---|---|---|")
for m in a["missing_or_unavailable"]:
    if "slug" in m:
        w(f"| [{esc(m['game'])} — {esc(m['version'])}](https://portlibrary.com/port/{m['slug']}/) {('(' + repo_link(m['repository']) + ')') if m.get('repository') else ''} | {esc(m.get('developer') or '—')} | {esc(m['reason'])} |")
    else:
        refs = ", ".join(m["referenced_by"][:3])
        w(f"| `{m['repository']}` | — | {esc(m['reason'])}{'; referenced by ' + esc(refs) if refs else ''} |")
w("")

# ---------------- suitability
suitable = []
for r in reach:
    if (r["repository_shape"] == "source tree" and r["license"]["osi_approved_only"] and not r.get("import_blocker")
            and not r["content_risk"]["generated_code_note"] and not r["content_risk"]["needs_review_files"] and r["ios_build_evidence"] and (r["head_commit_date"] or "") >= "2026-06-01"):
        suitable.append(r["repository"])
by_repo_class = {}
for e, v in versions:
    for rr in v["repositories"]:
        by_repo_class.setdefault(rr.lower(), (v["classification"], e["game"], e["platform_tag"]))
w("## Projects suitable for future iOS adaptation work\n")
w("Screened automatically, then grouped. Criteria: full source tree in the repository; top-level license is OSI-approved only; "
  "no IPA, console-executable, ROM, key or game-archive paths tracked (including ones needing review); no large set of recompiler-output paths; iOS build files present; commit activity since 2026-06-01. "
  "Passing the screen does **not** mean the iOS build was reproduced or the game works; it means the project is a reasonable candidate for review, "
  "link tracking, and (after maintainer review) a possible submodule.\n")
groups = collections.defaultdict(list)
for repo in sorted(suitable, key=str.lower):
    c, g, plat = by_repo_class.get(repo.lower(), ("?", "?", "?"))
    groups[c].append((repo, g, plat, ", ".join(R[repo.lower()]["license"]["detected_from_license_text"])))
for c in ["engine-reimplementation", "decompilation", "native-ios-port", "static-recompilation", "compatibility-runtime", "experimental-proof-of-concept"]:
    if not groups.get(c):
        continue
    w(f"### {c} ({len(groups[c])})\n")
    w("| Repository | Game | Platform | License |\n|---|---|---|---|")
    for repo, g, plat, li in groups[c]:
        w(f"| {repo_link(repo)} | {esc(g)} | {esc(plat or '—')} | {esc(li)} |")
    w("")
w("Xbox 360 static recompilations in the list above follow the same ReXGlue/XenonRecomp pattern as this repository's `Games/` imports, "
  "but each still needs the user's own disc and locally generated code; nothing generated from game binaries may be committed here.\n")

w("## Integration decision\n")
w("- Every PortLibrary entry is recorded as `link-only` in `catalog/ports.json`.")
w("- No git submodules were added. A submodule pins and redistributes a pointer to third-party code inside this repository's checkout; "
  "it was only to be used where redistribution and maintenance requirements are satisfied. Those requirements were not met in this pass because "
  "no upstream iOS build was reproduced, licenses were detected heuristically, and maintainer review of each candidate has not happened.")
w("- Repositories in *Content blockers* must not become submodules under any circumstances.")
w("- The existing Xbox 360 `Games/` projects, `README.md` tables and the `sync-upstream` workflow were not changed.\n")

w("## Method and limitations\n")
for m in a["method"] + a["limitations"]:
    w(f"- {m}")
w("- PortLibrary pages were read through a summarising fetch model. Fields such as version, minimum iOS and tested devices may contain extraction errors; "
  "each listing URL is recorded so any field can be re-checked against the page.")
w("- Releases: the GitHub API was blocked, so GitHub Releases (and attached IPAs) were not enumerated; `git_tag_count` is recorded instead.")
w("- Original-upstream links come from README wording such as \"fork of\" or \"based on\" and were confirmed to exist with `git ls-remote`; "
  "the GitHub fork relationship itself was not verified.")

open(OUT, "w", encoding="utf-8").write("\n".join(L) + "\n")
json.dump(sorted(suitable, key=str.lower), open(SUIT, "w"), indent=1)
print(n, len(suitable), {k: len(v) for k, v in groups.items()})
