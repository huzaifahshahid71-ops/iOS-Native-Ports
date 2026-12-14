/* Rank-up preview (port/include/port/rankup_preview.h): the move a partner learns at its next rank, beside Merlon's
 * (and Chet Rippo's) partner list, in a window of the game's own (port/include/port/ui_kit.h). */
#include "port/rankup_preview.h"
#include "port/ap_native.h"
#include "port/discover.h"
#include "port/labs.h"
#include "port/legend_rank.h"
#include "port/pm64.h"
#include "port/settings.h"
#include "port/spm.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle_database_common.h"
#include "driver/msgdrv.h"
#include "mario/mario_pouch.h"
#include <stdio.h>
#include <string.h>

/* the Party tab's move lists (win_party.c): each partner's four, the third learnt at Super Rank, the fourth at Ultra */
extern BattleWeapon* chri_waza[4];
extern BattleWeapon* noko_waza[4];
extern BattleWeapon* cloud_waza[4];
extern BattleWeapon* yoshi_waza[4];
extern BattleWeapon* vivi_waza[4];
extern BattleWeapon* sand_waza[4];
extern BattleWeapon* chu_waza[4];

#define ID "rankup_preview"

int portRankupPreviewOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("rankup_preview", 1, 0, 1);
    }
    return sOn != NULL && *sOn != 0 && portLabOn("rankup_preview");
}

/* party.h's id -> its list */
static BattleWeapon** movesOf(int party) {
    switch (party) {
        case 1:
            return chri_waza;
        case 2:
            return noko_waza;
        case 3:
            return sand_waza;
        case 4:
            return yoshi_waza;
        case 5:
            return cloud_waza;
        case 6:
            return vivi_waza;
        case 7:
            return chu_waza;
        default:
            return NULL;
    }
}

/* the move the next rank teaches (the Party tab's, as it will list it then), and that rank's name (English) */
static BattleWeapon* nextMove(int party, int legend, const char** rank) {
    PouchData* pouch = pouchGetPtr();
    BattleWeapon** list = movesOf(party);
    int tech;
    if (pouch == NULL || list == NULL) {
        return NULL;
    }
    if (legend) {
        /* (a Paper Mario 64 partner or a Pixl in its place has no Legend move: win_party.c's WAZA_LEGEND) */
        if (portPm64PartnerOn(party) != 0 || portSpmPixlMenuName(party) != NULL) {
            return NULL;
        }
        *rank = "Legend rank";
        return portLegendWeapon(party);
    }
    tech = pouch->partyData[party].techLevel;
    if (tech < 0 || tech >= 2) {
        return NULL; /* (Ultra: nothing more from Merlon) */
    }
    *rank = tech == 0 ? "Super Rank" : "Ultra Rank";
    return portSpmPixlMenuWeapon(party, tech + 2, list[tech + 2]);
}

/* text in the game's encoding with the game's own line breaks made spaces (the window wraps it to its width) */
static void flat(char* out, size_t size, const char* text) {
    size_t i;
    snprintf(out, size, "%s", text != NULL ? text : "");
    for (i = 0; out[i] != '\0'; i++) {
        if (out[i] == '\n') {
            out[i] = ' ';
        }
    }
}

void portRankupPreview(int party, int legend, float x, float top, float w, float bottom) {
    static int sLastParty = -1, sLastLegend = -1;
    static int sUsed;
    const char* rank = NULL;
    BattleWeapon* move;
    const char* name;
    char desc[512], fp[48];
    float y, h, descScale = 0.62f, textW, room;
    int cost, lines;
    if (!portRankupPreviewOn()) {
        return;
    }
    move = nextMove(party, legend, &rank);
    if (move == NULL || move->name == NULL) {
        if (party != sLastParty || legend != sLastLegend) {
            printf("[rankup] party %d: no next move to show\n", party);
            fflush(stdout);
            sLastParty = party;
            sLastLegend = legend;
        }
        return;
    }
    name = msgSearch(move->name);
    flat(desc, sizeof(desc), move->description != NULL ? msgSearch(move->description) : "");
    /* its FP as a battle charges it (an Archipelago seed's partner costs too: BtlUnit_GetWeaponCost) */
    cost = portApWeaponFp(move, (int)(u8)move->baseFpCost);
    fp[0] = '\0';
    if (cost > 0) {
        snprintf(fp, sizeof(fp), "%d %s", cost, msgSearch("btl_cost_disp_FP"));
    }

    /* the window: the title tab (the rank), the move's icon, name and FP, then what it does */
    textW = w - 28.0f;
    lines = portUiTextLines(descScale, textW, desc);
    room = top - bottom;
    h = 30.0f + 34.0f + (float)lines * 24.0f * descScale + 14.0f;
    while (h > room && descScale > PORT_UI_TEXT_MIN + 0.01f) {
        /* (a long description in a short room, Large text's bigger letters: a little smaller, never under the
           kit's smallest) */
        descScale -= 0.04f;
        lines = portUiTextLines(descScale, textW, desc);
        h = 30.0f + 34.0f + (float)lines * 24.0f * descScale + 14.0f;
    }
    if (h > room) {
        h = room;
    }
    portUiPostWindow(ID, x, top, w, h, PORT_UI_WHITE);
    portUiPostTitle(ID, x + w * 0.5f, top + 14.0f, w * 0.7f, portUiGameText(rank));
    y = top - 30.0f;
    if (move->icon != 0) {
        portUiPostIcon(ID, x + 26.0f, y - 12.0f, (int)move->icon, 0.6f, PORT_UI_WHITE);
    }
    if (fp[0] != '\0') {
        const float fpW = portUiMeasure(fp, 0.8f);
        portUiPostText(ID, x + w - 14.0f, y, 0.8f, PORT_UI_INK, PORT_UI_RIGHT, 0.0f, fp);
        portUiPostText(ID, x + 46.0f, y, 0.8f, PORT_UI_INK, PORT_UI_SQUEEZE, w - 60.0f - fpW - 10.0f, name);
    } else {
        portUiPostText(ID, x + 46.0f, y, 0.8f, PORT_UI_INK, PORT_UI_SQUEEZE, w - 60.0f, name);
    }
    y -= 34.0f;
    portUiPostText(ID, x + 14.0f, y, descScale, PORT_UI_INK, PORT_UI_LEFT, textW, desc);

    if (party != sLastParty || legend != sLastLegend) {
        printf("[rankup] party %d at %s: %s, %d FP\n", party, rank, move->name, cost);
        fflush(stdout);
        sLastParty = party;
        sLastLegend = legend;
    }
    if (!sUsed) {
        sUsed = 1;
        portDiscoverUsed("rankup_preview");
    }
}
