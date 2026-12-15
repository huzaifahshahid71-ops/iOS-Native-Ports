/* Field studies at Professor Frankly's (port/include/port/field_study.h): the Tattle Log's missing foes, each met
 * on a stage of its own area, from the area's own battle table. */
#include "port/field_study.h"
#include "port/labs.h"
#include "port/achievements.h"
#include "port/discover.h"
#include "port/game_tables.h"
#include "port/heads_up.h"
#include "port/mode_leave.h"
#include "port/mod_host.h"
#include "port/mods.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "data/mapdata.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <string.h>

void npcSetupBattleInfo(NpcEntry* npc, NpcSetupBattleInfo* setup); /* npcdrv.c */
extern BattleUnitType* battle_monosiri_same_tbl[];                 /* battle_monosiri.c */

#define FOE "pc_fs_foe"
#define THESIS_KEY "frankly_thesis" /* the plaque's counter: 1 once the thesis is given */
#define THESIS_BADGE ITEM_PEEKABOO

int portFieldStudyOn(void) {
    const int* v = portSettingsDeclare("field_study", 0, 0, 1);
    /* (its Experimental tag too: $TTYD_LABS=none turns it off) */
    return portLabOn("field_study") && v != NULL && *v != 0;
}

/* the areas a study can go to: the stage's ground (a map of the area: its REL and battle table load with it) */
static const struct {
    const char* area;
    const char* map; /* the mode's own map */
    const char* files;
} kStages[] = {
    {"aji", "aji_fs", "aji_00"}, {"bom", "bom_fs", "bom_00"}, {"dou", "dou_fs", "dou_00"}, {"eki", "eki_fs", "eki_00"},
    {"gon", "gon_fs", "gon_11"}, {"gor", "gor_fs", "gor_00"}, {"gra", "gra_fs", "gra_00"}, {"hei", "hei_fs", "hei_10"},
    {"jin", "jin_fs", "jin_04"}, {"jon", "jon_fs", "jon_00"}, {"las", "las_fs", "las_26"}, {"moo", "moo_fs", "moo_00"},
    {"mri", "mri_fs", "mri_20"}, {"muj", "muj_fs", "muj_12"}, {"pik", "pik_fs", "pik_00"}, {"rsh", "rsh_fs", "rsh_06_a"},
    {"tik", "tik_fs", "tik_02"}, {"tou", "tou_fs", "tou_03"}, {"win", "win_fs", "win_00"},
};
#define STAGES ((int)(sizeof(kStages) / sizeof(kStages[0])))

static int stageOf(const char* area) {
    int i;
    for (i = 0; area != NULL && i < STAGES; i++) {
        if (strcmp(kStages[i].area, area) == 0) {
            return i;
        }
    }
    return -1;
}

/* --- the Tattle Log's entries: each its first unit with that log text ---------------------------------------- */

static const char* logTag(int unit) {
    const TattleEntry* t = unit > 0 && unit < UNIT_MAX ? battleGetUnitMonosiriPtr(unit) : NULL;
    return t != NULL && t->tattleLogTag != NULL && t->tattleLogTag[0] != '\0' ? t->tattleLogTag : NULL;
}

static int firstOfEntry(int unit) {
    const char* tag = logTag(unit);
    int u;
    for (u = 1; tag != NULL && u < unit; u++) {
        const char* t = logTag(u);
        if (t != NULL && strcmp(t, tag) == 0) {
            return 0;
        }
    }
    return tag != NULL;
}

/* the entry (any unit with its text) is in the log */
static int entryHas(int unit) {
    const char* tag = logTag(unit);
    int u;
    for (u = 1; tag != NULL && u < UNIT_MAX; u++) {
        const char* t = logTag(u);
        if (t != NULL && strcmp(t, tag) == 0 && portTattleLogHas(u)) {
            return 1;
        }
    }
    return 0;
}

/* a unit of the entry a study can show (an ordinary fight in a stage's area), or 0 */
static int studyUnit(int unit, int* stage) {
    const char* tag = logTag(unit);
    int u;
    for (u = 1; tag != NULL && u < UNIT_MAX; u++) {
        const char* t = logTag(u);
        int s;
        if (t != NULL && strcmp(t, tag) == 0 && (s = stageOf(portEnemyFightArea(u))) >= 0) {
            *stage = s;
            return u;
        }
    }
    return 0;
}

