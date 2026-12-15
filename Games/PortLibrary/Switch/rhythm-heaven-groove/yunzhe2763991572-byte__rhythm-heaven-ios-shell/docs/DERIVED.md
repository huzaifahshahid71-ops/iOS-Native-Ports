# Public interface metadata and local content

The repository carries handwritten runtime compatibility code and interface metadata:

- The supported program ID and main/sdk build IDs, used to reject incompatible inputs.
- A game profile containing service addresses, memory sizes and resource-path markers.
- A shader-chain identifier used to match locally prepared shaders to the runtime.
- Host graphics/audio/filesystem fixes and touch/controller UI source.
- A segment-only framework writer and offline export/packing/audit tools.

These identifiers and interface descriptions are not executable game images or shaders.
No decrypted program bytes, patched program images, translated shader source, compiled
game shader library, game texture, message, font, icon, key or save is included.
The geometric shell icon is generated from source by this repository.

The shell workflow accepts no game input. It compiles the MIT runtime at a pinned commit,
applies hash-checked source changes and tests only the empty startup screen. A strict
package allowlist and Mach-O section check run before the artifact is retained.

The local exporter produces game-derived files, including Guest.framework. Those outputs
are private content, must remain outside this checkout and must never be attached to a
public release, issue, pull request or Actions run. They are not covered by the runtime's
MIT license. See [content policy](CONTENT_POLICY.md).

This distinction and the shell-plus-local-packer design follow
[D2R Mobile](https://github.com/jhaizhou-ops/d2r-mobile). This project does not claim D2R's
complete raw-game preparation workflow, verified device range or gameplay test coverage.
