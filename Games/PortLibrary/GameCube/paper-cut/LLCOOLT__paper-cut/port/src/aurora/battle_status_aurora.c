/* Battle status on one key (Controls > Bindings, "Battle status": B on the keyboard by default; a controller's
 * button of the player's choosing, as every button is the game's in a battle; a tap or a click on Mario's HP and FP
 * at the top of a battle): the battle read aloud by the system's voice, whether Read text aloud is on or not, as
 * Find your way by sound's "Where am I?" is (portSpeechSay):
 *   Mario's HP and the FP, the partner's HP, Star Power (whole units of the gauge), and their statuses;
 *   then each enemy, front to back: its name, its HP (when it shows: Tattled, Peekaboo, See enemy HP; else "HP not
 *   known", as the game keeps it hidden) and its statuses.
 * The same words show in the battle's label window in the right half of the picture for the time it takes to read
 * them (a player who sees a little reads them there). Reads the battle, changes nothing: the player's own online and in replays.
 *
 * Tests: "[battlestatus] <the words, UTF-8>" each reading; $TTYD_SPEECH_LOG has them as said. */
#include "port/bindings.h"
#include "port/discover.h"
#include "port/menu_tap.h"
#include "port/niceties.h"
#include "port/pm64_media.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/speech.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_unit.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the HP and FP corner at the top left of a battle (the 2D units: 608 x 480 from the centre, y up) */
#define CORNER_X0 (-304.0f)
#define CORNER_X1 (-40.0f)
#define CORNER_Y0 150.0f
#define CORNER_Y1 240.0f

static int inBattle(void) {
    return gp != NULL && gp->inBattle && seqGetSeq() == SEQ_BATTLE && _battleWorkPointer != NULL &&
           BattleGetMarioPtr(_battleWorkPointer) != NULL;
}

/* text after what's there, a space between (the words are each a sentence of their own) */
static void append(char* out, size_t size, const char* text) {
    const size_t n = strlen(out);
    if (n + 2 < size) {
        snprintf(out + n, size - n, "%s%s", n > 0 ? " " : "", text);
    }
}

/* a unit's statuses, as words: ", asleep, poisoned" ("" none) */
static void statuses(BattleUnit* unit, char* out, size_t size) {
    static const struct {
        StatusEffectType type;
        const char* word;
    } kWords[] = {
        {STATUS_SLEEP, "asleep"},          {STATUS_STOP, "immobilized"},     {STATUS_DIZZY, "dizzy"},
        {STATUS_POISON, "poisoned"},       {STATUS_CONFUSE, "confused"},     {STATUS_ELECTRIC, "electrified"},
        {STATUS_DODGY, "dodgy"},           {STATUS_BURN, "burned"},          {STATUS_FREEZE, "frozen"},
        {STATUS_HUGE, "huge"},             {STATUS_TINY, "tiny"},            {STATUS_ATTACK_UP, "attack up"},
        {STATUS_ATTACK_DOWN, "attack down"}, {STATUS_DEFENSE_UP, "defense up"}, {STATUS_DEFENSE_DOWN, "defense down"},
        {STATUS_CHARGE, "charged"},        {STATUS_FLIPPED, "flipped"},      {STATUS_INVISIBLE, "invisible"},
        {STATUS_FAST, "fast"},             {STATUS_SLOW, "slow"},            {STATUS_PAYBACK, "payback"},
        {STATUS_HOLD_FAST, "hold fast"},   {STATUS_HP_REGEN, "HP regen"},    {STATUS_FP_REGEN, "FP regen"},
    };
    size_t i;
    out[0] = '\0';
    for (i = 0; i < sizeof(kWords) / sizeof(kWords[0]); i++) {
        if (BtlUnit_CheckStatus(unit, kWords[i].type)) {
            const size_t n = strlen(out);
            snprintf(out + n, size - n, ", %s", portTrGame(kWords[i].word));
        }
    }
}

static const char* unitName(BattleUnit* unit) {
    const char* name = unit->kindParams != NULL && unit->kindParams->name != NULL ? msgSearch(unit->kindParams->name)
                                                                                  : NULL;
    return name != NULL && name[0] != '\0' ? name : portTrGame("an enemy");
}

