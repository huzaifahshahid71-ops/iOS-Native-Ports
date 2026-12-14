/* Pianta Parlor league (port/include/port/side_jobs.h; the setting "parlor_league", Experimental): medals for the
 * Parlor's four games, a weekly target, and the Gold Pianta plaque for a full set. The medals are the file's own
 * flags (PORT_SJF_PARLOR_MEDAL), so a save keeps them; the plaque is the achievements' (its counter's bits copied
 * from the flags). The league's card is read at the Parlor's ranking board, as Mario leaves it (gor_03.c). */
#include "port/side_jobs.h"
#include "side_jobs_int.h"
#include "port/achievements.h"
#include "port/discover.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_yuugijou.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mariost.h"

#include <stdio.h>
#include <string.h>

#define KEY "parlor_league"
#define GAMES 4
#define TIERS 3
#define WEEK_PIANTAS 30
#define ALL_PIANTAS 100

/* the games as evt_yuuranking.c numbers them: 0 Plane, 1 Paper, 2 Tube, 3 Boat */
static const char* const kGame[GAMES] = {"Plane", "Paper", "Tube", "Boat"};
static const char* const kTier[TIERS] = {"bronze", "silver", "gold"};
static const int kPay[TIERS] = {10, 20, 40};
/* each game's result for a medal: the house's own board as yuugijou_init fills it (the US and EU releases, 60 and
 * 50 Hz alike), its fifth, third and first place; the Paper game ranks the lowest first, and its gold is the
 * house's second place (its first, 2, is all but a perfect run) */
static const int kNeed[GAMES][TIERS] = {
    {271230, 325670, 375140}, /* Plane: the distance */
    {138, 18, 5},             /* Paper: lower is better */
    {123820, 131460, 133200}, /* Tube */
    {88400, 91010, 93150},    /* Boat */
};
static const int kUnlock[GAMES] = {GSWF_YUU_PLANE_GAME_UNLOCKED, GSWF_YUU_PAPER_GAME_UNLOCKED,
                                   GSWF_YUU_TUBE_GAME_UNLOCKED, GSWF_YUU_BOAT_GAME_UNLOCKED};

static int meets(int game, int tier, int score, int max) {
    if (game == 1) {
        return score >= 0 && (max <= 0 || score < max) && score <= kNeed[game][tier];
    }
    return score >= kNeed[game][tier];
}

static int has(int game, int tier) {
    return swGet(PORT_SJF_PARLOR_MEDAL + game * TIERS + tier) != 0;
}

static int medals(void) {
    int g, t, n = 0;
    for (g = 0; g < GAMES; g++) {
        for (t = 0; t < TIERS; t++) {
            n += has(g, t);
        }
    }
    return n;
}

/* this week's target: one game (among those this file has unlocked, if any) and a tier, silver or gold */
static void weekTarget(int* game, int* tier) {
    const int week = sjWeek();
    int open[GAMES], n = 0, g;
    for (g = 0; g < GAMES; g++) {
        if (swGet(kUnlock[g])) {
            open[n++] = g;
        }
    }
    *game = n > 0 ? open[(week * 7 + 3) % n] : week % GAMES;
    *tier = 1 + (week / GAMES) % 2;
}

static void addPiantas(int n) {
    if (yuwp != NULL) {
        const int sum = yuwp->tokens + n;
        yuwp->tokens = sum < 99999 ? sum : 99999;
    }
}

void portParlorLeagueResult(int game, int score, int max) {
    char line[256];
    int t, wg, wt;
    if (!portSideJobOn(KEY) || game < 0 || game >= GAMES) {
        return;
    }
    printf("[parlor league] %s game: %d\n", kGame[game], score);
    fflush(stdout);
    for (t = 0; t < TIERS; t++) {
        if (meets(game, t, score, max) && !has(game, t)) {
            swSet(PORT_SJF_PARLOR_MEDAL + game * TIERS + t);
            portAchievementCounterBit("parlor_medals", game * TIERS + t);
            addPiantas(kPay[t]);
            snprintf(line, sizeof(line), sjTr("Parlor league: a %s medal in the %s game! %d Piantas."),
                     sjTr(kTier[t]), sjTr(kGame[game]), kPay[t]);
            sjNotice(line);
            portDiscoverUsed("parlor_league");
            if (medals() == GAMES * TIERS) {
                addPiantas(ALL_PIANTAS);
                sjNotice(sjTr("Parlor league: every medal! The Gold Pianta plaque and 100 Piantas."));
            }
        }
    }
    weekTarget(&wg, &wt);
    if (game == wg && meets(game, wt, score, max) && sjWord(PORT_SJ_PARLOR_WEEK) != (sjWeek() % 65535) + 1) {
        sjSetWord(PORT_SJ_PARLOR_WEEK, (sjWeek() % 65535) + 1);
        addPiantas(WEEK_PIANTAS);
        sjNotice(sjTr("Parlor league: this week's target met! 30 Piantas."));
    }
}

