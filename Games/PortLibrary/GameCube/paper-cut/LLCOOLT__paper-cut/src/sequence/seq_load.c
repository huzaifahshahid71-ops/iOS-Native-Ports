// File select sequence: the save file menu (new game, copy, delete, sound and rumble settings).
#include "version.h"
#include "icon_ids.h"
#include "port_hook.h"
#include "evt/evt_memcard.h"
#include "evt/evt_sub.h"
#include "seq/seq_load.h"
#include "sdk_decls.h"
#ifdef PORT_MODS
#include "port/hooks/src_sequence_seq_load.h"
#endif
#include "win/win_mario.h"
#include "libc_decls.h"
#include "nameent.h"
#include "evt/evt_cmd.h"
#include "countdown.h"
#include "driver/fadedrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "event.h"
#include "manager/cardmgr.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "manager/filemgr.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "system.h"
#include <dolphin/os.h>
#include "driver/dispdrv.h"
#include "driver/msgdrv.h"
#include <string.h>
#ifdef TARGET_PC
#include "port/alone.h"
#endif
#ifdef TARGET_PC
#include "port/platform.h"
#include "port/toggles.h" /* portDrawFrames */
#include "port/qol.h"
#include "port/together.h"
/* a new file asked for from outside the file menu (the launcher's New adventure, a test's $TTYD_FILES_NEW:
   port/include/port/together.h): its slot chosen and its name entry skipped */
static int sAutoNew;
#ifdef TTYD_BACKEND_AURORA
#include "port/file_backups.h" /* a file's backups, put back from here */
#define LOAD_BACKUPS_UP() portFileBackupsUp()
#include "port/adventure_setup.h" /* a new file's setup page over the files, and the chips on a file's card */
#define LOAD_ADVENTURE_UP() portAdventureSetupUp()
/* Remake menus and windows: the four save files on the remake's slot cards (port/settings/hd/remake_slots.cpp),
 * their words and stars where the remake's slot layout puts them (SaveSlot.bfres's panes, in remake units about the
 * card's middle, REMAKE_SLOT_K game units each; the card's middle REMAKE_SLOT_DY above the slot's point, between
 * the game's paper and its tab). REMAKE_SLOT_TOP(ry, h): a line h tall centred on pane height ry, its top */
int portRemakeSlotsOn(void);
void portRemakeSlotDraw(int slot, float cx, float cy, float k, const unsigned char* rgba, float (*view)[4]);
#include "port/remake_fileselect.h" /* the prompt's window, the cards' faces and medal, the copy's arrow */
static int sRemakeCurtainUp; /* the remake's title's curtain going up on the files: its border lifted after */
#include "port/remake_3d.h"  /* portRemakeCenterCurtainDrawn: which model the curtain is */
FadeWork* portFadeWork(void); /* fadedrv.c */
#define REMAKE_SLOT_K 0.3f
#define REMAKE_SLOT_DY 14.0f
#define REMAKE_SLOT_TOP(ry, h) (REMAKE_SLOT_DY + (ry) * REMAKE_SLOT_K + (h) * 0.5f)
/* a slot's line at the game's height gc above the slot's point, or the remake layout's rem (the Level and Play Time
 * rows nudged 8 apart on the card's light panel, so two lines of the game's font fit it; the name on the remake's
 * last-played row, under the stars) */
#define SLOT_Y(gc, rem) (remake ? (rem) : (gc))
#define REMAKE_SLOT_NULL REMAKE_SLOT_TOP(50.0f, 22.0f)    /* Txt_Null: New Game, Start Over, damaged */
#define REMAKE_SLOT_LEVEL REMAKE_SLOT_TOP(88.0f, 22.0f)   /* Txt_Level (80) */
#define REMAKE_SLOT_TIME REMAKE_SLOT_TOP(14.0f, 22.0f)    /* Txt_Playtime (20) */
#define REMAKE_SLOT_NAME REMAKE_SLOT_TOP(-150.0f, 22.0f)  /* Txt_Lastplay */
/* a played file's Level and Play Time lines (w wide) beside the remake card's faces (slotFaces: their left, game
 * units from the card's middle; 0 none drawn): from Txt_Level's left, at most up to the faces; else centred, at
 * most 200 wide (the game's) */
#define SLOT_TX(cx, w) (slotFaces != 0.0f ? (cx) + portRemakeFileSelectTextLeft(REMAKE_SLOT_K) : (cx) - (w) / 2.0f)
#define SLOT_TW (slotFaces != 0.0f ? slotFaces - portRemakeFileSelectTextLeft(REMAKE_SLOT_K) - 4.0f : 200.0f)
#define SLOT_TW8 (8.0f * SLOT_TW)
#else
#define LOAD_BACKUPS_UP() 0
#define LOAD_ADVENTURE_UP() 0
#endif
#endif
#ifndef SLOT_Y
#define SLOT_Y(gc, rem) (gc)
#endif
#ifndef SLOT_TX
#define SLOT_TX(cx, w) ((cx) - (w) / 2.0f)
#define SLOT_TW 200.0f
#define SLOT_TW8 1600.0f
#endif
#include <stdio.h>
#include "driver/camdrv.h"
#include "manager/fontmgr.h"
#include "driver/windowdrv.h"
#include "driver/icondrv.h"
#include "win/win_main.h"
#include "sdk/texPalette.h"
#ifdef TARGET_PC
#include "port/menu_tap.h"
#include "wide_x.h"
#include <math.h>
#endif
#include "evt/evt_story.h"
#include <dolphin/pad.h>
#include <demo/DEMOPad.h>
#include "sound.h"

typedef struct LoadWork {
    u16 flags;         // 0x0
    FileEntry* file;   // 0x4
    f32 x;             // 0x8
    f32 y;             // 0xC
    f32 tx;            // 0x10
    f32 ty;            // 0x14
    s32 state;         // 0x18, sequence state
    s32 cardCode;      // 0x1C, cardGetCode() at the last check
    s32 slot;          // 0x20
    s32 soundCursor;   // 0x24, sound menu choice
    s32 rumbleCursor;  // 0x28, rumble menu choice
    f32 alpha;         // 0x2C
    s32 copySrc;       // 0x30, copy: source slot
    s32 copyDst;       // 0x34, copy: destination slot
    const char* msg;   // 0x38
    EventEntry* evt;   // 0x3C
    s32 soundSetting;  // 0x40, sound mode in effect (restored on cancel)
    s32 rumbleSetting; // 0x44, rumble setting in effect (restored on cancel)
#if VERSION >= VERSION_JP
    s32 savedWinId; // 0x48, event printWindowId, restored on exit
#endif
} LoadWork;

// LoadWork.flags bits.
enum LoadWorkFlags {
    LOAD_FLAG_OPTION_MENU = 0x1,     // the sound or rumble option menu is open (its overlay fades in)
    LOAD_FLAG_NO_DELETE = 0x10,      // every slot is blank (none saved or broken): Delete is greyed out and refused
    LOAD_FLAG_NO_COPY = 0x20,        // no slot holds a good save: Copy is greyed out and refused
    LOAD_FLAG_EVENT_RUNNING = 0x40,  // a memory card script runs: the cursor is not drawn
    LOAD_FLAG_RESTORE_WINDOW = 0x80, // JP and later: hand savedWinId back to the next memory card check
};

typedef struct WinDt {
    f32 x;      // 0x0
    f32 y;      // 0x4
    f32 ofsX;   // 0x8
    f32 ofsY;   // 0xC
    s32 tex;    // 0x10, icon texture
    s32 tex2;   // 0x14, second texture (winTexSet_x2)
    u8 next[4]; // 0x18
} WinDt;

// Texture of the highlight bar behind the selected rumble option (the sound options use 0x33 in every version)
#if VERSION >= VERSION_US
#define RUMBLE_SEL_TEX 0x20
#else
#define RUMBLE_SEL_TEX 0x33
#endif

// SFX(id): plays a sound effect by its numeric id (psndSFXOn takes a name or an id).
#define SFX(id) psndSFXOn((const char*)(id))
// SLOTFLAGS(i): the flags word of save slot i.
#define SLOTFLAGS(i) (cardGetFilePtr()->saves[(i)].data.flags)

#if VERSION <= VERSION_DEMO_JP
static BOOL loadMain(SequenceWork* seq);
#else
static void loadMain(SequenceWork* seq);
#endif
static void loadDraw(CameraId camera, void* param);
static void continueGame(void);

#if VERSION <= VERSION_DEMO_JP
/** Icons of the seven Crystal Stars, drawn on a save file's panel for each star that file has collected. */
s32 stone_id[7] = {ICON_197, ICON_198, ICON_19A, ICON_19C, ICON_19D, ICON_199, ICON_19B};

/** Demo: a 150 ms rumble on controller 0, as feedback when rumble is switched on in the file select options. */
static EVT_BEGIN(evt_shake)
    CALL(evt_sub_rumble_onoff, 0, 0)
    WAIT_MS(150)
    CALL(evt_sub_rumble_onoff, 1, 0)
    RETURN
EVT_END()
#endif

/**
 * Panels of the file select menu: the four save files, then the copy, delete and back buttons and the sound
 * and rumble buttons; each with its position, offsets and the panel the cursor moves to up, down, left, right.
 */
WinDt win_dt[9] = {
    {-140.0f, 75.0f, -120.0f, 60.0f, 13, 0, {7, 2, 1, 1}},
    {140.0f, 75.0f, -120.0f, 60.0f, 12, 0, {8, 3, 0, 0}},
    {-140.0f, -65.0f, -120.0f, 60.0f, 11, 0, {0, 4, 3, 3}},
    {140.0f, -65.0f, -120.0f, 60.0f, 10, 0, {1, 5, 2, 2}},
    {-200.0f, -150.0f, -80.0f, 0.0f, 16, 30, {2, 7, 6, 5}},
    {0.0f, -150.0f, -80.0f, 0.0f, 17, 30, {2, 7, 4, 6}},
    {200.0f, -150.0f, -80.0f, 0.0f, 18, 30, {3, 8, 5, 4}},
    {-130.0f, -190.0f, -100.0f, 0.0f, 19, 31, {4, 0, 8, 8}},
    {130.0f, -190.0f, -100.0f, 0.0f, 20, 31, {5, 1, 7, 7}},
};

/** Cursor layout while choosing a file to delete or copy from: the four files and the bottom buttons. */
WinDt win_dt2[7] = {
    {-140.0f, 75.0f, -120.0f, 60.0f, 13, 0, {6, 2, 1, 1}},
    {140.0f, 75.0f, -120.0f, 60.0f, 12, 0, {6, 3, 0, 0}},
    {-140.0f, -65.0f, -120.0f, 60.0f, 11, 0, {0, 6, 3, 3}},
    {140.0f, -65.0f, -120.0f, 60.0f, 10, 0, {1, 6, 2, 2}},
    {-200.0f, -150.0f, -80.0f, 0.0f, 16, 30, {2, 7, 6, 5}},
    {0.0f, -150.0f, -80.0f, 0.0f, 17, 30, {2, 7, 4, 6}},
    {200.0f, -150.0f, -80.0f, 0.0f, 18, 30, {3, 1, 6, 6}},
};

