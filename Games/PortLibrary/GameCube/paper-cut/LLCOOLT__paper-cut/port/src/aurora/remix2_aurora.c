/* Remix v2's area card (port/include/port/remix2.h): on coming into an area of the story while something is
 * remixed (and remix2_notes is on), a notice in the game's own window says what is different there: the
 * Remixed fights' theme, or Master Quest's bigger groups, and the traits. The same lines are on the Remix
 * page (port/settings/features/remix2.cpp). Shown once a visit to the area, when Mario has the controls. */
#include "port/remix2.h"
#include "port/modes.h"
#include "port/pause_forms.h"
#include "port/ui_kit.h"
#include "battle/battle_monosiri.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"
#include "system.h"

#include <stdio.h>
#include <string.h>

#define CARD_FRAMES 420 /* seven seconds */
#define CARD_WAIT 30    /* frames with the controls before it opens */

static char sLastArea[4];
static int sAge = -1;  /* frames the card has been up; -1 none */
static int sWait;
static char sCard[512];

/* the game's own names of the area's foes (game encoding), ", " between them: "(Goomba, Koopa Troopa)" */
static void foeNames(const char* area, char* out, size_t size) {
    short units[8];
    const int n = portRemix2AreaUnits(area, units, 8);
    size_t at = 0;
    int i, shown = 0;
    out[0] = '\0';
    for (i = 0; i < n && shown < 5; i++) {
        const TattleEntry* t = battleGetUnitMonosiriPtr(units[i]);
        const char* name = t != NULL && t->enemyTag != NULL ? msgSearch(t->enemyTag) : NULL;
        int w;
        if (name == NULL || name[0] == '\0' || strchr(name, '<') != NULL) {
            continue;
        }
        w = snprintf(out + at, size - at, "%s%s", shown == 0 ? "(" : ", ", name);
        if (w < 0 || at + (size_t)w + 2 >= size) {
            break;
        }
        at += (size_t)w;
        shown++;
    }
    if (shown > 0) {
        snprintf(out + at, size - at, ")");
    }
}

/* the card's text for area (game encoding: its title's line, then the note), 0 when it has nothing to say;
 * page: the page's line (the chapter before it, the traits' sentence once at the page's end instead) */
static int cardText(const char* area, char* out, size_t size, int page) {
    const int fights = portRemix2Fights(), traits = portRemix2Traits();
    const char* note = portRemix2AreaNote(area);
    const int glitz = strcmp(area, "tou") == 0;
    char title[96], body[400], what[300], names[200];
    if (note == NULL) {
        return 0;
    }
    what[0] = '\0';
    if (fights == PORT_RX_FIGHTS_REMIXED && !glitz) {
        snprintf(what, sizeof(what), "%s", portUiGameText(note));
    } else if ((fights == PORT_RX_FIGHTS_MASTER || fights == PORT_RX_FIGHTS_CUSTOM) && !glitz) {
        snprintf(what, sizeof(what), "%s", portUiGameText("Bigger groups of the area's own foes."));
    }
    if (what[0] != '\0') {
        const size_t n = strlen(what);
        foeNames(area, names, sizeof(names));
        if (names[0] != '\0') {
            snprintf(what + n, sizeof(what) - n, " %s", names);
        }
    }
    if (page) {
        char chapter[64];
        const int c = portRemix2AreaChapter(area);
        if (what[0] == '\0') {
            return 0;
        }
        if (c <= 0) {
            snprintf(chapter, sizeof(chapter), "%s", portUiGameText("Prologue"));
        } else {
            snprintf(chapter, sizeof(chapter), portUiGameText("Chapter %d"), c);
        }
        snprintf(out, size, "%s: %s", chapter, what);
        return 1;
    }
    if (traits) {
        snprintf(body, sizeof(body), "%s%s%s", what, what[0] != '\0' ? " " : "", portUiGameText(PORT_RX_TRAITS_NOTE));
    } else if (what[0] != '\0') {
        snprintf(body, sizeof(body), "%s", what);
    } else {
        return 0;
    }
    snprintf(title, sizeof(title), "%s", portUiGameText(fights == PORT_RX_FIGHTS_MASTER ? "Master Quest" : "Remix"));
    snprintf(out, size, "%s\n%s", title, body);
    return 1;
}

/* --- the "What's remixed" page (port/settings/features/remix2.cpp) ------------------------------------------ */

#define INFO_COLS 46

/* text (game encoding) wrapped into out's lines from at; the next line */
static int wrapInto(const char* text, char (*out)[96], int at, int max) {
    char wrapped[1024];
    const char* p = wrapped;
    portPauseWrapCols(text, wrapped, sizeof(wrapped), INFO_COLS);
    while (at < max) {
        const char* end = strchr(p, '\n');
        const size_t len = end != NULL ? (size_t)(end - p) : strlen(p);
        snprintf(out[at++], 96, "%.*s", (int)(len < 95 ? len : 95), p);
        if (end == NULL) {
            break;
        }
        p = end + 1;
    }
    return at;
}

