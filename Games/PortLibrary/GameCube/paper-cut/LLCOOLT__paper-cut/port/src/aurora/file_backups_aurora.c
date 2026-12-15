/* Rolling save backups restored from the file select (port/include/port/file_backups.h): a window over the
 * files, drawn as the file menu draws its own (its white window and black letters, its hand), as the co-op
 * copy's offer is (port/src/common/coop_copy_pc.c). The rows: the chosen file's saves in the card's backups,
 * newest first, one row per save (a save kept in several backups shows once), then Back. A asks, A again puts
 * it back (portCardRestoreImage: the game's own card write, as the file select's Copy, so the file select shows
 * it at once); B closes the window. */
#include "port/ui_kit.h"
#include "port/file_backups.h"
#include "port/labs.h"
#include "port/cardsave_pc.h"
#include "port/menu_tap.h"
#include "port/party.h"
#include "port/platform.h"
#include "port/resume.h"
#include "port/save_files.h"
#include "port/statesync.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/tr.h"
#include "driver/dispdrv.h"
#include "driver/windowdrv.h"
#include "manager/cardmgr.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "sdk/texPalette.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/card.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

BOOL portCardRestoreImage(s32 slot, const void* image); /* cardmgr.c */
void* portLoadMenuTpl(void);                             /* seq_load.c: the file menu's pictures */

#define SFX_MOVE ((const char*)9)
#define SFX_OK ((const char*)0x12)
#define SFX_NO ((const char*)0x13)
#define MAX_ROWS 8
#define DONE_FRAMES 150

#define WIN_W 470.0f
#define WIN_X (-WIN_W / 2.0f)
#define WIN_Y 150.0f
#define WIN_H (300.0f * GROWN > 380.0f ? 380.0f : 300.0f * GROWN) /* (at most: it is as tall as its rows and note) */
#define NOTE_SCALE 0.62f
#define ROW_X (WIN_X + 60.0f)
#define ROW_Y (WIN_Y - 66.0f)
#define ROW_STEP (25.0f * GROWN)
/* (Large text and a phone's floor, port/include/port/text_scale.h: the letters, rows and note grow as far as
   a window 380 high holds every row) */
#define GROWN grown()
static float grown(void);
#define HINT_X 150.0f
#define HINT_Y 214.0f

enum { S_OFF, S_LIST, S_WRITING, S_DONE };

typedef struct Entry {
    char name[96]; /* the backup's file */
    char line[96]; /* what it shows (the game's encoding) */
} Entry;

static struct {
    int state;
    int slot;
    int row;
    int confirm; /* the row whose A was pressed once, or -1 */
    int doneT;
    int count;
    Entry rows[MAX_ROWS];
    const char* answer; /* English */
    char answerText[128];
} S = {.confirm = -1};

static uint8_t sImage[PORT_CARD_SLOT_SIZE];

int portFileBackupsUp(void) {
    return S.state != S_OFF;
}

static int slotUsed(int slot) {
    const CardData* card = cardGetFilePtr();
    return card != NULL && slot >= 0 && slot < 4 &&
           (card->saves[slot].data.flags & (CARD_SAVE_FLAG_EMPTY | CARD_SAVE_FLAG_CORRUPT)) != CARD_SAVE_FLAG_EMPTY;
}

/* the file's saves in the backups, newest first, each once (its save count tells them apart), and not the
 * one the file has now */
static void build(void) {
    static char names[32][96];
    const CardData* card = cardGetFilePtr();
    const int n = portSavesBackupNames(names, 32);
    const int nowOk = card != NULL && !(card->saves[S.slot].data.flags & (CARD_SAVE_FLAG_EMPTY | CARD_SAVE_FLAG_CORRUPT));
    const int now = nowOk ? (int)card->saves[S.slot].data.global.saveCount : -1;
    int seen[MAX_ROWS], i, k;
    S.count = 0;
    for (i = 0; i < n && S.count < MAX_ROWS; i++) {
        PortSaveInfo info;
        char date[40];
        if (!portSavesBackupSlot(names[i], S.slot, sImage) || !portSaveImageInfo(sImage, &info)) {
            continue;
        }
        if (info.saveCount == now) {
            continue;
        }
        for (k = 0; k < S.count && seen[k] != info.saveCount; k++) {
        }
        if (k < S.count) {
            continue;
        }
        seen[S.count] = info.saveCount;
        snprintf(S.rows[S.count].name, sizeof(S.rows[0].name), "%s", names[i]);
        portSavesBackupDate(names[i], date, sizeof(date));
        date[16] = '\0'; /* (to the minute) */
        snprintf(S.rows[S.count].line, sizeof(S.rows[0].line), portTrGame("%s  Chapter %d, level %d"), date,
                 info.chapter, info.level);
        S.count++;
    }
    printf("[backups] file %d: %d saves in the backups\n", S.slot + 1, S.count);
    fflush(stdout);
}

static int rows(void) {
    return S.count + 1; /* (Back) */
}

