// Tekken 6: three table dispatches that ReXGlue 0.13.1 translated as jump tables.
//
// Each of these functions loads a code address from a table and ends in "mtctr; bctr". The
// addresses are the starts of other functions, so the bctr is a tail call. codegen took it for a
// switch inside the function: it read one or two table words (or none), switched on the wrong
// register, and put __builtin_trap() in every other case. The game stopped a few seconds after
// boot in sub_8256D5B8 with a SIGTRAP.
//
// The replacements run the same instructions, set the same registers, and tail call the
// function the table names, as the console does.
//
// Every address belongs to default.xex 0.0.0.3 (title 4E4D07FC, media 7E3BCAE2), as pinned in
// disc-manifest.json.

#include "tekken6_pch.h"

namespace {

// sub_8256D5B8 and sub_8256CBC8: a record's type (the low four bits of its first word) selects
// the handler. r3 is the reader, r4 the record descriptor; the record address is passed on in r4.
// Types 0 and 1 lead back to the dispatcher itself, which then reads the next record, so that
// case loops here instead of growing the host stack.
template <uint32_t kSelf, uint32_t kField, int32_t kTableLow>
void DispatchRecord(PPCContext& ctx, u8* base) {
  for (;;) {
    ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 32);
    ctx.r9.s64 = -2105540608;  // lis r9,0x8280
    ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + kField);
    ctx.r8.s64 = ctx.r9.s64 + kTableLow;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
    ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
    ctx.r5.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0x3C;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r8.u32);
    ctx.ctr.u64 = ctx.r11.u64;
    if (ctx.ctr.u32 != kSelf) {
      return rex::ppc::ResolveFunction(ctx.ctr.u32)(ctx, base);
    }
  }
}

}  // namespace

// Table at 0x82802EC0, record offset at descriptor + 4.
REX_HOOK_RAW(sub_8256D5B8) {
  REX_MUSTTAIL return DispatchRecord<0x8256D5B8, 4, 11968>(ctx, base);
}

// Table at 0x82802EF8, record offset at descriptor + 8.
REX_HOOK_RAW(sub_8256CBC8) {
  REX_MUSTTAIL return DispatchRecord<0x8256CBC8, 8, 12024>(ctx, base);
}

// A 20-byte entry per index r3 in the table at 0x8207CEA8; the word at +8 is the function.
REX_HOOK_RAW(sub_82390768) {
  ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
  ctx.r10.s64 = -2113404928;  // lis r10,0x8208
  ctx.r9.u64 = ctx.r3.u64 + ctx.r11.u64;
  ctx.r11.s64 = ctx.r10.s64 + -12632;
  ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
  ctx.r7.s64 = ctx.r11.s64 + 8;
  ctx.r6.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r7.u32);
  ctx.ctr.u64 = ctx.r6.u64;
  REX_MUSTTAIL return rex::ppc::ResolveFunction(ctx.ctr.u32)(ctx, base);
}

// Lost wake-ups: the game's condition variables pulse their event.
//
// The game builds its condition variables from a mutex and an event. A waiter holds the mutex,
// checks its condition, and if it is not met calls SignalObjectAndWait (sub_824BD200) to release
// the mutex and wait on the event in one step; a setter locks, changes the state, unlocks and
// pulses the event (sub_824BD0F0, NtPulseEvent), which wakes whoever is waiting at that moment and
// nobody later. On the console the release and the wait are one step, so a setter that needed the
// mutex always finds the waiter already waiting. The runtime releases the mutex and then starts
// the wait, and a pulse that lands between the two is lost: the waiter sleeps until the next
// pulse, which may never come.
//
// It froze the game three ways: the main thread and the render thread hand a frame counter to
// each other through the object at 0x829F4390 (sub_82528C68, sub_82521408, sub_82521490), and
// the game stopped on a black screen after 40 to 90 frames; the main thread waiting in
// sub_823BA530 for a job group to finish left the game on "Now loading"; and the rain job below.
//
// Every caller in kLoopingWaits re-checks its condition in a loop after the wait returns, so a
// wait limited to a few milliseconds changes nothing but turns a lost pulse into a short delay.
REX_EXTERN(__imp__sub_824BD200);  // SignalObjectAndWait(signal, wait, timeout ms, alertable)
REX_EXTERN(__imp__sub_824BD0F0);  // PulseEvent(handle)
REX_EXTERN(__imp__NtSetEvent);    // kernel NtSetEvent(handle, previous state)
REX_EXTERN(__imp__NtClearEvent);  // kernel NtClearEvent(handle)

namespace {
struct LoopingWait {
  uint32_t return_address;
  int32_t limit_ms;
};
constexpr LoopingWait kLoopingWaits[] = {
    {0x82528CAC, 1},  // sub_82528C68: until the frame counter equals r4
    {0x8252146C, 1},  // sub_82521408: until the frame counter reaches r5
    {0x825214F4, 1},  // sub_82521490: until the frame counter passes r5
    {0x823BA584, 4},  // sub_823BA530: until every queued request has completed
    {0x823BA128, 4},  // sub_823BA0D0: until the job queue has work
    {0x823BA3A8, 4},  // sub_823BA350: until the job queue has work
};

// The rain job of the Lightning Storm stage, sub_822E1B28, waits once, with no condition to
// re-check, for the pulse the last of its batch jobs sends (sub_822E1AA0, which takes no mutex).
// On the console the waiting job is always asleep before its batches are done. Here the batches
// sometimes finish first, and the game froze about 30 seconds into a fight on that stage. That
// pulse sets the event instead, and the rain job clears it once it has woken, so a signal sent
// early waits for it. Each frame has one rain job and one last batch.
constexpr uint32_t kRainBatchPulse = 0x822E1B0C;  // return address in sub_822E1AA0
constexpr uint32_t kRainJobWait = 0x822E1B6C;     // return address in sub_822E1B28
}  // namespace

REX_HOOK_RAW(sub_824BD0F0) {
  if (static_cast<uint32_t>(ctx.lr) == kRainBatchPulse) {
    ctx.r4.u64 = 0;
    __imp__NtSetEvent(ctx, base);
    ctx.r3.u64 = ctx.r3.s32 >= 0 ? 1 : 0;  // the wrapper returns a BOOL
    return;
  }
  REX_MUSTTAIL return __imp__sub_824BD0F0(ctx, base);
}

REX_HOOK_RAW(sub_824BD200) {
  const uint32_t caller = static_cast<uint32_t>(ctx.lr);
  if (caller == kRainJobWait) {
    const uint32_t event = ctx.r4.u32;
    __imp__sub_824BD200(ctx, base);
    const uint64_t result = ctx.r3.u64;
    ctx.r3.u64 = event;
    __imp__NtClearEvent(ctx, base);
    ctx.r3.u64 = result;
    return;
  }
  if (ctx.r5.s32 == -1) {
    for (const LoopingWait& wait : kLoopingWaits) {
      if (wait.return_address == caller) {
        ctx.r5.s64 = wait.limit_ms;
        break;
      }
    }
  }
  REX_MUSTTAIL return __imp__sub_824BD200(ctx, base);
}
