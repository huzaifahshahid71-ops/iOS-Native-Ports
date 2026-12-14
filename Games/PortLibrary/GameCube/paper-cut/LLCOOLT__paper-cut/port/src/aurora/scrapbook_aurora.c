/* The Scrapbook and the Adventure in numbers (port/include/port/scrapbook.h): two Labs, "scrapbook" and
 * "adventure_numbers".
 *
 * The moments: a table of story values (GSW 0: a boss down, a chapter's end, back in Rogueport after the
 * credits), and the pouch's Crystal Stars and partners. Each fires as it goes from not yet to done while a file is
 * played (the first look at a file, a load, a game over: taken as they are, nothing fires); a picture waits until
 * the field is up and steady (no Start menu, no fade, no map loading, no battle) and is taken from the picture as
 * shown (aurora_capture_picture), made small on the capture's thread, saved as a PNG beside the book. A picture
 * that came back black (a fade the checks didn't see) is taken again a little later.
 *
 * The numbers: each frame, what the lifetime stats (port/include/port/stats.h) added since the last, in the
 * chapter the story is in; coins spent from the pouch's coins going down; the partner out in the field gets the
 * partner moves a battle added. The card comes up at a chapter's end once its picture is taken.
 *
 * The book (book.txt): "name=", "hw <story>" (the furthest seen), "c <chapter> ..." and "pic ..." lines. A new
 * game in the slot (another name, or the story at 0) starts a new book; a save from before the furthest point
 * (and the story not finished) drops what came after it. */
#include "port/scrapbook.h"
#include "port/progress_hub.h"
#include "port/discover.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/hook_list.h"
#include "port/labs.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/mod_host.h"
#include "port/pause_settings.h"
#include "port/photo.h"
#include "port/platform.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/stats.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/title_cast.h" /* portCrystalStarDisp: a postcard's stamp */
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/fadedrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "driver/windowdrv.h"
#include "evt/evt_story.h"
#include "icon_ids.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "pmario_sound.h"
#include "system.h"
#include "win/win_main.h"
#include <aurora/picture.h>
#include <dolphin/pad.h>
#include <SDL3/SDL_atomic.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_surface.h>
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PIC_W 320
#define PIC_H_MAX 320
#define MAX_PICS 96      /* a file's pictures at most (the table has about 35) */
#define MAX_PEND 8
#define STEADY_PIC 40    /* frames the field has been steady before a picture */
#define STEADY_CARD 30   /* and before the card */
#define CARD_ENTER 14
#define CARD_LEAVE 12
#define CARD_SETTLE 30   /* frames before a press puts it away */
#define CARD_LIFE 1200   /* and it goes on its own (20 seconds) */
#define CHAPTERS 10      /* the prologue, chapters 1 to 8, the epilogue (portStatsChapter) */
#define WHOLE 10         /* the whole adventure's card */

static int labPics(void) {
    return portLabOn("scrapbook");
}
static int labNumbers(void) {
    return portLabOn("adventure_numbers");
}
/* Postcards (the setting "postcards", on by default; Experimental "postcards"): at each chapter's end a postcard
 * of it, from a picture the player took in that chapter (photo mode's, a screenshot's: portPostcardPhoto) or, with
 * none, a still of the chapter's end taken as the Scrapbook's are; kept in the book (post lines), shown in the
 * Journal's Scrapbook, with a notice as it comes */
static int postOn(void) {
    static int* sKey;
    if (sKey == NULL) {
        sKey = portSettingsDeclare("postcards", 1, 0, 1);
    }
    return portLabOn("postcards") && sKey != NULL && *sKey != 0;
}

/* --- the moments --- */

enum { K_JOIN, K_STAR, K_BOSS, K_END, K_HOME, K_POST /* a postcard's still (arg: the chapter) */ };

typedef struct Moment {
    short story;
    unsigned char kind;
    unsigned char pic; /* a picture (0: the card only: another row takes the picture of the same moment) */
    short arg;         /* the boss's unit kind, the chapter */
} Moment;

static const Moment kStory[] = {
    {STORY_STG0_END_TO_STAGE_1, K_BOSS, 1, UNIT_BLOOPER},
    {STORY_STG0_END_TO_STAGE_1, K_END, 0, 0},
    {STORY_STG1_17_FATHER_AND_SON_REUNITED, K_BOSS, 1, UNIT_HOOKTAIL},
    {STORY_STG1_END_TO_STAGE_2, K_END, 1, 1},
    {STORY_STG2_25_AFTER_THE_BOSS_BATTLE, K_BOSS, 1, UNIT_MAGNUS},
    {STORY_STG2_END_TO_GLITZVILLE, K_END, 1, 2},
    {STORY_STG3_30_NEW_CHAMPION, K_BOSS, 1, UNIT_RAWK_HAWK},
    {STORY_STG3_33_PEACH_THE_SECRET_WEAPON, K_BOSS, 1, UNIT_MACHO_GRUBBA},
    {STORY_STG3_END_TO_STAGE_4, K_END, 1, 3},
    {STORY_STG4_15_02_BACK_TO_NORMAL, K_BOSS, 1, UNIT_DOOPLISS_CHAPTER4_FIGHT2},
    {STORY_STG4_END_OFF_TO_THE_KEYS, K_END, 1, 4},
    {STORY_STG5_34_KICKED_OFF, K_BOSS, 1, UNIT_CORTEZ},
    {STORY_STG5_43_X_NAUTS_RETREAT, K_BOSS, 1, UNIT_LORD_CRUMP_CHAPTER5},
    {STORY_STG5_END_THE_TRAIN_LEAVES, K_END, 1, 5},
    {STORY_STG6_48_01_ARRIVING_AT_POSHLEY, K_BOSS, 1, UNIT_SMORG},
    {STORY_STG6_END_ULTRA_HAMMER, K_END, 1, 6},
    {STORY_STG7_20_LORD_CRUMP_DEFEATED, K_BOSS, 1, UNIT_MAGNUS2_0},
    {STORY_STG7_END_TO_THE_LAST_DUNGEON, K_END, 1, 7},
    {STORY_STG8_05_STAR_KEY_SLOT, K_BOSS, 1, UNIT_GLOOMTAIL},
    {STORY_STG8_16_SHADOW_QUEEN, K_BOSS, 1, UNIT_GRODUS},
    {STORY_STG8_END_AFTER_THE_BATTLE, K_BOSS, 1, UNIT_SHADOW_QUEEN_DEMON},
    {STORY_STG8_END_AFTER_THE_BATTLE, K_END, 0, 8},
    {STORY_STG9_02_RETURN_TO_ROGUEPORT, K_HOME, 1, 0},
};
#define STORY_ROWS ((int)(sizeof(kStory) / sizeof(kStory[0])))
#define STORY_DONE STORY_STG9_02_RETURN_TO_ROGUEPORT

static const int kStars[7] = {ITEM_DIAMOND_STAR, ITEM_EMERALD_STAR, ITEM_GOLD_STAR, ITEM_RUBY_STAR,
                              ITEM_SAPPHIRE_STAR, ITEM_GARNET_STAR, ITEM_CRYSTAL_STAR};

/* --- the book --- */

typedef struct Chap {
    long long frames;
    int stylish, superguards, coins, battles;
    int partner[8]; /* partner moves, by partner (1 Goombella .. 7 Ms. Mowz) */
    int done;       /* its end reached */
} Chap;

typedef struct Pic {
    short story; /* when it was taken (the order in the book) */
    unsigned char kind, chapter;
    short arg;
    char file[32];
} Pic;

static struct {
    char key[16];  /* "file1".."file4", "guest"; "" none read */
    char name[20]; /* the file's player's name */
    char dir[700];
    int hw;
    Chap ch[CHAPTERS];
    int pics;
    Pic pic[MAX_PICS];
    char post[CHAPTERS][32];          /* each chapter's postcard picture ("" none) */
    unsigned char postMine[CHAPTERS]; /* 1: the player's own picture, 0: a still of the chapter's end */
    int dirty;
} sBook;

static void bookPath(char* out, size_t size) {
    snprintf(out, size, "%s/book.txt", sBook.dir);
}

static void picPath(const char* file, char* out, size_t size) {
    snprintf(out, size, "%s/%s", sBook.dir, file);
}

static void makeDirs(void) {
    char dir[700];
    snprintf(dir, sizeof(dir), "%s/Scrapbook", portPracticeUserDir());
    portMkdir(dir);
    snprintf(dir, sizeof(dir), "%s/Scrapbook/%s", portPracticeUserDir(), PORT_GAME_ID);
    portMkdir(dir);
    portMkdir(sBook.dir);
}

