/* Battle aids (port/include/port/battle_aids.h): Damage preview, Retry this battle, Calmer camera's setting,
 * Easier First Strikes, and Audience requests. Plain C, every build (the retry's save state: Aurora's). */
#include "port/battle_aids.h"
#include "port/ap_native.h"
#include "port/battle_notes.h"
#include "port/guard_notes.h"
#include "port/look_hp.h"
#include "port/run_rules.h"
#include "port/discover.h"
#include "port/niceties.h"
#include "port/platform.h"
#include "port/pm64_media.h"
#include "port/replay.h"
#include "port/rules.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/toggles.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_audience.h"
#include "battle/battle_disp.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_unit.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "icon_ids.h"
#include "manager/fontmgr.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "statuswindow.h"
#include <dolphin/gx.h>
#include <dolphin/vi.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int setting(const char* key) {
    int* v = portSettingsDeclare(key, 0, 0, 1);
    return v != NULL ? *v : 0;
}

/* a battle of the story's own (no versus fight, no online or replayed one): the crowd's and the retry's */
static int ownBattle(void) {
    return gp != NULL && gp->inBattle && _battleWorkPointer != NULL && seqGetSeq() == SEQ_BATTLE && !portVersusOn() &&
           !portStateSyncOn() && !portReplayActive();
}

/* --- Damage preview -------------------------------------------------------------------------------------- */

/* the targets the hand is on while Mario's side picks one (as rules_pc.c's Immunity crossed out) */
static int cursorTargets(BattleWork* wp, BattleWorkTarget** out, int max) {
    BattleWorkWeaponTargets* d;
    BattleUnit* actor;
    int i, n = 0;
    if (wp == NULL || !(wp->commandMenu.flags & CMD_MENU_FLAG_TARGET_SELECT)) {
        return 0;
    }
    d = &wp->weaponTargets;
    actor = BattleGetUnitPtr(wp, wp->activeUnitId);
    if (actor == NULL || actor->alliance != 0 || d->weapon == NULL || d->numTargets <= 0 || d->currentTarget < 0 ||
        d->currentTarget >= d->numTargets) {
        return 0;
    }
    if (d->weapon->targetClassFlags & TARGET_CLASS_SINGLE) {
        out[n++] = &d->targets[d->targetIndices[d->currentTarget]];
        return n;
    }
    for (i = 0; i < d->numTargets && n < max; i++) {
        out[n++] = &d->targets[d->targetIndices[i]];
    }
    return n;
}

/* an enemy whose HP shows, picked by Mario's side: the one picking, else NULL */
static BattleUnit* shownTarget(BattleUnit* unit, BattleUnitPart* part) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* actor;
    if (wp == NULL || unit == NULL || part == NULL || unit->alliance != 1 || (unit->attributeFlags & UNIT_ATTR_NO_HP_GAUGE) ||
        !(battleCheckUnitMonosiriFlag(unit) || portPm64Peekaboo() || portSeeEnemyHp(unit))) {
        return NULL;
    }
    actor = BattleGetUnitPtr(wp, wp->activeUnitId);
    return actor != NULL && actor->alliance == 0 ? actor : NULL;
}

/* the words for one target (English format, translated by tr), "" for none: an enemy whose HP shows */
static int previewWords(BattleUnit* unit, BattleUnitPart* part, char* out, size_t size,
                        const char* (*tr)(const char*)) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* actor;
    int amount, upTo, kind;
    out[0] = 0;
    if ((actor = shownTarget(unit, part)) == NULL) {
        return 0;
    }
    /* (it leaves nothing changed: the units, the random numbers, no hooks run; battle_damage.c) */
    kind = portBattleDamagePreview(actor, unit, part, wp->weaponTargets.weapon, &amount, &upTo);
    switch (kind) {
        case PORT_PREVIEW_DAMAGE:
            snprintf(out, size, tr(upTo ? "up to %d" : "%d damage"), amount);
            break;
        case PORT_PREVIEW_HEAL:
            snprintf(out, size, tr("heals %d"), amount);
            break;
        case PORT_PREVIEW_MISS:
            snprintf(out, size, "%s", tr("misses"));
            break;
        case PORT_PREVIEW_HURTS_BACK:
            snprintf(out, size, "%s", tr("hurts back"));
            break;
        default:
            return 0;
    }
    return 1;
}

static int previewOn(void) {
    const int on = setting("damage_preview") != 0;
    return on;
}

/* --- Status odds ---------------------------------------------------------------------------------------- */

static int oddsOn(void) {
    int* v = portSettingsDeclare("status_odds", 1, 0, 1);
    return v != NULL && *v != 0;
}

/* a status's name (English, a portTr key), by the game's number (battle_damage.c _getSickStatusRate's) */
static const char* statusName(int type) {
    switch (type) {
        case 1:
            return "Sleep";
        case 2:
            return "Stopped";
        case 3:
            return "Dizzy";
        case 4:
            return "Poison";
        case 5:
            return "Confusion";
        case 8:
            return "Burn";
        case 9:
            return "Freeze";
        case 11:
            return "Shrink";
        case 13:
            return "Attack down";
        case 15:
            return "Defense down";
        case 20:
            return "Slow";
        case 25:
            return "Fright";
        case 26:
            return "Gale Force";
        case 27:
            return "Instant KO";
        default:
            return "Status";
    }
}

