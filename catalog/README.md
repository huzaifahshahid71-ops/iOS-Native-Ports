# Extended iOS Port Catalogue

This catalogue extends the existing Xbox 360 static-recompilation imports in `Games/` with separately reviewed projects discovered across the wider iOS porting ecosystem.

- Machine-readable index: [ports.json](ports.json)
- Discovery source: [PortLibrary](https://portlibrary.com/library/)
- Additional directory: [Native Ports](https://ports.matheusbrauna.com.br/)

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
