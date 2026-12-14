/* The area name banner on every area entry (port/include/port/place_names.h, "area_banner_every"; GitHub #84):
 * Mario comes into an area other than the last one he was free in, and once he is free here (a scene first,
 * its own banner or not, plays out) the game's banner (evt_telop.c, the remake's place scroll with its UI look)
 * shows the area's name for about three seconds. Skipped when the game shows its own banner for that entry
 * (the first visit to a few areas), in battles, menus and Paper Cut's modes' runs. The name: the game's own
 * where its text has one (menu_monosiri_<area>, the Journal's), else Paper Cut's, translated; the remake's
 * where "remake_place_names" renames it ("Rogueport Underground"). */
#include "port/place_names.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/modes.h"
#include "port/replay.h"
#include "port/tr.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include <stdio.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

typedef struct AreaName {
    const char* area;
    const char* name; /* English (Paper Cut's), where the game's text has none */
} AreaName;

/* (port/settings/features/area_maps.cpp's list: the areas Mario walks; none for the modes' and scenes' maps) */
static const AreaName kNames[] = {
    {"gor", "Rogueport"},        {"tik", "Rogueport Sewers"}, {"hei", "Petal Meadows"},
    {"nok", "Petalburg"},        {"gon", "Hooktail Castle"},  {"win", "Boggly Woods"},
    {"mri", "The Great Tree"},   {"tou", "Glitzville"},       {"usu", "Twilight Town"},
    {"gra", "Twilight Trail"},   {"jin", "Creepy Steeple"},   {"muj", "Keelhaul Key"},
    {"dou", "Pirate's Grotto"},  {"hom", "Riverside Station"}, {"eki", "Riverside Station"},
    {"rsh", "Excess Express"},   {"pik", "Poshley Heights"},  {"bom", "Fahr Outpost"},
    {"moo", "The Moon"},         {"aji", "X-Naut Fortress"},  {"las", "Palace of Shadow"},
};
#define NAMES ((int)(sizeof(kNames) / sizeof(kNames[0])))

static char sShownArea[4];   /* the area the last banner (or the game's own) was for */
static char sPendingArea[4]; /* an entry waiting for Mario to be free; "" none */
static int sGameShowed;      /* the game's own banner came up since the entry */
static int sFree;            /* frames Mario has been free since the entry */
static char sText[96];       /* the banner's text (the game's encoding) */

static const char* nameFor(const char* area) {
    char tag[32];
    const char* remake = portPlaceNameRemakeArea(area);
    int i;
    if (remake != NULL) {
        return portTrGame(remake);
    }
    snprintf(tag, sizeof(tag), "menu_monosiri_%.3s", area);
    if (portMsgHas(tag)) {
        return msgSearch(tag);
    }
    for (i = 0; i < NAMES; i++) {
        if (strncmp(kNames[i].area, area, 3) == 0) {
            return portTrGame(kNames[i].name);
        }
    }
    return NULL;
}

static int named(const char* area) {
    int i;
    for (i = 0; i < NAMES; i++) {
        if (strncmp(kNames[i].area, area, 3) == 0) {
            return 1;
        }
    }
    return 0;
}

static void frameHook(void) {
    const PortModeStatus* m = portModeStatus();
    if (gp == NULL) {
        return;
    }
    portTelopFrame(); /* (a banner of ours already up steps on) */
    if (!portAreaBannerEvery() || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle) {
        return;
    }
    if (strncmp(gp->currentAreaName, sShownArea, 3) != 0 && strncmp(gp->currentAreaName, sPendingArea, 3) != 0) {
        /* a new area: waits for Mario to be free (an area's same-named neighbour, Riverside's two, says nothing) */
        const char* was = nameFor(sShownArea);
        const char* now = nameFor(gp->currentAreaName);
        if (named(gp->currentAreaName) && !(sShownArea[0] && was != NULL && now != NULL && strcmp(was, now) == 0)) {
            snprintf(sPendingArea, sizeof(sPendingArea), "%.3s", gp->currentAreaName);
            sGameShowed = 0;
            sFree = 0;
        } else {
            snprintf(sShownArea, sizeof(sShownArea), "%.3s", gp->currentAreaName);
            sPendingArea[0] = '\0';
        }
    }
    if (sPendingArea[0] == '\0') {
        return;
    }
    if (strncmp(gp->currentAreaName, sPendingArea, 3) != 0) {
        sPendingArea[0] = '\0'; /* (left before it came up: the next area's entry takes over) */
        return;
    }
    if (portTelopUp()) {
        sGameShowed = 1; /* the game's own (its first visit): that is this entry's */
    }
    if (marioChkKey() && marioChkCtrl() && marioStGetSystemLevel() == 0 && !winCheck()) {
        sFree++;
    } else {
        sFree = 0;
    }
    if (sFree < 20) {
        return;
    }
    snprintf(sShownArea, sizeof(sShownArea), "%s", sPendingArea);
    sPendingArea[0] = '\0';
    if (sGameShowed || portTelopUp() || (m->mode != PORT_MODE_NONE && !m->finished)) {
        printf("[place] banner for %s: not shown (%s)\n", sShownArea,
               sGameShowed || portTelopUp() ? "the game's own" : "a mode's run");
        fflush(stdout);
        return;
    }
    {
        const char* text = nameFor(sShownArea);
        if (text == NULL || text[0] == '\0') {
            return;
        }
        snprintf(sText, sizeof(sText), "%s", text);
        printf("[place] banner for %s (map %s)\n", sShownArea, gp->currentMapName);
        fflush(stdout);
        portTelopShow(sText);
    }
}

void portAreaBannerInit(void) {
    (void)portAreaBannerEvery(); /* (its setting declared) */
    (void)portRemakePlaceNames();
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
