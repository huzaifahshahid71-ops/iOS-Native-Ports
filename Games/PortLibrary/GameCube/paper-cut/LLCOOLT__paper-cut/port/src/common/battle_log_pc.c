/* Battle log (port/include/port/battle_notes.h): the battle's turns, kept as events and made into lines when read
 * (in the menus' language then). Every hit goes through BattleDamageDirect, every status roll through
 * BattleSetStatusDamage and every heal through BtlUnit_RecoverHp / BtlUnit_RecoverFp, the port's own moves (duo
 * moves, Bros. Attacks, the Paper Mario 64 partners) as the game's, so each gets its line wherever it came from.
 * Who did what: Mario's side's command as it is made (_btlcmd_SetAttackEvent: the move, item or tactic chosen), a
 * foe's attack as its first hit is checked (BattleCheckDamage: its move's name when it has one).
 *
 * Read only: nothing the battle reads is touched. Not kept while a turn replay plays (that turn is in already), and
 * a battle put back to an earlier turn (Retry this battle, rewind, a save state) starts the log again from there. */
#include "port/battle_aids.h"
#include "port/battle_notes.h"
#include "port/labs.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/turn_replay.h"
#include "battle/battle.h"
#include "battle/battle_damage.h"
#include "battle/battle_mario.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <string.h>

int gPortBattleLogReader = 0;

static int logOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("battle_log", 1, 0, 1);
    }
    return sOn != NULL && *sOn != 0 && portLabOn("battle_log");
}

enum { E_COMMAND, E_ATTACK, E_HIT, E_STATUS, E_RECOVER, E_END };
enum { T_MOVE, T_DEFEND, T_APPEAL, T_RUN, T_PARTNER, T_WAIT, T_AUDIENCE };
#define NAME 48
#define KEEP 160 /* events kept: the last turns of a long battle */

typedef struct {
    unsigned char kind, how;
    short turn;
    int seq;           /* the action it belongs to */
    const void* unit;  /* the target (a hit's, a status's): hits on it in a row add up */
    char who[NAME];    /* the actor (a command's, an attack's), or the target */
    char what[NAME];   /* the move (the game's text) */
    int amount, fp, hits, guarded, superguarded, defeated, heal, status, turns, landed;
} Event;

static Event sLog[KEEP];
static int sCount, sFirst; /* kept, and where the oldest is (a ring) */
static int sSeq, sTurn = -1;
static const BattleUnit* sActor; /* the action's: Mario's side's command, or the foe attacking */
static const BattleWeapon* sActorWeapon;

static Event* at(int i) {
    return &sLog[(sFirst + i) % KEEP];
}

static Event* add(int kind) {
    Event* e;
    if (sCount < KEEP) {
        e = at(sCount++);
    } else {
        e = at(0);
        sFirst = (sFirst + 1) % KEEP;
    }
    memset(e, 0, sizeof(*e));
    e->kind = (unsigned char)kind;
    e->turn = (short)(_battleWorkPointer != NULL ? _battleWorkPointer->turnCount : 0);
    e->seq = sSeq;
    return e;
}

static Event* last(void) {
    return sCount > 0 ? at(sCount - 1) : NULL;
}

/* a unit's name as the game says it, with a letter when its kind is there more than once ("Goomba B") */
static void nameOf(const BattleUnit* u, char* out) {
    BattleWork* wp = _battleWorkPointer;
    const char* name = u != NULL && u->kindParams != NULL && u->kindParams->name != NULL ? msgSearch(u->kindParams->name) : NULL;
    int i, same = 0, before = 0;
    snprintf(out, NAME, "%s", name != NULL ? name : "?");
    if (wp == NULL || u == NULL || u->alliance != 1) {
        return;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* o = wp->units[i];
        if (o != NULL && o->alliance == 1 && o->currentKind == u->currentKind) {
            same++;
            before += o->unitId < u->unitId;
        }
    }
    if (same > 1 && before < 26) {
        const size_t n = strlen(out);
        if (n + 3 < NAME) {
            out[n] = ' ';
            out[n + 1] = (char)('A' + before);
            out[n + 2] = '\0';
        }
    }
}

