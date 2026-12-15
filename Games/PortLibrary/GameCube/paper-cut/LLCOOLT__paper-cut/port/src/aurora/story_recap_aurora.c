/* "Previously on..." (port/include/port/story_recap.h): a short recap of the story as a save loaded after a
 * few days away opens, and again from the Journal's Recap entry.
 *
 * Three pages on the game's paper window, in its font: the chapter (the Magical Map's icon beside it), where
 * the hero is (the Tattle log's name for the area: menu_monosiri_<area>) and the story so far; what to do
 * next (and the Journal hint's "Where next:" area); the party, each with the status bar's face. The words are
 * Paper Cut's own, one pair of sentences for each stretch of the story (kRecap below, by GSW 0), translated as
 * Paper Cut's text is (port/assets/lang/<code>/story-recap.txt); every name in them comes from the disc's text
 * (a place, a Tattle log name, an item's or a partner's name), so each language and release says it its own
 * way. Mario's name and face are the Play as pick's (portTrGame, icondrv.c's face override).
 *
 * The field waits under it (system level 1), as under the Wrapped card. Draw-only otherwise: the game's
 * random numbers are put back after the font takes its own. Never online or in a replay. */
#include "port/story_recap.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/journal_hint.h"
#include "port/labs.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/pause_settings.h"
#include "port/platform.h"
#include "port/pou.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/text_scale.h"
#include "port/tr.h"
#include "port/button_markup.h"
#include "port/ui_kit.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "driver/windowdrv.h"
#include "evt/evt_story.h"
#include "icon_ids.h"
#include "port/members.h" /* portIconOwnFace: a named partner's own face */
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "statuswindow.h"
#include "win/win_main.h"
#include <dolphin/os.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* --- what the pages say ---------------------------------------------------------------- */

/* a name the disc's text gives: a place (the Tattle log's area), a Tattle log entry, an item, a partner */
typedef struct Ref {
    char kind; /* 'P', 'U', 'I', 'M'; 0 none */
    int id;
    const char* area;
} Ref;
#define PL(a) {'P', 0, a}
#define UN(u) {'U', u, NULL}
#define IT(i) {'I', i, NULL}
#define PA(p) {'M', p, NULL}

/* from GSW 0 = from on (to the next one's): the story so far and what's next, each with its names in order;
 * where an item decides the next step (a ticket in hand), the other next step while it is in the pouch */
typedef struct Recap {
    short from;
    const char* soFar;
    Ref soFarRefs[2];
    const char* next;
    Ref nextRefs[2];
    int item;
    const char* nextHeld;
    Ref nextHeldRefs[2];
} Recap;