/** Cursor layout while choosing the file to copy to: only the four save files. */
WinDt win_dt3[4] = {
    {-140.0f, 75.0f, -120.0f, 60.0f, 13, 0, {2, 2, 1, 1}},
    {140.0f, 75.0f, -120.0f, 60.0f, 12, 0, {3, 3, 0, 0}},
    {-140.0f, -65.0f, -120.0f, 60.0f, 11, 0, {0, 0, 3, 3}},
    {140.0f, -65.0f, -120.0f, 60.0f, 10, 0, {1, 1, 2, 2}},
};

static LoadWork work;
/** Points at the file-select (load) sequence's work. */
static LoadWork* wp = &work;
#ifdef TARGET_PC
/* the file menu's pictures (its TPL: the hand, the file windows) for the co-op copy offer drawn over it
   (port/src/common/coop_copy_pc.c), NULL while not loaded */
void* portLoadMenuTpl(void) {
    return wp->file != NULL && wp->file->data != NULL ? *wp->file->data : NULL;
}
#endif
#if VERSION >= VERSION_US
__declspec(section ".sdata2") const u32 seq_logo_zero_color[2];
#endif

static EvtWord evt_shake[12];

/**
 * Called by the memory card scripts after a copy or delete changed the card:
 * resets the fade and keeps the script's message window id
 * so seq_loadMain can hand it to the restarted card check (later versions only).
 */
#if VERSION >= VERSION_JP
s32 evt_seq_load_keep_msg_window(EventEntry* evt, BOOL isFirstCall) {
    fadeReset(4);
    wp->savedWinId = evt->printWindowId;
    return 2;
}
#endif

/** Enters the file select sequence; clears its work. */
void PORT_HOOKABLE(seq_loadInit)(SequenceWork* seq) {
    memset(wp, 0, sizeof(LoadWork));
}

/** Leaves the file select sequence; frees the menu texture file (name.tpl). */
void PORT_HOOKABLE(seq_loadExit)(SequenceWork* seq) {
    if (wp->file != NULL) {
        fileFree(wp->file);
    }
    wp->file = NULL;
}

static inline BOOL loadStart(void);

/**
 * File select sequence: loads name.tpl, runs the memory card check script (back to the title if the card is
 * unusable), reads the sound and rumble settings and last used slot, opens the curtain, then runs loadMain.
 */
void PORT_HOOKABLE(seq_loadMain)(SequenceWork* seq) {
    switch (seq->state) {
        case 0:
            if (loadStart()) {
                seq->state++;
            }
            break;
        case 1:
            wp->evt = evtEntryType(evt_memcard_check, 0, 0, 0);
#if VERSION >= VERSION_JP
            if (wp->flags & LOAD_FLAG_RESTORE_WINDOW) {
                wp->flags &= ~LOAD_FLAG_RESTORE_WINDOW;
                wp->evt->lwData[10] = 1;
                wp->evt->printWindowId = wp->savedWinId;
            }
#endif
            seq->state++;
            break;
        case 2:
            if (evtCheckID(wp->evt->eventId) == 0) {
                if (evtGetValue(NULL, (s32)0xFAA2B580) != 1) {
#ifdef TTYD_BACKEND_AURORA
                    portRemakeTitleCurtainSet(0); /* (back to the title: its own curtain) */
#endif
                    seqSetSeq(SEQ_TITLE, NULL, NULL);
                } else {
                    wp->evt = NULL;
                    seq->state++;
#if VERSION <= VERSION_DEMO_JP
                    wp->cardCode = cardGetCode();
                    if (OSGetSoundMode() == 0) {
                        SoundSetOutputMode(0);
                        gp->soundMode = 0;
                        wp->soundSetting = 0;
                    } else if (gp->soundMode == 0) {
                        SoundSetOutputMode(1);
                        wp->soundSetting = 1;
                    } else {
                        SoundSetOutputMode(2);
                        wp->soundSetting = 2;
                    }
#else
                    wp->state = 0;
                    wp->cardCode = cardGetCode();
                    wp->flags &= ~LOAD_FLAG_EVENT_RUNNING;
                    if (OSGetSoundMode() == 0) {
                        SoundSetOutputMode(0);
                        gp->soundMode = 0;
                        wp->soundSetting = 0;
                    } else {
                        SoundSetOutputMode(1);
                        if (gp->soundMode == 0) {
                            wp->soundSetting = 1;
                        } else {
                            wp->soundSetting = 2;
                        }
                    }
#endif
                    wp->rumbleSetting = gp->rumbleEnabled == 0;
                    wp->soundCursor = wp->soundSetting;
                    wp->rumbleCursor = wp->rumbleSetting;
                    wp->slot = gp->lastSlot;
                    wp->x = win_dt[wp->slot].x;
                    wp->y = win_dt[wp->slot].y;
                }
            }
            break;
        case 3: {
            GXColor c = {0, 0, 0, 255};
#ifdef TTYD_BACKEND_AURORA
            if (portRemakeTitleCurtainTake()) {
                /* the remake's title brought the centre curtain down: it goes up on the files */
                portRemakeCenterCurtainDrawn(1); /* (which model draws it: asked once it is up, case 4) */
                fadeEntry(FADE_CURTAIN_CENTER_A1, 0, c);
                portRemakeTitleCurtainSet(0);
                sRemakeCurtainUp = 1;
                seq->state++;
                break;
            }
#endif
            fadeEntry(FADE_CURTAIN_SIDES_A2, 0, c);
            seq->state++;
            break;
        }
        case 4:
#ifdef TTYD_BACKEND_AURORA
            if (sRemakeCurtainUp && fadeIsFinish()) {
                /* (then its border up and away, off the files' tabs: the remake's model's A_2. The GameCube's
                   curtain, drawn in its place whenever the remake's isn't (Remake menus on with Remake characters
                   off or its Characters piece off; the model not there), has an A_2 that brings the whole curtain
                   down again: the files stayed hidden behind it, the menu taking buttons blind (0.6.0, EU,
                   Android). Its rise is all there is to it: left up. And only while the rise is the last fade: a
                   file picked during it has closed the curtain since, and lifting a border then would open it) */
                const int drawn = portRemakeCenterCurtainDrawn(0);
                FadeWork* fw = portFadeWork();
                sRemakeCurtainUp = 0;
                if (fw == NULL || fw->lastEntryId != 1 || fw->entries[1].type != FADE_CURTAIN_CENTER_A1) {
                    printf("[curtain] file select: the curtain's rise was replaced before it ended: no border lift\n");
                } else if (drawn == 1) {
                    fadeEntry(FADE_CURTAIN_CENTER_A2, 0, (GXColor){0, 0, 0, 255});
                    printf("[curtain] file select: the remake's curtain up, its border lifted\n");
                } else {
                    printf("[curtain] file select: the GameCube's curtain up (%s), left up\n",
                           drawn == 0 ? "the remake's model not drawn" : "not drawn");
                }
                fflush(stdout);
            }
#endif
            loadMain(seq);
            break;
    }
}