static void weaponName(const BattleWeapon* w, char* out) {
    const char* s = NULL;
    out[0] = '\0';
    if (w == NULL) {
        return;
    }
    if (w->name != NULL && w->name[0] != '\0') {
        s = msgSearch(w->name);
    }
    if ((s == NULL || s[0] == '\0') && w->itemId > 0) {
        s = msgSearch(itemDataTable[w->itemId].name);
    }
    if (s != NULL) {
        snprintf(out, NAME, "%s", s);
    }
}

/* the log is kept now: on, in a battle, no turn replay playing; a battle put back to an earlier turn starts over */
static int keeping(void) {
    BattleWork* wp = _battleWorkPointer;
    if (!logOn() || gp == NULL || !gp->inBattle || wp == NULL || portTurnReplayPlaying()) {
        return 0;
    }
    if (wp->turnCount < sTurn) {
        printf("[battle log] the battle went back to turn %d: the log starts over\n", (int)wp->turnCount);
        fflush(stdout);
        sCount = sFirst = 0;
    }
    sTurn = wp->turnCount;
    return 1;
}

static void said(const Event* e); /* (tests: each event as it comes) */

void portBattleLogStart(void) {
    sCount = sFirst = 0;
    sSeq = 0;
    sTurn = -1;
    sActor = NULL;
    sActorWeapon = NULL;
}

void portBattleLogCommand(BattleUnit* unit, int actType, int operationType) {
    Event* e;
    if (unit == NULL || !keeping()) {
        return;
    }
    if (actType == 9 || actType == 12 || actType == 13) {
        return; /* (no line: the Y position swap and the like are steps of the game's, not choices of the player's) */
    }
    sSeq++;
    sActor = unit;
    sActorWeapon = NULL;
    e = add(E_COMMAND);
    nameOf(unit, e->who);
    e->how = T_MOVE;
    switch (actType) {
        case 5: /* Tactics */
            switch (operationType) {
                case 6: e->how = T_DEFEND; break;
                case 5: case 7: e->how = T_APPEAL; break;
                case 3: e->how = T_RUN; break;
                case 0: e->how = T_PARTNER; break;
                case 1: weaponName(unit->currentKind == UNIT_MARIO ? &badgeWeapon_Charge : &badgeWeapon_ChargeP, e->what); break;
                case 2: weaponName(unit->currentKind == UNIT_MARIO ? &badgeWeapon_SuperCharge : &badgeWeapon_SuperChargeP, e->what); break;
                default: e->how = T_WAIT; break;
            }
            break;
        case 11: /* X at a crowd member winding up a throw */
            e->how = T_AUDIENCE;
            break;
        default:
            sActorWeapon = BattleGetSelectWeapon(_battleWorkPointer);
            weaponName(sActorWeapon, e->what);
            if (e->what[0] == '\0') {
                e->how = T_WAIT;
            }
            break;
    }
    said(e);
}

void portBattleLogAttack(BattleUnit* attacker, BattleWeapon* weapon) {
    Event* e;
    if (attacker == NULL || weapon == NULL || !keeping()) {
        return;
    }
    if (attacker == sActor && (attacker->alliance == 0 || weapon == sActorWeapon)) {
        return; /* (the action under way: Mario's side's moves hit with weapons of their own along the way) */
    }
    sSeq++;
    sActor = attacker;
    sActorWeapon = weapon;
    e = add(E_ATTACK);
    nameOf(attacker, e->who);
    weaponName(weapon, e->what);
    said(e);
}

