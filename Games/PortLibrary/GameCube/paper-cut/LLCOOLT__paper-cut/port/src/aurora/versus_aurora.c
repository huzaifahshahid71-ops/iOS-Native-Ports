/* Versus battles (port/include/port/versus.h, docs/VERSUS.md): the set-up
 * kept between fights, the fight's own map and battle setup, and the hooks
 * that make the enemy side Luigi's: his units entered from his pouch, the
 * game's "Mario", "partner" and pouch his while his side acts, the second
 * controller read as the first then, and the defender's guards on every hit.
 *
 * The fight is on a map of its own in the stage's area (tou_m2 with tou_03's
 * files for the Glitz Pit, kStages, as the modes' maps: port/src/aurora/modes_aurora.c), whose
 * script starts the battle with an invisible stand-in NPC and, after it,
 * goes back to the room the fight was started in. Both sides' pouches are
 * made from the set-up and the file's own is put back afterwards.
 *
 * Every hook returns at once unless a versus fight is on (sState), so the
 * game's own battles, replays and online play are as they were. */
#include "port/hud.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/versus.h"
#include "port/moderun.h"
#include "port/platform.h"
#include "port/mod_host.h"
#include "port/modes.h"
#include "port/mods.h"
#include "port/hook_list.h"
#include "port/settings.h"
#include "port/pause_forms.h"
#include "battle/battle.h"
#include "battle/battle_ac.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_sub.h"
#include "battle/battle_pad.h"
#include "battle/battle_party.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_stage.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "data/mapdata.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_npc.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "system.h"
#include "unit/unit_mario.h"
#include "statuswindow.h"
#include "driver/dispdrv.h"
#include "driver/msgdrv.h"
#include "manager/fontmgr.h"
#include "win/win_main.h"
#include "port/luigi.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "port/text_scale.h"
#include "port/tr.h"
#include "port/labs.h"
#include "port/crowd.h"
#include "port/results.h"
#include "port/playbill.h"

#include <SDL3/SDL_timer.h>
#include <dolphin/pad.h>
#include <stdarg.h>
#include <stdio.h>

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture */
#include <stdlib.h>
#include <string.h>

extern BattleUnitSetup entryunit_mario; /* battle.c */
void npcSetupBattleInfo(NpcEntry* npc, NpcSetupBattleInfo* setup); /* npcdrv.c */

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* --- the set-up --- */

static PortVersusSetup sSetup;
static PortVersusSetup sFight; /* the fight's (the set-up as it was at its start; on the ladder, Luigi's side the rung's) */
static int sSetupRead;

void portVersusSetupDefaults(PortVersusSetup* s) {
    static const short kBadges[2][3] = {{ITEM_POWER_JUMP, ITEM_POWER_SMASH, ITEM_DEFEND_PLUS},
                                        {ITEM_MULTIBOUNCE, ITEM_QUAKE_HAMMER, ITEM_DAMAGE_DODGE}};
    static const int kPartners[2][3] = {{PARTNER_GOOMBELLA, PARTNER_KOOPS, PARTNER_FLURRIE},
                                        {PARTNER_YOSHI, PARTNER_VIVIAN, PARTNER_BOBBERY}};
    int i, k;
    memset(s, 0, sizeof(*s));
    for (i = 0; i < 2; i++) {
        PortVersusSide* d = &s->side[i];
        d->level = 10;
        d->hpUps = 3;
        d->fpUps = 3;
        d->bpUps = 3;
        d->gear = 2;
        d->partnerRank = 1;
        for (k = 0; k < PORT_VERSUS_PARTNERS; k++) {
            d->partners[k] = kPartners[i][k];
        }
        for (k = 0; k < 3; k++) {
            d->badges[k] = kBadges[i][k];
        }
        d->items[0] = ITEM_MUSHROOM;
        d->items[1] = ITEM_MUSHROOM;
        d->items[2] = ITEM_HONEY_SYRUP;
        d->items[3] = ITEM_FIRE_FLOWER;
        d->controller = PORT_VERSUS_LOCAL;
    }
    s->rules.stage = 0;
    s->rules.turnTimer = 0;
    s->rules.luckBadges = 0;
    s->rules.showstopperKo = 0;
    s->rules.format = PORT_VERSUS_FORMAT_ONE;
    s->rules.cards = 1;
    s->rules.underdog = 1;
    s->rules.crowd = 1;
    s->rules.entrants = 3;
}

static void setupPath(char* out, size_t size) {
    snprintf(out, size, "%s/versus.txt", portSettingsUserPath());
}

static void readList(const char* v, short* out, int max) {
    int n = 0;
    while (*v != '\0' && n < max) {
        out[n++] = (short)atoi(v);
        while (*v != '\0' && *v != ',') {
            v++;
        }
        if (*v == ',') {
            v++;
        }
    }
}

/* one line of versus.txt ("key=value") into sSetup */
static void parseLine(char* line) {
    char* eq = strchr(line, '=');
    PortVersusSide* d;
    int side;
    if (eq == NULL) {
        return;
    }
    *eq++ = '\0';
    line[strcspn(line, "\r\n")] = '\0';
    eq[strcspn(eq, "\r\n")] = '\0';
    if (strcmp(line, "stage") == 0) {
        sSetup.rules.stage = atoi(eq);
    } else if (strcmp(line, "timer") == 0) {
        sSetup.rules.turnTimer = atoi(eq);
    } else if (strcmp(line, "luck") == 0) {
        sSetup.rules.luckBadges = atoi(eq) != 0;
    } else if (strcmp(line, "showko") == 0) {
        sSetup.rules.showstopperKo = atoi(eq) != 0;
    } else if (strcmp(line, "format") == 0) {
        sSetup.rules.format = atoi(eq);
    } else if (strcmp(line, "cards") == 0) {
        sSetup.rules.cards = atoi(eq) != 0;
    } else if (strcmp(line, "underdog") == 0) {
        sSetup.rules.underdog = atoi(eq) != 0;
    } else if (strcmp(line, "crowd") == 0) {
        sSetup.rules.crowd = atoi(eq) != 0;
    } else if (strcmp(line, "entrants") == 0) {
        sSetup.rules.entrants = atoi(eq);
    } else if (strncmp(line, "name", 4) == 0 && line[4] >= '0' && line[4] < '0' + PORT_VERSUS_ENTRANTS &&
               line[5] == '\0') {
        /* (printable ASCII only: the pause page's letters, which the game's font draws as they are) */
        char* n = sSetup.rules.names[line[4] - '0'];
        int k = 0;
        for (; *eq != '\0' && k < PORT_VERSUS_NAME - 1; eq++) {
            if (*eq >= 0x20 && *eq < 0x7F && *eq != '<' && *eq != '>') {
                n[k++] = *eq;
            }
        }
        n[k] = '\0';
    }
    if (line[0] != 's' || (line[1] != '0' && line[1] != '1') || line[2] != '.') {
        return;
    }
    side = line[1] - '0';
    d = &sSetup.side[side];
    if (strcmp(line + 3, "cpu") == 0) {
        /* 0 a player; 1, 2, 3 the computer, easy, normal, hard */
        const int v = atoi(eq);
        d->controller = v > 0 ? PORT_VERSUS_COMPUTER : PORT_VERSUS_LOCAL;
        d->skill = v > 0 ? v - 1 : PORT_VERSUS_NORMAL;
    } else if (strcmp(line + 3, "level") == 0) {
        d->level = atoi(eq);
    } else if (strcmp(line + 3, "ups") == 0) {
        sscanf(eq, "%d,%d,%d", &d->hpUps, &d->fpUps, &d->bpUps);
    } else if (strcmp(line + 3, "gear") == 0) {
        d->gear = atoi(eq);
    } else if (strcmp(line + 3, "rank") == 0) {
        d->partnerRank = atoi(eq);
    } else if (strcmp(line + 3, "partners") == 0) {
        short p[PORT_VERSUS_PARTNERS] = {0};
        int k;
        readList(eq, p, PORT_VERSUS_PARTNERS);
        for (k = 0; k < PORT_VERSUS_PARTNERS; k++) {
            d->partners[k] = p[k];
        }
    } else if (strcmp(line + 3, "badges") == 0) {
        memset(d->badges, 0, sizeof(d->badges));
        readList(eq, d->badges, PORT_VERSUS_BADGES);
    } else if (strcmp(line + 3, "items") == 0) {
        memset(d->items, 0, sizeof(d->items));
        readList(eq, d->items, PORT_VERSUS_ITEMS);
    }
}

/* whatever the text says, a set-up the page can show */
static void clampSetup(void) {
    int side;
    for (side = 0; side < 2; side++) {
        PortVersusSide* d = &sSetup.side[side];
        int k;
        d->level = d->level < 1 ? 1 : d->level > 30 ? 30 : d->level;
        d->gear = d->gear < 1 ? 1 : d->gear > 3 ? 3 : d->gear;
        d->partnerRank = d->partnerRank < 0 ? 0 : d->partnerRank > 2 ? 2 : d->partnerRank;
        /* (each alone first: three large ones from a crafted text would overflow the sum) */
        if (d->hpUps < 0 || d->fpUps < 0 || d->bpUps < 0 || d->hpUps > 29 || d->fpUps > 29 || d->bpUps > 29 ||
            d->hpUps + d->fpUps + d->bpUps > d->level - 1) {
            d->hpUps = d->level - 1;
            d->fpUps = d->bpUps = 0;
        }
        for (k = 0; k < PORT_VERSUS_PARTNERS; k++) {
            if (d->partners[k] < 0 || d->partners[k] > PARTNER_MSMOWZ) {
                d->partners[k] = 0;
            }
        }
        for (k = 0; k < PORT_VERSUS_BADGES; k++) {
            if (d->badges[k] != 0 && (d->badges[k] < ITEM_POWER_JUMP || d->badges[k] >= BADGE_MAX)) {
                d->badges[k] = 0;
            }
        }
        for (k = 0; k < PORT_VERSUS_ITEMS; k++) {
            if (d->items[k] != 0 && !portVersusItemAllowed(d->items[k])) {
                d->items[k] = 0;
            }
        }
        if (side == 0 || d->controller != PORT_VERSUS_COMPUTER) {
            d->controller = PORT_VERSUS_LOCAL; /* (the computer plays Luigi's side only) */
        }
        d->skill = d->skill < PORT_VERSUS_EASY ? PORT_VERSUS_EASY : d->skill > PORT_VERSUS_HARD ? PORT_VERSUS_HARD : d->skill;
    }
    sSetup.rules.turnTimer = sSetup.rules.turnTimer < 0 ? 0 : sSetup.rules.turnTimer > 120 ? 120 : sSetup.rules.turnTimer;
    sSetup.rules.stage = sSetup.rules.stage < 0 || sSetup.rules.stage >= PORT_VERSUS_STAGES ? 0 : sSetup.rules.stage;
    if (sSetup.rules.format != PORT_VERSUS_FORMAT_BO3 && sSetup.rules.format != PORT_VERSUS_FORMAT_BO5 &&
        sSetup.rules.format != PORT_VERSUS_FORMAT_KING && sSetup.rules.format != PORT_VERSUS_FORMAT_ROBIN) {
        sSetup.rules.format = PORT_VERSUS_FORMAT_ONE;
    }
    sSetup.rules.entrants = sSetup.rules.entrants < 2                      ? 2
                            : sSetup.rules.entrants > PORT_VERSUS_ENTRANTS ? PORT_VERSUS_ENTRANTS
                                                                           : sSetup.rules.entrants;
}

static void readSetup(void) {
    char path[512], line[512];
    FILE* f;
    sSetupRead = 1;
    portVersusSetupDefaults(&sSetup);
    setupPath(path, sizeof(path));
    if ((f = portFopen(path, "r")) != NULL) {
        while (fgets(line, sizeof(line), f) != NULL) {
            parseLine(line);
        }
        fclose(f);
    }
    clampSetup();
}

/* an online session's set-up kept for the run, not this player's versus.txt */
static int sHeld;

PortVersusSetup* portVersusSetup(void) {
    if (!sSetupRead) {
        readSetup();
    }
    return &sSetup;
}

void portVersusSetupForSession(const char* text, unsigned len, int hold) {
    char line[512];
    unsigned at = 0;
    portVersusSetupDefaults(&sSetup);
    while (text != NULL && at < len) {
        unsigned n = 0;
        while (at < len && text[at] != '\n') {
            if (n + 1 < sizeof(line)) {
                line[n++] = text[at];
            }
            at++;
        }
        at++;
        line[n] = '\0';
        parseLine(line);
    }
    clampSetup();
    sSetupRead = 1;
    sHeld = hold;
}

/* text appended at out + *at (kept within size) */
static void put(char* out, unsigned size, unsigned* at, const char* fmt, ...) {
    va_list ap;
    int n;
    if (*at >= size) {
        return;
    }
    va_start(ap, fmt);
    n = vsnprintf(out + *at, size - *at, fmt, ap);
    va_end(ap);
    if (n > 0) {
        *at = *at + (unsigned)n < size ? *at + (unsigned)n : size - 1;
    }
}

static void putList(char* out, unsigned size, unsigned* at, const char* key, int side, const short* v, int n) {
    int k, first = 1;
    put(out, size, at, "s%d.%s=", side, key);
    for (k = 0; k < n; k++) {
        if (v[k] != 0) {
            put(out, size, at, first ? "%d" : ",%d", v[k]);
            first = 0;
        }
    }
    put(out, size, at, "\n");
}