/* the odds' words for one target (English formats, translated by tr): "Sleep: likely (60%)", two at most;
   0 when the move gives no status or the target's HP doesn't show */
static int oddsWords(BattleUnit* unit, BattleUnitPart* part, char* out, size_t size, const char* (*tr)(const char*)) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* actor;
    int types[2], chances[2], n, i;
    size_t at = 0;
    out[0] = 0;
    if ((actor = shownTarget(unit, part)) == NULL || wp->weaponTargets.weapon == NULL) {
        return 0;
    }
    n = portBattleStatusOdds(actor, unit, part, wp->weaponTargets.weapon, types, chances, 2);
    for (i = 0; i < n && at + 1 < size; i++) {
        char one[80];
        const char* name = tr(statusName(types[i]));
        char nameCopy[40];
        snprintf(nameCopy, sizeof(nameCopy), "%s", name); /* (tr's buffers turn over) */
        if (chances[i] >= 100) {
            snprintf(one, sizeof(one), tr("%s: sure"), nameCopy);
        } else if (chances[i] <= 0) {
            snprintf(one, sizeof(one), tr("%s: immune"), nameCopy);
        } else if (chances[i] >= 50) {
            snprintf(one, sizeof(one), tr("%s: likely (%d%%)"), nameCopy, chances[i]);
        } else {
            snprintf(one, sizeof(one), tr("%s: unlikely (%d%%)"), nameCopy, chances[i]);
        }
        at += (size_t)snprintf(out + at, size - at, "%s%s", i > 0 ? ", " : "", one);
    }
    return n > 0;
}

int portDamagePreviewWords(struct BattleUnit* unit, struct BattleUnitPart* part, char* out, unsigned size) {
    char odds[160];
    int said;
    if (size == 0) {
        return 0;
    }
    out[0] = 0;
    said = previewOn() && previewWords(unit, part, out, size, portTrGame);
    if (oddsOn() && oddsWords(unit, part, odds, sizeof(odds), portTrGame)) {
        const size_t len = strlen(out);
        if (len + 1 < size) {
            snprintf(out + len, size - len, "%s%s", said ? ", " : "", odds);
        }
        said = 1;
    }
    return said;
}

static void previewDisp(CameraId camId, void* param) {
    BattleWork* wp = _battleWorkPointer;
    BattleWorkTarget* targets[BATTLE_UNIT_MAX];
    const int count = cursorTargets(wp, targets, BATTLE_UNIT_MAX);
    const u32 seed = portRandState(); /* the font's random numbers kept (as the pop-ups do) */
    const int damage = previewOn(), odds = oddsOn();
    int k;
    (void)camId;
    (void)param;
    for (k = 0; k < count; k++) {
        BattleUnit* t = BattleGetUnitPtr(wp, targets[k]->unitIdx);
        BattleUnitPart* part = t != NULL ? BtlUnit_GetPartsPtr(t, targets[k]->partIdx) : NULL;
        char text[64], chance[160];
        const int hasText = damage && previewWords(t, part, text, sizeof(text), portTrGame);
        const int hasOdds = odds && oddsWords(t, part, chance, sizeof(chance), portTrGame);
        Vec at, screen;
        f32 x, y;
        if (!hasText && !hasOdds) {
            continue;
        }
        /* beside the hand (drawn at the target's point, pointing down at it; under it on the ceiling, flipped),
           clear of Immunity crossed out's row over it; the odds a line under the damage, smaller, in blue */
        at.x = targets[k]->posX;
        at.y = targets[k]->posY;
        at.z = targets[k]->posZ;
        btlGetScreenPoint(&at, &screen);
        x = screen.x + 20.0f;
        y = (t->attributeFlags & UNIT_ATTR_CEILING) ? screen.y - 12.0f : screen.y + 40.0f;
        {
            /* kept on the picture at any aspect: the block (the damage and the odds' lines, 8 of plate round them)
               goes to the hand's left when it would cross the safe edge on the right (a foe at the far right of
               4:3), is clamped to the left edge, and shrinks if it is wider than the picture */
            const f32 edge = portUiSafeHalfWidth() - 8.0f, room = 2.0f * edge - 16.0f;
            f32 sc = 1.0f, wText = hasText ? portUiMeasure(text, 0.8f) : 0.0f;
            f32 wOdds = hasOdds ? portUiMeasure(chance, 0.7f) : 0.0f;
            f32 wMost = wText > wOdds ? wText : wOdds;
            if (wMost > room) {
                sc = room / wMost;
                wText *= sc;
                wOdds *= sc;
                wMost = room;
            }
            if (x + wMost + 8.0f > edge) {
                x = screen.x - 20.0f - wMost; /* (left of the hand) */
            }
            if (x + wMost + 8.0f > edge) {
                x = edge - 8.0f - wMost;
            }
            if (x - 8.0f < -edge) {
                x = -edge + 8.0f;
            }
            if (hasOdds) {
                static int sFitSaid = -1; /* (tests read it: the plate lies inside the safe picture) */
                const int fits = x - 8.0f >= -edge - 0.5f && x + wMost + 8.0f <= edge + 0.5f;
                if (fits != sFitSaid) {
                    sFitSaid = fits;
                    printf("[odds_fit] %s\n", fits ? "inside" : "clipped");
                    fflush(stdout);
                }
            }
            if (hasOdds) {
                /* the odds' line with the damage's: on a small plate of the battle's own window (as the fight
                   preview's card), dark so their colours read, not bare over the next foe and its HP plate */
                const f32 pw = wMost + 16.0f;
                const f32 ph = (hasText ? 18.0f : 0.0f) + 24.0f * 0.7f + 8.0f;
                portUiWindowKind(PORT_UI_WIN_BATTLE, x - 8.0f, y + 4.0f, pw, ph, 0x283048FFu, 0.9f);
            }
            FontDrawStart_alpha(0xFF);
            FontDrawEdge();
            if (hasText) {
                FontDrawColor((GXColor){0xFF, 0xF0, 0x60, 0xFF});
                FontDrawScale(0.8f * sc);
                FontDrawString(x, y, text);
                y -= 18.0f;
            }
            if (hasOdds) {
                FontDrawColor((GXColor){0xA8, 0xE4, 0xFF, 0xFF});
                FontDrawScale(0.7f * sc);
                FontDrawString(x, y, chance);
            }
        }
    }
    portRandSetState(seed);
}