void portBattleLogHit(int unitId, BattleUnit* target, int damage, int fpDamage, unsigned result) {
    Event* e = last();
    const int heal = (result & DAMAGE_FLAG_HEAL) != 0 || damage < 0;
    (void)unitId;
    if (target == NULL || !keeping()) {
        return;
    }
    if (damage < 0) {
        damage = -damage;
    }
    /* another hit of the same move on the same target, nothing between: one line, added up */
    if (e != NULL && e->kind == E_HIT && e->seq == sSeq && e->unit == target && !e->defeated && !e->heal && !heal &&
        !(result & DAMAGE_FLAG_SUPERGUARDED) && !e->superguarded) {
        e->amount += damage;
        e->fp += fpDamage;
        e->hits++;
        e->guarded += (result & DAMAGE_FLAG_GUARDED) != 0;
        e->defeated = (result & DAMAGE_FLAG_DEFEATED) != 0;
        printf("[battle log] hit %d on it: %d\n", e->hits, damage);
        fflush(stdout);
        return;
    }
    e = add(E_HIT);
    e->unit = target;
    nameOf(target, e->who);
    e->amount = damage;
    e->fp = fpDamage;
    e->hits = 1;
    e->heal = heal;
    e->guarded = (result & DAMAGE_FLAG_GUARDED) != 0;
    e->superguarded = (result & DAMAGE_FLAG_SUPERGUARDED) != 0;
    e->defeated = (result & DAMAGE_FLAG_DEFEATED) != 0;
    said(e);
}

void portBattleLogStatus(BattleUnit* unit, int type, int turns, int landed) {
    Event* e;
    if (unit == NULL || type < 0 || type >= STATUS_INVALID || !keeping()) {
        return;
    }
    e = add(E_STATUS);
    e->unit = unit;
    nameOf(unit, e->who);
    e->status = type;
    e->turns = turns;
    e->landed = landed;
    said(e);
}

void portBattleLogRecover(BattleUnit* unit, int hp, int fp) {
    Event* e;
    if (unit == NULL || (hp <= 0 && fp <= 0) || !keeping()) {
        return;
    }
    e = add(E_RECOVER);
    e->unit = unit;
    nameOf(unit, e->who);
    e->amount = hp > 0 ? hp : 0;
    e->fp = fp > 0 ? fp : 0;
    said(e);
}

void portBattleLogEnd(int how) {
    Event* e;
    if (!keeping()) {
        return;
    }
    e = add(E_END);
    e->how = (unsigned char)how;
    said(e);
    sActor = NULL;
}

/* --- the lines ------------------------------------------------------------------------------------------- */

static const char* const kStatus[STATUS_INVALID] = {
    "Allergic", "Sleep",   "Stop",     "Dizzy",        "Poison",     "Confusion", "Electric",
    "Dodgy",    "Burn",    "Freeze",   "Huge",         "Tiny",       "Attack up", "Attack down",
    "Defense up", "Defense down", "Charge", "Flipped", "Invisible", "Fast", "Slow",
    "Payback",  "Hold Fast", "HP regen", "FP regen",   "Fright",     "Gale Force", "a knockout",
};

