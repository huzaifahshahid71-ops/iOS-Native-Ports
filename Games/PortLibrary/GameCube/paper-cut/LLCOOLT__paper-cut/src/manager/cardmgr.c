// Memory card manager: mounts, creates, formats, reads and writes the save file (banner, icon,
// comment and checksums) as a step-by-step state machine.
#include "port_hook.h"
#include "version.h"
#ifdef TARGET_PC
#include "port/platform.h"
#endif
#include "manager/cardmgr.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "memory.h"
#include "party.h"
#include <string.h>
#include <stddef.h>
#include "evt/evt_badgeshop.h"
#include "evt/evt_yuugijou.h"
#include "evt/evt_johoya.h"
#include "mario/mariost.h"

//.rodata
#include "assets/_mariost_icon_tex.inc"
#include "assets/_mariost_icon_tlut.inc"
#include "assets/_mariost_banner_tex.inc"
#include "libc_decls.h"
#ifdef PORT_MODS
#include "port/hooks/src_manager_cardmgr.h"
#endif
#ifdef TARGET_PC
/* PC port: prototypes for functions this file called undeclared (implicit int) */
s32 CARDFormatAsync(s32 chan, CARDCallback callback);
#endif
#ifdef TARGET_PC
#include "port/cardsave_pc.h"
#include "port/coop_baton.h" /* a trade of places (players 3 and 4's ability baton): never saved */
#include "port/area_maps.h" /* the rooms seen as of each slot's save (fast travel's) */
#include "port/shared_storage.h" /* the shared box saved with the file that changed it */
#include "driver/swdrv.h"   /* portCardSnapshot: the resume kind */
#include "evt/evt_story.h"
#include "port/save_words.h" /* portCardSnapshot: Mario's state it keeps */
#include "mario/mario_cam.h"
static void portCardLoadModesTake(void); /* (cardCopy2Main: below, with the snapshot) */
#include <stdio.h>
#include <stdlib.h>
int portCoopFollowerSaveId(int memberId); /* port/src/common/second_player_pc.c: player 3's companion is never saved */
int portStateSyncSaveHeld(void); /* port/src/common/statesync_coop_pc.inc: a co-op guest's game never saves */
void portDefeatsTableSet(void);  /* port/src/common/statesync_room_pc.c: the defeat records a save brought */
#include "port/special_places.h"   /* a special place's visit: nothing saved (every build) */
void portCoopNotice(const char* english); /* port/src/common/second_player_pc.c: a notice over the picture */
#ifdef TTYD_BACKEND_AURORA
#include "port/mode_lending.h"     /* a mode lending: a Save Block saves nothing */
#include "port/journal_quests.h"   /* the map pins stamped with the save's id */
#endif
#endif
/** Name of the game's save file on the memory card, used to find, create and delete it. */
const char card_file_name[0x14] = "mariost_save_file";
#if VERSION >= VERSION_DEMO_EU
// PAL: memory card comment per language (gp->language)
const char card_title_jp[0x18] = "ペーパーマリオＲＰＧ";
const char card_date_jp[0x20] = "%2d月%2d日のセーブデータです";
const char card_title[0xC] = "Paper Mario";
const char card_date[0x12] = "%2d/%2d save data";
const char card_date_de[0x18] = "Spielstand vom: %2d/%2d";
const char card_date_fr[0x16] = "Sauvegarde du %2d/%2d";
const char card_date_es[0x1B] = "Datos guardados el %2d/%2d";
const char card_date_it[0x15] = "Salvataggio: %2d/%2d";
#elif VERSION >= VERSION_US
const char card_title[0xC] = "Paper Mario";
const char card_date[0x12] = "%2d/%2d save data";
#else
const char card_title[0x18] = "ペーパーマリオＲＰＧ";
const char card_date[0x20] = "%2d月%2d日のセーブデータです";
#endif

//.sbss
static CardWork* wp;

// CardWork.flags bits.
#define CARD_FLAG_CALL_BUSY 0x1         // a CARD library call is in flight; its callback clears it
#define CARD_FLAG_OP_BUSY 0x2           // a card operation (write, read, create, ...) is running
#define CARD_FLAG_OP_DONE 0x100         // the last operation finished successfully
#define CARD_FLAG_OP_FAILED 0x200       // the last operation stopped on an error result
#define CARD_FLAG_BAD_HEADER 0x400      // a read found the file header failing its check
#define CARD_FLAG_WRITE_STAGED 0x800    // write_main writes writeBuf (copy, erase) instead of the slot's data
#define CARD_FLAG_INSERT_CHANGED 0x4000 // retail: a card was inserted or removed while watching slot A
#define CARD_FLAG_INSERT_WATCH 0x8000   // slot A is watched for a card being inserted or removed

// Set once a card has been opened; memcard_open then reads its serial number.
// The demo keeps it in bit 0x4000 (retail moved it to make room for the insert watch).
#if VERSION <= VERSION_DEMO_JP
#define CARD_FLAG_SERIAL 0x4000
#else
#define CARD_FLAG_SERIAL 0x2000
#endif

//.sdata
const char* version = VERSION_PICK("009", "010");

// local prototypes
static inline void check_sum(CardSaveSlot* save);
#if VERSION >= VERSION_DEMO_EU
static void make_header(void);
#else
static inline void make_header(void);
#endif
static inline void make_data(void);

#if VERSION <= VERSION_DEMO_JP
static void memcard_probe(void); // the demo calls it, the later versions inline it
#else
static inline void memcard_probe(void);
#endif
static inline void memcard_mount(void);
static inline void memcard_unmount(void);
static inline void memcard_check(void);
static inline void memcard_format(void);
static inline void memcard_delete(void);
static inline void memcard_create(void);
static inline void memcard_write(void* addr, s32 length, s32 offset);
static inline void memcard_read(void* addr, s32 length, s32 offset);
static inline void memcard_set_stat(void);
static inline void memcard_get_stat(void);
static inline void memcard_get_serial(void);
static void memcard_open(void);
static inline void memcard_close(void);

static void mountDetachCallback(s32 chan, s32 result);
static void mountAttachCallback(s32 chan, s32 result);
static void checkCallback(s32 chan, s32 result);
static void formatCallback(s32 chan, s32 result);
static void createCallback(s32 chan, s32 result);
static void writeCallback(s32 chan, s32 result);
static void readCallback(s32 chan, s32 result);
static void statusCallback(s32 chan, s32 result);

static void write_main(void);
static void write_header_main(void);
static void read_main(void);
static void read_all_main(void);
static void create_main(void);
static inline void format_main(void);
static inline void delete_main(void);

static inline BOOL headerCheck(void);
static inline BOOL headerCheck2(void);
static inline BOOL dataCheck(void);

/**
 * The in-memory copy of the save file: the header (comment, banner, icon, settings)
 * and the four save slots the file select screen lists.
 */
CardData* PORT_HOOKABLE(cardGetFilePtr)(void) {
    return wp->data;
}

/**
 * Cancels any card access in flight and resets the in-memory save file to an empty header and four erased slots;
 * the memory card scripts call it before loading the file again.
 * The demo keeps its insert-watch flag across the reset.
 */
void PORT_HOOKABLE(cardBufReset)(void) {
    s32 flags;
    s32 timeout;

    flags = wp->flags;
    if (wp->flags & CARD_FLAG_CALL_BUSY) {
        CARDCancel(&wp->info);
        for (timeout = 1000000; timeout > 0; timeout--) {
            if (!(wp->flags & CARD_FLAG_CALL_BUSY)) {
                break;
            }
        }
        wp->flags &= ~CARD_FLAG_CALL_BUSY;
    }

    make_header();
    make_data();

    wp->chan = -1;
    wp->fileNo = -1;
    wp->serialNo = 0;
    wp->op = 0;
    wp->result = CARD_RESULT_NOCARD;
    wp->flags = 0;
#if VERSION <= VERSION_DEMO_JP
    if (flags & CARD_FLAG_INSERT_WATCH) {
        wp->flags |= CARD_FLAG_INSERT_WATCH;
    }
#endif
}

/**
 * Boot-time setup: allocates the card work, the SDK work area,
 * the save file image and the read and write slot buffers,
 * builds an empty file image and starts the CARD library.
 */
void PORT_HOOKABLE(cardInit)(void) {
    wp = __memAlloc(HEAP_DEFAULT, sizeof(CardWork));
    memset(wp, 0, sizeof(CardWork));
    wp->workArea = __memAlloc(HEAP_DEFAULT, CARD_WORKAREA_SIZE);
    memset(wp->workArea, 0, CARD_WORKAREA_SIZE);
    wp->data = __memAlloc(HEAP_DEFAULT, sizeof(CardData));
    memset(wp->data, 0, sizeof(CardData));
    wp->readBuf = __memAlloc(HEAP_DEFAULT, sizeof(CardSaveSlot));
    memset(wp->readBuf, 0, sizeof(CardSaveSlot));
    wp->writeBuf = __memAlloc(HEAP_DEFAULT, sizeof(CardSaveSlot));
    memset(wp->writeBuf, 0, sizeof(CardSaveSlot));

    make_header();
    make_data();

    wp->chan = -1;
    wp->fileNo = -1;
    wp->serialNo = 0;
    wp->op = 0;
    wp->result = CARD_RESULT_NOCARD;
    wp->flags = 0;
#ifdef TTYD_BACKEND_AURORA
    /* Aurora's CARDInit takes the game and maker codes, which name the card
     * file: from the disc ID ("G8MJ01" -> "G8MJ", "01"), so saves are per
     * region and the same files Dolphin uses. */
    {
        static const char sGameId[] = PORT_GAME_ID;
        char game[5];
        char maker[3];
        memcpy(game, sGameId, 4);
        game[4] = '\0';
        memcpy(maker, sGameId + 4, 2);
        maker[2] = '\0';
        CARDInit(game, maker);
    }
#else
    CARDInit();
#endif
}

#if VERSION >= VERSION_JP
/**
 * Starts watching slot A for a card being inserted or removed (memcard_watch_start);
 * also keeps cardIsExec busy for 10 frames while the probe settles. Not in the demo.
 */
void PORT_HOOKABLE(cardInsertWatchStart)(void) {
    wp->prevInserted = wp->chan;
    wp->busyFrames = 10;
    wp->flags |= CARD_FLAG_INSERT_WATCH;
}

/** Stops the insert watch and clears its changed flag. */
void PORT_HOOKABLE(cardInsertWatchEnd)(void) {
    wp->flags &= ~CARD_FLAG_INSERT_WATCH;
    wp->flags &= ~(CARD_FLAG_INSERT_WATCH | CARD_FLAG_INSERT_CHANGED);
}

/** TRUE once a card was inserted or removed in slot A since cardInsertWatchStart; the file select scripts poll it. */
BOOL PORT_HOOKABLE(cardInsertChanged)(void) {
    if (wp->flags & CARD_FLAG_INSERT_WATCH && wp->flags & CARD_FLAG_INSERT_CHANGED) {
        return TRUE;
    }
    return FALSE;
}
#endif

/**
 * TRUE while a card operation is running or a card call is in flight (or the insert watch is settling).
 * Scripts wait on it, and mariost.c waits for it before a reset so a save is never cut off.
 */
BOOL PORT_HOOKABLE(cardIsExec)(void) {
#if VERSION >= VERSION_JP
    if (wp == NULL) {
        return FALSE;
    }
#endif
    if (wp->flags & CARD_FLAG_OP_BUSY) {
        return TRUE;
    }
    if (wp->flags & CARD_FLAG_CALL_BUSY) {
        return TRUE;
    }
    return wp->busyFrames != 0;
}

