/* A leaderboard run's clock (port/include/port/boards.h): armed at start-up
 * for a board, it counts the game's frames from the run's start to its end.
 * It reads the game (the sequence, the map, the Pit's floor, the boss rush's
 * state) and changes nothing; a boss rush's start is the Modes tab's own,
 * asked for at start-up (portModeQueue), so it comes on the same frame in a
 * recording and its playback. */
#include "port/boards.h"
#include "port/date_seed.h"
#include "port/modes.h"
#include "port/boss_rush2.h"
#include "port/pit1000.h"
#include "port/playmodes.h"
#include "port/rogue.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <string.h>

static const char* const kKeys[PORT_BOARD_COUNT] = {"bossrush-mid", "bossrush-late", "pit100", "rogue",
                                                    "pit1000", "bossrush2-normal", "bossrush2-hard",
                                                    "bossrush2-expert", "chapter-1", "chapter-2", "chapter-3",
                                                    "chapter-4", "chapter-5", "chapter-6", "chapter-7",
                                                    "chapter-8"};
static const char* const kTitles[PORT_BOARD_COUNT] = {"Boss rush (mid-game)", "Boss rush (late game)",
                                                      "Pit of 100 Trials", "Roguelike daily run", "Pit of 1000",
                                                      "Boss rush (Remixed, Normal)", "Boss rush (Remixed, Hard)",
                                                      "Boss rush (Remixed, Expert)", "Chapter 1", "Chapter 2",
                                                      "Chapter 3", "Chapter 4", "Chapter 5", "Chapter 6",
                                                      "Chapter 7", "Chapter 8"};

/* a boss rush board's remix tier (0: the story's fights) */
static int boardRemix(int board) {
    return board >= PORT_BOARD_RUSH2_NORMAL && board <= PORT_BOARD_RUSH2_EXPERT ? board - PORT_BOARD_RUSH2_NORMAL + 1
                                                                                : 0;
}

static int sBoard = -1;
static int sState;
static unsigned sFrames;
static char sRogueKey[24];   /* the rogue run's board, named as it started (its day's code) */
static int sRogueSeen;       /* portRogueResult's count when it started */
static int sPit1000Seen;     /* portPit1000Result's count when it started */

static void end(int state);

/* the Pit of 1000's run (docs/PIT_OF_1000.md), started on the first frame Mario is free in the field (the same frame
   in the playback); done when it ends however it ends (its score: the deepest floor, then the frames) */
static void pit1000Frame(int seq) {
    int result = 0, floor = 0;
    unsigned long long ms = 0;
    const int count = portPit1000Result(&result, &floor, &ms);
    if (sState == PORT_BOARD_RUN_ARMED) {
        if (portPit1000Active()) {
            sState = PORT_BOARD_RUN_RUNNING;
            sPit1000Seen = count;
            printf("[boards] pit1000 run started\n");
            fflush(stdout);
        } else if (seq == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && marioChkKey()) {
            const char* why = NULL;
            (void)portPit1000StartBoard(&why); /* (asked each free frame until it's taken) */
        }
    } else if (!portPit1000Active()) {
        if (count != sPit1000Seen && floor >= 1) {
            sFrames = portBoardPit1000Score(floor, sFrames);
            printf("[boards] pit1000 run over on floor %d\n", floor);
            end(PORT_BOARD_RUN_DONE);
        } else {
            end(PORT_BOARD_RUN_FAILED); /* (never started, the title) */
        }
    }
}

/* a chapter board's run (port/include/port/side_jobs.h): chapter select's chapter started on the first frame Mario is
   free in the field (the same frame in the playback), on the Stage kit; its frames run from then to the chapter's
   end, done when it ends played through, failed when it's left */
static void chapterFrame(int seq) {
    const int chapter = portBoardChapter(sBoard);
    if (sState == PORT_BOARD_RUN_ARMED) {
        if (portChapterActive() == chapter) {
            sState = PORT_BOARD_RUN_RUNNING;
            printf("[boards] chapter %d run started\n", chapter);
            fflush(stdout);
        } else if (seq == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && marioChkKey()) {
            const char* why = NULL;
            portChapterSetKit(PORT_CHAPTER_KIT_STAGE);
            if (!portChapterStart(chapter, &why)) {
                printf("[boards] chapter %d can't start: %s\n", chapter, why != NULL ? why : "?");
                fflush(stdout);
                end(PORT_BOARD_RUN_FAILED);
            }
        }
    } else if (portChapterActive() != chapter) {
        const PortChapterResult* r = portChapterResult();
        end(r != NULL && r->chapter == chapter && r->done ? PORT_BOARD_RUN_DONE : PORT_BOARD_RUN_FAILED);
    }
}

/* the rogue board's: "rogue-" and a day's code without its dash */
static void rogueKey(unsigned day, char* out, size_t size) {
    char code[16];
    portRogueDailyCode(day, code, sizeof(code));
    snprintf(out, size, "rogue-%.3s%.3s", code, code + 4);
}

const char* portBoardKey(int board) {
    static char sToday[24];
    if (board == PORT_BOARD_ROGUE) {
        /* (a run of this session's, recorded or played back: its own day's; else today's) */
        if (sBoard == PORT_BOARD_ROGUE && sRogueKey[0] != '\0') {
            return sRogueKey;
        }
        rogueKey(portDateDay(), sToday, sizeof(sToday));
        return sToday;
    }
    return board >= 0 && board < PORT_BOARD_COUNT ? kKeys[board] : "";
}

const char* portBoardTitle(int board) {
    return board >= 0 && board < PORT_BOARD_COUNT ? kTitles[board] : "";
}

