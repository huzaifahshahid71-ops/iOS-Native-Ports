#!/usr/bin/env python3
"""revert_guard: warn when a merge deletes lines OTHER branches landed recently on the target.

  revert_guard.py <branch-hash> [--target 060-gaps-int] [--since "48 hours ago"]
  revert_guard.py --merged <merge-commit> [--since ...]     (audit a merge already landed)

A stale-copy / reset / regenerated-file silent revert: a branch cut after three other fixes landed
carried older copies of their files, and its merge undid all three. Read-only: no worktree, index or
ref is touched.

  1. R = git merge-tree --write-tree <target> <branch> (the merge as the pipeline would make it);
     with --merged, R is the merge itself, <target> its first parent and <branch> its second.
  2. Each line removed by target -> R is matched (by text, same file) to the recent commits of <target>
     that added it (one git log -p over the --since window; blame per file was 8 min a merge here).
  3. It is reported when such a commit is recent (--since), is not one of the branch's own commits,
     was not landed by an earlier merge of the same branch name ("Merge <tag> <branch> into ..."),
     and the same text is not still somewhere in R's copy of the file (moved, not lost).
  4. STALE: a file the branch sets to a blob <target>'s history already had (an old copy put back).

Lines removed on purpose show up too: the guard only says where to look.
Output "LOST <file> (<commit> via <branch>): <line>" / "STALE <file> ...". Exit 0 clean, 1 findings, 2 error.
Env REPO (default: the checkout this script is in). Few git processes on purpose: each costs ~0.5 s here.
"""
import argparse, collections, os, re, subprocess, sys

REPO = os.environ.get("REPO") or os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
MERGE_RE = re.compile(r"^Merge \S+ (\S+) into ")


def git(*a, inp=None, ok=(0,)):
    r = subprocess.run(["git", "-C", REPO, *a], input=inp, capture_output=True)
    if r.returncode not in ok:
        raise RuntimeError(f"git {' '.join(a[:3])}: {r.stderr.decode('utf-8', 'replace').strip()}")
    return r.stdout.decode("utf-8", "replace")


def branch_of(subject):
    m = MERGE_RE.match(subject.lstrip("\ufeff"))
    return m.group(1) if m else None


def removed_lines(T, R):
    """{file: [(line number in T, text)]} for the lines T -> R removes (modified or deleted files)."""
    out = collections.defaultdict(list)
    f = None
    ln = 0
    for l in git("diff", "-U0", "--no-color", "--no-renames", "--no-ext-diff", "--diff-filter=MD", T, R).splitlines():
        if l.startswith("diff --git "):
            f = None
        elif l.startswith("--- "):
            f = l[6:] if l.startswith("--- a/") else None
        elif l.startswith("@@"):
            m = re.match(r"@@ -(\d+)(?:,(\d+))? ", l)
            ln = int(m.group(1))
        elif f and l.startswith("-") and not l.startswith("---"):
            out[f].append((ln, l[1:]))
            ln += 1
    return out


def added_lines(T, since):
    """{(file, stripped text): [commits, newest first]} for the lines each recent non-merge commit of T added."""
    out = collections.defaultdict(list)
    cur = f = None
    for l in git("log", "-p", "-U0", "--no-merges", "--no-renames", "--no-ext-diff", "--format=@@C %H",
                 f"--since={since}", T).splitlines():
        if l.startswith("@@C "):
            cur, f = l[4:], None
        elif l.startswith("+++ "):
            f = l[6:] if l.startswith("+++ b/") else None
        elif f and cur and l.startswith("+") and not l.startswith("+++"):
            out[(f, l[1:].strip())].append(cur)
    return out


