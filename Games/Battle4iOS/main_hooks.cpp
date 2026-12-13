// Mid-function hooks for BF.Main.xex (Disc 2, version 0.0.0.5). Compiled into the BF.Main module
// library, because the generated code of that module calls them. See bf4_manifest.toml.

#include <array>
#include <mutex>

#include <rex/ppc/context.h>

namespace {

std::mutex& JobPoolMutex(u32 pool) {
  static std::array<std::mutex, 64> pools;
  return pools[(pool >> 7) % pools.size()];
}

}  // namespace

// The job pools keep an untagged free-list head updated with lwarx/stwcx. On the host the
// reservation becomes a compare of the loaded value, so a pop can succeed on a head that was popped
// and pushed back in between, and a node is lost. Hold a mutex per pool across each pair.
void Bf4LockJobPool(PPCRegister& pool) {
  JobPoolMutex(pool.u32).lock();
}

void Bf4UnlockJobPool(PPCRegister& pool) {
  JobPoolMutex(pool.u32).unlock();
}

// A job completion node whose callback another worker has already run and cleared holds a null
// function pointer. Skip the call and the storage return for such a node instead of calling
// guest address 0.
bool Bf4IsNullGuestAddress(PPCRegister& address) {
  return address.u32 == 0;
}