static int partLine(char (*out)[96], int at, int max, const char* label, const char* value) {
    char line[200];
    char l[96];
    snprintf(l, sizeof(l), "%s", portUiGameText(label));
    snprintf(line, sizeof(line), "%s: %s", l, portUiGameText(value));
    return at < max ? wrapInto(line, out, at, max) : at;
}

int portRemix2InfoLines(char (*out)[96], int max) {
    static const char* const kFights[] = {"As the game", "Remixed", "Master Quest", "Your Master Quest set"};
    static const char* const kBosses[] = {"As the game", "Remixed", "Remixed (hard)"};
    char code[16], line[400], l[96];
    int items[4], at = 0, i;
    const int fights = portRemix2Fights(), traits = portRemix2Traits();
    if (max < 4) {
        return 0;
    }
    portRemix2Code(code, sizeof(code));
    snprintf(l, sizeof(l), "%s", portUiGameText("Remix code"));
    snprintf(out[at++], 96, "%s: %s", l, code);
    /* the seed check: the game's own item names, in the release's own language */
    portRemix2Check(items);
    snprintf(line, sizeof(line), "%s ", portUiGameText("Seed check:"));
    for (i = 0; i < 4; i++) {
        const char* name = msgSearch(itemDataTable[items[i]].name);
        const size_t n = strlen(line);
        snprintf(line + n, sizeof(line) - n, "%s%s", name != NULL ? name : "?", i < 3 ? ", " : "");
    }
    at = wrapInto(line, out, at, max);
    if (at < max) {
        out[at++][0] = '\0';
    }
    at = partLine(out, at, max, "Remix", portRemix2PresetName(portRemix2Preset()));
    at = partLine(out, at, max, "Remix: fights", kFights[fights & 3]);
    at = partLine(out, at, max, "Remix: area traits", traits ? "On" : "Off");
    at = partLine(out, at, max, "Remix: bosses", kBosses[portRemix2Bosses() > 2 ? 2 : portRemix2Bosses()]);
    at = partLine(out, at, max, "Remix: badge draft", portRemix2Draft() ? "On" : "Off");
    if (at < max) {
        out[at++][0] = '\0';
    }
    for (i = 0; i < portRemix2AreaCount() && at < max; i++) {
        char text[512];
        if (cardText(portRemix2AreaAt(i), text, sizeof(text), 1)) {
            at = wrapInto(text, out, at, max);
        }
    }
    if (traits && at < max) {
        at = wrapInto(portUiGameText(PORT_RX_TRAITS_NOTE), out, at, max);
    }
    if (fights == PORT_RX_FIGHTS_GAME && at < max) {
        at = wrapInto(portUiGameText("The story's fights are as the game has them."), out, at, max);
    }
    return at;
}

int portMsgWindowUp(void); /* driver/msgdrv.c: a message or choice window of the game is up */

void portRemix2Frame(void) {
    char area[4];
    const int field = gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle;
    if (!field || (portModeStatus()->mode != PORT_MODE_NONE && !portModeStatus()->finished)) {
        if (gp == NULL || seqGetSeq() != SEQ_GAME) {
            sLastArea[0] = '\0'; /* (the title, a file loaded: its first area has its card again) */
        }
        sAge = -1;
        return;
    }
    if (portMsgWindowUp()) {
        /* (the card waits out a message window of the game, its clock held: a remix turned on by the stage door's
           host drew its card under his "From now on, the story's fights are remixed." and stayed past it,
           world_door_remix 11-20) */
        return;
    }
    memcpy(area, gp->currentMapName, 3);
    area[3] = '\0';
    if (sAge >= 0) {
        if (++sAge >= CARD_FRAMES || strcmp(area, sLastArea) != 0) {
            sAge = -1;
        } else {
            portUiPostNotice("remix2-card", PORT_UI_AT_TOP, PORT_UI_TITLED | PORT_UI_SOUND, sCard);
            return;
        }
    }
    if (strcmp(area, sLastArea) == 0) {
        sWait = 0;
        return;
    }
    /* (nothing remixed: no card yet, so a remix turned on here says at once, as the menu closes, what changed) */
    if (!portRemix2Notes() || !portRemix2On() || marioStGetSystemLevel() != 0) {
        sWait = 0;
        return;
    }
    if (++sWait < CARD_WAIT) {
        return;
    }
    sWait = 0;
    snprintf(sLastArea, sizeof(sLastArea), "%s", area);
    if (cardText(area, sCard, sizeof(sCard), 0)) {
        sAge = 0;
        printf("[remix] the card for %s\n", area);
        fflush(stdout);
    }
}
