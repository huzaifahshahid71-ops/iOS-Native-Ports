// Battlefield: Bad Company 2: events the game writes itself. The same fix as Battlefield 3, whose
// audio code is the same instruction for instruction.
//
// The game builds its events in its own memory (an X_DISPATCH_HEADER: type, signal state, wait
// list), and the Xbox kernel uses that memory as the event. ReXGlue instead creates a host event
// the first time a guest header is waited on or signalled, keyed by its address, and keeps it.
// Two things the game does are then lost:
//
// - The event helper (sub_82DEE328 in splash.xex, sub_82FD27F8 in game.xex) writes a new header
//   in place. A new event at the address of a freed one inherits the old host state.
// - The audio render client's shutdown (sub_82DF1A88, sub_82FD2A80) sets its "stop" event (a
//   manual-reset event at +48) to wake the client callback, unregisters the client, then resets
//   the event by storing 0 into the header's signal state.
//
// In Battlefield 3 and NFS The Run this froze the game when the intro movie was skipped: the next
// audio client was built at the same address, inherited a signalled stop event, and its callback
// returned without a frame while a worker waited for the movie's voice to drain.
//
// After each of those writes, the hooks give the host event the state the header now holds, with
// the kernel's own KeSetEvent / KeResetEvent.

#pragma once

REX_EXTERN(__imp__KeSetEvent);
REX_EXTERN(__imp__KeResetEvent);

namespace bfbc2 {

// Makes the host event at `event` match the signal state stored in its guest header.
inline void SyncGuestEvent(PPCContext& ctx, u8* base, u32 event) {
  if (event == 0) {
    return;
  }
  const PPCContext saved = ctx;
  ctx.r3.u64 = event;
  if (REX_LOAD_U32(event + 4) != 0) {
    ctx.r4.u64 = 0;  // priority increment
    ctx.r5.u64 = 0;  // no wait follows
    __imp__KeSetEvent(ctx, base);
  } else {
    __imp__KeResetEvent(ctx, base);
  }
  ctx = saved;
}

}  // namespace bfbc2

// Defines the two hooks for one module: the event helper returns the new event in r3; the audio
// client shutdown takes the client in r3 and has reset the event at client + 48.
#define BFBC2_GUEST_EVENT_HOOKS(kCreateEvent, kClientShutdown)        \
  REX_EXTERN(__imp__##kCreateEvent);                                  \
  REX_HOOK_RAW(kCreateEvent) {                                        \
    __imp__##kCreateEvent(ctx, base);                                 \
    bfbc2::SyncGuestEvent(ctx, base, ctx.r3.u32);                     \
  }                                                                   \
  REX_EXTERN(__imp__##kClientShutdown);                               \
  REX_HOOK_RAW(kClientShutdown) {                                     \
    const u32 client = ctx.r3.u32;                                    \
    __imp__##kClientShutdown(ctx, base);                              \
    bfbc2::SyncGuestEvent(ctx, base, REX_LOAD_U32(client + 48));      \
  }
