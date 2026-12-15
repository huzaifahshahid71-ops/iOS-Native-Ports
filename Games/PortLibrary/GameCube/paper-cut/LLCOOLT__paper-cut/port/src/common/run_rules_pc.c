/* Run rules (port/include/port/run_rules.h): no level-ups, one partner only, no badges, and partner permadeath
 * with its first-partner and fresh-seed rules.
 *
 * The file's record is five save words (PORT_GSW_RUN_RULES_*):
 *   +0 the partners gone under permadeath (bit per party id 1..7)
 *   +1 the partners benched by the first-partner rule (joined, with that rule on, in a chapter that had its first
 *      partner already)
 *   +2 +3 the chapters (0 the prologue .. 8) whose first partner joined (u16, bit per chapter)
 *   +4 0x80 once the record is the file's (set at its first frame), | 0x40 while the one-partner rule is on, | the
 *      file's one partner (party id; 0 none yet)
 * A file met part way (from before this feature, or loaded with the rules off) starts its record there: every
 * partner it has then may fight. The one partner is fixed as the one-partner rule is turned on (seen on, the file
 * loaded with it or a new game): the one out then (or the first it has; none yet: the next to join), and forgotten
 * as the rule is turned off.
 *
 * Permadeath: a battle's knocked-out partners (the one out at 0 HP, another at 0 HP in the pouch that had HP at
 * the battle's start) are noted while it runs, and gone once Mario's side leaves it standing (a Game Over, a retry
 * or a state loaded forgets them: the save words come back as they were). Each gone partner gets a goodbye card.
 *
 * Tests: "[runrules] ..." lines; $TTYD_RUNRULES_KO=<party id> knocks that partner out at the next battle's start. */
#include "port/run_rules.h"
#include "port/discover.h"
#include "port/gameplus.h"
#include "port/mode_lending.h"
#include "port/open_world.h"
#include "port/replay.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/fadedrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "icon_ids.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void portRandoNewSeed(void); /* port/archipelago/ttyd_rando.h (C linkage) */

_Static_assert(PORT_GSW_RUN_RULES_LAST - PORT_GSW_RUN_RULES_FIRST + 1 == 5, "the run rules' five save words");

/* a mode's lent pouch (port/mode_lending.h; the modes are the Aurora build's: none on the headless one) */
static int lentPouch(void) {
#ifdef TTYD_BACKEND_AURORA
    return (portModeLending() & PORT_LEND_POUCH) != 0;
#else
    return 0;
#endif
}

#define W_GONE (PORT_GSW_RUN_RULES_FIRST + 0)
#define W_BENCHED (PORT_GSW_RUN_RULES_FIRST + 1)
#define W_CHAPTERS (PORT_GSW_RUN_RULES_FIRST + 2)
#define W_ONE (PORT_GSW_RUN_RULES_FIRST + 4)
#define KNOWN 0x80
#define ONE_RULED 0x40 /* the one-partner rule on, its partner fixed (oneRuleFrame) */
#define PARTNERS 7
#define NOTICE_FRAMES 330
#define MAX_NOTICES 4

/* --- the rules --- */

static int rule(const char* key) {
    if (gp == NULL || portReplayActive() || portStateSyncCopyHeld() || lentPouch()) {
        return 0; /* (a replay's, an online guest's or a mode's lent party is nobody's run) */
    }
    return portChallenge(key) != 0;
}

int portRunRulesNoLevels(void) {
    return rule("challenge_no_levels");
}

int portRunRulesNoBadges(void) {
    return rule("challenge_no_badges");
}

int portRunRulesOnePartner(void) {
    return rule("challenge_one_partner");
}

int portRunRulesPermadeath(void) {
    return rule("challenge_permadeath");
}

static int firstPartnerRule(void) {
    return portRunRulesPermadeath() && rule("challenge_first_partner");
}

/* --- the record --- */

static int known(void) {
    return gp != NULL && (swByteGet(W_ONE) & KNOWN) != 0;
}

