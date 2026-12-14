// Unit test of the SDL side of a player's file written whole or not at all (tools/port/file_replace_test.c is the
// C library side): port/settings/file_util.h's portfile::writeAll and copyWhole (what mod_notes, mod_sets,
// mods_pickup, community_goal, mod.json, replays, the save backups and a restore's copies use in place of
// SDL_SaveFile and SDL_CopyFile, which wrote over the real file) and port/src/aurora/file_write_aurora.c's
// portFileWriteAllSdl and portFileCopyWholeSdl (folder sync's copies and backups, the art cache). Builds on its own
// against SDL3:
//   clang -c -Iport/include -I<sdl3>/include port/src/aurora/file_write_aurora.c -o fw.o
//   clang++ -std=c++20 -Iport/include -Iport/settings -I<sdl3>/include tools/port/file_replace_sdl_test.cpp fw.o
//     -L<sdl3>/lib -lSDL3 -o t
//   ./t <empty scratch folder>
// The forced failures: a folder where the .tmp goes (the open or the copy fails, as on a full disk), and a copy
// whose source is gone. Each time the old file must stay as it was and no .tmp may be left.
#include <SDL3/SDL.h>

#include "file_util.h"
#include "port/file_write.h"

#include <cstdio>
#include <string>

static int sFailed = 0;
static void check(bool c, const char* what) {
  std::printf("  %s: %s\n", c ? "ok" : "FAIL", what);
  sFailed += c ? 0 : 1;
}

static void put(const std::string& path, const std::string& text) {
  SDL_SaveFile(path.c_str(), text.data(), text.size()); // (the test's own setup: in place is fine here)
}

static bool same(const std::string& path, const std::string& text) {
  return portfile::readFile(path) == text;
}

static bool there(const std::string& path) { return SDL_GetPathInfo(path.c_str(), nullptr); }

int main(int argc, char** argv) {
  if (argc < 2) {
    std::printf("usage: %s <empty scratch folder>\n", argv[0]);
    return 2;
  }
  const std::string dir = argv[1];
  const std::string path = dir + "/mod_notes.txt", tmp = path + ".tmp";
  const std::string from = dir + "/Card A.gci", to = dir + "/backup.gci", toTmp = to + ".tmp";

  std::printf("portfile::writeAll, whole: placed\n");
  put(path, "old notes\n");
  check(portfile::writeAll(path, std::string("new notes\n")), "placed");
  check(same(path, "new notes\n"), "the new file in place");
  check(!there(tmp), "no .tmp left");

  std::printf("portfile::writeAll where the .tmp can't be made: the old file stays\n");
  put(path, "old notes\n");
  SDL_CreateDirectory(tmp.c_str());
  check(!portfile::writeAll(path, std::string("new notes\n")), "not placed");
  check(same(path, "old notes\n"), "the old file as it was");
  SDL_RemovePath(tmp.c_str());

  std::printf("portFileWriteAllSdl: whole, then refused with the old file kept\n");
  put(path, "old notes\n");
  check(portFileWriteAllSdl(path.c_str(), "new notes\n", 10) == 1 && same(path, "new notes\n"), "placed");
  put(path, "old notes\n");
  SDL_CreateDirectory(tmp.c_str());
  check(portFileWriteAllSdl(path.c_str(), "new notes\n", 10) == 0, "not placed");
  check(same(path, "old notes\n"), "the old file as it was");
  SDL_RemovePath(tmp.c_str());

  std::printf("portfile::copyWhole: whole, over an old file\n");
  put(from, "the folder's save\n");
  put(to, "the save here\n");
  check(portfile::copyWhole(from, to), "copied");
  check(same(to, "the folder's save\n"), "the copy in place");
  check(!there(toTmp), "no .tmp left");

  std::printf("portfile::copyWhole that fails (a folder where the .tmp goes): the old file stays\n");
  put(to, "the save here\n");
  SDL_CreateDirectory(toTmp.c_str());
  check(!portfile::copyWhole(from, to), "not copied");
  check(same(to, "the save here\n"), "the old file as it was");
  SDL_RemovePath(toTmp.c_str());

  std::printf("portfile::copyWhole from a file that isn't there: the old file stays\n");
  check(!portfile::copyWhole(dir + "/gone.gci", to), "not copied");
  check(same(to, "the save here\n"), "the old file as it was");
  check(!there(toTmp), "no .tmp left");

  std::printf("portFileCopyWholeSdl (folder sync's backup and copies): whole, then refused with the old kept\n");
  check(portFileCopyWholeSdl(from.c_str(), to.c_str()) == 1 && same(to, "the folder's save\n"), "copied");
  put(to, "the save here\n");
  SDL_CreateDirectory(toTmp.c_str());
  check(portFileCopyWholeSdl(from.c_str(), to.c_str()) == 0, "not copied");
  check(same(to, "the save here\n"), "the old file as it was");
  SDL_RemovePath(toTmp.c_str());
  check(portFileCopyWholeSdl((dir + "/gone.gci").c_str(), to.c_str()) == 0, "a missing source refused");
  check(same(to, "the save here\n") && !there(toTmp), "the old file as it was, no .tmp left");

  std::printf(sFailed == 0 ? "ALL PASSED\n" : "%d FAILED\n", sFailed);
  return sFailed == 0 ? 0 : 1;
}
