# Known issues

Last updated: 2026-12-04

1. **Hardware checks remaining.** Build 25 passed the touch gameplay
   test on an M2 iPad Pro. Physical Xbox input, TV output, two-thumb driving,
   audio quality and sustained performance still need hands-on testing.
2. **The Simulator is too slow to play.** It renders OpenGL ES on the CPU: the
   intro and menus run at a few frames a second and a city takes minutes to
   start, with reG2's ambient occlusion pass alone taking several. Simulator
   runs prove function, never speed. `scripts/sim-seed-game-data.sh` turns
   ambient occlusion off for tests.
3. **3D sound is only checked to load.** OpenAL Soft is built for iOS and
   reG2's SOUND › 3D SOUND loads it ("3D sound: OpenAL Soft" in the log); how
   it sounds needs a listen on a device.
4. **Changing the game data closes the app.** reG2 runs from the game folder and
   is loaded once, so a reimport or removal from the three-dot menu ends with
   **Close TheftPad**; open it again to continue.
5. **Simultaneous touches untested by automation.** XCUITest drives one finger
   at a time. Each stick and button tracks its own touch, as in SunPad, but
   stick + FIRE or GAS + steering together needs hands-on testing.
6. **reG2's network game is compiled in.** MULTIPLAYER stays in reG2's start
   menu; TheftPad does not test or support it.
7. **Upstream:** reG2's `port/packaging/deps.sh macos` fails its final
   `lipo -verify_arch` check with current Xcode after building everything;
   reG2 has never run its arm64 macOS build before (`port/docs/64bit.md`), and
   TheftPad's macOS reference run is the first such run recorded here.
