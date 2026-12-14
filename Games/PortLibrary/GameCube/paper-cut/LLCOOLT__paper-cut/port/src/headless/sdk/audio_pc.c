/* Headless audio: no device. MusyX (libs/musyx/src/musyx/runtime/hw_pc.c) is run
 * from VIWaitForRetrace in real-time-sized chunks into a null sink (or a WAV file
 * named by $TTYD_AUDIO_WAV); the DVD stream is mixed on top like on Aurora. */
#include <dolphin/types.h>
#include "port/audio_mix.h"
#include "port/dtk_pc.h"
#include "port/music.h"
#include "port/pm64_sfx.h"
#include "port/remake_sfx.h"
#include "port/sound_pack.h"
#include "port/spm_sound.h"

static void dtkMix(short* out, unsigned frames) {
    portDTKMix(out, frames, 32000);
}

/* (each through portBusBalanceRun: tests with $TTYD_BUS_BALANCE log each one's left/right, port/audio_mix.h; the
 * game's Mono is made over all of them after, hw_pc.c) */
void portAudioMixExtra(s16* out, u32 frames) {
    portBusBalanceRun("dtk", dtkMix, out, frames);
    portBusBalanceRun("music", portMusicMix, out, frames); /* the player's own music (port/include/port/music.h) */
    portBusBalanceRun("pm64", portPm64SfxMix, out, frames); /* Paper Mario 64's sound effects (port/include/port/pm64_sfx.h) */
    portBusBalanceRun("remake", portRemakeSfxMix, out, frames); /* the Switch remake's (port/include/port/remake_sfx.h) */
    portBusBalanceRun("pack", portSoundPackMix, out, frames); /* the mods' sound packs (port/include/port/sound_pack.h) */
    portBusBalanceRun("spm", portSpmSfxMix, out, frames); /* Super Paper Mario's (port/include/port/spm_sound.h) */
}
