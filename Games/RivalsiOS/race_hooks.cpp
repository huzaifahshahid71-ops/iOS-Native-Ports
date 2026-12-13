#include <cstdlib>
#include <array>
#include <mutex>

#include <rex/kernel/guest_memory.h>
#include <rex/kernel/title_runtime.h>
#include <rex/ppc/context.h>

namespace {

std::mutex& JobPoolMutex(u32 pool) {
  static std::array<std::mutex, 64> pools;
  return pools[(pool >> 7) % pools.size()];
}

}  // namespace

void RivalsLockJobPool(PPCRegister& pool) {
  JobPoolMutex(pool.u32).lock();
}

void RivalsUnlockJobPool(PPCRegister& pool) {
  JobPoolMutex(pool.u32).unlock();
}

bool RivalsIsNullGuestAddress(PPCRegister& address) {
  return address.u32 == 0;
}

bool RivalsHasNoRenderContext(PPCRegister& renderView) {
  const auto* memory = REX_GUEST_MEMORY();
  if (!memory || renderView.u32 == 0) {
    return true;
  }
  constexpr u32 kRenderContextOffset = 8;
  const auto context = memory->Load<rex::be_u32>(renderView.u32 + kRenderContextOffset);
  return !context || static_cast<u32>(*context) == 0;
}
