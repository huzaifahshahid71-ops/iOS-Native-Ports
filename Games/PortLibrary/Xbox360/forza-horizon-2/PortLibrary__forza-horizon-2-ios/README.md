# Forza Horizon 2 iOS — PortLibrary Europe adaptation

Experimental source-only pre-release v0.1.0-alpha.1. This is an adaptation patch for [Horizon2iOS](https://github.com/ibuhs/Horizon2iOS), not a standalone game or official release.

**Website:** [PortLibrary](https://portlibrary.com/)

## Status
- Europe: Title ID 4D530AA4, Media ID 15E4FA3D, version 0.0.0.6. Local ARM64 iOS 26 build and Direct Metal initialization succeeded.
- Mac test through PlayCover: runtime reported approximately 30 guest FPS after initial shader compilation; the user reported manually closing the app; the log ended with SIGSEGV, whose relation to shutdown is not established. Racing stability and physical iPhone support are unverified.
- USA: metadata/hash profile included, but the USA native engine is not included in the Europe build. True dual-engine support is not implemented.
- Import ISO launcher compiled; native Mac file picker did not work in the test. Placing the matching ISO in Documents succeeded.
- The experimental Europe overrides require further runtime validation.

## Build locally
Use your own legally acquired disc image. No ISO, game executable, generated game code, IPA or signing certificate is included.

1. Clone the upstream source and select the tested revision:
   ```sh
   git clone https://github.com/ibuhs/Horizon2iOS.git
   cd Horizon2iOS
   git checkout f4ddcdcebfbd7ea723b466639d4d3104685df269
   git apply /absolute/path/to/portlibrary-europe.patch
   ```
2. Follow the upstream README to install ReXGlue SDK 0.13.1 and build its patched iOS runtime and XeniOS Direct Metal driver (tested XeniOS revision 0761cac73829cbb7dc2b85ba4060fe01e6d4bb27). Use iOS 26.0 as deployment target. Build the runtime and Metal driver before the app.
3. Stage and generate the Europe executable privately:
   ```sh
   python3 stage_europe.py "/path/to/your/Forza Horizon 2 Europe.iso"
   rexglue_sdk="/path/to/extracted/rexglue-sdk/mac-arm64"
   (cd local/europe && "$rexglue_sdk/bin/rexglue" codegen fh2_manifest.toml)
   ```
4. Use the upstream app build instructions with these additional CMake options:
   ```sh
   -DCMAKE_OSX_DEPLOYMENT_TARGET=26.0
   -DFH2_EUROPE_EXPERIMENTAL=ON
   -DFH2_GENERATED_DIR="$PWD/local/europe/generated/default"
   -DFH2_BUNDLE_IDENTIFIER=com.portlibrary.forzahorizon2
   ```
   Keep the ReXGlue SDK, runtime and Metal driver options from the upstream instructions.
5. Sign the locally generated app with your own compatible signing identity, then import the matching ISO or place it in the app's Documents/Forza Horizon 2.iso. Do not redistribute the generated app without the appropriate rights.

## Credits and rights
Upstream: ibuhs/Horizon2iOS; FH2 Recompiled by Gabrick75; ReXGlue; XeniOS. Retain the upstream license notices and comply with the applicable licenses. See the upstream README and third-party directory. This patch does not grant rights to Forza Horizon 2 or third-party code. Forza Horizon 2 belongs to its respective rights holders.
