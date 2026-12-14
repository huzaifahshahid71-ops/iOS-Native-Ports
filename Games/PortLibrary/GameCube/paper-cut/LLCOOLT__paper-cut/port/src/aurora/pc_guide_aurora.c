/* The Paper Cut guide in Rogueport's plaza (port/include/port/pc_guide.h): Things to try, told in the world. */
#include "port/pc_guide.h"
#include "port/discover.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/labs.h"
#include "port/mode_leave.h"
#include "port/pause_settings.h"
#include "port/postgame_extra.h"
#include "port/practice.h"
#include "port/settings.h"
#include "port/world_entrances.h"
#include "port/world_people.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <string.h>

#define GUIDE "pc_guide"
#define TOAD "\x83\x4C\x83\x6D\x83\x73\x83\x49" /* キノピオ */
#define TOLD_MAX 4 /* the features a "What's new?" tells at most */

int portGuideOn(void) {
    const int* v = portSettingsFind("pc_guide");
    /* (its Experimental tag too: $TTYD_LABS=none turns it off) */
    return portLabOn("pc_guide") && (v == NULL || *v != 0);
}

/* --- the modes run on this device (portModeLeaveName's names) ------------------------------------------------- */

#define TRIED 48
static char sTried[TRIED][48];
static int sTriedCount, sTriedRead;

static void triedPath(char* out, size_t size) {
    snprintf(out, size, "%s/guide.txt", portPracticeUserDir());
}

static void triedRead(void) {
    char path[1024], line[96];
    FILE* f;
    if (sTriedRead) {
        return;
    }
    sTriedRead = 1;
    triedPath(path, sizeof(path));
    if ((f = portFopen(path, "r")) == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL && sTriedCount < TRIED) {
        if (strncmp(line, "tried ", 6) == 0) {
            line[strcspn(line, "\r\n")] = '\0';
            snprintf(sTried[sTriedCount++], sizeof(sTried[0]), "%s", line + 6);
        }
    }
    fclose(f);
}

static int tried(const char* name) {
    int i;
    triedRead();
    for (i = 0; i < sTriedCount; i++) {
        if (strcmp(sTried[i], name) == 0) {
            return 1;
        }
    }
    return 0;
}

static void triedAdd(const char* name) {
    char path[1024];
    FILE* f;
    int i;
    if (name == NULL || tried(name) || sTriedCount >= TRIED) {
        return;
    }
    snprintf(sTried[sTriedCount++], sizeof(sTried[0]), "%s", name);
    triedPath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "w")) != NULL) { /* (to .tmp, renamed over it once whole) */
        fprintf(f, "# Paper Cut's guide in Rogueport: the modes run on this device\n");
        for (i = 0; i < sTriedCount; i++) {
            fprintf(f, "tried %s\n", sTried[i]);
        }
        portFileWriteClose(f, path);
    }
    printf("[guide] mode run: %s\n", name);
    fflush(stdout);
}

/* --- the talk ------------------------------------------------------------------------------------------------ */

static int sTalkedBefore;

static void add(char* line, int size, const char* gameText) {
    const size_t n = strlen(line);
    snprintf(line + n, (size_t)size - n, "%s%s", n > 0 ? "<p>" : "", gameText);
}

/* A Things to try line as the guide says it: its menu path ("...: Settings, Adventure, Style and hero, Play as.")
 * read out by a Toad was a list of menu words; he says the line, then where in short, the path's first and last
 * ("Play as Luigi, Peach or Bowser. (Settings, Play as)"). The path is found in the English line and cut from its
 * translation by the same count of parts; a line without one, or a translation not cut alike, is said whole. */

/* the separator ending just before said[i]: its length and kind (1 a comma: ", " or the JP one; 2 the path's start:
   ": ", ":", the JP colon or ". "), 0 none */
static int pathSep(const char* said, size_t i, int* kind) {
    if (i >= 2 && said[i - 2] == ',' && said[i - 1] == ' ') {
        *kind = 1;
        return 2;
    }
    if (i >= 3 && memcmp(said + i - 3, "\xE3\x80\x81", 3) == 0) { /* font_chars: not drawn */
        *kind = 1;
        return 3;
    }
    if (i >= 2 && (said[i - 2] == ':' || said[i - 2] == '.') && said[i - 1] == ' ') {
        *kind = 2;
        return 2;
    }
    if (i >= 1 && said[i - 1] == ':') {
        *kind = 2;
        return 1;
    }
    if (i >= 3 && memcmp(said + i - 3, "\xEF\xBC\x9A", 3) == 0) {
        *kind = 2;
        return 3;
    }
    return 0;
}