int portRunRulesGone(void) {
    return known() ? swByteGet(W_GONE) & 0xFE : 0;
}

int portRunRulesBenched(void) {
    return known() ? swByteGet(W_BENCHED) & 0xFE : 0;
}

int portRunRulesOne(void) {
    return known() ? swByteGet(W_ONE) & 7 : 0;
}

static int chaptersWithFirst(void) {
    return swByteGet(W_CHAPTERS) | (swByteGet(W_CHAPTERS + 1) << 8);
}

static void setChaptersWithFirst(int mask) {
    swByteSet(W_CHAPTERS, mask & 0xFF);
    swByteSet(W_CHAPTERS + 1, (mask >> 8) & 0xFF);
}

int portRunRulesPartnerMayFight(int partner) {
    const int bit = 1 << partner;
    if (partner < 1 || partner > PARTNERS || !known()) {
        return 1;
    }
    if (portRunRulesPermadeath() && (portRunRulesGone() & bit)) {
        return 0;
    }
    if (firstPartnerRule() && (portRunRulesBenched() & bit)) {
        return 0;
    }
    if (portRunRulesOnePartner() && portRunRulesOne() != 0 && portRunRulesOne() != partner) {
        return 0;
    }
    return 1;
}

/* the partners joined (bit per party id) */
static int joinedMask(void) {
    const PouchData* p = pouchGetPtr();
    int m = 0, i;
    for (i = 1; p != NULL && i <= PARTNERS; i++) {
        if (p->partyData[i].flags & POUCH_PARTY_FLAG_JOINED) {
            m |= 1 << i;
        }
    }
    return m;
}

/* the chapter being played: the open world's the room reads, else the chapters ended so far */
static int chapterNow(void) {
    static const short kEnd[9] = {
        STORY_STG0_END_TO_STAGE_1,      STORY_STG1_END_TO_STAGE_2,         STORY_STG2_END_TO_GLITZVILLE,
        STORY_STG3_END_TO_STAGE_4,      STORY_STG4_END_OFF_TO_THE_KEYS,    STORY_STG5_END_THE_TRAIN_LEAVES,
        STORY_STG6_END_ULTRA_HAMMER,    STORY_STG7_END_TO_THE_LAST_DUNGEON, STORY_STG8_END_AFTER_THE_BATTLE,
    };
    const int story = swByteGet(GSW_STORY_PROGRESS);
    int c = 0;
    if (portOpenOn() && portOpenTrack() > 0) {
        return portOpenTrack();
    }
    while (c < 8 && story >= kEnd[c]) {
        c++;
    }
    return c;
}

/* the partner's name, in the game's encoding */
static const char* partnerName(int partner) {
    static const char* const kTag[PARTNERS + 1] = {NULL,          "name_party0", "name_party1", "name_party2",
                                                   NULL,          "name_party4", "name_party5", "name_party6"};
    const char* s;
    if (partner == 4) {
        return pouchGetYoshiName();
    }
    s = partner >= 1 && partner <= PARTNERS && kTag[partner] != NULL ? msgSearch(kTag[partner]) : NULL;
    return s != NULL ? s : "?";
}

static int partnerIcon(int partner) {
    static const int kIcon[PARTNERS + 1] = {-1, ICON_155, ICON_156, ICON_157, ICON_158, ICON_15F, ICON_160, ICON_161};
    return partner >= 1 && partner <= PARTNERS ? kIcon[partner] : -1;
}

/* --- the notices --- */

static struct {
    char text[320];
    int icon;
} sNotice[MAX_NOTICES];
static int sNotices, sNoticeAge;

static void notice(int icon, const char* title, const char* body) {
    if (sNotices >= MAX_NOTICES) {
        return;
    }
    snprintf(sNotice[sNotices].text, sizeof(sNotice[0].text), "%s\n%s", title, body);
    sNotice[sNotices].icon = icon;
    sNotices++;
    printf("[runrules] notice: %s: %s\n", title, body);
    fflush(stdout);
}

