# runtime-source

The recompiler, runtime and runner that the Rebloom binaries are built from.

This is [`ps2-native-recomp`](https://github.com/exoteric33/ps2-native-recomp) at the
state Rebloom 0.4 was built from: upstream `9a69495` plus the ten commits listed
below. It is included here so a clone of this repository contains everything
needed to rebuild every release artifact, without depending on a second
repository that may move.

Upstream is MIT, Copyright (c) 2026 Samir Nuri and exoteric33. Its `LICENSE` is
in this folder and must travel with the code.

## What is deliberately not here

| Not included | Why | How to get it |
| --- | --- | --- |
| `generated/` | ~130 MB of C++ translated from one game's disc. It is build output and it is derived from copyrighted game code. | Regenerate from your own disc; see the upstream README. |
| `third_party/` | ~330 MB of vendored libraries (SDL2, wgpu-native and friends), restorable by version. | Fetch as the upstream build documents. |
| `build/` | Local build directory. | Created by CMake. |

Everything here is source: 314 files, about 5.9 MB.

## How this differs from upstream

Ten commits on top of `9a69495`, all Rebloom work:

```
e1f7528  Reject pack wants whose declared shape has no pack entry (shape pre-filter)
591f372  Avoid re-deriving the pack key for the subtitle flag, and expose the pad rescan
dfe33f9  Time the emulation thread's own frame, so a late picture names its cause
782865c  Skip the generic pack path when only the subtitle overlay is loaded
03db3ca  Separate movie styling from optional dialogue customization with original defaults
ace7734  Match subtitle glyph coverage independently of changing unused atlas rows
c73104c  Fix fresh-boot movie subtitle matching across shared VRAM pages
d01a424  Add content-matched subtitle overlay and configurable clean outline
2416dbd  Retain active texture choices during cache pruning and audit draw misses
bb2404d  Fix PCSX2 replacement matching, sampling, mip storage and DDS alpha
```

The same changes are also carried as patches in [`../runtime-patch`](../runtime-patch)
for anyone who would rather apply them to their own checkout of upstream.

## Building

The build steps are upstream's own. Per platform:

- Desktop: the CMake project at the root of this folder.
- Android: `../mobile/android/build_runtime.py` compiles the two static libraries;
  `../mobile/android` holds the app that links them.
- iOS: `../mobile/ios/build_runtime.py` and `build_ios.py`.

The subtitle atlas is a derived asset and is not in this repository; see
`../mobile/stage_assets.py` for where the builds expect to find it.

## Keeping this current

If upstream moves, this folder will not follow on its own. When updating, prefer
re-vendoring from a new upstream commit and re-applying the ten commits, rather
than editing here in place, so the diff against upstream stays readable.