static float grown(void) {
    const float g = portUiPageGrow(), most = (380.0f - 120.0f) / ((float)rows() * 25.0f);
    return g < most ? g : most < 1.0f ? 1.0f : most;
}

static void open(int slot) {
    S.slot = slot;
    S.row = 0;
    S.confirm = -1;
    S.answer = NULL;
    S.answerText[0] = '\0';
    S.state = S_LIST;
    build();
    if (S.count == 0) {
        S.answer = "No other saves of this file in the backups yet: one is kept each time the game saves.";
    }
}

static void textFit(float x, float y, float w, float scale, GXColor c, const char* text, int centre) {
    const float full = (float)FontGetMessageWidth(text) * scale;
    float sx = scale;
    if (full > w && full > 0.0f) {
        portTextFit("file-backups", text, full, w, 1);
        sx = scale * w / full;
    }
    if (centre) {
        x -= (full > w ? w : full) / 2.0f;
    }
    winFontInit();
    winFontSet((Vec){x, y, 0.0f}, (Vec){sx, portTextFitHeight(sx, scale), 1.0f}, c, "%s", text);
}

static void hintDisp(CameraId camId, void* param) {
    const u32 seed = portRandState();
    (void)camId;
    (void)param;
    portUiKey(HINT_X - 8.0f, HINT_Y + 4.0f, 150.0f, 26.0f, 0, 0xFF); /* (the kit's key, as every "{X} word") */
    textFit(HINT_X, HINT_Y, 134.0f, 0.6f, (GXColor){0x20, 0x20, 0x20, 0xFF}, portTrGame("{Y} Backups"), 0);
    portRandSetState(seed);
}

static PortUiOpen sUi; /* the window opening and closing as the game's, its contents with it (port/ui_kit.h) */