/** Result of the last card operation as a CARD_RESULT_* code (READY on success, NOCARD, BROKEN, INSSPACE, ...). */
s32 PORT_HOOKABLE(cardGetCode)(void) {
    return wp->result;
}

/**
 * Advances the running card operation by one step each frame (from mariost.c):
 * write, header write, read, read all, create, format; also samples slot A for the insert watch.
 * Each step starts one SDK call and the next frame continues once its callback has stored the result.
 * Delete (op 7) has no starter function.
 */
void PORT_HOOKABLE(cardMain)(void) {
#if VERSION >= VERSION_JP
    s32 inserted;

    if (wp->flags & CARD_FLAG_INSERT_WATCH) {
        inserted = (s32)(s64) - (CARDProbe(0) == 0); // is something inserted?
        if (wp->prevInserted != inserted) {
            wp->flags |= CARD_FLAG_INSERT_CHANGED;
        }
        wp->prevInserted = inserted;
        if (wp->busyFrames) {
            wp->busyFrames--;
        }
    }
#endif

    switch (wp->op) {
        case 1:
            write_main();
            break;

        case 2:
            write_header_main();
            break;

        case 3:
            read_main();
            break;

        case 4:
            read_all_main();
            break;

        case 5:
            create_main();
            break;

        case 6:
            if (wp->result != CARD_RESULT_READY) {
                wp->op = 8;
                wp->flags |= CARD_FLAG_OP_FAILED;
                wp->flags &= ~CARD_FLAG_OP_BUSY;
            } else if (!(wp->flags & CARD_FLAG_CALL_BUSY)) {
                switch (wp->opStep) {
                    case 0:
                        memcard_probe();
                        break;

                    case 1:
                        memcard_mount();
                        break;

                    case 2:
                        memcard_format();
                        break;

                    case 3:
                        memcard_unmount();
                        break;

                    case 4:
                        wp->op = 0;
                        wp->flags |= CARD_FLAG_OP_DONE;
                        wp->flags &= ~CARD_FLAG_OP_BUSY;
                        break;
                }
                wp->opStep++;
            } else if (CARDGetResultCode(wp->chan) != CARD_RESULT_BUSY && wp->result != CARDGetResultCode(wp->chan)) {
                wp->result = CARDGetResultCode(wp->chan);
                wp->flags &= ~CARD_FLAG_CALL_BUSY;
            }
            break;

        case 7:
            if (wp->result != CARD_RESULT_READY) {
                wp->op = 8;
                wp->flags |= CARD_FLAG_OP_FAILED;
                wp->flags &= ~CARD_FLAG_OP_BUSY;
            } else if (!(wp->flags & CARD_FLAG_CALL_BUSY)) {
                switch (wp->opStep) {
                    case 0:
                        memcard_probe();
                        break;

                    case 1:
                        memcard_mount();
                        break;

                    case 2:
                        memcard_check();
                        break;

                    case 3:
                        memcard_delete();
                        break;

                    case 4:
                        memcard_unmount();
                        break;

                    case 5:
                        wp->op = 0;
                        wp->flags |= CARD_FLAG_OP_DONE;
                        wp->flags &= ~CARD_FLAG_OP_BUSY;
                        break;
                }
                wp->opStep++;
            } else if (CARDGetResultCode(wp->chan) != CARD_RESULT_BUSY && wp->result != CARDGetResultCode(wp->chan)) {
                wp->result = CARDGetResultCode(wp->chan);
                wp->flags &= ~CARD_FLAG_CALL_BUSY;
            }
            break;

        case 8:
        default:
            break;
    }
}

/**
 * Loads a save slot into the running game: copies its global work, pouch, defeated-NPC records, badge shop,
 * Pianta Parlor and informant state over the live ones,
 * keeping the console settings (sound mode, rumble, last slot, progressive scan, and the language,
 * plus the 50/60 Hz choice on PAL) and runtime pointers. Called by the file select's load.
 */
void PORT_HOOKABLE(cardCopy2Main)(s32 slot) {
#if VERSION >= VERSION_US
    void* backup2;
    s32 backup4;
    CardSaveSlot* save;
    void* backup1;
    s32 backup5;
    s32 backup6;
    u32 backup3;
    s32 language;
#if VERSION >= VERSION_DEMO_EU
    s32 framerate;
#endif
#elif VERSION <= VERSION_DEMO_JP
    CardSaveSlot* save;
    void* backup1;
    void* backup2;
    s32 backup4;
    s32 backup5;
    s32 backup6;
    u32 backup3;
#else
    void* backup2;
    u32 backup3;
    CardSaveSlot* save;
    void* backup1;
    s32 backup4;
    s32 backup5;
    s32 backup6;
#endif

    save = &wp->data->saves[slot];
    backup1 = gp->fbatData;
    backup2 = gp->mapAlloc;
    backup3 = (u32)(gp->flags & GLOBAL_FLAG_PROGRESSIVE);
#if VERSION >= VERSION_US
    language = gp->language;
#endif
#if VERSION >= VERSION_DEMO_EU
    framerate = gp->framerate;
#endif
    backup4 = gp->soundMode;
    backup5 = gp->rumbleEnabled;
    backup6 = gp->lastSlot;
    memcpy(gp, &save->data.global, sizeof(GlobalWork));
    gp->fbatData = backup1;
    memcpy(pouchGetPtr(), &save->data.pouch, sizeof(PouchData));
    memcpy(fbatGetPointer()->deadInfo, save->data.deadInfo, sizeof(NpcDeadInfo) * 64);
#ifdef TARGET_PC
    portDefeatsTableSet();
#endif
    memcpy(bdsw,&save->data.badgeShop, sizeof(BadgeShopWork));
    memcpy(yuwp, &save->data.parlor, sizeof(PiantaParlorWork));
    memcpy(&_jdt.readFlags, &save->data.informant, sizeof(InformantUnknown));
    gp->resetType = 0;
#if VERSION >= VERSION_JP
    gp->resetButtonDown = 0;
#endif
#if VERSION >= VERSION_US
    gp->softResetWait = 0;
#endif
#if VERSION >= VERSION_JP
    gp->dvdError = 0;
#endif
    gp->retraceTime = OSGetTime();
    strcpy(gp->currentAreaName, "123");
    gp->relocationBase = NULL;
    gp->soundMode = backup4;
    gp->rumbleEnabled = backup5;
    gp->lastSlot = backup6;
    gp->mapAlloc = backup2;
    gp->debugFlag = 0;
    gp->debugBattle = 0;
    if (backup3 != 0) {
        gp->flags |= GLOBAL_FLAG_PROGRESSIVE;
    } else {
        gp->flags &= ~GLOBAL_FLAG_PROGRESSIVE;
    }
#if VERSION >= VERSION_US
    gp->language = language;
#endif
#if VERSION >= VERSION_DEMO_EU
    // PAL: loading a save keeps the current 50/60 Hz frame rate
    gp->framerate = framerate;
#endif
#ifdef TARGET_PC
    portCardExtraLoaded(slot); /* the save file's own settings (cardsave_pc.h) */
    portCardLoadModesTake();   /* Mario's state a snapshot kept: put back as its map starts */
#endif
}

#ifdef TARGET_PC
/* A save file's slot (GameCube image, port/include/port/cardsave_pc.h) into
 * the loaded card's slot, as a read would: the settings page's save warps
 * (port/src/common/warp_pc.c). FALSE: not a valid save. */
BOOL portCardLoadSlotImage(s32 slot, const void* image) {
    if (wp->data == NULL || slot < 0 || slot >= 4) {
        return FALSE;
    }
    portCardSlotExtraSet(slot, portCardImageExtra((const uint8_t*)image));
    portCardExtraKeepNext(slot); /* loaded as it is: the settings stay */
    return portCardSlotFromImage(image, &wp->data->saves[slot]) && !(wp->data->saves[slot].data.flags & 1);
}

/* The host hand-off (port/src/common/statesync_handoff_pc.inc) loads the room's save through a slot of the
 * loaded card, in memory only (portCardLoadSlotImage, never written): that slot kept as it was (keep 1: its save
 * and its Paper Cut block) and put back once the load has taken it (keep 0), so the file select and a later save
 * of that file see the player's own file, never the room's. FALSE: no card read, or nothing kept to put back. */
BOOL portCardSlotHold(s32 slot, int keep) {
    static CardSaveSlot sHeld;
    static char sHeldExtra[PORT_CARD_EXTRA_SIZE];
    static s32 sHeldSlot = -1;
    if (wp->data == NULL || slot < 0 || slot >= 4) {
        return FALSE;
    }
    if (keep) {
        memcpy(&sHeld, &wp->data->saves[slot], sizeof(sHeld));
        snprintf(sHeldExtra, sizeof(sHeldExtra), "%s", portCardSlotExtra(slot));
        sHeldSlot = slot;
        return TRUE;
    }
    if (sHeldSlot != slot) {
        return FALSE;
    }
    memcpy(&wp->data->saves[slot], &sHeld, sizeof(sHeld));
    portCardSlotExtraSet(slot, sHeldExtra);
    sHeldSlot = -1;
    return TRUE;
}

/* A slot's card image (port/include/port/cardsave_pc.h) written into slot as the file select's Copy writes
 * one: the guest's copy of a co-op host's save, offered by the file menu (port/src/common/coop_copy_pc.c).
 * A file of its own (a new id, the copy's own settings, as a Copy's). FALSE: the card busy or not read,
 * or not a valid save; else cardIsExec until it is written (the loaded card's slot then the copy). */
BOOL portCardPutImage(s32 slot, const void* image) {
    if (wp->data == NULL || slot < 0 || slot >= 4 || (wp->flags & CARD_FLAG_OP_BUSY)) {
        return FALSE;
    }
    if (!portCardSlotFromImage((const uint8_t*)image, wp->writeBuf) ||
        (wp->writeBuf->data.flags & (CARD_SAVE_FLAG_EMPTY | CARD_SAVE_FLAG_CORRUPT))) {
        return FALSE;
    }
    wp->op = 1;
    wp->currSlot = slot;
    wp->opStep = 0;
    wp->result = 0;
    wp->flags |= CARD_FLAG_OP_BUSY;
    wp->flags &= ~(CARD_FLAG_OP_DONE | CARD_FLAG_OP_FAILED);
    wp->flags |= CARD_FLAG_WRITE_STAGED;
    portCardSlotExtraSet(slot, portCardImageExtra((const uint8_t*)image));
    portCardExtraCopy(slot, slot); /* (a copy's block: a new id) */
    portAreaMapsCardErase(slot);   /* (the file's area maps start afresh) */
    return TRUE;
}

/* A backup's slot image (port/include/port/cardsave_pc.h) put back into slot, as portCardPutImage writes one,
 * but the same file as before: its own block (its id and settings) and its area maps kept, not a copy's. The
 * file select's backups (port/src/aurora/file_backups_aurora.c). FALSE: the card busy or not read, or not a
 * valid save; else cardIsExec until it is written. */
