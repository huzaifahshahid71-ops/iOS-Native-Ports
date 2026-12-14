"""Build the PortLibrary audit sections of catalog/ports.json from collected evidence.
Usage: python3 -I build_catalog.py <workdir> <ports.json>
Inputs (all produced earlier in this audit, text only):
  inventory.psv  title|platform|subtitle|slug|tag          (205 website listings)
  details.psv    slug|version|repos|developer|type|ver|min_ios|arch|devices|license_claim|notes
  upstream.json  per-repository evidence gathered with git + raw file reads
  refs_status.txt  OK/MISSING for repositories referenced from READMEs
"""
import json, re, sys, os, datetime

W, PORTS = sys.argv[1], sys.argv[2]
AUDIT_DATE = "2026-12-15"


def psv(name, n):
    rows = []
    for line in open(os.path.join(W, name), encoding="utf-8"):
        line = line.rstrip("\n")
        if not line:
            continue
        parts = line.split("|")
        parts += [""] * (n - len(parts))
        rows.append([p.strip() for p in parts[:n]])
    return rows


inventory = psv("inventory.psv", 5)
details = psv("details.psv", 11)
up = json.load(open(os.path.join(W, "upstream.json")))
up_by_repo = {v["repository"].lower(): v for v in up.values()}
ref_status = {}
for line in open(os.path.join(W, "refs_status.txt")):
    s, r = line.split()
    ref_status[r.lower()] = s

NOT_ORIGINAL = re.compile(r"^(khronosgroup|libsdl-org|liberationfonts|user-attachments|orgs|sponsors|your-org|rexglue|nab138|livecontainer|sidestore|altstoreio)/|/(iloader|moltenvk|padmint)$", re.I)

# README phrase-extracted originals (see audit log); filtered for obvious dependencies
README_ORIGINALS = {}
for line in open(os.path.join(W, "readme_originals.txt")):
    if "=>" not in line:
        continue
    k, v = line.split("=>")
    repos = [x.replace("github.com/", "") for x in v.split()]
    repos = [r for r in repos if not NOT_ORIGINAL.search(r) and r.lower() != k.strip().replace("__", "/").lower()]
    if repos:
        README_ORIGINALS[k.strip().replace("__", "/").lower()] = repos[0]


def kind_of(t, shape, notes):
    t = t.lower()
    if "proof of concept" in notes.lower() or "poc" in t:
        return "experimental-proof-of-concept"
    if shape and (shape.startswith("binary-only") or shape.startswith("documentation-only")):
        return "experimental-proof-of-concept"
    if "emulated" in t or "compatibility runtime" in t or "nxnative" in t or "fexcore" in t:
        return "compatibility-runtime"
    if "static recomp" in t or "recomp" in t:
        return "static-recompilation"
    if "decomp" in t:
        return "decompilation"
    if "engine reimplementation" in t or "reimpl" in t:
        return "engine-reimplementation"
    return "native-ios-port"


LIC_NORMAL = {"gpl-2.0": "GPL-2.0", "gpl-3.0": "GPL-3.0", "agpl-3.0": "AGPL-3.0", "mit": "MIT", "bsd-3-clause": "BSD-3-Clause",
              "apache-2.0": "Apache-2.0", "lgpl-2.1": "LGPL-2.1", "lgpl-3.0": "LGPL-3.0", "mpl-2.0": "MPL-2.0", "cc0-1.0": "CC0-1.0",
              "unlicense": "Unlicense", "isc": "ISC", "bsd-2-clause": "BSD-2-Clause", "sustainable use license": "Sustainable-Use-License"}


def norm_claim(c):
    c = re.sub(r"\(.*?\)", "", c).strip().lower()
    if not c:
        return None
    parts = [LIC_NORMAL.get(p.strip(), p.strip()) for p in re.split(r"/| and ", c)]
    return sorted(parts)


HIGH = re.compile(r"\.(ipa|xex|p12|mobileprovision|nsp|xci|wua|iso|xiso|rvz|wbfs|gcm)$|(^|/)(prod|title)\.keys$|(^|/)default\.(xex|xbe)$", re.I)
IGNORE = re.compile(r"(tolua/.*\.pkg$|\.pem$|(^|/)Makefile\.|(^|/)README\.|tests?/data/synthetic|tests?/fixtures/|fuzz/corpus/)", re.I)


def classify_flags(flags):
    high, review = [], []
    for f in flags:
        p = f["path"]
        if IGNORE.search(p):
            continue
        if HIGH.search(p) and "conformance" not in p:
            high.append(p)
        else:
            review.append(p)
    return high, review


OSI = {"MIT", "GPL-2.0", "GPL-3.0", "AGPL-3.0", "BSD-3-Clause", "BSD-2-Clause", "Apache-2.0", "LGPL-2.1", "LGPL-3.0", "MPL-2.0", "ISC", "Unlicense", "Zlib"}