static int enemyOrder(const void* l, const void* r) {
    const BattleUnit* a = *(BattleUnit* const*)l;
    const BattleUnit* b = *(BattleUnit* const*)r;
    return a->position.x < b->position.x ? -1 : a->position.x > b->position.x ? 1 : a->unitId - b->unitId;
}

/* What shows while the words are said: the battle's own label window (port/ui_kit.h PORT_UI_WIN_BATTLE) in the
 * right half of the picture under the status bar's rows, a line each for Mario, the partner, Star Power and each kind
 * of enemy (the same ones grouped: "Goomba x2"), never beside the command ring at the left where a notice was pushed
 * narrow and its words cut after eight lines. Shown long enough to read, then it closes as the game's windows do. */
#define SHOW_LINES 12
static struct {
    char lines[SHOW_LINES][192]; /* game encoding */
    int count;
    int left; /* frames still shown */
} sShow;

static void showLine(const char* text) {
    if (sShow.count < SHOW_LINES) {
        snprintf(sShow.lines[sShow.count++], sizeof(sShow.lines[0]), "%s", text);
    }
}

static void showPost(void) {
    const float scale = 0.62f, lineH = 24.0f * scale, pad = 12.0f;
    const float x1 = portUiSafeHalfWidth() - 12.0f, x0 = 12.0f, w = x1 - x0;
    float top, h = 2.0f * pad - 4.0f;
    int i;
    if (sShow.left <= 0 || sShow.count == 0 || !inBattle()) {
        sShow.left = 0;
        return;
    }
    sShow.left--;
    for (i = 0; i < sShow.count; i++) {
        h += lineH * (float)portUiTextLines(scale, w - 2.0f * pad, sShow.lines[i]);
    }
    top = portUiTopClearOver(x0, x1, 8.0f);
    portUiPostWindowKind("battle_status", PORT_UI_WIN_BATTLE, x0, top, w, h, PORT_UI_WHITE);
    {
        float y = top - pad + 2.0f;
        for (i = 0; i < sShow.count; i++) {
            portUiPostText("battle_status", x0 + pad, y, scale, PORT_UI_INK, PORT_UI_LEFT,
                           w - 2.0f * pad, sShow.lines[i]);
            y -= lineH * (float)portUiTextLines(scale, w - 2.0f * pad, sShow.lines[i]);
        }
    }
}