static const Recap kRecap[] = {
    {STORY_STG0_00_PROLOGUE, "Mario sailed to %s with a map that leads to treasure.", {PL("gor")},
     "Explore %s and look for the princess who sent the map.", {PL("gor")}},
    {STORY_STG0_07_GOOMBELLA_JOINS, "%s joined Mario to help read the map.", {PA(PARTNER_GOOMBELLA)},
     "Follow the clues down into %s, beneath the town.", {PL("tik")}},
    {STORY_STG0_16_FRANKLYS_HOUSE, "Under the town, the map showed where the first Crystal Star rests.", {{0}},
     "Make your way through %s and out to %s.", {PL("tik"), PL("hei")}},
    {STORY_STG1_00_PETAL_MEADOWS, "The first star is in %s, home of the dragon %s.", {PL("gon"), UN(UNIT_HOOKTAIL)},
     "Cross %s and ask around in %s for a way to the castle.", {PL("hei"), PL("nok")}},
    {STORY_STG1_07_KOOPS_JOINS, "%s joined the party to face the dragon.", {PA(PARTNER_KOOPS)},
     "Climb through %s and defeat %s.", {PL("gon"), UN(UNIT_HOOKTAIL)}},
    {STORY_STG1_17_FATHER_AND_SON_REUNITED, "%s was beaten, and the %s is yours.",
     {UN(UNIT_HOOKTAIL), IT(ITEM_DIAMOND_STAR)}, "Return to %s; the map points to %s next.", {PL("gor"), PL("win")}},
    {STORY_STG1_END_TO_STAGE_2, "The second star rests inside a great tree in %s.", {PL("win")},
     "Find a way into %s, with help from the woods' residents.", {PL("mri")}},
    {STORY_STG2_09_FLURRIE_JOINS, "%s joined the party, and the tree's hidden door is open.", {PA(PARTNER_FLURRIE)},
     "Free the tree's tiny residents and climb deep into %s.", {PL("mri")}},
    {STORY_STG2_21_04_ESCAPE, "The tiny residents now follow Mario through the tree.", {{0}},
     "Stop %s before the star is carried off.", {UN(UNIT_MAGNUS)}},
    {STORY_STG2_25_AFTER_THE_BOSS_BATTLE, "The %s is safe in Mario's hands.", {IT(ITEM_EMERALD_STAR)},
     "Head back to %s and see where the map points next.", {PL("gor")}},
    {STORY_STG2_40_THOUSAND_YEAR_DOOR, "The map now points to a city high in the sky.", {{0}},
     "Help someone in %s to earn a %s.", {PL("gor"), IT(ITEM_BLIMP_TICKET)}, ITEM_BLIMP_TICKET,
     "Take the %s and board the blimp from %s.", {IT(ITEM_BLIMP_TICKET), PL("gor")}},
    {STORY_STG2_END_TO_GLITZVILLE, "In %s, Mario signed up to fight in the arena.", {PL("tou")},
     "Win your matches and climb the ranks, and keep an eye out for odd letters.", {{0}}},
    {STORY_STG3_12_MINI_YOSHI_EGG, "%s hatched from an egg and joined the team.", {PA(PARTNER_YOSHI)},
     "Rise through the ranks and take on %s for the title.", {UN(UNIT_RAWK_HAWK)}},
    {STORY_STG3_30_NEW_CHAMPION, "Mario is now the champion of %s.", {PL("tou")},
     "Find out what the arena's owner is hiding.", {{0}}},
    {STORY_STG3_32_BOSS_BATTLE, "The arena's owner has shown his true face.", {{0}}, "Defeat %s and claim the %s.",
     {UN(UNIT_MACHO_GRUBBA), IT(ITEM_GOLD_STAR)}},
    {STORY_STG3_33_PEACH_THE_SECRET_WEAPON, "The %s is found, and %s is free of the scheme.",
     {IT(ITEM_GOLD_STAR), PL("tou")}, "Head back to %s and see where the map points next.", {PL("gor")}},
    {STORY_STG3_END_TO_STAGE_4, "The fourth star lies near %s, where a curse hangs over the town.", {PL("usu")},
     "Follow %s to %s and see what lurks there.", {PL("gra"), PL("jin")}},
    {STORY_STG4_10_02_TRADING_PLACES, "%s took Mario's name and his looks.", {UN(UNIT_DOOPLISS_CHAPTER4_FIGHT1)},
     "Win Mario's name back from %s.", {UN(UNIT_DOOPLISS_CHAPTER4_FIGHT1)}},
    {STORY_STG4_13_VIVIAN_JOINS, "%s joined the party to help win Mario's name back.", {PA(PARTNER_VIVIAN)},
     "Learn the thief's real name and beat %s.", {UN(UNIT_DOOPLISS_CHAPTER4_FIGHT2)}},
    {STORY_STG4_15_03_THE_RUBY_STAR, "Mario is himself again, and the %s is found.", {IT(ITEM_RUBY_STAR)},
     "In %s, find a sailor willing to sail to %s.", {PL("gor"), PL("muj")}},
    {STORY_STG4_END_OFF_TO_THE_KEYS, "The ship ran aground on %s, and the crew scattered.", {PL("muj")},
     "Round up the crew and search the island for its hidden cave.", {{0}}},
    {STORY_STG5_18_01_BOBBERY_JOINS, "%s joined the party, ready to sail again.", {PA(PARTNER_BOBBERY)},
     "Search %s for the next star.", {PL("dou")}},
    {STORY_STG5_33_CORTEZ_AND_THE_TREASURE, "%s is no longer a foe, and the ship is ready.", {UN(UNIT_CORTEZ)},
     "Drive off the attack on the island's shore.", {{0}}},
    {STORY_STG5_44_PEACH_TECS_REQUEST_2, "The %s is safe, and everyone sailed back to %s.",
     {IT(ITEM_SAPPHIRE_STAR), PL("gor")}, "Help the people of %s to earn a %s.", {PL("gor"), IT(ITEM_TRAIN_TICKET)},
     ITEM_TRAIN_TICKET, "Take the %s and board the train in %s.", {IT(ITEM_TRAIN_TICKET), PL("gor")}},
    {STORY_STG5_END_THE_TRAIN_LEAVES, "Mario is riding the %s to %s.", {PL("rsh"), PL("pik")},
     "Help the passengers with their troubles along the way.", {{0}}},
    {STORY_STG6_21_DAY_2, "Odd things keep happening on the %s.", {PL("rsh")},
     "Catch whoever is behind the trouble on board.", {{0}}},
    {STORY_STG6_27_RIVERSIDE_STATION, "The train stopped at %s, and the way ahead is blocked.", {PL("eki")},
     "Climb through %s and lower the bridge for the train.", {PL("eki")}},
    {STORY_STG6_45_DAY_3_STARTS, "The train is moving again, but something lies in wait.", {{0}},
     "Protect the train from %s.", {UN(UNIT_SMORG)}},
    {STORY_STG6_48_01_ARRIVING_AT_POSHLEY, "The train arrived in %s.", {PL("pik")}, "Find the real star hidden in %s.",
     {PL("pik")}},
    {STORY_STG6_54_WELCOME_BACK, "The %s is found, and the map points farther still.", {IT(ITEM_GARNET_STAR)},
     "Head back to %s and see where the map points next.", {PL("gor")}},
    {STORY_STG6_END_ULTRA_HAMMER, "The next star is somewhere above %s.", {PL("bom")},
     "Find a way to reach the sky from %s.", {PL("bom")}},
    {STORY_STG7_06_TO_THE_MOON, "Mario reached %s, where a hidden base waits.", {PL("moo")},
     "Get inside %s and find the last star.", {PL("aji")}},
    {STORY_STG7_25_00_BOWSER_POSHLEY_HEIGHTS, "The %s is in hand, and all seven stars are found.",
     {IT(ITEM_CRYSTAL_STAR)}, "Return to %s and open the great door.", {PL("tik")}},
    {STORY_STG7_END_TO_THE_LAST_DUNGEON, "The great door is open, and %s lies beyond it.", {PL("las")},
     "Go deeper into %s and stop the plot inside.", {PL("las")}},
    {STORY_STG8_15_GRODUS, "At the heart of the palace, %s is waiting.", {UN(UNIT_GRODUS)},
     "Defeat %s and stop the shadow behind him.", {UN(UNIT_GRODUS)}},
    {STORY_STG8_END_AFTER_THE_BATTLE, "The shadow was beaten, and peace returned.", {{0}},
     "The story is done: explore, finish side quests, or take on new challenges.", {{0}}},
};

