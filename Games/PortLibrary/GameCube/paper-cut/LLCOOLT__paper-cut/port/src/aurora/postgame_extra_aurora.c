/* More after the story (port/include/port/postgame_extra.h): the pieces'
 * start-up and frame, and the game messages they add, in the menu language
 * (English online and in replays, so every game of a session reads alike).
 * From postgame_aurora.c's portPostgameInit. */
#include "port/wrapped.h"
#include "port/statesync.h"
#include "port/postgame_extra.h"
#include "port/world_people.h"
#include "port/playbill.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/online.h"
#include "port/replay.h"
#include "port/tr.h"
#include "port/luigi.h"
#include "port/tattles_plus.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* --- texts ---------------------------------------------------------------- */

/* (17 features add lists now; at 16 the last to come, the Box Office usher's (added at its first frame), was dropped
   and his talk's choice read "No messages.", placement rows place_gor_03) */
#define TEXT_LISTS 32
static struct {
    const PortPgText* texts;
    int count;
} sLists[TEXT_LISTS];
static int sListCount;
static int sTextsLang = -2, sTextsOnline = -1;

const char* portPgTr(const char* english) {
    if (portStateSyncOn() || portReplayActive() || (portTrLanguage() == 5 && PORT_GAME_ID[3] != 'J')) {
        return english;
    }
    /* (a game message: the pick's name is put in once, by msgSearch as it is looked up; portTr's
     * would be swapped back there) */
    return portTrMessage(english); /* (the release's font form: the JP font's own kanji) */
}

static void setOne(const PortPgText* t) {
    static char sChoice[512];
    if (t->kind == 1) {
        portModsSetMessage(t->tag, portGameLayout(portPgTr(t->english), 30, 3));
    } else if (t->kind == 2 || t->kind == 3) {
        /* "<select default cancel width height>" and an option a line: the options split by '|' */
        char opts[8][64];
        const char* p = t->english;
        int n = 0, i, widest = 0, at;
        while (*p != '\0' && n < 8) {
            const char* bar = strchr(p, '|');
            const size_t len = bar != NULL ? (size_t)(bar - p) : strlen(p);
            char en[64];
            snprintf(en, sizeof(en), "%.*s", (int)len, p);
            snprintf(opts[n], sizeof(opts[n]), "%s", portPgTr(en));
            {
                /* (its width in letters: a kana or kanji two, an accented letter one; glitz_career_aurora.c's
                   selectText) */
                const unsigned char* c;
                int w = 0;
                for (c = (const unsigned char*)opts[n]; *c != 0; c++) {
                    w += (*c & 0xC0) == 0x80 ? 0 : *c >= 0xE0 ? 2 : 1;
                }
                widest = w > widest ? w : widest;
            }
            n++;
            p = bar != NULL ? bar + 1 : p + len;
        }
        /* (its top 999: msgdrv's portSelectPlace puts it clear of the question's bubble every frame; a top worked out
           from the row count covered a two-line question's second line on a phone, r60 gc2_look_phone) */
        /* (its width: 18 a letter and 90 round them, as selectText's, up to 540 of the 608: 13 a letter and 60 cut
           "Never mind" to "Never mina" at its right edge, gc2 08_train, r62_gc2) */
        /* (kind 3: its fifth number 999, the list clear of Mario, msgdrv's PORT_SELECT_X_RIGHT) */
        at = snprintf(sChoice, sizeof(sChoice), t->kind == 3 ? "<select 0 %d %d %d 999>" : "<select 0 %d %d %d>", n - 1,
                      90 + widest * 18 > 540 ? 540 : 90 + widest * 18, 999);
        for (i = 0; i < n && at < (int)sizeof(sChoice); i++) {
            at += snprintf(sChoice + at, sizeof(sChoice) - (size_t)at, "\n%s", opts[i]);
        }
        portModsSetMessage(t->tag, sChoice);
    } else {
        portModsSetMessage(t->tag, portPgTr(t->english));
    }
}

static void setAll(void) {
    int l, i;
    for (l = 0; l < sListCount; l++) {
        for (i = 0; i < sLists[l].count; i++) {
            setOne(&sLists[l].texts[i]);
        }
    }
}

void portPgAddTexts(const PortPgText* texts, int count) {
    if (sListCount < TEXT_LISTS) {
        sLists[sListCount].texts = texts;
        sLists[sListCount].count = count;
        sListCount++;
        sTextsLang = -2; /* set at the next frame */
    } else {
        printf("[postgame] text lists full (%d): %s and the rest of its list not set\n", TEXT_LISTS,
               count > 0 && texts != NULL ? texts[0].tag : "?");
        fflush(stdout);
    }
}

int portPgRestoreText(const char* tag) {
    int l, i;
    if (tag == NULL) {
        return 0;
    }
    for (l = 0; l < sListCount; l++) {
        for (i = 0; i < sLists[l].count; i++) {
            if (strcmp(sLists[l].texts[i].tag, tag) == 0) {
                setOne(&sLists[l].texts[i]);
                return 1;
            }
        }
    }
    return 0;
}

/* --- tests ----------------------------------------------------------------- */

static int countOf(const char* text, const char* name) {
    int n = 0;
    const size_t len = strlen(name);
    for (; text != NULL && (text = strstr(text, name)) != NULL; text += len) {
        n++;
    }
    return n;
}

/* $TTYD_PLAY_AS_MSG_TEST=<tag>,<tag>...: once in the game, each of these game messages (Paper Cut's own: the Pit's
 * Whacka, the second Tattles, the PM64 bosses' hints...) as msgSearch gives it, with how often it names the Play as
 * pick and Mario (English): the pick's name is put in once, as the message is looked up (portPgTr: a message made
 * with portTr's swap was swapped back there, so Peach's Whacka Tattle said "Mario") */
static void msgTest(void) {
    static int sDone;
    char tags[512];
    char* tag;
    const char* env = getenv("TTYD_PLAY_AS_MSG_TEST");
    if (sDone || env == NULL || gp == NULL || seqGetSeq() != SEQ_GAME) {
        return;
    }
    sDone = 1;
    snprintf(tags, sizeof(tags), "%s", env);
    for (tag = strtok(tags, ","); tag != NULL; tag = strtok(NULL, ",")) {
        const char* text = msgSearch(tag);
        const char* pick = portPlayAsName();
        printf("[play-as] message %s: %s %d, Mario %d\n", tag, pick, countOf(text, pick),
               strcmp(pick, "Mario") == 0 ? countOf(text, pick) : countOf(text, "Mario"));
    }
    fflush(stdout);
}

/* --- the frame ------------------------------------------------------------- */

static void frameHook(void) {
    const int lang = portTrLanguage();
    const int online = portStateSyncOn() || portReplayActive();
    if (lang != sTextsLang || online != sTextsOnline) {
        sTextsLang = lang;
        sTextsOnline = online;
        setAll();
    }
    msgTest();
    portPitWhackaFrame();
    portExhibitionFrame();
    portPgMoreFrame();
    portPlaybillUsherFrame(); /* (the Box Office's usher: port/playbill.h) */
    portRestorationsFrame();
}

void portPostgameExtraInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portPitWhackaRegister();
    portExhibitionRegister();
    portCurtainInit(); /* the curtain call and the Wrapped card (port/include/port/wrapped.h) */
    portNpcTattlesRegister(); /* (Goombella's Tattles of our NPCs: everyone's, not only the post-game's) */
    portTattlesPlusInit();    /* (the Lab tattles_plus: port/include/port/tattles_plus.h) */
    portWorldPeopleInit();    /* (the guide, the partners at home, the album, the heads-up, field studies) */
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