static void previewFrame(void) {
    static char sSaid[96], sOddsSaid[200];
    BattleWorkTarget* t[BATTLE_UNIT_MAX];
    BattleWork* wp = _battleWorkPointer;
    const int count = seqGetSeq() == SEQ_BATTLE && wp != NULL ? cursorTargets(wp, t, BATTLE_UNIT_MAX) : 0;
    int drawn = 0, logged = 0, k;
    if (count == 0) {
        sSaid[0] = 0;
        sOddsSaid[0] = 0;
        return;
    }
    for (k = 0; k < count; k++) {
        BattleUnit* u = BattleGetUnitPtr(wp, t[k]->unitIdx);
        BattleUnitPart* part = u != NULL ? BtlUnit_GetPartsPtr(u, t[k]->partIdx) : NULL;
        char text[64], line[96], odds[160], oddsLine[200];
        const int on = previewOn(), oddsShown = oddsOn();
        const char* name = wp->weaponTargets.weapon->name != NULL ? wp->weaponTargets.weapon->name : "?";
        if (!on) {
            /* (off: no sum worked out. It was, every frame of every target pick with an enemy's HP showing, See
               enemy HP on by default: the story's first fights ran slower and longer, 7 turns for 3, and a turn
               replay stuck in a counter's damage) */
            if (!logged && u != NULL && u->alliance == 1) {
                portRuleTrace("damage_preview", 0, "no damage shown");
                sSaid[0] = 0;
            }
        } else if (previewWords(u, part, text, sizeof(text), portTr)) {
            if (!logged) {
                portRuleTrace("damage_preview", on, "a target's damage shown");
                snprintf(line, sizeof(line), "%s (kind 0x%x): %s", name, (unsigned)u->currentKind, text);
                if (strcmp(line, sSaid) != 0) {
                    snprintf(sSaid, sizeof(sSaid), "%s", line);
                    printf("[preview] %s\n", line); /* (tests read it) */
                    fflush(stdout);
                }
            }
            drawn = 1;
        }
        /* (the odds: no damage sum, the move's and the target's numbers only: cheap every frame) */
        if (u != NULL && u->alliance == 1) {
            if (!oddsShown) {
                if (!logged) {
                    portRuleTrace("status_odds", 0, "no status odds shown");
                    sOddsSaid[0] = 0;
                }
            } else if (oddsWords(u, part, odds, sizeof(odds), portTr)) {
                if (!logged) {
                    portRuleTrace("status_odds", 1, "a target's status odds shown");
                    snprintf(oddsLine, sizeof(oddsLine), "%s (kind 0x%x): %s", name, (unsigned)u->currentKind, odds);
                    if (strcmp(oddsLine, sOddsSaid) != 0) {
                        snprintf(sOddsSaid, sizeof(sOddsSaid), "%s", oddsLine);
                        printf("[odds] %s\n", oddsLine); /* (tests read it) */
                        fflush(stdout);
                        portDiscoverUsed("status_odds");
                    }
                }
                drawn = 1;
            }
        }
        if (drawn) {
            logged = 1;
        }
    }
    if (drawn) {
        dispEntry(CAMERA_2D, 903.5f, 1, previewDisp, NULL);
    }
}

/* --- Calmer camera's setting --------------------------------------------------------------------------- */

int portCalmCamera(void) {
    const int on = setting("calm_camera") != 0;
    portRuleTrace("calm_camera", on, on ? "the battle camera's moves calmed" : "the battle camera as the game has it");
    return on;
}

int portBattleHudDown(void) {
    BattleWork* wp = _battleWorkPointer;
    if (gp == NULL || !gp->inBattle || wp == NULL) {
        return 0;
    }
    return !statusWinCheck() || BattleGetSeq(wp, SEQ_END) != 0 ||
           (wp->actionCommands.acState > 0 && wp->actionCommands.acState < 1000);
}

/* --- Retry this battle ----------------------------------------------------------------------------------- */

#define RETRY_ASK_FRAMES 600u /* the second press within ten seconds (the help line asks it meanwhile) */

static void crowdReset(void); /* (Audience requests: a retried battle calls its own afresh) */

static int sRetryWaiting; /* the battle's start save asked for, its result not yet read */
static int sRetryReady;   /* the retry slot holds this battle's start */
static unsigned sRetryAskAt;
static int sRetryAsked;

