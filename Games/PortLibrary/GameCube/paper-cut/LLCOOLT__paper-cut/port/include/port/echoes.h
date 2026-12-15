#ifndef PORT_ECHOES_H
#define PORT_ECHOES_H
/* Paper echoes (docs/PAPER_ECHOES.md): faint paper silhouettes of other players
 * passing through the room you're in, each a few seconds of someone's walk.
 *
 * - The relay's side (port/relay/src/index.js, the Echoes class): an area's
 *   echoes (a map's first three letters) in one store; each map's newest sent.
 * - The fetching and sending (port/settings/features/echoes.cpp, on threads of
 *   their own): an area's echoes fetched as the player enters it and kept for
 *   30 minutes; now and then a few seconds of Mario's walk sent, at most one a
 *   room visit; the Lab ("echoes") and the setting (Multiplayer: Paper echoes).
 * - The recording and the drawing (port/src/aurora/echoes_aurora.c).
 *
 * None of it is the game's state: Mario's place is only read, the echoes are
 * poses of our own drawn see-through, with no collision, and no random number
 * of the game's is taken. They are off while a replay records or plays. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_ECHO_SAMPLES_MAX 40

typedef struct PortEchoSample {
    short x, y, z;
    unsigned char dir;  /* the facing, tens of degrees (0-35) */
    unsigned char pose; /* PORT_ECHO_POSE_* (+ PORT_ECHO_POSE_BACK: seen from behind) */
} PortEchoSample;

enum {
    PORT_ECHO_POSE_STAND,
    PORT_ECHO_POSE_WALK,
    PORT_ECHO_POSE_RUN,
    PORT_ECHO_POSE_JUMP,
    PORT_ECHO_POSE_FALL,
    PORT_ECHO_POSES,
    PORT_ECHO_POSE_BACK = 8,
};

typedef struct PortEcho {
    char map[16];
    int hero;  /* the Play as pick (port/luigi.h; 0 Mario) */
    int every; /* ms between samples */
    int count;
    PortEchoSample s[PORT_ECHO_SAMPLES_MAX];
} PortEcho;

/* Whether echoes are fetched, shown and sent now: the Lab and the setting on,
 * a relay (or the tests' stand-in), no replay recording or playing. */
int portEchoesOn(void);

/* An area's echoes wanted (the map now): fetched unless kept less than 30
 * minutes (an older relay without echoes: asked once a run, then left). */
void portEchoesWant(const char* map);
/* the echoes of map, as fetched: their count, and each (copied) */
int portEchoesCount(const char* map);
int portEchoesGet(const char* map, int i, PortEcho* out);

/* Whether an echo may be sent now (one every few minutes at most, none to an
 * older relay); then sends it (on a thread). */
int portEchoesMaySend(void);
void portEchoesSend(const PortEcho* e);

/* src/system.c, each frame: Mario's walk recorded, the room's echoes drawn
 * (echoes_aurora.c). */
void portEchoesFrame(void);

/* Options where an echo is met (echoes_aurora.c: the Options window's prompt over an echo Mario stands by; the
 * game's Y, a click or a tap on it opens the echoes' Options, port/include/port/pou.h): the prompt's box in
 * window points (left, top, right, bottom) while it is drawn, else 0; and a mouse click on it (echoes.cpp). */
int portEchoesPromptBox(float out[4]);
void portEchoesOptionsClick(void);

#ifdef __cplusplus
}
#endif

#endif