int portVersusSetupText(char* out, unsigned size) {
    const PortVersusSetup* s = portVersusSetup();
    unsigned at = 0;
    int i;
    if (size == 0) {
        return 0;
    }
    out[0] = '\0';
    put(out, size, &at, "stage=%d\ntimer=%d\nluck=%d\nshowko=%d\n", s->rules.stage, s->rules.turnTimer,
        s->rules.luckBadges, s->rules.showstopperKo);
    /* the Showdown's, only when not the default (otherwise the text is as it was before the Showdown) */
    if (s->rules.format != PORT_VERSUS_FORMAT_ONE) {
        put(out, size, &at, "format=%d\n", s->rules.format);
    }
    if (!s->rules.cards || !s->rules.underdog || !s->rules.crowd) {
        put(out, size, &at, "cards=%d\nunderdog=%d\ncrowd=%d\n", s->rules.cards, s->rules.underdog, s->rules.crowd);
    }
    if (s->rules.entrants != 3) {
        put(out, size, &at, "entrants=%d\n", s->rules.entrants);
    }
    for (i = 0; i < PORT_VERSUS_ENTRANTS; i++) {
        if (s->rules.names[i][0] != '\0') {
            put(out, size, &at, "name%d=%s\n", i, s->rules.names[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        const PortVersusSide* d = &s->side[i];
        short p[PORT_VERSUS_PARTNERS];
        int k;
        put(out, size, &at, "s%d.level=%d\ns%d.ups=%d,%d,%d\ns%d.gear=%d\ns%d.rank=%d\ns%d.cpu=%d\n", i, d->level, i,
            d->hpUps, d->fpUps, d->bpUps, i, d->gear, i, d->partnerRank, i,
            d->controller == PORT_VERSUS_COMPUTER ? d->skill + 1 : 0);
        for (k = 0; k < PORT_VERSUS_PARTNERS; k++) {
            p[k] = (short)d->partners[k];
        }
        putList(out, size, &at, "partners", i, p, PORT_VERSUS_PARTNERS);
        putList(out, size, &at, "badges", i, d->badges, PORT_VERSUS_BADGES);
        putList(out, size, &at, "items", i, d->items, PORT_VERSUS_ITEMS);
    }
    return (int)at;
}

void portVersusSave(void) {
    char path[512], text[2048];
    FILE* f;
    const int n = portVersusSetupText(text, sizeof(text));
    if (sHeld) {
        return; /* an online session's set-up (the host's): this player's own file stays as it was */
    }
    setupPath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "w")) == NULL) {
        return;
    }
    fwrite(text, 1, (size_t)n, f);
    portFileWriteClose(f, path);
}

/* the luck badges, which leave a hit to chance: only with the rule on */
int portVersusBadgeFlagged(int item) {
    switch (item) {
        case ITEM_CLOSE_CALL:
        case ITEM_CLOSE_CALL_P:
        case ITEM_PRETTY_LUCKY:
        case ITEM_PRETTY_LUCKY_P:
        case ITEM_LUCKY_DAY:
        case ITEM_LUCKY_DAY_P:
        case ITEM_LUCKY_START:
        case ITEM_LUCKY_START_P:
            return 1;
    }
    return 0;
}

/* badges with nothing to do in a versus fight (the field's, the coins'),
 * and the unused one, aren't offered */
int portVersusBadgeAllowed(int item, const PortVersusRules* rules) {
    if (item < ITEM_POWER_JUMP || item >= BADGE_MAX) {
        return 0;
    }
    switch (item) {
        case ITEM_HEART_FINDER:
        case ITEM_FLOWER_FINDER:
        case ITEM_MONEY_MONEY:
        case ITEM_ITEM_HOG:
        case ITEM_PEEKABOO:
        case ITEM_CHILL_OUT:
        case ITEM_FIRST_ATTACK:
        case ITEM_BUMP_ATTACK:
        case ITEM_SLOW_GO:
        case ITEM_UNUSED_DEFEND_BADGE:
        case ITEM_UNUSED_DEFEND_BADGE_P:
            return 0;
    }
    if (portVersusBadgeFlagged(item) && (rules == NULL || !rules->luckBadges)) {
        return 0;
    }
    return itemDataTable[item].bp_cost >= 0;
}

/* The items a side can take: the battle items, not the ones that win or
 * end a fight by themselves (Fright Mask scares the other side off; Mystery
 * can be anything), nor a Life Shroom (no revival in a versus fight). */
int portVersusItemAllowed(int item) {
    switch (item) {
        case ITEM_THUNDER_BOLT:
        case ITEM_THUNDER_RAGE:
        case ITEM_SHOOTING_STAR:
        case ITEM_ICE_STORM:
        case ITEM_FIRE_FLOWER:
        case ITEM_EARTH_QUAKE:
        case ITEM_BOOS_SHEET:
        case ITEM_VOLT_SHROOM:
        case ITEM_REPEL_CAPE:
        case ITEM_RUIN_POWDER:
        case ITEM_SLEEPY_SHEEP:
        case ITEM_POW_BLOCK:
        case ITEM_STOPWATCH:
        case ITEM_DIZZY_DIAL:
        case ITEM_POWER_PUNCH:
        case ITEM_COURAGE_SHELL:
        case ITEM_HP_DRAIN_ITEM:
        case ITEM_MINI_MR_MINI:
        case ITEM_MR_SOFTENER:
        case ITEM_MUSHROOM:
        case ITEM_SUPER_SHROOM:
        case ITEM_ULTRA_SHROOM:
        case ITEM_DRIED_SHROOM:
        case ITEM_TASTY_TONIC:
        case ITEM_HONEY_SYRUP:
        case ITEM_MAPLE_SYRUP:
        case ITEM_JAMMIN_JELLY:
        case ITEM_SLOW_SHROOM:
        case ITEM_GRADUAL_SYRUP:
        case ITEM_POINT_SWAP:
        case ITEM_SPITE_POUCH:
        case ITEM_KOOPA_CURSE:
            return 1;
    }
    return 0;
}

int portVersusBp(const PortVersusSide* side) {
    return 3 + 3 * side->bpUps;
}

int portVersusMaxHp(const PortVersusSide* side) {
    return 10 + 5 * side->hpUps;
}

int portVersusMaxFp(const PortVersusSide* side) {
    return 5 + 5 * side->fpUps;
}

int portVersusBpUsed(const PortVersusSide* side) {
    int k, used = 0;
    for (k = 0; k < PORT_VERSUS_BADGES; k++) {
        if (side->badges[k] != 0) {
            used += itemDataTable[side->badges[k]].bp_cost;
        }
    }
    return used;
}

const char* portVersusCheck(const PortVersusSetup* s, int side) {
    const PortVersusSide* d = &s->side[side];
    int k, j;
    if (d->hpUps + d->fpUps + d->bpUps != d->level - 1) {
        return "Share out every level-up between HP, FP and BP.";
    }
    if (portVersusBpUsed(d) > portVersusBp(d)) {
        return "The badges need more BP than this side has.";
    }
    for (k = 0; k < PORT_VERSUS_BADGES; k++) {
        if (d->badges[k] != 0 && !portVersusBadgeAllowed(d->badges[k], &s->rules)) {
            return "A luck badge is on, and the rules don't allow them.";
        }
    }
    for (k = 0; k < PORT_VERSUS_PARTNERS; k++) {
        for (j = 0; j < PORT_VERSUS_PARTNERS && d->partners[k] != 0; j++) {
            if (s->side[!side].partners[j] == d->partners[k]) {
                return "A partner can fight on one side only.";
            }
        }
    }
    return NULL;
}

/* --- the fight's state --- */

enum { STATE_NONE, STATE_ASKED, STATE_GOING, STATE_FIGHT, STATE_OVER };

static int sState;
static int sAsked;          /* __atomic: the page asked for a start */
static int sAbort;          /* online: the host's fight not on after all, this game's on its way: ended (abortFrame) */
static int sSide;           /* the side acting (its units are "Mario" and "the partner"; its pouch is live) */
static int sLive;           /* whose pouch is the game's now */
static int sNoRedirect;     /* the HUD reads Mario's side whatever the side */
static PouchData sOther;    /* the pouch of the side that isn't live */
static PouchData sFilePouch; /* the file's own, put back afterwards */
static char sReturnMap[16];
static Vec sReturnPos;      /*   and where Mario stood in it */
static int sReturnPosAsked; /*   put back once he's free there again (the room's own entry put him at 0,0,0) */
static int sWinner = -1;   /* the last fight's: 0 Mario's side, 1 Luigi's */
static int sCmdFrames;      /* frames the command being chosen has taken (the turn timer: frames, the same in every game of an online session) */
static int sController[2];  /* who plays each side this fight (PORT_VERSUS_LOCAL, PORT_VERSUS_COMPUTER) */
static int sSkill;          /* the computer's skill this fight */

/* The file's saved words and flags as the fight left the field: the trip to the ring and the fight
 * are no part of the file's story, so whatever they changed is put back (online, a changed word
 * would have left the two fighters' progress unlike every other player's for good) */
static struct {
    s32 gsw0;
    u32 gswf[sizeof(((GlobalWork*)0)->gswf) / sizeof(u32)];
    u8 gsw[sizeof(((GlobalWork*)0)->gsw)];
} sFileWords;

static void fileWordsTake(void) {
    sFileWords.gsw0 = gp->gsw0;
    memcpy(sFileWords.gswf, gp->gswf, sizeof(sFileWords.gswf));
    memcpy(sFileWords.gsw, gp->gsw, sizeof(sFileWords.gsw));
}

/* what changed since fileWordsTake, put back and logged */
static void fileWordsBack(const char* when) {
    int i, words = 0, flags = 0;
    char list[160];
    size_t at = 0;
    list[0] = '\0';
    if (gp->gsw0 != sFileWords.gsw0) {
        at += (size_t)snprintf(list + at, sizeof(list) - at, " gsw0 %d", (int)gp->gsw0);
        gp->gsw0 = sFileWords.gsw0;
        words++;
    }
    for (i = 0; i < (int)sizeof(sFileWords.gsw); i++) {
        if (gp->gsw[i] != sFileWords.gsw[i]) {
            if (at < sizeof(list) - 24) {
                at += (size_t)snprintf(list + at, sizeof(list) - at, " gsw[%d] %d->%d", i, sFileWords.gsw[i], gp->gsw[i]);
            }
            gp->gsw[i] = sFileWords.gsw[i];
            words++;
        }
    }
    for (i = 0; i < (int)(sizeof(sFileWords.gswf) / sizeof(u32)); i++) {
        if (gp->gswf[i] != sFileWords.gswf[i]) {
            if (at < sizeof(list) - 32) {
                at += (size_t)snprintf(list + at, sizeof(list) - at, " gswf[%d] %08x->%08x", i,
                                       (unsigned)sFileWords.gswf[i], (unsigned)gp->gswf[i]);
            }
            gp->gswf[i] = sFileWords.gswf[i];
            flags++;
        }
    }
    if (words + flags > 0) {
        printf("[versus] %s: the file's own words back (%d words, %d flag groups):%s\n", when, words, flags, list);
        fflush(stdout);
    }
}

int portVersusOn(void) {
    return sState == STATE_GOING || sState == STATE_FIGHT;
}

/* (the ask counts from the moment it's made: frame hooks that run before versus's own, the Multiplayer page's
   party watch among them, saw nothing busy on the ask's frame and ended the party as its fight began) */
int portVersusBusy(void) {
    return sState != STATE_NONE || __atomic_load_n(&sAsked, __ATOMIC_SEQ_CST) != 0;
}

/* the battle's hooks act: a versus battle is running */
static int fight(void) {
    return sState == STATE_FIGHT && _battleWorkPointer != NULL;
}

int portVersusSide(void) {
    return fight() ? sSide : 0;
}

void portVersusSetController(int side, int controller) {
    if (side == 0 || side == 1) {
        sController[side] = controller;
    }
}

static int playerKind(const BattleUnit* u) {
    return u->currentKind == UNIT_MARIO || (u->currentKind >= TYPE_PARTNER_MIN && u->currentKind < TYPE_PARTNER_MAX);
}

int portVersusPlayerUnit(const void* unit) {
    const BattleUnit* u = (const BattleUnit*)unit;
    if (u == NULL) {
        return 0;
    }
    if (!fight()) {
        return u->alliance == 0;
    }
    return u->alliance == 0 || (u->alliance == 1 && playerKind(u));
}

static void livePouch(int side) {
    if (side != sLive) {
        PouchData* p = pouchGetPtr();
        PouchData t = *p;
        *p = sOther;
        sOther = t;
        sLive = side;
    }
}

/* the Showdown's (below): a side's turn over, the other's begun (the crowd meter); a side's pouch made */
static void crowdTurn(int from, int to);
static void showdownPouch(int side, PouchData* p);

/* a side's pouch, live or kept aside */
static PouchData* sidePouch(int side) {
    return side == sLive ? pouchGetPtr() : &sOther;
}

static void setSide(int side) {
    if (side != sSide && sState == STATE_FIGHT) {
        crowdTurn(sSide, side);
    }
    livePouch(side);
    if (side != sSide) {
        BattleWork* wp = _battleWorkPointer;
        int i;
        printf("[versus] %s's side acts; HP", side ? "Luigi" : "Mario");
        for (i = 0; wp != NULL && i < BATTLE_UNIT_MAX; i++) {
            const BattleUnit* u = BattleGetUnitPtr(wp, i);
            if (u != NULL && playerKind(u) && (u->alliance == 0 || u->alliance == 1)) {
                printf(" %c%d:%d/%d", u->alliance ? 'L' : 'M', (int)u->currentKind, (int)u->currentHp, (int)u->maxHp);
                if (u->stopTurns > 0) {
                    printf("(stop %d)", (int)u->stopTurns);
                }
            }
        }
        printf("\n");
        fflush(stdout);
    }
    sSide = side;
}

/* both players have a controller of their own (or the tests' second). Online (a shared battle in
 * sync what matters) always: each side's player is their own game's controller, in its place
 * (whatever is plugged in here: the other side's choices come from its own game) */
static int twoPads(void) {
    if (portStateSyncSharedBattle()) {
        return 1;
    }
    /* (port 1's input once it is Luigi's player's: the keyboard a seat swap took there, the tests' scripted one,
       a controller that joined or took the side on the set-up page; never one only for lying there, whose turns
       nobody would play: the one player plays both sides on their own then) */
    return portVersusSecondPad();
}

/* the computer plays the side */
static int computer(int side) {
    return sController[side] == PORT_VERSUS_COMPUTER;
}

/* --- the pouches --- */