#ifdef TTYD_BACKEND_AURORA
#include "port/boards.h"
#include "port/mode_leave.h"
#include "port/pit1000.h"
#include "port/playmodes.h"
#include "port/rogue.h"
/* a retry is allowed now: the setting, this build and this battle (no hardcore file, mode, run or replay, and no
   Archipelago session: the server keeps the checks sent meanwhile, so a battle put back would give or lose items) */
static int retryAllowed(void) {
    BattleWork* wp = _battleWorkPointer;
    const int on = setting("battle_retry") != 0;
    if (!on || !ownBattle() || !portSaveStateSupported() || portHardcoreActive() || portModeLeaveName() != NULL ||
        portRogueNoRetry() || portPit1000NoRetry() || portBoardRunState() != PORT_BOARD_RUN_NONE ||
        portApSessionOn()) {
        return 0;
    }
    /* (the tutorial's lecture battles keep their own menu) */
    return !(wp->flags & (BATTLE_FLAG_LECTURE_LOCK_ALL | BATTLE_FLAG_LECTURE_JUMP | BATTLE_FLAG_LECTURE_HAMMER |
                          BATTLE_FLAG_LECTURE_SPECIAL | BATTLE_FLAG_LECTURE_MENU | BATTLE_FLAG_LECTURE_STEP2));
}

void portBattleRetryStart(void) {
    sRetryWaiting = 0;
    sRetryReady = 0;
    sRetryAsked = 0;
    portRuleTrace("battle_retry", setting("battle_retry"), "a battle's start %s",
                  setting("battle_retry") ? "kept for a retry" : "not kept");
    if (!retryAllowed()) {
        return;
    }
    /* the Game Over retry's own slot (Retry on Game Over keeps this battle's start in it too) */
    portSaveStateRequest(PORT_SAVE_STATE_RETRY, 0);
    sRetryWaiting = 1;
    printf("[retry] this battle's start asked for (%s)\n", gp != NULL ? gp->currentMapName : "?");
    fflush(stdout);
}

int portBattleRetryOffered(void) {
    if (sRetryWaiting && !portSaveStatePending()) {
        sRetryWaiting = 0;
        sRetryReady = portSaveStateLastDone() && portSaveStateHas(PORT_SAVE_STATE_RETRY);
        printf("[retry] this battle's start %s\n", sRetryReady ? "kept" : "not kept (the save state was refused)");
        fflush(stdout);
    }
    return sRetryReady && retryAllowed();
}

int portBattleRetryChosen(void) {
    const unsigned now = VIGetRetraceCount();
    if (!portBattleRetryOffered()) {
        return 0;
    }
    if (!sRetryAsked || now - sRetryAskAt > RETRY_ASK_FRAMES) {
        sRetryAsked = 1;
        sRetryAskAt = now;
        /* (asked in the Tactics help window, the row's help swapped while the ask stands: portBattleAidsMsg. A top
           notice sat under the Tactics title balloon at 16:9 and couldn't be read) */
        printf("[retry] asked\n");
        fflush(stdout);
        return 0;
    }
    sRetryAsked = 0;
    portSaveStateRequest(PORT_SAVE_STATE_RETRY, 1);
    crowdReset();
    portSaveStateNotice("This battle starts over.");
    printf("[retry] the battle starts over\n");
    fflush(stdout);
    portDiscoverUsed("battle_retry");
    return 1;
}

static int retryReadyToTry(void) {
    return portSaveStateSupported();
}
#else /* (headless: no save states, no retry) */
static int retryReadyToTry(void) {
    return 0;
}
void portBattleRetryStart(void) {
    (void)sRetryWaiting;
    (void)sRetryReady;
    (void)sRetryAskAt;
    (void)sRetryAsked;
}
int portBattleRetryOffered(void) {
    return 0;
}
int portBattleRetryChosen(void) {
    return 0;
}
#endif

/* The retry slot put back (Retry this battle, Retry on Game Over, Bowser's stage again: savestate_aurora.c, after
 * the load): what Paper Cut keeps per battle outside the save state starts over with it, as the battle's own start
 * left it. A retried battle is a new try: its log and its crowd's request afresh, the looks' own battle info put
 * aside in no look yet, the run rules' knocked-out partners from this try only. (Guard notes stay: what Mario saw
 * of a move he saw. Battle grades' counts are in the state itself: battlex_pc.c is among its sections.) */
void portBattleRetryLoaded(void) {
    sRetryAsked = 0;
    crowdReset();
    if (gp != NULL && gp->inBattle) {
        portBattleLogStart(); /* (a battle put back; a field retry, Game Over's or Bowser's, keeps the lost fight's log) */
    }
    portLookHpBattleInit();
    portGuardNotesRetried();
    portRunRulesRetried();
    printf("[retry] loaded: the battle's own notes start over\n");
    fflush(stdout);
}

const char* portBattleAidsMsg(const char* tag) {
    if (tag == NULL || strncmp(tag, "pc_btlaid_", 10) != 0) {
        return NULL;
    }
    if (strncmp(tag, "pc_btlaid_crowd", 15) == 0 || strncmp(tag, "pc_btlaid_log", 13) == 0) {
        return portBattleNotesMsg(tag); /* (Battle notes' Tactics entries and pages: port/include/port/battle_notes.h) */
    }
    if (strcmp(tag, PORT_RETRY_NAME_TAG) == 0) {
        return portTrGame("Retry");
    }
    if (strcmp(tag, PORT_RETRY_HELP_TAG) == 0) {
        if (sRetryAsked && VIGetRetraceCount() - sRetryAskAt <= RETRY_ASK_FRAMES) {
            return portTrGame("Choose Retry again to start this\nbattle over from its first turn.");
        }
        return portTrGame("Start this battle over from its first\nturn, as it was. Choose it twice.");
    }
    if (strcmp(tag, PORT_BADGES_NAME_TAG) == 0) {
        return portTrGame("Badges");
    }
    if (strcmp(tag, PORT_BADGES_HELP_TAG) == 0) {
        return portTrGame("See the badges you're wearing\nand what each one does.");
    }
    if (strcmp(tag, PORT_BADGES_HELP_CHANGE_TAG) == 0) {
        return portTrGame("See your badges, or put some on or\ntake them off. A change uses this turn.");
    }
    return NULL;
}

