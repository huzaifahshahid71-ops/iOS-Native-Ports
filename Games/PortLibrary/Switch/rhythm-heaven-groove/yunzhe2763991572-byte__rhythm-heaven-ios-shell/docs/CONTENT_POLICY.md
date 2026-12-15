# Distribution boundary

Allowed in Git: runtime source/patches, local preparation tools, human-written
profiles/ABI metadata, content checks, documentation and license notices.

Allowed in release artifacts: only an allowlisted, source-built, content-free
host IPA, its verification report and the empty-shell UI test image/report.
The generic icon is generated from geometric shapes by this repository.

Local only: game executables and rewritten images, Guest.framework carrying game
code, RomFS, game-derived shader libraries/sources/reflection, fonts, messages,
textures, original game icons, full/filled IPAs, console keys, personal signing
material, saves and raw device logs. A derivative remains game content for this
policy even when compressed, renamed, converted or placed inside a program.

The source checker rejects binary/game input types. The shell checker rejects
all files outside its explicit allowlist and embedded game module sections.
Release automation must not download game-bearing input releases or accept them
as workflow inputs. A clean current tree is not enough if history or old release
assets still contain game data; audit and remove those separately before changing
repository visibility. Repository visibility is not changed by these tools.

The local packer refuses output inside the source checkout. A successfully filled
IPA is intended to remain local and is not an approved upload artifact.
