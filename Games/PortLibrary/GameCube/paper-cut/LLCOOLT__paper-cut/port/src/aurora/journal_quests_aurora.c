/* Map pins and the quest log in the Start menu's Journal (port/include/port/journal_quests.h).
 *
 * The pins are a save file's own, kept beside the save in a text file per slot ("pin=<x>,<y>,<map>" lines, the
 * map's place units, the nearest place's map name) under a "save=<id>" line naming the save they are for, read
 * again as a file is loaded (port/include/port/journal_quests.h). The Quests book is built
 * as it opens, as the Tracker's is (tracker_journal_aurora.c): pages of rows, two to a spread. Draw-only, and
 * the game's random numbers kept as they were (the font takes two a letter). */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/labs.h"
#include "port/button_markup.h"
#include "port/cardsave_pc.h"
#include "port/clue_notebook.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/journal_hint.h"
#include "port/journal_quests.h"
#include "port/menu_tap.h"
#include "port/mod_host.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/place_names.h"
#include "port/platform.h"
#include "port/practice.h"
#include "port/qol.h"
#include "port/remake_worldmap.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/tr.h"
#include "port/troubles_more.h"
#include "port/ui_kit.h"
#include "port/warp_map.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "icon_ids.h"
#include "manager/fontmgr.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "version.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- the pins --- */

typedef struct Pin {
    float x, y;
    char map[16];
} Pin;

static struct {
    int slot; /* the slot read (-1 none) */
    int count;
    Pin pins[PORT_PIN_MAX];
    char save[32]; /* the save file's id they are for (portCardSlotId; "" before its first save) */
} sPins = {-1};

static int sNewGameSlot = -1; /* a new game's slot, loaded: its pins file (an unsaved game's before) dropped */

static char sSaid[160]; /* a pin's change, for the map's help */
static int sSaidFrames;

static void pinPath(char* out, size_t size, int slot) {
#if VERSION == VERSION_JP
    const char* v = "jp";
#elif VERSION == VERSION_EU
    const char* v = "eu";
#else
    const char* v = "us";
#endif
    snprintf(out, size, "%s/journal_%s_file%d.txt", portPracticeUserDir(), v, slot + 1);
}

static int playing(void) {
    return gp != NULL && (seqGetSeq() == SEQ_GAME || seqGetSeq() == SEQ_BATTLE || seqGetSeq() == SEQ_MAP_CHANGE);
}

static void pinsWrite(void);

/* the slot's pins file, as the file in play's: its first line "save=<id>" names the save file the pins are for
 * (a file from before the stamp has none: its pins kept). Pins of another save (the slot's file deleted, copied
 * over, put back from a backup or the library since) or found under a new game are dropped. blank: pins stamped
 * "" (the file's before it had an id) are the file's, stamped now with its id (its first save). */
static void pinsRead(int slot, int blank) {
    char path[512], line[128], stamp[32] = "";
    const int fresh = sNewGameSlot >= 0 && slot == sNewGameSlot;
    int stamped = 0;
    FILE* f;
    sPins.slot = slot;
    sPins.count = 0;
    portCardSlotId(slot, sPins.save, sizeof(sPins.save));
    pinPath(path, sizeof(path), slot);
    f = portFopen(path, "r");
    if (f == NULL) {
        sNewGameSlot = -1;
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        Pin* p = &sPins.pins[sPins.count];
        char map[16] = "";
        if (strncmp(line, "save=", 5) == 0) {
            stamped = 1;
            if (sscanf(line + 5, "%31[0-9a-f]", stamp) != 1) {
                stamp[0] = '\0';
            }
        } else if (sPins.count < PORT_PIN_MAX && sscanf(line, "pin=%f,%f,%15[^\r\n]", &p->x, &p->y, map) >= 2) {
            snprintf(p->map, sizeof(p->map), "%s", map);
            sPins.count++;
        }
    }
    fclose(f);
    if (fresh || (stamped && strcmp(stamp, sPins.save) != 0 && !(blank && stamp[0] == '\0'))) {
        printf("[journal] file %d: %d pins of %s dropped\n", slot + 1, sPins.count,
               fresh ? "the slot's game before" : "another save");
        fflush(stdout);
        sPins.count = 0;
        pinsWrite();
    } else {
        if (stamped && strcmp(stamp, sPins.save) != 0) {
            pinsWrite(); /* (blank: the file's own, its id now) */
        }
        printf("[journal] file %d: %d pins read\n", slot + 1, sPins.count);
        fflush(stdout);
    }
    sNewGameSlot = -1;
}