/* one event's words (the game's encoding): 0 for a line under its action, 1 an action's own line */
static int words(const Event* e, char* out, size_t size) {
    switch (e->kind) {
        case E_COMMAND:
            switch (e->how) {
                case T_DEFEND: snprintf(out, size, portTrGame("%s defends."), e->who); break;
                case T_APPEAL: snprintf(out, size, portTrGame("%s appeals to the crowd."), e->who); break;
                case T_RUN: snprintf(out, size, portTrGame("%s tries to run away."), e->who); break;
                case T_PARTNER: snprintf(out, size, portTrGame("%s changes partners."), e->who); break;
                case T_AUDIENCE: snprintf(out, size, portTrGame("%s goes after a fan in the stands."), e->who); break;
                case T_WAIT: snprintf(out, size, portTrGame("%s waits."), e->who); break;
                default: snprintf(out, size, portTrGame("%s: %s"), e->who, e->what); break;
            }
            return 1;
        case E_ATTACK:
            if (e->what[0] != '\0') {
                snprintf(out, size, portTrGame("%s: %s"), e->who, e->what);
            } else {
                snprintf(out, size, portTrGame("%s attacks."), e->who);
            }
            return 1;
        case E_HIT: {
            char more[96] = "";
            if (e->superguarded) {
                snprintf(out, size, portTrGame("%s Superguards it!"), e->who);
                return 0;
            }
            if (e->heal) {
                snprintf(out, size, portTrGame("%s recovers %d HP."), e->who, e->amount);
            } else if (e->amount == 0) {
                snprintf(out, size, portTrGame("%s takes no damage."), e->who);
            } else if (e->hits > 1) {
                snprintf(out, size, portTrGame("%s takes %d damage in %d hits."), e->who, e->amount, e->hits);
            } else {
                snprintf(out, size, portTrGame("%s takes %d damage."), e->who, e->amount);
            }
            if (e->guarded > 0 && e->hits > 1) {
                snprintf(more, sizeof(more), portTrGame(" Guarded %d of them."), e->guarded);
            } else if (e->guarded > 0) {
                snprintf(more, sizeof(more), "%s", portTrGame(" Guarded."));
            }
            if (e->fp > 0) {
                const size_t n = strlen(more);
                snprintf(more + n, sizeof(more) - n, portTrGame(" %d FP lost."), e->fp);
            }
            if (e->defeated) {
                const size_t n = strlen(more);
                snprintf(more + n, sizeof(more) - n, "%s", portTrGame(" Defeated!"));
            }
            if (more[0] != '\0') {
                const size_t n = strlen(out);
                snprintf(out + n, size - n, "%s", more);
            }
            return 0;
        }
        case E_STATUS: {
            const char* name = portTrGame(kStatus[e->status]);
            if (!e->landed) {
                snprintf(out, size, portTrGame("%s resists %s."), e->who, name);
            } else if (e->turns > 0 && e->status != STATUS_CHARGE) {
                snprintf(out, size, portTrGame("%s gets %s for %d turns."), e->who, name, e->turns);
            } else {
                snprintf(out, size, portTrGame("%s gets %s."), e->who, name);
            }
            return 0;
        }
        case E_RECOVER:
            if (e->amount > 0 && e->fp > 0) {
                snprintf(out, size, portTrGame("%s recovers %d HP and %d FP."), e->who, e->amount, e->fp);
            } else if (e->amount > 0) {
                snprintf(out, size, portTrGame("%s recovers %d HP."), e->who, e->amount);
            } else {
                snprintf(out, size, portTrGame("%s recovers %d FP."), e->who, e->fp);
            }
            return 0;
        case E_END:
        default:
            snprintf(out, size, "%s",
                     portTrGame(e->how == 1 ? "The battle is won." : e->how == 2 ? "Mario's side ran away." : "The battle is lost."));
            return 1;
    }
}

static void turnWords(int turn, char* out, size_t size) {
    if (turn <= 0) {
        snprintf(out, size, "%s", portTrGame("First Strike"));
    } else {
        snprintf(out, size, portTrGame("Turn %d"), turn);
    }
}

static void said(const Event* e) {
    char text[256];
    words(e, text, sizeof(text));
    printf("[battle log] %s\n", text); /* (tests read it: the game's encoding, the menus' language) */
    fflush(stdout);
}

/* the events in reading order: a status a hit gave comes after the hit's line (the game rolls it first) */
static int order(int* idx) {
    int i, n = 0;
    for (i = 0; i < sCount; i++) {
        idx[n++] = i;
    }
    for (i = 0; i + 1 < n; i++) {
        const Event* a = at(idx[i]);
        const Event* b = at(idx[i + 1]);
        if (a->kind == E_STATUS && b->kind == E_HIT && a->seq == b->seq && a->unit == b->unit) {
            const int t = idx[i];
            idx[i] = idx[i + 1];
            idx[i + 1] = t;
            i++;
        }
    }
    return n;
}

typedef struct {
    char (*out)[160];
    int* kinds;
    int max, n, total;
} Lines;