repo_records = {}


def repo_record(repo):
    key = repo.lower()
    if key in repo_records:
        return repo_records[key]
    u = up_by_repo.get(key)
    rec = {"repository": repo, "url": f"https://github.com/{repo}"}
    if not u or not u.get("reachable"):
        rec["reachable"] = False
        repo_records[key] = rec
        return rec
    lic = sorted({x[1] for x in u["license_detected"]})
    high, review = classify_flags(u["flagged_files"])
    if u["flagged_file_count"] > len(u["flagged_files"]):
        review.append(f"... {u['flagged_file_count'] - len(u['flagged_files'])} more flagged paths not listed")
    orig = README_ORIGINALS.get(key)
    rec.update({
        "reachable": True,
        "default_branch": u["default_branch"],
        "head_commit": u["head_commit"],
        "head_commit_date": u["head_date"],
        "repository_shape": u["repository_shape"],
        "file_count": u["file_count"],
        "source_file_count": u["source_file_count"],
        "git_tag_count": u["git_tag_count"],
        "license": {
            "files": u["license_files"],
            "detected_from_license_text": lic or ["none-found"],
            "osi_approved_only": bool(lic) and all(l in OSI for l in lic),
            "noncommercial_terms_present": u["license_noncommercial_terms"],
            "nested_license_files": u["third_party_license_path_count"],
            "note": "Detected by matching license-file text; covers repository code only, never game content.",
        },
        "dependencies": {
            "git_submodules": u["submodules"],
            "readme_referenced_repositories": [
                {"repository": r, "exists": ref_status.get(r.lower(), "unchecked") == "OK"} for r in u["readme_github_links"]
            ],
        },
        "original_upstream_per_readme": (
            {"repository": orig, "exists": ref_status.get(orig.lower(), "unchecked") == "OK",
             "basis": "README wording (fork of / based on / port of ...); fork relationship not verified via GitHub API"}
            if orig else None),
        "ios_build_evidence": u["ios_build_evidence"],
        "deployment_targets_in_build_files": u["deployment_targets_in_build_files"],
        "architectures_in_build_files": u["archs_in_build_files"],
        "ci_workflows": u["ci_workflows"],
        "readme_signals": {k: v for k, v in u["readme_signals"].items()},
        "content_risk": {
            "high_risk_files": high[:15],
            "needs_review_files": review[:10],
            "generated_code_path_count": u["generated_code_path_count"],
            "generated_code_note": ("Many paths look like recompiler output; treat as possibly containing generated proprietary game code."
                                    if u["generated_code_path_count"] > 50 else None),
        },
    })
    if high:
        rec["import_blocker"] = "Repository tracks files that must never be imported here (IPA/console executables/keys/disc images)."
    repo_records[key] = rec
    return rec


def build_status(rec):
    if not rec.get("reachable"):
        return "repository-unavailable"
    shape = rec["repository_shape"]
    if shape.startswith("binary-only"):
        return "no-source-build (prebuilt IPAs only)"
    if shape.startswith("documentation-only") or shape.startswith("sideload-distribution"):
        return "no-source-build (no build source in repository)"
    if shape.startswith("ci-workflow builder"):
        return "CI workflow builds upstream source (workflow not run here)"
    if shape.startswith("patch-only"):
        return "patch-only (requires a separate upstream and toolchain)"
    ev = rec["ios_build_evidence"]
    ci = any(e in ev for e in ("ci-xcodebuild", "ci-macos-runner"))
    if ev and ci:
        return "source with iOS build files and macOS CI workflow (CI results not checked)"
    if ev:
        return "source with iOS build files (manual build; not reproduced here)"
    if shape.startswith("build-scripts") or shape.startswith("overlay"):
        return "build scripts/overlay over separately fetched upstream (not reproduced here)"
    return "source present but no iOS project/toolchain files detected"


listings = []
details_by_slug = {}
for row in details:
    details_by_slug.setdefault(row[0], []).append(row)