/* (the menus' Japanese 。, as bytes: looked for, never drawn with the game's font) font_chars: off */
static int endsSentence(const char* s, size_t n) {
    return (n > 0 && strchr(".!?", s[n - 1]) != NULL) ||
           (n >= 3 && (memcmp(s + n - 3, "\xE3\x80\x82", 3) == 0 || memcmp(s + n - 3, "\xEF\xBC\x81", 3) == 0 ||
                       memcmp(s + n - 3, "\xEF\xBC\x9F", 3) == 0));
}
/* font_chars: on */

static const char* spoken(const char* english) {
    static char out[2][600];
    static int which;
    char* o = out[which ^= 1];
    const char* said = portPgTr(english);
    const char* path = strstr(english, ": Settings, ");
    const char* p;
    char first[96], last[160], body[400];
    size_t cut, n;
    int parts = 1, k, jp;
    if (path == NULL) {
        path = strstr(english, ". Settings, ");
    }
    snprintf(o, sizeof(out[0]), "%s", said);
    if (path == NULL) {
        return o;
    }
    for (p = path + 2; (p = strstr(p, ", ")) != NULL; p += 2) {
        parts++;
    }
    /* the translation's path: its parts back from the end, the first one after the path's start */
    cut = strlen(said);
    for (k = 0; k < parts; k++) {
        size_t i = cut;
        int kind = 0, len = 0;
        while (i > 0 && (len = pathSep(said, i, &kind)) == 0) {
            i--;
        }
        if (i == 0 || kind != (k == parts - 1 ? 2 : 1)) {
            return o;
        }
        if (k == 0) {
            snprintf(last, sizeof(last), "%.*s", (int)(cut - i), said + i);
        }
        if (k == parts - 1) {
            snprintf(first, sizeof(first), "%.*s", (int)(cut - i), said + i);
        }
        cut = i - (size_t)len;
    }
    /* the line's end mark (the path's: "." or the JP full stop) closes what he says */
    n = strlen(last);
    jp = n >= 3 && memcmp(last + n - 3, "\xE3\x80\x82", 3) == 0; /* font_chars: not drawn */
    if (jp) {
        last[n - 3] = '\0';
    } else if (n > 0 && last[n - 1] == '.') {
        last[n - 1] = '\0';
    }
    snprintf(body, sizeof(body), "%.*s", (int)cut, said);
    n = strlen(body);
    while (n > 0 && body[n - 1] == ' ') {
        body[--n] = '\0';
    }
    if (n == 0 || first[0] == '\0' || last[0] == '\0') {
        return o;
    }
    if (!endsSentence(body, n)) {
        snprintf(body + n, sizeof(body) - n, "%s", jp ? "\xE3\x80\x82" : "."); /* font_chars: not drawn */
    }
    /* (", " between them: the game's font has no '>', drawn as its replacement box, ideasm1_guide_on) */
    snprintf(o, sizeof(out[0]), "%s (%s, %s)", body, first, last);
    return o;
}

static void whatsNew(char* line, int size) {
    int i, told = 0;
    for (i = 0; i < portDiscoverCount() && told < TOLD_MAX; i++) {
        const PortDiscoverInfo* d = portDiscoverAt(i);
        if (portDiscoverIsReady(i) && !portDiscoverIsUsed(i) && !portDiscoverIsLooked(i)) {
            if (told == 0) {
                add(line, size, portPgTr("Here's what's new since we last talked."));
            }
            add(line, size, spoken(d->line));
            portDiscoverLooked(d->id);
            told++;
            printf("[guide] told: %s\n", d->id);
        }
    }
    if (told == 0) {
        add(line, size, portPgTr("Nothing new since we last talked. I'll keep my ears open!"));
    }
}