/* GSW 0 at the end of each chapter (as save_info_pc.c): the chapter is the first one not over */
static const s32 kChapterEnd[] = {
    STORY_STG0_END_TO_STAGE_1,      STORY_STG1_END_TO_STAGE_2,       STORY_STG2_END_TO_GLITZVILLE,
    STORY_STG3_END_TO_STAGE_4,      STORY_STG4_END_OFF_TO_THE_KEYS,  STORY_STG5_END_THE_TRAIN_LEAVES,
    STORY_STG6_END_ULTRA_HAMMER,    STORY_STG7_END_TO_THE_LAST_DUNGEON, STORY_STG8_END_AFTER_THE_BATTLE,
};
/* the areas the Tattle log names (menu_monosiri_<area>) */
static const char* const kNamedAreas[] = {"gor", "tik", "hei", "nok", "gon", "win", "mri", "tou", "usu", "gra", "jin",
                                          "muj", "dou", "rsh", "hom", "eki", "pik", "bom", "moo", "aji", "las"};
/* the status bar's faces (statuswindow.c's party_icon; Yoshi's by his colour) */
static const u16 kPartyFace[8] = {ICON_1A4, ICON_1A4, ICON_1A5, ICON_1A6, ICON_1A7, ICON_1AE, ICON_1AF, ICON_1B0};
static const u16 kYoshiFace[7] = {ICON_1A7, ICON_1A8, ICON_1A9, ICON_1AA, ICON_1AB, ICON_1AC, ICON_1AD};
/* the partners in the order they join */
static const int kPartyOrder[7] = {PARTNER_GOOMBELLA, PARTNER_KOOPS, PARTNER_FLURRIE, PARTNER_YOSHI,
                                   PARTNER_VIVIAN, PARTNER_BOBBERY, PARTNER_MSMOWZ};

/* a text of the game's with its control tags and line breaks left out */
static void plainText(const char* s, char* out, size_t size) {
    size_t n = 0;
    out[0] = '\0';
    if (s == NULL) {
        return;
    }
    for (; *s != '\0' && n + 1 < size; s++) {
        if (*s == '<') {
            while (*s != '\0' && *s != '>') {
                s++;
            }
            if (*s == '\0') {
                break;
            }
            continue;
        }
        if (*s == '\n') {
            continue;
        }
        out[n++] = *s;
    }
    out[n] = '\0';
}

static int namedArea(const char* area) {
    size_t i;
    for (i = 0; i < sizeof(kNamedAreas) / sizeof(kNamedAreas[0]); i++) {
        if (strcmp(kNamedAreas[i], area) == 0) {
            return 1;
        }
    }
    return 0;
}

static void placeName(const char* area, char* out, size_t size) {
    char tag[40];
    snprintf(tag, sizeof(tag), "menu_monosiri_%s", area);
    plainText(namedArea(area) ? msgSearch(tag) : "?", out, size);
}

static void partnerName(int pid, char* out, size_t size) {
    char tag[16];
    if (pid == PARTNER_YOSHI) {
        plainText(pouchGetYoshiName(), out, size);
        return;
    }
    snprintf(tag, sizeof(tag), "name_party%d", pid - 1);
    plainText(msgSearch(tag), out, size);
}

static void refName(const Ref* r, char* out, size_t size) {
    out[0] = '\0';
    switch (r->kind) {
        case 'P':
            placeName(r->area, out, size);
            break;
        case 'U': {
            const TattleEntry* t = battleGetUnitMonosiriPtr(r->id);
            plainText(t != NULL && t->enemyTag != NULL ? msgSearch(t->enemyTag) : "?", out, size);
            break;
        }
        case 'I':
            plainText(msgSearch(itemDataTable[r->id].name), out, size);
            break;
        case 'M':
            partnerName(r->id, out, size);
            break;
        default:
            break;
    }
}

/* english (with up to two %s) in the menu language, its names filled in from the disc's text */
static void sentence(const char* english, const Ref* refs, char* out, size_t size) {
    char a[64], b[64];
    refName(&refs[0], a, sizeof(a));
    refName(&refs[1], b, sizeof(b));
    snprintf(out, size, portTrGame(english), a, b);
}

static int chapterOf(int story) {
    int i;
    for (i = 0; i < (int)(sizeof(kChapterEnd) / sizeof(kChapterEnd[0])); i++) {
        if (story < kChapterEnd[i]) {
            return i;
        }
    }
    return 9;
}

static const Recap* recapOf(int story) {
    const Recap* r = &kRecap[0];
    size_t i;
    for (i = 0; i < sizeof(kRecap) / sizeof(kRecap[0]); i++) {
        if (kRecap[i].from <= story) {
            r = &kRecap[i];
        }
    }
    return r;
}

/* --- the pages as shown ---------------------------------------------------------------- */

#define PAGES 3
#define LINES 6
#define MEMBERS 8

