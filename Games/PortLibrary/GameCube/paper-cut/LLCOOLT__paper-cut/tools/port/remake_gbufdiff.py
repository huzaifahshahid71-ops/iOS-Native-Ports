#!/usr/bin/env python3
"""Remake look, G-buffer diff: our renderer's per-pixel surface inputs against the remake's own G-buffer.

The remake lights a deferred G-buffer (three colour targets: albedo RGBA8, normal RGB10A2, a parameter RGBA8). An
emulator capture of the player's own game keeps those targets (remake_ref/emu/<room>/passes, images bottom-up). This
tool dumps OUR inputs at the same camera (the room light's term dump: the albedo run's drawn colour, the full run's
normal, the baked map's texels) plus a material-id frame ($TTYD_REMAKE_MATID=1: each model x material x program in
one flat colour, logged), then diffs per pixel and groups the error by material and program, so every wrong surface
type shows at once.

  remake_gbufdiff.py run   --rooms tik_03,win_00 --out DIR --exe EXE --iso ISO [--pre ROOM=LINES ...] [--jobs 4]
  remake_gbufdiff.py check --out DIR --emu C:/.../remake_ref/emu [--rooms ...] [--report FILE]

Per program (and per material inside it): its pixel share; ours vs the emulator's mean albedo (8-bit sRGB, the
linear, as the target holds it) and the mean absolute error per channel; the normal's median angle (ours in the
remake room's axes, the emulator's decoded as rgb x 2 - 1); the emulator's alpha and parameter target means; ours'
baked map (O, G, B), roughness and metalness from the material. Pixels near an id edge (5x5) are left out, so a few
pixels of misalignment don't count. Keep DIR outside the tree: the dumps hold the remake's pictures.
"""
import argparse
import glob
import json
import os
import re
import subprocess
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import remake_termcheck as tc  # noqa: E402

SIZE = "1280x720"


def cmd_run(a):
    base = [sys.executable, os.path.join(HERE, "remake_termcheck.py"), "--remake", a.remake]
    common = ["--rooms", a.rooms, "--exe", a.exe, "--size", SIZE, "--jobs", str(a.jobs), "--env", "TTYD_PARTY=0"]
    if a.keep:
        common.append("--keep")
    if a.iso:
        common += ["--iso", a.iso]
    for p in a.pre or []:
        common += ["--pre", p]
    for e in a.env or []:
        common += ["--env", e]
    subprocess.run(base + ["--out", os.path.join(a.out, "g"), "run", "--isos", "full,albedo,bake"] + common, check=False)
    subprocess.run(base + ["--out", os.path.join(a.out, "id"), "run", "--isos", "full", "--env", "TTYD_REMAKE_MATID=1"]
                   + common, check=False)
    # (the reflectance target alone: RMREFL_DEBUG=1 hands the pass (F0, roughness, metal) as its reflection, tap 13)
    subprocess.run(base + ["--out", os.path.join(a.out, "mat"), "run", "--isos", "full", "--env", "TTYD_RMREFL_DEBUG=1"]
                   + common, check=False)


def id_table(log):
    t = {}
    for line in open(log, encoding="utf-8", errors="replace"):
        m = re.search(r"matid (\d+) rgb (\d+) (\d+) (\d+): (\S+) (\S+) (\S+) rough (\S+) metal (\S+) bake (\d) unlit (\d)",
                      line)
        if m:
            i = int(m.group(1))
            t[i] = {"model": m.group(5).split(".")[0], "mat": m.group(6), "prog": m.group(7),
                    "rough": float(m.group(8)), "metal": float(m.group(9)), "bake": int(m.group(10)),
                    "unlit": int(m.group(11))}
    return t


def emu_gbuf(folder):
    """the last kept pass with the three G-buffer colour targets (they accumulate: Load), flipped upright"""
    from PIL import Image
    meta = json.load(open(os.path.join(folder, "passes.json")))
    g = None
    for ps in meta["passes"]:
        cols = [t for t in ps["targets"] if not t.get("depth")]
        if ps.get("kept") and len(cols) == 3 and "R8G8B8A8" in cols[0]["format"] and "R10G10B10A2" in cols[1]["format"]:
            g = [t["file"] for t in cols]
    if g is None:
        return None
    w, h = (int(x) for x in SIZE.split("x"))
    out = []
    for f in g:
        im = Image.open(os.path.join(folder, "passes", f)).convert("RGBA").resize((w, h), Image.NEAREST)
        out.append(np.asarray(im, np.float32)[::-1] / 255.0)
    return out, g