BOOL portCardRestoreImage(s32 slot, const void* image) {
    if (wp->data == NULL || slot < 0 || slot >= 4 || (wp->flags & CARD_FLAG_OP_BUSY)) {
        return FALSE;
    }
    if (!portCardSlotFromImage((const uint8_t*)image, wp->writeBuf) ||
        (wp->writeBuf->data.flags & (CARD_SAVE_FLAG_EMPTY | CARD_SAVE_FLAG_CORRUPT))) {
        return FALSE;
    }
    wp->op = 1;
    wp->currSlot = slot;
    wp->opStep = 0;
    wp->result = 0;
    wp->flags |= CARD_FLAG_OP_BUSY;
    wp->flags &= ~(CARD_FLAG_OP_DONE | CARD_FLAG_OP_FAILED);
    wp->flags |= CARD_FLAG_WRITE_STAGED;
    portCardSlotExtraSet(slot, portCardImageExtra((const uint8_t*)image));
    return TRUE;
}

/* A loaded card slot's map and the entrance Mario last came into it by
 * (warp_pc.c: an old quick resume save made inside a house); "" when none. */
void portCardSlotPlace(s32 slot, char* map, char* bero, int size) {
    const GlobalWork* g;
    if (size <= 0) {
        return;
    }
    map[0] = bero[0] = '\0';
    if (wp->data == NULL || slot < 0 || slot >= 4) {
        return;
    }
    g = &wp->data->saves[slot].data.global;
    snprintf(map, (size_t)size, "%.*s", (int)sizeof(g->currentMapName), g->currentMapName);
    snprintf(bero, (size_t)size, "%.*s", (int)sizeof(g->beroEnterName), g->beroEnterName);
}
#endif

#ifdef TARGET_PC
/* Mario's own states a snapshot keeps, in its GSW PORT_GSW_LOAD_MODES (port/include/port/save_words.h): a save
 * holds the map, Mario's place and the file, and loads with him standing there in his plain field state
 * (seq_mapchange.c's _load, kind 0), so these went with a load. The live game's word is always 0 (a Save Block's
 * save never has one): the snapshot sets it in its copy alone, and a load takes it out at once (cardCopy2Main)
 * and puts the state back as the map starts (portCardLoadModesBefore/After). */
enum {
    PORT_LOAD_MODE_BG = 0x01,    /* the back strip walked in 2D (BERO_TYPE_FLAG_BG): background mode, partners away */
    PORT_LOAD_MODE_TUBE = 0x02,  /* Tube Mode (marioEntry: marioReInit_roll) */
    PORT_LOAD_MODE_BOAT = 0x04,  /* Boat Mode on the water (marioReInit_ship) */
    PORT_LOAD_MODE_PAPER = 0x08, /* Paper Mode, sideways in a gap (marioReInit_slit) */
    /* (no Yoshi ride: marioChkKey is off all through one, so no snapshot is ever made on Yoshi: quick resume's,
       autosave's, a practice state's and the online hand-off's all wait for it; the one from before loads) */
};
static s32 sLoadModes = -1;                            /* the loaded save's, until its map starts (-1: no load) */
static char sLoadModesMap[sizeof(gp->currentMapName)]; /* ...and the map it was made on */
static int sLoadModesAfter;                            /* portCardLoadModesBefore ran: After's turn */

/* The states above Mario is in now, as the snapshot keeps them (0: none) */
static s32 portCardModesOf(const MarioWork* m) {
    s32 modes = 0;
    if (m->flags & MARIO_FLAG_BG_MODE) {
        modes |= PORT_LOAD_MODE_BG;
    }
    if ((m->flags & MARIO_FLAG_TUBE_MODE) || m->currMotionId == MARIO_MOTION_ROLL) {
        modes |= PORT_LOAD_MODE_TUBE;
    } else if (m->currMotionId == MARIO_MOTION_SHIP) {
        modes |= PORT_LOAD_MODE_BOAT;
    } else if (m->currMotionId == MARIO_MOTION_SLIT) {
        modes |= PORT_LOAD_MODE_PAPER;
    }
    return modes;
}

/* Why a snapshot now would load wrong (NULL: it loads as it is). The states above load as they were
 * (portCardModesOf); what's left are moves of a moment a load can't take up halfway: a plane over a gap loaded
 * him there in the air, falling, and the fall's respawn is that same place; a pipe, the wind, a cloud, a fall, a
 * jump over a pit alike, and a tube, a boat or the paper off the ground. Quick
 * resume and the crash-safe snapshots keep the one from before (as inside a house: resume_aurora.c's safe()),
 * autosave waits until he is back, a practice state keeps its memory part alone. Logged as it changes. */
const char* portCardSnapshotHeld(void) {
    static const char* sSaid;
    const MarioWork* m = marioGetPtr();
    const char* why = NULL;
    if (m == NULL) {
        return NULL;
    }
    if (m->currMotionId == MARIO_MOTION_PLANE) {
        why = "Mario in Plane Mode";
    } else if (m->currMotionId == MARIO_MOTION_DOKAN || m->currMotionId == MARIO_MOTION_KAZE ||
               m->currMotionId == MARIO_MOTION_CLOUD || m->currMotionId == MARIO_MOTION_BOTTOMLESS) {
        why = "Mario in a move of his own (pipe, wind, cloud or a fall)";
    } else if ((m->currMotionId >= MARIO_MOTION_JUMP && m->currMotionId <= MARIO_MOTION_FALL_2) ||
               m->currMotionId == MARIO_MOTION_HIP || m->currMotionId == MARIO_MOTION_HIP_2) {
        why = "Mario in the air";
    } else if ((portCardModesOf(m) & ~PORT_LOAD_MODE_BG) != 0 &&
               (m->hitobjStandOn == NULL || (m->flags & (MARIO_FLAG_IS_JUMPING | MARIO_FLAG_IS_FALLING)))) {
        why = "Mario in the air"; /* (a tube, a boat or the paper off the ground) */
    }
    if (why != sSaid) {
        /* (the air comes and goes with every jump: said only for the others) */
        const char* said = why != NULL ? why : sSaid;
        if (strcmp(said, "Mario in the air") != 0) {
            printf("[snapshot] %s%s\n", why != NULL ? "none while: " : "again after: ", said);
            fflush(stdout);
        }
        sSaid = why;
    }
    return why;
}

/* cardCopy2Main: the loaded save's states (its PORT_GSW_LOAD_MODES) taken out of the live game */
static void portCardLoadModesTake(void) {
    sLoadModes = gp->gsw[PORT_GSW_LOAD_MODES_FIRST];
    gp->gsw[PORT_GSW_LOAD_MODES_FIRST] = 0;
    memcpy(sLoadModesMap, gp->currentMapName, sizeof(sLoadModesMap));
    sLoadModesMap[sizeof(sLoadModesMap) - 1] = '\0';
}

/* seq_mapchange.c, a load's map start, before marioEntry: Mario's motion and background mode as the save had
 * them. The live game's motion stays through a map change (marioReset), for marioEntry to carry a boat or a
 * tube into the next room; a load's is the save's (before, a load made while sailing or riding Yoshi kept that
 * motion for the loaded file's Mario, wherever he was). */
void portCardLoadModesBefore(void) {
    MarioWork* m = marioGetPtr();
    s32 modes = sLoadModes;
    if (m == NULL) {
        return;
    }
    if (modes < 0 || strncmp(sLoadModesMap, gp->currentMapName, sizeof(sLoadModesMap)) != 0) {
        modes = 0; /* (no card load, or another map) */
    }
    sLoadModes = -1;
    sLoadModesAfter = 1;
    m->currMotionId = MARIO_MOTION_STAY;
    if (modes & PORT_LOAD_MODE_TUBE) {
        m->currMotionId = MARIO_MOTION_ROLL;
    } else if (modes & PORT_LOAD_MODE_BOAT) {
        m->currMotionId = MARIO_MOTION_SHIP;
    } else if (modes & PORT_LOAD_MODE_PAPER) {
        m->currMotionId = MARIO_MOTION_SLIT;
    }
    if (modes & PORT_LOAD_MODE_BG) {
        /* as a background entrance's arrival (evt_bero.c's evt_bero_info_run: evt_mario_bgmode_on, kill_party
           0 and 1, cam_y_off): background mode, the partners put away (back as he leaves the strip, as ever) */
        const s8 id = m->currPartySlotId[0];
        marioBgmodeOn();
        if (id >= 0) {
            partyKill(id);
        }
        if (m->currPartySlotId[1] >= 0) {
            partyKill(1);
        }
        camFollowYOff();
    }
    if (modes != 0) {
        printf("[snapshot] loaded with Mario's state: %s%s%s%s\n", (modes & PORT_LOAD_MODE_BG) ? "background " : "",
               (modes & PORT_LOAD_MODE_TUBE) ? "tube " : "", (modes & PORT_LOAD_MODE_BOAT) ? "boat " : "",
               (modes & PORT_LOAD_MODE_PAPER) ? "paper " : "");
        fflush(stdout);
    }
}

/* ...and after marioEntry: 8-bit Mario. The file has it (GSWF_AJI09_PIXEL_MARIO_ACTIVE, from aji_09's ceiling
 * drop until the X-Naut Fortress is left: aji.c's _epilog clears both), but only that drop turned him; a load
 * there had normal Mario. And the 8-bit flag a map change keeps (marioReset) goes when the loaded file has none. */
void portCardLoadModesAfter(void) {
    MarioWork* m = marioGetPtr();
    PartyEntry* party;
    BOOL dot;
    if (!sLoadModesAfter || m == NULL) {
        return;
    }
    sLoadModesAfter = 0;
    dot = swGet(GSWF_AJI09_PIXEL_MARIO_ACTIVE) && strncmp(gp->currentMapName, "aji_", 4) == 0;
    if (dot == ((m->flags & MARIO_FLAG_IS_8_BIT) != 0)) {
        return;
    }
    marioSetFamicomMode(dot ? 1 : 0);
    party = partyGetPtr(marioGetPartyId());
    if (party != NULL) {
        partySetFamicomMode(party, dot ? 1 : 0);
    }
    printf("[snapshot] loaded with Mario %s\n", dot ? "8-bit" : "back from 8-bit");
    fflush(stdout);
}

/* The running game as a save slot's card image, as cardWrite saves it but
 * without the card and without changing the live state (its save count,
 * flags and time stay): quick resume (port/src/common/resume_pc.c). Its
 * resume kind is 0, the map Mario is on, whatever a chapter break's save
 * left there. FALSE: no image, or Mario in a state the save can't carry
 * (portCardSnapshotHeld). */