/* the side's pouch, made in the game's from the file's (its colours, Yoshi's name) */
static void buildPouch(const PortVersusSide* d, int side) {
    PouchData* p = pouchGetPtr();
    int i, k;
    *p = sFilePouch;
    memset(p->heldItems, 0, sizeof(p->heldItems));
    memset(p->storedItems, 0, sizeof(p->storedItems));
    for (i = 0; i < MAX_BADGES; i++) {
        p->badges[i] = ITEM_NULL;
        p->equippedBadges[i] = ITEM_NULL;
    }
    for (i = 1; i <= PARTNER_MSMOWZ; i++) {
        p->partyData[i].flags &= ~(POUCH_PARTY_FLAG_JOINED | POUCH_PARTY_FLAG_AWAY);
        p->partyData[i].HPLevel = (s16)d->partnerRank;
        p->partyData[i].attackLevel = (s16)d->partnerRank;
        p->partyData[i].techLevel = (s16)d->partnerRank;
    }
    for (k = 0; k < PORT_VERSUS_PARTNERS; k++) {
        if (d->partners[k] > 0) {
            p->partyData[d->partners[k]].flags |= POUCH_PARTY_FLAG_JOINED;
        }
    }
    p->level = (s16)d->level;
    p->baseMaxHP = p->maximumHP = (s16)portVersusMaxHp(d);
    p->baseMaxFP = p->maximumFP = (s16)portVersusMaxFp(d);
    p->maximumBP = p->availableBP = (s16)portVersusBp(d);
    portModeLendGear(d->gear, d->gear); /* (with the key items the field recounts them from) */
    p->starPowersObtained = 0xFF;
    p->maximumSP = 800;
    p->currentSP = 0;
    if (getenv("TTYD_VERSUS_SP") != NULL) { /* (tests: each side's Star Power at the start, in units) */
        p->currentSP = (s16)(atoi(getenv("TTYD_VERSUS_SP")) * 100);
    }
    p->starPoints = 0;
    p->merleeCurseUsesRemaining = 0;
    p->turnsUntilMerleeActivation = 0;
    p->merleeNextCurseType = 0;
    for (k = 0; k < PORT_VERSUS_BADGES; k++) {
        if (d->badges[k] != 0) {
            pouchGetItem((ItemType)d->badges[k]);
        }
    }
    for (k = 0; k < PORT_VERSUS_BADGES; k++) {
        if (d->badges[k] != 0) {
            pouchEquipBadgeID(d->badges[k]);
        }
    }
    for (k = 0; k < PORT_VERSUS_ITEMS; k++) {
        if (d->items[k] != 0) {
            pouchGetItem((ItemType)d->items[k]);
        }
    }
    pouchReviseMarioParam();
    pouchRevisePartyParam();
    p->currentHP = p->maximumHP;
    p->currentFP = p->maximumFP;
    for (i = 1; i <= PARTNER_MSMOWZ; i++) {
        p->partyData[i].currentHP = p->partyData[i].maximumHP;
    }
    showdownPouch(side, p);
}

/* Both sides' pouches: Luigi's kept aside, Mario's the game's. */
static void buildPouches(void) {
    sFilePouch = *pouchGetPtr();
    buildPouch(&sFight.side[1], 1);
    sOther = *pouchGetPtr();
    buildPouch(&sFight.side[0], 0);
    sLive = 0;
    sSide = 0;
}

static void restorePouch(void) {
    if (sState == STATE_FIGHT || sState == STATE_OVER) {
        livePouch(0);
        *pouchGetPtr() = sFilePouch;
        portStatusWinSnap(); /* (the file's pouch shown as it is, never counted down from the mode's and blinked) */
        printf("[versus] the file's own pouch back (level %d, coins %d)\n", sFilePouch.level, sFilePouch.coins);
        fflush(stdout);
    }
}

static int firstPartner(int side) {
    int k;
    for (k = 0; k < PORT_VERSUS_PARTNERS; k++) {
        if (sFight.side[side].partners[k] > 0) {
            return sFight.side[side].partners[k];
        }
    }
    return 0;
}

/* --- the ladder --- */

/* The endless ladder: Mario's side as set up against a computer Luigi, fight
 * after fight in the same ring until Mario falls; each rung's Luigi a level
 * higher, stronger in gear, partners, badges and items, and harder to play
 * against. Each rung's side is made from its number alone (random numbers
 * from it), so it is the same every time and in every game of an online
 * session. The most rungs won is kept in <user>/versus_ladder.txt. */
static int sLadder;          /* the rung being fought (0: no ladder) */
static int sLadderLast = -1; /* the last ladder's rungs won (-1: none yet) */
static int sLadderBest = -1; /* the most rungs won (-1: not read yet) */

static unsigned sLadderRng;

static unsigned ladderNext(void) {
    sLadderRng ^= sLadderRng << 13;
    sLadderRng ^= sLadderRng >> 17;
    sLadderRng ^= sLadderRng << 5;
    return sLadderRng;
}

static int ladderPick(int n) {
    return n > 0 ? (int)(ladderNext() % (unsigned)n) : 0;
}

static void ladderPath(char* out, size_t size) {
    snprintf(out, size, "%s/versus_ladder.txt", portSettingsUserPath());
}

static void ladderReadBest(void) {
    char path[512];
    FILE* f;
    if (sLadderBest >= 0) {
        return;
    }
    sLadderBest = 0;
    ladderPath(path, sizeof(path));
    if ((f = portFopen(path, "r")) != NULL) {
        if (fscanf(f, "best=%d", &sLadderBest) != 1 || sLadderBest < 0) {
            sLadderBest = 0;
        }
        fclose(f);
    }
}

/* a rung won: the best kept */
static void ladderRecord(int won) {
    char path[512];
    FILE* f;
    ladderReadBest();
    if (won <= sLadderBest) {
        return;
    }
    sLadderBest = won;
    ladderPath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "w")) != NULL) {
        fprintf(f, "best=%d\n", sLadderBest);
        portFileWriteClose(f, path);
    }
}

/* Luigi's side for a rung, against Mario's side as set up now */
static void ladderSide(int rung, PortVersusSide* d) {
    static const short kBadges[] = {
        ITEM_POWER_JUMP,   ITEM_POWER_SMASH,  ITEM_MULTIBOUNCE, ITEM_QUAKE_HAMMER, ITEM_DEFEND_PLUS,
        ITEM_POWER_PLUS,   ITEM_DAMAGE_DODGE, ITEM_HP_PLUS,     ITEM_FP_PLUS,      ITEM_POWER_BOUNCE,
        ITEM_FIRE_DRIVE,   ITEM_ICE_SMASH,    ITEM_HEAD_RATTLE, ITEM_PIERCING_BLOW, ITEM_TORNADO_JUMP,
        ITEM_SLEEPY_STOMP, ITEM_SOFT_STOMP,   ITEM_HAMMER_THROW, ITEM_MEGA_JUMP,   ITEM_MEGA_SMASH,
        ITEM_POWER_PLUS_P, ITEM_DEFEND_PLUS_P, ITEM_DAMAGE_DODGE_P, ITEM_HP_PLUS_P, ITEM_FP_PLUS,
    };
    static const short kItems[] = {
        ITEM_MUSHROOM,     ITEM_HONEY_SYRUP,  ITEM_FIRE_FLOWER, ITEM_SUPER_SHROOM, ITEM_THUNDER_RAGE,
        ITEM_ICE_STORM,    ITEM_MAPLE_SYRUP,  ITEM_POW_BLOCK,   ITEM_ULTRA_SHROOM, ITEM_EARTH_QUAKE,
    };
    const PortVersusSide* mario = &portVersusSetup()->side[0];
    int k, n, tries, free[PARTNER_MSMOWZ], frees = 0;
    sLadderRng = 0x9E3779B9u * (unsigned)rung ^ 0x7F4A7C15u;
    if (sLadderRng == 0) {
        sLadderRng = 1;
    }
    ladderNext();
    memset(d, 0, sizeof(*d));
    d->level = mario->level - 3 + rung;
    d->level = d->level < 1 ? 1 : d->level > 30 ? 30 : d->level;
    for (k = 0; k < d->level - 1; k++) {
        const int r = ladderPick(4); /* half to HP, a quarter each to FP and BP */
        if (r < 2) {
            d->hpUps++;
        } else if (r == 2) {
            d->fpUps++;
        } else {
            d->bpUps++;
        }
    }
    d->gear = d->level < 8 ? 1 : d->level < 18 ? 2 : 3;
    d->partnerRank = d->level < 10 && rung < 4 ? 0 : d->level < 20 && rung < 8 ? 1 : 2;
    /* three partners Mario's side hasn't */
    for (k = 1; k <= PARTNER_MSMOWZ; k++) {
        int j, taken = 0;
        for (j = 0; j < PORT_VERSUS_PARTNERS; j++) {
            taken |= mario->partners[j] == k;
        }
        if (!taken) {
            free[frees++] = k;
        }
    }
    for (k = 0; k < PORT_VERSUS_PARTNERS && frees > 0; k++) {
        const int at = ladderPick(frees);
        d->partners[k] = free[at];
        free[at] = free[--frees];
    }
    /* badges as the BP allow (a few tries at the pool) */
    n = 0;
    for (tries = 0; tries < 40 && n < PORT_VERSUS_BADGES; tries++) {
        const short b = kBadges[ladderPick((int)(sizeof(kBadges) / sizeof(kBadges[0])))];
        if (!portVersusBadgeAllowed(b, NULL) || itemDataTable[b].bp_cost <= 0 ||
            portVersusBpUsed(d) + itemDataTable[b].bp_cost > portVersusBp(d)) {
            continue;
        }
        d->badges[n++] = b;
    }
    /* two items, one more each two rungs, up to six; the strongest from the fifth rung */
    n = 2 + rung / 2;
    n = n > PORT_VERSUS_ITEMS ? PORT_VERSUS_ITEMS : n;
    for (k = 0; k < n; k++) {
        const int pool = rung < 5 ? 8 : (int)(sizeof(kItems) / sizeof(kItems[0]));
        d->items[k] = kItems[ladderPick(pool)];
    }
    d->controller = PORT_VERSUS_COMPUTER;
    d->skill = rung <= 2 ? PORT_VERSUS_EASY : rung <= 5 ? PORT_VERSUS_NORMAL : PORT_VERSUS_HARD;
}

/* --- the Glitz Pit Showdown (Lab "versus_sets") ---
 *
 * A best-of set between the two sides, or a night of bouts for 2 to 4 players passing the two controllers:
 * winner stays on (three straight wins take the belt) or a round robin (every pair once, the most wins take it,
 * the crowd breaking a tie). Bout after bout in the rings, as the ladder's rungs: each bout a map change to the next
 * ring, each side fresh from the set-up, with Grubba's card for both sides and, in a set, the underdog's cheer.
 * The crowd meter runs through every bout: Star Power the audience gives a side fills it, a turn that gives
 * nothing drains it; full, the side gets a Star Power unit and the crowd cheers; empty, the crowd turns away and
 * the other side gets half a unit.
 *
 * Everything here comes from the set-up (the host's online) and the bouts' results, never a clock or one game's
 * input, so the games of an online session count the same set. Nights are for one screen. */

#define CROWD_START 50
#define CROWD_FULL 100
#define CROWD_DULL 8     /* a turn the audience gave nothing for */
#define KING_STREAK 3    /* straight wins that take the belt */
#define NIGHT_MAX 15     /* a winner-stays-on night's bouts at most: then the most wins */

static struct {
    int running, done;
    int format;
    int bout;              /* the bout now, 1.. */
    int sideWins[2];       /* a set's */
    int seat[2];           /* a night's: the entrant on each side (-1: a set) */
    int wins[PORT_VERSUS_ENTRANTS], crowdTotal[PORT_VERSUS_ENTRANTS];
    int queue[PORT_VERSUS_ENTRANTS], queued; /* winner stays on: the challengers waiting */
    int holder, streak;    /* winner stays on: the one holding the ring, their straight wins */
    int pair;              /* round robin: the pair now */
    int card, lastCard;
    int underdog;          /* the side the crowd is behind this bout (-1 none) */
    int champion;          /* when done: a set's side, a night's entrant */
    int stage;             /* this bout's ring */
    unsigned seed;         /* the set-up text's, for the cards */
    /* each bout so far (the results card's splits): its winner's side, its card, who fought on each side */
    signed char boutWinner[NIGHT_MAX], boutCard[NIGHT_MAX], boutSeat[NIGHT_MAX][2];
} sShow;
static int sCardWait; /* the results card up: 1 between bouts, 2 at the end (evt_versus_battle_end waits) */
static int sCrowd[2] = {CROWD_START, CROWD_START};
static int sCrowdSp[2]; /* each side's Star Power as its turn began */

/* round robin's order: each plays Mario's side and Luigi's as evenly as can be, nobody twice in a row where it
   can be helped (2 players: each side once) */
static const signed char kRobin[5][6][2] = {
    {{0}},
    {{0}},
    {{0, 1}, {1, 0}},
    {{0, 1}, {2, 0}, {1, 2}},
    {{0, 1}, {2, 3}, {0, 2}, {1, 3}, {3, 0}, {1, 2}},
};
static const int kRobinCount[5] = {0, 0, 2, 3, 6};

int portVersusShowdownOn(void) {
    return portLabOn("versus_sets");
}

int portVersusShowdownRunning(void) {
    return sShow.running;
}

static int nightFormat(int format) {
    return format == PORT_VERSUS_FORMAT_KING || format == PORT_VERSUS_FORMAT_ROBIN;
}

static int setFormat(int format) {
    return format == PORT_VERSUS_FORMAT_BO3 || format == PORT_VERSUS_FORMAT_BO5;
}

const char* portVersusCardName(int card) {
    static const char* const kNames[PORT_VERSUS_CARDS] = {
        "Plain match", "No items", "Badges off", "Partners sit out", "Boots and hammer only", "Danger!",
        "Crowd-pleaser", "Sudden death",
    };
    return card >= 0 && card < PORT_VERSUS_CARDS ? kNames[card] : "";
}

