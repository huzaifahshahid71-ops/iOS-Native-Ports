#ifndef PORT_LEVELS_H
#define PORT_LEVELS_H

/* Levels (docs/MAP_EDITOR.md, "Levels"): rooms of the game with things placed in them by the level editor (the
 * map editor's level mode, port/settings/features/map_editor.cpp), a start, a goal, and the story's step they are
 * played at; kept in <user>/levels/<id>.pclevel and shared as codes (PCLEVEL1:..., a file for a big one). Only the
 * game's own rooms, mobjs, enemies (their rooms' own battles), items and characters: a level names them, nothing
 * of the disc's is in it.
 *
 * Levels never touch the file: from the frame one is edited or played (the hold) to the frame Mario is back where
 * it began, the pouch, the saved words and flags are the file's own copy's, put back at its end; nothing saves
 * meanwhile (portModeLending: the game's own save, autosave and quick resume keep out), and the story's step is the
 * level's. Not online (it is never shared with other players' games) and not in a replay.
 *
 * port/src/aurora/levels_aurora.c (the hold, the play, the goals), port/settings/features/levels.cpp (Your
 * levels, the import box, the results card), port/settings/features/level_code.cpp (codes and files). */

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_LEVEL_GOAL_NONE,    /* free play: no end of its own */
    PORT_LEVEL_GOAL_REACH,   /* reach the goal spot (PORT_MT_GOAL) */
    PORT_LEVEL_GOAL_COINS,   /* collect goalCount coins */
    PORT_LEVEL_GOAL_ITEMS,   /* collect goalCount of the level's items */
    PORT_LEVEL_GOAL_DEFEAT,  /* beat every enemy of the level */
    PORT_LEVEL_GOAL_SURVIVE, /* last until the timer runs out */
    PORT_LEVEL_GOAL_COUNT
};

#define PORT_LEVEL_ROOMS 8         /* rooms in a level */
#define PORT_LEVEL_ROOM_THINGS 96  /* things in one of its rooms */
#define PORT_LEVEL_COUNT_MAX 999   /* coins or items to collect */
#define PORT_LEVEL_TIME_MAX 3600   /* its timer, seconds */
#define PORT_LEVEL_STORY_MAX 1000  /* the story's step it is played at */
#define PORT_LEVEL_NAME 32         /* its name's bytes, with the NUL */
#define PORT_LEVEL_SAY 121         /* a sign's or a character's words' bytes, with the NUL */
#define PORT_LEVEL_CODE_MAX 2000   /* a code longer than this is shared as a file */

typedef struct PortLevelRules {
    char name[PORT_LEVEL_NAME];
    char id[40];   /* its file's name (its best time's key) */
    int story;     /* the story's step it is played at */
    int goal;      /* PORT_LEVEL_GOAL_* */
    int goalCount; /* coins or items */
    int timeLimit; /* seconds (0: none); the goal itself for PORT_LEVEL_GOAL_SURVIVE */
} PortLevelRules;

/* --- the hold (the editor's and the play's): asked from any thread, done in the game's frame --- */

/* The file kept (pouch, words, flags, Mario's room and spot) and the story's step set to story. */
void portLevelHoldBegin(int story);
/* All of it back, the level's set off, Mario back where the hold began. */
void portLevelHoldEnd(void);
/* 1 while held (from the ask until Mario is back), 0 not. */
int portLevelHeld(void);
/* mario_pouch.c (pouchAddCoin, a coin picked up): coins gained while held are the level's, never the file's: 1 kept
 * out of the pouch (the HUD's count never rises; a coins goal counts them), 0 the pouch's as ever (spending too). */
int portLevelCoinsKept(int coins);
/* 1 while the hold is the level's now (the file kept, no end asked): not on Mario's way back after it, when
 * portLevelHeld still says 1 (the editor opened again on a Leave from its play's card: map_editor.cpp). */
int portLevelHoldKept(void);
/* Within the hold: Mario to room at pos (a map change if it's another room), its things placed again. */
void portLevelGo(const char* room, const float pos[3]);
/* The last go done: Mario free in its room at its spot. */
int portLevelArrived(void);

/* --- playing (goals, the timer, the results) --- */

/* Played from its start (the level's set's PORT_MT_START), the hold begun if it isn't (the set already in
 * portMapEditsLevel*). */
void portLevelPlayBegin(const PortLevelRules* rules);
/* Before portLevelPlayBegin: nonzero when the play comes from the editor (its results card offers Edit, which
 * ends the play and leaves the hold to the editor). */
void portLevelPlayEditable(int on);
/* After portLevelPlayEditable: nonzero when the level came from a code or a file (someone else's): won, it pays the
 * Playbill's "Someone's level played" (port/playbill.h). portLevelPlayEditable clears it. */
