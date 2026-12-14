# Build integration

Pinned upstream revisions:

- upstream-nx: https://github.com/Erikssen04/ttt2-nx — 2f64ab979505fdcb3ddf186886b4659431993d50
- upstream-golden: https://github.com/Petexy/Golden-Fist-Launcher — 7cb41fd8b50e68cb4034fdf22971927e1b1414aa

Obtain upstream sources and licensed dependencies separately. Apply patches/apple-arm64-runtime.patch to upstream-nx. The project expects privately generated recompilation sources under local/gen (including sources.cmake), and local SDK-specific dependency builds under build/ and deps/. No game data is included.

Components: ios-cpu (generated CPU compilation), ios-core (runtime and graphics integration), ios-shell (SwiftUI launcher and Apple platform integration). Build scripts record the tested local build layout; dependency preparation and game-specific code generation are not yet automated in this snapshot.
