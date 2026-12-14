"""Analyse inspected upstream metadata (text only; nothing from upstream is executed).
Usage: python3 -I analyze.py <meta_dir> <out_json>
"""
import json, os, re, sys

META, OUT = sys.argv[1], sys.argv[2]

LICENSE_RULES = [
    ("AGPL-3.0", [r"\A\W*(\S+\s+){0,6}GNU AFFERO GENERAL PUBLIC LICENSE"]),
    ("LGPL-3.0", [r"GNU LESSER GENERAL PUBLIC LICENSE\s+Version 3"]),
    ("LGPL-2.1", [r"GNU LESSER GENERAL PUBLIC LICENSE\s+Version 2\.1"]),
    ("GPL-3.0", [r"GNU GENERAL PUBLIC LICENSE\s+Version 3"]),
    ("GPL-2.0", [r"GNU GENERAL PUBLIC LICENSE\s+Version 2"]),
    ("MPL-2.0", [r"Mozilla Public License,? (Version|v\.?) ?2\.0"]),
    ("Apache-2.0", [r"Apache License,?\s+Version 2\.0"]),
    ("Unlicense", [r"This is free and unencumbered software released into the public domain"]),
    ("CC0-1.0", [r"CC0 1\.0|Creative Commons Legal Code\s+CC0"]),
    ("BSD-3-Clause", [r"Neither the name of"]),
    ("BSD-2-Clause", [r"Redistributions in binary form must reproduce"]),
    ("ISC", [r"Permission to use, copy, modify, and(/or)? distribute this software for any purpose"]),
    ("MIT", [r"Permission is hereby granted, free of charge"]),
    ("Zlib", [r"This software is provided 'as-is', without any express or implied"]),
    ("Sustainable-Use-License", [r"Sustainable Use License"]),
    ("PolyForm-Noncommercial", [r"PolyForm Noncommercial"]),
    ("CC-BY-NC", [r"Attribution-NonCommercial|CC BY-NC"]),
]
NONCOMMERCIAL_HINTS = r"non-?commercial (use|purposes?)|not for commercial|may not be sold|personal use only|Sustainable Use License|Attribution-NonCommercial|CC BY-NC"

PROHIBITED_EXT = {
    ".ipa": "signed/unsigned app bundle", ".iso": "disc image", ".xiso": "disc image", ".chd": "disc image",
    ".rvz": "disc image", ".wbfs": "disc image", ".gcm": "disc image", ".cso": "disc image",
    ".xex": "console executable", ".xbe": "console executable", ".nsp": "Switch package", ".xci": "Switch cart image",
    ".wua": "Wii U archive", ".z64": "ROM", ".n64": "ROM", ".v64": "ROM", ".sfc": "ROM", ".smc": "ROM",
    ".gba": "ROM", ".gbc": "ROM", ".gb": "ROM", ".nds": "ROM", ".3ds": "ROM", ".cci": "ROM",
    ".p12": "certificate/private key", ".mobileprovision": "provisioning profile", ".cer": "certificate",
    ".pem": "certificate/key", ".rsdk": "game data archive", ".mpq": "game data archive", ".pak": "game data archive",
    ".grp": "game data archive", ".wad": "game data archive", ".pkg": "console package",
}
PROHIBITED_NAMES = re.compile(r"(^|/)(prod\.keys|title\.keys|keys\.txt|default\.xex|default\.xbe|EBOOT\.(BIN|elf)|main\.dol|game\.win|data\.win)$", re.I)
GENERATED_CODE = re.compile(r"(ppc_recomp|ppc_func|recompiled_funcs|/funcs/|generated/|_recomp\.(c|cpp)$|sub_[0-9A-Fa-f]{8}|rexglue_gen|xenon_recomp_out|lifted/)")


def read(p, n=None):
    try:
        with open(p, "r", encoding="utf-8", errors="replace") as f:
            return f.read() if n is None else f.read(n)
    except OSError:
        return ""


def classify_license(texts):
    found = []
    for fname, t in texts:
        for spdx, pats in LICENSE_RULES:
            if any(re.search(p, t, re.I) for p in pats):
                found.append((fname, spdx))
                break
        else:
            found.append((fname, "unrecognised-text"))
    return found


