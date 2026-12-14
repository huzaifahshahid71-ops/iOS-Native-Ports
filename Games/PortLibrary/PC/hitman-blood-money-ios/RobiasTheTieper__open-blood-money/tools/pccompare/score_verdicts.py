"""Score diffs.tsv against the hand-reviewed verdicts of docs/development/pc-differences/.

The four reviews wrote build/pc-compare/review/<page>-verdicts.tsv (pc_addr ps2_addr ps2_name
verdict note; verdict real, noise or wrong-pair). They are used here as a labelled test set for
compare_pairs.py and the mapping:

    real        should stay in a flagged category (constants, strings, calls, structure,
                stub-on-one-side)
    noise       should leave the flagged categories (minor or same)
    wrong-pair  the pair should be gone from the mapping

Precision is the share of real pairs among the reviewed pairs that are still flagged (wrong pairs
that are still mapped and flagged count against it); recall is the share of real pairs still
flagged.

usage: python -I tools/pccompare/score_verdicts.py [--baseline DIR] [--list]
    --baseline DIR  also score DIR/diffs.tsv and DIR/mapping.tsv and print both columns
    --list          print every reviewed pair whose outcome is wrong (noise still flagged, real no
                    longer flagged, wrong pair still mapped)
"""
import collections
import csv
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from common import OUT  # noqa: E402

PAGES = ["gui-and-input", "game-and-characters", "engine-core", "platform-and-audio"]
FLAGGED = {"constants", "strings", "calls", "structure", "stub-on-one-side"}
csv.field_size_limit(10 ** 9)


def load_verdicts():
    out = []
    for page in PAGES:
        f = OUT / "review" / f"{page}-verdicts.tsv"
        for r in csv.DictReader(open(f, encoding="utf-8"), delimiter="\t", quoting=csv.QUOTE_NONE):
            v = r["verdict"].strip().replace(" ", "-")
            if v not in ("real", "noise", "wrong-pair"):
                continue
            out.append((page, int(r["pc_addr"], 16), int(r["ps2_addr"], 16), r["ps2_name"], v))
    return out


def load_diffs(d):
    cat = {}
    for r in csv.DictReader(open(d / "diffs.tsv", encoding="utf-8"), delimiter="\t", quoting=csv.QUOTE_NONE):
        cat[(int(r["pc_addr"], 16), int(r["ps2_addr"], 16))] = r["category"]
    return cat


def score(verdicts, cat):
    """Counts per verdict and outcome, overall and per page."""
    res = collections.defaultdict(collections.Counter)
    bad = []
    for page, p, q, name, v in verdicts:
        c = cat.get((p, q))
        state = "unmapped" if c is None else ("flagged" if c in FLAGGED else "unflagged")
        for key in ("all", page):
            res[key][(v, state)] += 1
        if (v == "noise" and state == "flagged") or (v == "real" and state != "flagged") or \
                (v == "wrong-pair" and state != "unmapped"):
            bad.append((page, p, q, name, v, c or "-"))
    return res, bad


def summary(c):
    rf, ru, rx = c[("real", "flagged")], c[("real", "unflagged")], c[("real", "unmapped")]
    nf, nu, nx = c[("noise", "flagged")], c[("noise", "unflagged")], c[("noise", "unmapped")]
    wf, wu, wx = c[("wrong-pair", "flagged")], c[("wrong-pair", "unflagged")], c[("wrong-pair", "unmapped")]
    flagged = rf + nf + wf
    return {
        "real pairs still flagged": f"{rf} of {rf + ru + rx}",
        "real pairs no longer flagged": f"{ru} (+{rx} unmapped)",
        "noise pairs left the flagged categories": f"{nu + nx} of {nf + nu + nx}",
        "noise pairs still flagged": f"{nf}",
        "wrong pairs gone from the mapping": f"{wx} of {wf + wu + wx}",
        "wrong pairs still mapped and flagged": f"{wf}",
        "reviewed pairs flagged": f"{flagged}",
        "precision (real / flagged)": f"{100 * rf / max(1, flagged):.1f}%",
        "recall (real still flagged)": f"{100 * rf / max(1, rf + ru + rx):.1f}%",
    }


def main():
    verdicts = load_verdicts()
    cur, bad = score(verdicts, load_diffs(OUT))
    base = None
    if "--baseline" in sys.argv:
        base, _ = score(verdicts, load_diffs(pathlib.Path(sys.argv[sys.argv.index("--baseline") + 1])))
    n = collections.Counter(v for *_, v in verdicts)
    print(f"{len(verdicts)} reviewed pairs: {n['real']} real, {n['noise']} noise, {n['wrong-pair']} wrong pairs")
    for key in ["all"] + PAGES:
        print(f"\n== {key}")
        s = summary(cur[key])
        b = summary(base[key]) if base else None
        for k, v in s.items():
            print(f"   {k:42s} {b[k] if b else '':>14s}  {v:>14s}" if b else f"   {k:42s} {v:>14s}")
    if "--list" in sys.argv:
        print("\npairs whose outcome is wrong:")
        for page, p, q, name, v, c in sorted(bad):
            print(f"   {page:20s} {p:08x} {q:08x} {v:10s} {c:16s} {name}")


if __name__ == "__main__":
    main()
