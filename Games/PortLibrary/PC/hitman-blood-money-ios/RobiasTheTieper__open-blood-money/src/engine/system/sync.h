#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SYNC_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SYNC_H

inline void ZSyncMemory() {
#if !defined(OPENBLOOD_TARGET_PS2)
    __atomic_thread_fence(__ATOMIC_SEQ_CST);
#else
    __asm__ __volatile__("sync");
#endif
}

#endif
