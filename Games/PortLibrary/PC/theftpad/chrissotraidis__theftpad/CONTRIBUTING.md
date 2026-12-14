# Contributing to TheftPad

Contributions, bug reports and device test reports are welcome.

## Reporting a problem

Open an issue with the build (**••• › Help & About › About TheftPad**), the
device and OS, which copy of GTA2 you imported, what you were doing, and what
you expected and saw. **••• › Help & About › Share Diagnostic Log…** exports the
app's log. Read it before attaching it.

Never attach GTA2 data, saves, game screenshots or videos, extracted assets,
credentials or signing material.

## Changes

- Use focused pull requests that describe the problem, the resulting behaviour
  and how you checked it.
- App, controls, import and packaging changes belong in `apple/ios` and
  `scripts/`. Engine changes belong on reG2's `theftpad` branch and reach this
  repository as patches in `patches/reG2` (`docs/BUILDING.md`).
- Keep the controls and menus consistent with MeleePad and SunPad, and preserve
  existing saves, settings and layouts.
- Run the UI tests that cover your change in the Simulator
  (`docs/TESTING.md`). A Simulator run supports review but does not show how the
  game plays on a device.

## AI assistance and credit

AI assistance is permitted, and you remain responsible for understanding and
reviewing your work. Commits must be authored and committed by a person. Do not
add `Co-Authored-By:` lines or "Generated with …" lines that name an AI tool to
commits, PR titles or PR bodies. GitHub would list the tool as a contributor.
The `Commit credits` check fails a pull request that does.

## Licence

TheftPad is AGPL-3.0-or-later, as is reG2 ([`LICENSE`](LICENSE)). Preserve
upstream licences, notices and author history
([`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md)).
