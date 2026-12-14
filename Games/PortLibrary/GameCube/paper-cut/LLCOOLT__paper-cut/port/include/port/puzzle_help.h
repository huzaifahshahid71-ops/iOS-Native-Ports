#ifndef PORT_PUZZLE_HELP_H
#define PORT_PUZZLE_HELP_H
/* Puzzle help (idea ballot 2, #18; setting "puzzle_help", on by default): after a few failed tries at one of the
 * story's room puzzles, the partner out offers a hint, later a bigger one, and last to solve it, with its reward.
 * The Partner hint key asks at once. Never online or in a replay (each game would have to ask at once).
 *
 * The rooms tell it what happens (the rel's scripts, in TARGET_PC lines):
 *   CALL(portEvtPuzzleRoom, PORT_PUZZLE_x, PTR(solve), PTR(show), PTR(numbers))
 *       in the room's init while its puzzle is open: solve, an event script of the room's that finishes it (as
 *       the player would have: the room's own scene, the reward, the story moved on); show, one that shows the
 *       bigger hint in the room itself (the lit way again; 0: words only); numbers, a C function
 *       int numbers(int* out, int max) that fills the bigger hint's numbers from the room now (0: none).
 *   CALL(portEvtPuzzleTry, PORT_PUZZLE_x)  /  portPuzzleHelpTry(PORT_PUZZLE_x)
 *       a try went wrong (a shock, a wrong door, a reset, a penalty fight).
 *   CALL(portEvtPuzzlePress, PORT_PUZZLE_x)
 *       one press of a puzzle with no wrong move (the star or panel switches): every few count as a try.
 * Time counts too: a while in the room with the puzzle open is a try.
 *
 * The state is the session's (no save words): a file loaded again starts each puzzle's tries over.
 * The game side (the partner's words, the offers) is port/src/aurora/puzzle_help_aurora.c; the tries,
 * port/src/common/puzzle_help_pc.c. */
#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_PUZZLE_EKI06 = 0, /* Riverside Station: the three counting switches */
    PORT_PUZZLE_MRI09,     /* the Great Tree: the four turning wall panels */
    PORT_PUZZLE_MUJ05,     /* Keelhaul Key: the skull rock's eyes */
    PORT_PUZZLE_AJI02,     /* the X-Naut Fortress: the floor that lights its safe way on entry */
    PORT_PUZZLE_AJI05,     /* the X-Naut Fortress: the dark floor */
    PORT_PUZZLE_AJI12,     /* the X-Naut Fortress: the light that walks the safe way */
    PORT_PUZZLE_LAS08,     /* the Palace of Shadow: the endless hall's doors (las_07 and las_08) */
    PORT_PUZZLE_LAS13,     /* Riddle Tower: the two red switches */
    PORT_PUZZLE_LAS17,     /* Riddle Tower: the four Bones in order */
    PORT_PUZZLE_LAS20,     /* the Palace of Shadow: the seven stars */
    PORT_PUZZLE_COUNT
};

struct EventEntry;
int portEvtPuzzleRoom(struct EventEntry* event, int isFirstCall);
int portEvtPuzzleTry(struct EventEntry* event, int isFirstCall);
int portEvtPuzzlePress(struct EventEntry* event, int isFirstCall);
void portPuzzleHelpTry(int id);

/* --- for the game side (puzzle_help_aurora.c) --- */
typedef int (*PortPuzzleNumbers)(int* out, int max);
typedef struct PortPuzzleRoom {
    int id;                    /* PORT_PUZZLE_x, or -1: none registered */
    char map[16];              /* the room that registered it */
    void* solve;               /* its event scripts (the rel's: good only while that room is loaded) */
    void* show;
    PortPuzzleNumbers numbers;
} PortPuzzleRoom;
/* the puzzle open in this room now (id -1: none; the registration is dropped once the room changes) */
const PortPuzzleRoom* portPuzzleHelpRoom(void);
/* tries counted for id (failed tries, presses and time in its room) */
int portPuzzleHelpTries(int id);
/* one more try on id from time spent */
void portPuzzleHelpAddTry(int id);
/* id was solved (or the file changed): its count starts over */
void portPuzzleHelpForget(int id);
/* 1: the setting is on */
int portPuzzleHelpOn(void);
/* the puzzle open here is done with for this visit (solved by the partner: no more offers until the room is
   entered again) */
void portPuzzleHelpClose(void);

/* The Partner hint key or button (qol_pc.c portPartnerHintPress): 1 when it was taken here (a puzzle is open in
 * this room and Puzzle help is on: the partner gives its hint now). */
int portPuzzleHelpAsk(void);
/* Each frame (src/system.c, Aurora): the offers, at a quiet moment */
void portPuzzleHelpFrame(void);

#ifdef __cplusplus
}
#endif

#endif