BOOL portCardSnapshot(void* image) {
    static CardSaveSlot save;
    static GlobalWork global;
    MarioWork* mario = marioGetPtr();
    PartyEntry* party;
    const s32 kind = swByteGet(GSW_SAVE_RESUME_KIND);

    if (portCardSnapshotHeld() != NULL) {
        return FALSE;
    }

    /* (a trade of places standing: the image has the worn looks, HP and party from before it; the game goes on
       with the trade's. port/include/port/coop_baton.h) */
    portCoopBatonSaveWorn(1);
    swByteSet(GSW_SAVE_RESUME_KIND, 0);
    memcpy(&global, gp, sizeof(GlobalWork));
    swByteSet(GSW_SAVE_RESUME_KIND, kind);
    global.gsw[PORT_GSW_LOAD_MODES_FIRST] = (u8)portCardModesOf(mario); /* (the back strip, a tube ...: the load's) */
    memset(&save, 0, sizeof(save));
    global.savePlayerPos = mario->position;
    party = partyGetPtr(marioGetPartyId());
    global.savePartyId[0] = party != NULL ? party->currentMemberId : mario->prevPartyMemberId[0];
    global.savePartyId[0] = portCoopBatonSaveId(0, global.savePartyId[0]); /* (Mario's partner before a trade) */
    party = partyGetPtr(marioGetExtraPartyId());
    global.savePartyId[1] = party != NULL ? party->currentMemberId : mario->prevPartyMemberId[1];
#ifdef TARGET_PC
    global.savePartyId[1] = portCoopFollowerSaveId(global.savePartyId[1]); /* (not player 3's companion) */
    global.savePartyId[1] = portCoopBatonSaveId(1, global.savePartyId[1]); /* (nor a trade's stand-in) */
#endif
    global.saveTime = (OSTime)portLockstepClock(); /* (the real clock, as a Save Block's save) */
    /* one more than the last save's count, as cardWrite counts a save (the live count stays): an autosave's or
       quick resume's write torn between the card's two copies never ties the copy it replaces, so the reads
       (portCardNewerCopy) never fall back to the time, which a 0.5.1 copy has ahead (fast-forward) */
    global.saveCount = gp->saveCount + 1;
    global.flags &= ~GLOBAL_FLAG_LOADED;
    global.flags &= ~GLOBAL_FLAG_SKIP_MAP_EVENTS;
    global.resetType = 0;
#if VERSION >= VERSION_US
    global.resetButtonDown = 0;
    global.softResetWait = 0;
#endif
#if VERSION >= VERSION_JP
    global.dvdError = 0;
#endif
    memcpy(&save.data.global, &global, sizeof(GlobalWork));
    memcpy(&save.data.pouch, pouchGetPtr(), sizeof(PouchData));
    portCoopBatonSaveWorn(0); /* (the trade's looks again: the game goes on) */
    memcpy(save.data.deadInfo, fbatGetPointer()->deadInfo, sizeof(save.data.deadInfo));
    memcpy(&save.data.badgeShop, bdsw, sizeof(BadgeShopWork));
    memcpy(&save.data.parlor, yuwp, sizeof(PiantaParlorWork));
    memcpy(&save.data.informant, &_jdt.readFlags, sizeof(_jdt.readFlags));
    save.data.flags &= ~CARD_SAVE_FLAG_EMPTY;
    save.data.flags &= ~CARD_SAVE_FLAG_CORRUPT;
    check_sum(&save);
    if (!portCardSlotToImage(&save, (uint8_t*)image)) {
        return FALSE;
    }
    /* (the file's Paper Cut block, as its save's image has it: a Continue from this image loaded none, so the
       file lost its id and own settings, and its next save was another file's; the shared storage lost it) */
    portCardImagePutExtra(gp->saveSlot, (uint8_t*)image);
    return TRUE;
}
#endif

/** Starts erasing a save slot: writes an empty slot marked erased (flag 1) over both its copies on the card. */
void PORT_HOOKABLE(cardErase)(s32 slotNo) {
    CardSaveSlot* save;

    if (!(wp->flags & CARD_FLAG_OP_BUSY)) {
        wp->op = 1;
        wp->currSlot = slotNo;
        wp->opStep = 0;
        wp->result = 0;
        wp->flags |= CARD_FLAG_OP_BUSY;
        wp->flags &= ~(CARD_FLAG_OP_DONE | CARD_FLAG_OP_FAILED);
        wp->flags |= CARD_FLAG_WRITE_STAGED;
        save = wp->writeBuf;
        memset(save, 0, sizeof(save->data));
        save->data.flags |= CARD_SAVE_FLAG_EMPTY;
        check_sum(save);
#ifdef TARGET_PC
        portCardExtraErase(slotNo);
        portAreaMapsCardErase(slotNo);
#endif
    }
}

/** Starts copying save slot from into slot to (file select's Copy), writing both copies of the target on the card. */
void PORT_HOOKABLE(cardCopy)(s32 from, s32 to) {
    if (!(wp->flags & CARD_FLAG_OP_BUSY)) {
        wp->op = 1;
        wp->currSlot = to;
        wp->opStep = 0;
        wp->result = 0;
        wp->flags |= CARD_FLAG_OP_BUSY;
        wp->flags &= ~(CARD_FLAG_OP_DONE | CARD_FLAG_OP_FAILED);
        wp->flags |= CARD_FLAG_WRITE_STAGED;
        memcpy(wp->writeBuf, &wp->data->saves[from], sizeof(CardSaveSlot));
#ifdef TARGET_PC
        portCardExtraCopy(from, to);
        portAreaMapsCardCopy(from, to);
#endif
    }
}

/**
 * Saves the game into a slot: records Mario's position, both partners, the save time and count,
 * then snapshots the global work, pouch, defeated-NPC records, badge shop, Pianta Parlor and informant state,
 * checksums it and starts the write.
 */
void PORT_HOOKABLE(cardWrite)(s32 slot) {
    CardSaveSlot* save;
    MarioWork* mario;
    PartyEntry* party;
    s8 partyId;

#ifdef TARGET_PC
    if (portStateSyncSaveHeld()) {
        /* playing together online as a guest: the adventure is the host's; this game's save stays as it was
           (port/src/common/statesync_coop_pc.inc). Done, nothing written. */
        wp->result = 0;
        wp->flags &= ~(CARD_FLAG_OP_BUSY | CARD_FLAG_OP_FAILED);
        wp->flags |= CARD_FLAG_OP_DONE;
        return;
    }
    if (portSpecialLending() != 0) {
        /* a special place's visit (port/special_places.h; every build: headless has no portModeLending): the
           file comes back as it was when the visit is over, so a save now would keep the visit's state for
           good. Done, nothing written; the scenes that save (the staff roll, Bowser's) go on. */
        portCoopNotice("On a visit: nothing is saved.");
        printf("[special] save refused: on a visit, nothing written\n");
        fflush(stdout);
        wp->result = 0;
        wp->flags &= ~(CARD_FLAG_OP_BUSY | CARD_FLAG_OP_FAILED);
        wp->flags |= CARD_FLAG_OP_DONE;
        return;
    }
#ifdef TTYD_BACKEND_AURORA
    if (portModeLending() != 0) {
        /* a mode lends (a loadout, its map, versus's words: port/include/port/mode_lending.h): saved, the file
           would keep them for good. Done, nothing written: the file stays as it was. */
        portCoopNotice("A mode is on: nothing is saved, and the file stays as it was.");
        wp->result = 0;
        wp->flags &= ~(CARD_FLAG_OP_BUSY | CARD_FLAG_OP_FAILED);
        wp->flags |= CARD_FLAG_OP_DONE;
        return;
    }
#endif
#endif
    if (!(wp->flags & CARD_FLAG_OP_BUSY)) {
        wp->op = 1;
        wp->currSlot = slot;
        wp->opStep = 0;
        wp->result = 0;
        wp->flags |= CARD_FLAG_OP_BUSY;
        wp->flags &= ~(CARD_FLAG_OP_DONE | CARD_FLAG_OP_FAILED);
        wp->flags &= ~CARD_FLAG_WRITE_STAGED;
        save = &wp->data->saves[slot];
#ifdef TARGET_PC
        /* a trade of places (players 3 and 4's ability baton) goes back first, at once: the file keeps the party,
           the follower and the worn looks from before it (port/include/port/coop_baton.h) */
        portCoopBatonEnd("save", 1);
#endif
        mario = marioGetPtr();
        memset(save, 0, sizeof(CardSaveSlot));
        gp->savePlayerPos = mario->position;
        party = partyGetPtr(marioGetPartyId());
        if (party != NULL) {
            partyId = party->currentMemberId;
        } else {
            partyId = mario->prevPartyMemberId[0];
        }
#ifdef TARGET_PC
        partyId = (s8)portCoopBatonSaveId(0, partyId); /* (no trade stands now: as it is) */
#endif
        gp->savePartyId[0] = partyId;
        party = partyGetPtr(marioGetExtraPartyId());
        if (party != NULL) {
            partyId = party->currentMemberId;
        } else {
            partyId = mario->prevPartyMemberId[1];
        }
#ifdef TARGET_PC
        partyId = portCoopFollowerSaveId(partyId); /* (not player 3's companion) */
        partyId = (s8)portCoopBatonSaveId(1, partyId);
#endif
        gp->savePartyId[1] = partyId;
#ifdef TARGET_PC
        /* PC port: the real clock's time (portLockstepClock: the shared virtual one online, in a replay and with
           $TTYD_FAST), as the GameCube's OSGetTime is its real-time clock. The game clock (OSGetTime here) runs
           ahead with fast-forward and behind with slow speed, so a save's time was off the real date: the card's
           newer copy is picked by it, and "away for N days" (story_recap_aurora.c) reads it against the date. */
        gp->saveTime = (OSTime)portLockstepClock();
#else
        gp->saveTime = OSGetTime();
#endif
        gp->saveCount++;
        gp->flags &= ~GLOBAL_FLAG_LOADED;
        gp->flags &= ~GLOBAL_FLAG_SKIP_MAP_EVENTS;
        gp->resetType = 0;
#if VERSION >= VERSION_US
        gp->resetButtonDown = 0;
        gp->softResetWait = 0;
#endif
#if VERSION >= VERSION_JP
        gp->dvdError = 0;
#endif
        memcpy(&save->data.global, gp, sizeof(GlobalWork));
        memcpy(&save->data.pouch, pouchGetPtr(), sizeof(PouchData));
        memcpy(save->data.deadInfo, fbatGetPointer()->deadInfo, sizeof(save->data.deadInfo));
        memcpy(&save->data.badgeShop, bdsw, sizeof(BadgeShopWork));
        memcpy(&save->data.parlor, yuwp, sizeof(PiantaParlorWork));
        memcpy(&save->data.informant, &_jdt.readFlags, sizeof(_jdt.readFlags));
        save->data.flags &= ~CARD_SAVE_FLAG_EMPTY;
        save->data.flags &= ~CARD_SAVE_FLAG_CORRUPT;
        check_sum(save);
#ifdef TARGET_PC
        portCardExtraSave(slot); /* the save file's id and own settings (cardsave_pc.h) */
        portAreaMapsCardWrite(slot);
        portSharedStorageCardWrite(slot); /* (after the id: a first save gives it) */
#ifdef TTYD_BACKEND_AURORA
        portJournalPinsSaved(slot);
#endif
#endif
    }
}

#ifdef TARGET_PC
/* Online, playing together (port/src/common/statesync_coop_pc.inc): the game as it stands, as cardWrite
 * would save it, made into a slot's GameCube image (PORT_CARD_SLOT_SIZE bytes, the same in every build),
 * nothing written and nothing of the game changed: the copy each guest keeps of the host's adventure.
 * 0 when there's no game to make it from. */