static void noticeFrame(void) {
    if (sNotices == 0) {
        return;
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME || winCheck() || !fadeIsFinish()) {
        if (sNoticeAge > 0) {
            sNoticeAge = NOTICE_FRAMES; /* (a menu or a scene over it: on to the next) */
        } else {
            return;
        }
    }
    if (++sNoticeAge > NOTICE_FRAMES) {
        memmove(&sNotice[0], &sNotice[1], (size_t)(sNotices - 1) * sizeof(sNotice[0]));
        sNotices--;
        sNoticeAge = 0;
        return;
    }
    portUiPostNoticeIcon("run-rules", PORT_UI_AT_TOP, PORT_UI_TITLED | PORT_UI_SOUND, sNotice[0].icon,
                         sNotice[0].text);
}

/* --- a battle's start --- */

int portRunRulesBattleParty(int partner) {
    static int sToldMask;
    if (partner < 1 || partner > PARTNERS || portRunRulesPartnerMayFight(partner)) {
        return partner;
    }
    printf("[runrules] battle: partner %d may not fight (gone %d, benched %d, one %d): Mario alone\n", partner,
           portRunRulesGone(), portRunRulesBenched(), portRunRulesOne());
    fflush(stdout);
    if (!(sToldMask & (1 << partner))) {
        char body[240];
        sToldMask |= 1 << partner;
        snprintf(body, sizeof(body), portTrGame("%s can't fight under your rules, so Mario fights alone. Take out a "
                                                "partner who still may."),
                 partnerName(partner));
        notice(partnerIcon(partner), portTrGame("Challenges"), body);
    }
    return 0;
}

/* --- the frame --- */

static int sKnownFile;     /* the record read for the file in play */
static int sLastJoined;    /* the partners joined as last seen */
static int sAliveAtStart;  /* a battle's partners with HP at its start */
static int sKnockedOut;    /* knocked out in the battle running (gone once Mario's side leaves it) */
static int sInBattle;
static int sBadgesTold;

/* the record begun: on a new file from nothing, on one met part way from what it has now */
static void recordBegin(void) {
    const int joined = joinedMask();
    const int story = swByteGet(GSW_STORY_PROGRESS);
    swByteSet(W_GONE, 0);
    swByteSet(W_BENCHED, 0);
    setChaptersWithFirst(joined != 0 ? 1 << chapterNow() : 0);
    swByteSet(W_ONE, KNOWN); /* (the one partner: fixed as its rule is on, oneRuleFrame) */
    printf("[runrules] record begun at story %d: partners %d\n", story, joined);
    if (story == 0 && portRunRulesPermadeath() && rule("challenge_fresh_seed")) {
        portRandoNewSeed(); /* (this file has its seed: the next one draws another) */
        printf("[runrules] a fresh seed drawn for the next new file\n");
    }
    fflush(stdout);
}

/* The one-partner rule seen turned on (or a file loaded with it on): its partner fixed now, the one out (or the
 * first joined; none yet: the next to join), not whoever was out when the file was first seen with it off. Seen
 * turned off: forgotten (turned on again, fixed again from the one out then). */
static void oneRuleFrame(void) {
    const int w = swByteGet(W_ONE);
    const int on = portRunRulesOnePartner();
    if (on && !(w & ONE_RULED)) {
        const int joined = joinedMask();
        const int out = marioGetParty(); /* (the partner out, when one is) */
        int one = out >= 1 && out <= PARTNERS && (joined & (1 << out)) ? out : 0, i;
        for (i = 1; one == 0 && i <= PARTNERS; i++) {
            if (joined & (1 << i)) {
                one = i;
            }
        }
        swByteSet(W_ONE, KNOWN | ONE_RULED | one);
        printf("[runrules] one partner on: the file's one partner %d\n", one);
        fflush(stdout);
    } else if (!on && (w & ONE_RULED)) {
        swByteSet(W_ONE, KNOWN);
        printf("[runrules] one partner off: the file's one partner forgotten\n");
        fflush(stdout);
    }
}

