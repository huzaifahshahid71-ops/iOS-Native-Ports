#ifndef PORT_REPLAY_COMPAT_H
#define PORT_REPLAY_COMPAT_H

/* Replays across versions (docs/REPLAYS.md, "Across versions"; port/src/common/replay_compat.c).
 *
 * A replay is input, so it plays back only on game code that does the same with it. Two numbers say
 * whether this build's does:
 *
 * - The format (PORT_REPLAY_FORMAT): how the file is laid out. 1 is 0.3.0's (PCRPLAY1, no trailers);
 *   2 is 0.4.x's and 0.5.x's (PCRPLAY2 for four controllers, the ghost, MODE, MQST and RAND
 *   trailers); 3 adds the VERS trailer that names both numbers. A build reads every format up to its
 *   own; a file of a later one (or a later magic, PCRPLAY3 on) is a newer Paper Cut's.
 * - The game logic (PORT_GAME_LOGIC): which game code made it. Bump it with any change that makes the
 *   same input play differently (a fix in the game's code or the port's that changes what happens, a
 *   setting that changes play turned on by default, a new random draw), and never otherwise: builds of
 *   the same logic play each other's replays, whatever their version string says (a dev build of
 *   a release's code included). Releases before the VERS trailer are known by their version string
 *   (kShipped in replay_compat.c).
 *
 * A file with no VERS trailer from a build this table doesn't know (a dev build before 0.6.0) is
 * "unknown": it plays, with a word that it may go out of step, as before. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_REPLAY_FORMAT 3
#define PORT_GAME_LOGIC 6

/* the formats */
#define PORT_REPLAY_FORMAT_030 1 /* 0.3.0: PCRPLAY1, input and checks only */
#define PORT_REPLAY_FORMAT_040 2 /* 0.4.0 to 0.5.x: PCRPLAY2 and the trailers */

typedef enum PortReplayCompat {
    PORT_REPLAY_SAME = 0,      /* the same game logic: plays in step */
    PORT_REPLAY_UNKNOWN,       /* a build this one can't place: it plays, and may go out of step */
    PORT_REPLAY_OLDER_LOGIC,   /* an earlier release's game: it can't play here (that release plays it) */
    PORT_REPLAY_NEWER_LOGIC,   /* a later release's game: update to play it */
    PORT_REPLAY_NEWER_FORMAT,  /* a later release's file: update to play it */
} PortReplayCompat;

/* The game logic a release's version string had, for files without the VERS trailer ("0.4.1",
 * "v0.5.0", "0.4.1-rc2"); 0 for one it doesn't know ("dev", "dev+b9424b37a", a later release). */
int portReplayLogicOf(const char* version);

/* The format a file without the VERS trailer is, from its version string: 1 (0.3.0) or 2. */
int portReplayFormatOf(const char* version);

/* Whether a replay plays here: its format and logic (0 for none known: no trailer and a version
 * portReplayLogicOf doesn't know), its version string, and this build's version string (a file of
 * this very build is the same logic whatever its numbers). */
PortReplayCompat portReplayCompat(int format, int logic, const char* version, const char* thisVersion);

/* A file's magic, PCRPLAY<n>: n (1 or 2 today; a later one is a newer format's), or 0 when it isn't one. */
int portReplayMagicNumber(const unsigned char* data, unsigned long size);

#ifdef __cplusplus
}
#endif

#endif
