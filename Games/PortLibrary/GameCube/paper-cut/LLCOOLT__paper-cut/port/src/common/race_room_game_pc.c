/* What a race room reads of the game (port/include/port/race_room.h): the story's chapter. Only reads it
 * (swStoryPeek: no side effects), so a race changes nothing in anyone's game. The room itself is
 * race_room_pc.c's, with the host's sockets and no game headers. */
#include "port/race_room.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mariost.h"

/* each chapter's first story value (the prologue's is 0), then the epilogue's */
static const int kChapterStart[] = {
    STORY_STG1_00_PETAL_MEADOWS,       STORY_STG2_00_BOGGLY_WOODS, STORY_STG3_00_WELCOME_TO_GLITZVILLE,
    STORY_STG4_00_WELCOME_TO_STAGE_4,  STORY_STG5_00_LOGBOOK,      STORY_STG6_00_START,
    STORY_STG7_00_START,               STORY_STG8_00_START,        STORY_STG9_00_EPILOGUE,
};

/* a file in play: the field, a map change, a battle, a Game Over (not the logo, the title or the file menu) */
static int inFile(void) {
    const int seq = (int)seqGetSeq();
    return gp != NULL && (seq == SEQ_GAME || seq == SEQ_MAP_CHANGE || seq == SEQ_BATTLE || seq == SEQ_GAME_OVER);
}

int portRaceChapterNow(void) {
    int story, c = 0;
    if (!inFile()) {
        return PORT_RACE_CHAPTER_NONE;
    }
    story = swStoryPeek();
    while (c < (int)(sizeof(kChapterStart) / sizeof(kChapterStart[0])) && story >= kChapterStart[c]) {
        c++;
    }
    return c; /* 0 the prologue, 1-8, 9 the epilogue */
}

int portRaceStoryDone(void) {
    return inFile() && swStoryPeek() >= STORY_STG8_END_AFTER_THE_BATTLE;
}
