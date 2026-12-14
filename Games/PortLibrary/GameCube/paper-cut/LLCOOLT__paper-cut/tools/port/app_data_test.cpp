// Unit test of the universal app's data safety (port/include/port/app_data_core.h: the iOS backups, restores,
// the move file from the old apps). Builds on its own with zlib:
//   c++ -std=c++17 -Iport/include tools/port/app_data_test.cpp port/settings/features/app_data_core.cpp -lz -o t
//   ./t <empty scratch folder>
// Every case ends with the user folder's files hashed and compared: nothing lost, nothing changed unless asked.
#include "port/app_data_core.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>

namespace fs = std::filesystem;
using Hashes = std::map<std::string, std::string>;

static int sFailed = 0;
#define CHECK(c, what)                                                                                                \
  do {                                                                                                                \
    if (!(c)) {                                                                                                       \
      std::printf("  FAIL: %s\n", what);                                                                              \
      sFailed++;                                                                                                      \
    } else {                                                                                                          \
      std::printf("  ok: %s\n", what);                                                                                \
    }                                                                                                                 \
  } while (0)

static void put(const std::string& path, const std::string& data) {
  fs::create_directories(fs::path(path).parent_path());
  std::ofstream(path, std::ios::binary) << data;
}

static std::string gci(char region, char fill) {
  std::string g(0x40 + 2 * 0x2000, fill);
  g[0] = 'G', g[1] = '8', g[2] = 'M', g[3] = region;
  return g;
}

static Hashes hashes(const std::string& dir) {
  Hashes h;
  for (const std::string& rel : appdata::listUserFiles(dir)) {
    h[rel] = appdata::sha256File(dir + "/" + rel);
  }
  return h;
}

static void show(const char* label, const Hashes& h) {
  std::printf("  %s:\n", label);
  for (const auto& e : h) {
    std::printf("    %s %s\n", e.second.substr(0, 16).c_str(), e.first.c_str());
  }
}

static appdata::Places places(const std::string& root) {
  appdata::Places p;
  p.user = root + "/Saves";
  p.backups = root + "/Backups";
  p.work = root + "/.papercut-move";
  p.staging = root + "/.papercut-move-staging";
  fs::create_directories(p.user);
  return p;
}

static int countBackups(const appdata::Places& p, const std::string& reason) {
  int n = 0;
  std::error_code ec;
  for (auto& e : fs::directory_iterator(p.backups, ec)) {
    n += e.path().filename().string().find(reason) != std::string::npos;
  }
  return n;
}