void portLevelPlayAdded(int on);
/* The results card is up with the controls (tests: flows' "pick"). */
int portLevelCardUp(void);
/* Tests (the flows' "card:NAME" place, for a click or a tap): the results card's key by its English name (Play
 * again, Edit, Leave), its middle in 2D units as the card's pointer test reads it; 0 when not up. */
int portLevelCardKeyAt(const char* want, float* gx, float* gy);
/* From the start again, all of it as it was (instant: no map change in the start's room). */
void portLevelPlayRestart(void);
/* The play over (the hold stays: the editor's). */
void portLevelPlayStop(void);
/* The play and the hold over: Mario back where it began (the Start menu's Leave the level). */
void portLevelLeave(void);
int portLevelPlaying(void);

enum { PORT_LEVEL_RUNNING, PORT_LEVEL_WON, PORT_LEVEL_TIME_UP, PORT_LEVEL_LOST, PORT_LEVEL_LEFT };
typedef struct PortLevelStatus {
    int playing;     /* a level is played (results shown included) */
    int result;      /* PORT_LEVEL_* */
    int started;     /* Mario at its start: the timer runs */
    unsigned frames; /* game frames since the start (60 a second) */
    unsigned best;   /* its best time's frames (0 none) */
    int newBest;     /* this win was its best */
    int progress;    /* coins, items or enemies so far */
    int target;      /* of these (0: none) */
    PortLevelRules rules;
    char goalRoom[16];
    float goalPos[3];
    float goalRadius;
} PortLevelStatus;
void portLevelStatusGet(PortLevelStatus* out);

/* Why a level can't be played or edited now (English), NULL if it can: in the field, a file loaded, not online,
 * not in a replay, no other mode running (a level's own hold is fine). */
const char* portLevelRefusal(void);
/* PORT_LEND_* while held (port/include/port/mode_lending.h). */
int portLevelLending(void);
/* The story's step now: the file's (while held, the file's own kept one). */
int portLevelStoryNow(void);
/* At start (modes_aurora.c): the frame hook. */
void portLevelsInit(void);

#ifdef __cplusplus
}

#include <string>
#include <utility>
#include <vector>
#include "port/map_edits.h"

/* A level as the editor and the files have it. */
struct PortLevel {
    std::string name;
    int story = 0;
    int goal = PORT_LEVEL_GOAL_REACH;
    int goalCount = 0;
    int timeLimit = 0;
    std::vector<std::pair<std::string, std::vector<PortMapThing>>> rooms; /* in order: the room, its things */
};

/* level_code.cpp. A level as a code ("PCLEVEL1:..."; "" when it can't be one: check it first). */
std::string portLevelEncode(const PortLevel& level);
/* A code (or a file's text) read into a level, checked: false and why (English, plain: for the player) when it
 * isn't one or can't be played. */
bool portLevelDecode(const std::string& text, PortLevel& out, std::string& why);
/* What would keep the level from being kept or shared (English): a number out of range, something the game doesn't
 * have; "" none. A level being made may still lack its start or goal. */
std::string portLevelCheck(const PortLevel& level);
/* That, or what would keep it from being played (no start, a goal it can't reach), "" none. */
std::string portLevelPlayCheck(const PortLevel& level);
/* "How to make a level" (levels.cpp): drawn in the Your levels section and the editor's help window. */
void portLevelTutorialDraw();
/* <user>/levels, made if it isn't there. */
std::string portLevelsDir();
/* Your levels: their ids (file names without .pclevel), newest first. */
std::vector<std::string> portLevelList();
bool portLevelLoad(const std::string& id, PortLevel& out, std::string& why);
bool portLevelSave(const std::string& id, const PortLevel& level);
bool portLevelRemove(const std::string& id);
/* A new id for a level of this name (not one in use). */
std::string portLevelNewId(const std::string& name);
/* The level's things into the map edits' level set, on (portMapEditsLevel*). */
void portLevelPush(const PortLevel& level);
PortLevelRules portLevelRulesOf(const PortLevel& level, const std::string& id);
/* A sign's or a character's words as a shared level may have them: no tags but <p> and <k>, no control
   characters, cut at PORT_LEVEL_SAY. */
std::string portLevelCleanSay(const std::string& say);
/* Tests ($TTYD_LEVEL_FUZZ): n damaged and random codes decoded; how many were taken (0 is right). */
int portLevelFuzz(int n);

/* map_editor.cpp: the editor opened on a level (go: taken to its start first, else here). */
void portLevelEditorOpen(const PortLevel& level, const std::string& id, bool go);
/* The editor has a level open. */
bool portLevelEditorOn();
/* Tests ($TTYD_LEVEL_TEST, levels.cpp): one of the editor's steps ("coins", "save", "close"), logged; the open
   level's id. */
void portLevelEditorTest(const char* what);
std::string portLevelEditorId();
#endif

#endif