static void bookSave(void) {
    char path[760];
    FILE* f;
    int c, i;
    if (sBook.key[0] == '\0' || !sBook.dirty) {
        return;
    }
    makeDirs();
    bookPath(path, sizeof(path));
    f = portFileWriteOpen(path, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut's Scrapbook and Adventure in numbers (port/include/port/scrapbook.h)\n");
    fprintf(f, "name=%s\nhw %d\n", sBook.name, sBook.hw);
    for (c = 0; c < CHAPTERS; c++) {
        const Chap* h = &sBook.ch[c];
        fprintf(f, "c %d %lld %d %d %d %d", c, h->frames, h->stylish, h->superguards, h->coins, h->battles);
        for (i = 1; i < 8; i++) {
            fprintf(f, " %d", h->partner[i]);
        }
        fprintf(f, " %d\n", h->done);
    }
    for (i = 0; i < sBook.pics; i++) {
        const Pic* p = &sBook.pic[i];
        fprintf(f, "pic %d %d %d %d %s\n", p->story, p->kind, p->arg, p->chapter, p->file);
    }
    for (c = 0; c < CHAPTERS; c++) {
        if (sBook.post[c][0] != '\0') {
            fprintf(f, "post %d %d %s\n", c, sBook.postMine[c], sBook.post[c]);
        }
    }
    portFileWriteCloseQuick(f, path);
    sBook.dirty = 0;
}

static void dropPic(int i) {
    char path[760];
    picPath(sBook.pic[i].file, path, sizeof(path));
    portRemove(path);
    memmove(&sBook.pic[i], &sBook.pic[i + 1], (size_t)(sBook.pics - i - 1) * sizeof(Pic));
    sBook.pics--;
    sBook.dirty = 1;
}

/* chapter c's postcard and the picture the player took for it gone */
static void dropPost(int c) {
    char file[32], path[760];
    if (sBook.post[c][0] != '\0') {
        picPath(sBook.post[c], path, sizeof(path));
        portRemove(path);
        sBook.post[c][0] = '\0';
        sBook.postMine[c] = 0;
        sBook.dirty = 1;
    }
    snprintf(file, sizeof(file), "shot_%d.png", c);
    picPath(file, path, sizeof(path));
    if (portPathKind(path) != 0) {
        portRemove(path);
    }
}

static void bookClear(void) {
    int c;
    while (sBook.pics > 0) {
        dropPic(sBook.pics - 1);
    }
    for (c = 0; c < CHAPTERS; c++) {
        dropPost(c);
    }
    memset(sBook.ch, 0, sizeof(sBook.ch));
    sBook.hw = 0;
    sBook.dirty = 1;
}

/* the book of key (a file's or the guest's) for the player name, the story where it is now */
static void bookLoad(const char* key, const char* name, int story) {
    char path[760], line[200];
    int sameName = 1;
    FILE* f;
    bookSave();
    memset(&sBook, 0, sizeof(sBook));
    snprintf(sBook.key, sizeof(sBook.key), "%s", key);
    snprintf(sBook.name, sizeof(sBook.name), "%s", name);
    snprintf(sBook.dir, sizeof(sBook.dir), "%s/Scrapbook/%s/%s", portPracticeUserDir(), PORT_GAME_ID, key);
    bookPath(path, sizeof(path));
    if ((f = portFopen(path, "r")) != NULL) {
        while (fgets(line, sizeof(line), f) != NULL) {
            int c, n, a[13];
            long long frames;
            char file[40];
            line[strcspn(line, "\r\n")] = '\0';
            if (strncmp(line, "name=", 5) == 0) {
                sameName = strcmp(line + 5, name) == 0;
            } else if (sscanf(line, "hw %d", &n) == 1) {
                sBook.hw = n;
            } else if (sscanf(line, "c %d %lld %d %d %d %d %d %d %d %d %d %d %d %d", &c, &frames, &a[0], &a[1],
                              &a[2], &a[3], &a[4], &a[5], &a[6], &a[7], &a[8], &a[9], &a[10], &a[11]) == 14) {
                if (c >= 0 && c < CHAPTERS) {
                    Chap* h = &sBook.ch[c];
                    int i;
                    h->frames = frames;
                    h->stylish = a[0];
                    h->superguards = a[1];
                    h->coins = a[2];
                    h->battles = a[3];
                    for (i = 1; i < 8; i++) {
                        h->partner[i] = a[3 + i];
                    }
                    h->done = a[11];
                }
            } else if (sscanf(line, "pic %d %d %d %d %39s", &a[0], &a[1], &a[2], &a[3], file) == 5 &&
                       sBook.pics < MAX_PICS && strchr(file, '/') == NULL && strchr(file, '\\') == NULL) {
                Pic* p = &sBook.pic[sBook.pics++];
                p->story = (short)a[0];
                p->kind = (unsigned char)a[1];
                p->arg = (short)a[2];
                p->chapter = (unsigned char)(a[3] >= 0 && a[3] < CHAPTERS ? a[3] : 0);
                snprintf(p->file, sizeof(p->file), "%s", file);
            } else if (sscanf(line, "post %d %d %39s", &a[0], &a[1], file) == 3 && a[0] >= 0 && a[0] < CHAPTERS &&
                       strchr(file, '/') == NULL && strchr(file, '\\') == NULL) {
                snprintf(sBook.post[a[0]], sizeof(sBook.post[a[0]]), "%s", file);
                sBook.postMine[a[0]] = (unsigned char)(a[1] != 0);
            }
        }
        fclose(f);
    }
    if (!sameName || story == 0) {
        bookClear(); /* another game begun in the slot */
        printf("[scrapbook] new book for %s\n", key);
    } else if (story < sBook.hw && sBook.hw < STORY_DONE) {
        /* an earlier save of the same game: what came after it never happened */
        const int now = portStatsChapter(story);
        int c, i;
        for (i = sBook.pics - 1; i >= 0; i--) {
            if (sBook.pic[i].story > story) {
                dropPic(i);
            }
        }
        for (c = now + 1; c < CHAPTERS; c++) {
            memset(&sBook.ch[c], 0, sizeof(Chap));
        }
        for (i = 0; i < STORY_ROWS; i++) {
            if (kStory[i].kind == K_END && kStory[i].story > story && kStory[i].arg >= 0 && kStory[i].arg < CHAPTERS) {
                dropPost(kStory[i].arg); /* (its end not reached in this save: its postcard hasn't come yet) */
            }
        }
        sBook.ch[now].done = 0;
        sBook.hw = story;
        sBook.dirty = 1;
    }
    if (story > sBook.hw) {
        sBook.hw = story;
        sBook.dirty = 1;
    }
    fflush(stdout);
}

/* --- names, in the game's text (its encoding), its tags taken out --- */

static void plain(const char* s, char* out, size_t size) {
    size_t n = 0;
    while (s != NULL && *s != '\0' && n + 1 < size) {
        if (*s == '<') {
            const char* e = strchr(s, '>');
            if (e != NULL) {
                s = e + 1;
                continue;
            }
        }
        out[n++] = *s == '\n' ? ' ' : *s;
        s++;
    }
    out[n] = '\0';
}

static void gameText(const char* tag, char* out, size_t size) {
    const char* s = tag != NULL ? msgSearch(tag) : NULL;
    plain(s != NULL && strcmp(s, tag) != 0 ? s : "", out, size);
}

static void partnerName(int pid, char* out, size_t size) {
    char tag[16];
    if (pid == PARTNER_YOSHI) {
        plain(pouchGetYoshiName(), out, size);
        return;
    }
    snprintf(tag, sizeof(tag), "name_party%d", pid - 1);
    gameText(tag, out, size);
}

static void unitName(int kind, char* out, size_t size) {
    const TattleEntry* t = kind > 0 ? battleGetUnitMonosiriPtr(kind) : NULL;
    gameText(t != NULL ? t->enemyTag : NULL, out, size);
}

static void chapterLabel(int c, char* out, size_t size) {
    if (c <= 0) {
        snprintf(out, size, "%s", portTrGame("Prologue"));
    } else if (c >= 9) {
        snprintf(out, size, "%s", portTrGame("Epilogue"));
    } else {
        snprintf(out, size, portTrGame("Chapter %d"), c);
    }
}

static const char* asIs(const char* english) {
    return english;
}

/* a picture's words, in the game's encoding (english: the log's, in English) */
static void caption(const Pic* p, char* out, size_t size, int english) {
    char name[64];
    const char* (*tr)(const char*) = english ? asIs : portTrGame;
    switch (p->kind) {
        case K_JOIN:
            partnerName(p->arg, name, sizeof(name));
            snprintf(out, size, tr("%s joins the party!"), name);
            break;
        case K_STAR:
            plain(p->arg >= 0 && p->arg < ITEM_TYPE_MAX ? msgSearch(itemDataTable[p->arg].name) : "", out, size);
            break;
        case K_BOSS:
            unitName(p->arg, name, sizeof(name));
            snprintf(out, size, tr("%s defeated!"), name);
            break;
        case K_END:
            if (p->arg <= 0) {
                snprintf(out, size, "%s", tr("End of the prologue"));
            } else {
                snprintf(out, size, tr("End of chapter %d"), p->arg);
            }
            break;
        default:
            snprintf(out, size, "%s", tr("Back in Rogueport"));
            break;
    }
}

/* --- the frame: what's allowed, what changed --- */

static int sKnown;           /* the story, stars and partners below are this file's */
static int sPrevStory;
static int sScriptWrites; /* gPortStoryScriptWrites at the last look */
static unsigned char sHadStar[7], sHadParty[8];
static int sBaseOk;          /* the stats' last values below are good */
static long long sBase[5];   /* frames, stylish, superguards, battles, partner moves */
static int sPrevCoins = -1;
static int sFieldPartner;    /* the partner out in the field, 1..7 (0 none) */
static unsigned sTick;

/* the moments waiting for their picture */
typedef struct Pend {
    short story;
    unsigned char kind;
    short arg;
} Pend;
static Pend sPend[MAX_PEND];
static int sPendCount;
static int sSteady;
static int sCardWait = -1;   /* a card waiting to come up (chapter, WHOLE), -1 none */

/* the picture under way: 0 none, 1 asked, 2 here (sSmall), 3 can't be read */
static SDL_AtomicInt sCapState, sCapGen;
static u8 sSmall[PIC_W * PIC_H_MAX * 3];
static int sSmallH, sSmallMean;
static int sCapWaited, sCapTries;

/* the card shown */
static int sCardAge = -1, sCardLeave = -1, sCardOf;

/* a postcard come (its chapter, -1 none): its notice, once the field is steady (after the card) */
static int sPostNew = -1, sPostAge;
#define POST_NOTICE 300 /* frames the notice stays (five seconds) */

static int counted(void) {
    return gp != NULL && pouchGetPtr() != NULL && !portReplayActive() &&
           (gPortStatsSkip == NULL || !gPortStatsSkip());
}

/* the field, up and steady: no Start menu, no fade, no loading, no battle */
static int fieldSteady(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && !winCheck() && fadeIsFinish() &&
           !portReplayActive();
}

static void pend(short story, unsigned char kind, short arg) {
    int i;
    for (i = 0; i < sPendCount; i++) {
        if (sPend[i].kind == kind && sPend[i].arg == arg) {
            return;
        }
    }
    if (sPendCount < MAX_PEND) {
        sPend[sPendCount].story = story;
        sPend[sPendCount].kind = kind;
        sPend[sPendCount].arg = arg;
        sPendCount++;
    }
}

/* played: a script wrote the story that crossed the end (port/scrapbook.h); a jump's ends bring up no card */
static void chapterEnd(int c, int played) {
    if (!labNumbers()) {
        return;
    }
    if (c >= 0 && c < CHAPTERS) {
        sBook.ch[c].done = 1;
    }
    sBook.dirty = 1;
    bookSave();
    if (played) {
        sCardWait = c;
    } else {
        printf("[numbers] chapter %d's end crossed by a story jump: no card\n", c);
        fflush(stdout);
    }
}

/* chapter c's postcard is file (mine: the player's own picture) */
static void postSet(int c, const char* file, int mine) {
    if (c < 0 || c >= CHAPTERS) {
        return;
    }
    snprintf(sBook.post[c], sizeof(sBook.post[c]), "%s", file);
    sBook.postMine[c] = (unsigned char)(mine != 0);
    sBook.dirty = 1;
    bookSave();
    sPostNew = c;
    sPostAge = 0;
    printf("[postcards] chapter %d's postcard: %s/%s (%s)\n", c, sBook.key, file,
           mine ? "your picture" : "a still of its end");
    fflush(stdout);
    portDiscoverReady("postcards");
}

/* chapter c's end, played: its postcard from the player's picture of it, or a still taken now */
static void postcardDue(int c, int story) {
    char file[32], path[760];
    if (!postOn() || c < 0 || c >= 9) {
        return;
    }
    snprintf(file, sizeof(file), "shot_%d.png", c);
    picPath(file, path, sizeof(path));
    if (portPathKind(path) == 1) {
        postSet(c, file, 1);
    } else {
        pend((short)story, K_POST, (short)c);
    }
}

static void fired(const Moment* m, int story, int played) {
    if (m->kind == K_END && played) {
        postcardDue(m->arg, story);
    }
    if (m->kind == K_END) {
        chapterEnd(m->arg, played);
    } else if (m->kind == K_HOME) {
        chapterEnd(WHOLE, played);
    }
    if (m->pic && labPics()) {
        pend((short)story, m->kind, m->arg);
    }
}

static void bookKey(char* key, size_t size) {
    if (portStateSyncCopyHeld()) {
        snprintf(key, size, "guest"); /* (an online guest in the host's world: its own book, not a file's) */
    } else {
        snprintf(key, size, "file%d", gp->lastSlot >= 0 && gp->lastSlot <= 3 ? (int)gp->lastSlot + 1 : 0);
    }
}

static void look(void) {
    const int story = swByteGet(GSW_STORY_PROGRESS);
    PouchData* pouch = pouchGetPtr();
    char key[16], name[20];
    int i;
    bookKey(key, sizeof(key));
    snprintf(name, sizeof(name), "%.16s", (const char*)gp->playerName);
    if (!sKnown || strcmp(key, sBook.key) != 0 || strcmp(name, sBook.name) != 0) {
        bookLoad(key, name, story);
        sPrevStory = story;
        sScriptWrites = gPortStoryScriptWrites;
        for (i = 0; i < 7; i++) {
            sHadStar[i] = (unsigned char)(pouchCheckItem(kStars[i]) != 0);
        }
        for (i = 1; i < 8; i++) {
            sHadParty[i] = (unsigned char)((pouch->partyData[i].flags & POUCH_PARTY_FLAG_JOINED) != 0);
        }
        sKnown = 1;
        sBaseOk = 0;
        sPrevCoins = -1;
        return;
    }
    if (story != sPrevStory) {
        /* (the player's: a script wrote this story since the last look) */
        const int played = gPortStoryScriptWrites != sScriptWrites && gPortStoryScriptValue == story;
        for (i = 0; i < STORY_ROWS; i++) {
            if (sPrevStory < kStory[i].story && story >= kStory[i].story) {
                fired(&kStory[i], story, played);
            }
        }
        sPrevStory = story;
        if (story > sBook.hw) {
            sBook.hw = story;
            sBook.dirty = 1;
        }
    }
    sScriptWrites = gPortStoryScriptWrites;
    for (i = 0; i < 7; i++) {
        const unsigned char has = (unsigned char)(pouchCheckItem(kStars[i]) != 0);
        if (has && !sHadStar[i] && labPics()) {
            pend((short)story, K_STAR, (short)kStars[i]);
        }
        sHadStar[i] = has;
    }
    for (i = 1; i < 8; i++) {
        const unsigned char has = (unsigned char)((pouch->partyData[i].flags & POUCH_PARTY_FLAG_JOINED) != 0);
        if (has && !sHadParty[i] && labPics()) {
            pend((short)story, K_JOIN, (short)i);
        }
        sHadParty[i] = has;
    }
}

/* the numbers: what the stats added since the last frame, in this chapter */
static void count(void) {
    const PortStats* t = portStatsTotals();
    const SequenceType seq = seqGetSeq();
    Chap* h = &sBook.ch[portStatsChapter(swByteGet(GSW_STORY_PROGRESS))];
    long long now[5];
    int i;
    if (t == NULL) {
        return;
    }
    now[0] = t->v[PORT_STAT_PLAY_FRAMES];
    now[1] = t->v[PORT_STAT_STYLISH];
    now[2] = t->v[PORT_STAT_SUPERGUARDS];
    now[3] = t->v[PORT_STAT_BATTLES_WON] + t->v[PORT_STAT_BATTLES_FLED] + t->v[PORT_STAT_BATTLES_LOST];
    now[4] = t->v[PORT_STAT_PARTNER_MOVES];
    if (sBaseOk) {
        long long d[5];
        for (i = 0; i < 5; i++) {
            d[i] = now[i] - sBase[i];
            if (d[i] < 0 || d[i] > 100000) {
                d[i] = 0; /* (the totals read again: not this frame's) */
            }
        }
        /* (not into a chapter already ended: between its end and the next one's start its time ran on, and the
           book's spread said 0:00:20 to the card's 0:00:12, u12_s4) */
        if (!h->done && (d[0] || d[1] || d[2] || d[3] || d[4])) {
            h->frames += d[0];
            h->stylish += (int)d[1];
            h->superguards += (int)d[2];
            h->battles += (int)d[3];
            if (sFieldPartner >= 1 && sFieldPartner <= 7) {
                h->partner[sFieldPartner] += (int)d[4];
            }
            sBook.dirty = 1;
        }
    }
    memcpy(sBase, now, sizeof(sBase));
    sBaseOk = 1;
    if (seq == SEQ_GAME || seq == SEQ_BATTLE) {
        const int coins = pouchGetPtr()->coins;
        if (sPrevCoins >= 0 && coins < sPrevCoins && !h->done) {
            h->coins += sPrevCoins - coins;
            sBook.dirty = 1;
        }
        sPrevCoins = coins;
    }
    if (seq == SEQ_GAME && !gp->inBattle) {
        const s32 id = marioGetPartyId();
        PartyEntry* party = id >= 0 ? partyGetPtr(id) : NULL;
        sFieldPartner = party != NULL && party->currentMemberId >= 1 && party->currentMemberId <= 7
                            ? party->currentMemberId
                            : 0;
    }
}

/* --- the picture --- */

/* a picture (RGBA, w x h) made small into out (RGB, PIC_W across; a box filter): its height, and its brightness */
static int shrink(const unsigned char* rgba, unsigned int w, unsigned int h, u8* out3, int* mean) {
    int ph, x, y;
    long long sum = 0;
    ph = (int)((long long)PIC_W * h / w);
    ph = (ph + 2) & ~3;
    ph = ph < 120 ? 120 : ph > PIC_H_MAX ? PIC_H_MAX : ph;
    for (y = 0; y < ph; y++) {
        const unsigned sy0 = (unsigned)((long long)y * h / ph), sy1 = (unsigned)((long long)(y + 1) * h / ph);
        for (x = 0; x < PIC_W; x++) {
            const unsigned sx0 = (unsigned)((long long)x * w / PIC_W), sx1 = (unsigned)((long long)(x + 1) * w / PIC_W);
            unsigned r = 0, g = 0, b = 0, n = 0, sx, sy;
            u8* out = &out3[((size_t)y * PIC_W + x) * 3];
            for (sy = sy0; sy < (sy1 > sy0 ? sy1 : sy0 + 1); sy++) {
                const unsigned char* row = rgba + (size_t)sy * w * 4;
                for (sx = sx0; sx < (sx1 > sx0 ? sx1 : sx0 + 1); sx++) {
                    r += row[sx * 4];
                    g += row[sx * 4 + 1];
                    b += row[sx * 4 + 2];
                    n++;
                }
            }
            out[0] = (u8)(r / n);
            out[1] = (u8)(g / n);
            out[2] = (u8)(b / n);
            sum += out[0] + out[1] + out[2];
        }
    }
    *mean = (int)(sum / ((long long)PIC_W * ph * 3));
    return ph;
}

/* on the GPU's map callback's thread: the picture made small, its brightness */
static void capRead(void* user, const unsigned char* rgba, unsigned int w, unsigned int h) {
    if ((int)(intptr_t)user != SDL_GetAtomicInt(&sCapGen) || SDL_GetAtomicInt(&sCapState) != 1) {
        return;
    }
    if (rgba == NULL || w < 16 || h < 16) {
        SDL_SetAtomicInt(&sCapState, 3);
        return;
    }
    sSmallH = shrink(rgba, w, h, sSmall, &sSmallMean);
    SDL_SetAtomicInt(&sCapState, 2);
}

/* shot_aurora.c (port/scrapbook.h): a picture the player took, on the game's thread: kept small as the postcard
 * of the chapter the story is in, until that chapter's end makes it one (the last taken wins) */
void portPostcardPhoto(const unsigned char* rgba, unsigned int w, unsigned int h) {
    static u8 sPhoto[PIC_W * PIC_H_MAX * 3];
    char file[32], path[760];
    SDL_Surface* s;
    int c, ph, mean, ok;
    if (!postOn() || !sKnown || sBook.key[0] == '\0' || gp == NULL || rgba == NULL || w < 16 || h < 16 ||
        portReplayActive()) {
        return;
    }
    {
        /* (the chapter whose end comes next: one taken between an end and the next chapter's first scene is the
           next one's) */
        const int story = swByteGet(GSW_STORY_PROGRESS);
        int i;
        c = 0;
        for (i = 0; i < STORY_ROWS; i++) {
            if (kStory[i].kind == K_END && story >= kStory[i].story && kStory[i].arg + 1 > c) {
                c = kStory[i].arg + 1;
            }
        }
    }
    if (c < 0 || c >= 9 || sBook.post[c][0] != '\0') {
        return; /* (after the end, or its postcard already come) */
    }
    ph = shrink(rgba, w, h, sPhoto, &mean);
    snprintf(file, sizeof(file), "shot_%d.png", c);
    makeDirs();
    picPath(file, path, sizeof(path));
    s = SDL_CreateSurfaceFrom(PIC_W, ph, SDL_PIXELFORMAT_RGB24, sPhoto, PIC_W * 3);
    ok = s != NULL && SDL_SavePNG(s, path);
    SDL_DestroySurface(s);
    if (ok) {
        printf("[postcards] your picture kept for chapter %d's postcard\n", c);
    } else {
        printf("[postcards] cannot write %s\n", path);
    }
    fflush(stdout);
}

static void picSaved(const Pend* p, const char* file) {
    Pic* to = NULL;
    char words[160];
    int i;
    if (p->kind == K_POST) {
        postSet(p->arg, file, 0); /* (a postcard's still: not one of the book's pictures) */
        return;
    }
    for (i = 0; i < sBook.pics; i++) {
        if (strcmp(sBook.pic[i].file, file) == 0) {
            to = &sBook.pic[i]; /* (the same moment again: a chapter played again) */
        }
    }
    if (to == NULL && sBook.pics < MAX_PICS) {
        to = &sBook.pic[sBook.pics++];
    }
    if (to == NULL) {
        return;
    }
    to->story = p->story;
    to->kind = p->kind;
    to->arg = p->arg;
    to->chapter = (unsigned char)portStatsChapter(p->story);
    snprintf(to->file, sizeof(to->file), "%s", file);
    sBook.dirty = 1;
    bookSave();
    caption(to, words, sizeof(words), 1);
    printf("[scrapbook] picture %s/%s: %s (chapter %d, story %d)\n", sBook.key, file, words, to->chapter, p->story);
    fflush(stdout);
}

static void capFrame(void) {
    const int state = SDL_GetAtomicInt(&sCapState);
    if (sPendCount == 0) {
        return;
    }
    {
        /* (each kind kept while its own feature is on: the Scrapbook's pictures, the postcards' stills) */
        int i, n = 0;
        for (i = 0; i < sPendCount; i++) {
            if (sPend[i].kind == K_POST ? postOn() : labPics()) {
                sPend[n++] = sPend[i];
            }
        }
        if (n != sPendCount) {
            sPendCount = n;
            SDL_AddAtomicInt(&sCapGen, 1); /* (one under way may have been for a moment dropped: asked again) */
            SDL_SetAtomicInt(&sCapState, 0);
            sCapTries = 0;
            return;
        }
    }
    if (state == 2) {
        const Pend p = sPend[0];
        SDL_SetAtomicInt(&sCapState, 0);
        if (sSmallMean < 14 && ++sCapTries < 6) {
            sSteady = 0; /* black: a fade the checks didn't see; again a little later */
            return;
        }
        {
            char file[32], path[760];
            SDL_Surface* s;
            int ok = 0;
            snprintf(file, sizeof(file), "%03d_%d_%d.png", p.story, p.kind, p.arg);
            makeDirs();
            picPath(file, path, sizeof(path));
            s = SDL_CreateSurfaceFrom(PIC_W, sSmallH, SDL_PIXELFORMAT_RGB24, sSmall, PIC_W * 3);
            ok = s != NULL && SDL_SavePNG(s, path);
            SDL_DestroySurface(s);
            if (ok) {
                picSaved(&p, file);
            } else {
                printf("[scrapbook] cannot write %s\n", path);
                fflush(stdout);
            }
        }
        memmove(&sPend[0], &sPend[1], (size_t)(sPendCount - 1) * sizeof(Pend));
        sPendCount--;
        sCapTries = 0;
        sSteady = 0;
        return;
    }
    if (state == 3) {
        printf("[scrapbook] the picture can't be read here: none taken\n");
        fflush(stdout);
        SDL_SetAtomicInt(&sCapState, 0);
        sPendCount = 0;
        return;
    }
    if (state == 1) {
        if (++sCapWaited > 120) { /* never came: asked again */
            SDL_AddAtomicInt(&sCapGen, 1);
            SDL_SetAtomicInt(&sCapState, 0);
        }
        return;
    }
    if (sCardAge >= 0 || !fieldSteady()) {
        sSteady = 0;
        return;
    }
    if (++sSteady < STEADY_PIC) {
        return;
    }
    {
        const int gen = SDL_AddAtomicInt(&sCapGen, 1) + 1;
        SDL_SetAtomicInt(&sCapState, 1);
        sCapWaited = 0;
        if (!aurora_capture_picture(capRead, (void*)(intptr_t)gen)) {
            SDL_SetAtomicInt(&sCapState, 0); /* (another capture waiting: next frame) */
        }
    }
}

/* --- the card --- */

typedef struct Card {
    char title[96];
    long long frames;
    int stylish, superguards, coins, battles, partner;
} Card;

static void cardOf(int c, Card* out) {
    const int from = c == WHOLE ? 0 : c, to = c == WHOLE ? CHAPTERS - 1 : c;
    int sum[8] = {0};
    int k, i, best = 0;
    memset(out, 0, sizeof(*out));
    for (k = from; k <= to && k >= 0 && k < CHAPTERS; k++) {
        const Chap* h = &sBook.ch[k];
        out->frames += h->frames;
        out->stylish += h->stylish;
        out->superguards += h->superguards;
        out->coins += h->coins;
        out->battles += h->battles;
        for (i = 1; i < 8; i++) {
            sum[i] += h->partner[i];
        }
    }
    for (i = 1; i < 8; i++) {
        if (sum[i] > sum[best]) {
            best = i;
        }
    }
    out->partner = best;
    if (c == WHOLE) {
        snprintf(out->title, sizeof(out->title), "%s", portTrGame("Mario's adventure in numbers"));
    } else if (c <= 0) {
        snprintf(out->title, sizeof(out->title), "%s", portTrGame("The prologue in numbers"));
    } else {
        snprintf(out->title, sizeof(out->title), portTrGame("Chapter %d in numbers"), c);
    }
}

static void timeText(long long frames, char* out, size_t size) {
    const long long s = frames / 60;
    snprintf(out, size, "%lld:%02lld:%02lld", s / 3600, s / 60 % 60, s % 60);
}

static void cardLog(int c) {
    Card k;
    char t[32], name[64] = "none";
    cardOf(c, &k);
    timeText(k.frames, t, sizeof(t));
    if (k.partner > 0) {
        partnerName(k.partner, name, sizeof(name));
    }
    if (c == WHOLE) {
        printf("[numbers] adventure card: time %s, stylish %d, superguards %d, coins spent %d, battles %d, partner %s\n",
               t, k.stylish, k.superguards, k.coins, k.battles, name);
    } else {
        printf("[numbers] chapter %d card: time %s, stylish %d, superguards %d, coins spent %d, battles %d, partner %s\n",
               c, t, k.stylish, k.superguards, k.coins, k.battles, name);
    }
    fflush(stdout);
}

static GXColor fade(GXColor c, u8 a) {
    c.a = (u8)(c.a * a / 0xFF);
    return c;
}

static void quadState(int textured, GXColor c) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevColor(GX_TEVREG0, c);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    if (textured) {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    } else {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetNumTexGens(0);
    }
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    if (textured) {
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    }
}

