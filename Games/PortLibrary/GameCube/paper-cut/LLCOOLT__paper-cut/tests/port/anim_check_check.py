#!/usr/bin/env python3
"""The model check the port runs before playing a model it made or a player's
(port/src/common/anim_check_pc.c) against tools/port/ttyd_anim.py check_model:

  anim_check_check.py EXE [--disc ISO]

EXE is anim_check_test (`ninja -C <build> anim_check_test`). Models made
here, good ones and each kind of broken one (no disc data), and with --disc
every model of a disc: both checks give the same verdict, word for word, plain
and strict (every animation new), and the broken ones fail. Exit 1 if not.
"""
import os
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.join(os.path.dirname(os.path.dirname(HERE)), "tools", "port")
sys.path.insert(0, TOOLS)

import anim_rig  # noqa: E402
import ttyd_anim as T  # noqa: E402


def cases():
    """[(name, model bytes, should pass plain, should pass strict)]"""
    out = []
    good = anim_rig.make_joint_model()
    out.append(("joints_and_morphs", good.build(), True, True))

    def variant(name, edit, plain, strict):
        p = T.PoseFile.parse(good.build())
        a = p.anims[0]
        edit(p, a)
        out.append((name, p.build(), plain, strict))

    npos = len(good.tables["pos"])
    variant("vertex_past_end", lambda p, a: a.keys[1].pos.update({npos + 3: (16, 0, 0)}), False, False)
    variant("node_past_end", lambda p, a: a.keys[2].node.update({len(p.tables["node"]): T.NodeKey(16)}), False, False)
    variant("vis_past_end", lambda p, a: a.keys[1].vis.update({len(p.tables["vis"]) + 1: 1}), False, False)
    variant("tex_past_end", lambda p, a: a.keys[1].tex.append((len(p.tables["texAnim"]) + 2, 1, 0.0, 0.0, 0)),
            False, False)

    def tangent(p, a):
        k = T.NodeKey(16)
        k.raw = [(16, 100, 0)]
        a.keys[2].node[3] = k
    variant("tangent_past_table", tangent, True, False)

    def late_first_key(p, a):
        a.keys[0].time = 5.0
    variant("first_key_late", late_first_key, True, False)

    def unordered(p, a):
        a.keys[2].time = 4.0
    variant("keys_out_of_order", unordered, True, False)

    data = bytearray(good.build())
    # the group tree coming back on itself: group 3's brother is group 0
    gp = struct.unpack_from(">I", data, 0x14C + 4 * 23)[0]
    cyc = bytearray(data)
    struct.pack_into(">i", cyc, gp + 3 * 0x58 + 0x40, 0)
    out.append(("group_cycle", bytes(cyc), False, False))
    # a group naming a shape the model hasn't
    bad = bytearray(data)
    struct.pack_into(">i", bad, gp + 2 * 0x58 + 0x48, 99)
    out.append(("group_shape", bytes(bad), False, False))
    # a table running past the file
    big = bytearray(data)
    struct.pack_into(">I", big, 0xE8 + 4 * 2, 0x10000000)
    out.append(("table_past_file", bytes(big), False, False))
    # the first animation's data cut short (its size past the file)
    cut = bytearray(data)
    aptr = struct.unpack_from(">I", cut, 0x14C + 4 * 24)[0]
    doff = struct.unpack_from(">I", cut, aptr + 0x3C)[0]
    struct.pack_into(">I", cut, doff, len(cut))
    out.append(("anim_past_file", bytes(cut), False, False))
    # a key's deltas past their section
    sec = bytearray(data)
    kptr = doff + struct.unpack_from(">I", sec, doff + 0x28)[0]
    struct.pack_into(">I", sec, kptr + 0x2C + 8, 5000)
    out.append(("key_past_section", bytes(sec), False, False))
    return out


def run(exe, paths, strict):
    if len(paths) > 40:  # (a command line's length is limited)
        out = {}
        for i in range(0, len(paths), 40):
            out.update(run(exe, paths[i:i + 40], strict))
        return out
    args = [exe] + (["--strict"] if strict else []) + paths
    res = subprocess.run(args, capture_output=True, text=True)
    if res.returncode:
        raise SystemExit("%s failed: %s" % (exe, res.stderr))
    out = {}
    lines = res.stdout.splitlines()
    if len(lines) != len(paths):
        raise SystemExit("%s: %d verdicts for %d files" % (exe, len(lines), len(paths)))
    for path, line in zip(paths, lines):  # (one line a file, in order: "<file>: <verdict>")
        if not line.startswith(path + ": "):
            raise SystemExit("%s: %r isn't about %s" % (exe, line, path))
        out[path] = line[len(path) + 2:]
    return out


def main(argv):
    if not argv:
        print(__doc__)
        return 2
    exe = os.path.abspath(argv[0])
    disc = argv[argv.index("--disc") + 1] if "--disc" in argv else None
    bad = 0
    with tempfile.TemporaryDirectory() as tmp:
        files = {}
        for name, data, plain, strict in cases():
            path = os.path.join(tmp, name)
            with open(path, "wb") as f:
                f.write(data)
            files[path] = (data, plain, strict)
        if disc:
            import character_tool as C
            src = C.open_source(disc)
            for m in src.models():
                path = os.path.join(tmp, "disc_" + m)
                data = src.read("a/" + m)
                with open(path, "wb") as f:
                    f.write(data)
                files[path] = (data, None, None)
        for strict in (False, True):
            got = run(exe, list(files), strict)
            for path, (data, plain, want_strict) in files.items():
                ok, why = T.check_model(data, (lambda _n: True) if strict else None)
                py = "ok" if ok else why
                if got.get(path) != py:
                    print("%s (%s): C says %r, Python %r" % (os.path.basename(path), "strict" if strict else "plain",
                                                             got.get(path), py))
                    bad += 1
                want = want_strict if strict else plain
                if want is not None and ok != want:
                    print("%s (%s): %s, should %s" % (os.path.basename(path), "strict" if strict else "plain",
                                                      "passes" if ok else "fails: " + why, "pass" if want else "fail"))
                    bad += 1
        print("anim_check: %d models, plain and strict: %s" % (len(files), "same verdicts" if not bad else
                                                                "%d differences" % bad))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
