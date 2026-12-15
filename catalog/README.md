# Extended iOS Port Catalogue

This catalogue extends the existing Xbox 360 static-recompilation imports in `Games/` with separately reviewed projects discovered across the wider iOS porting ecosystem.

- Machine-readable index: [ports.json](ports.json)
- Discovery source: [PortLibrary](https://portlibrary.com/library/)
- Additional directory: [Native Ports](https://ports.matheusbrauna.com.br/)
- Community discovery register: [community-sources.json](community-sources.json) — includes r/NativePortsOniOS, r/LazarusPortable, NativeiOSPorts and Lazarus Portable leads.

## Integration policy

**External repositories are link-only by default.** A listing is not permission to copy, mirror, redistribute, or modify another developer's work.

Before importing source into this repository, review:

1. The upstream repository's license and any submodule/dependency licenses.
2. Whether the license covers the code only or also any bundled assets.
3. Whether the repository contains game executables, SWFs, ROMs, disc images, proprietary assets, keys, signed IPAs, or other material that must not be redistributed.
4. Required notices, attribution, source offers, and modification markings.
5. Whether the claimed iOS build and gameplay status are independently reproducible.

When redistribution is not clearly permitted, keep a link and metadata entry instead of mirroring source.

## Project classifications

- **Existing iOS port:** an upstream project that claims to run the game on iOS/iPadOS.
- **Static recompilation:** recovered or generated native code built for a target platform.
- **Engine reimplementation:** an open-source engine/runtime that uses user-supplied game data.
- **Compatibility runtime:** a runtime or translation layer; not a game port by itself.
- **Research candidate:** a repository whose iOS status, license, or technical scope still needs verification.

The PortLibrary audit records use six finer values in `classification`: `native-ios-port`, `static-recompilation`, `decompilation`, `engine-reimplementation`, `compatibility-runtime`, `experimental-proof-of-concept` (definitions in the [audit report](../reports/portlibrary-audit-2026-12-15.md#classification-key)).

## Status meanings

- `verified`: independently built or tested by this repository's maintainers.
- `upstream-claimed`: status and capabilities are reported by the upstream project, not independently tested here.
- `candidate`: promising lead awaiting inspection.
- `needs-review`: license, scope, build, or provenance is unresolved.
- `blocked`: do not import or recommend until the blocker is resolved.

## Current review queue

| Project | Type | Current assessment | Upstream |
|---|---|---|---|
| Super Smash Flash 2 for iOS | Existing iOS port | Upstream describes a Ruffle-based iOS app; code license is MIT, but bundled game content is separate and is not mirrored here. | [DevZer0D4Y/SSF2-iOS](https://github.com/DevZer0D4Y/SSF2-iOS) |
| Super Smash Bros. Melee decompilation | Research candidate | Repository metadata describes a decompilation; iOS status and license need review. | [dbalatoni13/melee-ios-12.1-port](https://github.com/dbalatoni13/melee-ios-12.1-port) |
| OpenGMK | Runtime research | GameMaker Classic runtime research; not a game port. | [OpenGMK](https://github.com/OpenGMK/OpenGMK) |
| MacLauncher | Runtime research | Apple Silicon OpenGMK implementation reference; not an iOS port. | [MacLauncher](https://github.com/procrastinine/maclauncher) |


## PortLibrary publisher-account audit (2026-12-15)

The PortLibrary public GitHub account was queried and its public repositories were inspected. Four game-port source repositories were identified; the unrelated `iSolution` repository was excluded. This is an audit of the publisher's discoverable GitHub repositories, **not a complete scrape or audit of all third-party entries on the PortLibrary website**.

| Project | Repository | License finding | Evidence-based status | Import decision |
|---|---|---|---|---|
| Hell's Gate / Dante's Inferno | [PortLibrary/hells-gate-ios](https://github.com/PortLibrary/hells-gate-ios) | No LICENSE file or GitHub license metadata found | Experimental; README reports playable gameplay on iPhone 17 Pro, but full-game and save/load validation incomplete | Link only; no mirroring |
| Tekken Tag Tournament 2 | [PortLibrary/TTT2-iOS](https://github.com/PortLibrary/TTT2-iOS) | MIT declared in repository | Experimental; README reports iPhone launch, but sustained performance/audio/broad compatibility not validated | Link only; preserve MIT and audit dependencies before any future import |
| Forza Horizon 2 | [PortLibrary/forza-horizon-2-ios](https://github.com/PortLibrary/forza-horizon-2-ios) | No license declared | Source-only Europe patch; iOS initialization reported, physical iPhone gameplay unverified | Link only; patch rights unresolved |
| Spider-Man: Edge of Time | [PortLibrary/edge-of-time-ios](https://github.com/PortLibrary/edge-of-time-ios) | BSD-3-Clause file present; its stated copyright is goliath-tilers, so scope over PortLibrary additions needs confirmation | Experimental source companion; developer reports smooth Fix 3 build, full campaign/device matrix unverified | Link only; confirm license scope and preserve notices |

### Important findings

- These repositories are source companions/adaptations, not necessarily self-contained builds. Their READMEs describe separately obtained upstream sources, toolchains, generated code and legally obtained game data.
- None of these entries is independently built or tested by this repository. Their statuses therefore remain `upstream-claimed`.
- No game ISOs/WUAs, title updates, proprietary game assets, generated game code, signed IPAs or certificates are imported.
- The PortLibrary account also exposes an unrelated `iSolution` repository; it was excluded from the game catalogue.
- The account-level audit does not establish the complete contents of [PortLibrary's website library](https://portlibrary.com/library/). That gap is closed by the full website audit below.


## PortLibrary full website audit (2026-12-15)

Every listing on <https://portlibrary.com/library/> was enumerated and each linked upstream repository was inspected. Full report with the complete inventory table: **[reports/portlibrary-audit-2026-12-15.md](../reports/portlibrary-audit-2026-12-15.md)**. Machine-readable data: `portlibrary_audit` and `upstream_repositories` in [ports.json](ports.json) (schema v2; earlier keys unchanged).

| Measure | Result |
|---|---|
| Website listings / listed versions | 205 / 227 |
| Versions with a linked source repository | 225 (2 have none: *Silksong Launcher*, *Prototype iOS*) |
| Distinct upstream repositories inspected | 208, all reachable on 2026-12-15 |
| Classification (versions) | static recompilation 85 · decompilation 51 · engine reimplementation 37 · native iOS port 26 · compatibility runtime 19 · experimental / proof of concept 9 |
| Repositories with OSI-only license file | 151 |
| Repositories with **no** license file | 39 |
| Source with iOS build files (+ macOS CI workflow) | 189 versions (99 with CI; CI results not checked) |
| No buildable source (README-only, IPA-only, patch-only) | 10 versions |
| Independently built or device-tested here | **0** |

### Key findings

- **No result is independently verified.** Device lists, frame rates, minimum iOS versions and "playable" states come from PortLibrary pages or developer READMEs. Where a repository's own build files state a deployment target, it is recorded separately as repository evidence.
- **Import blockers.** Six upstream repositories track material that must never be imported: prebuilt IPAs (`IGVartolu/halo3-ios-port-beta`, `royilkom-alt/applejr-cypwn-mirror`, `DevZer0D4Y/nfsu2-ios`, `LNPANDY/NX2Apple`) and Xbox 360 `default.xex` executables (`trishatiqui1224-ai/dmc4-ios`, `trishatiqui1224-ai/tekken6-ios`).
- **Prebuilt-IPA mirror.** The iSolution PS2 listings (Black, DBZ BT3, FFX, Guitar Hero II / Encore, Kingdom Hearts, MK Shaolin Monks, Naruto UN4/UN5, NFS MW PS2, Downhill Domination) link to `royilkom-alt/applejr-cypwn-mirror`, which holds only IPAs. Their buildable source is the generic PS2-to-iOS builder `royilkom-alt/PS2Apple` (MIT), not per-game source.
- **License claims on PortLibrary are not always right.** 7 versions state a license that the repository's license file does not match (including two that state GPL where no license file exists). Always use the repository's file, never the listing.
- **Many entries are companions, not complete sources.** HarbourMasters-based iOS ports, Quake-family ports and several Xbox 360 recompilations are overlays or build scripts over a separately fetched upstream; their original upstreams are recorded per repository under `original_upstream_per_readme`.
- **Upstream links that no longer resolve.** 13 repositories referenced from upstream READMEs could not be reached, including `SwagSoftware/KisakCOD` (the engine base cited by ReCoD4) and `Thealexbarney/LibHac`.

### Integration decision

Each listing has a folder under [`Games/PortLibrary/<platform>/<slug>/`](../Games/PortLibrary/README.md) with a README and `port.json`.

**Update (2026-12-15, at the repository owner's request):** the code of 202 of the 208 upstream repositories is copied into those folders at the audited commits (shared repositories in `Games/PortLibrary/_shared/`), about 15 GB, pushed in batches under GitHub's 2 GB push limit. Per-repository file and exclusion counts: [`reports/portlibrary-vendoring-2026-12-15.json`](../reports/portlibrary-vendoring-2026-12-15.json). Excluded: the 6 repositories that track IPAs or Xbox 360 executables, game data, ROMs, disc images, console executables, keys, certificates, apparent recompiler output generated from game binaries (3,756 files), files over 45 MB, and git submodules. This exceeds GitHub's recommended repository size (under 5 GB); clones are large, and the `sync-upstream` workflow's full-history checkout downloads all of it. 34 copied repositories have no license file — copying them grants no rights to their code.


## Adding a project

Add a record to `ports.json` with:

- A stable `id` and human-readable `name`.
- Game title and category tags.
- Project kind and evidence-based status.
- Original upstream repository and branch.
- Separate repository-code and game-content license fields.
- Target platforms and concise technical notes.
- An explicit integration decision: `link-only`, `submodule`, or `vendored`.

Never infer a project's license from its name, popularity, or the license of a related repository. Never describe an upstream claim as independently verified.