/* a GXColor as the kit's 0xRRGGBBAA */
static unsigned rgbaOf(GXColor c) {
    return ((unsigned)c.r << 24) | ((unsigned)c.g << 16) | ((unsigned)c.b << 8) | (unsigned)c.a;
}

static void picture(GXTexObj* obj, f32 x, f32 y, f32 w, f32 h, GXColor c) {
    quadState(1, c);
    GXLoadTexObj(obj, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x, y - h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x + w, y - h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x + w, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/* text from (x, y) at its top, narrowed to room */
static void text(f32 x, f32 y, f32 s, f32 room, GXColor c, u8 a, const char* t) {
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full > 0.0f && full * s > room ? room / full : s;
    portTextFit("scrapbook", t, full * s, room, 1);
    FontDrawStart_alpha(a);
    FontDrawScaleVec((Vec){k, s, s});
    FontDrawColor(c); /* (the alpha once: FontDrawStart_alpha scales it) */
    FontDrawString(x, y, t);
}

static f32 textW(const char* t, f32 s, f32 room) {
    const f32 w = (f32)FontGetMessageWidth(t) * s;
    return w > room ? room : w;
}

#define CARD_W 300.0f
#define CARD_H 222.0f
#define CARD_TAB_UP 26.0f /* the card over the field: its rows this much higher, its window as much shorter */

/* the card, its top left at (x, y), at scale s; paper: its window drawn here too (else the caller's, opening) */
static void cardDraw(int c, f32 x, f32 y, f32 s, u8 a, int paper) {
    const GXColor edge = {0xC8, 0x3C, 0x30, 0xFF};
    const GXColor ink = {0x20, 0x18, 0x10, 0xFF}; /* (labels in ink on the page too: grey on the paper was 6 px of nothing) */
    const f32 w = CARD_W * s, h = CARD_H * s, pad = 16.0f * s;
    /* over the field (the caller's window, a dialog of the game's): its name on the window's blue title tab and
       its rows in the window's ink, as the game's lists; in the book it keeps the page's heading and rule */
    const int tab = !paper;
    const f32 up = tab ? CARD_TAB_UP * s : 0.0f;
    Card k;
    char t[32], name[64];
    const char* labels[6];
    char values[6][64];
    int i;
    cardOf(c, &k);
    labels[0] = portTrGame("Time");
    labels[1] = portTrGame("Stylish moves");
    labels[2] = portTrGame("Superguards");
    labels[3] = portTrGame("Coins spent");
    labels[4] = portTrGame("Battles");
    labels[5] = portTrGame("Favorite partner");
    timeText(k.frames, t, sizeof(t));
    snprintf(values[0], sizeof(values[0]), "%s", t);
    snprintf(values[1], sizeof(values[1]), "%d", k.stylish);
    snprintf(values[2], sizeof(values[2]), "%d", k.superguards);
    snprintf(values[3], sizeof(values[3]), "%d", k.coins);
    snprintf(values[4], sizeof(values[4]), "%d", k.battles);
    if (k.partner > 0) {
        partnerName(k.partner, name, sizeof(name));
        snprintf(values[5], sizeof(values[5]), "%s", name);
    } else {
        snprintf(values[5], sizeof(values[5]), "%s", portTrGame("None"));
    }
    if (paper) {
        portUiWindow(x, y, w, h, 0xFFFFFF00u | a, 1.0f, 0.0f); /* (the game's white window: port/ui_kit.h) */
    }
    if (tab) {
        f32 tw = portUiTextWidth(k.title, 0.8f) + 36.0f;
        tw = tw > w - 40.0f ? w - 40.0f : tw < 120.0f ? 120.0f : tw;
        portUiTitleTab(x + w / 2.0f, y + 14.0f, tw, k.title, a);
    } else {
        text(x + pad, y - 14.0f * s, 0.8f * s, w - pad * 2.0f, ink, a, k.title);
        portUiFlat(x + pad, y - 44.0f * s, w - pad * 2.0f, 2.0f * s, rgbaOf(fade(edge, a)), 1.0f); /* (the kit's) */
    }
    {
        /* never under the kit's smallest text (port/ui_kit.h PORT_UI_TEXT_MIN; in the book, at 0.62 of the
           card's size, the rows were 0.38: 5 pixels at 640 x 480): narrowed across instead */
        const f32 ls = 0.62f * s < PORT_UI_TEXT_MIN ? PORT_UI_TEXT_MIN : 0.62f * s;
        const f32 vs = 0.68f * s < PORT_UI_TEXT_MIN + 0.04f ? PORT_UI_TEXT_MIN + 0.04f : 0.68f * s;
        /* two columns: the values' as wide as the widest value, the labels' the rest after a clear gap, every
           label narrowed by one factor (one row squeezed alone read as a smaller font: "Compagno preferito"),
           so no label runs into its value ("Favourite partner None" in the book) */
        const f32 gap = 18.0f * s + 6.0f;
        f32 vw = 0.0f, lw = 0.0f, lroom, lk;
        for (i = 0; i < 6; i++) {
            const f32 v = textW(values[i], vs, (w - pad * 2.0f) * 0.42f);
            const f32 l = (f32)FontGetMessageWidth(labels[i]) * ls;
            vw = v > vw ? v : vw;
            lw = l > lw ? l : lw;
        }
        lroom = (w - pad * 2.0f) - vw - gap;
        lroom = lroom < 1.0f ? 1.0f : lroom;
        lk = lw > lroom && lw > 0.0f ? lroom / lw : 1.0f;
        for (i = 0; i < 6; i++) {
            const f32 ry = y - 56.0f * s + up - (f32)i * 26.0f * s;
            const f32 v = textW(values[i], vs, (w - pad * 2.0f) * 0.42f);
            text(x + pad, ry, ls, (f32)FontGetMessageWidth(labels[i]) * ls * lk, ink, a, labels[i]);
            text(x + w - pad - v, ry, vs, (w - pad * 2.0f) * 0.42f, ink, a, values[i]);
        }
    }
}

static PortUiOpen sCardUi; /* the window opening and closing as the game's, its rows with it (port/ui_kit.h) */
static f32 sCardSlide;     /* (as last drawn: closing, its rows stay where its window stood) */

static void cardDisp(CameraId camId, void* param) {
    const u32 seed = portRandState();
    const int shown = sCardAge >= 0 && sCardLeave < 0; /* (going: it fades out with its rows) */
    /* (Large text and a phone's floor, port/include/port/text_scale.h: the card over the field, all of it, grows by g,
       to 1.3: 390 by 255; in the book it keeps its page's size) */
    const f32 g = portUiGameScaleK(0.7f, 0.91f);
    u8 a;
    (void)camId;
    (void)param;
    if (shown) {
        sCardSlide = 0.0f;
        if (sCardAge < CARD_ENTER) {
            const f32 t = (f32)sCardAge / CARD_ENTER;
            sCardSlide = (1.0f - t) * (1.0f - t) * 60.0f; /* (coming down while it opens) */
        }
    }
    sCardUi.sound = 1;
    a = (u8)(255.0f *
             portUiDialogFade(&sCardUi, shown, -CARD_W * g / 2.0f, 130.0f + sCardSlide, CARD_W * g, (CARD_H - CARD_TAB_UP) * g, 0));
    if (a > 0) {
        cardDraw(sCardOf, -CARD_W * g / 2.0f, 130.0f + sCardSlide, g, a, 0);
    }
    portRandSetState(seed);
}

static int cardPressInBattle(void) {
    return gp == NULL || gp->inBattle || seqGetSeq() != SEQ_GAME;
}

/* DEMOPad.c, each read (port/scrapbook.h): the card settled over the field, a fresh A or B puts it away and is
 * the card's alone, held back from the game until let go (it made Mario jump, or talk to whoever he faced) */
void portNumbersCardPad(PADStatus* pads) {
    static u16 sHeldPad[2], sSwallow;
    u16 now = 0;
    int i;
    for (i = 0; i < 2; i++) {
        if (pads[i].err == PAD_ERR_NONE) {
            now |= pads[i].button;
        }
    }
    if (sSwallow != 0) {
        sSwallow &= now; /* (let go: the game's again) */
        for (i = 0; i < 2; i++) {
            pads[i].button &= (u16)~sSwallow;
        }
    }
    for (i = 0; i < 2; i++) {
        const u16 btn = pads[i].err == PAD_ERR_NONE ? pads[i].button : 0;
        const u16 fresh = btn & (u16)~sHeldPad[i];
        sHeldPad[i] = btn;
        if (fresh != 0 && sCardAge > CARD_SETTLE && sCardAge < CARD_LIFE && sCardLeave < 0 && !cardPressInBattle() &&
            !winCheck() && (portMenuButtons(i, fresh) & (PAD_BUTTON_A | PAD_BUTTON_B))) {
            const u16 take = fresh & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y);
            sCardLeave = 0;
            sSwallow |= take;
            pads[i].button &= (u16)~take;
        }
    }
}

static void cardFrame(void) {
    const SequenceType seq = seqGetSeq();
    const f32 g = portUiGameScaleK(0.7f, 0.91f); /* (the card's size over the field, as cardDisp draws it) */
    int drawn = 0;
    if (sCardAge < 0 && (sCardUi.live || sCardUi.closing) && gp != NULL && (seq == SEQ_GAME || seq == SEQ_BATTLE) &&
        !winCheck()) {
        dispEntry(CAMERA_2D, 0.0f, 2, cardDisp, NULL); /* (closing: its rows fade out with it) */
        drawn = 1;
    }
    if (sCardAge < 0) {
        if (sCardWait < 0 || sPendCount > 0) {
            return; /* (its chapter's pictures first, a postcard's still too: the card isn't in them) */
        }
        if (!labNumbers()) {
            sCardWait = -1;
            return;
        }
        if (!fieldSteady()) {
            sSteady = 0;
            return;
        }
        if (++sSteady < STEADY_CARD) {
            return;
        }
        sCardOf = sCardWait;
        sCardWait = -1;
        sCardAge = 0;
        sCardLeave = -1;
        sSteady = 0;
        cardLog(sCardOf);
    }
    sCardAge++;
    portMenuTapZone(-CARD_W * g / 2.0f, 130.0f - CARD_H * g, CARD_W * g / 2.0f, 130.0f);
    if (sCardLeave >= 0) {
        if (++sCardLeave > CARD_LEAVE) {
            sCardAge = -1;
            sCardLeave = -1;
            printf("[numbers] card closed\n");
            fflush(stdout);
            return;
        }
    } else if (sCardAge >= CARD_LIFE || winCheck()) {
        sCardLeave = 0;
    } else if (sCardAge > CARD_SETTLE) {
        f32 gx, gy;
        int tapped = 0;
        if (portMenuTapPeek(&gx, &gy) == 1 && gx >= -CARD_W * g / 2.0f && gx <= CARD_W * g / 2.0f && gy <= 130.0f &&
            gy >= 130.0f - CARD_H * g) {
            portMenuTapTake();
            tapped = 1;
        }
        /* (the field's A and B: portNumbersCardPad, before the game reads them; a battle's as it reads them) */
        if (tapped || (cardPressInBattle() &&
                       ((portMenuButtons(0, keyGetButtonTrg(0)) | portMenuButtons(1, keyGetButtonTrg(1))) &
                        (PAD_BUTTON_A | PAD_BUTTON_B)))) {
            sCardLeave = 0;
        }
    }
    if (!drawn && gp != NULL && (seq == SEQ_GAME || seq == SEQ_BATTLE) && !winCheck()) {
        dispEntry(CAMERA_2D, 0.0f, 2, cardDisp, NULL);
    }
}

/* --- the postcard's notice --- */

static void postNoticeFrame(void) {
    if (sPostNew < 0) {
        return;
    }
    if (!postOn()) {
        sPostNew = -1;
        return;
    }
    if (sCardAge >= 0 || sCardWait >= 0 || sPendCount > 0) {
        return; /* (after the chapter's card and pictures) */
    }
    if (!fieldSteady()) {
        if (sPostAge > 0) {
            sPostNew = -1; /* (a menu, a scene or a door over it: it's in the Journal) */
            sPostAge = 0;
        }
        return;
    }
    if (++sPostAge > POST_NOTICE) {
        sPostNew = -1;
        sPostAge = 0;
        return;
    }
    if (sPostAge == 1) {
        printf("[postcards] notice: chapter %d's postcard came\n", sPostNew);
        fflush(stdout);
    }
    portUiPostNoticeIcon("postcard", PORT_UI_AT_TOP, PORT_UI_SOUND | PORT_UI_ENGLISH,
                         itemDataTable[ITEM_MAILBOX_SP].icon_id,
                         "A postcard came by Mailbox SP: it's in the Journal's Scrapbook.");
}

/* --- each frame --- */

static void frameHook(void) {
    const SequenceType seq = seqGetSeq();
    const int pics = labPics(), numbers = labNumbers(), post = postOn();
    if (!pics && !numbers && !post) {
        if (sKnown) {
            bookSave(); /* (all turned off: what was counted since the last save kept) */
        }
        sKnown = 0;
        sPendCount = 0;
        sCardWait = -1;
        sCardAge = -1;
        sPostNew = -1;
        return;
    }
    if (seq == SEQ_TITLE || seq == SEQ_LOAD || seq == SEQ_LOGO || seq == SEQ_GAME_OVER || !counted()) {
        if (sKnown) {
            bookSave();
        }
        sKnown = 0; /* (a file loaded next is taken as it is) */
        sBaseOk = 0;
        sPrevCoins = -1;
        sPendCount = 0;
        sCardWait = -1;
        sCardAge = -1;
        sPostNew = -1;
        return;
    }
    if (seq != SEQ_GAME && seq != SEQ_BATTLE && seq != SEQ_MAP_CHANGE) {
        return;
    }
    look();
    if (numbers) {
        count();
    }
    capFrame();
    cardFrame();
    postNoticeFrame();
    if (sBook.dirty && seq == SEQ_GAME && !gp->inBattle && ++sTick % 600 == 0) {
        bookSave(); /* every ten seconds or so while it changes */
    }
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portScrapbookInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}

/* --- the Journal's Scrapbook --- */

/* the book's top left, from the Journal's (x, y): where the Tattle log's is */
#define BOOK_DX (-170.0f)
#define BOOK_DY 130.0f
static const float kPageX[2] = {20.0f, 250.0f};
#define PAGE_W 186.0f

typedef struct Leaf {
    int pic;  /* a picture's index in the book, or -1 */
    int card; /* a card's chapter (WHOLE), or -1 */
    int post; /* a postcard's chapter, or -1 */
} Leaf;

#define MAX_LEAVES (MAX_PICS + CHAPTERS * 2 + 1)
static Leaf sLeaves[MAX_LEAVES];
static int sLeafCount, sCursor, sOpen;
static int sHub; /* in the Progress book (port/include/port/progress_hub.h): pictures only, no label of its own */
static char sSaid[160];
static int sSaidFrames;

/* the pictures' pixels: four kept, by file; one replaced only when no draw of the last frames can read it */
typedef struct Tex {
    char file[32];
    u8* px;
    int w, h;
    GXTexObj obj;
    u32 used;
} Tex;
static Tex sTex[4];

static void build(void) {
    int c, i;
    sLeafCount = 0;
    for (c = 0; c < CHAPTERS; c++) {
        for (i = 0; labPics() && i < sBook.pics && sLeafCount < MAX_LEAVES; i++) {
            if (sBook.pic[i].chapter == c) {
                sLeaves[sLeafCount].pic = i;
                sLeaves[sLeafCount].card = -1;
                sLeaves[sLeafCount].post = -1;
                sLeafCount++;
            }
        }
        /* (its postcard after its pictures, in the Progress book's Scrapbook too: it is a picture) */
        if (postOn() && c < 9 && sBook.post[c][0] != '\0' && sLeafCount < MAX_LEAVES) {
            sLeaves[sLeafCount].pic = -1;
            sLeaves[sLeafCount].card = -1;
            sLeaves[sLeafCount].post = c;
            sLeafCount++;
        }
        if (labNumbers() && !sHub && c < 9 && sBook.ch[c].done && sLeafCount < MAX_LEAVES) {
            sLeaves[sLeafCount].pic = -1;
            sLeaves[sLeafCount].card = c;
            sLeaves[sLeafCount].post = -1;
            sLeafCount++;
        }
    }
    if (labNumbers() && !sHub && sBook.hw >= STORY_DONE && sLeafCount < MAX_LEAVES) {
        sLeaves[sLeafCount].pic = -1;
        sLeaves[sLeafCount].card = WHOLE;
        sLeaves[sLeafCount].post = -1;
        sLeafCount++;
    }
    /* (the pictures by when they were taken, within each chapter: the book's order is when each was saved) */
    for (i = 1; i < sLeafCount; i++) {
        int j = i;
        while (j > 0 && sLeaves[j].pic >= 0 && sLeaves[j - 1].pic >= 0 &&
               sBook.pic[sLeaves[j].pic].chapter == sBook.pic[sLeaves[j - 1].pic].chapter &&
               sBook.pic[sLeaves[j].pic].story < sBook.pic[sLeaves[j - 1].pic].story) {
            const Leaf t = sLeaves[j];
            sLeaves[j] = sLeaves[j - 1];
            sLeaves[j - 1] = t;
            j--;
        }
    }
    if (sCursor >= sLeafCount) {
        sCursor = sLeafCount > 0 ? sLeafCount - 1 : 0;
    }
}

static Tex* texOf(const char* file) {
    const u32 now = VIGetRetraceCount();
    Tex* t = NULL;
    SDL_Surface *raw, *s;
    char path[760];
    int i, x, y;
    for (i = 0; i < 4; i++) {
        if (sTex[i].px != NULL && strcmp(sTex[i].file, file) == 0) {
            sTex[i].used = now;
            return &sTex[i];
        }
    }
    for (i = 0; i < 4; i++) {
        if (sTex[i].px == NULL) {
            t = &sTex[i];
            break;
        }
        if (now - sTex[i].used > 8 && (t == NULL || sTex[i].used < t->used)) {
            t = &sTex[i];
        }
    }
    if (t == NULL) {
        return NULL; /* (all four drawn just now: next frame) */
    }
    if (t->px != NULL) {
        SDL_aligned_free(t->px);
        t->px = NULL;
    }
    picPath(file, path, sizeof(path));
    raw = SDL_LoadPNG(path);
    s = raw != NULL ? SDL_ConvertSurface(raw, SDL_PIXELFORMAT_RGBA32) : NULL;
    SDL_DestroySurface(raw);
    if (s == NULL || s->w < 4 || s->h < 4) {
        SDL_DestroySurface(s);
        return NULL;
    }
    t->w = s->w & ~3;
    t->h = s->h & ~3;
    t->px = (u8*)SDL_aligned_alloc(32, (size_t)t->w * t->h * 4);
    if (t->px == NULL) {
        SDL_DestroySurface(s);
        return NULL;
    }
    for (y = 0; y < t->h; y++) {
        const u8* row = (const u8*)s->pixels + (size_t)y * s->pitch;
        for (x = 0; x < t->w; x++) {
            u8* tile = t->px + ((y / 4) * (t->w / 4) + x / 4) * 64;
            const int at = ((y & 3) * 4 + (x & 3)) * 2;
            tile[at] = 0xFF;
            tile[at + 1] = row[x * 4];
            tile[32 + at] = row[x * 4 + 1];
            tile[32 + at + 1] = row[x * 4 + 2];
        }
    }
    SDL_DestroySurface(s);
    snprintf(t->file, sizeof(t->file), "%s", file);
    t->used = now;
    GXInitTexObj(&t->obj, t->px, (u16)t->w, (u16)t->h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&t->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return t;
}

int portScrapbookJournalEntry(void) {
    return gp != NULL && (labPics() || labNumbers() || postOn()) && !portReplayActive();
}

void portScrapbookJournalOpen(struct WindowWork* wp) {
    (void)wp;
    sOpen = 1;
    sSaidFrames = 0;
    if (gp != NULL && sBook.key[0] == '\0' && counted()) {
        char key[16], name[20];
        bookKey(key, sizeof(key));
        snprintf(name, sizeof(name), "%.16s", (const char*)gp->playerName);
        bookLoad(key, name, swByteGet(GSW_STORY_PROGRESS));
    }
    build();
    printf("[scrapbook] journal: %d leaves (%d pictures)\n", sLeafCount, sBook.pics);
    fflush(stdout);
}

/* a copy of the picture in Pictures (portPhotoFolder), as a screenshot's: Paper Cut Scrapbook <date>.png */
static void exportPic(const char* file) {
    char from[760], to[1200], when[32];
    const char* folder = portPhotoFolder();
    time_t now = time(NULL);
    struct tm tm;
    FILE *in, *out = NULL;
    int ok = 0, n;
#if defined(_WIN32)
    localtime_s(&tm, &now);
#else
    localtime_r(&now, &tm);
#endif
    strftime(when, sizeof(when), "%Y-%m-%d at %H.%M.%S", &tm);
    SDL_CreateDirectory(folder);
    picPath(file, from, sizeof(from));
    snprintf(to, sizeof(to), "%s/Paper Cut Scrapbook %s.png", folder, when);
    for (n = 2; n <= 50 && portPathKind(to) != 0; n++) {
        snprintf(to, sizeof(to), "%s/Paper Cut Scrapbook %s (%d).png", folder, when, n);
    }
    if ((in = portFopen(from, "rb")) != NULL) {
        out = portFopen(to, "wb");
        if (out != NULL) {
            char buf[8192];
            size_t got;
            ok = 1;
            while ((got = fread(buf, 1, sizeof(buf), in)) > 0) {
                ok = ok && fwrite(buf, 1, got, out) == got;
            }
            ok = fclose(out) == 0 && ok;
            if (!ok) {
                portRemove(to);
            }
        }
        fclose(in);
    }
    printf(ok ? "[scrapbook] exported %s\n" : "[scrapbook] cannot export to %s\n", to);
    fflush(stdout);
    snprintf(sSaid, sizeof(sSaid), "%s", portTrGame(ok ? "A copy is in Pictures, Paper Cut." : "The copy could not be saved."));
    sSaidFrames = 240;
    if (ok) {
        portPhotoGalleryChanged();
    }
}

int portScrapbookJournalMain(struct WindowWork* wp) {
    const int was = sCursor;
    if (!sOpen) {
        portScrapbookJournalOpen(wp); /* (a save state loaded in here) */
    }
    if (sSaidFrames > 0) {
        sSaidFrames--;
    }
    if (wp->buttonTrg & PAD_BUTTON_START) {
        sOpen = 0;
        return -2;
    }
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn(SFX_NAME_WORD(0x20013));
        sOpen = 0;
        return -1;
    }
    {
        /* a click or tap: on the arrows, a spread on; on a leaf, it picked (on the picked picture, A) */
        f32 gx, gy;
        /* (on the book only: a click or tap beside it, on the Journal's rows or the touch controls, copies nothing) */
        if (portMenuPoint(&gx, &gy) == 1 && sLeafCount > 0 && gy <= BOOK_DY + 40.0f && gy >= BOOK_DY - 260.0f &&
            gx >= BOOK_DX + kPageX[0] - 10.0f && gx <= portUiBookArrowsX(BOOK_DX, BOOK_DY) + 30.0f) {
            if (gx > portUiBookArrowsX(BOOK_DX, BOOK_DY) - 15.0f) { /* (moved in off the touch controls) */
                wp->buttonRep |= gy > BOOK_DY - 120.0f ? PAD_TRIGGER_L : PAD_TRIGGER_R;
            } else {
                const int leaf = (sCursor / 2) * 2 + (gx > BOOK_DX + 230.0f ? 1 : 0);
                if (leaf == sCursor) {
                    wp->buttonTrg |= PAD_BUTTON_A;
                } else if (leaf < sLeafCount) {
                    sCursor = leaf;
                }
            }
        }
    }
    if (sLeafCount > 0) {
        if (wp->buttonRep & PAD_TRIGGER_R) {
            if (sCursor / 2 + 1 <= (sLeafCount - 1) / 2) {
                sCursor = (sCursor / 2 + 1) * 2;
            }
        } else if (wp->buttonRep & PAD_TRIGGER_L) {
            if (sCursor >= 2) {
                sCursor = (sCursor / 2 - 1) * 2;
            }
        } else if (wp->dirRep & (DEMO_STICK_RIGHT | DEMO_STICK_DOWN)) {
            if (sCursor + 1 < sLeafCount) {
                sCursor++;
            }
        } else if (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_UP)) {
            if (sCursor > 0) {
                sCursor--;
            }
        }
        if ((wp->buttonTrg & PAD_BUTTON_A) && sLeaves[sCursor].pic >= 0) {
            psndSFXOn(SFX_NAME_WORD(0x20012));
            exportPic(sBook.pic[sLeaves[sCursor].pic].file);
        } else if ((wp->buttonTrg & PAD_BUTTON_A) && sLeaves[sCursor].post >= 0) {
            psndSFXOn(SFX_NAME_WORD(0x20012));
            exportPic(sBook.post[sLeaves[sCursor].post]);
        }
        if (sLeaves[sCursor].post >= 0 && sCursor != was) {
            static int sLooked;
            if (!sLooked) {
                sLooked = 1;
                portDiscoverUsed("postcards"); /* (a postcard looked at: it leaves Things to try) */
            }
            printf("[postcards] journal: chapter %d's postcard\n", sLeaves[sCursor].post);
            fflush(stdout);
        }
    }
    if (sCursor != was) {
        psndSFXOn(SFX_NAME_WORD(sCursor / 2 != was / 2 ? 0x20035 : 0x20005)); /* (a page turned; the cursor) */
        sSaidFrames = 0;
    }
    wp->helpTgtX = BOOK_DX - 114.0f; /* (whole in a 4:3 picture, at -128 the left edge cut it; clear of the name, the box's text right of it) */
    wp->helpTgtY = BOOK_DY - 172.0f;
    winMsgEntry(wp, 0, sSaidFrames > 0 ? "pc_menu_scrapbook_said" : "pc_menu_scrapbook_page", NULL);
    return 0;
}

