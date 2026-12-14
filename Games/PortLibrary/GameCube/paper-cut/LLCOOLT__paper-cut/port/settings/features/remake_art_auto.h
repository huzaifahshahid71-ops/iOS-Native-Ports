// The remake's 2D sets prepare themselves (remake_art_auto.cpp; the sets: remake_icons.cpp, remake_ui.cpp): what
// both sets share. The game's disc, once the game runs, is read through the game's own open disc, a file a frame.
#pragma once

#include <dolphin/dvd.h>

#include <SDL3/SDL.h>

#include <atomic>
#include <chrono>
#include <cstdint>
#include <string>
#include <thread>
#include <vector>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

namespace rmauto {

#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
constexpr bool kPhone = true;
#else
constexpr bool kPhone = false;
#endif

// the game started: its disc is open (portRemakeIconsRegister, from the mods' first texture pass), so a set's disc
// files are read through it, never by opening the disc again under the game
inline std::atomic<bool>& gameDisc() {
  static std::atomic<bool> s{false};
  return s;
}

// one file of the open disc (a path from its root), whole
inline bool readOpenDiscFile(const char* path, std::vector<uint8_t>& out) {
  out.clear();
  DVDFileInfo info;
  if (!DVDOpen(path, &info)) {
    return false;
  }
  std::vector<uint8_t> bytes((info.length + 31) & ~31u, 0);
  const bool ok = DVDReadPrio(&info, bytes.data(), s32(bytes.size()), 0, 2) >= 0;
  DVDClose(&info);
  if (ok) {
    bytes.resize(info.length);
    out = std::move(bytes);
  }
  return ok;
}

// the worker's start: left at the normal priority (a low one starved it for many minutes on a busy machine:
// the pauses between pieces, workerBreath, are what keep the game's frames theirs)
inline void workerStart() {}

// between two pieces: a pause while the game runs (more on phones), so the game's frames keep their CPU
inline void workerBreath() {
  if (kPhone) {
    std::this_thread::sleep_for(std::chrono::milliseconds(gameDisc() ? 6 : 2));
  } else if (gameDisc()) {
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }
}

} // namespace rmauto