const char* portVersusCardNote(int card) {
    static const char* const kNotes[PORT_VERSUS_CARDS] = {
        "No card this bout: the set-up as it is.",
        "Both bags are empty this bout.",
        "No badges on either side this bout.",
        "Mario and Luigi fight alone this bout.",
        "Both sides with the plain boots and hammer this bout.",
        "Both sides start with a third of their HP.",
        "Both sides start with three units of Star Power.",
        "1 HP each: the first clean hit wins. Guard well!",
    };
    return card >= 0 && card < PORT_VERSUS_CARDS ? kNotes[card] : "";
}

const char* portVersusFormatName(int format) {
    switch (format) {
        case PORT_VERSUS_FORMAT_BO3: return "Best of 3";
        case PORT_VERSUS_FORMAT_BO5: return "Best of 5";
        case PORT_VERSUS_FORMAT_KING: return "Winner stays on";
        case PORT_VERSUS_FORMAT_ROBIN: return "Round robin";
        default: return "One fight";
    }
}

void portVersusEntrantName(int entrant, char* out, unsigned size, int game) {
    const PortVersusSetup* s = portVersusSetup();
    if (size == 0) {
        return;
    }
    if (entrant >= 0 && entrant < PORT_VERSUS_ENTRANTS && s->rules.names[entrant][0] != '\0') {
        snprintf(out, size, "%s", s->rules.names[entrant]);
    } else {
        snprintf(out, size, game ? portTrGame("Player %d") : portTr("Player %d"), entrant + 1);
    }
}

void portVersusShowdownInfo(PortVersusShowdownInfo* out) {
    int i;
    memset(out, 0, sizeof(*out));
    out->running = sShow.running;
    out->done = sShow.done;
    out->format = sShow.format;
    out->bout = sShow.bout;
    out->card = sShow.card;
    out->champion = sShow.done ? sShow.champion : -1;
    for (i = 0; i < 2; i++) {
        out->sideWins[i] = sShow.sideWins[i];
        out->seat[i] = sShow.seat[i];
        out->crowdNow[i] = sCrowd[i];
    }
    for (i = 0; i < PORT_VERSUS_ENTRANTS; i++) {
        out->wins[i] = sShow.wins[i];
        out->crowd[i] = sShow.crowdTotal[i];
    }
}

/* --- the record --- */

static PortVersusRecord sRecord;
static int sRecordRead;

static void recordPath(char* out, size_t size) {
    snprintf(out, size, "%s/versus_record.txt", portSettingsUserPath());
}

static void recordRead(void) {
    char path[512], line[128];
    FILE* f;
    if (sRecordRead) {
        return;
    }
    sRecordRead = 1;
    memset(&sRecord, 0, sizeof(sRecord));
    recordPath(path, sizeof(path));
    if ((f = portFopen(path, "r")) == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (sscanf(line, "sets=%d,%d", &sRecord.sets[0], &sRecord.sets[1]) == 2 ||
            sscanf(line, "bouts=%d,%d", &sRecord.bouts[0], &sRecord.bouts[1]) == 2 ||
            sscanf(line, "run=%d,%d,%d", &sRecord.run, &sRecord.runSide, &sRecord.bestRun) == 3 ||
            sscanf(line, "nights=%d", &sRecord.nights) == 1) {
            continue;
        }
        if (strncmp(line, "champion=", 9) == 0) {
            snprintf(sRecord.lastChampion, sizeof(sRecord.lastChampion), "%s", line + 9);
        }
    }
    fclose(f);
}

static void recordWrite(void) {
    char path[512];
    FILE* f;
    if (portReplayActive()) {
        return;
    }
    recordPath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "w")) == NULL) {
        return;
    }
    fprintf(f, "sets=%d,%d\nbouts=%d,%d\nrun=%d,%d,%d\nnights=%d\nchampion=%s\n", sRecord.sets[0], sRecord.sets[1],
            sRecord.bouts[0], sRecord.bouts[1], sRecord.run, sRecord.runSide, sRecord.bestRun, sRecord.nights,
            sRecord.lastChampion);
    portFileWriteClose(f, path);
}

void portVersusRecordGet(PortVersusRecord* out) {
    recordRead();
    *out = sRecord;
}

void portVersusSwapSides(void) {
    PortVersusSetup* s = portVersusSetup();
    PortVersusSide t = s->side[0];
    int k;
    s->side[0] = s->side[1];
    s->side[1] = t;
    /* (who plays a side stays with the side: Mario's is always a player, Luigi's may be the computer) */
    k = s->side[0].controller;
    s->side[0].controller = s->side[1].controller;
    s->side[1].controller = k;
    k = s->side[0].skill;
    s->side[0].skill = s->side[1].skill;
    s->side[1].skill = k;
    portVersusSave();
    printf("[versus] showdown: the sides' loadouts swapped\n");
    fflush(stdout);
}

/* --- the bouts --- */

static unsigned showMix(unsigned x) {
    x ^= x >> 16;
    x *= 0x7FEB352Du;
    x ^= x >> 15;
    x *= 0x846CA68Bu;
    x ^= x >> 16;
    return x;
}

/* the bout's card: none one time in three, else one of the seven, never the last bout's again */
static int drawCard(void) {
    unsigned r;
    int c;
    if (!sFight.rules.cards) {
        return PORT_VERSUS_CARD_NONE;
    }
    if (getenv("TTYD_VERSUS_CARD") != NULL) { /* (tests: every bout this card) */
        c = atoi(getenv("TTYD_VERSUS_CARD"));
        return c >= 0 && c < PORT_VERSUS_CARDS ? c : PORT_VERSUS_CARD_NONE;
    }
    r = showMix(sShow.seed ^ (unsigned)sShow.bout * 0x9E3779B1u);
    if (r % 3u == 0) {
        return PORT_VERSUS_CARD_NONE;
    }
    c = 1 + (int)((r >> 8) % (unsigned)(PORT_VERSUS_CARDS - 1));
    if (c == sShow.lastCard) {
        c = c % (PORT_VERSUS_CARDS - 1) + 1;
    }
    return c;
}

static void showdownStop(const char* why) {
    if (sShow.running) {
        printf("[versus] showdown: over with no result (%s) after %d bout(s)\n", why, sShow.bout);
        fflush(stdout);
    }
    sShow.running = 0;
    sShow.done = 0;
}

/* Fight! with a Showdown format: the first bout's state (0 and why when it can't be) */
static int showdownBegin(const char** why) {
    const PortVersusSetup* s = portVersusSetup();
    char text[2048];
    int i, n;
    memset(&sShow, 0, sizeof(sShow));
    sShow.seat[0] = sShow.seat[1] = -1;
    sShow.underdog = -1;
    sShow.champion = -1;
    if (!portVersusShowdownOn() || (!setFormat(s->rules.format) && !nightFormat(s->rules.format))) {
        return 1; /* (one fight, as before) */
    }
    if (nightFormat(s->rules.format) && portStateSyncLinked()) {
        *why = "A night of bouts is for one screen; online, play a set.";
        return 0;
    }
    n = portVersusSetupText(text, sizeof(text));
    sShow.seed = 2166136261u;
    for (i = 0; i < n; i++) {
        sShow.seed = (sShow.seed ^ (unsigned char)text[i]) * 16777619u;
    }
    sShow.running = 1;
    sShow.format = s->rules.format;
    sShow.bout = 1;
    sShow.stage = s->rules.stage < 0 || s->rules.stage >= PORT_VERSUS_STAGES ? 0 : s->rules.stage;
    if (sShow.format == PORT_VERSUS_FORMAT_KING) {
        sShow.seat[0] = 0;
        sShow.seat[1] = 1;
        for (i = 2; i < s->rules.entrants; i++) {
            sShow.queue[sShow.queued++] = i;
        }
        sShow.holder = -1;
    } else if (sShow.format == PORT_VERSUS_FORMAT_ROBIN) {
        sShow.seat[0] = kRobin[s->rules.entrants][0][0];
        sShow.seat[1] = kRobin[s->rules.entrants][0][1];
    }
    printf("[versus] showdown: %s begins (%d players)\n", portVersusFormatName(sShow.format),
           nightFormat(sShow.format) ? s->rules.entrants : 2);
    fflush(stdout);
    return 1;
}

/* the fight's set-up for this bout (evt_versus_battle, sFight just made): the card on both sides; a night's both
   sides are players; the crowd fresh */
static void showdownBout(void) {
    int i, k;
    sCrowd[0] = sCrowd[1] = CROWD_START;
    if (!sShow.running) {
        return;
    }
    sShow.card = drawCard();
    if (nightFormat(sShow.format) && getenv("TTYD_VERSUS_NIGHT_CPU") == NULL) {
        /* (the night's players, each on their own pad; tests: $TTYD_VERSUS_NIGHT_CPU keeps the set-up's computer) */
        sFight.side[1].controller = PORT_VERSUS_LOCAL;
    }
    for (i = 0; i < 2; i++) {
        PortVersusSide* d = &sFight.side[i];
        switch (sShow.card) {
            case PORT_VERSUS_CARD_NO_ITEMS:
                memset(d->items, 0, sizeof(d->items));
                break;
            case PORT_VERSUS_CARD_NO_BADGES:
                memset(d->badges, 0, sizeof(d->badges));
                break;
            case PORT_VERSUS_CARD_SOLO:
                for (k = 0; k < PORT_VERSUS_PARTNERS; k++) {
                    d->partners[k] = 0;
                }
                break;
            case PORT_VERSUS_CARD_BASIC_GEAR:
                d->gear = 1;
                break;
            default:
                break;
        }
    }
    if (sShow.card != PORT_VERSUS_CARD_NONE) {
        portCoopNotice(portVersusCardNote(sShow.card)); /* (Grubba's card read out as the bout begins) */
    }
    if (sShow.seat[0] >= 0) {
        char a[PORT_VERSUS_NAME + 16], b[PORT_VERSUS_NAME + 16];
        portVersusEntrantName(sShow.seat[0], a, sizeof(a), 0);
        portVersusEntrantName(sShow.seat[1], b, sizeof(b), 0);
        printf("[versus] showdown: bout %d, %s (Mario) vs %s (Luigi), card: %s\n", sShow.bout, a, b,
               portVersusCardName(sShow.card));
    } else {
        printf("[versus] showdown: bout %d, %d-%d, card: %s%s\n", sShow.bout, sShow.sideWins[0], sShow.sideWins[1],
               portVersusCardName(sShow.card),
               sShow.underdog == 0 ? ", the crowd behind Mario" : sShow.underdog == 1 ? ", the crowd behind Luigi" : "");
    }
    fflush(stdout);
}

/* a side's pouch as the bout begins: the card's HP and Star Power, the underdog's cheer */
static void showdownPouch(int side, PouchData* p) {
    int i;
    if (!sShow.running) {
        return;
    }
    switch (sShow.card) {
        case PORT_VERSUS_CARD_DANGER:
            p->currentHP = (s16)(p->maximumHP / 3 > 0 ? p->maximumHP / 3 : 1);
            break;
        case PORT_VERSUS_CARD_SUDDEN:
            p->currentHP = 1;
            for (i = 1; i <= PARTNER_MSMOWZ; i++) {
                p->partyData[i].currentHP = 1;
            }
            break;
        case PORT_VERSUS_CARD_CROWD:
            p->currentSP = 300;
            break;
        default:
            break;
    }
    if (sShow.underdog == side && sFight.rules.underdog) {
        p->currentSP = (s16)(p->currentSP + 200 > p->maximumSP ? p->maximumSP : p->currentSP + 200);
        p->maximumHP = (s16)(p->maximumHP + 5);
        p->currentHP = (s16)(p->currentHP + 5);
    }
}

/* the crowd meter: a side's turn over (from), the next side's begun (to) */
static void crowdTurn(int from, int to) {
    PouchData* p;
    int gain;
    if (!sShow.running || !sFight.rules.crowd || !portVersusShowdownOn()) {
        return;
    }
    p = sidePouch(from);
    gain = p->currentSP - sCrowdSp[from];
    if (gain > 0) {
        sCrowd[from] += gain / 4; /* (a whole unit of Star Power: a quarter of the meter) */
    } else {
        sCrowd[from] -= CROWD_DULL;
    }
    if (sCrowd[from] >= CROWD_FULL) {
        p->currentSP = (s16)(p->currentSP + 100 > p->maximumSP ? p->maximumSP : p->currentSP + 100);
        sCrowd[from] = 70;
        portCrowdPushGame(PORT_CROWD_CHEER);
        printf("[versus] showdown: the crowd is on its feet for %s's side (a Star Power unit)\n",
               from ? "Luigi" : "Mario");
        fflush(stdout);
    } else if (sCrowd[from] <= 0) {
        PouchData* q = sidePouch(!from);
        q->currentSP = (s16)(q->currentSP + 50 > q->maximumSP ? q->maximumSP : q->currentSP + 50);
        sCrowd[from] = 25;
        portCrowdPushGame(PORT_CROWD_LEAVE);
        printf("[versus] showdown: the crowd turns away from %s's side\n", from ? "Luigi" : "Mario");
        fflush(stdout);
    }
    sCrowdSp[from] = p->currentSP;
    sCrowdSp[to] = sidePouch(to)->currentSP;
}

/* the night's champion when bouts run out: the most wins, the crowd then, the first entrant then */
static int nightLeader(int entrants) {
    int i, best = 0;
    for (i = 1; i < entrants; i++) {
        if (sShow.wins[i] > sShow.wins[best] ||
            (sShow.wins[i] == sShow.wins[best] && sShow.crowdTotal[i] > sShow.crowdTotal[best])) {
            best = i;
        }
    }
    return best;
}

/* a bout over with a winner (0 Mario's side, 1 Luigi's): 1 when another bout follows, 0 when the set or night is
   done (sShow.done, the record kept) */
