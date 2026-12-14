#ifndef PORT_RACE_ROOM_H
#define PORT_RACE_ROOM_H
/* Race rooms (docs/STATE_SYNC.md, "Race rooms"): runners who each play their own game, linked only to watch
 * each other's progress. A room on the relay (the same rooms online play uses: a host, a guest and two peers,
 * so up to four runners; port/relay/src/index.js needs nothing new), or the tests' stand-in
 * (tools/port/sync_test_relay.py, $TTYD_SYNC_TEST_RELAY). Nothing of anyone's game is sent but their name,
 * their chapter and their last split: no place, no progress, no input. Each game plays as it would alone.
 *
 * The host's Start the race starts every runner's race clock (each counts its own game's frames from the
 * moment it hears the start). A split is the story reaching a new chapter, the end (the story's last battle
 * won), or the practice timer's split (Practice > Timer's category, when it runs). The host's game keeps the
 * board (every runner's chapter and last split) and sends it to everyone on each change.
 *
 * port/src/common/race_room_pc.c (the room and the board), race_room_game_pc.c (what it reads of the game),
 * port/settings/features/race_room.cpp (the Multiplayer page's section, the Start menu's rows, the strip over
 * the game). Not at the same time as online play (both use the relay's one connection).
 *
 * Tests: $TTYD_RACE_HOST=<code> or $TTYD_RACE_JOIN=<code> (8 letters of PORT_ONLINE_CODE_CHARS) once
 * $TTYD_RACE_AT game frames have passed (default 1), named $TTYD_SYNC_NAME; $TTYD_RACE_GO_AT=<frame> or
 * $TTYD_RACE_GO_WHEN=<runners> the host starts the race (at that frame, or once that many are in);
 * $TTYD_RACE_TEST_SPLIT=<race frame | <n>ms>[,...] a split named "Test" at those frames of the race's clock (or
 * milliseconds of the wall clock into the race); $TTYD_RACE_LEAVE_AT=<frame> leaves; $TTYD_RACE_EXIT_AT=<frame>
 * ends the program, $TTYD_RACE_EXIT_WHEN=<runners>:<splits> 3 s after the board has that many runners with that
 * many splits each; $TTYD_RACE_PACE=<ms> each frame at least that long. Logged "[race] ...". */
#ifdef __cplusplus
extern "C" {
#endif

#define PORT_RACE_RUNNERS 4
#define PORT_RACE_NAME 32
#define PORT_RACE_SPLIT_NAME 24

/* a runner's split: what it was (its words are made where it's shown, in that player's language) */
enum {
    PORT_RACE_SPLIT_NONE,    /* none yet this race */
    PORT_RACE_SPLIT_CHAPTER, /* the story reached chapter arg (1-8) */
    PORT_RACE_SPLIT_END,     /* the story's last battle won: the runner finished */
    PORT_RACE_SPLIT_TIMER,   /* the practice timer's split: its name (as the runner's splits file has it) */
    PORT_RACE_SPLIT_TEST,    /* $TTYD_RACE_TEST_SPLIT */
    PORT_RACE_SPLIT_COURSE,  /* a time trial's checkpoint arg (port/include/port/courses.h) */
};
#define PORT_RACE_CHAPTER_NONE 255 /* not in a file (the title, the file menu) */

typedef struct PortRaceRunner {
    char name[PORT_RACE_NAME];
    int chapter;  /* 0 the prologue, 1-8, 9 after the end; PORT_RACE_CHAPTER_NONE */
    int finished; /* the story's end reached this race */
    int here;     /* still in the room */
    int me;       /* this game's own */
    int splits;   /* this race's splits so far */
    unsigned frames; /* the race clock at the last split (the finish's once finished) */
    int splitKind, splitArg;
    char split[PORT_RACE_SPLIT_NAME]; /* a timer split's name */
    /* the Playbill's title the runner wears: its id ("title.critic"; port/statesync.h portStateSyncTitleOwn),
       named where it's shown (portPlaybillTitleNameOf); "" none, or an older game's (0.6.0: it rides at the end
       of the hello and after the board's runners, where an older game reads nothing) */
    char title[PORT_RACE_NAME];
} PortRaceRunner;

enum { PORT_RACE_OFF, PORT_RACE_CONNECTING, PORT_RACE_IN, PORT_RACE_ENDED };

/* host a new room / join one by its code (as typed: with or without its dash); name: this runner's.
 * 0 and why (English) when it can't. */
int portRaceHost(const char* name, const char** why);
int portRaceJoin(const char* code, const char* name, const char** why);
void portRaceLeave(void);
int portRaceState(void);
int portRaceIsHost(void);
const char* portRaceCode(void);   /* "K7P2-QX9M" ("" none) */
const char* portRaceStatus(void); /* English: what's happening, or why it ended */
/* the host: start the race (again: every clock back to 0); 0 and why when it can't */
int portRaceStart(const char** why);
int portRaceRunning(void);       /* the race has started (this game heard it) */
unsigned portRaceFrames(void);   /* this game's race clock, game frames */
/* the board as this game has it (the host's own; a runner's, the host's last), this game's own marked */
int portRaceRunners(PortRaceRunner* out, int max);
/* a count that changes whenever the board does */
unsigned portRaceBoardVersion(void);

/* Time trials in the room: the host picks a course (-1 the story, as before) before Start the race; every
 * runner's game then starts that course (courses_aurora.c polls portRaceCourse and portRaceId), each checkpoint a
 * split (PORT_RACE_SPLIT_COURSE, its number), the finish the end. The board's byte 11 carries it (index + 1). */
void portRaceSetCourse(int course);
int portRaceCourse(void);
unsigned portRaceId(void); /* this game's race (its start's id), 0 none */
void portRaceCourseSplit(int checkpoint, unsigned frames, int finished);

/* src/system.c, each frame */
void portRaceFrame(void);

/* race_room_game_pc.c: the story's chapter now (as PortRaceRunner's chapter), and whether its end (the last
 * battle won) is reached; PORT_RACE_CHAPTER_NONE and 0 when no file is in play */
int portRaceChapterNow(void);
int portRaceStoryDone(void);

#ifdef __cplusplus
}
#endif

#endif
