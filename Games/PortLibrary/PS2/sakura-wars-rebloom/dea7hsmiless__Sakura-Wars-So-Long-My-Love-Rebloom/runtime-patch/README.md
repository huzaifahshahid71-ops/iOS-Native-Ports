# Runtime patch

The game executable in each Rebloom package is built from
[`ps2-native-recomp`](https://github.com/exoteric33/ps2-native-recomp), a separate project by
exoteric33 (MIT). The built tree is vendored at [`../runtime-source`](../runtime-source), so a
clone of this repository can rebuild everything. This folder additionally carries the same changes
as patches, for anyone who would rather apply them to their own checkout of upstream.

## What is here

`rebloom-texture-fix.patch` — the texture replacement work, 7 files:

| File | What it changes |
| --- | --- |
| `runtime/src/gs/pcsx2_pack.cpp` / `.hpp` | Packs keyed by content **and** palette **and** region; old and current PCSX2 filename forms; region rectangle derivation; no mip chain fallback for non-mipmapped draws |
| `runtime/src/gs/gpu/gpu.cpp` | Draw-batch-time lookup, kept-choice cache with bounded pruning, palette-aware identity, region descriptors with their own origin and pitch, GS-range alpha |
| `runtime/src/gs/gpu/gs.wgsl` | Region-origin UVs, repeat mask, clamped and repeated edges, retained fractional coordinates for HD sampling |
| `runtime/src/gs/bcdec.h` | BC2/BC7 decoding for the DDS images packs actually contain |
| `tests/pcsx2_pack_identity.cpp`, `tests/pcsx2_pack_sampling.cpp` | Regression tests for name grammar, palette mismatch, region clamp/repeat and cache rollover |

## How to apply

```sh
git clone https://github.com/exoteric33/ps2-native-recomp
cd ps2-native-recomp
git checkout 9a69495          # the base this patch was made against
git apply /path/to/rebloom-texture-fix.patch
```

Then build as that project documents. The exact commit the released binaries were built from is
recorded in `BUILD-MANIFEST.json` in the release folder (`2416dbd`), and the build steps for each
platform are in `Rebloom-0.1-Windows-x86_64/source/BUILDING.md` and
`mobile/android/build_runtime.py`.

## Patches and the vendored tree

Both are kept, for different reasons. [`../runtime-source`](../runtime-source) is the tree the
release was actually built from, so a clone rebuilds without depending on a second repository. A
patch states exactly what Rebloom changed, and applies cleanly to the pinned upstream commit, so the
diff against upstream stays readable. Upstream is MIT, so either form is fine; its `LICENSE` travels
with the vendored copy.

If you only want to *play*, you do not need any of this — the release packages already contain the
built game. This folder exists for people rebuilding it.

## Local 0.4 subtitle update

`rebloom-subtitles-0.4.patch` applies on top of runtime commit `2416dbd8a985f50962c0d8658c6a5d8a3346917e`. It adds a content-matched subtitle overlay, clean border rendering and color/thickness environment controls. See `../SUBTITLE-HANDOFF-0.4.txt` for the exact contract and remaining platform work. Do not stack the historical fixed-address Q/R experimental patches.
