/* Updates installed from the game (port/settings/features/update_install.cpp,
 * docs/UPDATES.md): a release's zip for this platform, checked against the
 * release's SHA-256 sums, unpacked beside the install (<install>/update/new,
 * on macOS beside the app), then moved into place at the next start, before
 * anything else, the old files kept aside until the start after. The user
 * folder (saves, settings, mods) is elsewhere and never touched. */
#ifndef PORT_UPDATE_INSTALL_H
#define PORT_UPDATE_INSTALL_H

#ifdef __cplusplus
extern "C" {
#endif

/* At the very start of main: a staged update moved into place, then this
 * program started again from the new files (the same arguments) and this one
 * ended. Nothing when there's none, and nothing on phones. */
void portUpdateApplyStaged(int argc, char** argv);

#ifdef __cplusplus
}

#include "port/http.h"
#include <string>
#include <vector>

namespace port_update {

enum class Mode {
  Install, // the zip: downloaded and installed from here
  Flatpak, // not on Flathub: the player installs the new bundle
  AppImage, // AppImageUpdate does, from the update information the AppImage carries (since 0.5.0:
            // Paper_Cut-<version>-x86_64.AppImage and its .zsync, tools/port/linux_packages.py); the
            // notice names no file, so the AppImages before it (papercut-<version>-linux-x64.AppImage)
            // see the new release too. No AppImage is downloaded from here.
  Elsewhere, // not a release's install (a build folder, the browser): the release page
  Android, // this version's APK: downloaded, checked, then Android's own installer asks
  AltStore, // iOS: AltStore or SideStore update it from Paper Cut's source
  Launcher, // started by RecompLauncher ($RECOMPLAUNCHER=1, recomplauncher.json), which installs and updates it:
            // nothing is checked at start, downloaded or put in place from here
};
Mode mode(std::string* why = nullptr);

/* This platform's release file: "papercut-<version>-windows-x64.zip"; on
 * phones the one app for every game version, "papercut-<version>-android-arm64.apk"
 * or "papercut-<version>-ios-unsigned.ipa". */
std::string assetName(const std::string& version);

/* SHA-256 of a file, lower-case hex; empty when it can't be read. */
std::string sha256File(const std::string& path);

/* Where the update is put together: <install>/update (macOS: beside the app). */
std::string stageDir();

/* zip (a downloaded release) unpacked into <stage>/new, its one top folder
 * dropped, then marked ready for the next start (version). false and why. */
bool stage(const std::string& zip, const std::string& version, std::string& why);

/* The version staged for the next start, or empty. */
std::string staged();

/* Smaller downloads (docs/UPDATES.md, tools/port/update_delta.py): the release's manifest of this
 * platform's package ("papercut-<version>-windows-x64.manifest.json": every file with its SHA-256) and
 * its delta from this version ("papercut-<version>-windows-x64-from-<from>.zip": only the files that
 * changed). */
std::string manifestName(const std::string& version);
std::string deltaName(const std::string& version, const std::string& from);

struct DeltaResult {
  int fromDelta = 0; // files taken from the delta
  int kept = 0;      // files copied from the install as they are
};

/* The new version put together in <stage>/new from the install's unchanged files and the delta's
 * (a downloaded zip), every file checked against the manifest (its text, already checked against the
 * release's sums), then marked ready as stage() does. Anything that doesn't match (a file changed on
 * this computer, a delta missing one) is false and why: the caller downloads the whole zip instead. */
bool stageDelta(const std::string& manifest, const std::string& deltaZip, const std::string& version,
                std::string& why, DeltaResult* result = nullptr);
/* The same with the install's folder and the stage named (tests: $TTYD_UPDATE_DELTA_TEST). */
bool stageDeltaAt(const std::string& root, const std::string& stage, const std::string& manifest,
                  const std::string& deltaZip, const std::string& version, std::string& why, DeltaResult* result);

} // namespace port_update
#endif

#endif