/* the log's missing entries: those a study can show (and the first), and the rest (the bosses') */
static int missing(int* first, int* firstStage, int* others) {
    int u, n = 0, stage;
    *first = 0;
    *others = 0;
    for (u = 1; u < UNIT_MAX; u++) {
        int su;
        if (!firstOfEntry(u) || entryHas(u)) {
            continue;
        }
        if ((su = studyUnit(u, &stage)) != 0) {
            if (n++ == 0) {
                *first = su;
                *firstStage = stage;
            }
        } else {
            (*others)++;
        }
    }
    return n;
}

/* a unit Tattled as the game does it (its "same" group with it), outside a battle */
static void logUnit(int kind) {
    int i, j, k;
    for (i = 0; battle_monosiri_same_tbl[i] != NULL; i++) {
        const BattleUnitType* g = battle_monosiri_same_tbl[i];
        for (j = 0; g[j] != UNIT_NULL; j++) {
            if (g[j] == kind) {
                for (k = 0; g[k] != UNIT_NULL; k++) {
                    swSet(g[k] + GSWF_TATTLE_BASE);
                }
                return;
            }
        }
    }
    swSet(kind + GSWF_TATTLE_BASE);
}

/* --- the study under way ----------------------------------------------------------------------------------- */

static int sAsk;               /* a study asked at the talk's end: its unit */
static int sAskStage;
static int sUnit, sStage = -1; /* the study under way (sStage -1 none) */
static char sReturn[16];
static Vec sReturnAt;
static int sReturning;

int portFieldStudyActive(void) {
    return sStage >= 0;
}

static int allowed(void) {
    return portFieldStudyOn() && gp != NULL && swByteGet(0) >= STORY_STG8_END_AFTER_THE_BATTLE && !portReplayActive() &&
           !portStateSyncOn() && portModeLeaveName() == NULL;
}

static void goBack(void) {
    sStage = -1;
    sReturning = 1;
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sReturn[0] != '\0' ? sReturn : "gor_02", NULL);
}

static NpcSetupBattleInfo sInfo;
static NpcBattleSelect sSelect[2];

static int groupHas(const BattleGroupSetup* g, int unit) {
    int k;
    for (k = 0; g != NULL && k < g->numEnemies; k++) {
        const BattleUnitKind* kind = g->enemyData[k].unitKindParams;
        if (kind != NULL && (int)kind->unitType == unit) {
            return 1;
        }
    }
    return 0;
}

