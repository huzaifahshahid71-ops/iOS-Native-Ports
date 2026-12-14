/* Why an online join or session failed, in plain words (port/src/common/online_fail_pc.c).
 *
 * Every failure the game can tell apart has a kind (PORT_FAIL_*), a short title and a short hint, both
 * translated (port/assets/lang/<code>/online-errors.txt), and the rows that make sense for it (Try again, Back;
 * Check for updates when the friend's Paper Cut is newer). The join's window (online_status_pc.c), the room's
 * "where now" window (online_end_pc.c) and the Start menu's Multiplayer page all say the same.
 *
 * The relay's answers (an HTTP status when a room is opened, a WebSocket close code later) are read through one
 * table, kRelayAnswers in online_fail_pc.c: a new code from the relay is one line there, its kind and the note
 * the connection keeps (the note's words are what statesync_net_pc.c decides "try again" or "stop" by). */
#ifndef PORT_ONLINE_FAIL_H
#define PORT_ONLINE_FAIL_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_FAIL_NONE,
    PORT_FAIL_NO_SERVICE, /* the relay can't be reached (no internet, its address, nothing answers) */
    PORT_FAIL_NO_ROOM,    /* no room by that code (no one hosts it) */
    PORT_FAIL_BAD_CODE,   /* the code isn't a code, or its second half is wrong */
    PORT_FAIL_FULL,       /* the room has no place left */
    PORT_FAIL_NEWER,      /* the friend's Paper Cut is newer: this one updates */
    PORT_FAIL_OLDER,      /* the friend's is older: theirs updates */
    PORT_FAIL_VERSION,    /* another build of the same kind can't play (test build, another program) */
    PORT_FAIL_DISC,       /* another disc release (US, JP, EU, or its revision) */
    PORT_FAIL_LINKED,     /* the linked games (PM64 partners, Pixls) or Luigi's partners differ */
    PORT_FAIL_MODS,       /* other mods on */
    PORT_FAIL_HOST_LEFT,  /* the host left, or was gone for the whole wait */
    PORT_FAIL_REMOVED,    /* the host removed this player */
    PORT_FAIL_LOST,       /* the connection lost while playing (after the automatic reconnects) */
    PORT_FAIL_BUSY,       /* the relay's free day used up (its 429) */
    PORT_FAIL_TIMEOUT,    /* a join step took too long */
    PORT_FAIL_TAKEN,      /* a host's room code is someone else's room now */
    PORT_FAIL_OTHER,      /* anything else: the note's own words */
    PORT_FAIL_COUNT
};

/* the relay's answer: code an HTTP status (100-599) or a close code (1000-4999), text its words (the body's
   first line, the close's reason; may be NULL). The note the connection keeps for it (English, one of the
   table's), NULL when no row has it; *kind its PORT_FAIL_* (may be NULL). Thread-safe (the table only). */
const char* portOnlineRelayAnswer(int code, const char* text, int* kind);
/* a refused open's text for that table: "[<reason>] <line>", the reason its X-Papercut-Refused header's (headers:
   the answer from its status line, NUL-ended), or the body's line alone without the header (an older relay) */
void portOnlineRelayText(const char* headers, const char* line, char* out, size_t cap);

/* a note's kind (portStateSyncNote's, English): the table's notes first, then the words the game itself says */
int portOnlineFailKind(const char* note);
/* the failure now (the session's phase is PORT_SYNC_FAILED), PORT_FAIL_NONE else */
int portOnlineFailNow(void);
/* a short key for logs and tests ("no_room") */
const char* portOnlineFailKey(int kind);

/* the title and hint for a kind (note: the session's note, for its values: the disc releases, the builds),
   translated, in the game's encoding (game 1) or UTF-8 (game 0) */
void portOnlineFailText(int kind, const char* note, int game, char* title, size_t titleCap, char* hint,
                        size_t hintCap);
/* the rows that make sense: Try again (not for another version, disc or mods, nor when removed) */
int portOnlineFailRetry(int kind);

/* logged once per kind and place, for tests: "fail: shown <key> (<where>): <title> | <hint>" */
void portOnlineFailShown(int kind, const char* where, const char* note);
void portOnlineFailForget(const char* where);

/* the buttons' line under a window (back 1: "{A} Choose  {B} Back", 0: "... {B} Keep waiting", 2: "{A} Choose"
   alone), translated, the game's encoding: the game draws {A} and {B} as its own button pictures (button_markup.h) */
const char* portOnlineFailFoot(int back);

#ifdef __cplusplus
}
#endif

#endif
