/* Where now, when a room is over for this player (port/include/port/online_end.h).
 *
 * A co-op guest's game has the host's world in its memory: it never just goes on, and never times out
 * without a word. Its window says why ("<host> left the room.", "The host removed you from the room.",
 * "You left the room.", the online service gone) and that the copy of the host's adventure is kept
 * (<user>/coop, coop_save_pc.c), and offers:
 *   Back to your own adventure   the player's own last save as it was (the file they played before
 *                                joining, or the newest on the card), loaded as Continue loads one
 *   Title screen
 * (and Try again first when it was the online service). When the online service can't be reached at all
 * (Host, Join by code, the launcher's, an invite link), "Can't reach the online service. Try again, or play
 * on one computer." with Try again and Back. Shown at the next calm moment (the field with no battle and no
 * Start menu, or the title), Mario's controls off meanwhile; nothing is saved while it's up (the world is
 * the host's: portStateSyncCopyHeld). Drawn as the file menu's own window (coop_copy_pc.c's look).
 * Nothing is chosen without the player's press or click. Tests: $TTYD_SYNC_END_PICK=own|title|retry|back,
 * taken 60 frames after it's up; the headless build (no window, no player) takes it, else the last choice. */
#include "port/ui_kit.h"
#include "driver/camdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "manager/cardmgr.h"
#include "pmario_sound.h"
#include "system.h"
#include "win/win_main.h"
#include "port/cardsave_pc.h"
#include "port/online_end.h"
#include "port/online_fail.h"
#include "port/online_status.h"
#include "port/platform.h"
#include "port/save_files.h"
#include "port/statesync.h"
#include "port/tr.h"
#include <demo/DEMOPad.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef TTYD_BACKEND_AURORA
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/windowdrv.h"
#include "manager/fontmgr.h"
#include "port/menu_tap.h"
#include "port/party.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/title_menu.h"
#include "sdk/texPalette.h"
#include <math.h>
void* portLoadMenuTpl(void); /* seq_load.c: the file menu's pictures */


#endif

#define SFX_MOVE ((const char*)9)
#define SFX_OK ((const char*)0x12)

enum { R_OWN, R_TITLE, R_RETRY, R_BACK };

static struct {
    int why;      /* PORT_END_*, 0 none */
    int shown;    /* drawn and taking input now (else waiting for a calm moment) */
    int keysOff;  /* Mario's controls taken off by this window */
    int ownSlot;  /* the player's own file, -1 none on the card */
    int row;
    int rows[3];
    int count;
    unsigned at;  /* frames shown */
    int noServiceSeen; /* (the service's failure asked about once per failure) */
    int kind;          /* PORT_FAIL_*: what failed (PORT_END_NO_SERVICE: any failure this window tells; SERVICE: lost) */
    char note[256];    /* the session's note as it failed (its values: the disc releases) */
    char host[96];     /* UTF-8 */
} E;

/* the wait for the host (portOnlineWait): said this frame (asked), shown (a calm moment came), its row */
static struct {
    int asked, said, shown, kind, left, row;
    unsigned at, answerAt;
    const char* answer; /* Copy diagnostics' answer (English), under the rows a while */
    char host[96];
} W;

static const char* rowLabel(int r) {
    switch (r) {
        case R_OWN:
            return "Back to your own adventure";
        case R_TITLE:
            return "Title screen";
        case R_RETRY:
            return "Try again";
        default:
            return "Back";
    }
}

/* card file i's save time: -1 when it holds no save (empty or broken), -2 when the card isn't read (not
   known: taken as there) */
static long long slotSaved(int i) {
    static uint8_t image[PORT_CARD_SLOT_SIZE];
    const CardData* card = cardGetFilePtr();
    PortSaveInfo info;
    if (i < 0 || i > 3) {
        return -1;
    }
    if (card == NULL) {
        return -2;
    }
    if ((card->saves[i].data.flags & (CARD_SAVE_FLAG_EMPTY | CARD_SAVE_FLAG_CORRUPT)) != 0) {
        return -1;
    }
    if (!portCardSlotToImage(&card->saves[i], image) || !portSaveImageInfo(image, &info)) {
        return -1;
    }
    return info.saveTime >= 0 ? info.saveTime : 0;
}