/* the medals' bits into the achievements' counter (a file with medals from before achievements were on) */
void portParlorLeagueFrame(void) {
    static unsigned sTick;
    int g, t;
    if ((++sTick % 120) != 0 || !portSideJobOn(KEY)) {
        return;
    }
    if (swByteGet(0) >= STORY_STG2_44_FINDING_DON_PIANTA) {
        portDiscoverReady("parlor_league");
    }
    for (g = 0; g < GAMES; g++) {
        for (t = 0; t < TIERS; t++) {
            if (has(g, t) && !(portAchievementCounter("parlor_medals") & (1 << (g * TIERS + t)))) {
                portAchievementCounterBit("parlor_medals", g * TIERS + t);
            }
        }
    }
}

/* out: 1 the card is set (the league on) */
USER_FUNC(evt_pl_card) {
    char text[1100], part[200];
    int g, wg, wt, at;
    (void)isFirstCall;
    if (!portSideJobOn(KEY)) {
        evtSetValue(event, event->args[0], 0);
        return EVT_RETURN_DONE;
    }
    at = snprintf(text, sizeof(text), "%s", sjTr("The Parlor league's medals."));
    for (g = 0; g < GAMES && at < (int)sizeof(text); g++) {
        const int best = has(g, 2) ? 2 : has(g, 1) ? 1 : has(g, 0) ? 0 : -1;
        snprintf(part, sizeof(part), sjTr("%s: %s."), sjTr(kGame[g]), best >= 0 ? sjTr(kTier[best]) : sjTr("none yet"));
        at += snprintf(text + at, sizeof(text) - (size_t)at, " %s", part);
    }
    weekTarget(&wg, &wt);
    snprintf(part, sizeof(part), sjTr("This week's target: a %s medal's result in the %s game."), sjTr(kTier[wt]),
             sjTr(kGame[wg]));
    at += snprintf(text + at, sizeof(text) - (size_t)at, "<p>%s %s", part,
                   sjWord(PORT_SJ_PARLOR_WEEK) == (sjWeek() % 65535) + 1 ? sjTr("Met this week!")
                                                                         : sjTr("30 Piantas when it's met."));
    if (medals() == GAMES * TIERS) {
        snprintf(text + at, sizeof(text) - (size_t)at, "<p>%s", sjTr("Every medal is yours: the Gold Pianta plaque hangs in your trophy room."));
    } else {
        snprintf(text + at, sizeof(text) - (size_t)at, "<p>%s",
                 sjTr("Medals pay Piantas. All twelve: the Gold Pianta plaque for your trophy room."));
    }
    sjSay("pc_pl_card", text, "<k>");
    printf("[parlor league] card: %d medals, week target %s %s\n", medals(), kGame[wg], kTier[wt]);
    fflush(stdout);
    portDiscoverUsed("parlor_league");
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

EVT_BEGIN(portParlorLeagueBoard)
    CALL(evt_pl_card, LW(15))
    IF_INT_EQUAL(LW(15), 1)
        CALL(evt_msg_print, 0, STRING("pc_pl_card"), 0, 0)
    END_IF
    RETURN
EVT_END()

/* (the card is made at the board; these are only so the language's table has its words) */
const PortPgText kParlorTexts[] = {
    {"pc_pl_card", "The Parlor league's medals.<k>", 1},
};
const int kParlorTextCount = (int)(sizeof(kParlorTexts) / sizeof(kParlorTexts[0]));
