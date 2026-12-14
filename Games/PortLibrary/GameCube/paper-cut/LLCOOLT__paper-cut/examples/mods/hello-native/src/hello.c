/* An example native mod (docs/MOD_SDK.md): it uses each kind of service of
 * the stable mod API (papercut_mod_api.h) once. Built with the game
 * (CMakeLists.txt beside src/, through the mod SDK's papercut_add_mod) into
 * <build>/mods/hello-native.<dll|so|dylib>; a mod ships it as lib/<platform>/
 * in its folder or zip. Being on the stable API, the one library runs on the
 * JP, US and EU games. */
#include "papercut_mod_api.h"

#include <stdio.h>
#include <string.h>

static const PcModHost* host;
static int frames;
static int lookups;

static void frame(void* user) {
    (void)user;
    frames++;
}

/* Over the picture, in the game's 640x480. */
static void renderOverlay(void* user) {
    char text[64];
    (void)user;
    if (!host->settings->get(host, "counter", 1) || !host->game->ready(host)) {
        return;
    }
    snprintf(text, sizeof(text), "Coins %d   frame %d", host->game->stat(host, PCMOD_STAT_COINS), frames);
    host->draw->rect(host, 440.0f, 440.0f, 190.0f, 30.0f, 0x00000099u);
    host->draw->text(host, 450.0f, 445.0f, 18.0f, 0xFFE070FFu, text);
}

/* After the game works out a hit's damage: Mario's side hits harder. */
static int damage(void* user, int amount, int attackerSide, int targetSide) {
    (void)user;
    (void)targetSide;
    if (attackerSide == 0) { /* Mario and his partner */
        const int after = amount * host->settings->get(host, "damage", 2);
        host->core->log(host, "hit: %d damage, %d with the mod", amount, after);
        return after;
    }
    return amount;
}

static void shop(void* user, const char* map, PcModShopItem* goods, int count) {
    int i;
    (void)user;
    if (host->settings->get(host, "shops", 1) == 1) {
        for (i = 0; i < count; i++) {
            goods[i].price = (goods[i].price + 1) / 2;
        }
    }
    host->core->log(host, "shop on %s: %d goods, the first %d coins", map, count, count > 0 ? goods[0].price : 0);
}

static void area(void* user, const char* name, int loaded) {
    (void)user;
    host->core->log(host, "%s area %s", loaded ? "entered" : "left", name);
}

static void mapLoad(void* user, const char* map) {
    float pos[3];
    (void)user;
    if (host->game->position(host, pos)) {
        host->core->log(host, "map %s, story %d, Mario at %.0f %.0f %.0f", map, host->game->story(host),
                        (double)pos[0], (double)pos[1], (double)pos[2]);
    } else {
        host->core->log(host, "map %s", map);
    }
}

static void battleStart(void* user) {
    (void)user;
    host->core->log(host, "battle start");
}

static void battleEnd(void* user) {
    (void)user;
    host->core->log(host, "battle end");
}

static void itemGet(void* user, int item) {
    (void)user;
    host->core->log(host, "item get %d (now %d)", item, host->game->itemCount(host, item));
}

/* The game looking up a message: the Fire Flower's name, the mod's own. */
static const char* messageLookup(void* user, const char* tag) {
    (void)user;
    if (strcmp(tag, "in_fire_flower") == 0 && host->settings->get(host, "fire", 1)) {
        if (lookups++ == 0) {
            host->core->log(host, "message lookup: in_fire_flower answered");
        }
        return "Fire Flower (named by code)";
    }
    return NULL;
}

PCMOD_ENTRY(h) {
    static const char* const kShops[] = {"Original", "Half"};
    PcModEvents ev = {sizeof(PcModEvents)};
    host = h;
    host->core->log(host, "hello from %s (API %u)", host->gameId, (unsigned)host->apiVersion);
    /* settings: mod.json declares these three (a key there is the mod.json's: its label and note), so
       these lines only matter to a copy of the mod without them */
    host->settings->addBool(host, "counter", "Show the coin counter", 1);
    host->settings->addInt(host, "damage", "Damage multiplier", 1, 4, 2);
    host->settings->addChoice(host, "shops", "Shop prices", kShops, 2, 1);
    /* and one only the code adds */
    host->settings->addBool(host, "fire", "Rename the Fire Flower", 1);
    ev.frame = frame;
    ev.renderOverlay = renderOverlay;
    ev.damage = damage;
    ev.shop = shop;
    ev.area = area;
    ev.mapLoad = mapLoad;
    ev.battleStart = battleStart;
    ev.battleEnd = battleEnd;
    ev.itemGet = itemGet;
    ev.messageLookup = messageLookup;
    if (host->core->setEvents(host, &ev) != 0) {
        return 1;
    }
    host->core->setMessage(host, "in_kinoko", "Mushroom (set by code)");
    return 0;
}