static void whatsReady(char* line, int size) {
    static int sFrom; /* (each ask starts further down the list: a few different ones each time) */
    char n[160];
    int i, ready = 0, told = 0;
    for (i = 0; i < portDiscoverCount(); i++) {
        ready += portDiscoverIsReady(i) && !portDiscoverIsUsed(i);
    }
    if (ready == 0) {
        add(line, size, portPgTr("You've tried everything that's ready. Come back as the adventure goes on!"));
        return;
    }
    snprintf(n, sizeof(n), portPgTr("%d things are ready for you to try. Here are a few."), ready);
    add(line, size, n);
    for (i = 0; i < portDiscoverCount() && told < 3; i++) {
        const int k = (sFrom + i) % portDiscoverCount();
        if (portDiscoverIsReady(k) && !portDiscoverIsUsed(k)) {
            add(line, size, spoken(portDiscoverAt(k)->line));
            told++;
            sFrom = k + 1;
        }
    }
}

static void modesToTry(char* line, int size) {
    char one[200];
    int i, told = 0;
    if (!portLabOn("world_entrances")) {
        add(line, size, portPgTr("Turn on Modes in the world, and each mode's host will wait for you around town."));
        return;
    }
    for (i = 0; i < portModeCount() && told < 3; i++) {
        const PortModeInfo* m = portModeAt(i);
        const char* host = portWorldEntranceHostOf(m->id);
        if (host == NULL || !portModeOn(m->id) || tried(m->label)) {
            continue;
        }
        if (told == 0) {
            add(line, size, portPgTr("Modes you haven't tried yet, and who to ask:"));
        }
        snprintf(one, sizeof(one), portPgTr("%s: ask %s."), portPgTr(m->label), portPgTr(host));
        add(line, size, one);
        told++;
    }
    if (told == 0) {
        add(line, size, portPgTr("You've tried every mode that has a host so far. Impressive!"));
    }
}

static int guideStep(int id, int step, int answer, char* line, int lineSize, char* rows, int rowsSize, int* made) {
    (void)id;
    if (step == 0) {
        snprintf(line, (size_t)lineSize, "%s",
                 sTalkedBefore ? "Hi again! What can I tell you about?"
                               : "Hi there! I'm Rogueport's guide to everything Paper Cut adds to the adventure. Ask "
                                 "me anything!");
        snprintf(rows, (size_t)rowsSize, "What's new?|What's ready for me?|Modes to try|Show me Things to try|Never mind");
        sTalkedBefore = 1;
        portDiscoverUsed("pc_guide");
        return 1;
    }
    *made = 1;
    line[0] = '\0';
    switch (answer) {
    case 0: whatsNew(line, lineSize); break;
    case 1: whatsReady(line, lineSize); break;
    case 2: modesToTry(line, lineSize); break;
    case 3:
        add(line, lineSize, portPgTr("Right this way: every feature you haven't tried, with where to find it."));
        portPauseSettingsOpenAt("General/Updates and help/Things to try");
        break;
    default: add(line, lineSize, portPgTr("Come back anytime!")); break;
    }
    printf("[guide] answer %d\n", answer);
    fflush(stdout);
    return 0;
}

static int guideWanted(int id) {
    (void)id;
    return portGuideOn() && swByteGet(0) >= STORY_STG1_00_PETAL_MEADOWS;
}

void portGuideInit(void) {
    /* (at the top of the harbour steps, east of the way up, facing it: the first one a newcomer meets, off the
       walk into the plaza; the search from (-300, 25) put him in the alley behind the house at (-325, -100), unseen
       and out of reach, and the west side has a door, the notice board and the stalls in reach, place_gor_01; at z 510, on the steps'
       top, he stood in front of the camera, over Mario through the talk: 90 back the bubble opens over him; with no
       floor there, the search from it) */
    static const PortPerson kGuide = {GUIDE, "gor_01", "c_kinopio", "KNP_S_1", TOAD, 150.0f, 420.0f,
                                      guideWanted, guideStep, 0, 1, 0.0f, 270};
    static const PortPgText kTexts[] = {
        /* Goombella's Tattle of him (npc_tattles_aurora.c: an NPC's own, under its name) */
        {GUIDE,
         "That's Rogueport's guide. He knows everything this version of the adventure adds.<p>Ask him what's new, "
         "or which modes we haven't tried yet!<k>",
         1},
    };
    portPeopleAdd(&kGuide);
    portPgAddTexts(kTexts, (int)(sizeof(kTexts) / sizeof(kTexts[0])));
}

void portGuideFrame(void) {
    static int sTold;
    const char* running = portModeLeaveName();
    if (!sTold && gp != NULL && strncmp(gp->currentMapName, "gor_", 4) == 0 && guideWanted(0)) {
        sTold = 1;
        portDiscoverReady("pc_guide");
    }
    if (running != NULL) {
        triedAdd(running);
    }
}
