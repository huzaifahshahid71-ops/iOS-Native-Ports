# Source companion — build notes

This package preserves the exact local source changes, rather than redistributing the retail game or the generated game executable.

1. Clone EdgeOfTimeRecomp and check out the commit in revisions.json. Initialize the pinned project submodules and the ReXGlue SDK v0.10.0 source tree with its own dependencies. Check each dependency revision.
2. Apply the patches to their corresponding repositories: upstream, rexglue-sdk, moltenvk, plume and fmt. Copy overlays/plume_uikit.mm into thirdparty/plume/. Copy ios/ into the project root. Preserve all upstream license notices.
3. Supply your own compatible retail disc and matching TU1. Extract base modules and both update patches locally. The preflight and title-update helpers document the expected paths.
4. Build the host PKZLib and XenosRecomp utilities and install the pinned macOS ARM64 ReXGlue host SDK. Generate both guest modules with the matching update; run ios/arm64_memory_barriers.py after codegen.
5. Build the shader cache from local inputs. The local Fix 3 cache includes 165 shaders captured during diagnostics in addition to the initial disc scan. The source companion includes the cache-generation and merge scripts but not those captured inputs or generated blobs. Exact cache reproduction requires obtaining those inputs locally and validating them. Run the split and chunk scripts in the documented source workflow; the final chunk script checks the expected 14,398 entries.
6. Configure the iPhoneOS cross-build using ios/runtime, arm64 and deployment target 18.0. Build target reeot. The existing packaging helper verifies the local binaries and stages locally supplied TU1 patches before signing.

The local build used Xcode with iPhoneOS SDK 27.2, CMake, Ninja, the pinned ReXGlue 0.10.0 SDK and native macOS shader tools. This is a development source snapshot, not a fully automated clean-room build recipe. Review the scripts and paths before use.

Do not commit or distribute game-local/, title-update-local/, assets/, generated/, out/, original ISO files, game-derived executable modules, or IPA files without the necessary redistribution rights.
