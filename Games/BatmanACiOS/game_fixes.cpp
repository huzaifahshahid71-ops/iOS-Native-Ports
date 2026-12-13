// Batman: Arkham City: the Game of the Year add-ons (Catwoman, Harley Quinn's Revenge, ...) were
// reported missing although they were installed.
//
// The game opens each add-on with XContentCreate(user, "DLC0", content, flags, disposition,
// license, overlapped) and waits on the overlapped. It builds the root name ("DLC0", "DLC1", ...)
// in a temporary string on its own stack. ReXGlue 0.13.1 completes the call later on its
// dispatcher thread (about 100 ms on), and its CreateAndMountContent keeps the root name as a
// std::string_view into guest memory, so by then it reads whatever the stack holds: the first
// package was linked as "A8:" and the game's "DLC0:\" lookups failed for every package.
//
// The fix keeps the game's own call and the overlapped completion it expects, but returns from
// the wrapper only once that completion has run, while the caller's stack, and the name on it,
// is still intact. Each add-on open then costs the dispatcher's 100 ms delay on the game's
// loading thread. A runtime fix would copy the name into the deferred work.
//
// Every address belongs to Disc 1 default.xex 0.0.0.11 (title 57520802, media 5D278B66), as
// pinned in disc-manifest.json.

#include <chrono>
#include <cstdint>
#include <cstring>
#include <string>
#include <thread>

#include "batmanac_pch.h"

namespace {

constexpr uint32_t kIoPending = 997;  // ERROR_IO_PENDING

uint32_t LoadWord(const u8* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

std::string GuestString(const u8* base, uint32_t address) {
  if (!address) {
    return {};
  }
  const char* text = reinterpret_cast<const char*>(base + address);
  return std::string(text, strnlen(text, 64));
}

}  // namespace

// XContentCreate(user index, root name, content data, flags, disposition, license mask,
// overlapped): the XAPI wrapper every content open in the game goes through.
REX_EXTERN(__imp__sub_82D3DF40);
REX_HOOK_RAW(sub_82D3DF40) {
  const uint32_t root = ctx.r4.u32;
  const uint32_t overlapped = ctx.r9.u32;
  __imp__sub_82D3DF40(ctx, base);
  if (!overlapped || ctx.r3.u32 != kIoPending) {
    return;
  }
  const std::string name = GuestString(base, root);
  const auto start = std::chrono::steady_clock::now();
  const auto limit = start + std::chrono::seconds(10);
  while (LoadWord(base, overlapped) == kIoPending && std::chrono::steady_clock::now() < limit) {
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }
  static int logged = 0;
  if (logged < 16) {
    ++logged;
    REXLOG_INFO("XContentCreate '{}' completed with {:08X} after {} ms", name,
                LoadWord(base, overlapped),
                std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::steady_clock::now() - start)
                    .count());
  }
}
