/* Pages that turn themselves (Accessibility > Hearing and reading, "Auto-turn pages", auto_pages; off by default,
 * in Things to try): a message window waiting for A at the end of a page (a <k> key wait, msgdrv.c's state 3)
 * turns the page itself once it has been up long enough to read: a moment, then a letter's time for each letter on
 * the page (a Japanese character's longer). With Read text aloud on, it waits for the voice to finish the page as
 * well. A or a click still turns it at once, as ever.
 *
 * What still waits for the player:
 *  - a choice (its window takes the keys; the pages before it turn, the choice never does);
 *  - a page its script drives (<o>, msgdrv.c's state 2: the script goes on by itself, no key is read there);
 *  - a page around which a script or minigame reads the pad itself (portSceneSkipHeardPad: a "press A" wait that
 *    isn't the message's own);
 *  - a line shown while Mario walks free (the field with his controls his: it closes itself as he moves on);
 *  - another game's text box (playing together: read on there).
 * Never online, in versus or in a replay: the turn comes from a count of the game's own frames, but the setting is
 * each player's own, so it would put the games out of step (as Skip any scene, scene_skip_pc.c).
 *
 * Tests: "[autopages] page N turned after F frames (L letters)". */
#include <stdio.h>
#include "port/scene_skip.h"
#include "port/settings.h"
#include "port/speech.h"
#include "port/statesync.h"
#include "port/replay.h"
#include "port/versus.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "version.h"
#include <dolphin/vi.h>

#define BASE_FRAMES 75      /* a moment to see the page at all (1.25 s) */
#define LETTER_FRAMES 4     /* a letter (about 15 a second: a slow reader's pace) */
#define LETTER_FRAMES_JP 8  /* a Japanese character */
#define MAX_FRAMES 1200     /* 20 s at most, however long the page */

static const void* sWindow;
static int sPage = -1;
static int sFrames;
static unsigned sLastSeen;

static int autoOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("auto_pages", 0, 0, 1);
    }
    return sOn != NULL && *sOn != 0;
}

static int allowed(void) {
    return gp != NULL && !portStateSyncOn() && !portStateSyncLinked() && !portReplayActive() && !portVersusOn();
}

int portAutoPageTurn(const void* window, int page, int letters) {
    const unsigned now = VIGetRetraceCount();
    int need;
    if (!autoOn() || !allowed()) {
        sWindow = NULL;
        return 0;
    }
    /* a new page (or the same after a gap: a window paged back to, a menu over it) starts its count again */
    if (window != sWindow || page != sPage || now - sLastSeen > 2u) {
        sWindow = window;
        sPage = page;
        sFrames = 0;
    }
    sLastSeen = now;
    sFrames++;
    if (seqGetSeq() == SEQ_GAME && !gp->inBattle && marioChkKey()) {
        return 0; /* Mario walks free: a passing line, it waits for no one */
    }
    if (portSceneSkipHeardPad(30)) {
        sFrames = 0; /* its script reads the pad itself: the page waits for the player */
        return 0;
    }
#if VERSION == VERSION_JP
    need = BASE_FRAMES + letters * LETTER_FRAMES_JP;
#else
    need = BASE_FRAMES + letters * LETTER_FRAMES;
#endif
    if (need > MAX_FRAMES) {
        need = MAX_FRAMES;
    }
    if (sFrames < need || portSpeechBusy()) {
        return 0;
    }
    printf("[autopages] page %d turned after %d frames (%d letters)\n", page, sFrames, letters);
    fflush(stdout);
    sFrames = 0;
    sPage = -1;
    return 1;
}
