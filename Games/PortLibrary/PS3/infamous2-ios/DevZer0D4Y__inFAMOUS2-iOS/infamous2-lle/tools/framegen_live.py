#!/usr/bin/env python3
"""Look at a PS3_FG_LIVEDUMP dump: tools/framegen_live.py <dir> [--keep-raw]

Per dumped frame L<k>: the previous real frame, the interpolated picture the
live path made (before the gate), the real frame, and the motion field, side
by side in <dir>/L<k>.png; one line per frame with the gate's counts and what
the gate (PS3_FG_GATE / _LEVEL / _AREA, the defaults otherwise) did with it.
There is no real middle frame at the phone's rate: judge the picture by eye.
numpy only (and framegen_test.py's helpers)."""
import glob, os, re, sys
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from framegen_test import write_png, mv_picture  # noqa: E402


def load(d, k, name, dtype, ch):
    f = glob.glob(os.path.join(d, f"L{k:03d}_{name}_*.raw"))
    if not f:
        return None
    w, h = map(int, re.search(r"_(\d+)x(\d+)\.raw$", f[0]).groups())
    return np.fromfile(f[0], dtype=dtype).reshape(h, w, ch)


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    d = sys.argv[1]
    keep = "--keep-raw" in sys.argv
    pct = float(os.environ.get("PS3_FG_GATE", "10")); lv = int(os.environ.get("PS3_FG_GATE_LEVEL", "3"))
    area = float(os.environ.get("PS3_FG_GATE_AREA", "0"))
    for m in sorted(glob.glob(os.path.join(d, "L*_meta.txt"))):
        k = int(re.search(r"L(\d+)_meta", m).group(1))
        meta = dict(l.split(" ", 1) for l in open(m).read().splitlines() if " " in l)
        gm = re.match(r"(\d+) (\d+) (\d+) (\d+) of (\d+) area (\d+) fast (\d+)(?: rarea (\d+) rfast (\d+))?", meta["gate"])
        g = [int(x) if x is not None else -1 for x in gm.groups()]
        pics = [load(d, k, n, np.uint8, 4) for n in ("prev", "interp", "cur")]
        mv = load(d, k, "mv", np.float16, 2)
        if any(p is None for p in pics) or mv is None:
            continue
        bgra = meta.get("bgra", "0").strip() == "1"
        pics = [p[..., :3][..., ::-1] if bgra else p[..., :3] for p in pics]
        h, w, _ = pics[0].shape
        mv_px = mv.astype(np.float64) * np.array([mv.shape[1], mv.shape[0]], dtype=np.float64)
        fast = float(os.environ.get("PS3_FG_GATE_FAST", "30"))
        def gate(ia, iff):
            return ((pct > 0 and g[lv] >= np.ceil(pct * 0.01 * g[4])) or (area > 0 and g[ia] >= np.ceil(area * 0.01 * w * h))
                    or (fast > 0 and g[iff] >= np.ceil(fast * 0.01 * g[4])))
        held = gate(5, 6)                       # PS3_FG_GATE_MOTION=all (build 14)
        held_cam = gate(7, 8) if g[7] >= 0 else None   # the motion beyond the camera's (default since build 15)
        mag = np.hypot(mv_px[..., 0], mv_px[..., 1])
        print(f"L{k:03d}  dt {float(meta['dt']) * 1e3:5.1f} ms  mv mean {mag.mean():6.2f} p95 {np.percentile(mag, 95):6.2f}"
              f"  over .04/.06/.08/.12: {g[0]:5d} {g[1]:5d} {g[2]:5d} {g[3]:5d} of {g[4]}  uncovered {100.0 * g[5] / (w * h):5.1f}%"
              f"  fast {g[6]:5d}" + (f"  beyond cam: uncovered {100.0 * g[7] / (w * h):5.1f}% fast {g[8]:5d}" if g[7] >= 0 else "")
              + f"  -> all: {'HOLD' if held else 'interp'}" + (f"  cam: {'HOLD' if held_cam else 'interp'}" if held_cam is not None else ""))
        write_png(os.path.join(d, f"L{k:03d}.png"),
                  np.vstack([np.hstack([pics[0], pics[1]]), np.hstack([pics[2], mv_picture(mv_px)])]))
        if not keep:
            for f in glob.glob(os.path.join(d, f"L{k:03d}_*.raw")):
                os.remove(f)


if __name__ == "__main__":
    main()
