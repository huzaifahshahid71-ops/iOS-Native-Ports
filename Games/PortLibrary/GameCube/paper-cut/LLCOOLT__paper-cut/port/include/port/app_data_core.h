// The player's data kept safe around the universal app (0.7.0), with no game code in it: the iOS app's
// backups, restores and the move from the old one-version apps (port/settings/features/app_move.cpp), and the
// iOS bridge apps' archive (port/ios/bridge). Android does the same in Java (AppData.java). Plain C++17 and
// zlib's crc32/inflate, so a unit test builds it on its own (tools/port/app_data_test.cpp).
//
// - backup(): a zip of the user folder (no disc image, no cache the game makes again), written to a .part file,
//   read back whole (every CRC) and only then named .zip, in the backups folder.
// - Changes are all or nothing: new files are unpacked into a staging folder on the same volume and checked
//   first; then a journal of the renames is written (synced), then the renames. A start finds a journal left
//   part way and finishes it (each staged file was checked already); a staging folder without a journal is a
//   change that never got that far and is dropped (nothing was touched).
// - The move archive (papercut-move.txt + Saves/<path> entries, stored): the bridge's manifest lists every file's
//   SHA-256 and size; the import checks each against it, then memory card files whole and Paper Mario's, then
//   settings readable, before anything changes. Files both apps have and that differ are the player's choice;
//   the side not used is kept in a backup either way.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace appdata {

struct Places {
  std::string user;    // the user folder (saves, settings, library)
  std::string backups; // where the whole-folder backups go
  std::string work;    // the journal, requests, markers
  std::string staging; // a staging folder on the user folder's volume
  std::string region;  // where an import writes the release it came from ("jp", "eu", "us"), so the next start
                       // plays it, as Android's move does (iOS: the universal app's region.txt); "" none
};

std::string sha256File(const std::string& path); // "" if it can't be read
std::string sha256Bytes(const void* data, size_t size);

// the user folder's files to keep (relative paths, '/'), caches and disc images left out
std::vector<std::string> listUserFiles(const std::string& user);

// --- zips (stored entries written; stored and deflated read) ---
bool writeZip(const std::string& zip, const std::vector<std::pair<std::string, std::string>>& entries /* name, file */,
              const std::vector<std::pair<std::string, std::string>>& texts /* name, contents */, std::string& why);
// null-equivalent "": every entry reads back whole (CRCs) and there are count of them (count < 0: any)
std::string checkZip(const std::string& zip, int count);
struct ZipItem {
  std::string name;
  uint64_t size = 0;
};
bool listZip(const std::string& zip, std::vector<ZipItem>& out, std::string& why);
// one entry's bytes to a file (CRC checked), or into text when to is ""
bool extractZip(const std::string& zip, const std::string& name, const std::string& to, std::string* text,
                std::string& why);

// --- the start's step, for a screen while it runs (its own thread: progress is read from another) ---
// whether atStart has anything to do (a journal, a restore or import asked for, the first start's backup)
bool needsWork(const Places& p);
// what atStart is doing (step: "backup", "restore", "import" or "" while it looks) and how far, 0-100
int progress(std::string& step);

// --- backups ---
// the backup's file name, or "" and why
std::string backup(const Places& p, const std::string& reason, std::string& why);
// "name\tlabel\n" lines, newest first
std::string listBackups(const Places& p);
std::string backupLabel(const std::string& name);

// --- the bridge's archive ---
bool writeMoveArchive(const std::string& user, const std::string& from, const std::string& zip, int* files,
                      std::string& why);

// --- the import: staged and checked; then the conflicts are the player's; then commit at a start ---
struct Staged {
  std::string from;                    // "jp" or "eu"
  int files = 0;                       // files staged
  std::vector<std::string> conflicts;  // relative paths both have, different
};
bool stageImport(const Places& p, const std::string& zip, Staged& out, std::string& why);
// the player's answer (useMoved) written as the request for the next start; false and why
bool requestImport(const Places& p, const Staged& s, bool useMoved, std::string& why);
void dropStaging(const Places& p);

// --- restore ---
bool requestRestore(const Places& p, const std::string& name, std::string& why);

// --- at each start, before anything reads the user folder: a journal finished, a requested restore or import
// done, the first start's backup ("before-0.7.0"). Returns a line for the player ("" for none). ---
std::string atStart(const Places& p);

// the last import's library.txt lines left out: disc images in the old app's own folder, which this app can't read
// (iOS's sandbox; the discs stay with the old app). The player adds the disc again.
int discsLeftBehind();

// the marker a finished import leaves ("time files"), by from
std::string importedMarker(const Places& p, const std::string& from);

// content checks for a file brought in: "" or why not
std::string checkContent(const std::string& rel, const std::string& path);

} // namespace appdata
