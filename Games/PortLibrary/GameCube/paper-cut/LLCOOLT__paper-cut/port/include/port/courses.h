#ifndef PORT_COURSES_H
#define PORT_COURSES_H
/* Time trials (port/src/aurora/courses_aurora.c): short courses through the game's own rooms, run with Mario's
 * own moves against a ghost (a paper silhouette: port/include/port/playmodes.h, portGhostCourse*).
 *
 *  - A course is a start room (its safe spawn, as the warp map's), a finish room, and the chapter whose end opens
 *    it. Its checkpoints are the rooms on the way: the shortest path by the game's own exits (area_maps.h).
 *  - Start: a save state of the game as it is (PORT_SAVE_STATE_COURSE_BEFORE), the warp, and once Mario is free
 *    in the start room a second (PORT_SAVE_STATE_COURSE_START). The clock starts on his first step. Try again
 *    puts the start back (instant); Leave puts the before state back, so the file is exactly as it was. Battle
 *    time isn't counted (the clock runs with Mario's field frames).
 *  - Finish: the first field frame in the finish room. Medals from the course's par: Crystal Star (par or
 *    better), Shine Sprite (par x 1.15), Star Piece (par x 1.4).
 *  - Files: <user>/courses.txt ("<key> <best frames> <checkpoint frames...>", and "<key>_last ..."), the ghosts
 *    <user>/course_<key>_best.ghost and _last.ghost.
 *  - Race rooms (port/include/port/race_room.h): when the room's host picks a course and starts the race, every
 *    runner's game starts that course; each checkpoint is a split on the board, the finish its end.
 *  - Not online (state sync), in a replay, in a mode, or on a hardcore file; only where save states work.
 *
 * Tests: $TTYD_COURSE_TEST=<key>[:<ghost>] starts that course (ghost 0 best, 1 last, 2 none) at the first field
 * frame it can; $TTYD_COURSE_TEST_EXIT=<n> ends the program n frames after a finish. Logged "[course] ...". */
#ifdef __cplusplus
extern "C" {
#endif

#define PORT_COURSE_ROOMS 12 /* rooms on a course, the start's and the finish's among them */

enum { PORT_MEDAL_NONE, PORT_MEDAL_STAR_PIECE, PORT_MEDAL_SHINE_SPRITE, PORT_MEDAL_CRYSTAL_STAR };
enum { PORT_COURSE_GHOST_BEST, PORT_COURSE_GHOST_LAST, PORT_COURSE_GHOST_NONE, PORT_COURSE_GHOSTS };
enum {
    PORT_COURSE_OFF,
    PORT_COURSE_STARTING, /* the before state, the warp, the start state */
    PORT_COURSE_READY,    /* in the start room: the clock waits for Mario's first step */
    PORT_COURSE_RUNNING,
    PORT_COURSE_FINISHED, /* the result stands; Try again or Leave */
    PORT_COURSE_RESTARTING,
    PORT_COURSE_LEAVING,
};

int portCourseCount(void);
const char* portCourseKey(int i);  /* stable: files and race rooms keep it */
const char* portCourseName(int i); /* English (portTr it) */
int portCourseOpen(int i);         /* the file in play is past the chapter that opens it */
int portCourseRoomCount(int i);    /* the checkpoints, the finish the last (the start not counted) */
unsigned portCourseParFrames(int i);
unsigned portCourseBest(int i);    /* frames, 0 none */
int portCourseMedalFor(int i, unsigned frames);
int portCourseBestMedal(int i);
const char* portMedalName(int medal); /* English */
int portCourseHasGhost(int i, int ghost);

/* start course i racing ghost (PORT_COURSE_GHOST_*): 0 and why (English) when it can't now */
int portCourseStart(int i, int ghost, const char** why);
int portCourseRestart(const char** why);
int portCourseLeave(const char** why);
int portCourseState(void);
int portCourseActive(void); /* the course, -1 none */
int portCourseGhost(void);
unsigned portCourseFrames(void);
/* the last checkpoint reached: its number (1..), the course's count, and the time against the raced ghost's
 * there (frames; *hasDelta 0 when the ghost has none); returns a count that changes with each checkpoint */
unsigned portCourseCheckpoint(int* index, int* count, int* delta, int* hasDelta);
int portCourseOffRoute(void); /* in a room off the course */

typedef struct PortCourseResult {
    int course;
    unsigned frames;
    int medal;
    int newBest;
    unsigned before; /* the best before this run (0 none) */
    int checkpoints;
    unsigned at[PORT_COURSE_ROOMS];
    int delta[PORT_COURSE_ROOMS]; /* against the raced ghost's (hasDelta) */
    int hasDelta;
} PortCourseResult;
/* the last finish (0 none; a count that changes with each finish) */
unsigned portCourseResult(PortCourseResult* out);

/* playmodes_aurora.c's frame hook (Mario's frame in the field) */
void portCourseFrame(void);

#ifdef __cplusplus
}
#endif

#endif