static int showdownNext(int winner) {
    const int entrants = sFight.rules.entrants;
    const int loser = !winner;
    int i;
    if (!sShow.running) {
        return 0;
    }
    recordRead();
    sRecord.bouts[winner]++;
    sShow.lastCard = sShow.card;
    if (sShow.bout >= 1 && sShow.bout <= NIGHT_MAX) {
        sShow.boutWinner[sShow.bout - 1] = (signed char)winner;
        sShow.boutCard[sShow.bout - 1] = (signed char)sShow.card;
        sShow.boutSeat[sShow.bout - 1][0] = (signed char)sShow.seat[0];
        sShow.boutSeat[sShow.bout - 1][1] = (signed char)sShow.seat[1];
    }
    if (setFormat(sShow.format)) {
        const int need = sShow.format == PORT_VERSUS_FORMAT_BO3 ? 2 : 3;
        sShow.sideWins[winner]++;
        sShow.underdog = loser;
        printf("[versus] showdown: bout %d to %s's side, %d-%d\n", sShow.bout, winner ? "Luigi" : "Mario",
               sShow.sideWins[0], sShow.sideWins[1]);
        if (sShow.sideWins[winner] >= need) {
            sShow.champion = winner;
            sRecord.sets[winner]++;
            if (sRecord.runSide == winner && sRecord.run > 0) {
                sRecord.run++;
            } else {
                sRecord.run = 1;
                sRecord.runSide = winner;
            }
            sRecord.bestRun = sRecord.run > sRecord.bestRun ? sRecord.run : sRecord.bestRun;
            /* (no notice: the results card says it, and a two-line pill under it lost its first line, J1 r60_versus) */
        } else if (portStateSyncOn() || portStateSyncLinked()) {
            /* (online the card waits for the set's end (showdownCard): the bout said by the notice meanwhile) */
            portCoopNotice(winner ? "Luigi's side takes the bout." : "Mario's side takes the bout.");
        }
    } else {
        const int w = sShow.seat[winner], l = sShow.seat[loser];
        for (i = 0; i < 2; i++) {
            sShow.crowdTotal[sShow.seat[i]] += sCrowd[i];
        }
        sShow.wins[w]++;
        printf("[versus] showdown: bout %d to player %d (over player %d)\n", sShow.bout, w + 1, l + 1);
        if (sShow.format == PORT_VERSUS_FORMAT_KING) {
            if (sShow.holder == w) {
                sShow.streak++;
            } else {
                sShow.holder = w;
                sShow.streak = 1;
            }
            if (sShow.streak >= KING_STREAK) {
                sShow.champion = w;
            } else if (sShow.bout >= NIGHT_MAX) {
                sShow.champion = nightLeader(entrants);
            } else {
                /* the loser to the back of the line; the next challenger takes the loser's side */
                sShow.queue[sShow.queued++] = l;
                sShow.seat[loser] = sShow.queue[0];
                for (i = 1; i < sShow.queued; i++) {
                    sShow.queue[i - 1] = sShow.queue[i];
                }
                sShow.queued--;
            }
        } else {
            sShow.pair++;
            if (sShow.pair >= kRobinCount[entrants]) {
                sShow.champion = nightLeader(entrants);
            } else {
                sShow.seat[0] = kRobin[entrants][sShow.pair][0];
                sShow.seat[1] = kRobin[entrants][sShow.pair][1];
            }
        }
        if (sShow.champion >= 0) {
            sRecord.nights++;
            portVersusEntrantName(sShow.champion, sRecord.lastChampion, sizeof(sRecord.lastChampion), 0);
            portCoopNotice(sShow.format == PORT_VERSUS_FORMAT_KING ? "A new champion of the ring!"
                                                                   : "The round robin is over!");
        } else {
            portCoopNotice("Next bout: pass the controllers!");
        }
    }
    recordWrite();
    if (sShow.champion >= 0) {
        if (nightFormat(sShow.format)) {
            printf("[versus] showdown: %s over, champion player %d (%s), %d bout(s)\n",
                   portVersusFormatName(sShow.format), sShow.champion + 1, sRecord.lastChampion, sShow.bout);
        } else {
            printf("[versus] showdown: %s over, %s's side wins it %d-%d\n", portVersusFormatName(sShow.format),
                   sShow.champion ? "Luigi" : "Mario", sShow.sideWins[0], sShow.sideWins[1]);
        }
        fflush(stdout);
        sShow.running = 0;
        sShow.done = 1;
        return 0;
    }
    sShow.bout++;
    sShow.stage = (sShow.stage + 1) % PORT_VERSUS_STAGES;
    fflush(stdout);
    return 1;
}

/* the HUD's middle while a Showdown bout runs: the score or who's fighting, the card, the crowd */
static void showdownHud(void) {
    char t[160], a[PORT_VERSUS_NAME + 16], b[PORT_VERSUS_NAME + 16];
    /* (Large text and a phone's floor, port/include/port/text_scale.h: to half again, the lines' steps with it) */
    const f32 k = portUiGameScale(0.6f, 0.9f), step = 18.0f * k / 0.6f;
    f32 y = 112.0f;
    if (!sShow.running) {
        return;
    }
    if (sShow.seat[0] >= 0) {
        portVersusEntrantName(sShow.seat[0], a, sizeof(a), 1);
        portVersusEntrantName(sShow.seat[1], b, sizeof(b), 1);
        snprintf(t, sizeof(t), "%s %d: %s - %s", portTrGame("Bout"), sShow.bout, a, b);
    } else {
        snprintf(t, sizeof(t), "%s %d: %d - %d", portTrGame("Bout"), sShow.bout, sShow.sideWins[0], sShow.sideWins[1]);
    }
    winFontInit();
    winFontSet((Vec){-(f32)FontGetMessageWidth(t) * k / 2.0f, y, 0.0f}, (Vec){k, k, k},
               (GXColor){0xFF, 0xE0, 0x60, 0xFF}, "%s", t);
    y -= step;
    if (sShow.card != PORT_VERSUS_CARD_NONE) {
        snprintf(t, sizeof(t), "%s", portTrGame(portVersusCardName(sShow.card)));
        winFontInit();
        winFontSet((Vec){-(f32)FontGetMessageWidth(t) * k / 2.0f, y, 0.0f}, (Vec){k, k, k},
                   (GXColor){0xFF, 0xFF, 0xFF, 0xFF}, "%s", t);
        y -= step;
    }
    if (sFight.rules.crowd) {
        snprintf(t, sizeof(t), "%d  %s  %d", sCrowd[0], portTrGame("Crowd"), sCrowd[1]);
        winFontInit();
        winFontSet((Vec){-(f32)FontGetMessageWidth(t) * k / 2.0f, y, 0.0f}, (Vec){k, k, k},
                   sCrowd[0] > sCrowd[1]   ? (GXColor){0xFF, 0x90, 0x80, 0xFF}
                   : sCrowd[1] > sCrowd[0] ? (GXColor){0x90, 0xFF, 0x90, 0xFF}
                                           : (GXColor){0xFF, 0xFF, 0xFF, 0xFF},
                   "%s", t);
    }
}

/* --- the stages --- */

/* Where the fight is: a map of the fight's own in a chapter's area (the
 * area's REL and one of its rooms' files, as the modes' maps), and one of
 * the area's battle setups, for its stage, audience and music. The name is
 * the game's own for the place (the journal's map), the Glitz Pit's the
 * port's. */
typedef struct VersusStage {
    const char* map;   /* the fight's map (portModsAddHostMap) */
    const char* files; /* the room whose files it reads */
    int setup;         /* the area's btlsetup table entry */
    const char* name;  /* the game's message for the place, or NULL: the Glitz Pit */
} VersusStage;

static const VersusStage kStages[PORT_VERSUS_STAGES] = {
    {"tou_m2", "tou_03", 1, NULL},                /* the Glitz Pit: its first match */
    {"hei_v0", "hei_01", 4, "menu_monosiri_hei"}, /* Petal Meadows */
    {"gon_v0", "gon_02", 3, "menu_monosiri_gon"}, /* Hooktail Castle */
    {"win_v0", "win_00", 1, "menu_monosiri_win"}, /* Boggly Woods */
    {"jin_v0", "jin_00", 8, "menu_monosiri_jin"}, /* Creepy Steeple */
    {"muj_v0", "muj_02", 9, "menu_monosiri_muj"}, /* Keelhaul Key */
    {"las_v0", "las_17", 9, "menu_monosiri_las"}, /* the Palace of Shadow */
    {"tik_v0", "tik_01", 5, "menu_monosiri_tik"}, /* Rogueport Sewers */
};

static int clampStage(int stage) {
    return stage < 0 || stage >= PORT_VERSUS_STAGES ? 0 : stage;
}

const char* portVersusStageName(int stage) {
    const VersusStage* s = &kStages[clampStage(stage)];
    return s->name != NULL ? msgSearch(s->name) : portTrGame("Glitz Pit");
}

/* the fight's stage: the set-up's; on the ladder, the next one each rung */
static int sStage;

static int fightStage(void) {
    const int first = clampStage(portVersusSetup()->rules.stage);
    if (sShow.running) {
        return clampStage(sShow.stage); /* (the Showdown's: the set-up's ring first, the next ring each bout) */
    }
    return sLadder > 0 ? (first + sLadder - 1) % PORT_VERSUS_STAGES : first;
}

static int versusMap(const char* map) {
    int i;
    for (i = 0; i < PORT_VERSUS_STAGES; i++) {
        if (strcmp(map, kStages[i].map) == 0) {
            return 1;
        }
    }
    return 0;
}

/* --- the map and its script --- */

/* the fight's battle: the stage's setup (its stage, audience and music: the
 * area's REL's table), no enemies of the game's own: Luigi's side is entered
 * by unitSetupPost */
static NpcSetupBattleInfo sInfo;
static NpcBattleSelect sSelect[2];
static BattleGroupSetup sGroup;
static BattleUnitSetup sNoEnemy;
static PointDropData sNoDrops[1]; /* the drop tables' end only (the battle's end reads them, whatever the flags say) */

USER_FUNC(evt_versus_battle);
USER_FUNC(evt_versus_battle_end);

static EVT_BEGIN(versus_fight_evt)
    WAIT_FRAMES(20)
    CALL(evt_npc_entry, STRING("vs_stand_in"), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING("vs_stand_in"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING("vs_stand_in"), 0, -1000, 0)
    CALL(evt_versus_battle, STRING("vs_stand_in"), LW(0))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    CALL(evt_npc_battle_start, STRING("vs_stand_in"))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(0))
    CALL(evt_versus_battle_end, LW(0))
    RETURN
EVT_END()

static EVT_BEGIN(versus_map_init)
    SPAWN_EVENT(versus_fight_evt)
    RETURN
EVT_END()

/* in: the stand-in's name; out: 1 when the fight starts (its battle set up) */
USER_FUNC(evt_versus_battle) {
    EvtWord* args = event->args;
    const char* name = (const char*)evtGetValue(event, args[0]);
    const VersusStage* stage = &kStages[sStage];
    char area[4];
    AreaData* ad;
    const NpcSetupBattleInfo* tbl;
    NpcEntry* npc = npcNameToPtr_NoAssert(name);
    (void)isFirstCall;
    snprintf(area, sizeof(area), "%.3s", stage->map);
    ad = areaDataPtr(area);
    tbl = ad != NULL ? (const NpcSetupBattleInfo*)ad->btlSetupTbl : NULL;
    if (sState != STATE_GOING || npc == NULL || tbl == NULL || tbl[stage->setup].select == NULL) {
        if (sState == STATE_GOING && gp != NULL && strcmp(gp->currentMapName, stage->map) == 0) {
            /* refused (no stand-in, no battle table for the ring): over and back, the file's words returned as
               the ring is left (unloadPost). Before, the script just returned: versus stayed on, lending, with
               Mario in the exitless ring (a softlock). The pouch is still the file's here (buildPouches is
               below). */
            printf("[versus] the fight can't be set (%s): back to %s\n",
                   npc == NULL ? "no stand-in" : "no battle table for the ring",
                   sReturnMap[0] != '\0' ? sReturnMap : "gor_01");
            fflush(stdout);
            portCoopNotice("The fight couldn't be set up here: versus ended.");
            showdownStop("the fight couldn't be set up");
            if (sLadder > 0) {
                sLadderLast = sLadder - 1;
                sLadder = 0;
            }
            sState = STATE_OVER;
            marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
            seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
        }
        evtSetValue(event, args[1], 0);
        return EVT_RETURN_DONE;
    }
    sFight = sSetup; /* (the ladder's: Luigi's side the rung's) */
    if (sLadder > 0) {
        ladderSide(sLadder, &sFight.side[1]);
    }
    showdownBout(); /* (the Showdown's card on both sides; a night's both sides players) */
    sInfo = tbl[stage->setup]; /* its stage, audience and music */
    sInfo.name = "versus";
    sInfo.fixedItem = 0;
    sInfo.swFlag = -1;
    sInfo.altSelect = NULL;
    sInfo.battleFlags = NPC_BATTLE_LOSS_OK | NPC_BATTLE_NO_ESCAPE | NPC_BATTLE_NO_COINS | NPC_BATTLE_NO_HEARTS |
                        NPC_BATTLE_NO_FLOWERS | NPC_BATTLE_NO_ITEM;
    memset(&sNoEnemy, 0, sizeof(sNoEnemy));
    sNoEnemy.unitKindParams = &unitdata_Mario; /* (read for its coins, with none entered) */
    memset(&sGroup, 0, sizeof(sGroup));
    sGroup.numEnemies = 0;
    sGroup.enemyData = &sNoEnemy;
    sGroup.noItemWeight = 1;
    sGroup.hpDropTable = sNoDrops;
    sGroup.fpDropTable = sNoDrops;
    memset(sSelect, 0, sizeof(sSelect));
    sSelect[0].weight = 1;
    sSelect[0].groupSetup = &sGroup;
    sSelect[0].stageData = tbl[stage->setup].select[0].stageData;
    sInfo.select = sSelect;
    npcSetupBattleInfo(npc, &sInfo);
    buildPouches();
    sCrowdSp[0] = pouchGetPtr()->currentSP;
    sCrowdSp[1] = sOther.currentSP;
    sController[0] = PORT_VERSUS_LOCAL;
    sController[1] = sFight.side[1].controller;
    if (getenv("TTYD_VERSUS_LUIGI") != NULL && strcmp(getenv("TTYD_VERSUS_LUIGI"), "player") == 0) {
        sController[1] = PORT_VERSUS_LOCAL; /* (tests: Luigi's side a player's, whatever the set-up says) */
    }
    sSkill = sFight.side[1].skill;
    portVersusCpuReset(sSkill);
    sState = STATE_FIGHT;
    sWinner = -1;
    printf("[versus] the fight starts: Mario (level %d) vs Luigi (level %d)\n", sFight.side[0].level,
           sFight.side[1].level);
    printf("[versus] Luigi's side: %s\n", computer(1)        ? "the computer"
                                          : portStateSyncOn() ? "the other game's player (online)"
                                          : twoPads()         ? "its player's own controller (port 2)"
                                                      : "a player on the first controller (turns taken on it)");
    fflush(stdout);
    evtSetValue(event, args[1], 1);
    return EVT_RETURN_DONE;
}