int portCardLiveImage(u8* image) {
    static CardSaveSlot sLive;
    CardSaveSlot* save = &sLive;
    MarioWork* mario = marioGetPtr();
    PartyEntry* party;
    if (gp == NULL || mario == NULL || image == NULL) {
        return 0;
    }
    memset(save, 0, sizeof(CardSaveSlot));
    /* (a trade of places standing: the copy has the party, the worn looks and HP from before it, and nothing of
       the game changes; port/include/port/coop_baton.h) */
    portCoopBatonSaveWorn(1);
    memcpy(&save->data.global, gp, sizeof(GlobalWork));
    save->data.global.savePlayerPos = mario->position;
    party = partyGetPtr(marioGetPartyId());
    save->data.global.savePartyId[0] =
        portCoopBatonSaveId(0, party != NULL ? party->currentMemberId : mario->prevPartyMemberId[0]);
    party = partyGetPtr(marioGetExtraPartyId());
    save->data.global.savePartyId[1] = portCoopBatonSaveId(
        1, portCoopFollowerSaveId(party != NULL ? party->currentMemberId : mario->prevPartyMemberId[1]));
    save->data.global.saveTime = (OSTime)portLockstepClock(); /* (the real clock, as a Save Block's save) */
    save->data.global.flags &= ~(GLOBAL_FLAG_LOADED | GLOBAL_FLAG_SKIP_MAP_EVENTS);
    save->data.global.resetType = 0;
#if VERSION >= VERSION_US
    save->data.global.resetButtonDown = 0;
    save->data.global.softResetWait = 0;
#endif
#if VERSION >= VERSION_JP
    save->data.global.dvdError = 0;
#endif
    memcpy(&save->data.pouch, pouchGetPtr(), sizeof(PouchData));
    portCoopBatonSaveWorn(0); /* (the trade's looks again) */
    memcpy(save->data.deadInfo, fbatGetPointer()->deadInfo, sizeof(save->data.deadInfo));
    memcpy(&save->data.badgeShop, bdsw, sizeof(BadgeShopWork));
    memcpy(&save->data.parlor, yuwp, sizeof(PiantaParlorWork));
    memcpy(&save->data.informant, &_jdt.readFlags, sizeof(_jdt.readFlags));
    save->data.flags &= ~(CARD_SAVE_FLAG_EMPTY | CARD_SAVE_FLAG_CORRUPT);
    check_sum(save);
    return portCardSlotToImage(save, image);
}

/* The newer of a slot's two valid copies (the reads' step 10): the higher save count (each save adds one), the
 * time only on a tie. The GameCube's rule, the later time alone, misjudges a torn write (a crash or power cut
 * between the two copies) whose kept older copy is dated ahead of the new one: 0.5.1 and earlier dated a save by
 * the game clock, which fast-forward runs ahead, where a save now reads the real clock, so the older save loaded.
 * (save_files.cpp's newer-file check counts first the same way.) 0: the first copy, 1: the second. */
static s32 portCardSaveCount[2];
static s32 portCardNewerCopy(void) {
    s32 byTime = !(wp->lastSaveTime1 <= wp->lastSaveTime2) ? 0 : 1;
    s32 pick;
    if (portCardSaveCount[0] == portCardSaveCount[1]) {
        return byTime;
    }
    pick = portCardSaveCount[0] > portCardSaveCount[1] ? 0 : 1;
    printf("[card] file %d: copy %d loaded (save count %d, the other copy's %d; by time alone: copy %d)\n",
           (int)wp->opSlot + 1, (int)pick, (int)portCardSaveCount[pick], (int)portCardSaveCount[!pick], (int)byTime);
    return pick;
}

/* Tests only: $TTYD_TEST_TORN_SAVE=1 makes every save over two valid copies a torn write (tests/port/testpass/
 * saves_torn_copy_*.json): the new save goes to the first copy only, as a crash before the second copy would
 * leave it, dated a day before the kept copy (the 0.5.1 fast-forward case: the older copy dated ahead). Every
 * save, not the first only: a later save over both copies would heal the tear.
 * TRUE: skip the second copy's write. */
static BOOL portCardTornSave(void) {
    static int armed = -1;
    CardSaveSlot* save;
    CardSaveSlot* kept = wp->readBuf; /* (step 8's read: the second copy, the one kept) */
    if (armed < 0) {
        const char* e = getenv("TTYD_TEST_TORN_SAVE");
        armed = e != NULL && e[0] != '\0' && e[0] != '0';
    }
    if (armed != 1 || wp->op != 1 || !wp->validSave2 || wp->writeFirst != 0) {
        return FALSE;
    }
    save = (wp->flags & CARD_FLAG_WRITE_STAGED) ? wp->writeBuf : &wp->data->saves[wp->currSlot];
    if (save->data.flags & CARD_SAVE_FLAG_EMPTY) {
        return FALSE; /* (an erase) */
    }
    save->data.global.saveTime = kept->data.global.saveTime - (OSTime)OS_TIMER_CLOCK * 86400;
    check_sum(save);
    printf("[card] test: torn save, file %d: copy 0 has save count %d, copy 1 keeps save count %d (dated a day "
           "later)\n",
           (int)wp->currSlot + 1, (int)save->data.global.saveCount, (int)kept->data.global.saveCount);
    return TRUE;
}
#endif

/**
 * Step machine for cardWrite/cardCopy/cardErase:
 * mounts and checks the card, rewrites a bad header, checks which of the slot's two copies is valid,
 * and writes the new data to the other copy first and then over the valid one, so a power cut never loses both.
 * Ends by closing the file and unmounting.
 */
static void write_main(void) {
    if (wp->result) {
        wp->op = 8;
        wp->flags |= CARD_FLAG_OP_FAILED;
        wp->flags &= ~CARD_FLAG_OP_BUSY;
    } else if (!(wp->flags & CARD_FLAG_CALL_BUSY)) {
        switch (wp->opStep) {
            case 0:
                memcard_probe();
                break;
            case 1:
                memcard_mount();
                break;
            case 2:
                memcard_check();
                break;
            case 3:
                memcard_open();
                break;
            case 4:
                memcard_read(wp->readBuf, sizeof(CardMetadata), 0);
                break;
            case 5:
                if (!headerCheck()) {
                    make_header();
                    memcard_write(wp->data, sizeof(CardMetadata), 0);
                }
                break;
            case 6:
                memcard_read(wp->readBuf, sizeof(CardSaveSlot), (s32)(sizeof(CardMetadata) + (wp->currSlot * sizeof(CardSaveSlot))));
                break;
            case 7:
                wp->validSave1 = dataCheck();
                break;
            case 8:
                memcard_read(wp->readBuf, sizeof(CardSaveSlot), (s32)(sizeof(CardData) + (wp->currSlot * sizeof(CardSaveSlot))));
                break;
            case 9:
                wp->validSave2 = dataCheck();
                break;
            case 10:
                if (wp->validSave1 && !wp->validSave2) {
                    wp->writeFirst = 1;
                    wp->writeSecond = 0;
                } else {
                    wp->writeFirst = 0;
                    wp->writeSecond = 1;
                }
#ifdef TARGET_PC
                if (portCardTornSave()) {
                    wp->opStep++; /* (no step 11: the second copy keeps the older save) */
                }
#endif
                if (wp->flags & CARD_FLAG_WRITE_STAGED) {
                    memcard_write(wp->writeBuf, sizeof(CardSaveSlot), (s32)(sizeof(CardMetadata) + (wp->currSlot * sizeof(CardSaveSlot)) + (wp->writeFirst * (sizeof(CardSaveSlot) * 4))));
                } else {
                    memcard_write(&wp->data->saves[wp->currSlot], sizeof(CardSaveSlot), (s32)(sizeof(CardMetadata) + (wp->currSlot * sizeof(CardSaveSlot)) + (wp->writeFirst * (sizeof(CardSaveSlot) * 4))));
                }
                break;
            case 11:
                if (wp->flags & CARD_FLAG_WRITE_STAGED) {
                    memcard_write(wp->writeBuf, sizeof(CardSaveSlot), (s32)(sizeof(CardMetadata) + (wp->currSlot * sizeof(CardSaveSlot)) + (wp->writeSecond * (sizeof(CardSaveSlot) * 4))));
                } else {
                    memcard_write(&wp->data->saves[wp->currSlot], sizeof(CardSaveSlot), (s32)(sizeof(CardMetadata) + (wp->currSlot * sizeof(CardSaveSlot)) + (wp->writeSecond * (sizeof(CardSaveSlot) * 4))));
                }
                break;
            case 12:
                memcard_get_serial();
                break;
            case 13:
                memcard_close();
                break;
            case 14:
                memcard_unmount();
                break;
            case 15:
                wp->op = 0;
                wp->flags |= CARD_FLAG_OP_DONE;
                wp->flags |= CARD_FLAG_SERIAL;
                wp->flags &= ~CARD_FLAG_OP_BUSY;
                if (wp->flags & CARD_FLAG_WRITE_STAGED) {
                    wp->flags &= ~CARD_FLAG_WRITE_STAGED;
                    memcpy(&wp->data->saves[wp->currSlot], wp->writeBuf, sizeof(CardSaveSlot));
                }
                break;
        }
        wp->opStep++;
    } else if (CARDGetResultCode(wp->chan) != CARD_RESULT_BUSY && wp->result != CARDGetResultCode(wp->chan)) {
        wp->result = CARDGetResultCode(wp->chan);
        wp->flags &= ~CARD_FLAG_CALL_BUSY;
    }
}

/** Starts rewriting just the save file header (comment, date and settings like sound mode and rumble). */
void PORT_HOOKABLE(cardWriteHeader)(void) {
    if (!(wp->flags & CARD_FLAG_OP_BUSY)) {
        wp->op = 2;
        wp->currSlot = 0;
        wp->opStep = 0;
        wp->result = 0;
        wp->flags |= CARD_FLAG_OP_BUSY;
        wp->flags &= ~(CARD_FLAG_OP_DONE | CARD_FLAG_OP_FAILED);
        wp->flags &= ~CARD_FLAG_WRITE_STAGED;
        make_header();
    }
}

/** Step machine for cardWriteHeader: mount, check, open, write the header block, close, unmount. */
static void write_header_main(void) {
    if (wp->result) {
        wp->op = 8;
        wp->flags |= CARD_FLAG_OP_FAILED;
        wp->flags &= ~CARD_FLAG_OP_BUSY;
    } else if (!(wp->flags & CARD_FLAG_CALL_BUSY)) {
        switch (wp->opStep) {
            case 0:
                memcard_probe();
                break;
            case 1:
                memcard_mount();
                break;
            case 2:
                memcard_check();
                break;
            case 3:
                memcard_open();
                break;
            case 4:
                memcard_write(wp->data, sizeof(CardMetadata), 0);
                break;
            case 5:
                memcard_get_serial();
                break;
            case 6:
                memcard_close();
                break;
            case 7:
                memcard_unmount();
                break;
            case 8:
                wp->op = 0;
                wp->flags |= CARD_FLAG_OP_DONE;
                wp->flags |= CARD_FLAG_SERIAL;
                wp->flags &= ~CARD_FLAG_OP_BUSY;
                break;
        }
        wp->opStep++;
    } else if (CARDGetResultCode(wp->chan) != CARD_RESULT_BUSY && wp->result != CARDGetResultCode(wp->chan)) {
        wp->result = CARDGetResultCode(wp->chan);
        wp->flags &= ~CARD_FLAG_CALL_BUSY;
    }
}

/**
 * Step machine for reading one slot (opSlot): validates both copies
 * and loads the newer valid one into the file image, or marks the slot corrupt (flag 2) if neither is valid.
 * No starter in this file sets its op (3).
 */