/* the area's first fight with the unit in it: its table entry and its select, 0 none */
static int findFight(const NpcSetupBattleInfo* tbl, const NpcSetupBattleInfo** info, const NpcBattleSelect** sel) {
    int i, j;
    for (i = 0; tbl != NULL && tbl[i].name != NULL && i < 400; i++) {
        const NpcBattleSelect* lists[2] = {tbl[i].select, tbl[i].altSelect};
        int l;
        for (l = 0; l < 2; l++) {
            for (j = 0; lists[l] != NULL && lists[l][j].weight != 0 && j < 16; j++) {
                if (groupHas(lists[l][j].groupSetup, sUnit)) {
                    *info = &tbl[i];
                    *sel = &lists[l][j];
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* in: the stand-in's name; out: 1 when the battle is set */
USER_FUNC(evt_fs_fight) {
    EvtWord* args = event->args;
    NpcEntry* npc = npcNameToPtr_NoAssert((const char*)evtGetValue(event, args[0]));
    const NpcSetupBattleInfo* info = NULL;
    const NpcBattleSelect* sel = NULL;
    AreaData* ad;
    (void)isFirstCall;
    evtSetValue(event, args[1], 0);
    if (sStage < 0 || npc == NULL || strcmp(gp->currentMapName, kStages[sStage].map) != 0) {
        /* (a save or state from this room loaded with no study: back to Frankly's) */
        printf("[fieldstudy] in %s with no study: back\n", gp->currentMapName);
        fflush(stdout);
        sReturn[0] = '\0';
        sReturnAt = (Vec){0.0f, 0.0f, 0.0f};
        goBack();
        return EVT_RETURN_DONE;
    }
    ad = areaDataPtr(kStages[sStage].area);
    if (ad == NULL || !findFight((const NpcSetupBattleInfo*)ad->btlSetupTbl, &info, &sel)) {
        printf("[fieldstudy] no fight with unit %d in %s's table: back\n", sUnit, kStages[sStage].area);
        fflush(stdout);
        goBack();
        return EVT_RETURN_DONE;
    }
    sInfo = *info;
    sInfo.fixedItem = 0;
    sInfo.swFlag = -1;
    sInfo.altSelect = NULL;
    sInfo.battleFlags |= NPC_BATTLE_LOSS_OK;
    memset(sSelect, 0, sizeof(sSelect));
    sSelect[0] = *sel;
    sSelect[0].weight = 1;
    sInfo.select = sSelect;
    npcSetupBattleInfo(npc, &sInfo);
    printf("[fieldstudy] unit %d: %s's fight %s (%d foes)\n", sUnit, kStages[sStage].area, info->name != NULL ? "set" : "?",
           sel->groupSetup != NULL ? (int)sel->groupSetup->numEnemies : 0);
    fflush(stdout);
    evtSetValue(event, args[1], 1);
    return EVT_RETURN_DONE;
}

/* in: the result (1 won, 3 lost, 4 fled) */
USER_FUNC(evt_fs_end) {
    const int result = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (result == 1) {
        const BattleGroupSetup* g = sSelect[0].groupSetup;
        int k;
        for (k = 0; g != NULL && k < g->numEnemies; k++) {
            if (g->enemyData[k].unitKindParams != NULL && g->enemyData[k].alliance == 1) {
                logUnit((int)g->enemyData[k].unitKindParams->unitType);
            }
        }
        logUnit(sUnit);
        printf("[fieldstudy] won: unit %d logged\n", sUnit);
    } else {
        printf("[fieldstudy] %s: nothing logged\n", result == 4 ? "fled" : "lost");
    }
    fflush(stdout);
    goBack();
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(fs_fight_evt)
    WAIT_FRAMES(20)
    CALL(evt_npc_entry, STRING(FOE), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING(FOE), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING(FOE), 0, -1000, 0)
    CALL(evt_fs_fight, STRING(FOE), LW(0))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    CALL(evt_npc_battle_start, STRING(FOE))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(0))
    CALL(evt_fs_end, LW(0))
    RETURN
EVT_END()

static EVT_BEGIN(fs_map_init)
    SPAWN_EVENT(fs_fight_evt)
    RETURN
EVT_END()

/* --- Frankly's offer -------------------------------------------------------------------------------------- */

static int sOfferFirst, sOfferStage;

static void say(const char* tag, const char* text, const char* end) {
    char laid[1200];
    snprintf(laid, sizeof(laid), "%s%s", portGameLayout(text, 30, 3), end);
    portModsSetMessage(tag, laid);
}

/* the badge's name, the game's own (its tags out) */
static void badgeName(char* out, size_t size) {
    const char* s = msgSearch(itemDataTable[THESIS_BADGE].name);
    size_t n = 0;
    while (s != NULL && *s != '\0' && n + 1 < size) {
        if (*s == '<' && strchr(s, '>') != NULL) {
            s = strchr(s, '>') + 1;
            continue;
        }
        out[n++] = *s == '\n' ? ' ' : *s;
        s++;
    }
    out[n] = '\0';
}

/* out: 0 nothing to offer (Frankly's talk is all there is), 1 the offer's line and choice set, 2 the thesis now */
USER_FUNC(evt_fs_offer) {
    char text[900], one[400];
    int others, n;
    (void)isFirstCall;
    evtSetValue(event, event->args[0], 0);
    if (!allowed() || portAchievementCounter(THESIS_KEY) > 0) {
        return EVT_RETURN_DONE;
    }
    n = missing(&sOfferFirst, &sOfferStage, &others);
    if (n == 0) {
        char badge[96];
        int got;
        badgeName(badge, sizeof(badge));
        got = pouchGetItem(THESIS_BADGE);
        if (got) {
            /* (no room for the badge: the thesis is offered again at the next talk, so the badge isn't lost) */
            portAchievementCounterAdd(THESIS_KEY, 1);
        }
        snprintf(text, sizeof(text), "%s<p>", portPgTr("Remarkable, Mario! Every foe a field study could show you is in "
                                                       "your Tattle Log. My thesis is finished, and it's dedicated to you!"));
        snprintf(one, sizeof(one), portPgTr(got ? "Take this badge as my thanks: %s." : "I'd give you %s, but you can't carry another badge."), badge);
        strncat(text, one, sizeof(text) - strlen(text) - 1);
        say("pc_fs_line", text, "<k>");
        evtSetValue(event, event->args[0], 2);
        printf("[fieldstudy] the thesis: given (badge %s)\n", got ? "given" : "not carried");
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    snprintf(text, sizeof(text), portPgTr("Mario, my field studies! Your Tattle Log still lacks %d foes I can arrange "
                                          "for you to meet. Shall we study one?"),
             n);
    if (others > 0) {
        snprintf(one, sizeof(one), portPgTr("The other %d only ever turn up in their own big fights."), others);
        strncat(text, "<p>", sizeof(text) - strlen(text) - 1);
        strncat(text, one, sizeof(text) - strlen(text) - 1);
    }
    say("pc_fs_line", text, "<o>");
    portModsSetMessage("pc_fs_rows", "");
    {
        /* (the choice: as postgame_extra_aurora.c makes one) */
        static char sChoice[300];
        const char* a = portPgTr("Study the next one");
        const char* b = portPgTr("Not now");
        int w = (int)portModsMessageWidth(a), wb = (int)portModsMessageWidth(b);
        w = wb > w ? wb : w;
        snprintf(sChoice, sizeof(sChoice), "<select 0 1 %d 70>\n%s\n%s", w + 110 > 440 ? 440 : w + 110, a, b);
        portModsSetMessage("pc_fs_rows", sChoice);
    }
    printf("[fieldstudy] offer: %d to study (next unit %d in %s), %d only in their own fights\n", n, sOfferFirst,
           kStages[sOfferStage].area, others);
    fflush(stdout);
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

/* in: the row (0 study); the reply set */
USER_FUNC(evt_fs_pick) {
    const int row = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (row == 0 && sOfferFirst > 0) {
        sAsk = sOfferFirst;
        sAskStage = sOfferStage;
        say("pc_fs_reply", portPgTr("Splendid! Off you go, and I'll take the notes. Win, and it's in the log!"), "<k>");
        printf("[fieldstudy] asked: unit %d\n", sAsk);
    } else {
        say("pc_fs_reply", portPgTr("Whenever you're ready. The log will wait!"), "<k>");
    }
    fflush(stdout);
    return EVT_RETURN_DONE;
}

EVT_BEGIN(portFieldStudyFrankly)
    CALL(evt_fs_offer, LW(0))
    IF_INT_EQUAL(LW(0), 2)
        CALL(evt_msg_print, 0, STRING("pc_fs_line"), 0, STRING("me"))
    END_IF
    IF_INT_EQUAL(LW(0), 1)
        CALL(evt_msg_print, 0, STRING("pc_fs_line"), 0, STRING("me"))
        CALL(evt_msg_select, 0, STRING("pc_fs_rows"))
        CALL(evt_msg_continue)
        CALL(evt_fs_pick, LW(0))
        CALL(evt_msg_print, 0, STRING("pc_fs_reply"), 0, STRING("me"))
    END_IF
    RETURN
EVT_END()

/* --- the frame ---------------------------------------------------------------------------------------------- */

void portFieldStudyInit(void) {
    int i;
    for (i = 0; i < STAGES; i++) {
        portModsAddHostMap(kStages[i].map, fs_map_init, kStages[i].files);
    }
}

void portFieldStudyFrame(void) {
    if (gp == NULL) {
        return;
    }
    if (sStage >= 0 && (seqGetSeq() == SEQ_GAME_OVER || seqGetSeq() == SEQ_TITLE)) {
        sStage = -1;
        sReturning = 0;
    }
    if (seqGetSeq() != SEQ_GAME || gp->inBattle || seqCheckSeq()) {
        return;
    }
    {
        static int sTold;
        if (!sTold && allowed()) {
            sTold = 1;
            portDiscoverReady("field_study");
        }
    }
    if (sReturning && strcmp(gp->currentMapName, sReturn[0] != '\0' ? sReturn : "gor_02") == 0 && marioGetPtr() != NULL &&
        marioChkCtrl()) {
        sReturning = 0;
        if (sReturnAt.x != 0.0f || sReturnAt.z != 0.0f) {
            marioGetPtr()->position = sReturnAt; /* (back where he stood before Frankly) */
        }
        printf("[fieldstudy] back in %s\n", gp->currentMapName);
        fflush(stdout);
    }
    if (sAsk == 0 || marioStGetSystemLevel() != 0 || !marioChkCtrl()) {
        return;
    }
    sUnit = sAsk;
    sStage = sAskStage;
    sAsk = 0;
    snprintf(sReturn, sizeof(sReturn), "%s", gp->currentMapName);
    sReturnAt = marioGetPtr()->position;
    portDiscoverUsed("field_study");
    printf("[fieldstudy] study: unit %d in %s\n", sUnit, kStages[sStage].map);
    fflush(stdout);
    marioStSystemLevel(0);
    seqSetSeq(SEQ_MAP_CHANGE, kStages[sStage].map, NULL);
}