/* how: "key" or "tap", for the log */
static int portBattleStatusRead(const char* how) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* mario;
    BattleUnit* partner;
    BattleUnit* enemies[BATTLE_UNIT_MAX];
    char text[2048], piece[256], st[256], shown[2048];
    char seen[BATTLE_UNIT_MAX][192];
    int seenCount[BATTLE_UNIT_MAX], seenLine[BATTLE_UNIT_MAX];
    int i, j, n = 0, kinds = 0;
    if (!inBattle()) {
        return 0;
    }
    mario = BattleGetMarioPtr(wp);
    partner = BattleGetPartyPtr(wp);
    text[0] = '\0';
    sShow.count = 0;
    statuses(mario, st, sizeof(st));
    snprintf(piece, sizeof(piece), portTrGame("Mario: %d of %d HP, %d of %d FP%s."), mario->currentHp, mario->maxHp,
             (int)BtlUnit_GetFp(mario), (int)pouchGetMaxFP(), st);
    append(text, sizeof(text), piece);
    showLine(piece);
    if (partner != NULL && partner->currentHp > 0) {
        statuses(partner, st, sizeof(st));
        snprintf(piece, sizeof(piece), portTrGame("%s: %d of %d HP%s."), unitName(partner), partner->currentHp,
                 partner->maxHp, st);
        append(text, sizeof(text), piece);
        showLine(piece);
    } else if (partner != NULL) {
        snprintf(piece, sizeof(piece), portTrGame("%s is down."), unitName(partner));
        append(text, sizeof(text), piece);
        showLine(piece);
    }
    if (pouchGetMaxAP() >= 100) {
        /* (none before the first Crystal Star: no line for a gauge Mario hasn't got) */
        snprintf(piece, sizeof(piece), portTrGame("Star Power: %d of %d."), (int)(pouchGetAP() / 100),
                 (int)(pouchGetMaxAP() / 100));
        append(text, sizeof(text), piece);
        showLine(piece);
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = wp->units[i];
        if (u == NULL || u->alliance != 1 || u->currentHp <= 0 ||
            (u->attributeFlags & (UNIT_ATTR_NOT_SAMPLED_AS_TARGET | UNIT_ATTR_HIDDEN)) ==
                (UNIT_ATTR_NOT_SAMPLED_AS_TARGET | UNIT_ATTR_HIDDEN)) {
            continue; /* (a part of a boss that isn't one to aim at, nor seen: the boss's other parts say it) */
        }
        enemies[n++] = u;
    }
    qsort(enemies, (size_t)n, sizeof(enemies[0]), enemyOrder);
    if (n == 0) {
        append(text, sizeof(text), portTrGame("No enemies left."));
        showLine(portTrGame("No enemies left."));
    } else if (n == 1) {
        append(text, sizeof(text), portTrGame("One enemy:"));
        showLine(portTrGame("One enemy:"));
    } else {
        snprintf(piece, sizeof(piece), portTrGame("%d enemies:"), n);
        append(text, sizeof(text), piece);
        showLine(piece);
    }
    for (i = 0; i < n; i++) {
        BattleUnit* u = enemies[i];
        const int known = !(u->attributeFlags & UNIT_ATTR_NO_HP_GAUGE) &&
                          (battleCheckUnitMonosiriFlag(u) || portPm64Peekaboo() || portSeeEnemyHp(u));
        statuses(u, st, sizeof(st));
        if (known) {
            snprintf(piece, sizeof(piece), portTrGame("%s, %d of %d HP%s."), unitName(u), u->currentHp, u->maxHp,
                     st);
        } else {
            snprintf(piece, sizeof(piece), portTrGame("%s, HP not known%s."), unitName(u), st);
        }
        append(text, sizeof(text), piece);
        /* (on screen, the same words for two of a kind are one line, "x2" by the name) */
        for (j = 0; j < kinds && strcmp(seen[j], piece) != 0; j++) {
        }
        if (j < kinds) {
            char name[96];
            seenCount[j]++;
            snprintf(name, sizeof(name), "%s x%d", unitName(u), seenCount[j]);
            if (known) {
                snprintf(sShow.lines[seenLine[j]], sizeof(sShow.lines[0]), portTrGame("%s, %d of %d HP%s."), name,
                         u->currentHp, u->maxHp, st);
            } else {
                snprintf(sShow.lines[seenLine[j]], sizeof(sShow.lines[0]), portTrGame("%s, HP not known%s."), name,
                         st);
            }
        } else if (kinds < BATTLE_UNIT_MAX) {
            snprintf(seen[kinds], sizeof(seen[0]), "%s", piece);
            seenCount[kinds] = 1;
            seenLine[kinds] = sShow.count;
            kinds++;
            showLine(piece);
        }
    }
    portSpeechSay(text);
    portTextFromGame(text, shown, sizeof(shown));
    /* (about 15 letters a second to read it, 3 s at the least) */
    sShow.left = 180 + (int)strlen(shown) * 4;
    printf("[battlestatus] (%s) %s\n", how, shown);
    fflush(stdout);
    portDiscoverUsed("battle_status");
    return 1;
}
/* the key: nothing outside a battle (the key is then anyone's) */
static int statusKey(int down, int repeat) {
    if (!down || repeat) {
        return 0;
    }
    return portBattleStatusRead("key");
}

/* each game frame (src/system.c): the key's handler set once; in a battle, a tap or a click on Mario's HP and FP
 * reads it (input parity: the touch screen's and the mouse's way) and the feature is ready for Things to try */
void portBattleStatusFrame(void) {
    static int sSet;
    float gx, gy;
    if (!sSet) {
        sSet = 1;
        portBindingsSetHandler(PORT_BIND_BATTLE_STATUS, statusKey);
    }
    showPost();
    if (!inBattle()) {
        return;
    }
    portDiscoverReady("battle_status");
    portMenuTapZone(CORNER_X0, CORNER_Y0, CORNER_X1, CORNER_Y1);
    if (portMenuTapPeek(&gx, &gy) && gx >= CORNER_X0 && gx <= CORNER_X1 && gy >= CORNER_Y0 && gy <= CORNER_Y1) {
        portMenuTapTake();
        portBattleStatusRead("tap");
    }
}
