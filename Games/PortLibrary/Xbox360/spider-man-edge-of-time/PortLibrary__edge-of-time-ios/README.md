# Spider-Man: Edge of Time — iOS Port

Unofficial mobile adaptation by PortLibrary, based on [EdgeOfTimeRecomp](https://github.com/goliathret/EdgeOfTimeRecomp) and [ReXGlue](https://github.com/rexglue/rexglue-sdk).

## v0.1.0 — Fix 3 Mobile

An ARM64 ahead-of-time recompilation development build for iPhone and iPad. The port includes a native UIKit launcher, ISO import workflow, touchscreen controls, controller support, FPS display, Vulkan/MoltenVK renderer and persistent local saves.

| Requirement | Details |
|---|---|
| Deployment target | iOS / iPadOS 18.0 or later |
| Architecture | ARM64 |
| Rendering | Vulkan through MoltenVK |
| Default resolution | 1120 × 632 |
| Default frame-rate limit | 30 FPS |
| Disc | Matching USA/Europe Xbox 360 disc, title ID 415608B2, media ID 13B1B679 |
| Update | Matching Title Update #1, required for both guest modules |

## What's new

- Restores 86 PowerPC memory barriers in ARM64 AOT code.
- Uses a 14,398-entry shader cache in the locally tested build.
- Loads shader data on demand from 256 KiB compressed blocks.
- Removes the former 522 MiB full-cache decompression allocation.
- Uses a conservative synchronous graphics path and two pipeline workers.
- Retains ISO validation, touch controls and local save storage.

The developer reports smooth operation of the Fix 3 build. The full campaign and the entire iOS 18 device range have not been independently verified. No fixed FPS or JIT-free execution guarantee is made.

## Source and build

This is a source companion, not a standalone playable download. See BUILDING.md for the pinned upstream revisions and source overlay instructions. Build from your own compatible game dump and matching update. The local Fix 3 binary and its derived game code, captured/compiled shaders and title update payload are not included. Reproducing the exact local build requires the matching shader inputs, which are not distributed here.

## Credits and licensing

Upstream recompilation project: goliath-tilers / EdgeOfTimeRecomp (BSD 3-Clause). ReXGlue, Xenia contributors, Plume, XenosRecomp, MoltenVK, fmt and other upstream dependencies retain their respective licenses. See LICENSE and licenses/. This project is unofficial and is not endorsed by the rights holders. Spider-Man and the original game remain the property of their respective rights holders. No original game files are provided.

Website: https://portlibrary.com/