static void put(Lines* L, const char* text, int kind) {
    if (L->n < L->max) {
        snprintf(L->out[L->n], 160, "%s", text);
        if (L->kinds != NULL) {
            L->kinds[L->n] = kind;
        }
        L->n++;
    } else if (L->max > 0) { /* full: the oldest goes (the newest are wanted) */
        memmove(L->out, L->out + 1, (size_t)(L->max - 1) * 160);
        snprintf(L->out[L->max - 1], 160, "%s", text);
        if (L->kinds != NULL) {
            memmove(L->kinds, L->kinds + 1, (size_t)(L->max - 1) * sizeof(int));
            L->kinds[L->max - 1] = kind;
        }
    }
    L->total++;
}

/* text wrapped at cols, each line put; a line under an action indented by two */
static void putWrapped(Lines* L, const char* text, int kind, int cols) {
    char wrapped[600];
    const char* p;
    const int indent = kind == 2 ? 2 : 0;
    portPauseWrapCols(text, wrapped, sizeof(wrapped), cols - indent > 12 ? cols - indent : 12);
    for (p = wrapped; *p != '\0';) {
        const char* end = strchr(p, '\n');
        const size_t len = end != NULL ? (size_t)(end - p) : strlen(p);
        char line[160];
        snprintf(line, sizeof(line), "%*s%.*s", indent, "", (int)(len < 150 ? len : 150), p);
        put(L, line, kind);
        p = end != NULL ? end + 1 : p + len;
    }
}

/* kinds[i]: 0 a turn's heading, 1 an action, 2 what came of it */
static int render(char (*out)[160], int* kinds, int max, int cols, int fromTurn) {
    static int idx[KEEP];
    Lines L = {out, kinds, max, 0, 0};
    int i, n = order(idx), turn = -1000;
    for (i = 0; i < n; i++) {
        const Event* e = at(idx[i]);
        char text[256];
        int own;
        if (e->turn < fromTurn) {
            continue;
        }
        if (e->turn != turn && e->kind != E_END) {
            turn = e->turn;
            turnWords(turn, text, sizeof(text));
            put(&L, text, 0);
        }
        own = words(e, text, sizeof(text));
        putWrapped(&L, text, own ? 1 : 2, cols);
    }
    return L.n;
}

int portBattleLogLines(char (*out)[160], int* kinds, int max, int cols) {
    return render(out, kinds, max, cols, -1000);
}

int portBattleLogCount(void) {
    return sCount;
}

int portBattleLogNewestTurn(char* out, unsigned size) {
    static char lines[64][160];
    int i, n, newest;
    size_t used = 0;
    if (size == 0) {
        return 0;
    }
    out[0] = '\0';
    if (sCount == 0) {
        return 0;
    }
    newest = at(sCount - 1)->turn;
    n = render(lines, NULL, 64, 200, newest);
    for (i = 0; i < n && used + 2 < size; i++) {
        const char* s = lines[i];
        while (*s == ' ') {
            s++;
        }
        used += (size_t)snprintf(out + used, size - used, "%s%s", used > 0 ? (i == 1 ? ". " : " ") : "", s);
        if (used >= size) {
            used = size - 1;
        }
    }
    return n;
}

/* --- Tactics: Battle log ---------------------------------------------------------------------------------- */

static int sOpenAsked;

int portBattleLogOffered(void) {
    return gPortBattleLogReader && logOn() && gp != NULL && gp->inBattle && portTacticsExtrasOn();
}

void portBattleLogChosen(void) {
    sOpenAsked = 1;
    printf("[battle log] Battle log chosen in Tactics\n");
    fflush(stdout);
}

int portBattleLogOpenAsked(void) {
    const int asked = sOpenAsked;
    sOpenAsked = 0;
    return asked;
}

const char* portBattleLogMsg(const char* tag);
const char* portBattleLogMsg(const char* tag) {
    if (strcmp(tag, PORT_BATTLE_LOG_NAME_TAG) == 0) {
        return portTrGame("Battle log");
    }
    if (strcmp(tag, PORT_BATTLE_LOG_HELP_TAG) == 0) {
        return portTrGame("The battle so far, turn by turn:\nwho did what, the damage, the statuses.");
    }
    return NULL;
}