static void read_main(void) {
    s32 saveType; // invalid = -1, main = 0, backup = 1

    if (wp->result) {
        wp->op = 8;
        wp->flags |= CARD_FLAG_OP_FAILED;
        wp->flags &= ~CARD_FLAG_OP_BUSY;
    } else if (!(wp->flags & CARD_FLAG_CALL_BUSY)) {
        switch (wp->opStep) {
            case 0:
                memcard_probe();
                break;
            case 1:
                memcard_mount();
                break;
            case 2:
                memcard_check();
                break;
            case 3:
                memcard_open();
                break;
            case 4:
                memcard_read(wp->readBuf, sizeof(CardMetadata), 0);
                break;
            case 5:
                if (!headerCheck()) {
                    wp->flags |= CARD_FLAG_BAD_HEADER;
                }
                break;
            case 6:
                memcard_read(wp->readBuf, 0x4000, (s32)((wp->opSlot * sizeof(CardSaveSlot)) + sizeof(CardMetadata)));
                break;
            case 7:
                wp->validSave1 = dataCheck();
                wp->lastSaveTime1 = ((CardSaveSlot*)wp->readBuf)->data.global.saveTime;
#ifdef TARGET_PC
                portCardSaveCount[0] = ((CardSaveSlot*)wp->readBuf)->data.global.saveCount;
#endif
                break;
            case 8:
                memcard_read(wp->readBuf, 0x4000, (s32)((wp->opSlot * sizeof(CardSaveSlot)) + sizeof(CardData)));
                break;
            case 9:
                wp->validSave2 = dataCheck();
                wp->lastSaveTime2 = ((CardSaveSlot*)wp->readBuf)->data.global.saveTime;
#ifdef TARGET_PC
                portCardSaveCount[1] = ((CardSaveSlot*)wp->readBuf)->data.global.saveCount;
#endif
                break;
            case 10:
                if (wp->validSave1 != 0 && wp->validSave2 != 0) {
#ifdef TARGET_PC
                    saveType = portCardNewerCopy(); /* (the save count first: a torn write's older copy) */
#else
                    if (!(wp->lastSaveTime1 <= wp->lastSaveTime2)) {
                        saveType = 0;
                    } else {
                        saveType = 1;
                    }
#endif
                } else if (wp->validSave1 == 0 && wp->validSave2 != 0) {
                    saveType = 1;
                } else if (wp->validSave1 != 0 && wp->validSave2 == 0) {
                    saveType = 0;
                } else {
                    saveType = -1;
                }
                if (saveType != -1) {
                    memcard_read(&wp->data->saves[wp->opSlot], sizeof(CardSaveSlot), (s32)(sizeof(CardMetadata) + (wp->opSlot * sizeof(CardSaveSlot)) + (saveType * (sizeof(CardSaveSlot) * 4))));
                } else {
                    wp->data->saves[wp->opSlot].data.flags |= CARD_SAVE_FLAG_CORRUPT;
                }
                break;
            case 11:
                memcard_get_serial();
                break;
            case 12:
                memcard_close();
                break;
            case 13:
                memcard_unmount();
                break;
            case 14:
                wp->op = 0;
                wp->flags |= CARD_FLAG_OP_DONE;
                wp->flags |= CARD_FLAG_SERIAL;
                wp->flags &= ~CARD_FLAG_OP_BUSY;
                break;
        }
        wp->opStep++;
    } else if (CARDGetResultCode(wp->chan) != CARD_RESULT_BUSY && wp->result != CARDGetResultCode(wp->chan)) {
        wp->result = CARDGetResultCode(wp->chan);
        wp->flags &= ~CARD_FLAG_CALL_BUSY;
    }
}

/** Starts reading the whole save file from slot A: header and all four slots (file select start-up). */
void PORT_HOOKABLE(cardReadAll)(void) {
    if (!(wp->flags & CARD_FLAG_OP_BUSY)) {
        wp->op = 4;
        wp->opSlot = 0;
        wp->opStep = 0;
        wp->result = 0;
        wp->flags |= CARD_FLAG_OP_BUSY;
        wp->flags &= ~(CARD_FLAG_OP_DONE | CARD_FLAG_OP_FAILED | CARD_FLAG_BAD_HEADER);
        wp->flags &= ~CARD_FLAG_SERIAL;
    }
}

/**
 * Step machine for cardReadAll: loads the header (rebuilding it if corrupt, CARD_FLAG_BAD_HEADER)
 * and takes the sound mode, rumble and last slot settings from it,
 * then for each of the four slots picks the newer valid copy, or marks it corrupt.
 */
static void read_all_main(void) {
    s32 saveType; // invalid = -1, main = 0, backup = 1

    if (wp->result) {
        wp->op = 8;
        wp->flags |= CARD_FLAG_OP_FAILED;
        wp->flags &= ~CARD_FLAG_OP_BUSY;
        return;
    } else if (!(wp->flags & CARD_FLAG_CALL_BUSY)) {
        switch (wp->opStep) {
            case 0:
                memcard_probe();
                break;
            case 1:
                memcard_mount();
                break;
            case 2:
                memcard_check();
                break;
            case 3:
                memcard_open();
                break;
            case 4:
                memcard_read(wp->data, 0x2000, 0);
                break;
            case 5:
                if (!headerCheck2()) {
                    make_header();
                    wp->flags |= CARD_FLAG_BAD_HEADER;
                }
                gp->soundMode = wp->data->metadata.data.soundMode;
                gp->rumbleEnabled = wp->data->metadata.data.rumbleEnabled;
                gp->lastSlot = wp->data->metadata.data.lastSlot;
                break;
            case 6:
                memcard_read(wp->readBuf, 0x4000, (wp->opSlot << 0xE) + 0x2000);
                break;
            case 7:
                wp->validSave1 = dataCheck();
                wp->lastSaveTime1 = ((CardSaveSlot*)wp->readBuf)->data.global.saveTime;
#ifdef TARGET_PC
                portCardSaveCount[0] = ((CardSaveSlot*)wp->readBuf)->data.global.saveCount;
#endif
                break;
            case 8:
                memcard_read(wp->readBuf, 0x4000, (wp->opSlot << 0xE) + 0x12000);
                break;
            case 9:
                wp->validSave2 = dataCheck();
                wp->lastSaveTime2 = ((CardSaveSlot*)wp->readBuf)->data.global.saveTime;
#ifdef TARGET_PC
                portCardSaveCount[1] = ((CardSaveSlot*)wp->readBuf)->data.global.saveCount;
#endif
                break;
            case 10:
                if (wp->validSave1 != 0 && wp->validSave2 != 0) {
#ifdef TARGET_PC
                    saveType = portCardNewerCopy(); /* (the save count first: a torn write's older copy) */
#else
                    if (!(wp->lastSaveTime1 <= wp->lastSaveTime2)) {
                        saveType = 0;
                    } else {
                        saveType = 1;
                    }
#endif
                } else if (wp->validSave1 == 0 && wp->validSave2 != 0) {
                    saveType = 1;
                } else if (wp->validSave1 != 0 && wp->validSave2 == 0) {
                    saveType = 0;
                } else {
                    saveType = -1;
                }
                if (saveType != -1) {
                    memcard_read(&wp->data->saves[wp->opSlot], sizeof(CardSaveSlot), (s32)(sizeof(CardMetadata) + (wp->opSlot * sizeof(CardSaveSlot)) + (saveType * (sizeof(CardSaveSlot) * 4))));
                } else {
                    wp->data->saves[wp->opSlot].data.flags |= CARD_SAVE_FLAG_CORRUPT;
                }
                wp->opSlot++;
                if (wp->opSlot < 4) {
                    wp->opStep = 3;
                }
                break;
            case 11:
                memcard_get_serial();
                break;
            case 12:
                memcard_close();
                break;
            case 13:
                memcard_unmount();
                break;
            case 14:
                wp->op = 0;
                wp->flags |= CARD_FLAG_OP_DONE;
                wp->flags |= CARD_FLAG_SERIAL;
                wp->flags &= ~CARD_FLAG_OP_BUSY;
                break;
        }
        wp->opStep++;
    } else if (CARDGetResultCode(wp->chan) != CARD_RESULT_BUSY && wp->result != CARDGetResultCode(wp->chan)) {
        wp->result = CARDGetResultCode(wp->chan);
        wp->flags &= ~CARD_FLAG_CALL_BUSY;
    }
}

/** Starts creating the save file on the card, replacing any old one (evt_memcard's create, from the file select). */
void PORT_HOOKABLE(cardCreate)(void) {
    if (!(wp->flags & CARD_FLAG_OP_BUSY)) {
        wp->op = 5;
        wp->opStep = 0;
        wp->result = 0;
        wp->flags |= CARD_FLAG_OP_BUSY;
        wp->flags &= ~(CARD_FLAG_OP_DONE | CARD_FLAG_OP_FAILED | CARD_FLAG_BAD_HEADER);
        wp->flags &= ~CARD_FLAG_SERIAL;
        wp->flags &= ~CARD_FLAG_WRITE_STAGED;
    }
}

/**
 * Step machine for cardCreate: deletes any old file, creates a 0x22000-byte file,
 * writes an empty header and slots, then sets the comment,
 * banner and animated icon in the card's directory entry.
 */
static void create_main(void) {
    if (wp->result) {
        wp->op = 8;
        wp->flags |= CARD_FLAG_OP_FAILED;
        wp->flags &= ~CARD_FLAG_OP_BUSY;
    } else if (!(wp->flags & CARD_FLAG_CALL_BUSY)) {
        switch (wp->opStep) {
            case 0:
                memcard_probe();
                break;
            case 1:
                memcard_mount();
                break;
            case 2:
                memcard_check();
                break;
            case 3:
                memcard_delete();
                break;
            case 4:
                memcard_create();
                break;
            case 5:
                make_header();
                make_data();
                memcard_write(wp->data, 0x12000, 0);
                break;
            case 6:
                memcard_write(wp->data->saves, 0x10000, 0x12000);
                break;
            case 7:
                memcard_get_stat();
                break;
            case 8:
                CARDSetCommentAddress(&wp->status, 0);
                CARDSetIconAddress(&wp->status, 0x40);
                CARDSetBannerFormat(&wp->status, CARD_STAT_BANNER_RGB5A3);
                CARDSetIconAnim(&wp->status, CARD_STAT_ANIM_LOOP);
                CARDSetIconFormat(&wp->status, 0, CARD_STAT_ICON_C8);
                CARDSetIconSpeed(&wp->status, 0, CARD_STAT_SPEED_MIDDLE);
                CARDSetIconFormat(&wp->status, 1, CARD_STAT_ICON_NONE);
                CARDSetIconSpeed(&wp->status, 1, CARD_STAT_SPEED_END);
                break;
            case 9:
                memcard_set_stat();
                break;
            case 10:
                memcard_get_serial();
                break;
            case 11:
                memcard_close();
                break;
            case 12:
                memcard_unmount();
                break;
            case 13:
                wp->op = 0;
                wp->flags |= CARD_FLAG_OP_DONE;
                wp->flags |= CARD_FLAG_SERIAL;
                wp->flags &= ~CARD_FLAG_OP_BUSY;
                break;
        }
        wp->opStep++;
    } else if (CARDGetResultCode(wp->chan) != CARD_RESULT_BUSY && wp->result != CARDGetResultCode(wp->chan)) {
        wp->result = CARDGetResultCode(wp->chan);
        wp->flags &= ~CARD_FLAG_CALL_BUSY;
    }
}

/** Starts formatting the card in slot A (evt_memcard's format, offered by the file select for an unusable card). */
void PORT_HOOKABLE(cardFormat)(void) {
    if (!(wp->flags & CARD_FLAG_OP_BUSY)) {
        wp->op = 6;
        wp->opStep = 0;
        wp->result = 0;
        wp->flags |= CARD_FLAG_OP_BUSY;
        wp->flags &= ~(CARD_FLAG_OP_DONE | CARD_FLAG_OP_FAILED | CARD_FLAG_BAD_HEADER);
        wp->flags &= ~CARD_FLAG_SERIAL;
    }
}

