/* Badge favourites and filters (port/include/port/badge_favs.h): the stars, kept on this device, and each badge's
 * kinds for Find's Show. */
#include "port/badge_favs.h"
#include "port/battlex.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/pm64_media.h"
#include "port/practice.h"
#include "port/settings.h"
#include "mario/mario_pouch.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FAVS_MAX 128

static int sFav[FAVS_MAX];
static int sFavs;
static int sRead;

int portBadgeFavsOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("badge_favs", 0, 0, 1);
    }
    return *sOn != 0;
}

static void favsPath(char* out, size_t size) {
    snprintf(out, size, "%s/badge_favourites.txt", portPracticeUserDir());
}

/* fav=<id>,<id>,... */
static void favsRead(void) {
    char path[512], line[1024];
    FILE* f;
    if (sRead) {
        return;
    }
    sRead = 1;
    favsPath(path, sizeof(path));
    if ((f = portFopen(path, "r")) == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char* p;
        if (strncmp(line, "fav=", 4) != 0) {
            continue;
        }
        for (p = line + 4; *p != '\0' && *p != '\n' && sFavs < FAVS_MAX;) {
            char* end;
            const long id = strtol(p, &end, 10);
            if (end == p) {
                break;
            }
            if (id > 0) {
                sFav[sFavs++] = (int)id;
            }
            p = *end == ',' ? end + 1 : end;
        }
    }
    fclose(f);
}

static void favsWrite(void) {
    char path[512];
    FILE* f;
    int i;
    favsPath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "w")) == NULL) {
        return;
    }
    fprintf(f, "fav=");
    for (i = 0; i < sFavs; i++) {
        fprintf(f, "%s%d", i ? "," : "", sFav[i]);
    }
    fprintf(f, "\n");
    portFileWriteClose(f, path);
}

int portBadgeFav(int id) {
    int i;
    favsRead();
    for (i = 0; i < sFavs; i++) {
        if (sFav[i] == id) {
            return 1;
        }
    }
    return 0;
}

int portBadgeFavToggle(int id) {
    int i;
    favsRead();
    for (i = 0; i < sFavs; i++) {
        if (sFav[i] == id) {
            memmove(&sFav[i], &sFav[i + 1], (size_t)(sFavs - i - 1) * sizeof(sFav[0]));
            sFavs--;
            favsWrite();
            printf("[badge_favs] badge %d: star off\n", id);
            fflush(stdout);
            return 0;
        }
    }
    if (sFavs >= FAVS_MAX) {
        return 0;
    }
    sFav[sFavs++] = id;
    favsWrite();
    printf("[badge_favs] badge %d: starred\n", id);
    fflush(stdout);
    return 1;
}

/* the game's badges' kinds */
static int ttydKinds(int id) {
    int k = 0;
    switch (id) {
        case ITEM_POWER_JUMP: case ITEM_MULTIBOUNCE: case ITEM_POWER_BOUNCE: case ITEM_TORNADO_JUMP:
        case ITEM_SHRINK_STOMP: case ITEM_SLEEPY_STOMP: case ITEM_SOFT_STOMP: case ITEM_JUMPMAN: case ITEM_MEGA_JUMP:
            k |= PORT_BADGE_KIND_JUMP;
            break;
        case ITEM_POWER_SMASH: case ITEM_QUAKE_HAMMER: case ITEM_HAMMER_THROW: case ITEM_PIERCING_BLOW:
        case ITEM_HEAD_RATTLE: case ITEM_FIRE_DRIVE: case ITEM_ICE_SMASH: case ITEM_HAMMERMAN: case ITEM_MEGA_SMASH:
        case ITEM_MEGA_QUAKE:
            k |= PORT_BADGE_KIND_HAMMER;
            break;
        case ITEM_DEFEND_PLUS: case ITEM_DEFEND_PLUS_P: case ITEM_DAMAGE_DODGE: case ITEM_DAMAGE_DODGE_P:
        case ITEM_HP_PLUS: case ITEM_HP_PLUS_P: case ITEM_P_DOWN_D_UP: case ITEM_P_DOWN_D_UP_P: case ITEM_LAST_STAND:
        case ITEM_LAST_STAND_P: case ITEM_SPIKE_SHIELD: case ITEM_ICE_POWER: case ITEM_FEELING_FINE:
        case ITEM_FEELING_FINE_P: case ITEM_ZAP_TAP: case ITEM_CLOSE_CALL: case ITEM_CLOSE_CALL_P:
        case ITEM_PRETTY_LUCKY: case ITEM_PRETTY_LUCKY_P: case ITEM_LUCKY_DAY: case ITEM_LUCKY_DAY_P:
        case ITEM_HAPPY_HEART: case ITEM_HAPPY_HEART_P: case ITEM_HP_DRAIN_BADGE: case ITEM_HP_DRAIN_P:
        case ITEM_UNUSED_DEFEND_BADGE: case ITEM_UNUSED_DEFEND_BADGE_P:
            k |= PORT_BADGE_KIND_DEFENCE;
            break;
        case ITEM_FP_PLUS: case ITEM_FLOWER_SAVER: case ITEM_FLOWER_SAVER_P: case ITEM_HAPPY_FLOWER: case ITEM_FP_DRAIN:
        case ITEM_FP_DRAIN_P: case ITEM_PITY_FLOWER: case ITEM_PITY_FLOWER_P: case ITEM_FLOWER_FINDER:
            k |= PORT_BADGE_KIND_FP;
            break;
        default:
            break;
    }
    /* the partners' own (the "P" badges) */
    switch (id) {
        case ITEM_DOUBLE_DIP_P: case ITEM_CHARGE_P: case ITEM_SUPER_APPEAL_P: case ITEM_POWER_PLUS_P:
        case ITEM_P_UP_D_DOWN_P: case ITEM_ALL_OR_NOTHING_P: case ITEM_MEGA_RUSH_P: case ITEM_POWER_RUSH_P:
        case ITEM_P_DOWN_D_UP_P: case ITEM_LAST_STAND_P: case ITEM_DEFEND_PLUS_P: case ITEM_DAMAGE_DODGE_P:
        case ITEM_HP_PLUS_P: case ITEM_FLOWER_SAVER_P: case ITEM_FEELING_FINE_P: case ITEM_HAPPY_HEART_P:
        case ITEM_HP_DRAIN_P: case ITEM_FP_DRAIN_P: case ITEM_CLOSE_CALL_P: case ITEM_PRETTY_LUCKY_P:
        case ITEM_LUCKY_DAY_P: case ITEM_PITY_FLOWER_P: case ITEM_LUCKY_START_P: case ITEM_UNUSED_DEFEND_BADGE_P:
        case ITEM_SUPER_CHARGE_P:
            k |= PORT_BADGE_KIND_PARTNER;
            break;
        default:
            break;
    }
    return k;
}

int portBadgeKinds(int id) {
    const short* grants;
    int n, i, k = 0;
    if (id >= BADGE_MIN && id < BADGE_MAX) {
        return ttydKinds(id);
    }
    /* BattleX, custom, combo, and Paper Mario 64 badges: by what they give (e.g. Mega Jump -> Jump) */
    n = portBadgeGrants(id, &grants);
    for (i = 0; i < n; i++) {
        k |= ttydKinds(grants[i]);
    }
    return k;
}