static int pinsLoad(void) {
    if (!playing()) {
        return 0;
    }
    if (sPins.slot != gp->saveSlot) {
        pinsRead(gp->saveSlot, 0);
    }
    return 1;
}

void portJournalPinsFileLoaded(void) {
    sPins.slot = -1; /* (read again, as the file it is now, when the Lab first wants them) */
    sNewGameSlot = gp != NULL && swStoryPeek() == 0 ? gp->saveSlot : -1;
}

void portJournalPinsSaved(int slot) {
    char id[32];
    portCardSlotId(slot, id, sizeof(id));
    if (sPins.slot != slot) {
        if (id[0] != '\0') {
            pinsRead(slot, 1); /* (not read since the load: its pins from before its id, if any, stamped) */
        }
        return;
    }
    if (strcmp(id, sPins.save) == 0) {
        return;
    }
    snprintf(sPins.save, sizeof(sPins.save), "%s", id); /* (a first save: the file's id given now) */
    if (sPins.count > 0) {
        pinsWrite();
    }
}

static void pinsWrite(void) {
    char path[512];
    FILE* f;
    int i;
    if (sPins.slot < 0) {
        return;
    }
    pinPath(path, sizeof(path), sPins.slot);
    f = portFileWriteOpen(path, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "save=%s\n", sPins.save);
    for (i = 0; i < sPins.count; i++) {
        fprintf(f, "pin=%.1f,%.1f,%s\n", sPins.pins[i].x, sPins.pins[i].y, sPins.pins[i].map);
    }
    portFileWriteClose(f, path);
}

/* a place's name in the game's text ("menu_monosiri_<map>"), or "?" */
static const char* placeName(const char* map) {
    char tag[40];
    if (map == NULL || map[0] == '\0') {
        return "?";
    }
    snprintf(tag, sizeof(tag), "menu_monosiri_%s", map);
    return msgSearch(tag);
}

void portJournalPinToggle(float px, float py, const char* nearMap) {
    int i;
    if (!portLabOn("quests") || !pinsLoad()) {
        return;
    }
    for (i = 0; i < sPins.count; i++) {
        const float dx = sPins.pins[i].x - px, dy = sPins.pins[i].y - py;
        if (dx * dx + dy * dy < 14.0f * 14.0f) {
            memmove(&sPins.pins[i], &sPins.pins[i + 1], (size_t)(sPins.count - i - 1) * sizeof(Pin));
            sPins.count--;
            pinsWrite();
            psndSFXOn((const char*)0x20013);
            snprintf(sSaid, sizeof(sSaid), "%s", portTrGame("Pin taken away."));
            sSaidFrames = 120;
            printf("[journal] pin %d taken away (%d left)\n", i + 1, sPins.count);
            fflush(stdout);
            return;
        }
    }
    if (sPins.count >= PORT_PIN_MAX) {
        psndSFXOn((const char*)0x20014);
        snprintf(sSaid, sizeof(sSaid), portTrGame("Up to %d pins: take one away first."), PORT_PIN_MAX);
        sSaidFrames = 120;
        return;
    }
    sPins.pins[sPins.count].x = px;
    sPins.pins[sPins.count].y = py;
    snprintf(sPins.pins[sPins.count].map, sizeof(sPins.pins[0].map), "%s", nearMap != NULL ? nearMap : "");
    sPins.count++;
    pinsWrite();
    psndSFXOn((const char*)0x20012);
    snprintf(sSaid, sizeof(sSaid), portTrGame("Pin %d: %s"), sPins.count, placeName(nearMap));
    sSaidFrames = 120;
    printf("[journal] pin %d at %.0f,%.0f (%s)\n", sPins.count, px, py, nearMap != NULL ? nearMap : "-");
    fflush(stdout);
}