static struct {
    int story, chapter;
    char heading[64];
    char place[96];
    char away[96];
    char soFar[LINES][PORT_PAUSE_WRAP_LINE];
    int soFarLines;
    char next[LINES][PORT_PAUSE_WRAP_LINE];
    int nextLines;
    char whereNext[96];
    int members;
    char memberName[MEMBERS][48];
    u16 memberFace[MEMBERS];
} sPage;

/* (Large text and a phone's floor, port/include/port/text_scale.h: every letter, line step and the card's height
   grow by SG, to a quarter: the card then stands 425 of the screen's 480 high, still in its middle; the lines
   wrap at the size they are drawn) */
#define SG portUiGameScaleK(0.8f, 1.0f)
#define CARD_W 520.0f
#define CARD_H (340.0f * SG)
#define CARD_X (-CARD_W / 2.0f)
#define CARD_Y (2.0f + CARD_H / 2.0f)
#define TEXT_W (CARD_W - 64.0f)
/* (the body the size of the game's own help text; headings a message window's) */
#define BODY_SCALE (0.8f * SG)
#define LINE_H (28.0f * SG)

typedef struct Box {
    float x, y, w, h;
} Box;
static const Box* skipBox(void) {
    static Box b;
    b = (Box){CARD_X + 26.0f, CARD_Y - CARD_H + 52.0f * SG, 160.0f, 34.0f * SG};
    return &b;
}
static const Box* nextBox(void) {
    static Box b;
    b = (Box){CARD_X + CARD_W - 26.0f - 160.0f, CARD_Y - CARD_H + 52.0f * SG, 160.0f, 34.0f * SG};
    return &b;
}
/* Options (port/include/port/pou.h: the Story recap row, where "don't show this again" is its Off), between the two */
static const Box* optBox(void) {
    static Box b;
    b = (Box){-70.0f, CARD_Y - CARD_H + 52.0f * SG, 140.0f, 34.0f * SG};
    return &b;
}
static int sOptions; /* the Options button counts now: its key is drawn */

static int sShowing, sPageAt, sAge, sOwnLevel;
int portHudShowing(void); /* statuswindow.c: the HUD bars up or sliding */
static int sFade = -1; /* frames into the card's closing fade, -1 when none */
static int sAsk;          /* __atomic: the Journal asked for it */
static int sPending;      /* a file loaded after days away: shown once the field can take it */
static int sPendingWait;  /* frames waited for that */
static int sAwayDays = -1; /* the days away shown on the first page, -1 none (asked for from the Journal) */

static void build(void) {
    const int story = swStoryPeek();
    const Recap* r = recapOf(story);
    const PouchData* pouch = pouchGetPtr();
    char text[512], area[8];
    int i;
    memset(&sPage, 0, sizeof(sPage));
    sPage.story = story;
    sPage.chapter = chapterOf(story);
    if (sPage.chapter == 0) {
        snprintf(sPage.heading, sizeof(sPage.heading), "%s", portTrGame("Prologue"));
    } else if (sPage.chapter >= 9) {
        snprintf(sPage.heading, sizeof(sPage.heading), "%s", portTrGame("After the story"));
    } else {
        snprintf(sPage.heading, sizeof(sPage.heading), portTrGame("Chapter %d"), sPage.chapter);
    }
    snprintf(area, sizeof(area), "%.3s", gp != NULL ? (const char*)gp->currentMapName : "");
    if (namedArea(area)) {
        char name[64];
        placeName(area, name, sizeof(name));
        snprintf(sPage.place, sizeof(sPage.place), portTrGame("Where you are: %s"), name);
    }
    if (sAwayDays > 0) {
        snprintf(sPage.away, sizeof(sPage.away), portTrGame("You last played %d days ago."), sAwayDays);
    }
    sentence(r->soFar, r->soFarRefs, text, sizeof(text));
    sPage.soFarLines = portPauseWrapLines(text, TEXT_W, BODY_SCALE, sPage.soFar, LINES);
    if (r->nextHeld != NULL && pouchCheckItem((u32)r->item)) {
        sentence(r->nextHeld, r->nextHeldRefs, text, sizeof(text));
    } else {
        sentence(r->next, r->nextRefs, text, sizeof(text));
    }
    sPage.nextLines = portPauseWrapLines(text, TEXT_W, BODY_SCALE, sPage.next, LINES);
    {
        const char* nextArea = NULL;
        const char* step = NULL;
        /* (not when it is where Mario is: the first page's "Where you are" already names it) */
        if (portJournalNextStep(&nextArea, &step) && namedArea(nextArea) && strncmp(nextArea, area, 3) != 0) {
            char name[64];
            placeName(nextArea, name, sizeof(name));
            snprintf(sPage.whereNext, sizeof(sPage.whereNext), "%s %s", portTrGame("Where next:"), name);
        }
    }
    /* the party: the hero first (the pick's name and face), then each partner who has joined */
    snprintf(sPage.memberName[0], sizeof(sPage.memberName[0]), "%s", portTrGame("Mario"));
    sPage.memberFace[0] = ICON_1A3;
    sPage.members = 1;
    for (i = 0; pouch != NULL && i < 7; i++) {
        const int pid = kPartyOrder[i];
        const u16 flags = pouch->partyData[pid].flags;
        if (!(flags & POUCH_PARTY_FLAG_JOINED) || (flags & POUCH_PARTY_FLAG_AWAY)) {
            continue;
        }
        partnerName(pid, sPage.memberName[sPage.members], sizeof(sPage.memberName[0]));
        if (pid == PARTNER_YOSHI) {
            const int c = pouchGetPartyColor(PARTNER_YOSHI);
            sPage.memberFace[sPage.members] = (u16)portIconOwnFace(kYoshiFace[c >= 0 && c < 7 ? c : 6]);
        } else {
            /* (each partner named here her own face, never one worn in her place: PORT_ICON_OWN_FACE) */
            sPage.memberFace[sPage.members] = (u16)portIconOwnFace(kPartyFace[pid]);
        }
        printf("[recap] party face %d: partner %d, icon 0x%x (her own: game icon 0x%x)\n", sPage.members, pid,
               (unsigned)sPage.memberFace[sPage.members], portIconOwnFaceGame(sPage.memberFace[sPage.members]));
        sPage.members++;
    }
    printf("[recap] built: story %d, chapter %d, map %s, %d in the party, away %d days\n", story, sPage.chapter,
           gp != NULL ? (const char*)gp->currentMapName : "", sPage.members, sAwayDays);
    printf("[recap] so far: %s\n[recap] next: %s\n", sPage.soFar[0], sPage.next[0]);
    fflush(stdout);
}

