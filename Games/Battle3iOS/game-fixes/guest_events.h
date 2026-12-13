// Battlefield 3: events the game writes itself.
//
// The game builds its events in its own memory (an X_DISPATCH_HEADER: type, signal state, wait
// list), and the Xbox kernel uses that memory as the event. ReXGlue instead creates a host event
// the first time a guest header is waited on or signalled, keyed by its address, and keeps it.
// Two things the game does are then lost:
//
// - The event helper (sub_8398F4D8 in bf.splash.xex, sub_83CBF6B0 in bf.main.xex) writes a new
//   header in place. A new event at the address of a freed one inherits the old host state.
// - The audio render client's shutdown (sub_83993198, sub_83CBF950) sets its "stop" event (a
//   manual-reset event at +48) to wake the client callback, unregisters the client, then resets
//   the event by storing 0 into the header's signal state.
//
// Skipping the intro movie shuts the movie's audio client down, and the next client is built at
// the same address. Its stop event was still signalled on the host, so its callback returned
// without a frame every time, ReXGlue stopped calling it, the audio engine stopped processing,
// and the movie player waited for ever for its voice to drain: the game froze on the title
// picture.
//
// After each of those writes, the hooks give the host event the state the header now holds, with
// the kernel's own KeSetEvent / KeResetEvent.

#pragma once

REX_EXTERN(__imp__KeSetEvent);
REX_EXTERN(__imp__KeResetEvent);

namespace bf3 {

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

}  // namespace bf3

// Defines the two hooks for one module: the event helper returns the new event in r3; the audio
// client shutdown takes the client in r3 and has reset the event at client + 48.
#define BF3_GUEST_EVENT_HOOKS(kCreateEvent, kClientShutdown)          \
  REX_EXTERN(__imp__##kCreateEvent);                                  \
  REX_HOOK_RAW(kCreateEvent) {                                        \
    __imp__##kCreateEvent(ctx, base);                                 \
    bf3::SyncGuestEvent(ctx, base, ctx.r3.u32);                       \
  }                                                                   \
  REX_EXTERN(__imp__##kClientShutdown);                               \
  REX_HOOK_RAW(kClientShutdown) {                                     \
    const u32 client = ctx.r3.u32;                                    \
    __imp__##kClientShutdown(ctx, base);                              \
    bf3::SyncGuestEvent(ctx, base, REX_LOAD_U32(client + 48));        \
  }
