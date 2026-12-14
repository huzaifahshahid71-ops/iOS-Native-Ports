/* Side jobs in the world (port/include/port/side_jobs.h): what they share. The gate, their game messages (set
 * again as the language changes, through the post-game's list: portPgAddTexts), the ones made at a talk, the
 * notices, and the frame hook that runs each job's frame. */
#include "port/side_jobs.h"
#include "port/b2_adventure.h"
#include "side_jobs_int.h"
#include "port/date_seed.h"
#include "port/discover.h"
#include "port/hook_list.h"
#include "port/open_world.h"
#include "port/playmodes.h"
#include "port/mod_host.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

#include <stdio.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* a side job's default: off for the ones that pay or add people and fights to the story's world (a new install plays as
   the original), on for the rest (side_jobs.cpp declares the same) */
static int sideJobDefault(const char* key) {
    static const char* const kOff[] = {"parlor_league", "zess_orders", "photo_jobs", "wanted_posters", "treasure_maps"};
    size_t i;
    for (i = 0; i < sizeof(kOff) / sizeof(kOff[0]); i++) {
        if (strcmp(key, kOff[i]) == 0) {
            return 0;
        }
    }
    return 1;
}

int portSideJobOn(const char* key) {
    int* v = portSettingsDeclare(key, sideJobDefault(key), 0, 1);
    return v != NULL && *v != 0 && gp != NULL && pouchGetPtr() != NULL && !portStateSyncOn() &&
           !portReplayActive();
}

/* --- texts -------------------------------------------------------------------------------------------------- */

const char* sjTr(const char* english) {
    return portPgTr(english);
}

void sjSay(const char* tag, const char* text, const char* end) {
    char out[1200];
    snprintf(out, sizeof(out), "%s%s", portGameLayout(text, 30, 3), end != NULL ? end : "");
    portModsSetMessage(tag, out);
}

void sjChoice(const char* tag, const char* const* rows, int n) {
    char text[1024];
    int i, widest = 0, at;
    for (i = 0; i < n; i++) {
        const unsigned char* c;
        int w = 0;
        for (c = (const unsigned char*)sjTr(rows[i]); *c != 0; c++) {
            w += (*c & 0xC0) == 0x80 ? 0 : *c >= 0xE0 ? 2 : 1; /* (a kana or kanji two letters wide) */
        }
        widest = w > widest ? w : widest;
    }
    /* (as the post-game's choices: 18 a letter and 90 round them, up to 540; its top 999, clear of the question) */
    at = snprintf(text, sizeof(text), "<select 0 %d %d 999>", n - 1, 90 + widest * 18 > 540 ? 540 : 90 + widest * 18);
    for (i = 0; i < n && at < (int)sizeof(text); i++) {
        at += snprintf(text + at, sizeof(text) - (size_t)at, "\n%s", sjTr(rows[i]));
    }
    portModsSetMessage(tag, text);
}

const char* sjPlaceName(const char* area, char* out, int size) {
    char tag[40];
    const char* none;
    const char* text;
    if (area == NULL || area[0] == '\0' || size <= 0) {
        return NULL;
    }
    none = msgSearch("pc_sj_no_such_message"); /* (what msgSearch gives for a tag it hasn't) */
    snprintf(tag, sizeof(tag), "menu_monosiri_%s", area);
    text = msgSearch(tag);
    if (text == NULL || text == none || text[0] == '\0') {
        return NULL;
    }
    portTextFromGame(text, out, (size_t)size);
    return out;
}

int sjWord(int gsw) {
    return swByteGet(gsw) | swByteGet(gsw + 1) << 8;
}

void sjSetWord(int gsw, int value) {
    swByteSet(gsw, value & 0xFF);
    swByteSet(gsw + 1, (value >> 8) & 0xFF);
}

int sjDay(void) {
    return (int)portDateDay();
}

int sjWeek(void) {
    return ((int)portDateDay() + 3) / 7; /* (1970-01-01 was a Thursday: weeks from Monday) */
}

/* --- notices ------------------------------------------------------------------------------------------------ */

#define NOTICES 4
#define NOTICE_FRAMES 300
static char sNotice[NOTICES][256];
static int sNotices, sNoticeAge;

void sjNotice(const char* text) {
    if (sNotices >= NOTICES) {
        return;
    }
    snprintf(sNotice[sNotices], sizeof(sNotice[0]), "%s", portUiGameTextMade(text));
    printf("[sidejobs] notice: %s\n", text);
    fflush(stdout);
    sNotices++;
}

static void noticeFrame(void) {
    if (sNotices == 0) {
        return;
    }
    if (++sNoticeAge > NOTICE_FRAMES) {
        memmove(&sNotice[0], &sNotice[1], (size_t)(sNotices - 1) * sizeof(sNotice[0]));
        sNotices--;
        sNoticeAge = 0;
        return;
    }
    portUiPostNotice("side-job", PORT_UI_AT_TOP, sNoticeAge == 1 ? PORT_UI_SOUND : 0, sNotice[0]);
}

/* --- the frame ---------------------------------------------------------------------------------------------- */

static void frameHook(void) {
    static int sRegistered;
    if (!sRegistered) {
        sRegistered = 1;
        portPgAddTexts(kParlorTexts, kParlorTextCount);
        portPgAddTexts(kReadingTexts, kReadingTextCount);
        portPgAddTexts(kZessTexts, kZessTextCount);
        portPgAddTexts(kPhotoTexts, kPhotoTextCount);
        portPgAddTexts(kWantedTexts, kWantedTextCount);
        portPgAddTexts(kTreasureTexts, kTreasureTextCount);
        portPgAddTexts(kMushTexts, kMushTextCount);
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME) {
        return;
    }
    noticeFrame();
    portParlorLeagueFrame();
    portPhotoJobsFrame();
    portWantedFrame();
    portTreasureMapsFrame();
    portPrinceMushFrame();
    {
        /* Things to try: each side job ready once this file can use it (port/include/port/discover.h) */
        static unsigned sTick;
        if ((++sTick % 300) == 0) {
            if (portSideJobOn("zess_orders") && swGet(GSWF_GOR01_LENS_DELIVERED)) {
                portDiscoverReady("zess_orders");
            }
            if (portSideJobOn("rando_readings") && portOpenOn()) {
                portDiscoverReady("rando_readings");
            }
            if (portSideJobOn("chapter_boards") && portChapterSelectUnlocked()) {
                portDiscoverReady("chapter_boards");
            }
        }
    }
}

void portSideJobsInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portWantedInit();
}