counts = {}
for title, plat, sub, slug, tag in inventory:
    entry = {
        "slug": slug,
        "url": f"https://portlibrary.com/port/{slug}/",
        "game": title,
        "platform_tag": plat or None,
        "listing_subtitle": sub,
        "listing_tags": [tag] if tag else [],
        "versions": [],
    }
    for d in details_by_slug.get(slug, []):
        _, vname, repos, dev, typ, ver, minios, arch, devices, licclaim, notes = d
        repo_urls = re.findall(r"https://github\.com/([A-Za-z0-9._-]+/[A-Za-z0-9._-]+)", repos)
        recs = [repo_record(r) for r in repo_urls]
        primary = recs[0] if recs else None
        shape = primary.get("repository_shape") if primary and primary.get("reachable") else None
        kind = kind_of(typ, shape, notes)
        claim = norm_claim(licclaim)
        det = primary["license"]["detected_from_license_text"] if primary and primary.get("reachable") else None
        mismatch = None
        if claim and det and det != ["none-found"]:
            mismatch = sorted(set(claim)) != sorted(set(d for d in det if d != "unrecognised-text"))
        elif claim and det == ["none-found"]:
            mismatch = True
        v = {
            "name": vname,
            "developer": dev or None,
            "repositories": repo_urls,
            "source_available": bool(repo_urls),
            "classification": kind,
            "technique_as_described": typ,
            "listed_version": ver or None,
            "developer_claims": {
                "minimum_ios": minios or None,
                "architecture": arch or None,
                "reported_devices": devices or None,
                "license_stated_on_portlibrary": licclaim or None,
                "notes": notes or None,
            },
            "repository_evidence": None if not primary else {
                "repository": primary["repository"],
                "reachable": primary.get("reachable", False),
                "license_detected": det,
                "license_claim_mismatch": mismatch,
                "deployment_targets_in_build_files": primary.get("deployment_targets_in_build_files"),
                "architectures_in_build_files": primary.get("architectures_in_build_files"),
                "build_status": build_status(primary),
                "import_blocker": primary.get("import_blocker"),
            },
            "independently_verified": False,
            "integration": "link-only",
        }
        counts[kind] = counts.get(kind, 0) + 1
        entry["versions"].append(v)
    listings.append(entry)

missing = []
for e in listings:
    for v in e["versions"]:
        if not v["source_available"]:
            missing.append({"slug": e["slug"], "game": e["game"], "version": v["name"], "developer": v["developer"],
                            "reason": "No source repository linked on the PortLibrary page"})
        elif v["repository_evidence"] and v["repository_evidence"]["build_status"].startswith("no-source-build"):
            missing.append({"slug": e["slug"], "game": e["game"], "version": v["name"], "developer": v["developer"],
                            "repository": v["repositories"][0],
                            "reason": "Linked repository exists but contains no buildable source: " + v["repository_evidence"]["build_status"]})
        elif v["repository_evidence"] and v["repository_evidence"]["build_status"].startswith("patch-only"):
            missing.append({"slug": e["slug"], "game": e["game"], "version": v["name"], "developer": v["developer"],
                            "repository": v["repositories"][0], "reason": "Patch-only repository; depends on a separate upstream"})
for r, s in sorted(ref_status.items()):
    if s == "MISSING" and not NOT_ORIGINAL.search(r):
        users = [rec["repository"] for rec in repo_records.values() if rec.get("reachable") and any(x["repository"].lower() == r for x in rec["dependencies"]["readme_referenced_repositories"])]
        missing.append({"repository": r, "reason": "Referenced from an upstream README but not reachable (deleted, renamed, private or mis-typed)", "referenced_by": users})

with open(PORTS, encoding="utf-8") as f:
    ports = json.load(f)
ports["schema_version"] = 2
ports["updated_at"] = AUDIT_DATE
ports.setdefault("schema_notes", [])
note = "v2 adds portlibrary_audit (every website listing) and upstream_repositories (per-repository evidence). Existing keys are unchanged."
if note not in ports["schema_notes"]:
    ports["schema_notes"].append(note)
ports["classification_values"] = ["native-ios-port", "static-recompilation", "decompilation", "engine-reimplementation",
                                  "compatibility-runtime", "experimental-proof-of-concept"]
ports["portlibrary_audit"] = {
    "source": "https://portlibrary.com/library/",
    "audited_at": AUDIT_DATE,
    "listing_count": len(listings),
    "version_count": sum(len(e["versions"]) for e in listings),
    "classification_counts": counts,
    "method": [
        "Library index and every /port/<slug>/ page read through a web fetch service (direct shell access to portlibrary.com was blocked).",
        "Page fields were extracted by a summarising fetch model; developer claims are recorded as stated and may contain extraction errors.",
        "Each linked GitHub repository was checked with git ls-remote and a blob-less shallow clone; LICENSE/README/.gitmodules and selected build files were read as text via raw.githubusercontent.com.",
        "No upstream code was built or executed. No game data, IPA, ROM, disc image, key or certificate was downloaded or imported.",
        "GitHub REST API (releases, fork parents, repository license metadata) was not reachable from the audit environment; git tags are used as a release proxy.",
    ],
    "limitations": [
        "independently_verified is false for every entry: nothing was built or run on an iOS device.",
        "License detection matches license-file text heuristically; dual-licensed or custom terms need human review.",
        "content_risk flags are path heuristics, not a content inspection.",
    ],
    "listings": listings,
    "missing_or_unavailable": missing,
}
ports["upstream_repositories"] = {k: v for k, v in sorted(repo_records.items())}
with open(PORTS, "w", encoding="utf-8") as f:
    json.dump(ports, f, indent=2, ensure_ascii=False)
    f.write("\n")
print(len(listings), sum(len(e["versions"]) for e in listings), counts, len(repo_records), len(missing))