def decode_ids(rgb):
    """the id frame's flat colours back to ids (8 levels a channel, 16 + 32 k); 0 where no id colour is near"""
    q = np.round((rgb * 255.0 - 16.0) / 32.0)
    err = np.abs(rgb * 255.0 - (q * 32.0 + 16.0)).max(-1)
    q = np.clip(q, 0, 7).astype(int)
    ids = q[..., 0] + 8 * q[..., 1] + 64 * q[..., 2]
    ids[err > 6] = 0
    return ids


def interior(ids, r=2):
    ok = np.ones(ids.shape, bool)
    for dy in range(-r, r + 1):
        for dx in range(-r, r + 1):
            ok &= np.roll(np.roll(ids, dy, 0), dx, 1) == ids
    return ok


def cmd_check(a):
    rooms = a.rooms.split(",") if a.rooms else sorted({os.path.basename(f).split(".")[0]
                                                      for f in glob.glob(os.path.join(a.out, "g", "dump", "*.full.json"))})
    L = ["# Remake look: G-buffer diff (internal, local only)", "",
         "Made by tools/port/remake_gbufdiff.py check. Per material (model / material [program]): pixel share of the "
         "frame; albedo as LINEAR x 255 (the remake's target 0 holds linear albedo; ours decoded from its display value), "
         "ours vs the remake's (mean), and the mean absolute error per channel; the normal's angle error, median per "
         "pixel / between the mean normals (degrees, view space; per pixel includes the remake's normal maps); the remake's target 0 alpha and target 2 (RGBA) means; "
         "ours' baked map (O, G, B means), roughness and metalness. Interior pixels only (5x5 one id).", ""]
    res = {}
    for room in rooms:
        gd, idd = os.path.join(a.out, "g", "dump"), os.path.join(a.out, "id", "dump")
        full, alb, bake = (tc.Dump(gd, room, i) for i in ("full", "albedo", "bake"))
        idr = tc.Dump(idd, room, "full")
        mat = tc.Dump(os.path.join(a.out, "mat", "dump"), room, "full")
        em = emu_gbuf(os.path.join(a.emu, room))
        if not (full.ok and alb.ok and idr.ok and em):
            L += ["## %s" % room, "", "missing: %s" % ", ".join(n for n, ok in (
                ("full", full.ok), ("albedo", alb.ok), ("id", idr.ok), ("emu G-buffer", bool(em))) if not ok), ""]
            continue
        (E0, E1, E2), files = em
        logs = glob.glob(os.path.join(a.out, "id", "runs", room + ".full", "stdout.log"))
        table = id_table(logs[0]) if logs else {}
        ids = decode_ids(idr.s("base")[..., :3])
        keep = interior(ids) & (ids > 0)
        # (the remake's albedo target holds LINEAR albedo in its UNORM: ours, drawn as display values, decoded once)
        A = tc.srgb_decode(np.clip(alb.s("base")[..., :3], 0, 1))
        # (its normal target: view space, two channels, the spheremap (Lambert azimuthal) encode xy / sqrt(8 z + 8)
        # + 0.5, blue unused; found from the rooms' flat faces: floor (0, .985, .173) -> (.498, .820))
        n = full.s("normal")
        has_n = n[..., 3] > 0.5
        Nr = n[..., :3] / np.maximum(np.linalg.norm(n[..., :3], axis=-1, keepdims=True), 1e-6)
        fe = E1[..., :2] * 4.0 - 2.0
        ff = (fe * fe).sum(-1, keepdims=True)
        En = np.concatenate([fe * np.sqrt(np.clip(1.0 - ff / 4.0, 0, 1)), 1.0 - ff / 2.0], -1)
        ang = np.degrees(np.arccos(np.clip((Nr * En).sum(-1), -1, 1)))
        Bk = bake.s("base")[..., :3] if bake.ok else np.full(A.shape, np.nan, np.float32)
        # (ours' reflectance target as the remake's target 2: R F0, G roughness, B metal; none where no item drew)
        Rf = mat.s("refl")[..., :3] if mat.ok else np.full(A.shape, np.nan, np.float32)
        tot = ids.size
        rows = []
        for i in np.unique(ids[keep]):
            m = keep & (ids == i)
            k = int(m.sum())
            if k < 50:
                continue
            info = table.get(int(i), {"model": "?", "mat": "id%d" % i, "prog": "?", "rough": -1, "metal": 0, "bake": 0})
            ao, ae = A[m].mean(0) * 255, E0[m][:, :3].mean(0) * 255
            err = np.abs(A[m] - E0[m][:, :3]).mean(0) * 255
            nm = m & has_n
            nmean = None
            if nm.sum() > 20:
                a1, b1 = Nr[nm].mean(0), En[nm].mean(0)
                nmean = float(np.degrees(np.arccos(np.clip(a1 @ b1 / max(np.linalg.norm(a1) * np.linalg.norm(b1), 1e-9),
                                                           -1, 1))))
            rows.append({"id": int(i), **info, "share": k / tot, "ours": ao.tolist(), "emu": ae.tolist(),
                         "err": err.tolist(), "nang": float(np.median(ang[nm])) if nm.sum() > 20 else None,
                         "nmean": nmean, "ours_srgb": (np.clip(alb.s("base")[..., :3][m], 0, 1).mean(0) * 255).tolist(),
                         "emu_a0": float(E0[m][:, 3].mean()), "emu_t1a": float(E1[m][:, 3].mean()),
                         "emu_t2": (E2[m].mean(0) * 255).tolist(), "bake": (Bk[m].mean(0) * 255).tolist(),
                         "ours_t2": (Rf[m].mean(0) * 255).tolist(),
                         "ours_t2_cover": float((Rf[m].max(-1) > 0.0).mean()) if mat.ok else None})
        rows.sort(key=lambda r: -r["share"])
        res[room] = {"emu_targets": files, "rows": rows, "covered": float(keep.sum() / tot)}
        L += ["## %s" % room, "", "Emulator targets: %s. Covered by an id (interior): %.0f%% of the frame." % (
            ", ".join(files), 100 * keep.sum() / tot), ""]
        L += ["| material [program] | share | albedo ours | albedo remake | abs err rgb | normal err px / mean | remake a0.a | "
              "remake t1.a | remake t2 rgba | ours t2 rgb (cover) | ours bake O G B | rough | metal |",
              "|---|---|---|---|---|---|---|---|---|---|---|---|---|"]
        f3 = lambda v: "%.0f %.0f %.0f" % tuple(v)  # noqa: E731
        for r in rows:
            ot2 = "-" if r["ours_t2_cover"] is None else "%s (%.0f%%)" % (f3(r["ours_t2"]), 100 * r["ours_t2_cover"])
            L.append("| %s / %s [%s] | %.1f%% | %s | %s | %s | %s | %.2f | %.2f | %s | %s | %s | %.2f | %.2f |" % (
                r["model"], r["mat"], r["prog"], 100 * r["share"], f3(r["ours"]), f3(r["emu"]), f3(r["err"]),
                "-" if r["nang"] is None else "%.0f / %.0f" % (r["nang"], r["nmean"]), r["emu_a0"], r["emu_t1a"],
                "%.0f %.0f %.0f %.0f" % tuple(r["emu_t2"]), ot2, f3(r["bake"]), r["rough"], r["metal"]))
        # by program
        byp = {}
        for r in rows:
            p = byp.setdefault(r["prog"], {"share": 0.0, "err": np.zeros(3), "n": []})
            p["share"] += r["share"]
            p["err"] += np.array(r["err"]) * r["share"]
            if r["nang"] is not None:
                p["n"].append(r["nang"])
        L += ["", "| program | share | albedo abs err rgb (share-weighted) | normal err (median of materials) |",
              "|---|---|---|---|"]
        for p, v in sorted(byp.items(), key=lambda kv: -kv[1]["share"]):
            L.append("| %s | %.1f%% | %s | %s |" % (p, 100 * v["share"], f3(v["err"] / max(v["share"], 1e-9)),
                                                    "%.0f" % np.median(v["n"]) if v["n"] else "-"))
        L.append("")
    if a.report:
        open(a.report, "w", encoding="utf-8").write("\n".join(L) + "\n")
    json.dump(res, open(os.path.join(a.out, "gbufdiff.json"), "w"), indent=1)
    print("\n".join(L))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--remake", default=os.environ.get("PAPERCUT_REMAKE_DIR", ""))
    p.add_argument("--out", required=True)
    sp = p.add_subparsers(dest="cmd", required=True)
    r = sp.add_parser("run")
    r.add_argument("--rooms", required=True)
    r.add_argument("--exe", required=True)
    r.add_argument("--iso", default="")
    r.add_argument("--jobs", type=int, default=3)
    r.add_argument("--keep", action="store_true", help="skip runs already dumped")
    r.add_argument("--pre", action="append")
    r.add_argument("--env", action="append")
    r.set_defaults(fn=cmd_run)
    c = sp.add_parser("check")
    c.add_argument("--emu", required=True)
    c.add_argument("--rooms", default="")
    c.add_argument("--report", default="")
    c.set_defaults(fn=cmd_check)
    a = p.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()