/* --- drawing ---------------------------------------------------------------------------- */

static const GXColor kInk = {0x00, 0x00, 0x00, 0xFF}; /* (the game's windows' ink) */
static const GXColor kSoft = {0x70, 0x62, 0x52, 0xFF};
static const GXColor kGold = {0xC0, 0x80, 0x10, 0xFF};
static const GXColor kRed = {0x98, 0x2C, 0x20, 0xFF};

static float textWidth(const char* s, float scale) {
    return (float)FontGetMessageWidth(s) * scale;
}

/* a text at (x, y) (its top left), narrowed to room */
static void textIn(float x, float y, float scale, float room, GXColor c, u8 a, const char* s) {
    const float w = textWidth(s, scale);
    FontDrawStart_alpha(a);
    if (w > room && w > 0.0f) {
        FontDrawScaleVec((Vec){scale * room / w, scale, scale});
    } else {
        FontDrawScale(scale);
    }
    FontDrawColor((GXColor){c.r, c.g, c.b, a});
    FontDrawString(x, y, s);
}

static void centred(float y, float scale, GXColor c, u8 a, const char* s) {
    const float room = CARD_W - 60.0f;
    const float w = textWidth(s, scale);
    textIn(-(w < room ? w : room) / 2.0f, y, scale, room, c, a, s);
}

static void button(const Box* b, const char* label, u8 a) {
    /* its button's picture ({A}: port/button_markup.h) centred on the capitals, a little over their height */
    const float keepText = portButtonsGameTextScale((0.7f * SG)), keepIcon = portButtonsGameIconScale(PORT_UI_KEY_ICON);
    const float lw = textWidth(label, (0.7f * SG)), room = b->w - 20.0f;
    portUiKey(b->x, b->y, b->w, b->h, 0, a); /* (the kit's key: the game's small window) */
    textIn(b->x + (b->w - (lw < room ? lw : room)) / 2.0f, b->y - 6.0f * SG, (0.7f * SG), room, kInk, a, label);
    portButtonsGameIconScale(keepIcon);
    portButtonsGameTextScale(keepText);
}

static int inBox(const Box* b, float x, float y) {
    return x >= b->x && x <= b->x + b->w && y <= b->y && y >= b->y - b->h;
}

static u8 sIconAlpha = 0xFF; /* (the card's: its icons fade out with it) */
static void drawIcon(float x, float y, u16 id, float scale) {
    Vec at = {x, y, 0.0f};
    iconDispGxAlpha(&at, ICON_DISP_2D, id, sIconAlpha, scale);
}