/* the newest save on the card (the player's own, as it was: a guest's game never wrote it), -1 none */
static int newestSlot(void) {
    long long best = -1;
    int i, at = -1;
    for (i = 0; i < 4; i++) {
        const long long t = slotSaved(i);
        if (t > best) {
            best = t;
            at = i;
        }
    }
    return at;
}

/* the main line, English (with the host's name: out) */
static void mainLine(char* out, size_t cap, int game) {
    const char* name = E.host[0] != '\0' ? E.host : "The host";
    char shown[96];
    switch (E.why) {
        case PORT_END_HOST_LEFT:
            if (game) {
                portTextForGame(name, shown, sizeof(shown));
                snprintf(out, cap, portTrGame("%s left the room."), shown);
            } else {
                snprintf(out, cap, "%s left the room.", name);
            }
            return;
        case PORT_END_REMOVED:
            snprintf(out, cap, "%s", game ? portTrGame("The host removed you from the room.")
                                         : "The host removed you from the room.");
            return;
        case PORT_END_LEFT:
            snprintf(out, cap, "%s", game ? portTrGame("You left the room.") : "You left the room.");
            return;
        default: {
            /* (a failure: its own short title, port/include/port/online_fail.h) */
            char hint[8];
            portOnlineFailText(E.kind, E.note, game, out, cap, hint, sizeof(hint));
            return;
        }
    }
}

/* a failure's hint under the title (the game's encoding), "" for the room's other ends */
static void hintLine(char* out, size_t cap) {
    char title[8];
    out[0] = '\0';
    if (E.why == PORT_END_NO_SERVICE || E.why == PORT_END_SERVICE) {
        portOnlineFailText(E.kind, E.note, 1, title, sizeof(title), out, cap);
    }
}

/* the wait's line, English (game: the game's words, its encoding) */
static void waitLine(char* out, size_t cap, int game) {
    const char* name = W.host[0] != '\0' ? W.host : "the host";
    char shown[96];
    if (game) {
        portTextForGame(W.host[0] != '\0' ? W.host : portTr("the host"), shown, sizeof(shown)); /* (UTF-8 in) */
    } else {
        snprintf(shown, sizeof(shown), "%s", name);
    }
    switch (W.kind) {
        case PORT_WAIT_HOST_AWAY:
            snprintf(out, cap, game ? portTrGame("%s stepped away: waiting for them...") : "%s stepped away: waiting for them...",
                     shown);
            return;
        case PORT_WAIT_RECONNECTING:
            snprintf(out, cap, "%s", game ? portTrGame("Connection lost: reconnecting...") : "Connection lost: reconnecting...");
            return;
        case PORT_WAIT_HANDOFF:
            /* (the host hand-off: the room's new host taking its place, statesync_handoff_pc.inc) */
            snprintf(out, cap, game ? portTrGame("The room is moving to %s...") : "The room is moving to %s...", shown);
            return;
        default:
            snprintf(out, cap, game ? portTrGame("Waiting for %s to come back...") : "Waiting for %s to come back...",
                     shown);
            return;
    }
}

void portOnlineWait(int kind, const char* host, int secondsLeft) {
    W.asked = 1;
    W.left = secondsLeft > 0 ? secondsLeft : 0;
    snprintf(W.host, sizeof(W.host), "%s", host != NULL ? host : "");
    if (!W.said || W.kind != kind) {
        char line[256];
        W.said = 1;
        W.kind = kind;
        waitLine(line, sizeof(line), 0);
        ssLog("wait: %s (%d s at most; Leave the room is there)", line, W.left);
    }
}

/* the wait over (the host back, the room ended, this player left): the window down */
static void waitOver(void) {
    if (W.said) {
        ssLog("wait: over");
    }
    W.said = W.shown = 0;
    W.row = 0;
    W.answer = NULL;
}

static int keeps(void) {
    return E.why != PORT_END_NO_SERVICE;
}

