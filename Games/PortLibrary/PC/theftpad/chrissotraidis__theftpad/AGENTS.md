# Working on TheftPad

Read [CONTRIBUTING.md](CONTRIBUTING.md) before implementation. Keep changes
simple, focused and consistent with the existing app design, which follows
MeleePad and SunPad. Recheck the touch controls and the ••• menu after changing
their wiring. Do not suggest Figma.

## Contributors

- **Only people are listed as contributors. Agents never are.** Claude Code,
  Codex, Copilot, Cursor, Gemini and every other AI tool must never appear in
  TheftPad's Contributors list. A commit's author and committer must be a
  person, and no commit message, PR title or PR body may carry a
  `Co-Authored-By:` line naming an AI tool, `noreply@anthropic.com` or a
  "Generated with …" line. Describing AI use in prose, as the README's AI note
  does, is fine.
- GitHub builds the Contributors sidebar from commit authors and co-author
  lines, so removing a name later means rewriting `main`. Check before you
  commit: `git log --format='%an <%ae> %cn <%ce>%n%b'`.
- Before merging anyone's PR, read its commits. If one credits an AI tool, ask
  the contributor to fix it or squash-merge with the line removed. The
  `Commit credits` check fails such a PR and flags such a push to `main`, and
  `.claude/settings.json` turns off Claude Code's own co-author line here.

## Game data and privacy

- Never commit, attach or upload GTA2 data, executables, music, movies, saves,
  extracted assets or game screenshots. The owner's copy lives in the ignored
  `ref/` folder, and test frames stay in the ignored `build/uitest/`.
- Pictures in `docs/readme/` show TheftPad's interface over
  `docs/readme/city-backdrop.jpg` only. Regenerate them with
  `scripts/readme-images.sh`.
- Never download game data to satisfy a test. Never publish signing material,
  credentials or diagnostic logs that contain personal information.
- The repository publishes TheftPad's source code and PadMint build recipe only.
  Compiled builds contain unlicensed decompiled game code
  (`docs/LEGAL_AND_PROVENANCE.md`), so never attach or distribute an IPA in a
  GitHub release, TestFlight or the App Store.

## Ownership and dependencies

- TheftPad owns the iOS app (`apple/ios`), its tests, scripts and docs. Engine
  changes go on the `theftpad` branch of `build/upstream/reG2` and are exported
  to `patches/reG2` with `scripts/export-patches.sh`. reG2 is pinned to a full
  commit in `scripts/pins.sh`. Never follow a floating branch or tag.
- Preserve upstream names, author history, licence texts and per-file
  attribution. Describe TheftPad's changes separately from reG2 and gta2_re.

## Changes and validation

- Understand and explain each accepted change. Fix a concrete problem, and avoid
  unrelated refactors, duplicate implementations and speculative optimizations.
- For a behavioural repair, reproduce the failure and add a focused UI test
  where feasible.
- Run the Simulator UI tests that cover the change
  (`scripts/ios-uitest.sh <test> <simulator>`), or the full suite with
  `scripts/ios-uitest-suite.sh <simulator>`. Report failures and checks you
  could not run directly.
- The Simulator draws OpenGL ES in software. A build or a Simulator run does not
  prove speed, feel, sound, multi-touch or controllers on a device. Record the
  device, OS, build and scenario for every device claim in `docs/TESTING.md`.
- Preserve game data, saves, settings, touch layouts and signing identity on
  existing installations.

Do not describe a change as merged, published or device-validated before it is.