static void disp(CameraId cam, void* param) {
    const u32 seed = portRandState();
    u8 a = 0xFF; /* (the window opens as the game's, its contents with it) */
    const float left = CARD_X + 32.0f;
    static PortUiOpen sUi; /* the window opening and closing as the game's (port/ui_kit.h) */
    char pos[16];
    float y;
    int i;
    (void)cam;
    (void)param;
    if (!sShowing) {
        /* closing: the card fades out here with its page on it (the kit's own close of a dialog no longer drawn
           is a blank card: a white box faded out after the words had gone) */
        float fade;
        if (sFade < 0) {
            return;
        }
        if (sFade == 0) {
            sUi.w = 0.0f; /* (no blank card from the kit: this one is drawn here) */
            portUiOpenEnd(&sUi, 0);
        }
        fade = portUiOpenScale(sFade++, 1);
        if (fade <= 0.0f) {
            sFade = -1;
            return;
        }
        portUiWindowKind(PORT_UI_WIN_MENU, CARD_X, CARD_Y, CARD_W, CARD_H, PORT_UI_WHITE, fade);
        a = (u8)(255.0f * fade);
    } else {
        if (!sUi.live && portHudShowing() && sAge < 40) {
            /* (it waits for the HUD's bars to slide off: through its see-through first frames they slid off over
               its tab and corner) */
            portRandSetState(seed);
            return;
        }
        a = 0xFF;
        sFade = -1;
        sUi.sound = 1;
        if (!portUiDialog(&sUi, CARD_X, CARD_Y, CARD_W, CARD_H, 0)) {
            portRandSetState(seed);
            return;
        }
        a = (u8)(255.0f * portUiDialogAlpha(&sUi)); /* (its words fade in with the window, as they fade out) */
        if (a == 0) {
            portRandSetState(seed);
            return;
        }
    }
    sIconAlpha = a;
    {
        /* its name on the game's blue title tab, across the window's top edge (winmgr's titled windows) */
        const char* title = portTrGame("Previously on...");
        const float tw = textWidth(title, 0.8f) + 48.0f;
        portUiTitleTab(0.0f, CARD_Y + 14.0f, tw > CARD_W - 80.0f ? CARD_W - 80.0f : tw, title, a);
    }
    snprintf(pos, sizeof(pos), "%d/%d", sPageAt + 1, PAGES);
    textIn(CARD_X + CARD_W - 28.0f - textWidth(pos, 0.65f * SG), CARD_Y - 16.0f * SG, 0.65f * SG, 60.0f, kSoft, a, pos);
    y = CARD_Y - 40.0f * SG;
    if (sPageAt == 0) {
        /* (the Crystal Stars have no icon of their own, icon 0: the game draws them as models) */
        drawIcon(left + 20.0f, y - 30.0f * SG, (u16)itemDataTable[ITEM_MAGICAL_MAP].icon_id, 1.0f);
        textIn(left + 52.0f, y, 1.0f * SG, TEXT_W - 52.0f, kRed, a, sPage.heading);
        y -= 32.0f * SG;
        if (sPage.place[0] != '\0') {
            textIn(left + 52.0f, y, 0.75f * SG, TEXT_W - 52.0f, kInk, a, sPage.place);
        }
        y -= 40.0f * SG;
        textIn(left, y, 0.85f * SG, TEXT_W, kGold, a, portTrGame("The story so far"));
        y -= 32.0f * SG;
        for (i = 0; i < sPage.soFarLines; i++, y -= LINE_H) {
            textIn(left, y, BODY_SCALE, TEXT_W, kInk, a, sPage.soFar[i]);
        }
        if (sPage.away[0] != '\0') {
            textIn(left, CARD_Y - CARD_H + 82.0f * SG, 0.65f * SG, TEXT_W, kSoft, a, sPage.away);
        }
    } else if (sPageAt == 1) {
        textIn(left, y, 1.0f * SG, TEXT_W, kRed, a, portTrGame("What's next"));
        y -= 40.0f * SG;
        for (i = 0; i < sPage.nextLines; i++, y -= LINE_H) {
            textIn(left, y, BODY_SCALE, TEXT_W, kInk, a, sPage.next[i]);
        }
        if (sPage.whereNext[0] != '\0') {
            y -= 16.0f * SG;
            drawIcon(left + 12.0f, y - 22.0f * SG, (u16)itemDataTable[ITEM_MAGICAL_MAP].icon_id, 0.6f);
            textIn(left + 30.0f, y, 0.75f * SG, TEXT_W - 30.0f, kSoft, a, sPage.whereNext);
        }
    } else {
        textIn(left, y, 1.0f * SG, TEXT_W, kRed, a, portTrGame("Your party"));
        y -= 44.0f * SG;
        for (i = 0; i < sPage.members; i++) {
            /* two columns of four */
            const float cx = left + (i < 4 ? 0.0f : TEXT_W / 2.0f);
            const float cy = y - (float)(i % 4) * 40.0f * SG;
            drawIcon(cx + 18.0f, cy - 30.0f * SG, sPage.memberFace[i], 0.8f);
            textIn(cx + 44.0f, cy - 1.0f, 0.8f * SG, TEXT_W / 2.0f - 52.0f, kInk, a, sPage.memberName[i]);
        }
        if (sPage.members == 1) {
            textIn(left + TEXT_W / 2.0f, y - 1.0f, 0.8f * SG, TEXT_W / 2.0f, kSoft, a, portTrGame("No partners yet."));
        }
    }
    if (sPageAt + 1 < PAGES) { /* (on the last page Skip would only be Close again) */
        button(skipBox(), portTrGame("{B} Skip"), a);
    }
    button(nextBox(), portTrGame(sPageAt + 1 < PAGES ? "{A} Next" : "{A} Close"), a);
    if (sOptions && sShowing) {
        button(optBox(), portPouPrompt(), a);
    }
    portRandSetState(seed);
}

/* --- showing it ------------------------------------------------------------------------- */

int portStoryRecapShowing(void) {
    return sShowing;
}

static void recapOpen(void) {
    sShowing = 1;
    sPageAt = 0;
    sAge = 0;
    build();
    if (marioStGetSystemLevel() == 0) {
        marioStSystemLevel(1); /* (the field waits under it) */
        sOwnLevel = 1;
    }
    statusWinForceClose();
    printf("[recap] shown (%s)\n", sAwayDays > 0 ? "after days away" : "from the Journal");
    fflush(stdout);
}

static void recapClose(const char* how) {
    if (!sShowing) {
        return;
    }
    sShowing = 0;
    sFade = 0; /* (the card fades out with its page: disp) */
    if (sOwnLevel) {
        marioStSystemLevel(0);
        sOwnLevel = 0;
    }
    statusWinForceCloseClear();
    psndSFXOn((const char*)0x20013);
    printf("[recap] closed (%s, on page %d)\n", how, sPageAt + 1);
    fflush(stdout);
}