static void open_(int why, const char* host, int ownSlot) {
    char line[256];
    memset(&E.rows, 0, sizeof(E.rows));
    E.why = why;
    E.shown = 0;
    E.at = 0;
    E.row = 0;
    E.count = 0;
    snprintf(E.host, sizeof(E.host), "%s", host != NULL ? host : "");
    /* (a file that is really there: a game started without one, as a test's or the launcher's warp, still
       says file 1, and loading an empty file leaves the screen black; none: the title screen alone) */
    E.ownSlot = slotSaved(ownSlot) != -1 ? ownSlot : newestSlot();
    /* what failed: the room's connection lost while playing (after its own reconnects: Try again rejoins), or the
       session's failure as it is now (the relay unreachable, its day used up, a code no one hosts...) */
    snprintf(E.note, sizeof(E.note), "%s", portStateSyncNote());
    E.kind = why == PORT_END_SERVICE      ? PORT_FAIL_LOST
             : why == PORT_END_HOST_LEFT  ? PORT_FAIL_HOST_LEFT
             : why == PORT_END_REMOVED    ? PORT_FAIL_REMOVED
             : why == PORT_END_NO_SERVICE ? portOnlineFailKind(E.note)
                                          : PORT_FAIL_NONE;
    if (why == PORT_END_NO_SERVICE && E.kind == PORT_FAIL_NONE) {
        E.kind = PORT_FAIL_NO_SERVICE;
    }
    if ((why == PORT_END_NO_SERVICE && portOnlineFailRetry(E.kind)) || why == PORT_END_SERVICE) {
        E.rows[E.count++] = R_RETRY;
    }
    if (why == PORT_END_NO_SERVICE) {
        E.rows[E.count++] = R_BACK;
    } else {
        if (E.ownSlot >= 0) {
            E.rows[E.count++] = R_OWN;
        }
        E.rows[E.count++] = R_TITLE;
    }
    mainLine(line, sizeof(line), 0);
    ssLog("end: %s%s (%s)", line, keeps() ? " Your copy of the adventure is kept." : "",
          E.ownSlot >= 0 && keeps() ? "the player's own file is there" : "no file of the player's own");
    if (E.kind != PORT_FAIL_NONE) {
        portOnlineFailForget("end");
        portOnlineFailShown(E.kind, "end", E.note);
    }
}

void portOnlineEnd(int why, const char* host, int ownSlot) {
    if (E.why != PORT_END_NONE && E.why != PORT_END_NO_SERVICE) {
        return; /* (already asking: the first reason stands) */
    }
    open_(why, host, ownSlot);
}

int portOnlineEndUp(void) {
    return E.why != PORT_END_NONE;
}

int portOnlineEndWhy(void) {
    return E.why;
}

/* the window's own: the field's letterbox held out while it is up (its keys off for it would bring the event
   bars in over a dialog that isn't a scene, r37 online_leave_settings) */
static int sLetterHeld;

static void letterHold(int on) {
    CameraEntry* cam = camGetPtr(CAMERA_2D);
    if (cam == NULL || on == sLetterHeld || (on && (cam->flags & CAM_FLAG_LETTER_BOX_DISABLE))) {
        return; /* (already held by another: theirs to let go) */
    }
    sLetterHeld = on;
    if (on) {
        cam->flags |= CAM_FLAG_LETTER_BOX_DISABLE;
    } else {
        cam->flags &= ~CAM_FLAG_LETTER_BOX_DISABLE;
    }
}

static void close_(void) {
    E.why = PORT_END_NONE;
    E.shown = 0;
    letterHold(0);
    if (E.keysOff && gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && !marioChkKey() &&
        !portStateSyncCoopGuest()) {
        marioKeyOn();
    }
    E.keysOff = 0;
}

void portOnlineEndDrop(void) {
    if (E.why == PORT_END_NONE) {
        return;
    }
    ssLog("end: dropped (%s): the player chose where to go", E.shown ? "shown" : "not shown yet");
    close_();
}

void portOnlineEndStale(void) {
    if (E.why == PORT_END_NONE) {
        return;
    }
    /* (a Host or Join again with the last room's "where now" still waiting for a calm moment: a guest that
       left mid-battle and joined back took its seat again, then the old window came up, was answered, and
       left the room a second time) */
    ssLog("end: dropped (%s): in a room again", E.shown ? "shown" : "not shown yet");
    close_();
}

