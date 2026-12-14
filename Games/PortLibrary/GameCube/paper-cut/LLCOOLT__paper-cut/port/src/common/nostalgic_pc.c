/* Nostalgic Tunes (port/include/port/nostalgic.h): the badge, its stock at Dazzle's, and the music's check. */
#include "port/nostalgic.h"
#include <stdlib.h>
#include "port/badge_builder.h" /* portDecodeGameIcon */
#include "port/battlex.h"
#include "port/discover.h"
#include "port/place_music.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "data/item_data.h"
#include "mario/mario_pouch.h"
#include "driver/seqdrv.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int setting(const char* key, int def, int max) {
    const int* v = portSettingsDeclare(key, def, 0, max);
    return v != NULL ? *v : def;
}

int portNostalgicOn(void) {
    return setting("nostalgic_tunes", 1, 1) != 0;
}

int portNostalgicOtherSoundtrack(void) {
    /* (Audio > Soundtrack's keys, music.cpp and more_music.cpp: the remake's, Paper Mario 64's, Super Paper Mario's,
       Sticker Star's, another Paper Mario's) */
    return setting("remake_music", 0, 2) != 0 || setting("pm64_music", 0, 2) != 0 || setting("spm_music", 0, 1) != 0 ||
           setting("ss_music", 0, 1) != 0 || setting("more_music", 0, 3) != 0;
}

int portNostalgicWorn(void) {
    const PouchData* pouch;
    int i;
    if (!portNostalgicOn() || (pouch = pouchGetPtr()) == NULL) {
        return 0;
    }
    for (i = 0; i < (int)(sizeof(pouch->equippedBadges) / sizeof(pouch->equippedBadges[0])); i++) {
        if (pouch->equippedBadges[i] == PORT_BADGE_NOSTALGIC) {
            return 1;
        }
    }
    return 0;
}

int portNostalgicOffered(void) {
    if (!portNostalgicOn() || !portNostalgicOtherSoundtrack() || portStateSyncOn() || portReplayActive() ||
        pouchGetPtr() == NULL) {
        return 0;
    }
    return pouchCheckItem(PORT_BADGE_NOSTALGIC) == 0;
}

void portNostalgicFill(void) {
    ItemData* d = &itemDataTable[PORT_BADGE_NOSTALGIC];
    const ItemData* look = &itemDataTable[ITEM_ATTACK_FX_R]; /* (a sound badge's picture: Attack FX's) */
    d->bp_cost = 0;
    d->buy_price = d->discount_price = 0;
    d->sell_price = 0;
    d->star_piece_price = 0; /* (Dazzle's: free, see the header) */
    d->icon_id = PORT_ICON_NOSTALGIC; /* (Attack FX R's picture in sepia: portNostalgicIcon) */
    d->type_sort_order = (s16)(look->type_sort_order + 1);
    d->usable_locations = 0;
    d->battle_params = NULL;
}

unsigned portNostalgicIconBin(unsigned iconId) {
    return iconId == PORT_ICON_NOSTALGIC ? (unsigned)itemDataTable[ITEM_ATTACK_FX_R].icon_id : iconId;
}

const void* portNostalgicIcon(unsigned iconId, const void* gameTex, int gameFmt, int gameW, int gameH, int* w,
                              int* h) {
    enum { MAX = 128 };
    static unsigned char sRgba[MAX * MAX * 4], sTex[MAX * MAX * 4];
    static const void* sFrom;
    static int sW, sH, sOk;
    int x, y;
    if (iconId != PORT_ICON_NOSTALGIC || gameTex == NULL || gameW <= 0 || gameH <= 0 || gameW > MAX ||
        gameH > MAX || (gameW & 3) != 0 || (gameH & 3) != 0) {
        return NULL;
    }
    if (sFrom != gameTex || sW != gameW || sH != gameH) {
        sFrom = gameTex;
        sW = gameW;
        sH = gameH;
        sOk = portDecodeGameIcon(gameTex, gameFmt, gameW, gameH, sRgba);
        if (sOk) {
            /* sepia: each pixel's lightness in an old photograph's brown, its alpha kept; then GX RGBA8's 4x4
               tiles (AR then GB) */
            for (y = 0; y < gameH; y++) {
                for (x = 0; x < gameW; x++) {
                    unsigned char* p = sRgba + ((size_t)y * gameW + x) * 4;
                    const int l = (p[0] * 77 + p[1] * 150 + p[2] * 29) >> 8;
                    const int r = l * 112 / 100 + 20, g = l * 92 / 100 + 12, b = l * 66 / 100 + 4;
                    const int t = (y & 3) * 4 + (x & 3);
                    unsigned char* tile = sTex + ((size_t)(y >> 2) * (gameW / 4) + (x >> 2)) * 64;
                    tile[t * 2] = p[3];
                    tile[t * 2 + 1] = (unsigned char)(r > 255 ? 255 : r);
                    tile[32 + t * 2] = (unsigned char)(g > 255 ? 255 : g);
                    tile[32 + t * 2 + 1] = (unsigned char)(b > 255 ? 255 : b);
                }
            }
        }
    }
    if (!sOk) {
        return NULL;
    }
    *w = gameW;
    *h = gameH;
    return sTex;
}

void portNostalgicFrame(void) {
    static int sWorn = -1, sTested, sOffIn = -1;
    int worn;
    if (seqGetSeq() != SEQ_GAME || pouchGetPtr() == NULL) {
        return;
    }
    if (sOffIn > 0 && --sOffIn == 0) {
        /* (tests: "wear,off:N": taken off N field frames later, the soundtrack chosen back; tools/port/audio_oracle.py) */
        PouchData* pouch = pouchGetPtr();
        int i;
        for (i = 0; i < (int)(sizeof(pouch->equippedBadges) / sizeof(pouch->equippedBadges[0])); i++) {
            if (pouch->equippedBadges[i] == PORT_BADGE_NOSTALGIC) {
                pouch->equippedBadges[i] = 0;
            }
        }
        printf("[nostalgic] test: the badge taken off\n");
    }
    if (!sTested) {
        const char* test = getenv("TTYD_NOSTALGIC");
        sTested = 1;
        if (test != NULL && strncmp(test, "wear,off:", 9) == 0) {
            sOffIn = atoi(test + 9);
        }
        if (test != NULL && strncmp(test, "wear", 4) == 0) {
            PouchData* pouch = pouchGetPtr();
            int i;
            if (pouchCheckItem(PORT_BADGE_NOSTALGIC) == 0) {
                pouchGetItem(PORT_BADGE_NOSTALGIC);
            }
            for (i = 0; i < (int)(sizeof(pouch->equippedBadges) / sizeof(pouch->equippedBadges[0])); i++) {
                if (pouch->badges[i] == PORT_BADGE_NOSTALGIC && pouch->equippedBadges[i] == 0) {
                    pouch->equippedBadges[i] = PORT_BADGE_NOSTALGIC; /* (its own list slot: the lists pair) */
                    break;
                }
            }
            printf("[nostalgic] test: the badge put on\n");
        }
    }
    if (portNostalgicOffered()) {
        portDiscoverReady("nostalgic_tunes");
    }
    if (portPlaceMusicActive() >= 0) {
        portDiscoverReady("place_music"); /* (Places' music, place_music_pc.c: another soundtrack is on) */
    }
    worn = portNostalgicWorn();
    if (worn != sWorn) {
        if (sWorn >= 0 || worn) {
            printf("[nostalgic] %s\n", worn ? "worn: the disc's music plays" : "taken off: the soundtrack chosen plays");
            fflush(stdout);
        }
        sWorn = worn;
    }
}