static void turn(int dir) {
    const int to = sPageAt + dir;
    if (to >= PAGES) {
        recapClose("read");
        return;
    }
    if (to < 0) {
        portUiSfx(PORT_UI_SFX_CANT);
        return;
    }
    sPageAt = to;
    psndSFXOn((const char*)0x20035);
    printf("[recap] page %d\n", sPageAt + 1);
    fflush(stdout);
}

/* the field can take it: no scene, menu or window, the hero's controls his */
static int fieldIdle(void) {
    return seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq() &&
           marioStGetSystemLevel() == 0 && !winCheck() && marioChkKey() && marioChkCtrl();
}

/* the recap at all (the Journal's Recap entry reads it whenever asked) */
static int allowed(void) {
    return gp != NULL && portLabOn("recap") && !portReplayActive() && !portStateSyncOn();
}

/* the recap by itself after days away (no switch since settings merge 8: Story recap's Off is recap_on 0,
 * story_recap.cpp; the Journal's entry stays) */
static int awayAllowed(void) {
    const int* on = portSettingsFind("recap_on");
    return allowed() && on != NULL && *on != 0;
}

/* --- when the file was last played -------------------------------------------------------- */

static void playedPath(char* out, size_t size, int slot) {
    snprintf(out, size, "%s/Recap/%s/file%d.txt", portPracticeUserDir(), PORT_GAME_ID, slot + 1);
}

static int slotNow(void) {
    return gp != NULL && gp->lastSlot >= 0 && gp->lastSlot <= 3 ? (int)gp->lastSlot : -1;
}

/* seconds since 1970 it was last played, from its record (same player's name), else 0 */
static long long playedRead(int slot) {
    char path[1024], line[96], name[24];
    long long played = 0;
    int same = 1;
    FILE* f;
    if (slot < 0) {
        return 0;
    }
    playedPath(path, sizeof(path), slot);
    snprintf(name, sizeof(name), "%.16s", (const char*)gp->playerName);
    if ((f = portFopen(path, "r")) == NULL) {
        return 0;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strncmp(line, "name=", 5) == 0) {
            same = strcmp(line + 5, name) == 0; /* (another game begun in the slot since: not its time) */
        } else if (strncmp(line, "played=", 7) == 0) {
            played = atoll(line + 7);
        }
    }
    fclose(f);
    return same ? played : 0;
}

