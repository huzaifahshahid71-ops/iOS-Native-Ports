#pragma once
/* Super Blocks (16) and the Ultra Stone (1) for PM64 standalone members' rank-ups. */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PortRankBlockSpot {
    const char* map;
    short story;
    short x, y, z;
} PortRankBlockSpot;

int portRankBlockCount(void);
const PortRankBlockSpot* portRankBlockSpot(int idx);
int portRankBlockActive(int idx);
int portRankBlockInRoom(void); /* active block index in current room, or -1 */
int portRankBlockEligible(int outMembers[8], int max);
int portRankBlockUse(int idx, int member);

/* The pick: the game's own partner list (Merlon's, winmgr.c's select type 6) with the Paper Mario 64 partners
 * in it while a Super Block asks. Begin fills the rows (every PM64 partner who has joined, in PM64's order;
 * one who can't rank up now greyed, as Merlon's list greys his); the list reads them while Picking is on. */
void portRankBlockPickBegin(void);
void portRankBlockPickEnd(void);
int portRankBlockPicking(void);
int portRankBlockPickCount(void);
int portRankBlockPickMember(int row); /* the row's member (8..15) */
int portRankBlockPickCan(int row);    /* 1 if it can rank up now */
int portRankBlockPickRank(int row);   /* its rank now (0 Normal .. 2 Ultra): the list's stars */
int portRankBlockPickHost(int row);   /* the TTYD partner whose place it takes (party.h's id) */
const char* portRankBlockPickName(int row); /* its name in the game's encoding */
/* the party icons drawn next are row's face (portPm64IconFace); row -1: the game's own again */
void portRankBlockPickFace(int row);
/* the list's texts in the game's encoding (rank_blocks_aurora.c; NULL: the game's own): what 0 the prompt
 * beside the list, 1 the help under it for row */
const char* portRankBlockPickText(int what, int row);

int portUltraStoneActive(void);
int portUltraStoneCollect(void);
void portRankBlocksInit(void);

#ifdef __cplusplus
}
#endif