/* --- Audience requests ------------------------------------------------------------------------------------ */

enum {
    WISH_SUPERGUARD,
    WISH_STYLISH,
    WISH_NO_ITEMS,
    WISH_PARTNER,
    WISH_NO_HITS,
    WISH_QUICK,
    WISH_APPEAL,
    WISH_SPECIAL,
    WISH_COUNT
};

/* the call-out, whether it is judged when the battle is won (else the moment it's done), and its pay: 0 fans,
 * 1 fans and half a Star Power, 2 fans and a whole one (coins in its place before Mario has any Star Power) */
static const struct {
    const char* words;
    int atWin;
    int tier;
} kWish[WISH_COUNT] = {
    {"A Superguard!", 0, 2},
    {"Something Stylish!", 0, 1},
    {"Win it with no items!", 1, 1},
    {"Let's see your partner fight!", 0, 0},
    {"Win it without a scratch!", 1, 2},
    {"Win it in three turns!", 1, 1},
    {"Appeal to us!", 0, 0},
    {"A Special move!", 0, 1},
};

#define WISH_ONE_IN 6         /* one battle in six */
#define WISH_SAY_FRAMES 240u  /* the call-out up for four seconds; its line stays small after */
#define WISH_DONE_FRAMES 240u

static struct {
    int decided;  /* this battle had its roll */
    int wish;     /* -1 none */
    int turn;     /* the turn it was called on */
    BattleActRecord at; /* the record then */
    unsigned calledAt;
    int superguard; /* a Superguard since */
    int stylishWas;
    int lastTurn;
    int inBattle;
    const char* said; /* the last outcome's words (English), and when */
    int saidPay;
    unsigned saidAt;
} sCrowd;

static void crowdReset(void) {
    sCrowd.decided = 0;
    sCrowd.wish = -1;
    sCrowd.said = NULL;
    sCrowd.lastTurn = 0;
}

static unsigned sRng;
static unsigned rng(void) { /* (the port's own numbers: the game's random numbers are left as they were) */
    if (sRng == 0) {
        sRng = VIGetRetraceCount() * 2654435761u + 1u;
    }
    sRng ^= sRng << 13;
    sRng ^= sRng >> 17;
    sRng ^= sRng << 5;
    return sRng;
}

static int crowdOn(void) {
    return setting("audience_requests") != 0;
}

/* this battle can have a request: the crowd's there, and no mode, lecture or run of its own */
static int crowdAllowed(void) {
    BattleWork* wp = _battleWorkPointer;
    if (!ownBattle() || BattleAudienceBaseGetPtr() == NULL || BattleAudience_GetAudienceNum() <= 0) {
        return 0;
    }
#ifdef TTYD_BACKEND_AURORA
    if (portModeLeaveName() != NULL || portRogueNoRetry() || portPit1000NoRetry()) {
        return 0;
    }
#endif
    return !(wp->flags & (BATTLE_FLAG_LECTURE_LOCK_ALL | BATTLE_FLAG_LECTURE_JUMP | BATTLE_FLAG_LECTURE_HAMMER |
                          BATTLE_FLAG_LECTURE_SPECIAL | BATTLE_FLAG_LECTURE_MENU | BATTLE_FLAG_LECTURE_STEP2));
}

static int wishFits(int w) {
    BattleWork* wp = _battleWorkPointer;
    PouchData* pouch = pouchGetPtr();
    switch (w) {
        case WISH_PARTNER:
            return BattleGetPartyPtr(wp) != NULL;
        case WISH_SPECIAL:
            return pouch != NULL && pouch->starPowersObtained != 0 && pouch->currentSP >= 100;
        case WISH_APPEAL:
            return pouch != NULL && pouch->maximumSP > 0;
        default:
            return 1;
    }
}

/* the pay: fans for every wish; Star Power (or coins) by its tier. Returns the coins (paid by the caller) */
static int pay(int w, int* coinsOut) {
    PouchData* pouch = pouchGetPtr();
    const int tier = kWish[w].tier;
    BattleAudience* aud = BattleAudienceBaseGetPtr();
    int coins = 0;
    if (aud != NULL) {
        BattleAudienceAddTargetNum(0.1f * (tier + 1) * aud->audienceDeltaMultiplier, 0.0f); /* new fans */
        BattleAudienceSoundCheer(180, 120);
        BattleAudienceSoundClap(180, 120);
    }
    if (tier > 0) {
        if (pouch != NULL && pouch->maximumSP > 0) {
            pouchAddAP(tier * 50);
            BattleStatusWindowAPRecoveryOn();
        } else {
            coins = tier * 5;
        }
    }
    *coinsOut = coins;
    return tier;
}