static void disp(CameraId camId, void* param) {
    const u32 seed = portRandState();
    const int shown = S.state != S_OFF; /* (closed: its last rows and note fade out with it) */
    GXColor black;
    TEXPalette* tpl = (TEXPalette*)portLoadMenuTpl();
    char text[160];
    const char* note = NULL;
    float noteY, winH;
    u8 a;
    int i;
    (void)camId;
    (void)param;
    /* its note under the rows in the window's ink (it was small red text at the foot of a big empty box): the
       window as tall as its rows and note */
    if (S.answerText[0] != '\0') {
        note = S.answerText;
    } else if (S.answer != NULL) {
        note = portTrGame(S.answer);
    } else if (S.confirm >= 0) {
        note = portTrGame("Press {A} again to put this save back (the card as it is now is backed up first).");
    }
    noteY = ROW_Y - (float)rows() * ROW_STEP - 6.0f;
    winH = WIN_Y - noteY + 22.0f;
    if (note != NULL) {
        winH += (float)portPartyTextLines(NOTE_SCALE * GROWN, WIN_W - 48.0f, note) * 22.0f * GROWN;
    }
    winH = winH < 150.0f ? 150.0f : winH > WIN_H ? WIN_H : winH;
    a = (u8)(255.0f * portUiDialogFade(&sUi, shown, WIN_X, WIN_Y, WIN_W, winH, 0x70));
    if (a == 0) {
        portRandSetState(seed);
        return;
    }
    black = (GXColor){0x20, 0x20, 0x20, a};
    snprintf(text, sizeof(text), portTrGame("File %d: backups"), S.slot + 1);
    textFit(0.0f, WIN_Y - 16.0f, WIN_W - 48.0f, 0.85f * GROWN, black, text, 1);
    for (i = 0; i < rows(); i++) {
        const int on = shown && i == S.row; /* (no hand while it closes) */
        const float y = ROW_Y - (float)i * ROW_STEP;
        const char* t = i < S.count ? S.rows[i].line : portTrGame("Back");
        textFit(ROW_X, y, WIN_W - 100.0f, 0.62f * GROWN, black, t, 0);
        if (on && tpl != NULL) {
            const float bob = 2.0f * sinf((float)gp->retraceCount * 0.25f);
            winTexInit(tpl);
            winTexSet(0, (Vec){ROW_X - 24.0f + bob + 2.0f, y - 12.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                      (GXColor){0, 0, 0, (u8)(a / 2)});
            winTexSet(0, (Vec){ROW_X - 24.0f + bob, y - 10.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                      (GXColor){0xFF, 0xFF, 0xFF, a});
        } else if (on) {
            portPartyCursor(ROW_X - 22.0f, y - 10.0f, 0.8f);
        }
    }
    if (note != NULL) {
        portPartyText(WIN_X + 24.0f, noteY, NOTE_SCALE * GROWN, 0x20202000u | a, WIN_W - 48.0f, note);
    }
    portRandSetState(seed);
}

/* the pointer over a row: it gets the cursor; a click is A */
static unsigned pointer(void) {
    float gx, gy;
    int i;
    const int kind = portMenuPoint(&gx, &gy);
    if (kind == 0 || gx < WIN_X || gx > WIN_X + WIN_W) {
        return 0;
    }
    for (i = 0; i < rows(); i++) {
        const float y = ROW_Y - i * ROW_STEP;
        if (gy <= y + 4.0f && gy > y - ROW_STEP + 4.0f) {
            if (S.row != i) {
                S.row = i;
                S.confirm = -1;
                psndSFXOn(SFX_MOVE);
            }
            return kind == 1 ? PAD_BUTTON_A : 0;
        }
    }
    return 0;
}

static u32 sHintSeen; /* gp->retraceCount + 1 as the hint was last shown (0 never) */

/* tests (flows_pc.c's "hint:backups"): the file select's "{Y} Backups" hint's middle while it shows */
int portFileBackupsHintAt(float* gx, float* gy) {
    if (sHintSeen == 0 || gp == NULL || gp->retraceCount + 1u - sHintSeen > 2u) {
        return 0;
    }
    *gx = HINT_X + 67.0f;
    *gy = HINT_Y - 9.0f;
    return 1;
}

static int hintTapped(void) {
    float gx, gy;
    /* (the file select's own pointer asked first this frame: every caller sees the same click) */
    return portMenuPoint(&gx, &gy) == 1 && gx >= HINT_X - 8.0f && gx <= HINT_X + 142.0f && gy <= HINT_Y + 4.0f &&
           gy >= HINT_Y - 22.0f;
}

static void restore(void) {
    const Entry* e = &S.rows[S.row];
    S.confirm = -1;
    if (!portSavesBackupSlot(e->name, S.slot, sImage)) {
        psndSFXOn(SFX_NO);
        S.answer = "That backup can't be read.";
        return;
    }
    if (!portSavesBackUpNow()) {
        psndSFXOn(SFX_NO);
        S.answer = "The card as it is now couldn't be backed up first, so nothing changed.";
        return;
    }
    if (!portCardRestoreImage(S.slot, sImage)) {
        psndSFXOn(SFX_NO);
        S.answer = "Couldn't write the memory card.";
        return;
    }
    portResumeForget(PORT_GAME_ID, S.slot); /* (Continue's quick resume is of the file before) */
    psndSFXOn(SFX_OK);
    S.state = S_WRITING;
    printf("[backups] file %d: restoring %s\n", S.slot + 1, e->name);
    fflush(stdout);
}

int portFileBackupsOffer(unsigned trg, unsigned dir, int slot) {
    if (S.state == S_OFF) {
        if (sUi.live || sUi.closing) {
            dispEntry(CAMERA_2D, 960.0f, 1, disp, NULL); /* (closing: its rows fade out with it) */
        }
        if (portStateSyncOn() || !portLabOn("file_backups") || !slotUsed(slot) || cardIsExec()) {
            return 0;
        }
        dispEntry(CAMERA_2D, 950.0f, 1, hintDisp, NULL);
        sHintSeen = gp->retraceCount + 1u;
        if ((trg & PAD_BUTTON_Y) || hintTapped()) {
            psndSFXOn(SFX_OK);
            open(slot);
            return 1;
        }
        return 0;
    }
    dispEntry(CAMERA_2D, 960.0f, 1, disp, NULL);
    if (S.state == S_WRITING) {
        if (cardIsExec()) {
            return 1;
        }
        if (cardGetCode() == CARD_RESULT_READY && slotUsed(S.slot)) {
            char date[40];
            portSavesBackupDate(S.rows[S.row].name, date, sizeof(date));
            date[16] = '\0';
            snprintf(S.answerText, sizeof(S.answerText), portTrGame("File %d is back as it was saved on %s."),
                     S.slot + 1, date);
            psndSFXOn(SFX_OK);
            printf("[backups] file %d restored\n", S.slot + 1);
        } else {
            snprintf(S.answerText, sizeof(S.answerText), "%s", portTrGame("Couldn't write the memory card."));
            psndSFXOn(SFX_NO);
            printf("[backups] file %d: the card write failed (%d)\n", S.slot + 1, (int)cardGetCode());
        }
        fflush(stdout);
        S.state = S_DONE;
        S.doneT = 0;
        return 1;
    }
    if (S.state == S_DONE) {
        if (++S.doneT > DONE_FRAMES || (trg & (PAD_BUTTON_A | PAD_BUTTON_B))) {
            S.state = S_OFF;
        }
        return 1;
    }
    if (cardIsExec()) {
        return 1;
    }
    if (trg == 0 && dir == 0) {
        trg = pointer();
    }
    if (dir & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        S.row = (S.row + ((dir & DEMO_STICK_UP) ? rows() - 1 : 1)) % rows();
        S.confirm = -1;
        S.answer = NULL;
        psndSFXOn(SFX_MOVE);
    } else if (trg & (PAD_BUTTON_B | PAD_BUTTON_Y)) {
        psndSFXOn(SFX_NO);
        S.state = S_OFF;
    } else if (trg & PAD_BUTTON_A) {
        if (S.row >= S.count) {
            psndSFXOn(SFX_NO);
            S.state = S_OFF;
        } else if (S.confirm != S.row) {
            psndSFXOn(SFX_OK);
            S.confirm = S.row;
            S.answer = NULL;
        } else {
            restore();
        }
    }
    return 1;
}