static void choose(int r) {
    ssLog("end: chose \"%s\"", rowLabel(r));
    switch (r) {
        case R_RETRY:
            close_();
            if (!portStateSyncRetry()) {
                ssLog("end: nothing to try again (%s)", portStateSyncNote());
            }
            return;
        /* (the room left first, then the window closed: left after, a game still in a room asked "where now"
           once more for its own leave, and the answer to the first was that second window's) */
        case R_BACK:
            portStateSyncLeave();
            close_();
            return;
        case R_OWN: {
            const int slot = E.ownSlot;
            if (slotSaved(slot) == -1) {
                ssLog("end: the player's own file %d is gone: the title screen", slot + 1);
                choose(R_TITLE);
                return;
            }
            portStateSyncLeave();
            close_();
            ssLog("end: back to the player's own adventure (file %d)", slot + 1);
            portWarpRequestSlot(slot);
            return;
        }
        default:
            portStateSyncLeave();
            close_();
            if (gp != NULL) {
                gp->resetType = 1; /* (soft_reset_pc.c: the title, the game's own way) */
            }
            return;
    }
}

#ifdef TTYD_BACKEND_AURORA
int portSettingsIsOpen(void); /* port/settings/settings_ui.cpp */
#endif

/* a calm moment to ask: the field (no battle, no Start menu, no map change) or the title, the settings page closed
   (a Leave from its Online room: the window came up under the page, its dim behind it) */
static int calm(void) {
    const int seq = seqGetSeq();
    if (gp == NULL) {
        return 0;
    }
#ifdef TTYD_BACKEND_AURORA
    if (portSettingsIsOpen() || portTitleOnPages()) {
        return 0;
    }
#endif
    return (seq == SEQ_GAME && !gp->inBattle && !seqCheckSeq() && !winCheck()) || seq == SEQ_TITLE;
}

#ifdef TTYD_BACKEND_AURORA
/* (Large text and a phone's floor, port/include/port/text_scale.h: letters, rows and the window grow together;
   the window is as tall as its words, so it only widens a little) */
#define GROW portUiGameScaleK(0.75f, 1.1f)
#define WIN_W (460.0f * (GROW < 1.25f ? GROW : 1.25f))
#define WIN_X (-WIN_W / 2.0f)
#define WIN_Y 120.0f
#define WIN_H 230.0f
#define ROW_X (WIN_X + 110.0f)
#define ROW_Y (WIN_Y - 120.0f)
#define ROW_STEP (28.0f * GROW)

static void textFit(float x, float y, float w, float scale, GXColor c, const char* text, int centre) {
    const float full = (float)FontGetMessageWidth(text) * scale;
    float sx = scale;
    if (full > w && full > 0.0f) {
        portTextFit("online-end", text, full, w, 1);
        sx = scale * w / full;
    }
    if (centre) {
        x -= (full > w ? w : full) / 2.0f;
    }
    winFontInit();
    winFontSet((Vec){x, y, 0.0f}, (Vec){sx, portTextFitHeight(sx, scale), 1.0f}, c, "%s", text);
}

static float sRowTop = ROW_Y; /* the first row's y as last drawn (the window fits its words: disp) */
static PortUiOpen sUi; /* the window opening and closing as the game's, its contents with it (port/ui_kit.h) */