int portJournalPinSaying(void) {
    if (sSaidFrames <= 0) {
        return 0;
    }
    sSaidFrames--;
    return 1;
}

static void text(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t) {
    /* (a key's picture the keys' size beside small text: port/ui_kit.h) */
    const f32 textWas = portButtonsGameTextScale(s), iconWas = portButtonsGameIconScale(PORT_UI_KEY_ICON);
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full > 0.0f && full * s > w ? w / full : s;
    portTextFit("journal-quests", t, full * s, w, 1);
    winFontInit();
    winFontSet((Vec){x, y, 0.0f}, (Vec){k, portTextFitHeight(k, s), portTextFitHeight(k, s)}, c, "%s", t);
    portButtonsGameIconScale(iconWas);
    portButtonsGameTextScale(textWas);
}

void portJournalPinsDisp(float mx, float my) {
    const u32 seed = portRandState();
    int i;
    if (!portLabOn("quests") || !pinsLoad()) {
        return;
    }
    for (i = 0; i < sPins.count; i++) {
        float x = mx + sPins.pins[i].x, y = my + sPins.pins[i].y;
        char n[8];
        if (portRemakeWorldMapOn()) {
            /* (kept in the game's map's units: on the remake's map, where that point is there) */
            portRemakeWorldMapFromGame(sPins.pins[i].x, sPins.pins[i].y, &x, &y);
            x += mx;
            y += my;
        }
        /* a paper flag on a pole, its foot at the place: a white edge (it reads on the map's greens and
         * browns), the pole, the flag with its number. Big enough to see at 480 lines and beside the glove. */
        portPauseBox(x - 3.0f, y + 35.0f, 5.0f, 36.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        portPauseBox(x - 3.0f, y + 35.0f, 30.0f, 21.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        portPauseBox(x - 2.0f, y + 34.0f, 3.0f, 34.0f, (GXColor){0x30, 0x28, 0x20, 0xFF});
        portPauseBox(x - 2.0f, y + 34.0f, 28.0f, 19.0f, (GXColor){0x30, 0x28, 0x20, 0xFF});
        portPauseBox(x, y + 32.0f, 24.0f, 15.0f, (GXColor){0xE0, 0x30, 0x28, 0xFF});
        snprintf(n, sizeof(n), "%d", i + 1);
        text(x + (i + 1 >= 10 ? 3.0f : 7.0f), y + 33.0f, 18.0f, 0.6f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF}, n);
    }
    portRandSetState(seed);
}

/* the held Troubles with a note at a map's place (its 3-letter area): their numbers and clients for the help box
 * while the glove is on it, as a message tag, or NULL none */
const char* portJournalTroubleHelp(const char* area) {
    static char sText[480], sTag[40];
    static unsigned sSerial;
    char text[480] = "";
    int ids[PORT_TROUBLES_MAX], n, i, k;
    if (area == NULL || !portTroubleNotesOn() || !playing()) {
        return NULL;
    }
    n = portTroublesHeld(ids);
    for (i = 0; i < n; i++) {
        const char* a;
        for (k = 0; (a = portTroubleNoteArea(ids[i], k)) != NULL; k++) {
            if (strncmp(a, area, 3) == 0) {
                char client[96], contents[200];
                portNotesTroubleText(ids[i], client, sizeof(client), contents, sizeof(contents));
                snprintf(text + strlen(text), sizeof(text) - strlen(text), "%s#%d %s", text[0] ? "\n" : "", ids[i],
                         client);
                break;
            }
        }
    }
    if (text[0] == '\0') {
        return NULL;
    }
    if (strcmp(text, sText) != 0) {
        snprintf(sText, sizeof(sText), "%s", text);
        sSerial++; /* (a new tag for new words: the help box keeps a tag's first text) */
    }
    snprintf(sTag, sizeof(sTag), "pc_menu_trouble_here_%u", sSerial);
    portModsSetMessage(sTag, sText);
    return sTag;
}

/* Troubles on the map: each held Trouble a small note, up and left of its place's dot (the pins go up and right,
 * Mario stands on the dot), side by side where several share a place: the game's own paper (the Routing Slip's
 * picture), its number on it in the game's edged font; the client's name in the help box with the glove on the
 * place (portJournalTroubleHelp). They were flat cream boxes with a red square. */
void portJournalTroubleNotesDisp(float mx, float my) {
    const u32 seed = portRandState();
    int ids[PORT_TROUBLES_MAX], n, i, k;
    struct {
        char area[8];
        int count;
    } at[PORT_TROUBLES_MAX * 6];
    int areas = 0;
    static char sNotesSaid[128];
    char said[128] = "";
    if (!portTroubleNotesOn() || !playing()) {
        return;
    }
    n = portTroublesHeld(ids);
    for (i = 0; i < n; i++) {
        const char* area;
        for (k = 0; (area = portTroubleNoteArea(ids[i], k)) != NULL; k++) {
            float dx, dy, x, y;
            int j, row = 0;
            char t[8];
            if (!portJournalAreaDot(area, &dx, &dy)) {
                continue;
            }
            for (j = 0; j < areas && strcmp(at[j].area, area) != 0; j++) {
            }
            if (j == areas && areas < (int)(sizeof(at) / sizeof(at[0]))) {
                snprintf(at[areas].area, sizeof(at[0].area), "%s", area);
                at[areas++].count = 0;
            }
            if (j < areas) {
                row = at[j].count++;
            }
            /* fanned out side by side, leftwards (never stacked), their foot 27 above the dot: clear of the glove
               when it points at the place (it reaches about 15 above the dot) and of a pin (up and right) */
            x = mx + dx - 36.0f - (float)row * 36.0f;
            y = my + dy + 44.0f + (float)row * 4.0f;
            winIconInit();
            winIconSet(itemDataTable[ITEM_ROUTING_SLIP].icon_id, (Vec){x + 16.0f, y - 8.0f, 0.0f},
                       (Vec){0.55f, 0.55f, 0.55f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            snprintf(t, sizeof(t), "#%d", ids[i]);
            winFontInit();
            winFontSetEdge((Vec){x + (ids[i] >= 10 ? 4.0f : 8.0f), y - 4.0f, 0.0f}, (Vec){0.55f, 0.55f, 0.55f},
                           (GXColor){0xFF, 0xFF, 0xFF, 0xFF}, "%s", t);
            if (strlen(said) + 16 < sizeof(said)) {
                snprintf(said + strlen(said), sizeof(said) - strlen(said), " #%d@%s", ids[i], area);
            }
        }
    }
    if (strcmp(said, sNotesSaid) != 0) { /* (each change once: the tests' signal) */
        snprintf(sNotesSaid, sizeof(sNotesSaid), "%s", said);
        printf("[troubles] map notes:%s\n", said[0] != '\0' ? said : " none");
        fflush(stdout);
    }
    portRandSetState(seed);
}

#define HINT_DX 120.0f
#define HINT_DY (-98.0f)
/* the pin's button on the map: always Y (X on this map is fast travel's "Special places") */
int portJournalPinButton(void) {
    return PAD_BUTTON_Y;
}

void portJournalPinHint(float x, float y) {
    const u32 seed = portRandState();
    char line[64];
    if (!portLabOn("quests")) {
        return;
    }
    snprintf(line, sizeof(line), "%s", portTrGame("{Y} Pin"));
    portUiKey(x + HINT_DX - 6.0f, y + HINT_DY + 4.0f, 112.0f, 24.0f, 0, 0xFF); /* (the kit's key, not a flat slab) */
    text(x + HINT_DX, y + HINT_DY, 100.0f, 0.6f, (GXColor){0, 0, 0, 0xFF}, line);
    portRandSetState(seed);
}

static f32 sPinHintX, sPinHintY; /* the hint's middle as the map last read it (tests: portJournalPinHintAt) */
static u32 sPinHintFrame;

int portJournalPinHintAt(float* gx, float* gy) {
    if (!portLabOn("quests") || VIGetRetraceCount() - sPinHintFrame > 2) {
        return 0;
    }
    *gx = sPinHintX;
    *gy = sPinHintY;
    return 1;
}

int portJournalPinHintUnder(float x, float y, float gx, float gy) {
    return portLabOn("quests") && gx >= x + HINT_DX - 6.0f && gx <= x + HINT_DX + 106.0f &&
           gy <= y + HINT_DY + 4.0f && gy >= y + HINT_DY - 20.0f;
}

int portJournalPinHintTapped(float x, float y) {
    f32 gx, gy;
    sPinHintX = x + HINT_DX + 50.0f;
    sPinHintY = y + HINT_DY - 8.0f;
    sPinHintFrame = VIGetRetraceCount();
    if (!portLabOn("quests") || portMenuTapPeek(&gx, &gy) != 1) {
        return 0;
    }
    if (portJournalPinHintUnder(x, y, gx, gy)) {
        portMenuTapTake(); /* (not the glove's: it stays where it was) */
        return 1;
    }
    return 0;
}

/* --- the Quests book --- */

#define BOOK_DX (-170.0f)
#define BOOK_DY 130.0f
static const float kPageX[2] = {20.0f, 250.0f};
#define PAGE_W 186.0f
#define ROW_TOP 22.0f
/* (Large text and a phone's floor, port/include/port/text_scale.h: bigger letters, taller rows, fewer a page,
   the lines wrapped shorter; taken when the book is built) */
static float sGrow = 1.0f;
#define ROW_H (19.0f * sGrow)
#define ROWS 11 /* (a page's most) */
#define PAGE_ROWS ((int)(11.0f / sGrow + 0.001f))
#define QUEST_LINE 96

typedef struct Row {
    char text[QUEST_LINE];
    int heading;
    int dim;
} Row;

typedef struct Page {
    Row rows[ROWS];
    int count;
} Page;

#define MAX_PAGES 40 /* (Large text: fewer rows a page, more pages) */
static Page sPages[MAX_PAGES];
static int sPageCount, sSpread, sOpen;
#define PAGE_BOTTOM 240.0f        /* the pages' foot under the book's top (the down arrow's place) */
static f32 sBookX, sBookY;        /* the book's top left as last drawn (the window slides in) */
static int sBookSeen;

static Page* newPage(const char* heading) {
    Page* p;
    if (sPageCount >= MAX_PAGES) {
        return NULL;
    }
    p = &sPages[sPageCount++];
    memset(p, 0, sizeof(*p));
    snprintf(p->rows[0].text, QUEST_LINE, "%s", heading);
    p->rows[0].heading = 1;
    p->count = 1;
    return p;
}

static Page* row(Page* p, const char* heading, const char* t, int dim) {
    Row* r;
    if (p == NULL) {
        p = newPage(heading);
    } else if (p->count >= PAGE_ROWS) {
        p = newPage(heading);
    }
    if (p == NULL) {
        return NULL;
    }
    r = &p->rows[p->count++];
    snprintf(r->text, QUEST_LINE, "%s", t);
    r->dim = dim;
    return p;
}

/* a text's lines (game encoding, tags out), each a row of about cols letters */
static Page* rowsOf(Page* p, const char* heading, const char* t, int dim) {
    char wrapped[1024];
    const char* at;
    portPauseWrapCols(t, wrapped, sizeof(wrapped), (int)(26.0f / sGrow));
    at = wrapped;
    while (*at != '\0') {
        const char* end = strchr(at, '\n');
        const size_t n = end != NULL ? (size_t)(end - at) : strlen(at);
        char line[QUEST_LINE];
        snprintf(line, sizeof(line), "%.*s", (int)(n < QUEST_LINE - 1 ? n : QUEST_LINE - 1), at);
        if (line[0] != '\0') {
            p = row(p, heading, line, dim);
        }
        at += n + (end != NULL ? 1 : 0);
    }
    return p;
}

/* a Trouble on the Trouble Center's board yet: the board lists them by the story's progress, as the game's
 * own list (rels/gor/src/gor_irai.c irai_init_func): #1-6 from the start, then three more at 56, 112, 164 and
 * 215, #20-21 at 261, #19 at 281, then three more at 339, 373 and 401 */
static int troublePosted(int id) {
    static const short kPostedAt[31] = {
        0,                                 /* (no #0) */
        0,   0,   0,   0,   0,   0,        /* #1-6 */
        56,  56,  56,                      /* #7-9 */
        112, 112, 112,                     /* #10-12 */
        164, 164, 164,                     /* #13-15 */
        215, 215, 215,                     /* #16-18 */
        281, 261, 261,                     /* #19, #20-21 */
        339, 339, 339,                     /* #22-24 */
        373, 373, 373,                     /* #25-27 */
        401, 401, 401,                     /* #28-30 */
    };
    return id >= 1 && id <= 30 && swStoryPeek() >= kPostedAt[id];
}

static void build(void) {
    char line[QUEST_LINE], client[96], contents[512];
    const char* area = NULL;
    const char* step = NULL;
    const char* head;
    Page* p;
    int id, taken, any = 0, i, held[PORT_TROUBLES_MAX], heldCount;
    sPageCount = 0;
    sGrow = portUiPageGrow();

    head = portTrGame("Story");
    p = newPage(head);
    if (portJournalNextStep(&area, &step)) {
        char tag[40], place[96];
        /* (the remake's name where "remake_place_names" renames it, as the banner and the partner hint) */
        const char* remake = portPlaceNameRemakeArea(area);
        /* where Mario is already: said so, with the place ("here, where you are" read oddly) */
        const int here = gp != NULL && strncmp(gp->currentMapName, area, 3) == 0;
        snprintf(tag, sizeof(tag), "menu_monosiri_%s", area);
        snprintf(place, sizeof(place), "%s", remake != NULL ? portTrGame(remake) : msgSearch(tag));
        if (here) {
            snprintf(line, sizeof(line), portTrGame("Where next: right here, in %s."), place);
        } else {
            snprintf(line, sizeof(line), "%s %s", portTrGame("Where next:"), place);
        }
        p = rowsOf(p, head, line, 0);
        /* the step's name, English only; not when it only names the place again ("Rogueport", "To Rogueport") */
        if (portTrLanguage() == 0 && step != NULL && step[0] != '\0' && strstr(step, place) == NULL) {
            p = rowsOf(p, head, step, 1);
        }
    } else {
        p = rowsOf(p, head, portTrGame("The story is over: go wherever you like."), 1);
    }

    head = portTrGame(portTroublesHeld(held) > 1 ? "Troubles taken" : "Trouble taken");
    if (p != NULL && p->count + 2 <= PAGE_ROWS) {
        p = row(p, head, "", 0);
        p = row(p, head, head, 0);
        p->rows[p->count - 1].heading = 1;
    } else {
        p = newPage(head); /* (the Story's page full, Large text: the heading once, at the next page's top) */
    }
    /* every Trouble held (port/troubles_more.h: up to three), each with its client, its place and its job */
    heldCount = portTroublesHeld(held);
    if (heldCount == 0) {
        p = rowsOf(p, head, portTrGame("None: the Trouble Center in Rogueport has jobs."), 1);
    }
    for (i = 0; i < heldCount; i++) {
        taken = held[i];
        portNotesTroubleText(taken, client, sizeof(client), contents, sizeof(contents));
        snprintf(line, sizeof(line), "#%d %s", taken, client);
        p = row(p, head, line, 0);
        if (portTroublePlace(taken) != NULL) {
            snprintf(line, sizeof(line), "%s %s", portTrGame("Where:"), portTrGame(portTroublePlace(taken)));
            p = row(p, head, line, 1);
        }
        p = rowsOf(p, head, contents, 1);
    }

    /* the open Troubles: a page of their own (a new spread when the first page is full) */
    head = portTrGame("Open Troubles");
    p = newPage(head);
    for (id = 1; id <= 30; id++) {
        if (!troublePosted(id) || portNotesTroubleSolved(id) != 0 || portTroubleHeld(id)) {
            continue;
        }
        portNotesTroubleText(id, client, sizeof(client), contents, sizeof(contents));
        snprintf(line, sizeof(line), "#%d %s", id, client);
        p = row(p, head, line, 0);
        any = 1;
    }
    if (!any && !troublePosted(30)) {
        p = rowsOf(p, head, portTrGame("None open now: more are posted as the story goes on."), 1);
    } else if (!any) {
        p = row(p, head, portTrGame("Every Trouble is solved."), 1);
    }

    head = portTrGame("Map pins");
    p = newPage(head);
    if (pinsLoad() && sPins.count > 0) {
        for (i = 0; i < sPins.count; i++) {
            snprintf(line, sizeof(line), "%d. %s", i + 1, placeName(sPins.pins[i].map));
            p = row(p, head, line, 0);
        }
    } else {
        p = rowsOf(p, head, portTrGame("None yet: {Y} on the Journal's map puts one where the glove points."), 1);
    }

    /* the clue notebook (port/clue_notebook.h): each puzzle clue read on this file, in the game's own words, under
     * its place; pages of their own, only when one is read */
    if (portClueNotebookOn()) {
        static char clue[640];
        static int sTold = -1; /* (once for each count: the tests' signal) */
        const char* group = NULL;
        int listed = 0;
        head = portTrGame("Clues");
        p = NULL;
        for (i = 0; i < portClueCount(); i++) {
            if (!portClueIsRead(i)) {
                continue;
            }
            portClueText(i, clue, sizeof(clue));
            if (clue[0] == '\0') {
                continue;
            }
            if (p == NULL) {
                p = newPage(head);
            }
            if (group == NULL || strcmp(group, portClueGroup(i)) != 0) {
                group = portClueGroup(i);
                if (listed > 0) {
                    p = row(p, head, "", 0);
                }
                p = row(p, head, portTrGame(group), 0);
            }
            p = rowsOf(p, head, clue, 1);
            listed++;
        }
        if (sTold != listed) {
            sTold = listed;
            printf("[clues] Notes: %d clues listed\n", listed);
        }
    }
    if (sPageCount % 2 != 0) {
        Page* blank = newPage("");
        if (blank != NULL) {
            blank->count = 0;
        }
    }
}

static int spreads(void) {
    return (sPageCount + 1) / 2;
}

int portQuestJournalEntry(void) {
    return playing() && portLabOn("quests"); /* (a Lab: port/include/port/labs.h) */
}

void portQuestJournalOpen(struct WindowWork* wp) {
    (void)wp;
    sOpen = 1;
    build();
    printf("[journal] quests book: %d pages, %d pins\n", sPageCount, sPins.count);
    fflush(stdout);
    if (sSpread >= spreads()) {
        sSpread = 0;
    }
}

int portQuestJournalMain(struct WindowWork* wp) {
    const int n = spreads();
    if (!sOpen) {
        portQuestJournalOpen(wp); /* (a save state loaded in here) */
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
        /* a click or tap on one of the book's pages: that way (anywhere else turns nothing) */
        f32 gx, gy;
        if (sBookSeen && portMenuPoint(&gx, &gy) == 1 && gy <= sBookY + 10.0f && gy >= sBookY - PAGE_BOTTOM) {
            if (gx >= sBookX + kPageX[0] - 10.0f && gx <= sBookX + kPageX[0] + PAGE_W + 10.0f) {
                wp->dirRep |= DEMO_STICK_LEFT;
            } else if (gx >= sBookX + kPageX[1] - 10.0f && gx <= sBookX + kPageX[1] + PAGE_W + 10.0f) {
                wp->dirRep |= DEMO_STICK_RIGHT;
            }
        }
    }
    if ((wp->buttonRep & PAD_TRIGGER_R) || (wp->dirRep & (DEMO_STICK_RIGHT | DEMO_STICK_DOWN))) {
        if (sSpread + 1 < n) {
            sSpread++;
            psndSFXOn(SFX_NAME_WORD(0x20035));
        }
    } else if ((wp->buttonRep & PAD_TRIGGER_L) || (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_UP))) {
        if (sSpread > 0) {
            sSpread--;
            psndSFXOn(SFX_NAME_WORD(0x20035));
        }
    }
    wp->helpTgtX = BOOK_DX - 114.0f; /* (whole in a 4:3 picture, at -128 the left edge cut it; clear of the name, the box's text right of it) */
    wp->helpTgtY = BOOK_DY - 172.0f;
    winMsgEntry(wp, 0, "pc_menu_quests_page", NULL);
    return 0;
}

int portQuestBookPageAt(int side, float* gx, float* gy) {
    if (!sOpen || !sBookSeen || side < 0 || side > 1) {
        return 0;
    }
    *gx = sBookX + kPageX[side] + PAGE_W / 2.0f;
    *gy = sBookY - PAGE_BOTTOM / 2.0f; /* (as portQuestJournalMain's tap reads a page) */
    return 1;
}

static void centred(f32 cx, f32 y, f32 s, f32 room, GXColor c, const char* t) {
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full * s > room ? room / full : s;
    text(cx - full * k / 2.0f, y, room, s, c, t);
}

void portQuestJournalDisp(struct WindowWork* wp, float x, float y) {
    const GXColor black = {0x00, 0x00, 0x00, 0xFF}, white = {0xFF, 0xFF, 0xFF, 0xFF};
    const GXColor head = {0x90, 0x28, 0x20, 0xFF}, ink = {0x20, 0x18, 0x10, 0xFF}, dim = {0x70, 0x68, 0x60, 0xFF};
    const f32 bx = x + BOOK_DX, by = y + BOOK_DY;
    const int n = spreads();
    const u32 seed = portRandState();
    char buf[32];
    int side, i;
    sBookX = bx;
    sBookY = by;
    sBookSeen = 1;
    winBookGX(wp, 1, bx, by);
    winKirinukiGX(wp, 0, bx - 110.0f, by - 160.0f, 106.0f, 50.0f); /* (to the book: room for the hand) */
    centred(bx - 49.0f, by - 166.0f, 0.75f, 80.0f, black, portTrGame("Notes")); /* (the book's own name, as its tab: it said "Quests") */
    snprintf(buf, sizeof(buf), "%d/%d", sSpread + 1, n);
    centred(bx - 49.0f, by - 186.0f, 0.65f, 80.0f, black, buf);
    for (side = 0; side < 2; side++) {
        const int at = sSpread * 2 + side;
        const Page* p = at < sPageCount ? &sPages[at] : NULL;
        for (i = 0; p != NULL && i < p->count; i++) {
            const Row* r = &p->rows[i];
            const f32 ry = by - ROW_TOP - ROW_H * (f32)i;
            if (r->heading) {
                centred(bx + kPageX[side] + PAGE_W / 2.0f, ry + 6.0f, 0.8f * sGrow, PAGE_W, head, r->text);
            } else {
                text(bx + kPageX[side], ry, PAGE_W, 0.58f * sGrow, r->dim ? dim : ink, r->text);
            }
        }
    }
    if (sSpread > 0) {
        winTexInit(*wp->res->data);
        winTexSet(0x17, (Vec){portUiBookArrowsX(bx, by), 18.0f + by, 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, white);
        winIconInit();
        winIconSet(ICON_07E, (Vec){portUiBookArrowsX(bx, by), by, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
    if (sSpread < n - 1) {
        winTexInit(*wp->res->data);
        winTexSet(0x17, (Vec){portUiBookArrowsX(bx, by), (by - 15.0f) - 240.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        winIconInit();
        winIconSet(ICON_080, (Vec){portUiBookArrowsX(bx, by), by - 240.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
    portRandSetState(seed);
}

const char* portQuestJournalMsg(const char* tag) {
    static char sHelp[320];
    if (strncmp(tag, "pc_menu_quests", 14) != 0) {
        return NULL;
    }
    if (strcmp(tag, "pc_menu_quests_pin") == 0) { /* (a pin's change, on the map) */
        portPauseWrap(sSaid, sHelp, sizeof(sHelp));
        return sHelp;
    }
    if (strcmp(tag, "pc_menu_quests") == 0) {
        portPauseWrap(portTrGame("Where the story goes next, the Troubles not solved yet and your map pins."), sHelp,
                      sizeof(sHelp));
        return sHelp;
    }
    portPauseWrap(portTrGame("{L}{R}: turn the page."), sHelp, sizeof(sHelp));
    return sHelp;
}
