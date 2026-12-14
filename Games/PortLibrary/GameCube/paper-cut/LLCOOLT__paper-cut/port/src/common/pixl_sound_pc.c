/* Pixls v2's sounds (port/include/port/pixl.h pixlSfx): Super Paper Mario's own by their label (the game's SFX_ name
 * or the archive's SE*_ one) from the linked disc's sound/wiimario_snd.brsar (port/include/port/spm_sound.h: its
 * WAVE sounds and its SEQ sounds, e.g. Tippi's SFX_F_SEARCH_*), else (no disc, a STRM sound, an unknown label) the
 * TTYD sound the Pixl's code names, always given. Logged once per sound so rows see what played.
 *
 * Handles: an SPM sound's own (portSpmSfxPlay's, > 0), a TTYD one's id + 1 with TTYD_BIT. SPM's looping sounds (the
 * search hums, the fuse, the ride) play until pixlSfxStop; any still playing when a field ability ends is stopped
 * then (pixlSfxStopLoops, pixl_core_pc.c), so none outlives its Pixl. */
#include "port/pixl.h"
#include "port/spm_sound.h"

#include <stdio.h>
#include <string.h>

#include "pmario_sound.h"

#define TTYD_BIT 0x40000000
#define LOOPS_MAX 8

/* SPM's sounds that loop until stopped (spm_sound.h) */
static const char* const kLooping[] = {
    "SFX_F_SEARCH_START1", "SFX_F_SEARCH_NEAR1", "SFX_F_SEARCH_POINT1", "SEQ_SE4_F_SEARCH_START1",
    "SEQ_SE4_F_SEARCH_NEAR1", "SEQ_SE4_F_SEARCH_POINT1", "SE1_F_BOMB_FUSE1", "SFX_F_BOMB_FUSE1",
    "SE3_F_NORIMONO_MOVE2", "SFX_F_NORIMONO_MOVE1", "SFX_F_NORIMONO_MOVE2",
};
static int sLoops[LOOPS_MAX];
static int sLoopActor[LOOPS_MAX]; /* the runner that started it (pixlFieldActorNow: 0 the partner's, 1 / 2 a
                                     companion's): an ability's end stops its own loops only */

static int looping(const char* label) {
    size_t k;
    for (k = 0; k < sizeof(kLooping) / sizeof(kLooping[0]); k++) {
        if (strcmp(label, kLooping[k]) == 0) {
            return 1;
        }
    }
    return 0;
}

/* the SPM sound (at the centre: the TTYD fallback is the one placed in the room); its handle, 0 none */
static int spmPlay(const char* label, const float xyz[3]) {
    static const char* sSaid[32] PORT_HOST_DATA; /* (a log's: not put back with the game) */
    static int sSaidN PORT_HOST_DATA;
    int i;
    const int h = portSpmSfxPlay(label, 127, 64, 1.0f);
    (void)xyz;
    if (h <= 0) {
        return 0;
    }
    if (looping(label)) {
        for (i = 0; i < LOOPS_MAX && sLoops[i] != 0 && portSpmSfxPlaying(sLoops[i]); i++) {
        }
        if (i < LOOPS_MAX) {
            sLoops[i] = h;
            sLoopActor[i] = pixlFieldActorNow();
        }
    }
    for (i = 0; i < sSaidN && sSaid[i] != label; i++) {
    }
    if (i == sSaidN && sSaidN < 32) {
        sSaid[sSaidN++] = label;
        printf("[pixl] spm sound %s\n", label);
        fflush(stdout);
    }
    return h;
}

static int play(const char* spm, const char* ttyd, const float xyz[3]) {
    static const char* sSaid[32] PORT_HOST_DATA; /* (a log's: not put back with the game) */
    static int sSaidN PORT_HOST_DATA;
    int i, known = 0, h;
    s32 id;
    if (spm != NULL && spm[0] != '\0' && (h = spmPlay(spm, xyz)) > 0) {
        return h;
    }
    if (ttyd == NULL || ttyd[0] == '\0') {
        return 0;
    }
    for (i = 0; i < sSaidN; i++) {
        if (sSaid[i] == ttyd) {
            known = 1;
        }
    }
    if (!known && sSaidN < 32) {
        sSaid[sSaidN++] = ttyd;
        printf("[pixl] sound %s (for %s)\n", ttyd, spm != NULL ? spm : "-");
        fflush(stdout);
    }
    if (xyz != NULL) {
        Vec v = {xyz[0], xyz[1], xyz[2]};
        id = psndSFXOn_3D(ttyd, &v);
    } else {
        id = psndSFXOn(ttyd);
    }
    return id >= 0 ? (int)((id + 1) | TTYD_BIT) : 0;
}

int pixlSfx(const char* spmLabel, const char* ttydName) {
    return play(spmLabel, ttydName, NULL);
}

int pixlSfxAt(const char* spmLabel, const char* ttydName, const float xyz[3]) {
    return play(spmLabel, ttydName, xyz);
}

void pixlSfxStop(int handle) {
    int i;
    if (handle <= 0) {
        return;
    }
    if (handle & TTYD_BIT) {
        psndSFXOff((s32)((handle & ~TTYD_BIT) - 1));
        return;
    }
    portSpmSfxStop(handle);
    for (i = 0; i < LOOPS_MAX; i++) {
        if (sLoops[i] == handle) {
            sLoops[i] = 0;
        }
    }
}

/* a field ability's end (pixl_core_pc.c): every SPM loop its runner (pixlFieldActorNow) left playing stops */
void pixlSfxStopLoops(void) {
    const int actor = pixlFieldActorNow();
    int i;
    for (i = 0; i < LOOPS_MAX; i++) {
        if (sLoops[i] != 0 && sLoopActor[i] == actor) {
            if (portSpmSfxPlaying(sLoops[i])) {
                portSpmSfxStop(sLoops[i]);
                printf("[pixl] spm loop stopped at the ability's end\n");
                fflush(stdout);
            }
            sLoops[i] = 0;
        }
    }
}

void pixlSoundInit(void) {
}
