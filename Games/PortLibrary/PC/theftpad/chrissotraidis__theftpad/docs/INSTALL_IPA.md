# Install the IPA

`scripts/package-ios.sh` produces `dist/TheftPad-<version>-unsigned.ipa`: an
arm64 app for iPhone and iPad (iOS 16 or later) with `SDL3.framework`,
`reg2.framework` and `libopenal.1.dylib`, and no game data, save,
certificate or provisioning profile. It is for your own devices and is not
distributed.

1. Build the IPA with [PadMint](https://github.com/chrissotraidis/padmint) or
   from source ([`BUILDING.md`](BUILDING.md)), or build a signed copy directly
   with `TP_DEVELOPMENT_TEAM=<team-id> ./scripts/ios-build-app.sh device Debug`.
2. Re-sign the IPA with your Apple identity, signing everything in
   `Frameworks` (`SDL3.framework`, `reg2.framework`, `libopenal.1.dylib`)
   along with the app.
3. Install it (`xcrun devicectl device install app`, Xcode's Devices window, or
   the sideloading tool you use).
4. Open TheftPad and import your GTA2 copy: **Choose GTA2 Folder or File…**,
   or copy the folder into **Files › TheftPad › Import** and choose **Import
   from TheftPad Folder**.

Saves and settings live in the app's container and survive in-place updates.
Deleting the app, or installing with a different bundle identifier or team,
removes or separates them; **••• › Game Data & Saves › Back Up Saves to Files**
copies them to Files first.