def readme_signals(t):
    sig = {}
    m = re.findall(r"i(?:Pad)?OS\s*/?\s*(?:iPadOS\s*)?(\d{2}(?:\.\d)?)\s*(?:\+|or (?:later|newer)|and (?:later|above))", t, re.I)
    if m:
        sig["ios_version_mentions"] = sorted(set(m))[:6]
    devs = re.findall(r"(iPhone (?:SE|XS|XR|Air|\d{1,2})(?: (?:Pro Max|Pro|mini|Plus))?|iPad (?:Pro|Air|mini)(?: \(?M\d\)?)?|A\d{2} (?:Bionic|Pro)|M\d iPad)", t)
    if devs:
        sig["device_mentions"] = sorted(set(devs))[:10]
    sig["mentions_jit"] = bool(re.search(r"\bJIT\b", t))
    sig["mentions_ai_generated"] = bool(re.search(r"(AI[- ]generated|generated (with|by) (AI|Claude|ChatGPT|Codex|LLM)|vibe[- ]?cod)", t, re.I))
    sig["mentions_untested"] = bool(re.search(r"untested|not (yet )?tested|experimental|proof of concept|work in progress|\bWIP\b|alpha|beta", t, re.I))
    sig["has_build_instructions"] = bool(re.search(r"(^|\n)#+\s*(build|building|compil)", t, re.I)) or "xcodebuild" in t or "cmake " in t.lower()
    return sig


