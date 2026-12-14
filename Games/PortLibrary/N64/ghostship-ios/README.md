# Super Mario 64

PortLibrary listing: <https://portlibrary.com/port/ghostship-ios/> · Platform: N64

> **Upstream source as git submodules.** Each linked repository is attached as a submodule pinned to the audited commit (run `git submodule update --init <path>` or clone with `--recurse-submodules`). Repositories that track IPAs or console executables are not attached. Game files are never included: build with your own legally obtained copy. Nothing below has been built or tested by this repository's maintainers.

## Versions

### Ghostship iOS

- Developer: rebelancap
- Upstream: [rebelancap/Ghostship-ios](https://github.com/rebelancap/Ghostship-ios)
- Submodule: [`rebelancap__Ghostship-ios`](rebelancap__Ghostship-ios) @ `490ceade6963`
- Original upstream (per README): [HarbourMasters/Ghostship](https://github.com/HarbourMasters/Ghostship)
- Classification: `decompilation` (native (decomp))
- Listed version: 1.0.2
- Repository license file: MIT
- Build status: build scripts/overlay over separately fetched upstream (not reproduced here)
- Developer claims — min iOS: 15; architecture: —; devices: —
- Notes (claimed): iPhone and Vision Pro build; needs own SM64 ROM

### sm64coopdx iOS

- Developer: LeoManrique
- Upstream: [LeoManrique/sm64coopdx-ios](https://github.com/LeoManrique/sm64coopdx-ios)
- Submodule: [`LeoManrique__sm64coopdx-ios`](LeoManrique__sm64coopdx-ios) @ `c67680a61517`
- Original upstream (per README): [coop-deluxe/sm64coopdx](https://github.com/coop-deluxe/sm64coopdx)
- Classification: `decompilation` (native (decomp))
- Listed version: 151.1.0
- Repository license file: none-found
- Build status: source with iOS build files and macOS CI workflow (CI results not checked)
- iOS deployment target(s) in build files: 15.0
- Developer claims — min iOS: 15; architecture: —; devices: —
- Notes (claimed): sm64coopdx; CoopNet, Lua mods; needs base ROM

Full evidence: [`port.json`](port.json) · audit: [report](../../../../reports/portlibrary-audit-2026-12-15.md)
