/* A Paper Cut native mod, from the mod SDK's template (docs/MOD_SDK.md).
 *
 * Everything the game offers comes through `host` (papercut_mod_api.h): its
 * events call this mod's functions, and its tables read and change the game.
 * Nothing here depends on the game's own memory layout, so this one library
 * runs on the JP, US and EU games, and on later Paper Cut releases. */
#include "papercut_mod_api.h"

#include <stdio.h>

static const PcModHost* host;
static int rooms;

/* Over the picture, every frame shown: the game's 640x480 coordinates. */
static void renderOverlay(void* user) {
    char text[96];
    (void)user;
    if (!host->settings->get(host, "show_note", 1) || !host->game->ready(host)) {
        return;
    }
    snprintf(text, sizeof(text), "%d coins  -  %s", host->game->stat(host, PCMOD_STAT_COINS),
             host->game->map(host));
    host->draw->rect(host, 16.0f, 16.0f, 200.0f, 26.0f, 0x00000099u);
    host->draw->text(host, 24.0f, 20.0f, 18.0f, 0xFFFFFFFFu, text);
}

static void mapLoad(void* user, const char* map) {
    (void)user;
    rooms++;
    host->core->log(host, "map %s (room %d this session)", map, rooms);
}

static void battleStart(void* user) {
    (void)user;
    host->core->log(host, "battle start");
}

static void battleEnd(void* user) {
    (void)user;
    host->core->log(host, "battle end");
}

PCMOD_ENTRY(h) {
    PcModEvents ev = {sizeof(PcModEvents)};
    host = h;
    host->core->log(host, "started on %s with mod API %u", host->gameId, (unsigned)host->apiVersion);
    /* a setting on the Mods tab, under the mod */
    host->settings->addBool(host, "show_note", "Show the note", 1);
    ev.mapLoad = mapLoad;
    ev.battleStart = battleStart;
    ev.battleEnd = battleEnd;
    ev.renderOverlay = renderOverlay;
    return host->core->setEvents(host, &ev) == 0 ? 0 : 1;
}