static void outcome(int w, int granted, int coins) {
    sCrowd.said = kWish[w].words;
    sCrowd.saidPay = granted ? (coins > 0 ? -coins : kWish[w].tier) : -1000;
    sCrowd.saidAt = VIGetRetraceCount();
    printf("[crowd] %s: %s (tier %d, %d coins)\n", granted ? "granted" : "missed", kWish[w].words, kWish[w].tier,
           coins);
    fflush(stdout);
    if (granted) {
        portDiscoverUsed("audience_requests");
    }
}

static void grantNow(int w) {
    int coins = 0;
    pay(w, &coins);
    if (coins > 0) {
        pouchAddCoin(coins);
    }
    outcome(w, 1, coins);
    sCrowd.wish = -1;
}

void portAudienceRequestSuperguard(void) {
    if (sCrowd.wish == WISH_SUPERGUARD) {
        sCrowd.superguard = 1;
    }
}

int portAudienceRequestBattleWon(void) {
    BattleWork* wp = _battleWorkPointer;
    const BattleActRecord* r;
    int kept = 0, coins = 0;
    const int w = sCrowd.wish;
    if (w < 0 || wp == NULL || !crowdOn()) {
        return 0;
    }
    sCrowd.wish = -1;
    if (!kWish[w].atWin) {
        outcome(w, 0, 0); /* (asked for a deed it never saw) */
        return 0;
    }
    r = &wp->actRecord;
    switch (w) {
        case WISH_NO_ITEMS:
            kept = r->marioAttackItems + r->marioSupportItems + r->partnerAttackItems + r->partnerSupportItems ==
                   sCrowd.at.marioAttackItems + sCrowd.at.marioSupportItems + sCrowd.at.partnerAttackItems +
                       sCrowd.at.partnerSupportItems;
            break;
        case WISH_NO_HITS:
            kept = r->marioHitsTaken + r->partnerHitsTaken == sCrowd.at.marioHitsTaken + sCrowd.at.partnerHitsTaken;
            break;
        case WISH_QUICK:
            kept = wp->turnCount <= sCrowd.turn + 2; /* (the turn it was called on, and two more) */
            break;
    }
    if (kept) {
        pay(w, &coins);
    }
    outcome(w, kept, coins);
    return coins;
}

/* a deed done since the call (the act record's counts, the crowd's own flags) */
static int deedDone(int w) {
    BattleWork* wp = _battleWorkPointer;
    BattleAudience* aud = BattleAudienceBaseGetPtr();
    const BattleActRecord* r = &wp->actRecord;
    switch (w) {
        case WISH_SUPERGUARD:
            return sCrowd.superguard;
        case WISH_STYLISH: {
            const int now = aud != NULL && (aud->flags & AUDIENCE_FLAG_STYLISH_GOOD) != 0;
            const int rose = now && !sCrowd.stylishWas;
            sCrowd.stylishWas = now;
            return rose;
        }
        case WISH_PARTNER:
            return r->partnerAttackMoves > sCrowd.at.partnerAttackMoves;
        case WISH_APPEAL:
            return r->marioAppeals + r->partnerAppeals > sCrowd.at.marioAppeals + sCrowd.at.partnerAppeals;
        case WISH_SPECIAL:
            return r->marioSpecialAttacks + r->marioSpecialSupports >
                   sCrowd.at.marioSpecialAttacks + sCrowd.at.marioSpecialSupports;
        default:
            return 0;
    }
}

/* the notice: the call-out (and its line while it waits), then what came of it */
static void crowdPost(void) {
    char text[256];
    const unsigned now = VIGetRetraceCount();
    if (!crowdOn() || gp == NULL || !gp->inBattle) {
        return;
    }
    if (sCrowd.said != NULL && now - sCrowd.saidAt < WISH_DONE_FRAMES) {
        if (sCrowd.saidPay == -1000) {
            snprintf(text, sizeof(text), portUiGameText("The crowd sighs: %s"), portUiGameText(sCrowd.said));
        } else if (sCrowd.saidPay < 0) {
            snprintf(text, sizeof(text), portUiGameText("Request granted! %d coins and new fans."), -sCrowd.saidPay);
        } else if (sCrowd.saidPay > 0) {
            snprintf(text, sizeof(text), "%s", portUiGameText("Request granted! Star Power and new fans."));
        } else {
            snprintf(text, sizeof(text), "%s", portUiGameText("Request granted! New fans."));
        }
        portUiPostNotice("crowd-request", PORT_UI_AT_TOP, 0, text);
        return;
    }
    if (sCrowd.wish >= 0 && now - sCrowd.calledAt < WISH_SAY_FRAMES) {
        snprintf(text, sizeof(text), portUiGameText("The crowd calls out: %s"), portUiGameText(kWish[sCrowd.wish].words));
        portUiPostNotice("crowd-request", PORT_UI_AT_TOP, PORT_UI_SOUND, text);
    }
}