/** Starts loading the file menu's texture file (name.tpl, per language in US and PAL); TRUE once it is loaded. */
static inline BOOL loadStart(void) {
#if VERSION >= VERSION_US
    const char* lang[] = {"jp", "us", "ge", "fr", "sp", "it"};
    if (fileAsyncf(4, NULL, "%s/w/%s/name.tpl", getMarioStDvdRoot(), lang[gp->language]) != NULL) {
        wp->file = fileAllocf(4, "%s/w/%s/name.tpl", getMarioStDvdRoot(), lang[gp->language]);
#elif VERSION <= VERSION_DEMO_JP
    if (fileAsyncf(4, NULL, "%s/window/jp/name.tpl", getMarioStDvdRoot()) != NULL) {
        wp->file = fileAllocf(4, "%s/window/jp/name.tpl", getMarioStDvdRoot());
#else
    if (fileAsyncf(4, NULL, "%s/w/jp/name.tpl", getMarioStDvdRoot()) != NULL) {
        wp->file = fileAllocf(4, "%s/w/jp/name.tpl", getMarioStDvdRoot());
#endif
        return TRUE;
    }
    return FALSE;
}

#ifdef TARGET_PC
#include "port/gameplus.h"
#include "port/open_world.h"
#include "port/brothers.h"
#include "port/tips.h"

/* Start in Rogueport on Offer (port/include/port/gameplus.h): {A} on the selected new file asks its way in,
 * in a small window over the menu (new_file_pick_pc.c); the file's panel keeps the original New Game. On
 * Always, {A} starts in Rogueport as before, with no question. */
static int loadNewFileAsks(void) {
    return wp->state == 1 && wp->slot < 4 && portQuickStartOffered() && !portQuickStartDefault() &&
           (SLOTFLAGS(wp->slot) & (CARD_SAVE_FLAG_EMPTY | CARD_SAVE_FLAG_CORRUPT)) == CARD_SAVE_FLAG_EMPTY;
}

/* the menu's own "New Game" (as loadDraw shows it on an empty file), the window's title */
static const char* loadNewGameName(void) {
#if VERSION >= VERSION_US
    if ((u32)gp->language != 0) {
        return msgSearch("msg_mcard_new_game");
    }
#endif
    return "ニューゲーム";
}
#endif

/** New game: reset the story state and the party and set the fades into the prologue map */
static inline void loadNewGameSetup(void) {
    stg0_00_init();
    gp->saveSlot = wp->slot;
    marioPartyKill();
#ifdef TARGET_PC
    portBrothersReset(); /* Brothers mode: this file's Luigi, full (port/include/port/brothers.h) */
#endif
    {
        MarioWork* m = marioGetPtr();
        m->prevPartyMemberId[0] = 0;
        m->prevPartyMemberId[1] = 0;
    }
    gp->areaFadeInType = FADE_NONE;
    gp->areaFadeOutType = FADE_CURTAIN_SIDES_A2_3D;
    swInit();
    swByteSet(GSW_STORY_PROGRESS, STORY_STG0_00_PROLOGUE);
#ifdef TARGET_PC
    portNewGamePlus(); // Enhancements: what the new file keeps from another (port/include/port/gameplus.h)
    portOpenNewFile(); // the randomizer's open world: the new file stamped (port/include/port/open_world.h)
#endif
}

#ifdef TARGET_PC
BOOL portFadeMenuShown(void); /* fadedrv.c: the menu shows (the opening curtain at least half open) */
/**
 * The mouse in the menu: the panel under the pointer gets the cursor (the four files are 260 x 130 about
 * their win_dt point, the buttons a bar 36 high from where the cursor points at them), the sound or rumble
 * option under it is reached a step of the stick at a time; a click on the cursor's choice is A.
 * The cursor-ready states only; the copy's destination skips the source file.
 */
static void loadMouse(u32* trg, u32* dir) {
    const WinDt* dt;
    s32 n;
    s32 skip = -1;
    s32 i;
    s32 cur;
    s32 rows;
    f32 top;
    f32 gx;
    f32 gy;
    f32 halfW;
    static s32 sTarget = -1; /* the option row being stepped to */
    const int kind = portMenuPoint(&gx, &gy);

    if (wp->state != 0x64 && wp->state != 0xc8) {
        sTarget = -1;
    }
    if (cardIsExec() || !portFadeMenuShown() || (kind == 0 && sTarget < 0) || portCoopCopyOfferUp() ||
        portNewFilePickUp() || LOAD_BACKUPS_UP() || LOAD_ADVENTURE_UP()) {
        return; /* (the co-op copy's offer up: its own rows take the pointer; Adventure setup's tiles theirs) */
    }
    switch (wp->state) {
        case 1:
            dt = win_dt;
            n = 9;
            break;
        case 0x28:
        case 0x32:
            dt = win_dt2;
            n = 7;
            break;
        case 0x33:
            dt = win_dt3;
            n = 4;
            skip = wp->copySrc;
            break;
        case 0x64:
        case 0xc8:
            /* the option rows, 50 apart, the cursor at their left */
            cur = wp->state == 0x64 ? wp->soundCursor : wp->rumbleCursor;
            rows = wp->state == 0x64 ? 3 : 2;
            top = wp->state == 0x64 ? 54.0f : 34.0f;
            for (i = 0; kind != 0 && i < rows; i++) {
                if (gx >= -90.0f && gx <= 200.0f && gy <= top - 50.0f * i + 25.0f && gy > top - 50.0f * i - 25.0f) {
                    if (i == cur && sTarget < 0 && kind == 1) {
                        *trg |= PAD_BUTTON_A;
                    }
                    sTarget = i;
                    break;
                }
            }
            if (sTarget == cur) {
                sTarget = -1;
            } else if (sTarget >= 0) {
                *dir |= sTarget < cur ? DEMO_STICK_UP : DEMO_STICK_DOWN;
            }
            return;
        default:
            return;
    }
    for (i = 0; i < n; i++) {
        if (i == skip) {
            continue;
        }
        if (i < 4) {
            if (gx >= dt[i].x - 130.0f && gx <= dt[i].x + 130.0f && gy <= dt[i].y + 68.0f && gy >= dt[i].y - 62.0f) {
                break;
            }
        } else {
            halfW = -dt[i].ofsX + 5.0f;
            if (gx >= dt[i].x - halfW && gx <= dt[i].x + halfW && gy <= dt[i].y + 18.0f && gy >= dt[i].y - 18.0f) {
                break;
            }
        }
    }
    if (i >= n) {
        return;
    }
    if (i == wp->slot) {
        *trg |= kind == 1 ? PAD_BUTTON_A : 0;
    } else {
        wp->slot = i;
        SFX(i < 4 ? 9 : 5);
    }
}
#endif

/**
 * File menu state machine: moves the cursor between the four save slots and the copy, delete, back,
 * sound and rumble buttons, starts a new game (name entry, then the prologue on aaa_00) or continues a file,
 * and runs the copy, delete, sound mode and rumble sub-menus. Queues loadDraw. The demos return FALSE.
 */
#if VERSION <= VERSION_DEMO_JP
static BOOL loadMain(SequenceWork* seq) {
#else
/** Later versions: the same menu with no return value. */
static void loadMain(SequenceWork* seq) {
#endif
    u32 trg;
    u32 dir;
    s32 code;
    s32 prev;
    s32 i;
    s32 sound;
    u16 flags;

#ifdef TARGET_PC
    portMenuMark(1); /* the file select: B backs out on every controller (port/include/port/menu_buttons.h) */
#endif
    trg = keyGetButtonTrg(0);
    keyGetButtonRep(0);
    dir = keyGetDirRep(0);
    code = cardGetCode();
#ifdef TARGET_PC
    if (cardIsExec() || !portFadeMenuShown()) { /* (the menu shows, the curtain over it at least half open) */
#else
    if (cardIsExec() || !fadeIsFinish()) {
#endif
        trg = 0;
        dir = 0;
    }
    if (wp->cardCode != code) {
        trg = 0;
        dir = 0;
    }
    wp->cardCode = code;
#ifdef TARGET_PC
    if (trg == 0 && dir == 0) {
        loadMouse(&trg, &dir); /* the mouse in the menu (port/src/common/menu_tap_pc.c) */
    }
#endif
    for (i = 0; i < 4; i++) {
        flags = SLOTFLAGS(i);
        if (!(flags & CARD_SAVE_FLAG_EMPTY) || (flags & CARD_SAVE_FLAG_CORRUPT)) {
            break;
        }
    }
    if (i < 4) {
        wp->flags &= ~LOAD_FLAG_NO_DELETE;
    } else {
        wp->flags |= LOAD_FLAG_NO_DELETE;
    }
    wp->flags &= ~LOAD_FLAG_NO_COPY;
    for (i = 0; i < 4; i++) {
        flags = SLOTFLAGS(i);
        if (!(flags & CARD_SAVE_FLAG_EMPTY) && !(flags & CARD_SAVE_FLAG_CORRUPT)) {
            break;
        }
    }
    if (i >= 4) {
        wp->flags |= LOAD_FLAG_NO_COPY;
    }

    switch (wp->state) {
        case 0:
            wp->state++;
        case 1:
            wp->msg = msgSearch("msg_savefile_select");
            prev = wp->slot;
#ifdef TARGET_PC
            portQuickStartPick(-1); /* (Start in Rogueport: picked again with each new file) */
            {
                int slot, rogueport;
                if (portBootTakeNew(&slot, &rogueport) && slot >= 0 && slot < 4 &&
                    (SLOTFLAGS(slot) & (CARD_SAVE_FLAG_EMPTY | CARD_SAVE_FLAG_CORRUPT)) == CARD_SAVE_FLAG_EMPTY) {
                    wp->slot = slot;
                    portQuickStartPick(rogueport);
                    sAutoNew = 1;
                    wp->state = 0x1e;
                    SFX(0x12);
                    break;
                }
            }
            if (portTogetherGuestOwed() == 2 && !portCoopCopyOfferUp()) {
                /* an online guest linked here: the host's pick is the title's no-save file, which the host's
                   world takes over (port/include/port/together.h): back to the title for it */
                SFX(0x13);
                wp->state = 0xa;
                break;
            }
            if (portCoopCopyOffer(trg, dir)) {
                break; /* a co-op guest's copy of the host's save, offered over the files (coop_copy_pc.c) */
            }
#ifdef TTYD_BACKEND_AURORA
            {
                /* Adventure setup, a new file's page over the files (port/include/port/adventure_setup.h): Begin
                   and Just play go on as {A} on the empty file did before the page */
                const int setup = portAdventureSetup(trg, dir);
                if (setup == 2) {
                    if (loadNewFileAsks()) {
                        portTipOffer(PORT_TIP_ROGUEPORT);
                        portNewFilePickOpen(loadNewGameName(), 0);
                        SFX(0x12);
                        break;
                    }
                    portQuickStartPick(portQuickStartDefault());
                    wp->state = 0x1e;
                    SFX(0x12);
                    break;
                }
                if (setup != 0) {
                    break; /* (up, or just closed with {B}: nothing else this frame) */
                }
            }
#endif
            {
                /* a new file's way in, asked in a window over the files (new_file_pick_pc.c) */
                const int way = portNewFilePick(trg, dir);
                if (way == 2 || way == 3) {
                    portQuickStartPick(way == 3);
                    wp->state = 0x1e;
                    SFX(0x12);
                    break;
                }
                if (way != 0) {
#ifdef TTYD_BACKEND_AURORA
                    if (way == 4) {
                        portAdventureSetupForget(); /* (backed out of: the file was not started after all) */
                    }
#endif
                    break; /* (up, or just closed with Back: nothing else this frame) */
                }
            }
#ifdef TTYD_BACKEND_AURORA
            if (portFileBackupsOffer(trg, dir, wp->slot)) {
                break; /* a file's backups, over the files (port/include/port/file_backups.h) */
            }
#endif
#endif
            if (dir & DEMO_STICK_UP) {
                wp->slot = win_dt[prev].next[0];
            } else if (dir & DEMO_STICK_DOWN) {
                wp->slot = win_dt[prev].next[1];
            } else if (dir & DEMO_STICK_LEFT) {
                wp->slot = win_dt[prev].next[2];
            } else if (dir & DEMO_STICK_RIGHT) {
                wp->slot = win_dt[prev].next[3];
            } else if (trg & PAD_BUTTON_A) {
                flags = SLOTFLAGS(wp->slot);
                switch (wp->slot) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                        if (flags & CARD_SAVE_FLAG_CORRUPT) {
                            SFX(0x13);
                        } else if (flags & CARD_SAVE_FLAG_EMPTY) {
#ifdef TTYD_BACKEND_AURORA
                            if (portAdventureSetupOpen(wp->slot)) {
                                SFX(0x12); /* (the new file's setup page first: adventure_setup.h) */
                                break;
                            }
#endif
#ifdef TARGET_PC
                            if (loadNewFileAsks()) {
                                /* Start in Rogueport on Offer: which way in, asked (port/include/port/gameplus.h) */
                                portTipOffer(PORT_TIP_ROGUEPORT); /* (the window says what it gives: seen) */
                                portNewFilePickOpen(loadNewGameName(), 0);
                                SFX(0x12);
                                break;
                            }
                            portQuickStartPick(portQuickStartDefault()); /* (Always: {A} starts in Rogueport) */
#endif
                            wp->state = 0x1e;
                            SFX(0x12);
                        } else {
                            wp->state = 0x14;
                            SFX(0x12);
                        }
                        break;
                    case 4:
                        if (!(wp->flags & LOAD_FLAG_NO_DELETE)) {
                            for (i = 0; i < 4; i++) {
                                flags = SLOTFLAGS(i);
                                if (!(flags & CARD_SAVE_FLAG_EMPTY) || (flags & CARD_SAVE_FLAG_CORRUPT)) {
                                    break;
                                }
                            }
                            if (i < 4) {
                                SFX(0x12);
                                wp->slot = 0;
                                wp->state = 0x28;
                            } else {
                                SFX(0x13);
                            }
                        }
                        break;
                    case 5:
                        if (!(wp->flags & LOAD_FLAG_NO_COPY)) {
                            for (i = 0; i < 4; i++) {
                                flags = SLOTFLAGS(i);
                                if (!(flags & CARD_SAVE_FLAG_CORRUPT) && !(flags & CARD_SAVE_FLAG_EMPTY)) {
                                    break;
                                }
                            }
                            if (i < 4) {
                                SFX(0x12);
                                wp->slot = 0;
                                wp->state = 0x32;
                            } else {
                                SFX(0x13);
                            }
                        }
                        break;
                    case 6:
                        SFX(0x13);
                        wp->state = 0xa;
                        break;
                    case 7:
                        SFX(0x12);
#if VERSION >= VERSION_JP
                        psndBGMOff(PSND_FADE_DIP_TO(10));
#endif
                        wp->state = 0x64;
                        break;
                    case 8:
                        SFX(0x12);
                        wp->state = 0xc8;
                        break;
                }
            } else if (trg & PAD_BUTTON_B) {
                SFX(0x13);
                wp->state = 0xa;
            }
            if (prev != wp->slot) {
                if (wp->slot < 4) {
                    SFX(9);
                } else {
                    SFX(5);
                }
            }
            wp->tx = win_dt[wp->slot].x + win_dt[wp->slot].ofsX;
            wp->ty = win_dt[wp->slot].y + win_dt[wp->slot].ofsY;
            break;
        case 0xa:
            fadeEntry(FADE_CURTAIN_SIDES_A1, 0, (GXColor){0, 0, 0, 255});
            wp->state++;
            break;
        case 0xb:
            if (fadeIsFinish()) {
                seqSetSeq(SEQ_TITLE, NULL, NULL);
            }
            break;
        case 0x14:
            wp->flags |= LOAD_FLAG_EVENT_RUNNING;
            wp->evt = evtEntryType(evt_memcard_start, 0, 0, 0);
            wp->evt->lwData[0] = wp->slot;
            wp->state++;
            break;
        case 0x15:
            if (!evtCheckID(wp->evt->eventId)) {
                wp->flags &= ~LOAD_FLAG_EVENT_RUNNING;
                if (evtGetValue(NULL, (s32)0xFD050F80) == 1) {
                    wp->state++;
                } else {
                    wp->state = 1;
                }
            }
            break;
        case 0x16:
            fadeEntry(FADE_CURTAIN_SIDES_A1, 0, (GXColor){0, 0, 0, 255});
#if VERSION <= VERSION_DEMO_JP
            psndBGMOff_f_d(PSND_FADE_OUT, 3000, 0);
#else
            psndBGMOff_f_d(PSND_FADE_OUT, 2000, 0);
#endif
            wp->state++;
            break;
        case 0x17:
            if (fadeIsFinish()) {
                wp->flags |= LOAD_FLAG_EVENT_RUNNING;
                wp->evt = evtEntryType(evt_continue, 0, 0, 0);
                wp->state++;
            }
            break;
        case 0x18:
            if (!evtCheckID(wp->evt->eventId)) {
                wp->flags &= ~LOAD_FLAG_EVENT_RUNNING;
                continueGame();
            }
            break;
        case 0x1e:
            fadeEntry(FADE_CURTAIN_SIDES_A1, 0, (GXColor){0, 0, 0, 255});
            wp->state++;
            break;
        case 0x1f:
#ifdef TTYD_BACKEND_AURORA
            portAdventureSetup(0, 0); /* (Adventure setup's page, begun from: fading out under the curtain) */
#endif
            if (fadeIsFinish()) {
                wp->state++;
            }
            break;
        case 0x20:
#if defined(TARGET_PC) && VERSION > VERSION_DEMO_JP
            if (sAutoNew) { /* (the name the game offers, no name entry: as 0x22 with it typed) */
                sAutoNew = 0;
                strcpy((char*)gp->playerName, VERSION == VERSION_JP ? "\x83\x7D\x83\x8A\x83\x49" : "Mario");
                gp->lastSlot = wp->slot;
                psndBGMOff_f_d(PSND_FADE_OUT, 3000, 0);
                loadNewGameSetup();
                gp->saveSlot = wp->slot;
#if VERSION >= VERSION_US
                wp->evt = evtEntryType(evt_memcard_save_wrapper, 0, 0, 0);
#else
                wp->evt = evtEntryType(evt_memcard_save, 0, 0, 0);
#endif
                wp->evt->lwData[0] = 0x17;
                wp->state = 0x23;
                break;
            }
#endif
            if (nameEntPrepare()) {
                nameEntOn(0);
                fadeEntry(FADE_CURTAIN_SIDES_A2, 0, (GXColor){0, 0, 0, 255});
                wp->state++;
            }
            break;
        case 0x21:
            if (fadeIsFinish() && !nameEntWait()) {
                fadeEntry(FADE_CURTAIN_SIDES_A1_3D, 0, (GXColor){0, 0, 0, 255});
                if (!nameEntIsCancel()) {
                    psndBGMOff_f_d(PSND_FADE_OUT, 3000, 0);
                }
                wp->state++;
            }
            break;
        case 0x22:
            if (fadeIsFinish()) {
                nameEntOff();
                if (nameEntIsCancel()) {
                    fadeEntry(FADE_CURTAIN_SIDES_A2, 0, (GXColor){0, 0, 0, 255});
                    wp->state = 1;
#ifdef TTYD_BACKEND_AURORA
                    portAdventureSetupForget(); /* (the name entry backed out of: no file was started) */
#endif
                } else {
                    strcpy((char*)gp->playerName, nameEntGetName());
                    gp->lastSlot = wp->slot;
#if VERSION <= VERSION_DEMO_JP
                    if (code == 0) {
                        gp->saveSlot = wp->slot;
                        wp->evt = evtEntryType(evt_memcard_save, 0, 0, 0);
                        wp->evt->lwData[0] = 0x17;
                        wp->state++;
                    } else {
                        // demo: the new-game setup runs once the name is in, or after the first save
                        loadNewGameSetup();
                        seqSetSeq(SEQ_MAP_CHANGE, "aaa_00", "prologue");
                    }
#else
                    loadNewGameSetup();
                    if (code == 0) {
                        gp->saveSlot = wp->slot;
#if VERSION >= VERSION_US
                        wp->evt = evtEntryType(evt_memcard_save_wrapper, 0, 0, 0);
#else
                        wp->evt = evtEntryType(evt_memcard_save, 0, 0, 0);
#endif
                        wp->evt->lwData[0] = 0x17;
                        wp->state++;
                    } else {
                        seqSetSeq(SEQ_MAP_CHANGE, "aaa_00", "prologue");
                    }
#endif
                }
            }
            break;
        case 0x23:
            if (!evtCheckID(wp->evt->eventId)) {
#if VERSION <= VERSION_DEMO_JP
                loadNewGameSetup();
#endif
                seqSetSeq(SEQ_MAP_CHANGE, "aaa_00", "prologue");
            }
            break;
        case 0x28:
            wp->msg = msgSearch("msg_savefile_delete_select");
            prev = wp->slot;
            if (dir & DEMO_STICK_UP) {
                wp->slot = win_dt2[prev].next[0];
            } else if (dir & DEMO_STICK_DOWN) {
                wp->slot = win_dt2[prev].next[1];
            } else if (dir & DEMO_STICK_LEFT) {
                wp->slot = win_dt2[prev].next[2];
            } else if (dir & DEMO_STICK_RIGHT) {
                wp->slot = win_dt2[prev].next[3];
            } else if (trg & PAD_BUTTON_A) {
                if (prev < 4) {
                    flags = SLOTFLAGS(wp->slot);
                    if ((flags & CARD_SAVE_FLAG_CORRUPT) || !(flags & CARD_SAVE_FLAG_EMPTY)) {
                        SFX(0x12);
                        wp->state++;
                    } else {
                        SFX(0x13);
                    }
                } else {
                    wp->slot = 4;
                    wp->state = 1;
                    SFX(0x13);
                }
            } else if (trg & PAD_BUTTON_B) {
                wp->slot = 4;
                wp->state = 1;
                SFX(0x13);
            }
            if (prev != wp->slot && wp->slot < 4) {
                SFX(9);
            }
            wp->tx = win_dt2[wp->slot].x + win_dt2[wp->slot].ofsX;
            wp->ty = win_dt2[wp->slot].y + win_dt2[wp->slot].ofsY;
            break;
        case 0x29:
            wp->flags |= LOAD_FLAG_EVENT_RUNNING;
            wp->evt = evtEntryType(evt_memcard_delete, 0, 0, 0);
            wp->evt->lwData[0] = wp->slot;
            wp->state++;
            break;
        case 0x2a:
            if (!evtCheckID(wp->evt->eventId)) {
#if VERSION <= VERSION_DEMO_JP
                wp->flags &= ~LOAD_FLAG_EVENT_RUNNING;
                wp->slot = 4;
                wp->state = 1;
#else
                if (evtGetValue(NULL, (s32)0xFAA2B580) == 0) {
                    wp->flags &= ~LOAD_FLAG_EVENT_RUNNING;
                    wp->slot = 4;
                    wp->state = 1;
                } else {
                    wp->flags |= LOAD_FLAG_RESTORE_WINDOW;
                    seq->state = 1;
                    return;
                }
#endif
            }
            break;
        case 0x32:
            wp->msg = msgSearch("msg_savefile_copy_select");
            prev = wp->slot;
            if (dir & DEMO_STICK_UP) {
                wp->slot = win_dt2[prev].next[0];
            } else if (dir & DEMO_STICK_DOWN) {
                wp->slot = win_dt2[prev].next[1];
            } else if (dir & DEMO_STICK_LEFT) {
                wp->slot = win_dt2[prev].next[2];
            } else if (dir & DEMO_STICK_RIGHT) {
                wp->slot = win_dt2[prev].next[3];
            } else if (trg & PAD_BUTTON_A) {
                if (prev < 4) {
                    flags = SLOTFLAGS(wp->slot);
                    if (!(flags & CARD_SAVE_FLAG_CORRUPT) && !(flags & CARD_SAVE_FLAG_EMPTY)) {
                        wp->state = 0x33;
                        wp->copySrc = wp->slot;
                        wp->copyDst = (wp->copySrc + 1) % 4;
                        wp->slot = wp->copyDst;
                        SFX(0x12);
                    }
                } else {
                    wp->slot = 5;
                    wp->state = 1;
                    SFX(0x13);
                }
            } else if (trg & PAD_BUTTON_B) {
                wp->slot = 5;
                wp->state = 1;
                SFX(0x13);
            }
            if (prev != wp->slot && wp->slot < 4) {
                SFX(9);
            }
            wp->tx = win_dt2[wp->slot].x + win_dt2[wp->slot].ofsX;
            wp->ty = win_dt2[wp->slot].y + win_dt2[wp->slot].ofsY;
            break;
        case 0x33:
            wp->msg = msgSearch("msg_savefile_copy_point");
            prev = wp->slot;
            if (dir & DEMO_STICK_UP) {
                do {
                    wp->slot = win_dt3[wp->slot].next[0];
                } while (wp->slot == wp->copySrc);
            } else if (dir & DEMO_STICK_DOWN) {
                do {
                    wp->slot = win_dt3[wp->slot].next[1];
                } while (wp->slot == wp->copySrc);
            } else if (dir & DEMO_STICK_LEFT) {
                do {
                    wp->slot = win_dt3[wp->slot].next[2];
                } while (wp->slot == wp->copySrc);
            } else if (dir & DEMO_STICK_RIGHT) {
                do {
                    wp->slot = win_dt3[wp->slot].next[3];
                } while (wp->slot == wp->copySrc);
            } else if (trg & PAD_BUTTON_A) {
                wp->state = 0x34;
                wp->copyDst = wp->slot;
                SFX(0x12);
            } else if (trg & PAD_BUTTON_B) {
                wp->slot = wp->copySrc;
                wp->state = 0x32;
                SFX(0x13);
            }
            if (prev != wp->slot && wp->slot < 4) {
                SFX(9);
            }
            wp->copyDst = wp->slot;
            wp->tx = win_dt2[wp->slot].x + win_dt2[wp->slot].ofsX;
            wp->ty = win_dt2[wp->slot].y + win_dt2[wp->slot].ofsY;
            break;
        case 0x34:
            wp->flags |= LOAD_FLAG_EVENT_RUNNING;
            wp->evt = evtEntryType(evt_memcard_copy, 0, 0, 0);
            wp->evt->lwData[0] = wp->copySrc;
            wp->evt->lwData[1] = wp->copyDst;
            wp->state++;
            break;
        case 0x35:
            if (!evtCheckID(wp->evt->eventId)) {
#if VERSION <= VERSION_DEMO_JP
                wp->flags &= ~LOAD_FLAG_EVENT_RUNNING;
                wp->slot = 5;
                wp->state = 1;
#else
                if (evtGetValue(NULL, (s32)0xFAA2B580) == 0) {
                    wp->flags &= ~LOAD_FLAG_EVENT_RUNNING;
                    wp->slot = 5;
                    wp->state = 1;
                } else {
                    wp->flags |= LOAD_FLAG_RESTORE_WINDOW;
                    seq->state = 1;
                    return;
                }
#endif
            }
            break;
        case 0x64:
#if VERSION <= VERSION_DEMO_JP
            wp->flags |= LOAD_FLAG_OPTION_MENU;
            if (dir & DEMO_STICK_UP) {
                wp->soundCursor--;
                SFX(5);
            } else if (dir & DEMO_STICK_DOWN) {
                wp->soundCursor++;
                SFX(5);
            } else if (trg & PAD_BUTTON_A) {
                switch (wp->soundCursor) {
                    case 0:
                        OSSetSoundMode(0);
                        SoundSetOutputMode(0);
                        gp->soundMode = 0;
                        break;
                    case 1:
                        OSSetSoundMode(1);
                        SoundSetOutputMode(1);
                        gp->soundMode = 0;
                        break;
                    case 2:
                        OSSetSoundMode(1);
                        SoundSetOutputMode(2);
                        gp->soundMode = 1;
                        break;
                }
                SFX(0x12);
                wp->soundSetting = wp->soundCursor;
                wp->flags &= ~LOAD_FLAG_OPTION_MENU;
                wp->state = 1;
            } else if (trg & PAD_BUTTON_B) {
                SFX(0x13);
                wp->soundCursor = wp->soundSetting;
                wp->flags &= ~LOAD_FLAG_OPTION_MENU;
                wp->state = 1;
            }
            if (wp->soundCursor >= 3) {
                wp->soundCursor = 0;
            }
            if (wp->soundCursor < 0) {
                wp->soundCursor = 2;
            }
            wp->tx = -74.0f;
            wp->ty = 4.0f + (50.0f - 50.0f * wp->soundCursor);
            break;
#else
            wp->flags |= LOAD_FLAG_OPTION_MENU;
            sound = wp->soundCursor;
            if (dir & DEMO_STICK_UP) {
                wp->soundCursor = wp->soundCursor - 1;
                SFX(5);
            } else if (dir & DEMO_STICK_DOWN) {
                wp->soundCursor = wp->soundCursor + 1;
                SFX(5);
            } else if (trg & PAD_BUTTON_A) {
                switch (sound) {
                    case 0:
                        OSSetSoundMode(0);
                        gp->soundMode = 0;
                        break;
                    case 1:
                        OSSetSoundMode(1);
                        gp->soundMode = 0;
                        break;
                    case 2:
                        OSSetSoundMode(1);
                        gp->soundMode = 1;
                        break;
                }
                if (OSGetSoundMode() == 0) {
                    SoundSetOutputMode(0);
                } else {
                    SoundSetOutputMode(1);
                }
                SFX(0x12);
                psndBGMOn(PSND_FADE_RESUME | PSND_FADE_UNDIP, NULL);
                psndENVOff(PSND_FADE_OUT);
                wp->soundSetting = wp->soundCursor;
                wp->flags &= ~LOAD_FLAG_OPTION_MENU;
                wp->state = 1;
                break;
            } else if (trg & PAD_BUTTON_B) {
                SFX(0x13);
                psndBGMOn(PSND_FADE_RESUME | PSND_FADE_UNDIP, NULL);
                psndENVOff(PSND_FADE_OUT);
                wp->soundCursor = wp->soundSetting;
                if (OSGetSoundMode() == 0) {
                    SoundSetOutputMode(0);
                } else {
                    SoundSetOutputMode(1);
                }
                wp->flags &= ~LOAD_FLAG_OPTION_MENU;
                wp->state = 1;
                break;
            }
            if (wp->soundCursor >= 3) {
                wp->soundCursor = 0;
            }
            if (wp->soundCursor < 0) {
                wp->soundCursor = 2;
            }
            if (wp->soundCursor != sound) {
                switch (wp->soundCursor) {
                    case 0:
                        SoundSetOutputMode(0);
                        break;
                    case 1:
                        SoundSetOutputMode(1);
                        break;
                    case 2:
                        SoundSetOutputMode(2);
                        break;
                }
                psndENVOn(PSND_FADE_RESTART | PSND_FADE_IN, (const char*)0x75);
            }
            wp->tx = -74.0f;
            wp->ty = 4.0f + (50.0f - 50.0f * wp->soundCursor);
            break;
#endif
        case 0xc8:
            wp->flags |= LOAD_FLAG_OPTION_MENU;
            if (dir & DEMO_STICK_UP) {
                wp->rumbleCursor--;
                SFX(5);
            } else if (dir & DEMO_STICK_DOWN) {
                wp->rumbleCursor++;
                SFX(5);
            } else if (trg & PAD_BUTTON_A) {
                gp->rumbleEnabled = wp->rumbleCursor == 0;
                SFX(0x12);
                wp->rumbleSetting = wp->rumbleCursor;
                wp->flags &= ~LOAD_FLAG_OPTION_MENU;
                wp->state = 1;
                if (gp->rumbleEnabled) {
                    evtEntryType(evt_shake, 0, 0, 0);
                }
            } else if (trg & PAD_BUTTON_B) {
                SFX(0x13);
                wp->rumbleCursor = wp->rumbleSetting;
                wp->flags &= ~LOAD_FLAG_OPTION_MENU;
                wp->state = 1;
            }
            if (wp->rumbleCursor >= 2) {
                wp->rumbleCursor = 0;
            }
            if (wp->rumbleCursor < 0) {
                wp->rumbleCursor = 1;
            }
            wp->tx = -74.0f;
            wp->ty = 4.0f + (30.0f - 50.0f * wp->rumbleCursor);
            break;
    }
    wp->x += (wp->tx - wp->x) / 4.0f;
    wp->y += (wp->ty - wp->y) / 4.0f;
    {
        f32 s = 2.0f * (f32)sin(gp->retraceCount / 8.0f);
        wp->x += __fabsf(s);
    }
#if VERSION <= VERSION_DEMO_JP
    dispEntry(CAMERA_2D, 1000.0f, 0, loadDraw, NULL);
    return FALSE;
#else
    dispEntry(CAMERA_3D, 1000.0f, 0, loadDraw, NULL);
#endif
}

/** Draws the texture id from name.tpl stretched over the rectangle (x0, y0)-(x1, y1). */
static inline void loadDrawBg(u32 id, f32 x0, f32 y0, f32 x1, f32 y1) {
    GXTexObj obj;
    Mtx m;
    f64 w;
    f64 h;

    TEXGetGXTexObjFromPalette(*wp->file->data, &obj, id);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    h = __fabs(y0 - y1);
    w = __fabs(x1 - x0);
    PSMTXScale(m, (f32)w / GXGetTexObjWidth(&obj), (f32)h / GXGetTexObjHeight(&obj), 1.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

#ifdef TARGET_PC
/* loadDrawBg for a texture that repeats sideways, drawn wider than at 4:3:
 * its u starts where it would at x = xu, so the repeats stay where they were */
static void loadDrawBgWide(u32 id, f32 x0, f32 y0, f32 x1, f32 y1, f32 xu) {
    GXTexObj obj;
    Mtx m;
    Mtx t;
    f32 w;
    f32 h;
    f32 tw;

    TEXGetGXTexObjFromPalette(*wp->file->data, &obj, id);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXInitTexObjWrapMode(&obj, GX_REPEAT, GXGetTexObjWrapT(&obj));
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    h = fabsf(y0 - y1);
    w = fabsf(x1 - x0);
    tw = (f32)GXGetTexObjWidth(&obj);
    PSMTXScale(m, w / tw, h / (f32)GXGetTexObjHeight(&obj), 1.0f);
    PSMTXTrans(t, (x0 - xu) / tw, 0.0f, 0.0f);
    PSMTXConcat(t, m, m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}
#endif

/**
 * Draws the file menu: the four save slot windows (name, level, play time, crystal star icons;
 * new or corrupted file messages), the copy/delete/back buttons, the sound and rumble options,
 * the prompt message and the wobbling cursor (hidden while a card script runs).
 */
static void loadDraw(CameraId camera, void* param) {
    CameraEntry* cam = camGetPtr(CAMERA_2D);
    GXColor white = {255, 255, 255, 255};
    GXColor gray = {160, 160, 160, 255};
    GXColor dark = {128, 128, 128, 128};
#if VERSION >= VERSION_JP
    f32 vp[6];
    f32 proj[7];
    CameraEntry saved;
#endif
    char buf[0x20];
#if VERSION >= VERSION_JP
    char buf2[0x100];
#endif
    Mtx m;
    Mtx s;
#if VERSION >= VERSION_JP
    f32 x;
#endif
    f32 y;
    f32 w;
    u64 sec;
    WinDt* win1;
    s32 i;
    s32 j;
    s32 k;
#ifdef TTYD_BACKEND_AURORA
    int remake;
    f32 slotFaces = 0.0f; /* (SLOT_TX, SLOT_TW) */
#endif

    if (wp->state >= 0x20 && wp->state < 0x28) {
        return;
    }
#ifdef TTYD_BACKEND_AURORA
    remake = portRemakeSlotsOn();
#endif
#if VERSION >= VERSION_JP
    GXGetViewportv(vp);
    GXGetProjectionv(proj);
    GXSetProjection(cam->projection, cam->projType);
    saved = *camGetCurPtr();
    *camGetCurPtr() = *cam;
#endif
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){255, 255, 255, 255});
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    // FAKE: win1 reused as a cam alias before its win_dt web, so the win_dt web becomes a lifetime-split temp
    // (addi straight into win1's register, loop 1 iterates a copy) as in the target
    win1 = (WinDt*)cam;
    GXLoadPosMtxImm(((CameraEntry*)win1)->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
#ifdef TARGET_PC
    /* widescreen: the curtain's pleats repeat sideways, so the backdrop spans
     * the widened frame (include/wide_x.h): its edge strips at the frame's
     * edges, the pleats between, in step with the 4:3 ones */
    if (WIDE_X(304.0f) > 305.0f) {
        const f32 e = WIDE_X(304.0f);
        loadDrawBg(0x35, -e, 240.0f, 32.0f - e, -240.0f);
        loadDrawBgWide(0x34, 32.0f - e, 240.0f, e - 32.0f, -240.0f, -272.0f);
        loadDrawBg(0x36, e - 32.0f, 240.0f, e, -240.0f);
    } else
#endif
    {
        loadDrawBg(0x35, -304.0f, 240.0f, -272.0f, -240.0f);
        loadDrawBg(0x34, -272.0f, 240.0f, 272.0f, -240.0f);
        loadDrawBg(0x36, 272.0f, 240.0f, 304.0f, -240.0f);
    }

    win1 = win_dt;
    for (i = 0; i < 9; i++) {
        GXColor col = gray;
        if (i == wp->slot) {
            col = white;
        }
#if VERSION <= VERSION_DEMO_JP
        if (wp->state == 0x29 && (i == wp->copySrc || i == wp->copyDst)) {
#else
        if (wp->state == 0x33 && (i == wp->copySrc || i == wp->copyDst)) {
#endif
            col = white;
        }
        if (i == 4 && (wp->flags & LOAD_FLAG_NO_DELETE)) {
            col = dark;
        }
        if (i == 5 && (wp->flags & LOAD_FLAG_NO_COPY)) {
            col = dark;
        }
        switch (win1[i].tex) {
            case 10:
            case 11:
            case 12:
            case 13: {
#ifdef TTYD_BACKEND_AURORA
                if (remake) { /* (the remake's card: paper and tab in one, in its slot's own colour) */
                    const unsigned char rgba[4] = {col.r, col.g, col.b, 0xFF};
                    portRemakeSlotDraw(i, win1[i].x, win1[i].y + REMAKE_SLOT_DY, REMAKE_SLOT_K, rgba, cam->view);
                    break;
                }
#endif
                col.a = 0xfe;
                winTexInit(*wp->file->data);
                winTexSet(0xe, (Vec){win1[i].x, win1[i].y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, col);
                winTexInit(*wp->file->data);
                winTexSet(win1[i].tex, (Vec){win1[i].x, 60.0f + win1[i].y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, col);
                break;
            }
            default: {
                winTexInit_x2(*wp->file->data);
                winTexSet_x2(win1[i].tex, win1[i].tex2, (Vec){win1[i].x, win1[i].y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, col);
                break;
            }
        }
    }

#ifdef TTYD_BACKEND_AURORA
    if (!(remake && portRemakeFileSelectPrompt(wp->msg))) /* (the remake's hanging window: its words drawn there) */
#endif
    {
    windowDispGX_Waku_col(0, (GXColor){255, 255, 255, 255}, -250.0f, 200.0f, 500.0f, 40.0f, 20.0f);
    FontDrawStart();
    {
        const char* msg = wp->msg;
#if VERSION <= VERSION_DEMO_JP
        FontDrawString(-FontGetMessageWidth(msg) / 2, 192.0f, msg);
#else
        FontDrawMessage(-FontGetMessageWidth(msg) / 2, 192, msg);
#endif
    }
    }

    for (i = 0; i < 4; i++, win1++) {
        CardSaveSlot* save = &cardGetFilePtr()->saves[i];
#if VERSION >= VERSION_US
        // US declares the slot fields in another order and reads them after the declarations (register order)
        u16 flags;
        OSTime time;
        u16 stars;
        s32 gsw0;
        char* name;
        s16 level;
        const char* str;
        s32 hours;
        s32 mins;
        flags = save->data.flags;
        level = save->data.pouch.level;
        time = save->data.global.retraceLocalTime;
        stars = save->data.pouch.starPowersObtained;
        gsw0 = save->data.global.gsw0;
        name = (char*)save->data.global.playerName;
#else
        u16 flags = save->data.flags;
        s16 level = save->data.pouch.level;
        OSTime time = save->data.global.retraceLocalTime;
        u16 stars = save->data.pouch.starPowersObtained;
        s32 gsw0 = save->data.global.gsw0;
#endif
#if VERSION <= VERSION_DEMO_JP
        // demo: the clamp compares the 64-bit hour count, and name is declared last (register order)
        const char* str;
        u64 hours;
        s32 mins;
        char* name = (char*)save->data.global.playerName;
#elif VERSION == VERSION_JP
        char* name = (char*)save->data.global.playerName;
        const char* str;
        s32 hours;
        s32 mins;
#endif

        FontDrawStart();
        FontDrawColor((GXColor){192, 192, 192, 255});
        if (i == wp->slot) {
            FontDrawColor((GXColor){255, 255, 255, 255});
        }
        FontDrawScale(0.6f);
        FontDrawEdge();
#if VERSION >= VERSION_US
        if ((u32)gp->language == 0) {
            str = "データ";
        } else {
            str = msgSearch("msg_mcard_file");
        }
        sprintf(buf, "%s%s", str, winZenkakuStr(i + 1));
#ifdef TARGET_PC
        if (portQol("save_file_details")) { /* a colour per slot (port/include/port/qol.h) */
            const unsigned c = portSaveSlotColour(i, i == wp->slot);
            FontDrawColor((GXColor){(u8)(c >> 16), (u8)(c >> 8), (u8)c, 255});
        }
#endif
#elif VERSION <= VERSION_DEMO_JP
        sprintf(buf, "データ%d", i + 1);
#else
    sprintf(buf, "データ%s", winZenkakuStr(i + 1));
#endif
#ifdef TTYD_BACKEND_AURORA
        if (remake) { /* (on the card's tab: Txt_SlotTitle, 0, 160) */
            FontDrawString(win1->x - 0.3f * FontGetMessageWidth(buf), REMAKE_SLOT_TOP(160.0f, 14.0f) + win1->y, buf);
        } else
#endif
        FontDrawString(win1->x - 100.0f, 84.0f + win1->y, buf);
        FontDrawEdgeOff();
        FontDrawScale(1.0f);
        FontDrawColor((GXColor){32, 32, 32, 255});
        if (i == wp->slot) {
            FontDrawColor((GXColor){0, 0, 0, 255});
        }
        if (flags & CARD_SAVE_FLAG_CORRUPT) {
#if VERSION >= VERSION_US
            if ((u32)gp->language == 0) {
                str = "こわれています";
            } else {
                str = msgSearch("msg_mcard_kowareteru");
            }
            w = FontGetMessageWidth(str);
            FontDrawStart();
            FontDrawMessage(win1->x - w / 2.0f, SLOT_Y(28.0f, REMAKE_SLOT_TIME) + win1->y, str);
            str = msgSearch("msg_mcard_kowaretitle");
            FontDrawString(win1->x - FontGetMessageWidth(str) / 2, SLOT_Y(70.0f, REMAKE_SLOT_LEVEL) + win1->y, str);
#else
            str = "こわれています";
            FontDrawString(win1->x - FontGetMessageWidth(str) / 2.0f, SLOT_Y(12.0f, REMAKE_SLOT_NULL) + win1->y, str);
#endif
        } else if (flags & CARD_SAVE_FLAG_EMPTY) {
#if VERSION >= VERSION_US
            if ((u32)gp->language == 0) {
                str = "ニューゲーム";
            } else {
                str = msgSearch("msg_mcard_new_game");
            }
#else
            str = "ニューゲーム";
#endif
            FontDrawString(win1->x - FontGetMessageWidth(str) / 2.0f, SLOT_Y(12.0f, REMAKE_SLOT_NULL) + win1->y, str);
        } else if (gsw0 == 0) {
#if VERSION >= VERSION_US
            if ((u32)gp->language == 0) {
                str = "はじめから";
            } else {
                str = msgSearch("msg_mcard_hajimekara");
            }
#else
            str = "はじめから";
#endif
            FontDrawString(win1->x - FontGetMessageWidth(str) / 2.0f, SLOT_Y(12.0f, REMAKE_SLOT_NULL) + win1->y, str);
            if (strlen(name) != 0) {
                FontDrawString(win1->x - FontGetMessageWidth(name) / 2, SLOT_Y(70.0f, REMAKE_SLOT_NAME) + win1->y, name);
            }
        } else {
#ifdef TTYD_BACKEND_AURORA
            slotFaces = 0.0f;
            if (remake) { /* the faces and the cleared medal on the card (SaveSlot's Icon_MAR, Icon_Party, Icon_Clear),
                             tinted as the card is; the words then go left of the faces */
                const u8 tint = (i == wp->slot || (wp->state == 0x33 && (i == wp->copySrc || i == wp->copyDst)))
                                    ? 255 : 160;
                const unsigned char rgba[4] = {tint, tint, tint, 0xFF};
                slotFaces = portRemakeFileSelectCard(win1->x, win1->y + REMAKE_SLOT_DY, REMAKE_SLOT_K, save, rgba);
                FontDrawStart();
                FontDrawColor(i == wp->slot ? (GXColor){0, 0, 0, 255} : (GXColor){32, 32, 32, 255});
            }
#endif
#if VERSION <= VERSION_DEMO_JP
            w = FontGetMessageWidth("\x82\x57\x82\x57");
            sec = OSTicksToSeconds(time);
            hours = (u64)sec / 3600;
            mins = ((u64)sec % 3600) / 60;
            if (hours > 99) {
                hours = 99;
            }
            FontDrawStringPitch(win1->x - 100.0f, 30.0f + win1->y, 18.0f, "レベル");
            FontDrawStringPitch(win1->x - 100.0f, win1->y, 18.0f, "プレイじかん");
            if (strlen(name) != 0) {
                FontDrawString(win1->x - FontGetMessageWidth(name) / 2, 70.0f + win1->y, name);
            }
            sprintf(buf, "%d", level);
            y = FontGetMessageWidth(buf);
            FontDrawString(60.0f + win1->x + (w - y), 30.0f + win1->y, buf);
            sprintf(buf, "%02d", (s32)hours);
            y = FontGetMessageWidth(buf);
            FontDrawString(10.0f + win1->x + (w - y), win1->y, buf);
            sprintf(buf, "%02d", mins);
            y = FontGetMessageWidth(buf);
            FontDrawString(60.0f + win1->x + (w - y), win1->y, buf);
            PSMTXTrans(m, 58.0f + win1->x, win1->y - 20.0f, 0.0f);
            iconDispGxCol(m, 4, ICON_201, (GXColor){0, 0, 0, 255});
            // FAKE: y read through a byte offset so the loop-invariant &win1->y becomes a hoisted @ temp (target pop order)
            for (k = 0; k < 7; k++) {
                if (stars & (1 << (k + 1))) {
                    PSMTXTrans(m, (win1->x - 106.0f) + k * 32, *(f32*)((u8*)win1 + offsetof(WinDt, y)) - 52.0f, 0.0f);
                    PSMTXScale(s, 0.7f, 0.7f, 0.7f);
                    PSMTXConcat(m, s, m);
                    iconDispGxCol(m, 4, (u16)stone_id[k], i == wp->slot ? white : gray);
                }
            }
#else
#if VERSION >= VERSION_US
            FontGetMessageWidth((u32)gp->language != 0 ? "88" : "\x82\x57\x82\x57");
#else
            FontGetMessageWidth("\x82\x57\x82\x57");
#endif
            sec = OSTicksToSeconds(time);
            if (sec > 359999) {
                hours = 99;
                mins = 59;
            } else {
                hours = (u64)sec / 3600;
                mins = ((u64)sec % 3600) / 60;
            }
            if (strlen(name) != 0) {
                FontDrawString(win1->x - FontGetMessageWidth(name) / 2, SLOT_Y(70.0f, REMAKE_SLOT_NAME) + win1->y, name);
            }
#if VERSION >= VERSION_US
            // US: localised labels; a play time wider than 200 is squeezed to fit
            sprintf(buf2, (u32)gp->language != 0 ? "%s %s" : "%s　%s", msgSearch("msg_menu_mario_level"), winZenkakuStr(level));
            FontDrawString(SLOT_TX(win1->x, FontGetMessageWidth(buf2)), SLOT_Y(30.0f, REMAKE_SLOT_LEVEL) + win1->y, buf2);
            sprintf(buf2, (u32)gp->language != 0 ? "%s " : "%s　", msgSearch("msg_menu_mario_num_playtime"));
            strcat(buf2, winZenkakuStrPad(hours, 2));
            strcat(buf2, " ");
            strcat(buf2, winZenkakuStrPad(mins, 2));
            w = FontGetMessageWidth(buf2);
            if (w > SLOT_TW) {
                FontDrawScaleVec((Vec){SLOT_TW / w, 1.0f, 1.0f});
                w = SLOT_TW;
            }
#ifdef TTYD_BACKEND_AURORA
            FontDrawString(SLOT_TX(win1->x, w), SLOT_Y(0.0f, REMAKE_SLOT_TIME) + win1->y, buf2);
#else
            FontDrawString(win1->x - w / 2.0f, win1->y, buf2);
#endif
            FontDrawScaleVec((Vec){1.0f, 1.0f, 1.0f});
            w = FontGetMessageWidth(buf2);
            sprintf(buf2, (u32)gp->language != 0 ? "%s " : "%s　", msgSearch("msg_menu_mario_num_playtime"));
            strcat(buf2, winZenkakuStrPad(hours, 2));
            x = FontGetMessageWidth(buf2);
            if (w > SLOT_TW) {
                x *= SLOT_TW / w;
                x += SLOT_TW8 / w;
                w = SLOT_TW;
            } else {
                x += 8.0f;
            }
            PSMTXTrans(m, x + SLOT_TX(win1->x, w), SLOT_Y(1.0f, REMAKE_SLOT_TIME + 1.0f) + (win1->y - 22.0f), 0.0f);
#else
            sprintf(buf2, "レベル　%s", winZenkakuStr(level));
            FontDrawString(SLOT_TX(win1->x, FontGetMessageWidth(buf2)), SLOT_Y(30.0f, REMAKE_SLOT_LEVEL) + win1->y, buf2);
            strcpy(buf2, "プレイじかん　");
            strcat(buf2, winZenkakuStrPad(hours, 2));
            strcat(buf2, " ");
            strcat(buf2, winZenkakuStrPad(mins, 2));
            w = FontGetMessageWidth(buf2);
#ifdef TTYD_BACKEND_AURORA
            FontDrawString(SLOT_TX(win1->x, w), SLOT_Y(0.0f, REMAKE_SLOT_TIME) + win1->y, buf2);
#else
            FontDrawString(win1->x - w / 2.0f, win1->y, buf2);
#endif
            strcpy(buf2, "プレイじかん　");
            strcat(buf2, winZenkakuStrPad(hours, 2));
            x = FontGetMessageWidth(buf2);
            PSMTXTrans(m, 8.0f + (x + SLOT_TX(win1->x, w)), SLOT_Y(1.0f, REMAKE_SLOT_TIME + 1.0f) + (win1->y - 22.0f), 0.0f);
#endif
            PSMTXScale(s, 1.5f, 1.5f, 1.5f);
            PSMTXConcat(m, s, m);
            iconDispGxCol(m, 0, ICON_201, (GXColor){0, 0, 0, 255});
            // FAKE: y read through a byte offset so the loop-invariant &win1->y becomes a hoisted @ temp (target pop order)
            for (k = 0; k < 7; k++) {
                if (stars & (1 << (k + 1))) {
                    PSMTXTrans(m, (win1->x - 106.0f) + k * 32, *(f32*)((u8*)win1 + offsetof(WinDt, y)) - 52.0f, 0.0f);
#ifdef TTYD_BACKEND_AURORA
                    if (remake) { /* in the card's sockets: StarStone_1-7, -288..288 step 96 on -72 (the icon's point
                                     12 under its middle) */
                        PSMTXTrans(m, win1->x + (-288.0f + 96.0f * k) * REMAKE_SLOT_K,
                                   win1->y + REMAKE_SLOT_DY - 72.0f * REMAKE_SLOT_K - 12.0f, 0.0f);
                    }
#endif
                    iconDispGxCol(m, 0, (u16)stone_id[k], i == wp->slot ? white : gray);
                }
            }
#ifdef TARGET_PC
            if (portQol("save_file_details")) { /* partner, date and the completion medal (port/include/port/qol.h) */
                char line[96];
                f32 lw;
                const int medal = portSaveFileLine(&save->data.global, gsw0, line, sizeof(line));
                FontDrawStart();
                FontDrawScale(0.55f);
                FontDrawEdge();
                FontDrawColor(i == wp->slot ? (GXColor){255, 255, 255, 255} : (GXColor){192, 192, 192, 255});
                lw = 0.55f * FontGetMessageWidth(line);
                FontDrawString(win1->x + 110.0f - lw, 84.0f + win1->y, line);
                if (medal) {
                    FontDrawColor((GXColor){255, 200, 40, 255});
                    FontDrawString(win1->x + 110.0f - lw - 0.55f * FontGetMessageWidth("* "), 84.0f + win1->y, "*");
                }
                FontDrawEdgeOff();
                FontDrawScale(1.0f);
            }
#endif
#endif
        }
#ifdef TTYD_BACKEND_AURORA
        /* what the file was started with (Adventure setup: port/include/port/adventure_setup.h), up to four small
           labels: between the play time and the Crystal Stars on the game's card, under the last line of the
           remake's; none for a file not started through the page */
        if (!(flags & (CARD_SAVE_FLAG_CORRUPT | CARD_SAVE_FLAG_EMPTY))) {
            if (remake) {
                portRemakeFileSelectChips(i, win1->x, win1->y + REMAKE_SLOT_DY, REMAKE_SLOT_K, i != wp->slot);
            } else {
                portAdventureChipsDraw(i, win1->x, win1->y - 25.0f, 228.0f, i != wp->slot);
            }
        }
#endif
    }

#ifdef TARGET_PC
    portInterpKeep(&wp->alpha, sizeof(wp->alpha)); /* the menu's mask fades in each draw: as it was after a frame drawn between the game's (Frame rate above 60, stereo 3D) */
    /* and the steps of the game frames left undrawn since the one drawn before (port/toggles.h portDrawFrames) */
    wp->alpha += (wp->flags & LOAD_FLAG_OPTION_MENU ? 0.05f : -0.05f) * (f32)(portDrawFrames() - 1);
#endif
    if (wp->flags & LOAD_FLAG_OPTION_MENU) {
        wp->alpha += 0.05f;
    } else {
        wp->alpha -= 0.05f;
    }
    if (wp->alpha < 0.0f) {
        wp->alpha = 0.0f;
    }
    if (wp->alpha > 1.0f) {
        wp->alpha = 1.0f;
    }
    nameMaskGX(wp->alpha);

    if (wp->state >= 100 && wp->state < 200) {
        winTexInit(*wp->file->data);
        winTexSet(0xf, (Vec){0.0f, 0.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){255, 255, 255, 255});
        winTexInit_x2(*wp->file->data);
        winTexSet_x2(0x13, 0x1f, (Vec){0.0f, 100.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){255, 255, 255, 255});
        for (i = 0; i < 3; i++) {
            if (i == wp->soundCursor) {
                winTexInit(*wp->file->data);
                winTexSet(0x33, (Vec){0.0f, 50 - i * 50, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0, 0, 0, 64});
                winTexInit_x2(*wp->file->data);
                winTexSet_x2(i + 0x15, 0x33, (Vec){-4.0f, 54 - i * 50, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){255, 255, 255, 255});
            } else {
                winTexInit_x2(*wp->file->data);
                winTexSet_x2(i + 0x15, 0x33, (Vec){0.0f, 50 - i * 50, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){255, 255, 255, 255});
            }
        }
    }

    if (wp->state >= 200 && wp->state < 300) {
        winTexInit(*wp->file->data);
        winTexSet(0xf, (Vec){0.0f, 0.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){255, 255, 255, 255});
        winTexInit_x2(*wp->file->data);
        winTexSet_x2(0x14, 0x1f, (Vec){0.0f, 100.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){255, 255, 255, 255});
        for (i = 0; i < 2; i++) {
            if (i == wp->rumbleCursor) {
                winTexInit(*wp->file->data);
                winTexSet(RUMBLE_SEL_TEX, (Vec){0.0f, 30 - i * 50, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0, 0, 0, 64});
                winTexInit_x2(*wp->file->data);
                winTexSet_x2(i + 0x18, RUMBLE_SEL_TEX, (Vec){-4.0f, 34 - i * 50, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){255, 255, 255, 255});
            } else {
                winTexInit_x2(*wp->file->data);
                winTexSet_x2(i + 0x18, RUMBLE_SEL_TEX, (Vec){0.0f, 30 - i * 50, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){255, 255, 255, 255});
            }
        }
    }

    if (wp->state == 0x33 && wp->copyDst < 4) {
        f32 angle[4][4] = {
            {0.0f, -90.0f, -180.0f, -135.0f},
            {90.0f, 0.0f, 135.0f, 180.0f},
            {0.0f, -45.0f, 0.0f, -90.0f},
            {45.0f, 0.0f, 90.0f, 0.0f},
        };
        f32 cx;
        f32 cy;
        if (!(f32)fmod(angle[wp->copySrc][wp->copyDst], 90.0)) {
            f32 c0 = wp->copySrc % 2;
            f32 r0 = wp->copySrc / 2;
            f32 r1 = wp->copyDst / 2;
            if (r0 == r1) {
                cx = 0.0f;
                cy = 120.0f - 140.0f * r0;
            } else {
                cx = -150.0f + 300.0f * c0;
                cy = 50.0f;
            }
        } else {
            cx = 0.0f;
            cy = 50.0f;
        }
        cy -= 40.0f;
#ifdef TTYD_BACKEND_AURORA
        if (remake) { /* the remake's own arrow at the source card's corner (SaveSlot's Arrow_Slot<n>) */
            f32 mx[4], my[4];
            for (k = 0; k < 4; k++) {
                mx[k] = win_dt[k].x;
                my[k] = win_dt[k].y + REMAKE_SLOT_DY;
            }
            if (portRemakeFileSelectCopyArrow(wp->copySrc, wp->copyDst, mx, my, REMAKE_SLOT_K)) {
                goto copyArrowDone;
            }
        }
#endif
        winTexInit(*wp->file->data);
        winTexSetRot(0x1d, (Vec){2.0f + cx, cy - 2.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0, 0, 0, 128}, angle[wp->copySrc][wp->copyDst]);
        winTexSetRot(0x1d, (Vec){cx, cy, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white, angle[wp->copySrc][wp->copyDst]);
#ifdef TTYD_BACKEND_AURORA
    copyArrowDone:;
#endif
    }

#ifdef TARGET_PC
    if (!(wp->flags & LOAD_FLAG_EVENT_RUNNING) && !portCoopCopyOfferUp() && !portNewFilePickUp() &&
        !LOAD_BACKUPS_UP() && !LOAD_ADVENTURE_UP()) { /* (theirs) */
#else
    if (!(wp->flags & LOAD_FLAG_EVENT_RUNNING)) {
#endif
        winTexInit(*wp->file->data);
        winTexSet(0, (Vec){2.0f + wp->x, wp->y - 2.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0, 0, 0, 128});
        winTexSet(0, (Vec){wp->x, wp->y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
    }

#if VERSION >= VERSION_JP
    GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
    GXSetProjectionv(proj);
    *camGetCurPtr() = saved;
#endif
}

#if VERSION >= VERSION_JP
/** Icons of the seven Crystal Stars, drawn on a save file's panel for each star that file has collected. */
s32 stone_id[7] = {ICON_197, ICON_198, ICON_19A, ICON_19C, ICON_19D, ICON_199, ICON_19B};

/** A 150 ms rumble on controller 0, as feedback when rumble is switched on in the file select options. */
static EVT_BEGIN(evt_shake)
    CALL(evt_sub_rumble_onoff, 0, 0)
    WAIT_MS(150)
    CALL(evt_sub_rumble_onoff, 1, 0)
    RETURN
EVT_END()
#endif

/** Preloads the Mario, Bowser and Peach story-transition animations before a saved file is continued. */
EVT_BEGIN(evt_continue)
    CALL(evt_sub_animgroup_async, STRING("OFF_f_in_out_mario"))
    CALL(evt_sub_animgroup_async, STRING("OFF_f_in_out_kuppa"))
    CALL(evt_sub_animgroup_async, STRING("OFF_f_in_out_peach"))
    RETURN
EVT_END()
#pragma defer_codegen off
/**
 * Loads the chosen save slot into the game state, rebuilds the party,
 * restarts any countdown and starts the map change:
 * to the saved map, or for a save made at a chapter break to the Peach/Bowser interlude
 * or next chapter start chosen by GSW_SAVE_RESUME_KIND (23 starts a new game).
 */
static void continueGame(void) {
    cardCopy2Main(wp->slot);
    gp->saveSlot = wp->slot;
    gp->lastSlot = wp->slot;
    marioPartyKill();
#ifdef TARGET_PC
    portBrothersReset(); /* Brothers mode: this file's Luigi, full (port/include/port/brothers.h) */
#endif
    {
        MarioWork* m = marioGetPtr();
        m->prevPartyMemberId[0] = 0;
        m->prevPartyMemberId[1] = 0;
    }
    psndSetFlag(PSND_FLAG_SFX_OFF);
#ifdef TARGET_PC
    marioPartyEntry(portAloneLoadPartner(gp->savePartyId[0])); /* (a file saved alone loads alone: port/alone.h) */
#else
    marioPartyEntry(gp->savePartyId[0]);
#endif
    marioPartyEntry(gp->savePartyId[1]);
    psndClearFlag(PSND_FLAG_SFX_OFF);
    countDownSaveReStart();
    gp->flags |= GLOBAL_FLAG_LOADED;
    switch (swByteGet(GSW_SAVE_RESUME_KIND)) {
        case 0:
            gp->areaFadeInType = FADE_NONE;
            gp->areaFadeOutType = FADE_CURTAIN_SIDES_A2;
            seqSetSeq(SEQ_MAP_CHANGE, gp->currentMapName, 0);
            break;
        case 1:
            gp->areaFadeInType = FADE_STORY_PEACH_A2;
            gp->areaFadeOutType = FADE_STORY_PEACH_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "aji_10", 0);
            break;
        case 2:
            gp->areaFadeInType = FADE_STORY_BOWSER_A2;
            gp->areaFadeOutType = FADE_STORY_BOWSER_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "kpa_00", 0);
            break;
        case 3:
            gp->areaFadeInType = FADE_STORY_MARIO_A2;
            gp->areaFadeOutType = FADE_STORY_MARIO_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "nok_01", "nokotarou");
            break;
        case 4:
            gp->areaFadeInType = FADE_STORY_PEACH_A2;
            gp->areaFadeOutType = FADE_STORY_PEACH_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "aji_10", 0);
            break;
        case 5:
            gp->areaFadeInType = FADE_STORY_BOWSER_A2;
            gp->areaFadeOutType = FADE_STORY_BOWSER_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "hei_00", 0);
            break;
        case 6:
            gp->areaFadeInType = FADE_STORY_MARIO_A2;
            gp->areaFadeOutType = FADE_STORY_MARIO_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "mri_00", 0);
            break;
        case 7:
            gp->areaFadeInType = FADE_STORY_PEACH_A2;
            gp->areaFadeOutType = FADE_STORY_PEACH_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "aji_10", 0);
            break;
        case 8:
            gp->areaFadeInType = FADE_STORY_BOWSER_A2;
            gp->areaFadeOutType = FADE_STORY_BOWSER_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "mri_01", 0);
            break;
        case 9:
            gp->areaFadeInType = FADE_STORY_MARIO_A2;
            gp->areaFadeOutType = FADE_STORY_MARIO_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "tou_02", 0);
            break;
        case 10:
#if VERSION <= VERSION_DEMO_JP
            gp->areaFadeInType = FADE_STORY_PEACH_A2;
            gp->areaFadeOutType = FADE_STORY_PEACH_A3;
#else
            gp->areaFadeInType = FADE_NONE;
            gp->areaFadeOutType = FADE_CURTAIN_SIDES_A2;
#endif
            seqSetSeq(SEQ_MAP_CHANGE, "usu_00", 0);
            break;
        case 11:
            gp->areaFadeInType = FADE_STORY_BOWSER_A2;
            gp->areaFadeOutType = FADE_STORY_BOWSER_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "gor_04", 0);
            break;
        case 12:
            gp->areaFadeInType = FADE_STORY_MARIO_A2;
            gp->areaFadeOutType = FADE_STORY_MARIO_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "usu_00", 0);
            break;
        case 13:
#if VERSION <= VERSION_DEMO_JP
            gp->areaFadeInType = FADE_STORY_MARIO_A2;
            gp->areaFadeOutType = FADE_STORY_MARIO_A3;
#else
            gp->areaFadeInType = FADE_NONE;
            gp->areaFadeOutType = FADE_CURTAIN_SIDES_A2;
#endif
            seqSetSeq(SEQ_MAP_CHANGE, "muj_12", 0);
            break;
        case 14:
            gp->areaFadeInType = FADE_STORY_BOWSER_A2;
            gp->areaFadeOutType = FADE_STORY_BOWSER_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "usu_00", 0);
            break;
        case 15:
            gp->areaFadeInType = FADE_STORY_MARIO_A2;
            gp->areaFadeOutType = FADE_STORY_MARIO_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "muj_00", 0);
            break;
        case 16:
#if VERSION <= VERSION_DEMO_JP
            gp->areaFadeInType = FADE_STORY_MARIO_A2;
            gp->areaFadeOutType = FADE_STORY_MARIO_A3;
#else
            gp->areaFadeInType = FADE_NONE;
            gp->areaFadeOutType = FADE_CURTAIN_SIDES_A2;
#endif
            seqSetSeq(SEQ_MAP_CHANGE, "pik_03", "next");
            break;
        case 17:
            gp->areaFadeInType = FADE_STORY_BOWSER_A2;
            gp->areaFadeOutType = FADE_STORY_BOWSER_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "gor_01", 0);
            break;
        case 18:
            gp->areaFadeInType = FADE_STORY_MARIO_A2;
            gp->areaFadeOutType = FADE_STORY_MARIO_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "gor_04", "resha_return");
            break;
        case 19:
            gp->areaFadeInType = FADE_STORY_BOWSER_A2;
            gp->areaFadeOutType = FADE_STORY_BOWSER_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "pik_01", 0);
            break;
        case 20:
            gp->areaFadeInType = FADE_STORY_MARIO_A2;
            gp->areaFadeOutType = FADE_STORY_MARIO_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "aji_18", "e_bero");
            break;
        case 21:
            gp->areaFadeInType = FADE_STORY_MARIO_A2;
            gp->areaFadeOutType = FADE_STORY_MARIO_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "gor_00", 0);
            break;
        case 22:
#if VERSION <= VERSION_DEMO_JP
            gp->areaFadeInType = FADE_STORY_MARIO_A2;
            gp->areaFadeOutType = FADE_STORY_MARIO_A3;
#else
            gp->areaFadeInType = FADE_NONE;
            gp->areaFadeOutType = FADE_CURTAIN_SIDES_A2;
#endif
            seqSetSeq(SEQ_MAP_CHANGE, "jin_04", 0);
            break;
        case 23:
            loadNewGameSetup();
            seqSetSeq(SEQ_MAP_CHANGE, "aaa_00", "prologue");
            break;
        case 24:
            gp->areaFadeInType = FADE_STORY_PEACH_A2;
            gp->areaFadeOutType = FADE_STORY_PEACH_A3;
            seqSetSeq(SEQ_MAP_CHANGE, "aji_10", 0);
            break;
    }
}
#pragma defer_codegen reset

#ifdef TARGET_PC
/* The settings page's save warps (port/src/common/warp_pc.c): continue from
 * a card slot as the file select does, curtain included: the file select
 * closes it (state 0x16) and the map change opens it. The fades held where
 * the warp came from go first (the intro's white fade-out, which the title
 * clears only once it has loaded; a map's own): a continue's FADE_NONE never
 * clears them, and the field stayed white under them. */
void portRelEpilogNow(void); /* port/rel_pc.h */
void portContinueGame(s32 slot) {
    s32 i;
    wp->slot = slot;
    for (i = 0; i < 5; i++) { /* FadeWork.entries (fadedrv.h) */
        fadeReset(i);
    }
    fadeEntry(FADE_CURTAIN_SIDES_A1, 0, (GXColor){0, 0, 0, 255});
    /* From the field, the room's area REL is still linked, and the map change after the continue
     * would run its _epilog in the loaded game: the Glitz Pit's wrote its fighter ranking over the
     * loaded file's (a save loaded on the tou_ rooms: GSW 520 went from 250 to 0). It runs now, in the game it was run for, as the file select's continue (no area up)
     * never needed. */
    portRelEpilogNow();
    continueGame();
}
#endif

#ifdef PORT_MODS
#include "port/hooks/src_sequence_seq_load.inc"
#endif