def cat_files(specs):
    """Contents of <rev>:<path> specs via one cat-file --batch (missing ones are None)."""
    if not specs:
        return {}
    r = subprocess.run(["git", "-C", REPO, "cat-file", "--batch"], input="".join(s + "\n" for s in specs).encode(),
                       capture_output=True)
    data, pos, out = r.stdout, 0, {}
    for s in specs:
        nl = data.index(b"\n", pos)
        head = data[pos:nl].decode()
        pos = nl + 1
        if head.endswith("missing"):
            out[s] = None
            continue
        size = int(head.split()[2])
        out[s] = data[pos:pos + size].decode("utf-8", "replace")
        pos += size + 1
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("branch", nargs="?")
    ap.add_argument("--merged")
    ap.add_argument("--target", default="060-gaps-int")
    ap.add_argument("--since", default="48 hours ago")
    ap.add_argument("--name", help="the branch's name if it can't be told")
    a = ap.parse_args()
    try:
        if a.merged:
            ps = git("rev-list", "--parents", "-n", "1", a.merged).split()
            if len(ps) < 3:
                print(f"revert_guard: {a.merged} is not a merge"); return 2
            M, T, B = ps[0], ps[1], ps[2]
            R = M
            name = a.name or branch_of(git("log", "-1", "--format=%s", M).strip())
        elif a.branch:
            T = git("rev-parse", a.target).strip()
            B = git("rev-parse", a.branch).strip()
            R = git("merge-tree", "--write-tree", "--no-messages", T, B, ok=(0, 1)).splitlines()[0].strip()
            name = a.name or re.sub(r"[~^].*", "", git("name-rev", "--name-only", "--refs=060-*", B).strip()) or None
        else:
            ap.print_usage(); return 2
        # the target's recent history in one call: commit -> parents, and first-parent merges -> branch name
        parents, subj = {}, {}
        for l in git("log", f"--since={a.since}", "--format=%H %P%x09%s", T).splitlines():
            hp, _, s = l.partition("\t")
            hs = hp.split()
            parents[hs[0]] = hs[1:]
            subj[hs[0]] = s
        recent = set(parents)

        def anc(c):
            seen, st = set(), [c]
            while st:
                x = st.pop()
                if x in seen or x not in recent:
                    continue
                seen.add(x)
                st += parents[x]
            return seen

        via = {}
        c = T
        while c in recent:
            ps = parents[c]
            if len(ps) >= 2:
                nm = branch_of(subj[c]) or "?"
                for x in anc(ps[1]) - anc(ps[0]):
                    via.setdefault(x, nm)
            c = ps[0] if ps else None
        own = set(git("rev-list", f"{T}..{B}").split())
        gone = removed_lines(T, R)
        kept_txt = cat_files([f"{R}:{f}" for f in gone])
        added = added_lines(T, a.since)
        found = []
        for f, ls in gone.items():
            k = kept_txt.get(f"{R}:{f}")
            kept = set(x.strip() for x in k.splitlines()) if k else set()
            for _, t in ls:
                if re.fullmatch(r"[ \t{}();,\[\]]*", t) or t.strip() in kept:
                    continue
                for cm in added.get((f, t.strip()), ()):
                    v = via.get(cm, "direct")
                    if cm in own or (name and v == name):
                        continue
                    found.append(f"LOST {f} ({cm[:9]} via {v}): {t}")
                    break
        # STALE: files the branch changed, set to a blob the base's history already had
        base = git("merge-base", T, B).strip()
        changed = git("diff", "--name-only", "--no-renames", "--diff-filter=M", base, B).split("\n")
        changed = [x for x in changed if x]
        blobs = dict(zip(changed, git("rev-parse", *[f"{B}:{x}" for x in changed]).split())) if changed else {}
        old = collections.defaultdict(set)
        for i in range(0, len(changed), 200):
            for l in git("log", "--format=", "--raw", "--no-abbrev", "-n", "300", base, "--", *changed[i:i + 200]).splitlines():
                if l.startswith(":"):
                    meta, _, path = l.partition("\t")
                    old[path].add(meta.split()[3])
        for x in changed:
            if blobs.get(x) in old.get(x, ()):
                found.append(f"STALE {x}: the branch sets it to an older version {a.target if not a.merged else T[:9]} already had")
    except RuntimeError as e:
        print(f"revert_guard: {e}"); return 2
    who = f"{B[:9]}" + (f" ({name})" if name else "")
    if found:
        print("\n".join(found))
        print(f"revert_guard: {sum(x.startswith('LOST') for x in found)} lost line(s), "
              f"{sum(x.startswith('STALE') for x in found)} stale file(s) merging {who} into {T[:9]}")
        return 1
    print(f"revert_guard: clean ({who} into {T[:9]})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