/* a partner joined: the file's one partner if the rule is on and it has none, and the first-partner rule's bench
   (only while that rule is on: one joined with it off may fight if it is turned on later) */
static void joined(int partner) {
    const int chapter = chapterNow();
    const int chapters = chaptersWithFirst();
    if (portRunRulesOnePartner() && portRunRulesOne() == 0) {
        swByteSet(W_ONE, (swByteGet(W_ONE) & ~7) | partner);
        printf("[runrules] partner %d joined: the file's one partner\n", partner);
    }
    if (!(chapters & (1 << chapter))) {
        setChaptersWithFirst(chapters | (1 << chapter));
        printf("[runrules] partner %d joined: chapter %d's first partner\n", partner, chapter);
    } else if (firstPartnerRule()) {
        char body[240];
        swByteSet(W_BENCHED, swByteGet(W_BENCHED) | (1 << partner));
        printf("[runrules] partner %d joined in chapter %d, which has its first partner: benched\n", partner, chapter);
        snprintf(body, sizeof(body), portTrGame("%s joined, but this chapter's first partner came before. Only "
                                                "each chapter's first partner may fight."),
                 partnerName(partner));
        notice(partnerIcon(partner), portTrGame("Partner permadeath"), body);
    }
    fflush(stdout);
}

static void battleFrame(void) {
    BattleWork* wp = _battleWorkPointer;
    const PouchData* p = pouchGetPtr();
    int i;
    if (!sInBattle) {
        sInBattle = 1;
        sKnockedOut = 0;
        sAliveAtStart = 0;
        for (i = 1; i <= PARTNERS; i++) {
            if ((p->partyData[i].flags & POUCH_PARTY_FLAG_JOINED) && p->partyData[i].currentHP > 0) {
                sAliveAtStart |= 1 << i;
            }
        }
    }
    if (wp != NULL) {
        BattleUnit* unit = BattleGetPartyPtr(wp);
        const char* test = getenv("TTYD_RUNRULES_KO");
        if (unit != NULL) {
            const int id = BattleTransPartyId(unit->currentKind);
            if (test != NULL && atoi(test) == id && unit->currentHp > 0) {
                static int sTestDone;
                if (!sTestDone) {
                    sTestDone = 1;
                    unit->currentHp = 0; /* (tests: the partner out knocked out) */
                    printf("[runrules] tests: partner %d knocked out\n", id);
                }
            }
            if (id >= 1 && id <= PARTNERS && (sAliveAtStart & (1 << id)) && unit->currentHp <= 0 &&
                !(sKnockedOut & (1 << id))) {
                sKnockedOut |= 1 << id;
                printf("[runrules] partner %d knocked out in battle\n", id);
                fflush(stdout);
            }
        }
    }
    for (i = 1; i <= PARTNERS; i++) {
        if ((sAliveAtStart & (1 << i)) && p->partyData[i].currentHP <= 0 && !(sKnockedOut & (1 << i))) {
            sKnockedOut |= 1 << i;
            printf("[runrules] partner %d knocked out in battle (swapped out)\n", i);
            fflush(stdout);
        }
    }
}

/* the battle left with Mario's side standing: its knocked-out partners gone */
static void battleLeft(void) {
    int i;
    sInBattle = 0;
    if (sKnockedOut == 0 || !portRunRulesPermadeath()) {
        sKnockedOut = 0;
        return;
    }
    for (i = 1; i <= PARTNERS; i++) {
        if ((sKnockedOut & (1 << i)) && !(portRunRulesGone() & (1 << i))) {
            char body[240];
            swByteSet(W_GONE, swByteGet(W_GONE) | (1 << i));
            printf("[runrules] partner %d gone (permadeath)\n", i);
            snprintf(body, sizeof(body), portTrGame("%s was knocked out and goes home for the rest of this file. "
                                                    "Thank you for everything!"),
                     partnerName(i));
            notice(partnerIcon(i), portTrGame("Goodbye"), body);
            portDiscoverUsed("partner_permadeath");
        }
    }
    sKnockedOut = 0;
    fflush(stdout);
}