def main():
    results = {}
    for slug in sorted(os.listdir(META)):
        d = os.path.join(META, slug)
        if not os.path.isdir(d):
            continue
        owner, repo = slug.split("__", 1)
        r = {"repository": f"{owner}/{repo}", "url": f"https://github.com/{owner}/{repo}",
             "reachable": read(os.path.join(d, "status")).strip() == "OK"}
        if not r["reachable"]:
            results[slug] = r
            continue
        r["default_branch"] = read(os.path.join(d, "branch")).strip() or None
        head = read(os.path.join(d, "head.txt")).split()
        r["head_commit"], r["head_date"] = (head + [None, None])[:2]
        tags = [t for t in read(os.path.join(d, "tags.txt")).splitlines() if t]
        r["git_tag_count"] = len(tags)
        r["git_tags_sample"] = tags[-5:]
        tree = read(os.path.join(d, "tree.txt")).splitlines()
        r["file_count"] = len(tree)
        lic_files = [f for f in os.listdir(d) if f.startswith("file__") and re.match(r"file__(LICEN[CS]E|COPYING|UNLICENSE)", f, re.I)]
        texts = [(f[6:], read(os.path.join(d, f))) for f in lic_files]
        r["license_files"] = [f[6:] for f in lic_files]
        r["license_detected"] = classify_license(texts)
        r["license_noncommercial_terms"] = any(re.search(NONCOMMERCIAL_HINTS, t, re.I) for _, t in texts)
        # submodules
        gm = read(os.path.join(d, "file__.gitmodules"))
        r["submodules"] = re.findall(r"url\s*=\s*(\S+)", gm)
        # other license files deeper in tree (third-party notices)
        r["third_party_license_paths"] = [p for p in tree if re.search(r"/(LICEN[CS]E|COPYING)[^/]*$", p, re.I)][:40]
        r["third_party_license_path_count"] = len([p for p in tree if re.search(r"/(LICEN[CS]E|COPYING)[^/]*$", p, re.I)])
        # iOS build evidence
        ev = []
        if any(p.endswith("project.pbxproj") for p in tree): ev.append("xcode-project")
        if any(re.search(r"ios[^/]*\.cmake$|toolchain.*ios", p, re.I) for p in tree): ev.append("ios-cmake-toolchain")
        if any(re.search(r"(^|/)Info\.plist(\.in)?$", p) for p in tree): ev.append("info-plist")
        if any(p.endswith("project.yml") for p in tree): ev.append("xcodegen-spec")
        if any(re.search(r"\.entitlements$", p) for p in tree): ev.append("entitlements")
        hints = read(os.path.join(d, "buildhints.txt"))
        if re.search(r"runs-on: *macos", hints) and "workflows" in hints: ev.append("ci-macos-runner")
        if "xcodebuild" in hints and ".github/workflows" in hints: ev.append("ci-xcodebuild")
        if re.search(r"CMAKE_SYSTEM_NAME.*iOS|SDKROOT = iphoneos", hints): ev.append("ios-sdk-target")
        r["ios_build_evidence"] = sorted(set(ev))
        targets = re.findall(r"(?:IPHONEOS_DEPLOYMENT_TARGET|CMAKE_OSX_DEPLOYMENT_TARGET|MinimumOSVersion|deploymentTarget)[^0-9\n]{0,40}?(\d{2}(?:\.\d+)?)", hints)
        r["deployment_targets_in_build_files"] = sorted(set(targets), key=lambda v: float(v))
        r["archs_in_build_files"] = sorted(set(re.findall(r"\b(arm64e?|x86_64)\b", hints)))
        r["ci_workflows"] = sorted({p for p in tree if p.startswith(".github/workflows/")})
        # prohibited / risky content in tree
        bad = []
        for p in tree:
            ext = os.path.splitext(p)[1].lower()
            if ext in PROHIBITED_EXT:
                bad.append({"path": p, "kind": PROHIBITED_EXT[ext]})
            elif PROHIBITED_NAMES.search(p):
                bad.append({"path": p, "kind": "proprietary executable/key filename"})
        r["flagged_files"] = bad[:25]
        r["flagged_file_count"] = len(bad)
        gen = [p for p in tree if GENERATED_CODE.search(p)]
        r["generated_code_path_count"] = len(gen)
        r["generated_code_path_sample"] = gen[:5]
        readmes = [f for f in os.listdir(d) if re.match(r"file__README", f, re.I)]
        rt = "\n".join(read(os.path.join(d, f)) for f in readmes)
        r["readme_present"] = bool(readmes)
        r["readme_signals"] = readme_signals(rt)
        r["readme_head"] = re.sub(r"\s+", " ", re.sub(r"<[^>]+>|!\[[^\]]*\]\([^)]*\)", " ", rt))[:600]
        links = []
        for m in re.findall(r"https?://github\.com/([A-Za-z0-9._-]+/[A-Za-z0-9._-]+)", rt):
            m = re.sub(r"\.git$", "", m).rstrip(".")
            if m.lower() != f"{owner}/{repo}".lower() and m not in links and not m.lower().startswith(owner.lower()+"/"+repo.lower()):
                links.append(m)
        r["readme_github_links"] = links[:8]
        SRC = re.compile(r"\.(c|cc|cpp|cxx|h|hpp|hh|m|mm|swift|rs|cs|hx|lua|java|kt|go|zig|py|js|ts|metal|glsl|hlsl|asm|s)$", re.I)
        nsrc = sum(1 for p in tree if SRC.search(p))
        nipa = sum(1 for p in tree if p.lower().endswith(".ipa"))
        r["source_file_count"] = nsrc
        if nipa and nsrc == 0:
            shape = "binary-only (IPA files, no source)"
        elif nsrc == 0 and len(tree) <= 4 and any(p.endswith(".patch") for p in tree):
            shape = "patch-only"
        elif nsrc == 0 and any(p.startswith(".github/workflows/") and re.search(r"ios|ipa", p, re.I) for p in tree):
            shape = "ci-workflow builder (builds a separately fetched upstream in GitHub Actions)"
        elif nsrc == 0 and any(p.endswith(".sh") for p in tree):
            shape = "build-scripts/companion (relies on separately obtained upstream)"
        elif nsrc == 0 and r["submodules"]:
            shape = "overlay/patch set on separately fetched upstream"
        elif nsrc == 0 and any(p.endswith("source.json") for p in tree):
            shape = "sideload-distribution-source (no code)"
        elif nsrc == 0:
            shape = "documentation-only (no source)"
        elif nsrc < 15 and any(p.endswith(".sh") for p in tree):
            shape = "build-scripts/companion (relies on separately obtained upstream)"
        elif any(p.split("/")[0] in ("patches", "overlay", "runtime-patches") for p in tree) and nsrc < 200:
            shape = "overlay/patch set on separately fetched upstream"
        else:
            shape = "source tree"
        r["repository_shape"] = shape
        results[slug] = r
    with open(OUT, "w") as f:
        json.dump(results, f, indent=1)
    print(len(results))


main()