static void crowdFrame(void) {
    BattleWork* wp = _battleWorkPointer;
    const int inBattle = gp != NULL && gp->inBattle && wp != NULL;
    if (!inBattle) {
        if (sCrowd.inBattle && sCrowd.wish >= 0) {
            outcome(sCrowd.wish, 0, 0); /* (fled, lost, or the battle ended without its win) */
        }
        sCrowd.inBattle = 0;
        sCrowd.decided = 0;
        sCrowd.wish = -1;
        return;
    }
    if (!sCrowd.inBattle || wp->turnCount < sCrowd.lastTurn) {
        /* a new battle, or this one again (Retry this battle) */
        sCrowd.inBattle = 1;
        sCrowd.decided = 0;
        sCrowd.wish = -1;
        sCrowd.said = NULL;
    }
    sCrowd.lastTurn = wp->turnCount;
    if (!crowdOn()) {
        return;
    }
    crowdPost();
    if (sCrowd.wish >= 0) {
        if (!kWish[sCrowd.wish].atWin && deedDone(sCrowd.wish)) {
            grantNow(sCrowd.wish);
        }
        return;
    }
    /* the roll, once a battle, as the first menu of a turn opens */
    if (sCrowd.decided || !(wp->flags & BATTLE_FLAG_COMMAND_INPUT) || wp->turnCount < 1) {
        return;
    }
    /* (a battle the crowd can't call in yet, its seats still filling: the next menus ask again, to turn 3) */
    if (!crowdAllowed()) {
        static const char* sWhy; /* (the log: each reason once in a row) */
        const char* why = !ownBattle() ? "not a battle of its own"
                          : BattleAudienceBaseGetPtr() == NULL || BattleAudience_GetAudienceNum() <= 0
                              ? "no crowd"
                              : "a mode, run or lecture";
        if (why != sWhy) {
            sWhy = why;
            printf("[crowd] no request yet (turn %d): %s\n", (int)wp->turnCount, why);
            fflush(stdout);
        }
        if (wp->turnCount >= 3) {
            sCrowd.decided = 1;
        }
        return;
    }
    sCrowd.decided = 1;
    portRuleTrace("audience_requests", 1, "a battle's roll for a request");
    {
        /* (tests: $TTYD_CROWD_REQUEST=<n> calls wish n in every battle that can have one, fitting or not) */
        const char* forced = getenv("TTYD_CROWD_REQUEST");
        const int force = forced != NULL && forced[0] >= '0' && forced[0] <= '9' ? atoi(forced) : -1;
        int fits[WISH_COUNT], n = 0, w;
        if (force >= 0 && force < WISH_COUNT) {
            fits[n++] = force;
            if (!wishFits(force)) {
                printf("[crowd] forced: %s (it doesn't fit this battle)\n", kWish[force].words);
            }
        } else if (rng() % WISH_ONE_IN == 0) {
            for (w = 0; w < WISH_COUNT; w++) {
                if (wishFits(w)) {
                    fits[n++] = w;
                }
            }
        }
        if (n == 0) {
            return;
        }
        w = fits[rng() % (unsigned)n];
        sCrowd.wish = w;
        sCrowd.turn = wp->turnCount;
        sCrowd.at = wp->actRecord;
        sCrowd.calledAt = VIGetRetraceCount();
        sCrowd.superguard = 0;
        sCrowd.stylishWas = BattleAudienceBaseGetPtr() != NULL &&
                            (BattleAudienceBaseGetPtr()->flags & AUDIENCE_FLAG_STYLISH_GOOD) != 0;
        BattleAudienceSoundCheer(120, 90);
        printf("[crowd] request: %s (turn %d)\n", kWish[w].words, (int)wp->turnCount);
        fflush(stdout);
    }
}

/* --- Easier First Strikes -------------------------------------------------------------------------------- */

#define FIRST_STRIKE_STEP 8.0f /* (a modest single step: the remake gives Piders and Arantulas 20) */

static int firstStrikeOn(void) {
    int* v = portSettingsDeclare("easy_first_strike", 0, 0, 1);
    return v != NULL && *v != 0 && !portConsoleAccurate();
}

float portEasyFirstStrikeReach(struct NpcEntry* npc, float r) {
    int on;
    if (npc == NULL || !(npc->flags & NPC_FLAG_ENEMY)) {
        return r;
    }
    on = firstStrikeOn();
    portRuleTrace("easy_first_strike", on, "a field hit's reach on an enemy: %.0f", on ? r + FIRST_STRIKE_STEP : r);
    return on ? r + FIRST_STRIKE_STEP : r;
}

float portEasyFirstStrikeStomp(void) {
    const int on = firstStrikeOn();
    portRuleTrace("easy_first_strike", on, "a stomp's reach across: %s", on ? "a step wider" : "as the game has it");
    return on ? FIRST_STRIKE_STEP : 0.0f;
}

/* --- Danger lines --------------------------------------------------------------------------------------- */

static int dangerOn(void) {
    int* v = portSettingsDeclare("danger_lines", 1, 0, 1);
    return v != NULL && *v != 0;
}

/* a badge worn that works in Danger or Peril, for Mario (partner 0) or the partner (1): in a battle the unit's own
   counts (a co-op player's own set, the port's badges), in the field the pouch's (those included) */