/* the retry slot put back (battle_aids_pc.c portBattleRetryLoaded): a battle retried from its start (or a Game
   Over's retry point) is a new try, so the partners knocked out in the try left behind are not gone; the battle
   counts its own again from its start (battleFrame, as a battle met for the first time) */
void portRunRulesRetried(void) {
    if (sKnockedOut != 0) {
        printf("[runrules] retry: partners knocked out in the try left behind forgotten (0x%X)\n", sKnockedOut);
        fflush(stdout);
    }
    sKnockedOut = 0;
    sInBattle = 0;
}

/* No badges turned on with badges worn: they come off (out of menus and scenes) */
static void badgesFrame(void) {
    PouchData* p = pouchGetPtr();
    int i, worn = 0;
    if (!portRunRulesNoBadges()) {
        sBadgesTold = 0;
        return;
    }
    for (i = 0; i < MAX_BADGES; i++) {
        if (p->equippedBadges[i] != 0) {
            pouchUnEquipBadgeIndex(i);
            worn++;
        }
    }
    if (worn > 0) {
        pouchReviseMarioParam();
        pouchRevisePartyParam();
        printf("[runrules] no badges: %d taken off\n", worn);
        fflush(stdout);
        if (!sBadgesTold) {
            sBadgesTold = 1;
            notice(-1, portTrGame("Challenges"), portTrGame("No badges: the badges you wore were taken off."));
        }
    }
}

void portRunRulesFrame(void) {
    const SequenceType seq = seqGetSeq();
    int now, i;
    if (gp == NULL || seq == SEQ_TITLE || seq == SEQ_LOAD || seq == SEQ_LOGO || seq == SEQ_GAME_OVER ||
        pouchGetPtr() == NULL || portReplayActive() || portStateSyncCopyHeld()) {
        sKnownFile = 0;
        sInBattle = 0;
        sKnockedOut = 0; /* (a Game Over forgets the battle's: the save comes back as it was) */
        if (seq == SEQ_TITLE || seq == SEQ_LOAD) {
            sNotices = 0;
        }
        return;
    }
    if (seq == SEQ_BATTLE) {
        if (!sKnownFile && known() && !lentPouch()) {
            /* a battle met with the file not yet seen in the field: Retry on Game Over's point put back in a battle
               (the Game Over forgot the file). Its record is there: the battle's knock-outs count */
            sKnownFile = 1;
            sLastJoined = joinedMask();
            sInBattle = 0;
        }
        if (sKnownFile) {
            battleFrame();
        }
        return;
    }
    if (seq != SEQ_GAME) {
        return;
    }
    if (lentPouch()) {
        sInBattle = 0;
        sKnockedOut = 0;
        return;
    }
    if (!sKnownFile) {
        if (!known()) {
            recordBegin();
        }
        sKnownFile = 1;
        oneRuleFrame();
        sLastJoined = joinedMask();
        sInBattle = 0;
        return;
    }
    if (sInBattle) {
        battleLeft();
    }
    oneRuleFrame();
    now = joinedMask();
    for (i = 1; i <= PARTNERS; i++) {
        if ((now & ~sLastJoined) & (1 << i)) {
            joined(i);
        }
    }
    sLastJoined = now;
    if (!winCheck() && fadeIsFinish()) {
        badgesFrame();
    }
    if (portRunRulesPermadeath() || portRunRulesOnePartner() || portRunRulesNoLevels() || portRunRulesNoBadges()) {
        static int sTold;
        if (!sTold) {
            sTold = 1;
            portDiscoverUsed(portRunRulesPermadeath() ? "partner_permadeath" : "more_rules");
        }
    }
    noticeFrame();
}