/** Step machine for formatting: mount, format, unmount. Unused: cardMain carries its own copy for op 6. */
static inline void format_main(void) {
    if (wp->result != CARD_RESULT_READY) {
        wp->op = 8;
        wp->flags |= CARD_FLAG_OP_FAILED;
        wp->flags &= ~CARD_FLAG_OP_BUSY;
    } else if (!(wp->flags & CARD_FLAG_CALL_BUSY)) {
        switch (wp->opStep) {
            case 0:
                memcard_probe();
                break;

            case 1:
                memcard_mount();
                break;

            case 2:
                memcard_format();
                break;

            case 3:
                memcard_unmount();
                break;

            case 4:
                wp->op = 0;
                wp->flags |= CARD_FLAG_OP_DONE;
                wp->flags &= ~CARD_FLAG_OP_BUSY;
                break;
        }
        wp->opStep++;
    } else if (CARDGetResultCode(wp->chan) != CARD_RESULT_BUSY && wp->result != CARDGetResultCode(wp->chan)) {
        wp->result = CARDGetResultCode(wp->chan);
        wp->flags &= ~CARD_FLAG_CALL_BUSY;
    }
}

/**
 * Step machine for deleting the save file: mount, check, delete, unmount.
 * Unused: cardMain carries its own copy (op 7).
 */
static inline void delete_main(void) {
    if (wp->result != CARD_RESULT_READY) {
        wp->op = 8;
        wp->flags |= CARD_FLAG_OP_FAILED;
        wp->flags &= ~CARD_FLAG_OP_BUSY;
    } else if (!(wp->flags & CARD_FLAG_CALL_BUSY)) {
        switch (wp->opStep) {
            case 0:
                memcard_probe();
                break;

            case 1:
                memcard_mount();
                break;

            case 2:
                memcard_check();
                break;

            case 3:
                memcard_delete();
                break;

            case 4:
                memcard_unmount();
                break;

            case 5:
                wp->op = 0;
                wp->flags |= CARD_FLAG_OP_DONE;
                wp->flags &= ~CARD_FLAG_OP_BUSY;
                break;
        }
        wp->opStep++;
    } else if (CARDGetResultCode(wp->chan) != CARD_RESULT_BUSY && wp->result != CARDGetResultCode(wp->chan)) {
        wp->result = CARDGetResultCode(wp->chan);
        wp->flags &= ~CARD_FLAG_CALL_BUSY;
    }
}

/** Stamps a slot with the save version string and size and its checksums (byte sum and its complement). */
static inline void check_sum(CardSaveSlot* save) {
    s32 i;
    u8* byte;
    u32 checksum;

    strcpy(save->version, version);
    save->size = sizeof(save->data);
    save->checksum1 = (checksum = 0u);
    save->checksum2 = ~0u;

    byte = (u8*)&save->data;
    for (i = 0; i < (s32)sizeof(save->data); i++) {
        checksum += byte[i];
    }
    save->checksum1 = checksum;
    save->checksum2 = ~save->checksum1;
}

/** TRUE if the header just read into the read buffer has matching checksums. */
static inline BOOL headerCheck(void) {
    s32 i;
    s32 checksum;
    u8* byte;
    CardMetadata* metadata;

    metadata = wp->readBuf;
    if (metadata->checksum2 != ~metadata->checksum1) {
        return FALSE;
    } else {
        checksum = 0;
        byte = (u8*)&metadata->data;
        for (i = 0; i < (s32)sizeof(metadata->data); i++) {
            checksum += byte[i];
        }
        if (metadata->checksum1 != checksum) {
            return FALSE;
        } else {
            return TRUE;
        }
    }
}

/** TRUE if the header in the file image has matching checksums (cardReadAll reads it straight there). */
static inline BOOL headerCheck2(void) {
    s32 i;
    s32 checksum;
    u8* byte;
    CardMetadata* metadata;

    metadata = &wp->data->metadata;
    if (metadata->checksum2 != ~metadata->checksum1) {
        return FALSE;
    } else {
        checksum = 0;
        byte = (u8*)&metadata->data;
        for (i = 0; i < (s32)sizeof(metadata->data); i++) {
            checksum += byte[i];
        }
        if (metadata->checksum1 != checksum) {
            return FALSE;
        } else {
            return TRUE;
        }
    }
}

/**
 * TRUE if the slot in the read buffer has the right size, this release's version string and matching checksums,
 * so a save from a different version reads as corrupt.
 */
static inline BOOL dataCheck(void) {
    s32 i;
    u32 checksum;
    u8* byte;
    CardSaveSlot* save;

    save = wp->readBuf;
    if (save->size != sizeof(save->data)) {
        return FALSE;
    } else if (strcmp(save->version, version)) {
        return FALSE;
    } else if (save->checksum2 != ~save->checksum1) {
        return FALSE;
    } else {
        checksum = 0;
        byte = (u8*)&save->data;
        for (i = 0; i < (s32)sizeof(save->data); i++) {
            checksum += byte[i];
        }
        if (save->checksum1 != checksum) {
            return FALSE;
        } else {
            return TRUE;
        }
    }
}

/** Byte sum used as the header checksum. */
static inline u32 header_sum(u8* data, s32 size) {
    s32 i;
    u32 sum;
    sum = 0;
    for (i = 0; i < size; i++) {
        sum += data[i];
    }
    return sum;
}

#if VERSION >= VERSION_DEMO_EU
/** PAL: not inlined; the comment and its date order follow gp->language */
static void make_header(void) {
    CardMetadata* metadata;
    OSCalendarTime td;
    metadata = &cardGetFilePtr()->metadata;
    memset(metadata, 0, sizeof(metadata->data));
#ifdef TARGET_PC
    /* the card's date only: read without moving the lockstep clock (an autosave is one game's alone); the real
       clock's (portLockstepClock), as the GameCube's date is, not the game clock, which fast-forward runs ahead */
    OSTicksToCalendarTime((OSTime)portLockstepClock(), &td);
#else
    OSTicksToCalendarTime(OSGetTime(), &td);
#endif
    switch (gp->language) {
        case 0:
            strcpy(metadata->data.fileName, card_title_jp);
            sprintf(metadata->data.dateString, card_date_jp, td.mon + 1, td.mday);
            break;
        case 1:
        case 6:
            strcpy(metadata->data.fileName, card_title);
            sprintf(metadata->data.dateString, card_date, td.mon + 1, td.mday);
            break;
        case 2:
            strcpy(metadata->data.fileName, card_title);
            sprintf(metadata->data.dateString, card_date_de, td.mday, td.mon + 1);
            break;
        case 3:
            strcpy(metadata->data.fileName, card_title);
            sprintf(metadata->data.dateString, card_date_fr, td.mday, td.mon + 1);
            break;
        case 4:
            strcpy(metadata->data.fileName, card_title);
            sprintf(metadata->data.dateString, card_date_es, td.mday, td.mon + 1);
            break;
        case 5:
            strcpy(metadata->data.fileName, card_title);
            sprintf(metadata->data.dateString, card_date_it, td.mday, td.mon + 1);
            break;
    }
    memcpy(metadata->data.bannerTex, _mariost_banner_tex, sizeof(metadata->data.bannerTex));
    memcpy(metadata->data.iconTex, _mariost_icon_tex, sizeof(metadata->data.iconTex));
    memcpy(metadata->data.iconTlut, _mariost_icon_tlut, sizeof(metadata->data.iconTlut));
    metadata->data.rumbleEnabled = (gp->rumbleEnabled != 0);
    metadata->data.soundMode = (u16)gp->soundMode;
    metadata->data.lastSlot = (u16)gp->lastSlot;
    metadata->checksum1 = 0;
    metadata->checksum2 = ~0u;
    metadata->checksum1 = header_sum((u8*)&metadata->data, sizeof(metadata->data));
    metadata->checksum2 = ~metadata->checksum1;
}
#else
/**
 * Builds the save file header: the "Paper Mario" title
 * and today's date comment shown in the GameCube memory card screen, the banner and icon images, and the sound,
 * rumble and last slot settings, then its checksums.
 */
static inline void make_header(void) {
    CardMetadata* metadata;
    OSCalendarTime td;
    metadata = &cardGetFilePtr()->metadata;
    memset(metadata, 0, sizeof(metadata->data));
    strcpy(metadata->data.fileName, card_title);
#ifdef TARGET_PC
    /* the card's date only: read without moving the lockstep clock (an autosave is one game's alone); the real
       clock's (portLockstepClock), as the GameCube's date is, not the game clock, which fast-forward runs ahead */
    OSTicksToCalendarTime((OSTime)portLockstepClock(), &td);
#else
    OSTicksToCalendarTime(OSGetTime(), &td);
#endif
    sprintf(metadata->data.dateString, card_date, td.mon + 1, td.mday);
    memcpy(metadata->data.bannerTex, _mariost_banner_tex, sizeof(metadata->data.bannerTex));
    memcpy(metadata->data.iconTex, _mariost_icon_tex, sizeof(metadata->data.iconTex));
    memcpy(metadata->data.iconTlut, _mariost_icon_tlut, sizeof(metadata->data.iconTlut));
    metadata->data.rumbleEnabled = (gp->rumbleEnabled != 0);
    metadata->data.soundMode = (u16)gp->soundMode;
    metadata->data.lastSlot = (u16)gp->lastSlot;
    metadata->checksum1 = 0;
    metadata->checksum2 = ~0u;
    metadata->checksum1 = header_sum((u8*)&metadata->data, sizeof(metadata->data));
    metadata->checksum2 = ~metadata->checksum1;
}
#endif

/** Clears the four slots of the file image to erased, checksummed empty saves. */
static inline void make_data(void) {
    CardSaveSlot* save;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i != -1) {
            save = &cardGetFilePtr()->saves[i];
        } else {
            save = wp->writeBuf;
        }
        memset(save, 0, sizeof(save->data));
        save->data.flags |= CARD_SAVE_FLAG_EMPTY;
        check_sum(save);
#ifdef TARGET_PC
        portCardExtraErase(i);
        portAreaMapsCardErase(i);
#endif
    }
}

