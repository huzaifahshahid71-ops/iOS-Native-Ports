// Hooks compiled into the game.xex module library (version 0.0.0.4; see disc-manifest.json).

#include "bfbc2_game_pch.h"

#include "frame_threads.h"
#include "guest_events.h"
#include "waits.h"

BFBC2_GUEST_EVENT_HOOKS(sub_82FD27F8, sub_82FD2A80)
BFBC2_D3D_WAIT_HOOK(sub_82B5E588)

// The game's SetEvent, which the main, job and audio threads call all the time.
REX_EXTERN(__imp__sub_82FA45F0);
REX_HOOK_RAW(sub_82FA45F0) {
  bfbc2::MarkFrameThread();
  __imp__sub_82FA45F0(ctx, base);
}

// Direct3D's graphics interrupt callback, which runs on the renderer's command thread.
REX_EXTERN(__imp__sub_82B5A4F0);
REX_HOOK_RAW(sub_82B5A4F0) {
  bfbc2::MarkFrameThread();
  __imp__sub_82B5A4F0(ctx, base);
}

// Mixes one block on the audio decoder's thread, which does not call SetEvent.
REX_EXTERN(__imp__sub_833F2FD8);
REX_HOOK_RAW(sub_833F2FD8) {
  bfbc2::MarkFrameThread();
  __imp__sub_833F2FD8(ctx, base);
}
