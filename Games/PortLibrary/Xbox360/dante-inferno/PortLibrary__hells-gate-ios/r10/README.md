# Hell's Gate iOS — R10

**PortLibrary Exclusive · 0.8.8-ios.10 · Latest development preview**

R10 is the recommended version for a cleaner mobile experience.

## What's new

- Hide the Import ISO action when existing game data is detected.
- Auto-hide touch controls after five seconds of inactivity, with touch-to-reveal and held-input protection.
- Transparent settings icon in the upper-right corner.
- Optional guest-frame FPS display.
- Persistent save directory checks and diagnostics.
- 27 component checks passed in a separate iOS Simulator test harness.

## Requirements and status

- iOS / iPadOS 27.0+; ARM64.
- iPhone 17 Pro (A19 Pro) is the tested hardware for the port; other devices remain unverified.
- AOT static recompilation; no separate JIT activation for the recompiled game code.
- Compatible lawfully obtained game data and matching Title Update 2 are required.
- Experimental development build. Full gameplay, FPS and save/load are not certified.

## Distribution

These notes document a PortLibrary development build, not a published installable IPA. The source companion is not a standalone buildable game. Original game code, title-update binaries and assets are not distributed here. Upstream: [Hell's Gate Recomp](https://github.com/florinp93/hells-gate-recomp).