// Probes slot A and records the result in the card work. The demo also tests a slot B result that it never
// probes. BUG: resultB is never set; the demo binary compares r31, a callee-saved register this function
// never writes, so the slot B branches test whatever the caller left there. The later versions inline it.
static void memcard_probe(void) {
    s32 memSize;
    s32 sectorSize;
    s32 result;
    // the declaration order sets the registers: the demo's out-of-line copy and the inlined copies need opposite orders
#if VERSION <= VERSION_DEMO_JP
    s32 resultB;
    s32 timeout;
    s32 i;
#else
    s32 i;
    s32 timeout;
#endif

    wp->flags |= CARD_FLAG_CALL_BUSY;
    timeout = 1000000;
    i = 0;
    while ((result = CARDProbeEx(0, &memSize, &sectorSize)) == CARD_RESULT_BUSY) {
        if (++i > timeout) {
            result = CARD_RESULT_FATAL_ERROR;
            break;
        }
        timeout = (u32)timeout; // FAKE: no-op self-assignment the target compiles to a register copy; see FAKES.md
    }

    if (result == CARD_RESULT_READY && sectorSize != 0x2000) {
        result = CARD_RESULT_WRONGDEVICE;
    }
    if (result == CARD_RESULT_READY) {
        wp->result = CARD_RESULT_READY;
        wp->chan = 0;
#if VERSION <= VERSION_DEMO_JP
    } else if (resultB == CARD_RESULT_READY) {
        wp->result = CARD_RESULT_READY;
        wp->chan = 1;
#endif
    } else if (result == CARD_RESULT_WRONGDEVICE) {
        wp->result = CARD_RESULT_WRONGDEVICE;
        wp->chan = 0;
#if VERSION <= VERSION_DEMO_JP
    } else if (resultB == CARD_RESULT_WRONGDEVICE) {
        wp->result = CARD_RESULT_WRONGDEVICE;
        wp->chan = 1;
#endif
    } else {
        wp->result = result;
        wp->chan = -1;
    }
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/** Card-removed callback for CARDMountAsync; does nothing. */
static void mountDetachCallback(s32 chan, s32 result) {
    ; // stubbed in retail
}

/**
 * Mount completion: stores the result, treating BROKEN and ENCODING as success
 * so the following check step reports them.
 */
static void mountAttachCallback(s32 chan, s32 result) {
#ifdef TARGET_PC
    portTraceCard("mountAttachCallback", result);
#endif
    wp->result = result;
    if (result == CARD_RESULT_BROKEN || result == CARD_RESULT_ENCODING) {
        wp->result = CARD_RESULT_READY;
    }
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/** Mounts the card in the chosen slot asynchronously, in fast mode. */
static inline void memcard_mount(void) {
    CARDSetFastMode(TRUE);
    wp->flags |= CARD_FLAG_CALL_BUSY;
    CARDMountAsync(wp->chan, wp->workArea, mountDetachCallback, mountAttachCallback);
}

/** Unmounts the card, retrying while busy. */
static inline void memcard_unmount(void) {
    s32 result;
    s32 i;

    wp->flags |= CARD_FLAG_CALL_BUSY;
    i = 0;
    while (result = CARDUnmount(wp->chan), result == CARD_RESULT_BUSY) {
        if (++i > 1000000) {
            result = CARD_RESULT_FATAL_ERROR;
            break;
        }
    }
    wp->result = result;
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/** CARDCheckAsync completion: stores the result and clears the in-flight flag. */
static void checkCallback(s32 chan, s32 result) {
#ifdef TARGET_PC
    portTraceCard("checkCallback", result);
#endif
    wp->result = result;
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/** Checks the card's file system asynchronously. */
static inline void memcard_check(void) {
    wp->flags |= CARD_FLAG_CALL_BUSY;
    CARDCheckAsync(wp->chan, checkCallback);
}

/** CARDFormatAsync completion: stores the result and clears the in-flight flag. */
static void formatCallback(s32 chan, s32 result) {
#ifdef TARGET_PC
    portTraceCard("formatCallback", result);
#endif
    wp->result = result;
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/** Formats the card asynchronously. */
static inline void memcard_format(void) {
    wp->flags |= CARD_FLAG_CALL_BUSY;
    CARDFormatAsync(wp->chan, formatCallback);
}

/** Deletes the save file, retrying while busy; a missing file counts as success. */
static inline void memcard_delete(void) {
    s32 result;
    s32 i;

    wp->flags |= CARD_FLAG_CALL_BUSY;

    i = 0;
    while (result = CARDDelete(wp->chan, card_file_name), result == CARD_RESULT_BUSY) {
        if (++i > 1000000) {
            result = CARD_RESULT_FATAL_ERROR;
            break;
        }
    }

    if (result == CARD_RESULT_NOFILE) {
        result = CARD_RESULT_READY;
    }
    wp->result = result;
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/** CARDCreateAsync completion: stores the result and clears the in-flight flag. */
static void createCallback(s32 chan, s32 result) {
#ifdef TARGET_PC
    portTraceCard("createCallback", result);
#endif
    wp->result = result;
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/** Creates mariost_save_file with room for the header and the eight slot copies (0x22000 bytes). */
static inline void memcard_create(void) {
    wp->flags |= CARD_FLAG_CALL_BUSY;
#ifdef TARGET_PC
    portTraceCard("create size", (s32)(sizeof(CardData) + (sizeof(CardSaveSlot) * 4)));
#endif
    CARDCreateAsync(wp->chan, card_file_name, sizeof(CardData) + (sizeof(CardSaveSlot) * 4), &wp->info, createCallback);
}

/** CARDWriteAsync completion: stores the result and clears the in-flight flag. */
static void writeCallback(s32 chan, s32 result) {
#ifdef TARGET_PC
    portTraceCard("writeCallback", result);
#endif
    wp->result = result;
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/** Writes length bytes at offset in the open save file asynchronously. */
static inline void memcard_write(void* addr, s32 length, s32 offset) {
    wp->flags |= CARD_FLAG_CALL_BUSY;
#ifdef TARGET_PC
    /* PC port: the card keeps the GameCube image (port/include/port/cardsave_pc.h) */
    CARDWriteAsync(&wp->info, portCardWriteImage(addr, length, offset), length, offset, writeCallback);
#else
    CARDWriteAsync(&wp->info, addr, length, offset, writeCallback);
#endif
}

/** CARDReadAsync completion: stores the result and clears the in-flight flag. */
static void readCallback(s32 chan, s32 result) {
#ifdef TARGET_PC
    portTraceCard("readCallback", result);
    portCardReadEnd(result); /* card image -> native buffer */
#endif
    wp->result = result;
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/** Reads length bytes at offset from the open save file asynchronously. */
static inline void memcard_read(void* addr, s32 length, s32 offset) {
    wp->flags |= CARD_FLAG_CALL_BUSY;
#ifdef TARGET_PC
    portCardReadCheckOnly(addr == wp->readBuf); /* a check of a slot's copies: not the file's own block */
    CARDReadAsync(&wp->info, portCardReadBegin(addr, length, offset), length, offset, readCallback);
#else
    CARDReadAsync(&wp->info, addr, length, offset, readCallback);
#endif
}

/** CARDSetStatusAsync completion: stores the result and clears the in-flight flag. */
static void statusCallback(s32 chan, s32 result) {
#ifdef TARGET_PC
    portTraceCard("statusCallback", result);
#endif
    wp->result = result;
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/** Writes the directory entry (comment, banner and icon settings) of the save file asynchronously. */
static inline void memcard_set_stat(void) {
    wp->flags |= CARD_FLAG_CALL_BUSY;
    CARDSetStatusAsync(wp->chan, wp->info.fileNo, &wp->status, statusCallback);
}

/** Reads the save file's directory entry into wp->status, retrying while busy. */
static inline void memcard_get_stat(void) {
    s32 result;
    s32 i;

    wp->flags |= CARD_FLAG_CALL_BUSY;

    i = 0;
    while (result = CARDGetStatus(wp->chan, wp->info.fileNo, &wp->status), result == CARD_RESULT_BUSY) {
        if (++i > 1000000) {
            result = CARD_RESULT_FATAL_ERROR;
            break;
        }
    }
    wp->result = result;
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/** Reads the card's serial number, which memcard_open later compares to spot a swapped card. */
static inline void memcard_get_serial(void) {
    s32 result;
    s32 i;

    wp->flags |= CARD_FLAG_CALL_BUSY;

    i = 0;
    while (result = CARDGetSerialNo(wp->chan, &wp->serialNo), result == CARD_RESULT_BUSY) {
        if (++i > 1000000) {
            result = CARD_RESULT_FATAL_ERROR;
            break;
        }
    }

    wp->result = result;
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/**
 * Opens the save file.
 * If a card was opened before, it first refuses (NOPERM) a card with a different serial number.
 * Finds mariost_save_file in the directory; a file of the wrong layout gives NOFILE.
 * With no file it reports why one cannot be made (INSSPACE, NOENT) or NOFILE when there is room.
 */
static void memcard_open(void) {
    CARDStat stat;
    u64 serialNo;
    s32 byteNotUsed;
    s32 filesNotUsed;
    s32 i;
    s32 fileNo;
    s32 result;

    serialNo = 0;
    wp->flags |= CARD_FLAG_CALL_BUSY;
    if (wp->flags & CARD_FLAG_SERIAL) {
        i = 0;
        while (result = CARDGetSerialNo(wp->chan, &serialNo), result == -1) {
            if (++i > 1000000) {
                result = CARD_RESULT_FATAL_ERROR;
                break;
            }
        }
        if (result != 0) {
            wp->result = result;
            wp->flags &= ~CARD_FLAG_CALL_BUSY;
            return;
        }
        if (serialNo != wp->serialNo) {
            wp->result = CARD_RESULT_NOPERM;
            wp->flags &= ~CARD_FLAG_CALL_BUSY;
            return;
        }
    }
    for (fileNo = 0; fileNo < 127; fileNo++) {
        i = 0;
        while (result = CARDGetStatus(wp->chan, fileNo, &stat), result == CARD_RESULT_BUSY) {
            if (++i > 1000000) {
                result = CARD_RESULT_FATAL_ERROR;
                break;
            }
        }
        if ((result != CARD_RESULT_NOFILE) && (result != CARD_RESULT_NOPERM)) {
            if (result == CARD_RESULT_READY) {
                if (!strcmp(stat.fileName, card_file_name)) {
                    if ((stat.commentAddr == 0) && (stat.iconAddr == 0x40) && (stat.length == 0x22000)) {
                        wp->fileNo = fileNo;
                        break;
                    } else {
                        wp->fileNo = fileNo;
                        wp->result = CARD_RESULT_NOFILE;
                        wp->flags &= ~CARD_FLAG_CALL_BUSY;
                        return;
                    }
                }
            } else {
                if ((result == CARD_RESULT_FATAL_ERROR) || (result == CARD_RESULT_NOCARD)) {
                    wp->result = result;
                    wp->flags &= ~CARD_FLAG_CALL_BUSY;
                    return;
                }
            }
        }
    }
    if (fileNo >= 127) {
        i = 0;
        while (result = CARDFreeBlocks(wp->chan, &byteNotUsed, &filesNotUsed), result == CARD_RESULT_BUSY) {
            if (++i > 1000000) {
                result = CARD_RESULT_FATAL_ERROR;
                break;
            }
        }
        if (result != 0) {
            wp->result = result;
            wp->flags &= ~CARD_FLAG_CALL_BUSY;
            return;
        }
        if (byteNotUsed < 0x22000) {
            wp->result = CARD_RESULT_INSSPACE;
            wp->flags &= ~CARD_FLAG_CALL_BUSY;
            return;
        }
        if (filesNotUsed < 1) {
            wp->result = CARD_RESULT_NOENT;
            wp->flags &= ~CARD_FLAG_CALL_BUSY;
            return;
        }
        wp->result = -4;
        wp->flags &= ~CARD_FLAG_CALL_BUSY;
        return;
    }
    i = 0;
    while (result = CARDOpen(wp->chan, card_file_name, &wp->info), result == CARD_RESULT_BUSY) {
        if (++i > 1000000) {
            result = CARD_RESULT_FATAL_ERROR;
            break;
        }
    }
    wp->result = result;
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

/** Closes the save file, retrying while busy. */
static inline void memcard_close(void) {
    s32 result;
    s32 i;

    wp->flags |= CARD_FLAG_CALL_BUSY;

    i = 0;
    while (result = CARDClose(&wp->info), result == CARD_RESULT_BUSY) {
        if (++i > 1000000) {
            result = CARD_RESULT_FATAL_ERROR;
            break;
        }
    }

    wp->result = result;
    wp->flags &= ~CARD_FLAG_CALL_BUSY;
}

#ifdef PORT_MODS
#include "port/hooks/src_manager_cardmgr.inc"
#endif