int main(int argc, char** argv) {
  if (argc < 2) {
    std::printf("usage: %s <scratch folder>\n", argv[0]);
    return 2;
  }
  const std::string root = argv[1];
  fs::remove_all(root);
  // the old JP app's folder, and the universal app's (an in-place upgrade of the US app, with its own data)
  const appdata::Places old = places(root + "/old"), uni = places(root + "/uni");
  put(old.user + "/settings.txt", "language=1\nmsaa=0\n");
  put(old.user + "/library.txt", "Documents/jp.iso\n");
  put(old.user + "/JAP/Card A/01-G8MJ-mariost.gci", gci('J', 'j'));
  put(old.user + "/art_cache/x.png", "cache");
  put(uni.user + "/settings.txt", "language=0\nmsaa=1\n");
  put(uni.user + "/library.txt", "Documents/us.iso\n");
  put(uni.user + "/USA/Card A/01-G8ME-mariost.gci", gci('E', 'u'));
  const Hashes oldBefore = hashes(old.user), uniBefore = hashes(uni.user);

  std::printf("1. first start of the universal app (an upgrade in place): the backup first, nothing changed\n");
  std::string notice = appdata::atStart(uni);
  CHECK(countBackups(uni, "before-0.7.0") == 1, "a before-0.7.0 backup was made");
  CHECK(hashes(uni.user) == uniBefore, "the user folder is unchanged");
  appdata::atStart(uni);
  CHECK(countBackups(uni, "before-0.7.0") == 1, "a second start makes no second one");
  show("universal app's files", hashes(uni.user));

  std::printf("2. the bridge's move file\n");
  const std::string move = root + "/move-jp.zip";
  std::string why;
  int files = 0;
  CHECK(appdata::writeMoveArchive(old.user, "jp", move, &files, why), "written");
  CHECK(files == 3, "3 files (the cache left out)");
  CHECK(hashes(old.user) == oldBefore, "the old app's folder is unchanged");

  std::printf("3. a truncated move file: refused, nothing changed\n");
  {
    std::ifstream in(move, std::ios::binary);
    std::string all((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    put(root + "/cut.zip", all.substr(0, all.size() / 2));
    appdata::Staged s;
    CHECK(!appdata::stageImport(uni, root + "/cut.zip", s, why), ("refused: " + why).c_str());
    CHECK(!fs::exists(uni.staging) || fs::is_empty(uni.staging), "no staging left");
    CHECK(hashes(uni.user) == uniBefore, "the user folder is unchanged");
  }
  std::printf("4. a damaged move file (one byte of a save changed): refused, nothing changed\n");
  {
    std::ifstream in(move, std::ios::binary);
    std::string all((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    const size_t at = all.find(std::string(64, 'j'));
    all[at + 10] = 'X';
    put(root + "/bad.zip", all);
    appdata::Staged s;
    CHECK(!appdata::stageImport(uni, root + "/bad.zip", s, why), ("refused: " + why).c_str());
    CHECK(hashes(uni.user) == uniBefore, "the user folder is unchanged");
  }
  std::printf("5. no room for the backup (the backups folder can't be written): the move stops, nothing changed\n");
  {
    appdata::Places blocked = uni;
    blocked.backups = root + "/blocked-file";
    put(blocked.backups, "a file where the folder should be");
    appdata::Staged s;
    CHECK(appdata::stageImport(blocked, move, s, why), "staged and checked");
    CHECK(appdata::requestImport(blocked, s, true, why), "asked for");
    notice = appdata::atStart(blocked);
    std::printf("  notice: %s\n", notice.c_str());
    CHECK(hashes(uni.user) == uniBefore, "the user folder is unchanged");
  }
  std::printf("6. the move, the player keeping this app's settings (the moved ones kept aside)\n");
  {
    appdata::Staged s;
    CHECK(appdata::stageImport(uni, move, s, why), "staged and checked");
    CHECK(s.conflicts.size() == 1 && s.conflicts[0] == "settings.txt", "one file both have: settings.txt");
    CHECK(appdata::requestImport(uni, s, false, why), "asked for (keep this app's)");
    CHECK(hashes(uni.user) == uniBefore, "nothing changed before the next start");
    notice = appdata::atStart(uni);
    std::printf("  notice: %s\n", notice.c_str());
    const Hashes after = hashes(uni.user);
    show("after", after);
    CHECK(after.at("settings.txt") == uniBefore.at("settings.txt"), "this app's settings kept");
    CHECK(after.at("JAP/Card A/01-G8MJ-mariost.gci") == oldBefore.at("JAP/Card A/01-G8MJ-mariost.gci"),
          "the JP save arrived, the same bytes");
    CHECK(after.at("USA/Card A/01-G8ME-mariost.gci") == uniBefore.at("USA/Card A/01-G8ME-mariost.gci"),
          "the US save untouched");
    std::ifstream lib(uni.user + "/library.txt");
    std::string l((std::istreambuf_iterator<char>(lib)), std::istreambuf_iterator<char>());
    CHECK(l == "Documents/us.iso\nDocuments/jp.iso\n", "library.txt has both apps' discs");
    CHECK(countBackups(uni, "before-move-from-jp") == 1, "a before-move backup");
    CHECK(countBackups(uni, "moved-from-jp") == 1, "and the moved settings kept aside");
    CHECK(fs::exists(appdata::importedMarker(uni, "jp")), "the imported marker");
    CHECK(hashes(old.user) == oldBefore, "the old app's folder is unchanged");
  }
  const Hashes afterMove = hashes(uni.user);
  std::printf("7. the same move again: nothing to ask, nothing changed\n");
  {
    appdata::Staged s;
    CHECK(appdata::stageImport(uni, move, s, why), "staged");
    CHECK(s.conflicts.size() == 1, "settings.txt still differs (kept this app's): asked again");
    CHECK(appdata::requestImport(uni, s, false, why), "keep this app's");
    appdata::atStart(uni);
    CHECK(hashes(uni.user) == afterMove, "the user folder is the same as after the first move");
  }
  std::printf("8. a newer save here than the move's: asked; using the moved one keeps this one in the backup\n");
  {
    put(uni.user + "/JAP/Card A/01-G8MJ-mariost.gci", gci('J', 'n')); // played on since
    const Hashes newer = hashes(uni.user);
    appdata::Staged s;
    CHECK(appdata::stageImport(uni, move, s, why), "staged");
    bool asked = false;
    for (auto& c : s.conflicts) {
      asked |= c == "JAP/Card A/01-G8MJ-mariost.gci";
    }
    CHECK(asked, "the save is among the files asked about");
    CHECK(appdata::requestImport(uni, s, true, why), "use the moved ones");
    appdata::atStart(uni);
    CHECK(hashes(uni.user).at("JAP/Card A/01-G8MJ-mariost.gci") == oldBefore.at("JAP/Card A/01-G8MJ-mariost.gci"),
          "the moved save is in place");
    // the newer one is in the newest before-move backup
    std::string newest;
    fs::file_time_type at{};
    for (auto& e : fs::directory_iterator(uni.backups)) {
      const std::string n = e.path().filename().string();
      if (n.find("before-move-from-jp") != std::string::npos && (newest.empty() || e.last_write_time() >= at)) {
        newest = n;
        at = e.last_write_time();
      }
    }
    std::string text;
    CHECK(appdata::extractZip(uni.backups + "/" + newest, "Saves/JAP/Card A/01-G8MJ-mariost.gci", "", &text, why) &&
              appdata::sha256Bytes(text.data(), text.size()) == newer.at("JAP/Card A/01-G8MJ-mariost.gci"),
          "the newer save is in the backup made before it");
  }
  std::printf("9. ended part way through the renames: the next start finishes them\n");
  {
    const Hashes before = hashes(uni.user);
    fs::create_directories(uni.staging);
    put(uni.staging + "/settings.txt", "language=5\n");
    put(uni.staging + "/new.txt", "new\n");
    // (the journal written, one rename made, then the end)
    std::ofstream(uni.work + "/journal.txt") << "papercut-journal 1\nM " << uni.staging << "/settings.txt\t" << uni.user
                                              << "/settings.txt\nM " << uni.staging << "/new.txt\t" << uni.user
                                              << "/new.txt\ncommit\n";
    fs::rename(uni.staging + "/settings.txt", uni.user + "/settings.txt");
    appdata::atStart(uni);
    CHECK(!fs::exists(uni.work + "/journal.txt"), "the journal is done");
    CHECK(fs::exists(uni.user + "/new.txt"), "the rename left was made");
    CHECK(hashes(uni.user).size() == before.size() + 1, "every other file still there");
  }
  std::printf("10. ended before the journal was complete: dropped, nothing changed\n");
  {
    const Hashes before = hashes(uni.user);
    fs::create_directories(uni.staging);
    put(uni.staging + "/settings.txt", "language=9\n");
    std::ofstream(uni.work + "/journal.txt") << "papercut-journal 1\nM " << uni.staging << "/settings.txt\t" << uni.user
                                              << "/settings.txt\n"; // (no commit line)
    appdata::atStart(uni);
    CHECK(hashes(uni.user) == before, "the user folder is unchanged");
    CHECK(!fs::exists(uni.staging), "the staging dropped");
  }
  std::printf("11. restore the first backup: back as before the upgrade; what was there backed up first\n");
  {
    std::string first;
    for (auto& e : fs::directory_iterator(uni.backups)) {
      const std::string n = e.path().filename().string();
      if (n.find("before-0.7.0") != std::string::npos) {
        first = n;
      }
    }
    const Hashes before = hashes(uni.user);
    CHECK(appdata::requestRestore(uni, first, why), "asked for");
    appdata::atStart(uni);
    const Hashes after = hashes(uni.user);
    for (const auto& e : uniBefore) {
      CHECK(after.count(e.first) && after.at(e.first) == e.second, ("restored " + e.first).c_str());
    }
    CHECK(countBackups(uni, "before-restore") == 1, "a before-restore backup");
    // and that one restores what was there (the restore undone)
    std::string undo;
    for (auto& e : fs::directory_iterator(uni.backups)) {
      const std::string n = e.path().filename().string();
      if (n.find("before-restore") != std::string::npos) {
        undo = n;
      }
    }
    CHECK(appdata::requestRestore(uni, undo, why), "the undo asked for");
    appdata::atStart(uni);
    const Hashes undone = hashes(uni.user);
    bool same = true;
    for (const auto& e : before) {
      same &= undone.count(e.first) && undone.at(e.first) == e.second;
    }
    CHECK(same, "the restore undone: every file as before it");
  }
  std::printf("12. a backup cut off part way (a .part left by a kill): dropped at the next start, nothing changed\n");
  {
    const Hashes before = hashes(uni.user);
    put(uni.backups + "/papercut-backup-20261213-010203-before-0.7.0.zip.part", "half a zip");
    appdata::atStart(uni);
    CHECK(!fs::exists(uni.backups + "/papercut-backup-20261213-010203-before-0.7.0.zip.part"), "the .part dropped");
    CHECK(hashes(uni.user) == before, "the user folder is unchanged");
  }
  std::printf("13. the first start's backup can't be made (no room): the player is told, nothing changed\n");
  {
    const appdata::Places fresh = places(root + "/full");
    put(fresh.user + "/settings.txt", "language=0\n");
    put(fresh.user + "/USA/Card A/01-G8ME-mariost.gci", gci('E', 'f'));
    const Hashes before = hashes(fresh.user);
    appdata::Places blocked = fresh;
    blocked.backups = root + "/full-blocked-file";
    put(blocked.backups, "a file where the folder should be");
    notice = appdata::atStart(blocked);
    std::printf("  notice: %s\n", notice.c_str());
    CHECK(notice.find("couldn't back up") != std::string::npos, "a notice says the backup wasn't made");
    CHECK(hashes(fresh.user) == before, "the user folder is unchanged");
    CHECK(appdata::needsWork(fresh), "tried again at the next start");
    notice = appdata::atStart(fresh);
    CHECK(countBackups(fresh, "before-0.7.0") == 1 && notice.empty(), "with room again: made, no notice");
  }
  std::printf("14. iOS: the old app's discs stay behind (its folder can't be read); region.txt set to the release\n");
  {
    const appdata::Places jp = places(root + "/iosjp");
    appdata::Places ios = places(root + "/iosuni");
    ios.region = root + "/iosuni-support/region.txt"; // (Library/Application Support/PaperCut/region.txt)
    put(jp.user + "/library.txt",
        "~/Documents/disc.iso\n/var/mobile/Containers/Data/Application/1234-ABCD/Documents/old.iso\n"
        "/private/var/mobile/Library/Mobile Documents/com~apple~CloudDocs/jp.iso\n");
    put(jp.user + "/last_disc.txt", "~/Documents/disc.iso\n");
    put(jp.user + "/JAP/Card A/01-G8MJ-mariost.gci", gci('J', 'i'));
    put(ios.user + "/library.txt", "~/Documents/us.iso\n");
    put(ios.user + "/USA/Card A/01-G8ME-mariost.gci", gci('E', 'i'));
    appdata::atStart(ios); // (the first start's backup)
    const std::string mv = root + "/move-iosjp.zip";
    CHECK(appdata::writeMoveArchive(jp.user, "jp", mv, &files, why), "the bridge's move file");
    appdata::Staged s;
    CHECK(appdata::stageImport(ios, mv, s, why), "staged and checked");
    CHECK(appdata::requestImport(ios, s, true, why), "asked for");
    notice = appdata::atStart(ios);
    std::printf("  notice: %s\n", notice.c_str());
    std::ifstream lib(ios.user + "/library.txt");
    std::string l((std::istreambuf_iterator<char>(lib)), std::istreambuf_iterator<char>());
    std::printf("  library.txt: %s", l.c_str());
    CHECK(l == "~/Documents/us.iso\n/private/var/mobile/Library/Mobile Documents/com~apple~CloudDocs/jp.iso\n",
          "library.txt: this app's disc kept, the old app's folder's discs left out, the one outside kept");
    CHECK(appdata::discsLeftBehind() == 2, "two discs left behind (the player is asked to add the disc again)");
    std::ifstream reg(ios.region);
    std::string r((std::istreambuf_iterator<char>(reg)), std::istreambuf_iterator<char>());
    CHECK(r == "jp", "region.txt says jp: the next start plays the JP release");
    CHECK(hashes(ios.user).at("JAP/Card A/01-G8MJ-mariost.gci") == appdata::sha256File(jp.user + "/JAP/Card A/01-G8MJ-mariost.gci"),
          "the JP save arrived");
    CHECK(!fs::exists(ios.work + "/journal.txt"), "the journal is done");

    // a universal app with no library of its own, the old one's only in its own folder: no empty list brought in
    appdata::Places bare = places(root + "/iosbare");
    bare.region = root + "/iosbare-support/region.txt";
    put(bare.user + "/USA/Card A/01-G8ME-mariost.gci", gci('E', 'b'));
    appdata::atStart(bare);
    put(jp.user + "/library.txt", "~/Documents/disc.iso\n");
    CHECK(appdata::writeMoveArchive(jp.user, "jp", mv, &files, why), "a move file with only the old app's disc");
    CHECK(appdata::stageImport(bare, mv, s, why) && appdata::requestImport(bare, s, true, why), "staged, asked for");
    appdata::atStart(bare);
    CHECK(!fs::exists(bare.user + "/library.txt"), "no library.txt of stale discs brought in");
    CHECK(appdata::discsLeftBehind() == 1, "one disc left behind");
    CHECK(fs::exists(bare.region), "region.txt written");
    CHECK(fs::exists(bare.user + "/last_disc.txt") && fs::exists(bare.user + "/JAP/Card A/01-G8MJ-mariost.gci"),
          "the rest moved");
  }
  std::printf("15. a journal ended part way carries region.txt too: the next start writes it\n");
  {
    appdata::Places ios = places(root + "/iosuni");
    ios.region = root + "/iosuni-support/region.txt";
    fs::remove(ios.region);
    std::ofstream(ios.work + "/journal.txt") << "papercut-journal 1\nK " << ios.region << "\teu\ncommit\n";
    appdata::atStart(ios);
    std::ifstream reg(ios.region);
    std::string r((std::istreambuf_iterator<char>(reg)), std::istreambuf_iterator<char>());
    CHECK(r == "eu", "region.txt written by the roll forward");
  }
  CHECK(hashes(old.user) == oldBefore, "the old app's folder never changed");
  show("old app's files (unchanged)", hashes(old.user));
  std::printf("%s: %d failed\n", sFailed ? "FAILED" : "PASSED", sFailed);
  return sFailed ? 1 : 0;
}