static void disp(CameraId camId, void* param) {
    /* closed: it fades out with its words as last shown (close_ clears the reason they come from) */
    static char sLine[256];
    static int sKeeps;
    static char sHint[300];
    const u32 seed = portRandState();
    GXColor black;
    TEXPalette* tpl = (TEXPalette*)portLoadMenuTpl();
    u8 a;
    int i;
    float rowTop;
    (void)camId;
    (void)param;
    if (E.shown) {
        mainLine(sLine, sizeof(sLine), 1);
        hintLine(sHint, sizeof(sHint));
        sKeeps = keeps();
    }
    /* the window as tall as its words and rows (at a fixed 230 a lone "Title screen" sat over a third of it
       empty), the note at the help lines' 0.6 */
    {
        const char* note = portTrGame(E.ownSlot >= 0 ? "Your copy of the adventure is kept."
                                                     : "Your copy of the adventure is kept: the launcher offers to put "
                                                       "it in a file of your own.");
        const float g = GROW;
        const float hintY =
            WIN_Y - 18.0f - (float)portPartyTextLines(0.75f * g, WIN_W - 56.0f, sLine) * 24.0f * 0.75f * g - 12.0f * g;
        const float noteY = sHint[0] != '\0'
                                ? hintY - (float)portPartyTextLines(0.6f * g, WIN_W - 56.0f, sHint) * 24.0f * 0.6f * g - 6.0f * g
                                : hintY;
        const float rowsY = (sKeeps ? noteY - (float)portPartyTextLines(0.6f * g, WIN_W - 56.0f, note) * 24.0f * 0.6f * g
                                    : noteY) - 34.0f * g;
        const float footY = rowsY - (float)(E.count > 0 ? E.count - 1 : 0) * ROW_STEP - 30.0f * g;
        const float h = WIN_Y - footY + 18.0f * g;
        int hasBack = 0;
        const char* foot;
        for (i = 0; i < E.count; i++) {
            hasBack |= E.rows[i] == R_BACK; /* (B is Back only where there's that row) */
        }
        foot = portOnlineFailFoot(hasBack ? 1 : 2);
        a = (u8)(255.0f * portUiDialogFade(&sUi, E.shown, WIN_X, WIN_Y, WIN_W, h, 0x70));
        if (a == 0) {
            portRandSetState(seed);
            return;
        }
        black = (GXColor){0x20, 0x20, 0x20, a};
        portPartyText(WIN_X + 28.0f, WIN_Y - 18.0f, 0.75f * g, 0x20202000u | a, WIN_W - 56.0f, sLine);
        if (sHint[0] != '\0') {
            portPartyText(WIN_X + 28.0f, hintY, 0.6f * g, 0x40404000u | a, WIN_W - 56.0f, sHint);
        }
        /* the buttons, as the game draws its own ({A} and {B}: the controller's pictures, the keys' on a keyboard) */
        portPartyText(WIN_X + WIN_W - 28.0f - portPartyTextWidth(foot, 0.5f * g), footY, 0.5f * g, 0x50505000u | a,
                      0.0f, foot);
        if (sKeeps) {
            /* (with no file of the player's own, Title screen alone under it: where the copy is and what becomes of
               it, the launcher's "Keep your co-op save" offer; "kept" alone read as "kept where?") */
            portPartyText(WIN_X + 28.0f, noteY, 0.6f * g, 0x50505000u | a, WIN_W - 56.0f, note);
        }
        rowTop = rowsY;
        sRowTop = rowsY; /* (the pointer's rows: pointer) */
    }
    for (i = 0; i < E.count; i++) {
        const float y = rowTop - (float)i * ROW_STEP;
        textFit(ROW_X, y, WIN_W - 150.0f, 0.65f * GROW, black, portTrGame(rowLabel(E.rows[i])), 0);
        if (!E.shown) {
            continue; /* (no hand while it closes) */
        }
        if (i == E.row && tpl != NULL) {
            const float bob = 2.0f * sinf((float)gp->retraceCount * 0.25f);
            winTexInit(tpl);
            winTexSet(0, (Vec){ROW_X - 24.0f + bob + 2.0f, y - 12.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                      (GXColor){0, 0, 0, (u8)(a / 2)});
            winTexSet(0, (Vec){ROW_X - 24.0f + bob, y - 10.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                      (GXColor){0xFF, 0xFF, 0xFF, a});
        } else if (i == E.row) {
            /* (the file menu's hand only while its pictures are loaded: else the game's own list hand) */
            portPartyCursor(ROW_X - 22.0f, y - 10.0f, 0.8f);
        }
    }
    portRandSetState(seed);
}

/* the wait for the host, drawn: the join's window's look and rows (online_status_pc.c portOnlineNoticeShow) */
static void showWait(void) {
    static const char* const kRows[3] = {"Keep waiting", "Copy diagnostics", "Leave the room"};
    char line[256], left[160];
    waitLine(line, sizeof(line), 1);
    snprintf(left, sizeof(left), portTrGame("Still waiting %d:%02d. You can leave at any time."), W.left / 60,
             W.left % 60);
    portOnlineNoticeShow(line, left, kRows, NULL, 3, W.row, W.answer != NULL ? portTrGame(W.answer) : NULL);
}

/* the pointer over a choice: it gets the cursor; a click is A */
static int pointer(void) {
    float gx, gy;
    int i;
    const int kind = portMenuPoint(&gx, &gy);
    if (kind == 0 || gx < WIN_X || gx > WIN_X + WIN_W) {
        return 0;
    }
    for (i = 0; i < E.count; i++) {
        const float y = sRowTop - i * ROW_STEP;
        if (gy <= y + 4.0f && gy > y - ROW_STEP + 4.0f) {
            if (E.row != i) {
                E.row = i;
                psndSFXOn(SFX_MOVE);
            }
            return kind == 1 ? PAD_BUTTON_A : 0;
        }
    }
    return 0;
}
#endif

/* the wait for the host, said this frame: up at a calm moment (down while it isn't one: a battle, the Start
   menu), with the join's rows: Keep waiting, Copy diagnostics, Leave the room (B: Keep waiting); 1 when this
   player left */
enum { WR_WAIT, WR_COPY, WR_LEAVE, WR_COUNT };
static int waitFrame(void) {
    unsigned trg = 0, dir = 0;
    const char* want = getenv("TTYD_SYNC_WAIT_PICK");
    if (!calm()) {
        W.shown = 0;
        return 0;
    }
    if (!W.shown) {
        W.shown = 1;
        W.at = 0;
        W.row = WR_WAIT;
        W.answer = NULL;
    }
    W.at++;
    if (W.answer != NULL && W.at - W.answerAt > 240) {
        W.answer = NULL;
    }
#ifdef TTYD_BACKEND_AURORA
    if (!E.shown) {
        showWait();
    }
    trg = keyGetButtonTrg(0);
    dir = keyGetDirRep(0);
    if (trg == 0 && dir == 0) {
        trg = portOnlineNoticePointer(WR_COUNT, &W.row);
    }
#endif
    if (want != NULL && W.at == 60) {
        /* (tests: $TTYD_SYNC_WAIT_PICK=wait|copy|leave, a second after it's up) */
        W.row = !strcmp(want, "leave") ? WR_LEAVE : !strcmp(want, "copy") ? WR_COPY : WR_WAIT;
        trg = PAD_BUTTON_A;
        dir = 0;
    }
    if (dir & DEMO_STICK_UP) {
        W.row = (W.row + WR_COUNT - 1) % WR_COUNT;
        psndSFXOn(SFX_MOVE);
    } else if (dir & DEMO_STICK_DOWN) {
        W.row = (W.row + 1) % WR_COUNT;
        psndSFXOn(SFX_MOVE);
    } else if ((trg & PAD_BUTTON_A) && W.row == WR_LEAVE) {
        psndSFXOn(SFX_OK);
        ssLog("wait: chose \"Leave the room\"");
        waitOver();
        portStateSyncLeave(); /* (then "You left the room." and where to go, as any Leave) */
        return 1;
    } else if ((trg & PAD_BUTTON_A) && W.row == WR_COPY) {
        psndSFXOn(SFX_OK);
        ssLog("wait: chose \"Copy diagnostics\"");
        W.answer = portOnlineCopyDiagnostics() ? "Copied: paste it into your report. Nothing was sent anywhere."
                                               : "Couldn't copy it.";
        W.answerAt = W.at;
    } else if (trg & (PAD_BUTTON_A | PAD_BUTTON_B)) {
        /* (Keep waiting: the wait goes on, its window the room's status meanwhile) */
        psndSFXOn(SFX_OK);
        if (W.row == WR_WAIT || (trg & PAD_BUTTON_B)) {
            ssLog("wait: chose \"Keep waiting\"");
        }
        W.row = WR_WAIT;
    }
    return 0;
}

void portOnlineEndFrame(void) {
    unsigned trg, dir;
#ifdef TTYD_BACKEND_AURORA
    const int closing = !E.shown && (sUi.live || sUi.closing);
    if (closing) {
        dispEntry(CAMERA_2D, 60.0f, 1, disp, NULL); /* (closing: its words fade out with it) */
    }
#endif
    {
        /* the wait for the host (portOnlineWait, said last frame): the room's end, when it comes, first */
        const int asked = W.asked;
        W.asked = 0;
        if (!asked || E.why != PORT_END_NONE) {
            if (W.said) {
                waitOver();
            }
        } else if (waitFrame()) {
            return;
        }
    }
    if (E.why == PORT_END_NONE) {
        /* the online service never reached (any of the ways in): asked once per failure, not from the
           Start menu's page (it has its own Try again and Back) */
        /* (and any other failure of a game with no join of its own under way, a room's host: the relay's day
           used up, its code taken. A guest's join says its failures in the join's window, online_status_pc.c) */
        const int failed = portStateSyncPhase() == PORT_SYNC_FAILED &&
                           (!strcmp(portStateSyncNote(), PORT_SYNC_NO_SERVICE) ||
                            (portOnlineJoinStepNow() == PORT_JOIN_NONE && portStateSyncNote()[0] != '\0'));
        if (failed && !E.noServiceSeen) {
            E.noServiceSeen = 1;
            open_(PORT_END_NO_SERVICE, NULL, -1);
        } else if (!failed) {
            E.noServiceSeen = 0;
        }
        if (E.why == PORT_END_NONE) {
            return;
        }
    }
    if (E.why == PORT_END_NO_SERVICE && portStateSyncPhase() != PORT_SYNC_FAILED) {
        close_(); /* (gone by itself: the Start menu's Back or Try again) */
        return;
    }
    if (!E.shown) {
        if (!calm()) {
            return;
        }
        E.shown = 1;
        E.at = 0;
    }
    E.at++;
    if (seqGetSeq() == SEQ_GAME && marioChkKey()) {
        letterHold(1);
        marioKeyOff(); /* (nothing goes on in the world meanwhile) */
        E.keysOff = 1;
    }
#ifdef TTYD_BACKEND_AURORA
    if (portSettingsIsOpen()) {
        return;
    }
    if (!closing) { /* (drawn once a frame: a new one asked as the last closes reopens it) */
        /* (a lower order is drawn later: 60 is in front of the HUD and the players' tags and HP rows, 500 and
           900-905; behind player 1's lost-controller bar, 50) */
        dispEntry(CAMERA_2D, 60.0f, 1, disp, NULL);
    }
    portMenuMark(1); /* B backs out on every controller (port/include/port/menu_buttons.h) */
    trg = keyGetButtonTrg(0);
    dir = keyGetDirRep(0);
    if (trg == 0 && dir == 0) {
        trg = (unsigned)pointer();
    }
#else
    trg = dir = 0;
#endif
    {
        /* tests: the choice by name ($TTYD_SYNC_END_PICK), after a second; headless always chooses (nobody
           there to press); Aurora only when asked (the auto-text's A stays off it, story_test_aurora.c) */
        const char* want = getenv("TTYD_SYNC_END_PICK");
#ifdef TTYD_BACKEND_AURORA
        const int autoPick = want != NULL;
#else
        /* (a failure other than the service unreachable stays up for a test's choice: the rows' tests before it
           read the failed session as it was) */
        const int autoPick = want != NULL || E.why != PORT_END_NO_SERVICE || E.kind == PORT_FAIL_NO_SERVICE;
#endif
        if (autoPick && E.at == 60) {
            int i, pick = E.count - 1;
            for (i = 0; want != NULL && i < E.count; i++) {
                const int r = E.rows[i];
                if ((r == R_OWN && !strcmp(want, "own")) || (r == R_TITLE && !strcmp(want, "title")) ||
                    (r == R_RETRY && !strcmp(want, "retry")) || (r == R_BACK && !strcmp(want, "back"))) {
                    pick = i;
                }
            }
            choose(E.rows[pick]);
            return;
        }
    }
    if (dir & DEMO_STICK_UP) {
        E.row = (E.row + E.count - 1) % E.count;
        psndSFXOn(SFX_MOVE);
    } else if (dir & DEMO_STICK_DOWN) {
        E.row = (E.row + 1) % E.count;
        psndSFXOn(SFX_MOVE);
    } else if (trg & PAD_BUTTON_A) {
        psndSFXOn(SFX_OK);
        choose(E.rows[E.row]);
    } else if (trg & PAD_BUTTON_B) {
        int i;
        for (i = 0; i < E.count; i++) { /* B (Esc, the touch controls' B, a right click): its Back row, if it has one */
            if (E.rows[i] == R_BACK) {
                psndSFXOn(SFX_OK);
                choose(R_BACK);
                break;
            }
        }
    }
}
