// Guards on three game functions, carried over from FH2 Recompiled (app/src/fh2_correcoes.cpp).
// Each keeps the game's own behaviour and adds a check the console never needed.

#include <atomic>
#include <cstdint>
#include <cstring>

#include <rex/logging/log_category.h>
#include <rex/ppc/hook.h>
#include <rex/ppc/recompiled_code.h>

namespace {

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

// True for the first few calls, so a guard that keeps firing does not fill the log.
bool FirstFew(std::atomic<int>& count) {
  return count.fetch_add(1, std::memory_order_relaxed) < 4;
}

}  // namespace

// Destroys an object through its virtual destructor without checking for null. Its caller
// sub_831F9210 takes the object from this+0x98, which the creator sub_831F9268 leaves null when
// the slot pool is empty. Destroying nothing does nothing, as with delete of a null pointer.
REX_EXTERN(__imp__sub_83201D50);
REX_HOOK_RAW(sub_83201D50) {
  if (ctx.r3.u32 == 0) {
    static std::atomic<int> reported{0};
    if (FirstFew(reported)) {
      REXLOG_WARN("sub_83201D50 called with a null object from {:08X}; skipped", ctx.lr);
    }
    return;
  }
  __imp__sub_83201D50(ctx, base);
}

// Convex contact: r3 is a hull and r4 a feature index that can run past the hull's face array,
// which the console reads all the same. The index is left alone unless the record it selects has
// a list that points into guest page zero, which is the crash of two festival props loading face
// to face. Then the index wraps to a real face.
REX_EXTERN(__imp__sub_82EC93F8);
REX_HOOK_RAW(sub_82EC93F8) {
  const uint32_t hull = ctx.r3.u32;
  const uint32_t feature = ctx.r4.u32 & 0xFF;
  const uint32_t faces = hull >= 0x10000 ? base[hull + 98] : 0;
  if (faces != 0 && feature >= faces) {
    const uint32_t record = LoadWord(base, hull + 84) + feature * 12;
    const uint32_t first = LoadWord(base, record), second = LoadWord(base, record + 4);
    if ((base[record + 9] != 0 && second < 0x10000) || (base[record + 8] != 0 && first < 0x10000)) {
      static std::atomic<int> reported{0};
      if (FirstFew(reported)) {
        REXLOG_WARN("sub_82EC93F8 from {:08X}: feature {} of a {}-face hull has a null list; using face {}",
                    ctx.lr, feature, faces, feature % faces);
      }
      ctx.r4.u64 = feature % faces;
    }
  }
  __imp__sub_82EC93F8(ctx, base);
}

// GJK test between two convex shapes: r3 says whether they intersect, and the closest points go to
// r4 and r5. When it answers "apart" with identical points, its caller normalises a zero vector
// and a NaN normal reaches the contact. Shapes at distance zero touch, so answer "intersect".
REX_EXTERN(__imp__sub_82ECEB88);
REX_HOOK_RAW(sub_82ECEB88) {
  const uint32_t a = ctx.r4.u32, b = ctx.r5.u32;
  __imp__sub_82ECEB88(ctx, base);
  if ((ctx.r3.u32 & 0xFF) != 0 || a < 0x10000 || b < 0x10000 ||
      std::memcmp(base + a, base + b, 12) != 0) {
    return;
  }
  static std::atomic<int> reported{0};
  if (FirstFew(reported)) {
    REXLOG_WARN("sub_82ECEB88 from {:08X}: shapes at distance zero treated as touching", ctx.lr);
  }
  ctx.r3.u64 = 1;
}
