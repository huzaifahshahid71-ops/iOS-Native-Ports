/* Super Blocks and Ultra Stone state/logic (common for Aurora and headless). */
#include "port/rank_blocks.h"
#include "port/members.h"
#include "port/pm64.h"

#include <stdio.h>
#include <string.h>

#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mariost.h"

static const PortRankBlockSpot kBlocks[16] = {
    {"tik_01", STORY_STG0_07_GOOMBELLA_JOINS, -160, 0, 120},
    {"tik_02", STORY_STG2_END_TO_GLITZVILLE, 100, 0, 80},
    {"hei_00", STORY_STG1_00_PETAL_MEADOWS, -180, 25, 60},
    {"nok_00", STORY_STG1_END_TO_STAGE_2, 120, 0, 120},
    {"win_00", STORY_STG2_00_BOGGLY_WOODS, -140, 0, 100},
    {"win_04", STORY_STG2_END_TO_GLITZVILLE, 100, 0, 100},
    {"tou_01", STORY_STG3_00_WELCOME_TO_GLITZVILLE, -120, 0, 140},
    {"tou_02", STORY_STG3_34_RETURN_TO_ROGUEPORT, 120, 0, 100},
    {"usu_00", STORY_STG4_00_WELCOME_TO_STAGE_4, -150, 0, 100},
    {"jin_00", STORY_STG4_END_OFF_TO_THE_KEYS, 140, 0, 80},
    {"muj_00", STORY_STG5_18_01_BOBBERY_JOINS, -120, 0, 140},
    {"muj_01", STORY_STG5_END_THE_TRAIN_LEAVES, 140, 0, 100},
    {"eki_00", STORY_STG6_00_START, -100, 0, 100},
    {"pik_00", STORY_STG6_53_THE_REAL_GARNET_STAR, 120, 0, 120},
    {"bom_01", STORY_STG7_01_FAHR_OUTPOST_1ST_VISIT, -120, 0, 100},
    {"moo_00", STORY_STG7_06_TO_THE_MOON, 100, 0, 100},
};

int portRankBlockCount(void) {
    return (int)(sizeof(kBlocks) / sizeof(kBlocks[0]));
}

const PortRankBlockSpot* portRankBlockSpot(int idx) {
    if (idx < 0 || idx >= portRankBlockCount()) {
        return NULL;
    }
    return &kBlocks[idx];
}

int portRankBlockActive(int idx) {
    if (gp == NULL || idx < 0 || idx >= portRankBlockCount() || !portPm64PartnersActive()) {
        return 0;
    }
    if (portMemberSuperBlockUsed(idx)) {
        return 0;
    }
    return swStoryPeek() >= kBlocks[idx].story;
}

int portRankBlockInRoom(void) {
    int i;
    if (gp == NULL) {
        return -1;
    }
    for (i = 0; i < portRankBlockCount(); i++) {
        if (portRankBlockActive(i) && strcmp(gp->currentMapName, kBlocks[i].map) == 0) {
            return i;
        }
    }
    return -1;
}

int portRankBlockEligible(int outMembers[8], int max) {
    const int ultra = portMemberUltraStoneFound();
    int p, n = 0;
    for (p = 1; p < PM64_PARTNER_COUNT && n < max; p++) {
        const int m = portMemberOfPm64(p);
        const int r = portMemberRank(m);
        if (!portMemberJoined(m)) {
            continue;
        }
        if (r == 0 || (r == 1 && ultra)) {
            outMembers[n++] = m;
        }
    }
    return n;
}

int portRankBlockUse(int idx, int member) {
    int elig[8], n, i, found = 0, nextRank;
    if (!portRankBlockActive(idx)) {
        return 0;
    }
    n = portRankBlockEligible(elig, 8);
    if (n == 0) {
        printf("[member] Super Block %d: nobody can grow\n", idx);
        fflush(stdout);
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (elig[i] == member) {
            found = 1;
            break;
        }
    }
    if (!found) {
        return 0;
    }
    nextRank = portMemberRank(member) + 1;
    portMemberSetRank(member, nextRank);
    portMemberSetSuperBlockUsed(idx);
    {
        /* (a rank raise fills his HP to the new max, as Merlon's does: the log says so for the tests) */
        int hp = 0, maxHp = 0;
        portMemberHp(member, &hp, &maxHp);
        printf("[member] Super Block %d used: %s rank %d, HP %d/%d\n", idx, portMemberName(member), nextRank, hp,
               maxHp);
    }
    fflush(stdout);
    return 1;
}

/* --- the pick in the game's partner list --- */

static int sPicking;
static int sPickRows[PM64_PARTNER_COUNT];
static int sPickCan[PM64_PARTNER_COUNT];
static int sPickN;

/* PM64's own order (its partner menu's: Goombario, Kooper, Bombette, Parakarry, Bow, Watt, Sushie, Lakilester) */
static const int kPickOrder[PM64_PARTNER_COUNT - 1] = {
    PM64_PARTNER_GOOMBARIO, PM64_PARTNER_KOOPER, PM64_PARTNER_BOMBETTE, PM64_PARTNER_PARAKARRY,
    PM64_PARTNER_BOW,       PM64_PARTNER_WATT,   PM64_PARTNER_SUSHIE,   PM64_PARTNER_LAKILESTER,
};

void portRankBlockPickBegin(void) {
    const int ultra = portMemberUltraStoneFound();
    int i;
    sPickN = 0;
    for (i = 0; i < PM64_PARTNER_COUNT - 1; i++) {
        const int m = portMemberOfPm64(kPickOrder[i]);
        const int r = portMemberRank(m);
        if (!portMemberJoined(m)) {
            continue;
        }
        sPickRows[sPickN] = m;
        sPickCan[sPickN] = r == 0 || (r == 1 && ultra);
        sPickN++;
    }
    sPicking = 1;
}

void portRankBlockPickEnd(void) {
    sPicking = 0;
}

int portRankBlockPicking(void) {
    return sPicking && sPickN > 0;
}

int portRankBlockPickCount(void) {
    return sPickN;
}

int portRankBlockPickMember(int row) {
    return row >= 0 && row < sPickN ? sPickRows[row] : PORT_MEMBER_NONE;
}

int portRankBlockPickCan(int row) {
    return row >= 0 && row < sPickN ? sPickCan[row] : 0;
}

int portRankBlockPickRank(int row) {
    return portMemberRank(portRankBlockPickMember(row));
}

int portRankBlockPickHost(int row) {
    return portPm64PartnerHost(portMemberPm64(portRankBlockPickMember(row)));
}

const char* portRankBlockPickName(int row) {
    return portMemberGameName(portRankBlockPickMember(row));
}

void portRankBlockPickFace(int row) {
    portPm64IconFace(row >= 0 ? portMemberPm64(portRankBlockPickMember(row)) : 0);
}

/* (rank_blocks_aurora.c's: none off Aurora) */
__attribute__((weak)) const char* portRankBlockPickText(int what, int row) {
    (void)what;
    (void)row;
    return NULL;
}

int portUltraStoneActive(void) {
    if (gp == NULL || !portPm64PartnersActive() || portMemberUltraStoneFound()) {
        return 0;
    }
    return strcmp(gp->currentMapName, "muj_01") == 0 && swStoryPeek() >= STORY_STG5_18_01_BOBBERY_JOINS;
}

int portUltraStoneCollect(void) {
    if (!portUltraStoneActive()) {
        return 0;
    }
    portMemberSetUltraStoneFound();
    printf("[member] Ultra Stone found\n");
    fflush(stdout);
    return 1;
}
