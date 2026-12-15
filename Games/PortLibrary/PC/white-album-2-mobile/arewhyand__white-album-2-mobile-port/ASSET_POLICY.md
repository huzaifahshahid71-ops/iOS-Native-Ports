# Asset and source distribution policy

The source distribution includes contributor-authored port code, Godot scenes and effects configuration, build recipes, tests, original app icons, the SIL OFL Noto font, and applicable notices. See [port code scope](PORTING_CODE.md) and [third-party notices](THIRD_PARTY_NOTICES.md).

Keep the following outside any public source archive:

- Original game archives and anything extracted from them, including textures, audio, fonts, video, scripts, dialogue and derivative artwork.
- Translation archives, subtitle and lyric data, and indexes generated from game bytecode.
- Screenshots or videos showing imported content, private test fixtures and reference captures.
- Personal saves, recovery files and settings. Local build outputs, native dependency binaries, SDKs, caches, signing material and credentials.
- Private project records, instructions and Git history.

The WMV extension and its pinned dependencies can be built from source. See [Apple build instructions](APPLE_PORT.md) and [native plugin build instructions](addons/wmv_video/BUILDING.md). Preserve required notices, licenses and credits with the corresponding files. The port’s license grants cover the files identified in [LICENSE](LICENSE) and [PORTING_CODE.md).