/* the Showdown's next bout: the next ring (the map again: its script starts the next fight) */
static void showdownGoOn(void) {
    sState = STATE_GOING;
    sStage = fightStage();
    printf("[versus] showdown: bout %d next, in %s\n", sShow.bout, kStages[sStage].map);
    fflush(stdout);
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, kStages[sStage].map, NULL);
}

/* The Showdown's results card (port/include/port/results.h) after a bout: between bouts (more), the score, the
 * bouts so far and Next bout or Leave; at the end, the winner, every bout, the night's table, and Rematch, Swap
 * sides (a set) or Leave. 1 when it was shown to be waited on (one screen); online, none between bouts and the
 * last only to read (each game shows its own: nothing to pick, the next start is the host's), 0. */
static int showdownCard(int more) {
    const int online = portStateSyncOn() || portStateSyncLinked();
    const int night = nightFormat(sShow.format);
    char line[160], name[PORT_VERSUS_NAME + 16], other[PORT_VERSUS_NAME + 16];
    int i, bouts;
    if (more && online) {
        return 0;
    }
    portResultsBegin(night ? "versus.night" : "versus.set", "Glitz Pit Showdown", PORT_RESULTS_WON,
                     PORT_RESULTS_NO_RECORDS | (more ? PORT_RESULTS_QUIET : 0));
    if (night && !more) {
        portVersusEntrantName(sShow.champion, name, sizeof(name), 0);
        snprintf(line, sizeof(line), "%s %s", portTr("The night's champion:"), name);
    } else if (!more) {
        snprintf(line, sizeof(line), "%s %d - %d",
                 portTr(sShow.champion ? "Luigi's side took the set:" : "Mario's side took the set:"),
                 sShow.sideWins[0], sShow.sideWins[1]);
    } else if (night) {
        portVersusEntrantName(sShow.seat[0], name, sizeof(name), 0);
        portVersusEntrantName(sShow.seat[1], other, sizeof(other), 0);
        snprintf(line, sizeof(line), "%s %d: %s - %s", portTr("Bout"), sShow.bout, name, other);
    } else {
        snprintf(line, sizeof(line), "%s %d - %d",
                 portTr(sShow.boutWinner[sShow.bout - 2] ? "Luigi's side takes the bout."
                                                         : "Mario's side takes the bout."),
                 sShow.sideWins[0], sShow.sideWins[1]);
    }
    portResultsSubtitle(line);
    /* every bout so far: its winner, its card */
    bouts = more ? sShow.bout - 1 : sShow.bout;
    for (i = 0; i < bouts && i < NIGHT_MAX; i++) {
        char label[48];
        snprintf(label, sizeof(label), "%s %d", portTr("Bout"), i + 1);
        portResultsSplit(label, 0, 1);
        if (sShow.boutSeat[i][0] >= 0) {
            portVersusEntrantName(sShow.boutSeat[i][(int)sShow.boutWinner[i]], name, sizeof(name), 0);
        } else {
            snprintf(name, sizeof(name), "%s", portTr(sShow.boutWinner[i] ? "Luigi" : "Mario"));
        }
        if (sShow.boutCard[i] != PORT_VERSUS_CARD_NONE) {
            snprintf(line, sizeof(line), "%s, %s", name, portTr(portVersusCardName(sShow.boutCard[i])));
            portResultsSplitNote(line);
        } else {
            portResultsSplitNote(name);
        }
    }
    if (night) {
        for (i = 0; i < sFight.rules.entrants; i++) {
            portVersusEntrantName(i, name, sizeof(name), 0);
            portResultsStatInt(name, sShow.wins[i], PORT_RESULTS_PLAIN);
        }
    } else if (sFight.rules.crowd) {
        snprintf(line, sizeof(line), "%d - %d", sCrowd[0], sCrowd[1]);
        portResultsStat("Crowd", line);
    }
    if (more || online) {
        portResultsNextLabel("Next bout");
        portResultsActions(more ? PORT_RESULTS_NEXT | PORT_RESULTS_LEAVE : PORT_RESULTS_LEAVE, NULL);
    } else {
        portResultsRetryLabel("Rematch");
        portResultsNextLabel("Swap sides");
        portResultsActions(night ? PORT_RESULTS_RETRY | PORT_RESULTS_LEAVE
                                 : PORT_RESULTS_RETRY | PORT_RESULTS_NEXT | PORT_RESULTS_LEAVE,
                           NULL);
    }
    portResultsShow(PORT_RESULTS_IN_FIELD);
    printf("[versus] showdown: the results card (%s)\n", more ? "between bouts" : online ? "the end, online" : "the end");
    fflush(stdout);
    return !online;
}

/* in: the battle's result (1 Mario's side won, 3 lost) */
USER_FUNC(evt_versus_battle_end) {
    const s32 result = evtGetValue(event, event->args[0]);
    if (!isFirstCall && sCardWait != 0) {
        /* the Showdown's results card up: the script waits on it, then does what was picked */
        unsigned action;
        const int was = sCardWait;
        if (portResultsUp() != 0) {
            return EVT_RETURN_BLOCK;
        }
        sCardWait = 0;
        action = portResultsLastAction(NULL);
        printf("[versus] showdown: the card closed (%s)\n", action == PORT_RESULTS_RETRY  ? "rematch"
                                                            : action == PORT_RESULTS_NEXT ? (was == 1 ? "next bout"
                                                                                                      : "swap sides")
                                                                                          : "leave");
        fflush(stdout);
        if (was == 1 && action != PORT_RESULTS_LEAVE) {
            showdownGoOn();
            return EVT_RETURN_DONE;
        }
        if (was == 1) {
            showdownStop("left between bouts");
        } else if (action == PORT_RESULTS_RETRY || action == PORT_RESULTS_NEXT) {
            const char* why = NULL;
            if (action == PORT_RESULTS_NEXT) {
                portVersusSwapSides();
            }
            if (showdownBegin(&why) && sShow.running) {
                showdownGoOn();
                return EVT_RETURN_DONE;
            }
        }
        sState = STATE_OVER;
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
        return EVT_RETURN_DONE;
    }
    if (sState != STATE_FIGHT) {
        return EVT_RETURN_DONE;
    }
    /* (5: interrupted, or refused as it began: no stage for the ring's entry. No winner then: it once counted as
       Luigi's win, side 1's achievement online and a lost rung for Mario) */
    sWinner = result == 5 || sAbort ? -1 : result == 1 ? 0 : 1;
    if (sAbort) {
        sAbort = 0;
        printf("[versus] no winner: the fight was taken back (result %d)\n", (int)result);
    } else if (sWinner < 0) {
        printf("[versus] no winner: the fight was interrupted (result %d)\n", (int)result);
    } else {
        printf("[versus] %s's side wins (result %d)\n", sWinner ? "Luigi" : "Mario", (int)result);
        /* the Playbill (each device its own, online-safe): a match played; a win when a player took it (not
           the computer's Luigi) */
        portModePlayed(PB_VERSUS);
        portModeGoal(PB_VERSUS, "played");
        if (sWinner == 0 || !computer(1)) {
            portModeGoal(PB_VERSUS, "won");
        }
    }
    fflush(stdout);
    restorePouch();
    fileWordsBack("the fight's over");
    if (sShow.running && sWinner < 0) {
        showdownStop("a bout with no winner");
    } else if (sShow.running) {
        const int more = showdownNext(sWinner);
        /* the results card (one screen, local: the script waits on it); online, no card between bouts and the
           last one only to read (each game its own, nothing to pick that the other game wouldn't) */
        if (showdownCard(more)) {
            sCardWait = more ? 1 : 2;
            return EVT_RETURN_BLOCK;
        }
        if (more) {
            showdownGoOn();
            return EVT_RETURN_DONE;
        }
    }
    if (sLadder > 0 && sWinner == 0) {
        /* the ladder: the next rung in the same ring (the map again: its script starts the next fight) */
        ladderRecord(sLadder);
        sLadder++;
        printf("[versus] the ladder: rung %d next\n", sLadder);
        fflush(stdout);
        sState = STATE_GOING;
        sStage = fightStage();
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, kStages[sStage].map, NULL);
        return EVT_RETURN_DONE;
    }
    if (sLadder > 0) {
        sLadderLast = sLadder - 1; /* (the rungs won) */
        sLadder = 0;
    }
    sState = STATE_OVER;
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
    return EVT_RETURN_DONE;
}

int portVersusWinner(void) {
    return sWinner;
}

int portVersusLadder(int* best, int* last) {
    ladderReadBest();
    *best = sLadderBest;
    *last = sLadderLast;
    return sLadder;
}

/* Not in replays: the set-up is this player's versus.txt, which a replay
 * doesn't keep (online, the host's is sent: statesync_battle_pc.c) */
static int replayRefuses(const char** why) {
    const char* refusal;
    if (portReplayActive()) {
        *why = "Not during a replay.";
        return 1;
    }
    /* (and another mode lending, indoors, the story's stretches: port/include/port/modes.h) */
    if (gp != NULL && sState == STATE_NONE && (refusal = portModeStartRefusal()) != NULL) {
        *why = refusal;
        return 1;
    }
    return 0;
}

/* a start refused: not in the field, a map change on its way (seqCheckSeq), or a fight still on, its end too
 * while Mario is in the ring. (A start asked between a fight's end and the map change out of the ring once
 * turned STATE_OVER into ASKED: unloadPost then skipped the file's words, and the next fileWordsTake saved the
 * ring's as the file's. Online starts come at any time, not only a fast click.) */
static int startRefused(const char** why) {
    if (gp == NULL || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle) {
        *why = "Start it in the field, with a file loaded.";
        return 1;
    }
    if ((sState != STATE_NONE && sState != STATE_OVER) || (sState == STATE_OVER && versusMap(gp->currentMapName))) {
        *why = "A versus fight is on already.";
        return 1;
    }
    return 0;
}