static void centred(f32 cx, f32 y, f32 s, f32 room, GXColor c, const char* t) {
    text(cx - textW(t, s, room) / 2.0f, y, s, room, c, 0xFF, t);
}

/* a postcard's stamp: the chapter's Crystal Star, the game's own as the Journal draws it, each in its colour (the
 * items' icons were one green bolt disc for all seven); the prologue's the Magical Map, the last chapter's the Star
 * Key (their own icons) */
static void postStamp(int c, f32 x, f32 y) {
    if (c >= 1 && c <= 7) {
        portCrystalStarDisp(c - 1, x, y, 1.3f, 0.0f);
        return;
    }
    winIconInit();
    winIconSet(itemDataTable[c <= 0 ? ITEM_MAGICAL_MAP : ITEM_STAR_KEY].icon_id, (Vec){x, y, 0.0f},
               (Vec){0.7f, 0.7f, 0.7f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
}

/* "Greetings from <the chapter's place>!": the place in the game's own words (its Tattle log's area names) */
static void postGreeting(int c, char* out, size_t size) {
    static const char* const kArea[9] = {"gor", "hei", "win", "tou", "usu", "muj", "rsh", "moo", "las"};
    char tag[32], place[96];
    snprintf(tag, sizeof(tag), "menu_monosiri_%s", kArea[c >= 0 && c < 9 ? c : 0]);
    gameText(tag, place, sizeof(place));
    if (place[0] == '\0') {
        chapterLabel(c, place, sizeof(place));
    }
    snprintf(out, size, portTrGame("Greetings from %s!"), place);
}

/* a postcard on a page: the chapter's name over it; the game's white window as its card, the picture on it, the
 * chapter's item as its stamp in the corner, the greeting under the picture */
static void postDisp(int c, f32 px, f32 py, int picked) {
    const GXColor ink = {0x20, 0x18, 0x10, 0xFF}, head = {0x90, 0x28, 0x20, 0xFF};
    const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    Tex* t = texOf(sBook.post[c]);
    const f32 cw = PAGE_W - 8.0f, pw = cw - 20.0f;
    const f32 ph = t != NULL ? pw * (f32)t->h / (f32)t->w : pw * 9.0f / 16.0f;
    const f32 room = cw - 16.0f;
    char buf[160], greet[160], line2[160];
    f32 ch;
    int split = -1;
    const f32 cx = px + 4.0f, cy = py - 30.0f;
    /* the greeting at 0.55, never squeezed: when it is wider than the card, two lines broken at the space
       nearest its middle (one squeezed line was narrower than the other cards' captions) */
    postGreeting(c, greet, sizeof(greet));
    line2[0] = '\0';
    if ((f32)FontGetMessageWidth(greet) * 0.55f > room) {
        const int len = (int)strlen(greet);
        int i;
        for (i = 0; i < len; i++) {
            if (greet[i] == ' ' && (split < 0 || abs(i - len / 2) < abs(split - len / 2))) {
                split = i;
            }
        }
        if (split > 0) {
            snprintf(line2, sizeof(line2), "%s", greet + split + 1);
            greet[split] = '\0';
        }
    }
    ch = ph + 46.0f + (line2[0] != '\0' ? 14.0f : 0.0f);
    chapterLabel(c, buf, sizeof(buf));
    centred(px + PAGE_W / 2.0f, py - 8.0f, 0.7f, PAGE_W, head, buf);
    portUiWindow(cx, cy, cw, ch, 0xFFFFFFFFu, 1.0f, 0.0f); /* (the game's white window: port/include/port/ui_kit.h) */
    if (t != NULL) {
        picture(&t->obj, cx + 10.0f, cy - 10.0f, pw, ph, white);
    } else {
        portUiFlat(cx + 10.0f, cy - 10.0f, pw, ph, 0xD8D0C0FFu, 2.0f); /* (not read yet) */
    }
    postStamp(c, cx + cw - 22.0f, cy - 24.0f);
    if (line2[0] != '\0') {
        centred(cx + cw / 2.0f, cy - 10.0f - ph - 8.0f, 0.55f, room, ink, greet);
        centred(cx + cw / 2.0f, cy - 10.0f - ph - 22.0f, 0.55f, room, ink, line2);
    } else {
        centred(cx + cw / 2.0f, cy - 10.0f - ph - 10.0f, 0.55f, room, ink, greet);
    }
    if (picked) {
        portUiCursor(cx - 6.0f, cy - ch / 2.0f);
    }
}

static void leafDisp(const Leaf* l, f32 px, f32 py, int picked) {
    const GXColor ink = {0x20, 0x18, 0x10, 0xFF}, head = {0x90, 0x28, 0x20, 0xFF};
    const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    char buf[160];
    /* the picked leaf: the game's hand pointing at it (the kit's cursor, as the Journal's own lists show theirs),
       a picture's print the kit's chosen tile; nothing hand-drawn */
    if (l->post >= 0) {
        postDisp(l->post, px, py, picked);
        return;
    }
    if (l->card >= 0) {
        const f32 s = PAGE_W / CARD_W;
        cardDraw(l->card, px, py - 30.0f, s, 0xFF, 1);
        if (picked) {
            portUiCursor(px - 2.0f, py - 30.0f - CARD_H * s / 2.0f);
        }
        return;
    }
    {
        const Pic* p = &sBook.pic[l->pic];
        Tex* t = texOf(p->file);
        const f32 w = PAGE_W - 12.0f;
        const f32 h = t != NULL ? w * (f32)t->h / (f32)t->w : w * 9.0f / 16.0f;
        const f32 x = px + 6.0f, y = py - 34.0f;
        chapterLabel(p->chapter, buf, sizeof(buf));
        centred(px + PAGE_W / 2.0f, py - 8.0f, 0.7f, PAGE_W, head, buf);
        portUiKey(x - 6.0f, y + 6.0f, w + 12.0f, h + 12.0f, picked, 0xFF); /* a print's border: the kit's tile */
        if (t != NULL) {
            picture(&t->obj, x, y, w, h, white);
        } else {
            portUiFlat(x, y, w, h, 0xD8D0C0FFu, 2.0f); /* (not read yet) */
        }
        if (picked) {
            portUiCursor(x - 8.0f, y - h / 2.0f);
        }
        caption(p, buf, sizeof(buf), 0);
        centred(px + PAGE_W / 2.0f, y - h - 14.0f, 0.62f, PAGE_W, ink, buf);
    }
}

void portScrapbookJournalDisp(struct WindowWork* wp, float x, float y) {
    const GXColor black = {0x00, 0x00, 0x00, 0xFF}, white = {0xFF, 0xFF, 0xFF, 0xFF};
    const f32 bx = x + BOOK_DX, by = y + BOOK_DY;
    const int spreads = (sLeafCount + 1) / 2, spread = sCursor / 2;
    const u32 seed = portRandState();
    char buf[32];
    int side;
    winBookGX(wp, 1, bx, by);
    if (!sHub) { /* (in the Progress book its label is the book's) */
        winKirinukiGX(wp, 0, bx - 110.0f, by - 160.0f, 106.0f, 50.0f); /* (to the book: room for the hand) */
        centred(bx - 46.0f, by - 166.0f, 0.7f, 80.0f, black, portTrGame("Scrapbook"));
        snprintf(buf, sizeof(buf), "%d/%d", spreads > 0 ? spread + 1 : 0, spreads);
        centred(bx - 46.0f, by - 186.0f, 0.65f, 80.0f, black, buf);
    }
    if (sLeafCount == 0) {
        centred(bx + kPageX[0] + PAGE_W / 2.0f, by - 100.0f, 0.7f, PAGE_W, black, portTrGame("Nothing yet."));
        centred(bx + kPageX[1] + PAGE_W / 2.0f, by - 100.0f, 0.6f, PAGE_W, black,
                portTrGame("The story's big moments go here."));
        portRandSetState(seed);
        return;
    }
    for (side = 0; side < 2; side++) {
        const int at = spread * 2 + side;
        if (at < sLeafCount) {
            leafDisp(&sLeaves[at], bx + kPageX[side], by - 10.0f, at == sCursor);
        }
    }
    if (spread > 0) {
        winTexInit(*wp->res->data);
        winTexSet(0x17, (Vec){portUiBookArrowsX(bx, by), 18.0f + by, 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, white);
        winIconInit();
        winIconSet(ICON_07E, (Vec){portUiBookArrowsX(bx, by), by, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
    if (spread < spreads - 1) {
        winTexInit(*wp->res->data);
        winTexSet(0x17, (Vec){portUiBookArrowsX(bx, by), (by - 15.0f) - 240.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        winIconInit();
        winIconSet(ICON_080, (Vec){portUiBookArrowsX(bx, by), by - 240.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
    portRandSetState(seed);
}

const char* portScrapbookJournalMsg(const char* tag) {
    static char sHelp[320];
    if (strncmp(tag, "pc_menu_scrapbook", 17) != 0) {
        return NULL;
    }
    if (strcmp(tag, "pc_menu_scrapbook") == 0) {
        portPauseWrap(portTrGame("Pictures of the story's big moments, and each chapter in numbers."), sHelp,
                      sizeof(sHelp));
    } else if (strcmp(tag, "pc_menu_scrapbook_said") == 0) {
        portPauseWrap(sSaid, sHelp, sizeof(sHelp));
    } else if (sLeafCount > 0 && sCursor < sLeafCount && (sLeaves[sCursor].pic >= 0 || sLeaves[sCursor].post >= 0)) {
        portPauseWrap(portTrGame("{L}{R}: turn the page. {A}: a copy to Pictures."), sHelp, sizeof(sHelp));
    } else {
        portPauseWrap(portTrGame("{L}{R}: turn the page."), sHelp, sizeof(sHelp));
    }
    return sHelp;
}

/* --- the Progress book's side (port/include/port/progress_hub.h) --- */

void portScrapbookHubMode(int on) {
    sHub = on != 0;
}

int portScrapbookCards(int* out, int max) {
    int c, n = 0;
    if (!labNumbers()) {
        return 0;
    }
    for (c = 0; c < 9 && n < max; c++) {
        if (sBook.ch[c].done) {
            out[n++] = c;
        }
    }
    if (sBook.hw >= STORY_DONE && n < max) {
        out[n++] = WHOLE;
    }
    return n;
}

void portScrapbookCardDisp(int chapter, float x, float y, float w) {
    if (chapter >= 0 && chapter <= WHOLE) {
        cardDraw(chapter, x, y, w / CARD_W, 0xFF, 1);
    }
}

/* the spread's count for the book's label: (shown, of) */
void portScrapbookSpread(int* at, int* of) {
    const int spreads = (sLeafCount + 1) / 2;
    *at = spreads > 0 ? sCursor / 2 + 1 : 0;
    *of = spreads;
}