void portBoardRunArm(int board) {
    if (board < 0 || board >= PORT_BOARD_COUNT) {
        return;
    }
    sBoard = board;
    sState = PORT_BOARD_RUN_ARMED;
    sFrames = 0;
    sRogueKey[0] = '\0';
    if (board == PORT_BOARD_RUSH_MID || board == PORT_BOARD_RUSH_LATE) {
        /* started on the first frame in the field (modes_aurora.c's frameHook) */
        portModeQueue(PORT_MODE_BOSS_RUSH, board == PORT_BOARD_RUSH_MID ? PORT_LOADOUT_MID : PORT_LOADOUT_LATE);
    } else if (portBoardChapter(board) > 0) {
        /* (the chapter's own run: the Stage kit, the same for everyone; started on the first free field frame) */
        portChapterSetKit(PORT_CHAPTER_KIT_STAGE);
    } else if (boardRemix(board) > 0) {
        /* (Boss Rush 2.0's: Normal with the mid-game loadout, Hard and Expert the late game's) */
        portModeQueueRemix(boardRemix(board), board == PORT_BOARD_RUSH2_NORMAL ? PORT_LOADOUT_MID : PORT_LOADOUT_LATE);
    }
    printf("[boards] run armed: %s\n", kKeys[board]);
    fflush(stdout);
}

static void end(int state) {
    sState = state;
    printf("[boards] run %s: %s, %u frames\n", state == PORT_BOARD_RUN_DONE ? "done" : "failed", kKeys[sBoard],
           sFrames);
    fflush(stdout);
}

/* on one of the Pit of 100 Trials' floors */
static int inPit(void) {
    return strncmp(gp->currentMapName, "jon_", 4) == 0;
}

void portBoardRunFrame(void) {
    const int seq = seqGetSeq();
    if (sBoard < 0 || gp == NULL || (sState != PORT_BOARD_RUN_ARMED && sState != PORT_BOARD_RUN_RUNNING)) {
        return;
    }
    if (sState == PORT_BOARD_RUN_RUNNING) {
        sFrames++;
    }
    if (sBoard == PORT_BOARD_ROGUE) {
        /* the daily run, started on the first frame Mario is free in the field (the same frame in the playback);
           done when it ends won or lost (its score: the floor reached, then the frames), failed when left */
        int result = 0, floor = 0;
        unsigned long long ms = 0;
        const int count = portRogueResult(&result, &floor, &ms);
        if (sState == PORT_BOARD_RUN_ARMED) {
            if (portRogueActive()) {
                sState = PORT_BOARD_RUN_RUNNING;
                sRogueSeen = count;
                rogueKey(portDateDay(), sRogueKey, sizeof(sRogueKey));
                printf("[boards] rogue run started: %s\n", sRogueKey);
                fflush(stdout);
            } else if (seq == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && marioChkKey()) {
                const char* why = NULL;
                (void)portRogueStartDaily(&why); /* (asked each free frame until it's taken) */
            }
        } else if (!portRogueActive()) {
            if (count != sRogueSeen && (result == ROGUE_WON || result == ROGUE_LOST) && floor >= 1 && floor <= 30) {
                const unsigned f = sFrames < (1u << PORT_BOARD_SCORE_SHIFT) ? sFrames : (1u << PORT_BOARD_SCORE_SHIFT) - 1u;
                sFrames = ((unsigned)(31 - floor) << PORT_BOARD_SCORE_SHIFT) | f;
                printf("[boards] rogue run over on floor %d after %u frames\n", floor, f);
                end(PORT_BOARD_RUN_DONE);
            } else {
                end(PORT_BOARD_RUN_FAILED); /* left, or the title */
            }
        }
        return;
    }
    if (sBoard == PORT_BOARD_PIT1000) {
        pit1000Frame(seq);
        return;
    }
    if (portBoardChapter(sBoard) > 0) {
        chapterFrame(seq);
        return;
    }
    if (sBoard == PORT_BOARD_PIT) {
        if (seq != SEQ_GAME && seq != SEQ_GAME_OVER && seq != SEQ_TITLE) {
            return; /* (a map change, a battle: the clock runs on) */
        }
        if (sState == PORT_BOARD_RUN_ARMED) {
            /* floor 1 (GSW 1321 is the floor less one) */
            if (seq == SEQ_GAME && inPit() && swByteGet(GSW_JON_FLOOR) == 0) {
                sState = PORT_BOARD_RUN_RUNNING;
                printf("[boards] pit run started\n");
                fflush(stdout);
            }
        } else if (seq != SEQ_GAME || !inPit()) {
            end(PORT_BOARD_RUN_FAILED); /* a Game Over, or out of the Pit */
        } else if (swByteGet(GSW_JON_FLOOR) >= 99) {
            end(PORT_BOARD_RUN_DONE); /* floor 100 */
        }
        return;
    }
    {
        const PortModeStatus* s = portModeStatus();
        if (sState == PORT_BOARD_RUN_ARMED) {
            if (s->mode == PORT_MODE_BOSS_RUSH && !s->finished && s->remix == boardRemix(sBoard)) {
                sState = PORT_BOARD_RUN_RUNNING;
                printf("[boards] boss rush run started\n");
                fflush(stdout);
            }
        } else if (s->mode != PORT_MODE_BOSS_RUSH || s->remix != boardRemix(sBoard)) {
            end(PORT_BOARD_RUN_FAILED); /* stopped */
        } else if (s->finished) {
            end(s->finished == 1 ? PORT_BOARD_RUN_DONE : PORT_BOARD_RUN_FAILED);
        }
    }
}

int portBoardRunState(void) {
    return sState;
}

int portBoardRunBoard(void) {
    return sBoard;
}

unsigned portBoardRunFrames(void) {
    return sFrames;
}