int portVersusLadderStart(const char** why) {
    PortVersusSetup s = *portVersusSetup();
    const char* bad;
    if (replayRefuses(why)) {
        return 0;
    }
    if (startRefused(why)) {
        return 0;
    }
    ladderSide(1, &s.side[1]);
    if ((bad = portVersusCheck(&s, 0)) != NULL) {
        *why = bad;
        return 0;
    }
    showdownStop("the ladder instead");
    portVersusSave();
    sLadder = 1;
    if (getenv("TTYD_VERSUS_RUNG") != NULL && atoi(getenv("TTYD_VERSUS_RUNG")) > 1) {
        sLadder = atoi(getenv("TTYD_VERSUS_RUNG")); /* (tests: the ladder from this rung) */
    }
    sLadderLast = -1;
    __atomic_store_n(&sAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

int portVersusCanStart(const char** why) {
    int i;
    const PortVersusSetup* s = portVersusSetup();
    if (replayRefuses(why)) {
        return 0;
    }
    if (startRefused(why)) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        const char* bad = portVersusCheck(s, i);
        if (bad != NULL) {
            *why = bad;
            return 0;
        }
    }
    return 1;
}

int portVersusUnask(void) {
    return __atomic_exchange_n(&sAsked, 0, __ATOMIC_SEQ_CST) != 0;
}

int portVersusAbort(void) {
    if (portVersusUnask()) {
        return 1;
    }
    if (sState == STATE_ASKED) {
        sState = STATE_NONE; /* (still in the field: nothing taken yet) */
        printf("[versus] taken back before it began\n");
        fflush(stdout);
        return 1;
    }
    if (sState == STATE_GOING || sState == STATE_FIGHT) {
        sAbort = 1;
        printf("[versus] taken back on its way (%s): ending it here\n", sState == STATE_GOING ? "to the ring" : "set up");
        fflush(stdout);
        return 2;
    }
    return 0;
}

/* a taken-back fight (portVersusAbort), each frame till it's over: on the way to the ring, once there, back out
   before its fight is set up (the ring's script then sets none: not STATE_GOING); set up, its battle run from as
   it opens (no winner: evt_versus_battle_end). The file's words go back as the ring is left (unloadPost), the
   pouch too once the fight was set up (restorePouch). Before, a guest whose fight was under way when the host
   dropped its own fought the versus alone. */
static void abortFrame(int seq) {
    if (!sAbort) {
        return;
    }
    if (sState == STATE_GOING) {
        if (seq == SEQ_GAME && !seqCheckSeq() && gp != NULL && !gp->inBattle && versusMap(gp->currentMapName)) {
            sAbort = 0;
            sState = STATE_OVER;
            showdownStop("taken back");
            if (sLadder > 0) {
                sLadderLast = sLadder - 1;
                sLadder = 0;
            }
            printf("[versus] taken back: out of the ring to %s\n", sReturnMap[0] != '\0' ? sReturnMap : "gor_01");
            fflush(stdout);
            marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
            seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
        }
    } else if (sState == STATE_FIGHT) {
        /* (once in its main phase: the run away ended at once from wherever it is, as mode_leave_aurora.c's
           battleFrame does: the flag alone is read only after an action, so a fight waiting in a side's command
           menu, as one taken back from the title's Modes, played on for good) */
        BattleWork* wp = _battleWorkPointer;
        if (gp != NULL && gp->inBattle && wp != NULL && !(wp->flags & BATTLE_FLAG_ESCAPED) &&
            BattleGetSeq(wp, SEQ_UNKNOWN) == 2) {
            wp->flags |= BATTLE_FLAG_ESCAPED;
            BattleSetSeq(wp, SEQ_UNKNOWN, 3);
            BattleSetSeq(wp, SEQ_END, 0x7000000);
            printf("[versus] taken back: its battle ends as run away\n");
            fflush(stdout);
        }
    } else {
        sAbort = 0; /* (over some other way: a Game Over, the title) */
    }
}

int portVersusStart(const char** why) {
    if (!portVersusCanStart(why)) {
        return 0;
    }
    if (!showdownBegin(why)) {
        return 0;
    }
    portVersusSave();
    sLadder = 0;
    sLadderLast = -1;
    __atomic_store_n(&sAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

/* --- the hooks --- */

/* BattleGetMarioPtr / BattleGetPartyPtr: Luigi's side's while it acts */
static BattleUnit* sideUnit(BattleWork* wp, int partner) {
    int i;
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (u == NULL || u->alliance != 1) {
            continue;
        }
        if (!partner && u->currentKind == UNIT_MARIO) {
            return u;
        }
        if (partner && !(u->flags & UNIT_FLAG_NOT_ACTIVE_PARTNER) && u->currentKind >= TYPE_PARTNER_MIN &&
            u->currentKind < TYPE_PARTNER_MAX) {
            return u;
        }
    }
    return NULL;
}

static int marioPre(BattleUnit** r, BattleWork** wp) {
    BattleUnit* u;
    if (!fight() || sSide == 0 || sNoRedirect || (u = sideUnit(*wp, 0)) == NULL) {
        return 0;
    }
    *r = u;
    return 1;
}

static int partyPre(BattleUnit** r, BattleWork** wp) {
    if (!fight() || sSide == 0 || sNoRedirect) {
        return 0;
    }
    *r = sideUnit(*wp, 1); /* (NULL: Luigi fights alone) */
    return 1;
}

/* BtlUnit_Entry: a unit for the player's side while Luigi's side acts (a
 * partner swapped in, Bobbery's bombs, Koops's shell) is Luigi's: the enemy
 * side, acting in its phases, on the right */
static BattleUnitSetup sFlipped[16];
static int sFlippedNext;

static int entryPre(BattleUnit** r, BattleUnitSetup** setup) {
    BattleUnitSetup* s;
    (void)r;
    if (!fight() || sSide == 0 || *setup == NULL || (*setup)->alliance != 0) {
        return 0;
    }
    s = &sFlipped[sFlippedNext++ % 16];
    *s = **setup;
    s->alliance = 1;
    s->attackPhase = s->attackPhase == BATTLE_PHASE_BEFORE_PLAYER ? BATTLE_PHASE_AFTER_PLAYER
                     : s->attackPhase == BATTLE_PHASE_PLAYER      ? BATTLE_PHASE_ENEMY
                                                                  : s->attackPhase;
    s->position.x = -s->position.x;
    *setup = s;
    return 0;
}

/* Btl_UnitSetup: after Mario's side and the (no) enemies, Luigi and his first partner */
static void unitSetupPost(BOOL* r, BattleWork* wp) {
    BattleUnit* luigi;
    int partner;
    (void)r;
    if (!fight()) {
        return;
    }
    wp->alliances[1].allianceId = 2; /* (as Mario's side: lost when Luigi is down) */
    setSide(1);
    luigi = BtlUnit_Entry(&entryunit_mario);
    if (luigi != NULL) {
        BtlUnit_EquipItem(luigi, EQUIP_MARIO | EQUIP_RESET, ITEM_NULL);
        BtlUnit_SetParamFromPouch(luigi);
    }
    partner = firstPartner(1);
    if (partner != 0) {
        const BattleUnitType kind = BattleTransPartyIdToUnitKind(partner);
        BattleUnit* party = BtlUnit_Entry(&entryunit_party[kind - UNIT_GOOMBELLA]);
        if (party != NULL) {
            f32 x, y, z;
            BtlUnit_GetHomePos(party, &x, &y, &z);
            BtlUnit_SetHomePos(party, 140.0f, y, 5.0f);
            BtlUnit_SetPos(party, 140.0f, y, 5.0f);
            BtlUnit_EquipItem(party, EQUIP_PARTNER | EQUIP_RESET, ITEM_NULL);
            BtlUnit_SetParamFromPouch(party);
        }
    }
    setSide(0);
}

/* BattleInformationSetParty: Mario's first partner comes out, whoever is out in the field */
static int setPartyPre(FieldBattleInfo** info, BattleUnitType* party) {
    (void)info;
    if (sState == STATE_FIGHT) {
        const int first = firstPartner(0);
        *party = first != 0 ? BattleTransPartyIdToUnitKind(first) : (BattleUnitType)0;
    }
    return 0;
}

/* The sides' entrances, at the fight's start (the game's opening, SEQ_FIRST_ACT,
 * waits for them): each unit from behind its side's end of the stage, Mario's
 * side first, running in to its place and appealing to the audience there,
 * then Luigi's from the other end. Mario's appeal has his cry. In a
 * versus fight every player unit's entry (the game's run in) is this one. */
#define ENTRY_WAIT 30       /* frames before Mario's side comes in (the curtain up) */
#define ENTRY_LUIGI_WAIT 60 /* and Luigi's after it */

USER_FUNC(evt_versus_entry_wait);

static EVT_BEGIN(versus_entry_evt)
    CALL(evt_versus_entry_wait, LW(5), LW(6))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 250)
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    WAIT_FRAMES(LW(5))
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 40, -1, 0)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_APPEAL)
    IF_INT_EQUAL(LW(6), 1)
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_MARIO_APPEAL1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    END_IF
    WAIT_FRAMES(36)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)
    RETURN
EVT_END()

/* out: the frames the unit waits first (by its side), whether it leads its side */
USER_FUNC(evt_versus_entry_wait) {
    BattleUnit* u = BattleGetUnitPtr(_battleWorkPointer, event->unitId);
    (void)isFirstCall;
    evtSetValue(event, event->args[0], ENTRY_WAIT + (u != NULL && u->alliance == 1 ? ENTRY_LUIGI_WAIT : 0));
    /* (Mario's cry: Luigi, the other Mario unit, has none of his own) */
    evtSetValue(event, event->args[1], u != NULL && u->currentKind == UNIT_MARIO && u->alliance == 0);
    return EVT_RETURN_DONE;
}

static void setEntrances(BattleWork* wp) {
    int i;
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (u != NULL && playerKind(u) && (u->alliance == 0 || u->alliance == 1) &&
            !(u->flags & UNIT_FLAG_NOT_ACTIVE_PARTNER)) {
            u->entryEventCode = versus_entry_evt;
        }
    }
}

/* BattleSetSeq / BattleIncSeq: the side follows the phase (Luigi's from the
 * phase after Mario's to the enemies'), and Mario's at the end */
static void seqChanged(BattleWork* wp, BattleSequence seq) {
    if (!fight()) {
        return;
    }
    if (seq == SEQ_FIRST_ACT && BattleGetSeq(wp, SEQ_FIRST_ACT) == 0x2000000) {
        setEntrances(wp); /* (the opening runs the entries next) */
    }
    if (seq == SEQ_PHASE) {
        const u32 phase = BattleGetSeq(wp, SEQ_PHASE);
        setSide(phase == BATTLE_PHASE_AFTER_PLAYER || phase == BATTLE_PHASE_ENEMY);
    } else if (seq == SEQ_END || seq == SEQ_FIRST_ACT || seq == SEQ_TURN) {
        setSide(0);
    }
}

static void setSeqPost(BattleWork* wp, BattleSequence seq, u32 value) {
    (void)value;
    seqChanged(wp, seq);
}

static void incSeqPost(BattleWork* wp, BattleSequence seq) {
    seqChanged(wp, seq);
}

/* BtlUnit_GetACPossibility: Luigi's side guards too */
static int acPossiblePre(BOOL* r, BattleUnit** unit) {
    BattleUnit* u = *unit;
    if (!fight() || u == NULL || u->alliance != 1 || !playerKind(u)) {
        return 0;
    }
    *r = !(BtlUnit_CheckStatus(u, STATUS_SLEEP) || BtlUnit_CheckStatus(u, STATUS_STOP) ||
           BtlUnit_CheckStatus(u, STATUS_FREEZE) || BtlUnit_CheckStatus(u, STATUS_INSTANT_KILL) ||
           BtlUnit_CheckStatusFlag(u, 1));
    return 1;
}

/* BattleCheckDamage: a hit from the other side is guarded (or Superguarded)
 * with the defender's own timing, as an enemy's attack script does with
 * btlevtcmd_ResultACDefence just before its hit; the attacker's action
 * command record is kept through it */
static int checkDamagePre(s32* r, BattleUnit** attacker, BattleUnit** target, BattleUnitPart** part,
                          BattleWeapon** weapon, s32* flags) {
    BattleWork* wp = _battleWorkPointer;
    BattleWorkPad kept;
    (void)r;
    (void)part;
    (void)flags;
    if (!fight() || *attacker == NULL || *target == NULL || *weapon == NULL) {
        return 0;
    }
    if ((*attacker)->alliance == (*target)->alliance || !playerKind(*attacker) || !playerKind(*target)) {
        return 0;
    }
    kept = wp->actionCommands.pad;
    BattleActionCommandCheckDefence(*target, *weapon);
    wp->actionCommands.pad = kept;
    return 0;
}

void* portVersusGuardPad(const void* unit, int* handled) {
    (void)unit;
    if (!fight()) {
        *handled = 0;
        return NULL;
    }
    *handled = 1;
    if (!twoPads() && !computer(1)) {
        /* one controller, the two players taking turns on it: the defender
         * guards on it too (never online, which always has two). (Against the
         * computer, Mario's player guards on the first controller, read as the
         * second then: below.) */
        return &_battleWorkPointer->padWork[0];
    }
    /* the side that isn't acting: its controller is the second one in both phases (portVersusRoute) */
    return &_battleWorkPointer->padWork[1];
}

/* statusWinMain: the game's HUD is Mario's side's, whoever acts */
static int sHudHeld;

static int statusWinPre(void) {
    if (fight() && sSide == 1) {
        sHudHeld = 1;
        livePouch(0);
        sNoRedirect = 1;
    }
    return 0;
}

/* Luigi's side's HUD: the game's drawn again at the bottom of the screen with his values and
 * his face; the turn timer in the middle (the ladder's rung over it) */
static void versusHud(CameraId camId, void* param) {
    const int left = portVersusTimeLeft();
    /* the game's font takes random numbers per letter, and "Rung" is in each
     * player's menu language: the random state as it was (win_root.c) */
    const u32 seed = portRandState();
    portLuigiFaceForce(1);
    portStatusWinDispOther(camId, param);
    portLuigiFaceForce(-1);
    showdownHud();
    if (sLadder > 0) {
        /* the ladder's rung, over the turn timer, in the middle */
        char t[64];
        const f32 k = portUiGameScale(0.7f, 1.0f); /* (Large text: text_scale.h) */
        snprintf(t, sizeof(t), "%s %d", portTrGame("Rung"), sLadder);
        winFontInit();
        winFontSet((Vec){-(f32)FontGetMessageWidth(t) * k / 2.0f, 80.0f, 0.0f}, (Vec){k, k, k},
                   (GXColor){0xFF, 0xE0, 0x60, 0xFF}, "%s", t);
    }
    if (left >= 0) {
        char t[16];
        const f32 k = 0.9f;
        snprintf(t, sizeof(t), "%d", left);
        winFontInit();
        winFontSet((Vec){-(f32)FontGetMessageWidth(t) * k / 2.0f, 40.0f, 0.0f}, (Vec){k, k, k},
                   left <= 5 ? (GXColor){0xFF, 0x50, 0x40, 0xFF} : (GXColor){0xFF, 0xFF, 0xFF, 0xFF}, "%s", t);
    }
    portRandSetState(seed);
}

static void statusWinPost(void) {
    if (sHudHeld) {
        sHudHeld = 0;
        sNoRedirect = 0;
        livePouch(1);
    }
    if (fight() && gp->inBattle) {
        const PouchData* p2 = sLive == 1 ? pouchGetPtr() : &sOther;
        BattleUnit* luigi = sideUnit(_battleWorkPointer, 0);
        BattleUnit* party = sideUnit(_battleWorkPointer, 1);
        StatusValue v;
        memset(&v, 0, sizeof(v));
        if (luigi == NULL) {
            return;
        }
        v.hp = (s16)luigi->currentHp;
        v.maxHp = (s16)luigi->maxHp;
        v.fp = (s16)luigi->currentFp;
        v.maxFp = (s16)luigi->maxFp;
        v.ap = p2->currentSP;
        v.maxAp = p2->maximumSP;
        if (party != NULL) {
            v.party = (s16)BattleTransPartyId(party->currentKind);
            v.partyHp = (s16)party->currentHp;
            v.partyMaxHp = (s16)party->maxHp;
        }
        portStatusWinSetOther(&v, -158.0f); /* (at the bottom: the command menus are over the middle; the audience count up a little, battle_audience.c) */
        dispEntry(CAMERA_2D, 500.0f, 0, versusHud, NULL);
    }
}

/* BattleStoreExp: no Star Points from a versus fight */
static int storeExpPre(BattleWork** wp, s32* exp) {
    (void)wp;
    (void)exp;
    return fight();
}

/* the turn timer: BattleCommandInit starts a command's count of frames (60
 * a second; frames, not the clock, so every game of an online session runs
 * out on the same one); when it runs out, BattleCommandInput ends with the
 * turn passed (a script that does nothing) and the menu put away. The
 * computer's commands have no timer. */
static EVT_BEGIN(versus_time_up_evt)
    RETURN
EVT_END()

static int sTimeUp;

static int commandInitPre(BattleWork** wp) {
    (void)wp;
    sCmdFrames = 0;
    portVersusCpuCommandBegins();
    return 0;
}