static void playedWrite(int slot) {
    char path[1024];
    FILE* f;
    if (slot < 0 || portReplayActive()) {
        return;
    }
    snprintf(path, sizeof(path), "%s/Recap", portPracticeUserDir());
    portMkdir(path);
    snprintf(path, sizeof(path), "%s/Recap/%s", portPracticeUserDir(), PORT_GAME_ID);
    portMkdir(path);
    playedPath(path, sizeof(path), slot);
    if ((f = portFileWriteOpen(path, "w")) == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut: when this file was last played, for its recap (port/include/port/story_recap.h)\n");
    fprintf(f, "name=%.16s\nplayed=%lld\n", (const char*)gp->playerName, (long long)time(NULL));
    portFileWriteCloseQuick(f, path);
}

/* a file was just loaded: how long since it was played, and whether its recap is due */
static void fileLoaded(void) {
    const char* test = getenv("TTYD_RECAP_AGE_DAYS");
    const int slot = slotNow();
    const int* days = portSettingsDeclare("recap_days", 3, 1, 30);
    long long away = -1;
    sPending = 0;
    if (gp == NULL) {
        return;
    }
    if (test != NULL && test[0] != '\0') {
        away = (long long)atoi(test) * 86400;
    } else {
        long long played = playedRead(slot);
        if (played <= 0 && gp->saveTime > 0) {
            /* none yet: the save's own time (the GameCube's clock counts from 2000) */
            played = (long long)OSTicksToSeconds(gp->saveTime) + 946684800LL;
        }
        if (played > 0) {
            away = (long long)time(NULL) - played;
        }
    }
    playedWrite(slot);
    if (away < 0 || away > 50LL * 365 * 86400) {
        away = -1; /* (no time, or a clock that says nonsense: no recap) */
    }
    printf("[recap] file loaded (slot %d, story %d): away %lld s, recap after %d days%s\n", slot, (int)swStoryPeek(),
           away, *days, awayAllowed() ? "" : " (off)");
    fflush(stdout);
    if (!awayAllowed() || swStoryPeek() <= 0 || away < (long long)*days * 86400) {
        return;
    }
    if (getenv("TTYD_FAST") != NULL && (test == NULL || test[0] == '\0')) {
        return; /* tests: only when asked for */
    }
    sPending = 1;
    sPendingWait = 0;
    sAwayDays = (int)(away / 86400);
}

/* --- each frame ------------------------------------------------------------------------- */

void portStoryRecapFrame(void) {
    static int sLoadsSeen = -1, sPlayedFrames;
    static SequenceType sPrevSeq = SEQ_UNDEFINED;
    const int loads = portPracticeFileLoads();
    const SequenceType seq = seqGetSeq();
    if (seq != sPrevSeq) {
        if (seq == SEQ_TITLE || seq == SEQ_GAME_OVER) {
            sPending = 0; /* (back to the title: not the file's any more; a file loaded from the title is after) */
        }
        sPrevSeq = seq;
    }
    if (sLoadsSeen < 0) {
        sLoadsSeen = 0;
    }
    if (loads != sLoadsSeen) {
        sLoadsSeen = loads;
        fileLoaded();
    }
    if (gp == NULL || seqGetSeq() == SEQ_TITLE || seqGetSeq() == SEQ_GAME_OVER) {
        sFade = -1;
        if (sShowing) {
            sShowing = 0;
            sOwnLevel = 0;
            statusWinForceCloseClear();
        }
        __atomic_store_n(&sAsk, 0, __ATOMIC_SEQ_CST);
        return;
    }
    /* the last-played time kept up to date while the file is played */
    if (seqGetSeq() == SEQ_GAME && ++sPlayedFrames >= 2 * 60 * 60) {
        sPlayedFrames = 0;
        playedWrite(slotNow());
    }
    if (!sShowing) {
        if (__atomic_load_n(&sAsk, __ATOMIC_SEQ_CST) && fieldIdle()) {
            __atomic_store_n(&sAsk, 0, __ATOMIC_SEQ_CST);
            if (allowed()) {
                sPending = 0;
                sAwayDays = -1;
                recapOpen();
            }
        } else if (sPending) {
            if (!awayAllowed() || ++sPendingWait > 5 * 60 * 60) {
                sPending = 0; /* (never idle for five minutes: not now) */
            } else if (fieldIdle()) {
                if (sPendingWait > 0 && ++sAge >= 40) { /* (the room settled first) */
                    sPending = 0;
                    recapOpen();
                }
            } else {
                sAge = 0;
            }
        }
        if (!sShowing) {
            if (sFade >= 0) {
                dispEntry(CAMERA_2D, 900.0f, 2, disp, NULL); /* (closing: its fade) */
            }
            return;
        }
    }
    sAge++;
    {
        /* the mouse and touch: Skip, Next, else the left half back a page and the right half on */
        float gx, gy;
        /* its Options: the button (taken by portPouPad, which opens them), a click or a tap on its key below;
           while their window is up the card takes no click of its own */
        sOptions = portPouOffer("story_recap", 0.0f, 0.0f, 0.0f, 0.0f, PORT_POU_HELD);
        if (portPouShowing()) {
            /* (the Options window has the pointer) */
        } else if (portMenuPoint(&gx, &gy) == 1) {
            if (sOptions && inBox(optBox(), gx, gy)) {
                printf("[s3] recap: options (by the pointer)\n");
                fflush(stdout);
                portPouOpenFor("story_recap");
            } else if (sPageAt + 1 < PAGES && inBox(skipBox(), gx, gy)) {
                recapClose("skipped");
            } else if (inBox(nextBox(), gx, gy) || gx >= 0.0f) {
                turn(1);
            } else {
                turn(-1);
            }
        }
    }
    if (sShowing) {
        dispEntry(CAMERA_2D, 900.0f, 2, disp, NULL);
    }
}

void portStoryRecapPad(PADStatus* pads) {
    static u16 sHeld = 0xFFFF, sSwallow;
    u16 now = 0, pressed;
    int i;
    if (!sShowing) {
        if (sSwallow != 0) {
            u16 still = 0;
            for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
                if (pads[i].err == PAD_ERR_NONE) {
                    still |= pads[i].button & sSwallow;
                    pads[i].button &= (u16)~sSwallow;
                }
            }
            sSwallow = still; /* (the A that closed it isn't the field's too) */
        }
        sHeld = 0xFFFF; /* (what's held as it opens doesn't count until let go) */
        return;
    }
    portMenuMark(0xF); /* (anyone's, every controller's confirm and back: port/include/port/menu_buttons.h) */
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (pads[i].err == PAD_ERR_NONE) {
            now |= pads[i].button;
            if (pads[i].stickX > 48) {
                now |= PAD_BUTTON_RIGHT;
            } else if (pads[i].stickX < -48) {
                now |= PAD_BUTTON_LEFT;
            }
        }
    }
    pressed = now & (u16)~sHeld;
    sHeld = now;
    if (sAge > 8) {
        if (pressed & (PAD_BUTTON_B | PAD_BUTTON_START)) {
            sSwallow = now & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_START);
            recapClose("skipped");
        } else if (pressed & (PAD_BUTTON_A | PAD_BUTTON_RIGHT)) {
            sSwallow = now & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_START);
            turn(1);
        } else if (pressed & PAD_BUTTON_LEFT) {
            turn(-1);
        }
    }
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        pads[i].button = 0;
        pads[i].stickX = pads[i].stickY = 0;
        pads[i].substickX = pads[i].substickY = 0;
        pads[i].triggerLeft = pads[i].triggerRight = 0;
        pads[i].analogA = pads[i].analogB = 0;
        pads[i].extButton = 0;
    }
}

/* --- the Journal ------------------------------------------------------------------------ */

int portStoryRecapJournalEntry(void) {
    return allowed() && pouchGetPtr() != NULL;
}

void portStoryRecapAsk(void) {
    __atomic_store_n(&sAsk, 1, __ATOMIC_SEQ_CST);
    printf("[recap] asked for from the Journal\n");
    fflush(stdout);
}

const char* portStoryRecapJournalMsg(const char* tag) {
    static char sHelp[320];
    if (strcmp(tag, "pc_menu_recap") != 0) {
        return NULL;
    }
    portPauseWrap(portTrGame("Previously on...: the story so far, what to do next and your party."), sHelp,
                  sizeof(sHelp));
    return sHelp;
}