static int dangerBadgeWorn(int partner, int* danger, int* peril) {
    BattleWork* wp = gp != NULL && gp->inBattle ? _battleWorkPointer : NULL;
    *danger = 5;
    *peril = 1;
    if (wp != NULL) {
        BattleUnit* u = partner ? BattleGetPartyPtr(wp) : BattleGetMarioPtr(wp);
        if (u == NULL) {
            return 0;
        }
        if (u->kindParams != NULL) {
            *danger = u->kindParams->dangerHP;
            *peril = u->kindParams->perilHP;
        }
        return u->badgesEquipped.PowerRush || u->badgesEquipped.MegaRush || u->badgesEquipped.CloseCall ||
               u->badgesEquipped.LastStand;
    }
    if (partner) {
        return pouchEquipCheckBadge(ITEM_POWER_RUSH_P) || pouchEquipCheckBadge(ITEM_MEGA_RUSH_P) ||
               pouchEquipCheckBadge(ITEM_CLOSE_CALL_P) || pouchEquipCheckBadge(ITEM_LAST_STAND_P);
    }
    return pouchEquipCheckBadge(ITEM_POWER_RUSH) || pouchEquipCheckBadge(ITEM_MEGA_RUSH) ||
           pouchEquipCheckBadge(ITEM_CLOSE_CALL) || pouchEquipCheckBadge(ITEM_LAST_STAND);
}

void portDangerLinesDraw(int partner, float cx, float cy, int hp, int maxHp) {
    static int sSaid[2] = {-1, -1};
    int danger, peril, worn, on;
    float x0, w, top, f;
    if (maxHp <= 0) {
        return;
    }
    partner = partner != 0;
    worn = dangerBadgeWorn(partner, &danger, &peril);
    if (!worn) {
        sSaid[partner] = -1;
        return;
    }
    on = dangerOn();
    portRuleTrace("danger_lines", on, on ? "Danger and Peril marked on the HP banner" : "no danger lines");
    portDiscoverReady("danger_lines");
    if (!on || danger >= maxHp) {
        return;
    }
    if (sSaid[partner] != hp * 1000 + maxHp) {
        sSaid[partner] = hp * 1000 + maxHp;
        printf("[danger] %s %d/%d danger %d peril %d%s\n", partner ? "partner" : "mario", hp, maxHp, danger, peril,
               hp <= peril ? " (in Peril)" : hp <= danger ? " (in Danger)" : "");
        fflush(stdout);
    }
    /* along the foot of the game's red HP banner, inside it: a slim meter in the kit's shape (port/ui_kit.h
       portUiFlat, the game's window rounded), its zones as the badges read them, Peril's red from 0, Danger's
       yellow up to where Danger ends, the rest the banner's own deep red; where the HP stands a white tick, so it
       reads against the zones at a glance. Rounded ends, a dark rim as the HUD's own edges, nothing over the
       numbers above nor the partner's row below.
       (where the banner shows, measured on screen from (cx, cy): its pink from cx - 54 to cx + 86, its bottom edge
       at cy + 6) */
    x0 = cx - 34.0f;
    w = 112.0f;
    top = cy + 7.0f; /* (2 lower and 1 slimmer than at first: its top and the tick met the digits' foot and the
                        slash; the digits stay the game's white, the meter alone tells the zone) */
    {
        const float h = 4.0f, r = h * 0.5f;
        const float xd = x0 + w * (float)danger / (float)maxHp;
        const float xp = x0 + w * (float)(peril > 0 && peril < danger ? peril : 0) / (float)maxHp;
        float hx;
        portUiFlat(x0 - 1.5f, top + 1.5f, w + 3.0f, h + 3.0f, 0x1A0A0AE0u, r + 1.5f); /* (the rim) */
        portUiFlat(x0, top, w, h, 0x8C1C24FFu, r);                                   /* safe: the banner's deep red */
        portUiFlat(x0, top, xd - x0 > h ? xd - x0 : h, h, 0xF8D030FFu, r);           /* Danger */
        if (xp > x0) {
            portUiFlat(x0, top, xp - x0 > h ? xp - x0 : h, h, 0xF03028FFu, r);       /* Peril */
        }
        f = (float)(hp < 0 ? 0 : hp > maxHp ? maxHp : hp) / (float)maxHp;
        hx = x0 + w * f;
        hx = hx < x0 + 1.5f ? x0 + 1.5f : hx > x0 + w - 1.5f ? x0 + w - 1.5f : hx;
        portUiFlat(hx - 2.5f, top + 2.0f, 5.0f, h + 4.0f, 0x1A0A0AFFu, 2.0f);        /* the HP's tick: its rim */
        portUiFlat(hx - 1.5f, top + 1.0f, 3.0f, h + 2.0f, 0xFFFFFFFFu, 1.5f);        /* and its white */
    }
}

/* --- Things to try, and the frame ------------------------------------------------------------------------ */

static void discoverFrame(void) {
    static unsigned sAt;
    const unsigned now = VIGetRetraceCount();
    if (now - sAt < 120u || gp == NULL) {
        return;
    }
    sAt = now;
    if (seqGetSeq() == SEQ_GAME) {
        portDiscoverReady("who_speaks"); /* (Who's speaking: once Mario is in the field, where people talk) */
        /* (Easier First Strikes: once Mario can swing the hammer at the enemies about him) */
        if (pouchGetPtr() != NULL && pouchGetPtr()->hammerLevel > 0) {
            portDiscoverReady("easy_first_strike");
        }
    }
    /* (ready in a battle: each one is about battles) */
    if (gp->inBattle) {
        portDiscoverReady("status_odds");
        portDiscoverReady("damage_preview");
        portDiscoverReady("calm_camera");
        portDiscoverReady("audience_requests");
        portDiscoverReady("smart_foes"); /* (Smarter enemies: port/smart_foes.h) */
        if (retryReadyToTry()) {
            portDiscoverReady("battle_retry");
        }
    }
}

void portBattleAidsFrame(void) {
    portBattleBadgesFrame();
    previewFrame();
    crowdFrame();
    discoverFrame();
}