static int commandInputPre(s32* r, void** work) {
    BattleWork* wp = (BattleWork*)*work;
    BattleUnit* unit;
    if (!fight()) {
        return 0;
    }
    unit = BattleGetUnitPtr(wp, wp->activeUnitId);
    if (unit == NULL) {
        return 0;
    }
    if (computer(sSide) || (sSide == 0 && portModeRunVersusCpu())) { /* (tests: Mario's too, moderun.h) */
        portVersusCpuCommand(wp, unit); /* (once it has chosen, the menu's own last step makes the attack) */
        return 0;
    }
    if (sFight.rules.turnTimer <= 0 || ++sCmdFrames < sFight.rules.turnTimer * 60) {
        return 0;
    }
    unit->attackEventCode = versus_time_up_evt;
    unit->attackEventFlags = 0;
    wp->commandMenu.flags &= ~CMD_MENU_FLAG_SHOW_ALL_ENEMY_HP;
    wp->dispFlags &= ~BATTLE_DISP_FLAG_COMMAND_MENU;
    BattleStageOffLightInCommand(0, 0);
    sTimeUp = 1;
    printf("[versus] time's up for %s's side\n", sSide ? "Luigi" : "Mario");
    fflush(stdout);
    *r = 1;
    return 1;
}

/* the seconds left for the command being chosen, or -1 (no timer, not choosing, the computer's) */
int portVersusTimeLeft(void) {
    int left;
    if (!fight() || sFight.rules.turnTimer <= 0 || computer(sSide) ||
        !(_battleWorkPointer->flags & BATTLE_FLAG_COMMAND_INPUT)) {
        return -1;
    }
    left = sFight.rules.turnTimer * 60 - sCmdFrames;
    return left <= 0 ? 0 : (left + 59) / 60;
}

/* BattleActionCommandCheckDefence: the computer's guards come up by chance */
static int defencePre(s32* r, BattleUnit** unit, BattleWeapon** weapon) {
    BattleUnit* u = *unit;
    if (!fight() || u == NULL || u->alliance != 1 || !computer(1) || !playerKind(u)) {
        return 0;
    }
    *r = portVersusCpuGuard(u, *weapon);
    _battleWorkPointer->actionCommands.defenseResult = *r;
    return 1;
}

/* BattleActionCommandStart: the computer's action command's roll */
static int acStartPre(BattleWork** wp) {
    (void)wp;
    if (fight() && computer(1)) {
        portVersusCpuActionCommand();
    }
    return 0;
}

/* sac_common.h: Luigi's side's Star Powers hit Mario's side */
int portSacFoeAlliance(void) {
    return fight() && sSide == 1 ? 0 : 1;
}

int portVersusShowstopperSoft(void) {
    return fight() && !sFight.rules.showstopperKo;
}

int portVersusStopTime(const void* attacker, int time) {
    const BattleUnit* u = (const BattleUnit*)attacker;
    if (!fight() || u == NULL || u->alliance != 1 || time <= 0) {
        return time;
    }
    printf("[versus] Luigi's side's Stop: %d turns, one more than the move's %d\n", time + 1, time);
    return time + 1;
}

int portVersusAutoCommand(const void* unit) {
    const BattleUnit* u = (const BattleUnit*)unit;
    if (!fight() || !computer(1) || u == NULL || u->alliance != 1 || !playerKind(u)) {
        return -1;
    }
    return portVersusCpuActionGood();
}

int portVersusRoute(void) {
    if (!fight() || gp == NULL || !gp->inBattle) {
        return 0;
    }
    if (sSide == 1 && (twoPads() || computer(1))) {
        /* Luigi's player is the game's first controller; Mario's the second (his guards).
         * The computer's side: the first reads nothing (its moves are its own) */
#define SWAP(f)                 \
    do {                        \
        __typeof__(gp->f[0]) t = gp->f[0]; \
        gp->f[0] = computer(1) ? 0 : gp->f[1]; \
        gp->f[1] = t;           \
    } while (0)
        SWAP(button);
        SWAP(buttonNew);
        SWAP(buttonRepeat);
        SWAP(buttonRepeatDelay);
        SWAP(buttonUp);
        SWAP(dirs);
        SWAP(dirsNew);
        SWAP(dirsRepeat);
        SWAP(dirsRepeatDelay);
        SWAP(stickX);
        SWAP(stickY);
        SWAP(substickX);
        SWAP(substickY);
        SWAP(triggerLeft);
        SWAP(triggerRight);
#undef SWAP
        if (computer(1)) {
            /* its own presses and stick (a Star Power's game) */
            PortVersusCpuPad pad;
            portVersusCpuSacPad(&pad);
            gp->buttonNew[0] |= pad.press;
            gp->button[0] |= pad.press;
            gp->dirsNew[0] |= pad.dirs;
            gp->dirs[0] |= pad.dirs;
            gp->stickX[0] = (s8)pad.stickX;
            gp->stickY[0] = (s8)pad.stickY;
        }
    }
    return 1;
}

/* $TTYD_VERSUS_WATCH (tests): a fight whose battle sequence hasn't moved for
 * a while has its state printed: the sequences, the acting unit, the menu,
 * the action command, the units' statuses and every running event */
static void watchFight(void) {
    static u32 sLastSeq[8];
    static int sSame;
    static int sWatch = -1;
    BattleWork* wp = _battleWorkPointer;
    int i, moved = 0;
    if (sWatch < 0) {
        sWatch = getenv("TTYD_VERSUS_WATCH") != NULL;
    }
    if (!sWatch || !fight()) {
        sSame = 0;
        return;
    }
    for (i = SEQ_INIT; i <= SEQ_END; i++) {
        const u32 v = (u32)BattleGetSeq(wp, (BattleSequence)i);
        moved |= v != sLastSeq[i];
        sLastSeq[i] = v;
    }
    if (moved) {
        sSame = 0;
        return;
    }
    if (++sSame % 1800 != 0) {
        return;
    }
    {
        EventWork* ew = evtGetWork();
        printf("[versus] watch: %d frames still; seq", sSame);
        for (i = SEQ_INIT; i <= SEQ_END; i++) {
            printf(" %d:%08x", i, (unsigned)sLastSeq[i]);
        }
        printf("; side %d active %d menu state %d flags %08x acmain %p\n", sSide, (int)wp->activeUnitId,
               (int)wp->commandMenu.state, (unsigned)wp->flags, (void*)wp->actionCommands.maincb);
        for (i = 0; i < BATTLE_UNIT_MAX; i++) {
            const BattleUnit* u = BattleGetUnitPtr(wp, i);
            if (u != NULL) {
                printf("[versus] watch: unit %d kind %d all %d hp %d flags %08x move %d stop %d sleep %d freeze %d "
                       "dizzy %d conf %d\n",
                       i, (int)u->currentKind, (int)u->alliance, (int)u->currentHp, (unsigned)u->flags,
                       (int)(s8)u->moveState, (int)u->stopTurns, (int)u->sleepTurns, (int)u->freezeTurns,
                       (int)u->dizzyTurns, (int)u->confusionTurns);
            }
        }
        for (i = 0; ew != NULL && i < ew->count; i++) {
            const EventEntry* e = &ew->entries[i];
            if (e->flags & 1) {
                printf("[versus] watch: event %d id %d flags %02x op %d prio %d unit %d userfunc %p cmd %p name %s\n", i,
                       (int)e->eventId, e->flags, (int)e->opcode, e->priority, (int)e->unitId, (void*)e->userfunc,
                       e->currCommand, e->name != NULL ? e->name : "-");
            }
        }
        fflush(stdout);
    }
}

/* Each frame (after marioStMain): a start asked from the page, once in the
 * field; the end of a fight once back in the field; a Game Over or the title
 * ends one. */
/* back in the room the fight was started in (a map change with no entrance: the room's default, 0,0,0):
   Mario and his partner where he stood when it began, once he's free (modes_aurora.c's returnToSpot) */
static void returnToSpot(int seq) {
    PartyEntry* party;
    int i;
    if (!sReturnPosAsked || seq != SEQ_GAME || seqCheckSeq() || gp == NULL || gp->inBattle) {
        return;
    }
    if (strcmp(gp->currentMapName, sReturnMap) != 0) {
        sReturnPosAsked = 0; /* (somewhere else: a Game Over's file loaded, a warp) */
        return;
    }
    if (!marioChkCtrl()) {
        return;
    }
    sReturnPosAsked = 0;
    marioGetPtr()->position = sReturnPos;
    for (i = 0; i < 2; i++) {
        if ((party = partyGetPtr(i == 0 ? partyCtrlNo : 1)) != NULL) {
            party->position = sReturnPos;
        }
    }
    printf("[versus] back at %.0f %.0f %.0f in %s\n", sReturnPos.x, sReturnPos.y, sReturnPos.z, sReturnMap);
    fflush(stdout);
}

static void frameHook(void) {
    const int seq = seqGetSeq();
    static int sTested;
    watchFight();
    /* $TTYD_VERSUS_TEST: a fight with the set-up as it is, $TTYD_MODE_TEST_FRAME game frames (default 700) after
     * the $TTYD_MAP warp settled (tests; game frames, not wall time, which a loaded machine's slow run outlasted);
     * "ladder": the ladder */
    static int sTestFrames;
    if (!sTested && getenv("TTYD_VERSUS_TEST") != NULL && portWarpSettled()) {
        sTestFrames++;
    }
    if (!sTested && getenv("TTYD_VERSUS_TEST") != NULL &&
        sTestFrames >= (getenv("TTYD_MODE_TEST_FRAME") != NULL && atoi(getenv("TTYD_MODE_TEST_FRAME")) > 0
                            ? atoi(getenv("TTYD_MODE_TEST_FRAME"))
                            : 700) &&
        seq == SEQ_GAME && gp != NULL && !gp->inBattle) {
        const char* why = NULL;
        const int ladder = strcmp(getenv("TTYD_VERSUS_TEST"), "ladder") == 0;
        sTested = 1;
        if (!(ladder ? portVersusLadderStart(&why) : portVersusStart(&why))) {
            printf("[versus] test not started: %s\n", why);
        }
    }
    /* (a start held while the last fight's end still has Mario in the ring or a map change is on its way: the
       ring's words must go back first, unloadPost; startRefused's check ran on another thread) */
    if (!(sState == STATE_OVER && gp != NULL && versusMap(gp->currentMapName)) && !seqCheckSeq() &&
        __atomic_exchange_n(&sAsked, 0, __ATOMIC_SEQ_CST)) {
        sState = STATE_ASKED;
        printf("[versus] asked (seq %d, system level %d)\n", seq, (int)marioStGetSystemLevel());
        fflush(stdout);
    }
    /* (once the Start menu has closed: a map change under it left the game held, the fight never starting) */
    if (sState == STATE_ASKED && seq == SEQ_GAME && gp != NULL && !gp->inBattle && marioStGetSystemLevel() == 0) {
        snprintf(sReturnMap, sizeof(sReturnMap), "%s", gp->currentMapName);
        sReturnPos = marioGetPtr()->position;
        sReturnPosAsked = 0; /* (asked once the fight is over: returnToSpot) */
        fileWordsTake();
        sState = STATE_GOING;
        sStage = fightStage();
        printf("[versus] to %s (back to %s after)\n", kStages[sStage].map, sReturnMap);
        fflush(stdout);
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, kStages[sStage].map, NULL);
    }
    abortFrame(seq);
    if ((sState == STATE_FIGHT || sState == STATE_GOING) && (seq == SEQ_GAME_OVER || seq == SEQ_TITLE)) {
        restorePouch();
        showdownStop(seq == SEQ_TITLE ? "the title" : "a Game Over");
        sState = STATE_NONE;
        if (sLadder > 0) {
            sLadderLast = sLadder - 1;
            sLadder = 0;
        }
    }
    if (sState == STATE_OVER && seq == SEQ_GAME && gp != NULL && !versusMap(gp->currentMapName)) {
        sState = STATE_NONE; /* (the words went back as the ring was left: unloadPost) */
        sReturnPosAsked = 1;
    }
    returnToSpot(seq);
}

/* _unload (seq_mapchange.c), after: the ring left, its area's own writes made (its ranking, as it was left),
 * the return room not yet loaded. The file's words go back here: done on the first frame back in the field, it
 * was after the return room's entry scripts, and rolled back what they had just set (a first-entry flag, a
 * scene's story step) under them. */
static void unloadPost(const char* prevMap, const char* nextMap, const char* bero) {
    (void)bero;
    if (sState == STATE_OVER && gp != NULL && prevMap != NULL && versusMap(prevMap) &&
        (nextMap == NULL || !versusMap(nextMap))) {
        fileWordsBack("leaving the ring");
    }
}

void portVersusRegisterMaps(void) {
    int i;
    for (i = 0; i < PORT_VERSUS_STAGES; i++) {
        portModsAddHostMap(kStages[i].map, versus_map_init, kStages[i].files);
    }
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(1, kSlot__unload, (void*)unloadPost);
    portModHostAddHook(0, kSlot_BattleGetMarioPtr, (void*)marioPre);
    portModHostAddHook(0, kSlot_BattleGetPartyPtr, (void*)partyPre);
    portModHostAddHook(0, kSlot_BtlUnit_Entry, (void*)entryPre);
    portModHostAddHook(1, kSlot_Btl_UnitSetup, (void*)unitSetupPost);
    portModHostAddHook(0, kSlot_BattleInformationSetParty, (void*)setPartyPre);
    portModHostAddHook(1, kSlot_BattleSetSeq, (void*)setSeqPost);
    portModHostAddHook(1, kSlot_BattleIncSeq, (void*)incSeqPost);
    portModHostAddHook(0, kSlot_BtlUnit_GetACPossibility, (void*)acPossiblePre);
    portModHostAddHook(0, kSlot_BattleCheckDamage, (void*)checkDamagePre);
    portModHostAddHook(0, kSlot_statusWinMain, (void*)statusWinPre);
    portModHostAddHook(1, kSlot_statusWinMain, (void*)statusWinPost);
    portModHostAddHook(0, kSlot_BattleStoreExp, (void*)storeExpPre);
    portModHostAddHook(0, kSlot_BattleCommandInit, (void*)commandInitPre);
    portModHostAddHook(0, kSlot_BattleCommandInput, (void*)commandInputPre);
    portModHostAddHook(0, kSlot_BattleActionCommandCheckDefence, (void*)defencePre);
    portModHostAddHook(0, kSlot_BattleActionCommandStart, (void*)acStartPre);
}
