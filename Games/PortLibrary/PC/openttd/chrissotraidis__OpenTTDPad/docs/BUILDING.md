# Building OpenTTDPad

Players can download the app or build it with PadMint
([Get OpenTTDPad](../README.md#get-openttdpad)). This page is for building from source.

## Build from source

You need an Apple Silicon Mac with Xcode, CMake, Ninja, Git, curl and unzip,
and about 10 GB of free space.

```sh
git clone https://github.com/chrissotraidis/OpenTTDPad.git
cd OpenTTDPad
./scripts/bootstrap-reference.sh   # pinned sources and free content
./scripts/build-device.sh
./scripts/package-ipa.sh           # build/artifacts/OpenTTDPad-unsigned.ipa
```

Sign and install the IPA with a sideloading tool that signs it with your own
Apple ID, such as Sideloadly or AltStore, or with Xcode or `devicectl`. For the
iPad Simulator, run `./scripts/bootstrap-ios.sh` and then
`./scripts/run-simulator.sh booted`.

## Checks

For code, read [CONTRIBUTING.md](../CONTRIBUTING.md). `./scripts/check-local.sh`
runs the full set of checks on a Mac: hygiene, host tests, Simulator UI tests and
the device build. `./scripts/check-local.sh --quick` runs hygiene and host tests
only. The two-stage cross-compile and CI design are in
[build system and CI](07-build-and-ci.md), and the release process in
[RELEASING.md](RELEASING.md).

## Project map

| Path | Purpose |
|---|---|
| `engine/` | Pinned OpenTTD 15.3 plus isolated iOS and touch changes |
| `engine/src/os/ios/` | Scene delegate, on-screen controls, Files, haptics and settings |
| `engine/src/touch/` | Platform-neutral gesture recognizer and touch targets |
| `os/ios/` | App metadata and icon |
| `patches/` | Patches to the pinned SDL sources |
| `scripts/` | Bootstrap, build, package, test and release checks |
| `tests/ios-ui/` | XCTest UI scenarios |
| `docs/` | Architecture, touch design, status, [release notes](releases/) and [releasing](RELEASING.md) |
| `padmint.json` | PadMint build recipe |
