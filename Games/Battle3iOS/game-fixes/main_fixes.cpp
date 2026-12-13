// Hooks compiled into the bf.main.xex module library (Disc 2, version 0.0.0.5; see
// disc-manifest.json). The same functions as in bf.splash.xex, matched by body. See
// guest_events.h. Also answers the campaign's disc swap (below).

#include "bf3_main_pch.h"

#include <rex/logging/log_category.h>

#include "guest_events.h"

BF3_GUEST_EVENT_HOOKS(sub_83CBF6B0, sub_83CBF950)

// Disc swap. Starting the campaign, the game asks XAM for the campaign disc: sub_83C76340 calls
// XamSwapDisc(disc, event, overlapped), the caller shows a "Change Disc" box, and each frame polls
// the event; once it is signalled, the game records the requested disc as the one in the drive.
// A console's XAM signals it when that disc is in the drive. ReXGlue's XamSwapDisc is a stub
// that never does, so the box stayed up for good.
//
// This port runs from Disc 2, so a request for Disc 2 is answered at once, as XAM would answer
// with Disc 2 in the drive. A request for any other disc is left pending, and the game's box
// (with its Cancel button) stays up, as on a console with only Disc 2 inserted.
namespace {
constexpr u32 kMountedDisc = 2;
}  // namespace

REX_EXTERN(__imp__NtSetEvent);
REX_EXTERN(__imp__sub_83C76340);
REX_HOOK_RAW(sub_83C76340) {
  const u32 disc = ctx.r3.u32 & 0xFF;
  const u32 event = ctx.r4.u32;
  __imp__sub_83C76340(ctx, base);
  REXLOG_INFO("XamSwapDisc({}) returned {}; {}", disc, ctx.r3.u32,
              disc == kMountedDisc ? "the disc is in the drive" : "left pending");
  if (disc == kMountedDisc && ctx.r3.u32 == 0 && event != 0) {
    const PPCContext saved = ctx;
    ctx.r3.u64 = event;
    ctx.r4.u64 = 0;  // no previous-state output
    __imp__NtSetEvent(ctx, base);
    ctx = saved;
  }
}
