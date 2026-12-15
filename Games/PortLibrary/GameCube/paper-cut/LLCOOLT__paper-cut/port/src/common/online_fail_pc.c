/* Why an online join or session failed, in plain words (port/include/port/online_fail.h).
 *
 * Two tables: the relay's answers (its HTTP statuses as a room opens, its close codes later), each to a kind and
 * the note the connection keeps; and the game's own notes (statesync_net_pc.c: the hellos' refusals, a wrong
 * code, the relay unreachable), each to a kind by a few of its words. A kind has a short title and hint,
 * translated (port/assets/lang/<code>/online-errors.txt). */
#include "port/online_fail.h"
#include "port/online_link.h"
#include "port/online_social.h"
#include "port/statesync.h"
#include "port/tr.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

/* ---- the relay's answers ---- */

/* An HTTP status (as a room opens) or a WebSocket close code (later) from port/relay, with words its text must
   have (NULL: any), to a kind and the note the connection keeps (English). The first row that fits is taken.
   The text: the refusal's reason in brackets ("[no_host] ", its X-Papercut-Refused header, relay versions that send it),
   then the body's first line or the close's reason. A relay from before the header (the live one, for now) has
   the body's words alone: the rows by words after each reason's are its fallback, by status and words.
   A note's words steer the connection (statesync_net_pc.c roomPump, roomRefused): "full for today" stops at once;
   "hosting" asks again for 2 minutes; "second player" asks for player 3 or 4's place; the rest of a status's are
   asked again a while; PORT_WS_RESTARTED is back in at once. A new reason or code from the relay: one row here. */
static const struct {
    int lo, hi;
    const char* word;
    const char* also; /* (a second word it must have too, NULL: none) */
    int kind;
    const char* note;
} kRelayAnswers[] = {
    /* (HTTP, as a room opens: by the relay's reason) */
    {429, 429, "[today]", NULL, PORT_FAIL_BUSY,
     "The relay is full for today: it opens again at midnight UTC. Connecting by address still works."},
    {404, 404, "[no_host]", NULL, PORT_FAIL_NO_ROOM,
     "No one is hosting that room yet: check the code, or ask the host to open it and try again."},
    {404, 404, "[bad_code]", NULL, PORT_FAIL_BAD_CODE, "That isn't a room code: check it with the host."},
    {409, 409, "[watch_full]", NULL, PORT_FAIL_FULL, "As many are watching that room as can: try again later."},
    {409, 409, "[full]", "players", PORT_FAIL_FULL, "That room has as many players as it can: watch it instead."},
    {409, 409, "[full]", NULL, PORT_FAIL_FULL, "That room already has its second player: play as player 3 or 4, or watch."},
    {409, 409, "[host_taken]", NULL, PORT_FAIL_TAKEN, "That room code is taken."},
    /* (a reconnect whose place another game has now) */
    {409, 409, "[expired]", NULL, PORT_FAIL_LOST, "Your place in the room was taken while you were away."},
    {403, 403, "[removed]", NULL, PORT_FAIL_REMOVED, "Removed: the host removed you from the room."},
    /* (too many tries from this address lately, or kept out of that room a while: tried again by itself) */
    {403, 403, "[blocked]", NULL, PORT_FAIL_OTHER,
     "The relay is holding this network's tries back a moment: it tries again by itself."},
    {403, 403, "[slow_room]", NULL, PORT_FAIL_OTHER,
     "The relay is holding this network's tries back a moment: it tries again by itself."},
    {400, 400, "[bad_role]", NULL, PORT_FAIL_OTHER,
     "The relay can't do that yet (it needs an update): use the host's address instead."},
    {426, 426, "[not_websocket]", NULL, PORT_FAIL_NO_SERVICE, "That isn't Paper Cut's relay."},
    /* (HTTP, by status and words: a relay from before the reasons) */
    {429, 429, NULL, NULL, PORT_FAIL_BUSY,
     "The relay is full for today: it opens again at midnight UTC. Connecting by address still works."},
    {500, 599, NULL, NULL, PORT_FAIL_NO_SERVICE, "The relay isn't answering right now: try again later, or connect by address."},
    /* (a wrong code, or the host not there yet: the relay can't tell them apart) */
    {404, 404, "hosting", NULL, PORT_FAIL_NO_ROOM,
     "No one is hosting that room yet: check the code, or ask the host to open it and try again."},
    /* (a relay from before watching or players 3 and 4 in rooms) */
    {400, 400, "role", NULL, PORT_FAIL_OTHER,
     "The relay can't do that yet (it needs an update): use the host's address instead."},
    {409, 409, "full", NULL, PORT_FAIL_FULL, "That room already has its second player: play as player 3 or 4, or watch."},
    {409, 409, "watching", NULL, PORT_FAIL_FULL, "As many are watching that room as can: try again later."},
    {409, 409, "players", NULL, PORT_FAIL_FULL, "That room has as many players as it can: watch it instead."},
    {409, 409, NULL, NULL, PORT_FAIL_TAKEN, "That room code is taken."},
    {403, 403, "removed", NULL, PORT_FAIL_REMOVED, "Removed: the host removed you from the room."},
    {403, 403, "slow", NULL, PORT_FAIL_OTHER,
     "The relay is holding this network's tries back a moment: it tries again by itself."},
    {403, 403, "blocked", NULL, PORT_FAIL_OTHER,
     "The relay is holding this network's tries back a moment: it tries again by itself."},
    /* (closes: a restart, a deploy, the 6-hour cut, the relay's own error or its "try again later", a message too
       long: back in at once, nothing lost) */
    {1001, 1001, NULL, NULL, PORT_FAIL_LOST, PORT_WS_RESTARTED},
    {1009, 1009, NULL, NULL, PORT_FAIL_LOST, PORT_WS_RESTARTED},
    {1011, 1013, NULL, NULL, PORT_FAIL_LOST, PORT_WS_RESTARTED},
    {1007, 1007, NULL, NULL, PORT_FAIL_OTHER, "The relay closed the connection: a message it couldn't split."},
    {1008, 1008, NULL, NULL, PORT_FAIL_OTHER, "The relay closed the connection: this game sent too much at once."},
    {4000, 4000, NULL, NULL, PORT_FAIL_OTHER, PORT_WS_REPLACED}, /* (another took this place with its ticket) */
    {4001, 4001, NULL, NULL, PORT_FAIL_REMOVED, "Removed: the host removed you from the room."},
    /* (the room's key never agreed: the code's second half) */
    {4002, 4002, NULL, NULL, PORT_FAIL_BAD_CODE, "That code isn't right: check its second half."},
};

static int hasWord(const char* text, const char* word) {
    return word == NULL || (text != NULL && strstr(text, word) != NULL);
}

void portOnlineRelayText(const char* headers, const char* line, char* out, size_t cap) {
    /* the X-Papercut-Refused header's value, any case of its name, among the headers before the body */
    static const char kName[] = "x-papercut-refused:";
    const char* end = headers != NULL ? strstr(headers, "\r\n\r\n") : NULL;
    const char* p = headers;
    char reason[40] = "";
    while (p != NULL && end != NULL && p < end) {
        const char* nl = strstr(p, "\r\n");
        size_t k = 0;
        while (k < sizeof(kName) - 1 && p + k < end && (p[k] | 0x20) == kName[k]) {
            k++;
        }
        if (k == sizeof(kName) - 1) {
            size_t n = 0;
            p += k;
            while (*p == ' ') {
                p++;
            }
            while (p < end && *p != '\r' && n < sizeof(reason) - 1) {
                reason[n++] = *p++;
            }
            reason[n] = '\0';
            break;
        }
        p = nl != NULL ? nl + 2 : NULL;
    }
    snprintf(out, cap, "%s%s%s%s", reason[0] != '\0' ? "[" : "", reason, reason[0] != '\0' ? "] " : "",
             line != NULL ? line : "");
}

const char* portOnlineRelayAnswer(int code, const char* text, int* kind) {
    size_t i;
    for (i = 0; i < sizeof(kRelayAnswers) / sizeof(kRelayAnswers[0]); i++) {
        if (code >= kRelayAnswers[i].lo && code <= kRelayAnswers[i].hi && hasWord(text, kRelayAnswers[i].word) &&
            hasWord(text, kRelayAnswers[i].also)) {
            if (kind != NULL) {
                *kind = kRelayAnswers[i].kind;
            }
            return kRelayAnswers[i].note;
        }
    }
    if (kind != NULL) {
        *kind = PORT_FAIL_OTHER;
    }
    return NULL;
}

/* ---- the game's own notes ---- */

/* a few words of each note statesync_net_pc.c (and the test relay, sync_test_relay.py) says, to its kind; the
   first that fits is taken */
static const struct {
    const char* words;
    int kind;
} kNotes[] = {
    {"full for today", PORT_FAIL_BUSY},
    {"newer Paper Cut", PORT_FAIL_NEWER},
    {"older Paper Cut", PORT_FAIL_OLDER},
    {"Different disc release", PORT_FAIL_DISC},
    {"Link Paper Mario 64 to join", PORT_FAIL_LINKED},
    {"Link Super Paper Mario to join", PORT_FAIL_LINKED},
    {"without Super Paper Mario linked", PORT_FAIL_LINKED},
    {"Luigi's partners are on", PORT_FAIL_LINKED},
    {"Pixls are on", PORT_FAIL_LINKED},
    {"Paper Mario 64 partners", PORT_FAIL_LINKED},
    {"linked games on or off", PORT_FAIL_LINKED},
    {"different mods", PORT_FAIL_MODS},
    {"test build (headless)", PORT_FAIL_VERSION},
    {"isn't this version's online play", PORT_FAIL_VERSION},
    {"removed you", PORT_FAIL_REMOVED},
    {"isn't a room code", PORT_FAIL_BAD_CODE},
    {"code isn't right", PORT_FAIL_BAD_CODE},
    {"isn't from this version of Paper Cut", PORT_FAIL_BAD_CODE},
    {"No one is hosting", PORT_FAIL_NO_ROOM},
    {"room is full", PORT_FAIL_FULL},
    {"second player", PORT_FAIL_FULL},
    {"as many players", PORT_FAIL_FULL},
    {"four players already", PORT_FAIL_FULL},
    {"many are watching", PORT_FAIL_FULL},
    {"can't take a third", PORT_FAIL_FULL},
    {"code is taken", PORT_FAIL_TAKEN},
    {"already has a host", PORT_FAIL_TAKEN},
    {"left the room", PORT_FAIL_HOST_LEFT},
    {"couldn't be reached", PORT_FAIL_NO_SERVICE},
    {"wasn't found", PORT_FAIL_NO_SERVICE},
    {"didn't answer", PORT_FAIL_NO_SERVICE},
    {"isn't answering", PORT_FAIL_NO_SERVICE},
    {"network couldn't be started", PORT_FAIL_NO_SERVICE},
    {"secure connection couldn't", PORT_FAIL_NO_SERVICE},
    {"connection to the relay was", PORT_FAIL_NO_SERVICE},
    {"isn't Paper Cut's relay", PORT_FAIL_NO_SERVICE},
    {"relay's address", PORT_FAIL_NO_SERVICE},
};

int portOnlineFailKind(const char* note) {
    size_t i;
    if (note == NULL || note[0] == '\0') {
        return PORT_FAIL_NONE;
    }
    if (strcmp(note, PORT_SYNC_NO_SERVICE) == 0) {
        return PORT_FAIL_NO_SERVICE;
    }
    for (i = 0; i < sizeof(kRelayAnswers) / sizeof(kRelayAnswers[0]); i++) {
        if (strcmp(note, kRelayAnswers[i].note) == 0) {
            return kRelayAnswers[i].kind;
        }
    }
    for (i = 0; i < sizeof(kNotes) / sizeof(kNotes[0]); i++) {
        if (strstr(note, kNotes[i].words) != NULL) {
            return kNotes[i].kind;
        }
    }
    return PORT_FAIL_OTHER;
}

int portOnlineFailNow(void) {
    return portStateSyncPhase() == PORT_SYNC_FAILED ? portOnlineFailKind(portStateSyncNote()) : PORT_FAIL_NONE;
}

const char* portOnlineFailKey(int kind) {
    static const char* const kKeys[PORT_FAIL_COUNT] = {
        "none",  "no_service", "no_room",   "bad_code", "full",    "newer", "older", "version", "disc",
        "linked", "mods",      "host_left", "removed",  "lost",    "busy",  "timeout", "taken", "other"};
    return kind >= 0 && kind < PORT_FAIL_COUNT ? kKeys[kind] : "?";
}

/* ---- the words ---- */

static const char* const kTitles[PORT_FAIL_COUNT] = {
    "",
    "Can't reach the online service.",
    "No room has that code.",
    "That code isn't right.",
    "That room is full.",
    "Your friend has a newer Paper Cut.",
    "Your friend has an older Paper Cut.",
    "Your Paper Cut versions don't match.",
    "Your game discs don't match.",
    "Your linked games don't match.",
    "Your mods don't match.",
    "The host left the room.",
    "The host removed you from the room.",
    "Connection lost.",
    "The online service is full for today.",
    "Joining is taking too long.",
    "That room code is in use.",
    "Couldn't connect.",
};

static const char* const kHints[PORT_FAIL_COUNT] = {
    "",
    "Check your internet connection, then try again.",
    "Check the code, or ask the host to open the room first.",
    "Check the code with the host and type it again.",
    "Ask the host to make room, or try again later.",
    "Update yours, then join again.",
    "Ask them to update, then join again.",
    "Both players need the same version.",
    "Both players need the same release: US, JP or EU.",
    "Every player needs the same linked games on or off.",
    "Both players need the same mods on.",
    "You can join again once they're back.",
    "You can join another room.",
    "Try again to rejoin the room.",
    "It opens again at %s your time. Playing by address still works.",
    "The host may be in a menu or loading.",
    "Host again to get a new code.",
    "",
};

/* midnight UTC (the relay's free day starts again) in this computer's own time, "HH:MM" */
static void resetTime(char* out, size_t cap) {
    const time_t now = time(NULL);
    struct tm utc, here;
    time_t next;
#ifdef _WIN32
    gmtime_s(&utc, &now);
#else
    gmtime_r(&now, &utc);
#endif
    next = now + (time_t)((23 - utc.tm_hour) * 3600 + (59 - utc.tm_min) * 60 + (60 - utc.tm_sec));
#ifdef _WIN32
    localtime_s(&here, &next);
#else
    localtime_r(&next, &here);
#endif
    snprintf(out, cap, "%02d:%02d", here.tm_hour, here.tm_min);
}

static const char* tr(const char* english, int game) {
    return game ? portTrGame(english) : portTr(english);
}

void portOnlineFailText(int kind, const char* note, int game, char* title, size_t titleCap, char* hint,
                        size_t hintCap) {
    if (kind <= PORT_FAIL_NONE || kind >= PORT_FAIL_COUNT) {
        kind = PORT_FAIL_OTHER;
    }
    if (note == NULL) {
        note = "";
    }
    snprintf(title, titleCap, "%s", tr(kTitles[kind], game));
    hint[0] = '\0';
    switch (kind) {
        case PORT_FAIL_BUSY: {
            char at[16];
            resetTime(at, sizeof(at));
            snprintf(hint, hintCap, tr(kHints[kind], game), at);
            return;
        }
        case PORT_FAIL_DISC: {
            /* (the note says each release: "Different disc release (yours US, your friend's JP)") */
            char mine[8] = "", theirs[8] = "";
            const char* f = strstr(note, "your friend's ");
            if (sscanf(note, "Different disc release (yours %7[A-Z?]", mine) == 1 && f != NULL &&
                sscanf(f + 14, "%7[A-Z?0-9]", theirs) == 1 && strcmp(mine, theirs) != 0) {
                snprintf(hint, hintCap, tr("Yours is %s, your friend's is %s. Both need the same release.", game), mine,
                         theirs);
                return;
            }
            break;
        }
        case PORT_FAIL_LINKED:
            /* (protocol 13: the rest is taken from the host; a game only this device can link is not) */
            if (strstr(note, "Link Paper Mario 64 to join") != NULL) {
                snprintf(hint, hintCap, "%s", tr("Link Paper Mario 64 to join this game: Settings, Games and mods, Your games.", game));
                return;
            }
            if (strstr(note, "Link Super Paper Mario to join") != NULL) {
                snprintf(hint, hintCap, "%s", tr("Link Super Paper Mario to join this game: Settings, Games and mods, Your games.", game));
                return;
            }
            if (strstr(note, "Luigi's partners") != NULL) {
                snprintf(hint, hintCap, "%s", tr("Turn Luigi's partners on for every player, or off.", game));
                return;
            }
            if (strstr(note, "Pixls") != NULL) {
                snprintf(hint, hintCap, "%s", tr("Turn Pixls on for every player, or off.", game));
                return;
            }
            if (strstr(note, "Paper Mario 64") != NULL) {
                snprintf(hint, hintCap, "%s", tr("Turn the Paper Mario 64 partners on for every player, or off.", game));
                return;
            }
            break;
        case PORT_FAIL_FULL:
            if (strstr(note, "watch") != NULL && strstr(note, "watch it") == NULL) {
                snprintf(hint, hintCap, "%s", tr("Try again later.", game));
                return;
            }
            break;
        case PORT_FAIL_TIMEOUT:
            if (note[0] != '\0') {
                /* (the step's own hint, English: online_status_pc.c stepHint) */
                snprintf(hint, hintCap, "%s", tr(note, game));
                return;
            }
            break;
        case PORT_FAIL_OTHER:
            /* (no kind of its own: the note's own words, translated) */
            snprintf(hint, hintCap, "%s", portOnlineNoteTr(note, game));
            return;
        default:
            break;
    }
    snprintf(hint, hintCap, "%s", tr(kHints[kind], game));
}

int portOnlineFailRetry(int kind) {
    switch (kind) {
        case PORT_FAIL_NEWER:
        case PORT_FAIL_OLDER:
        case PORT_FAIL_VERSION:
        case PORT_FAIL_DISC:
        case PORT_FAIL_LINKED:
        case PORT_FAIL_MODS:
        case PORT_FAIL_REMOVED:
        case PORT_FAIL_BAD_CODE: /* (the same code again: the player types it anew) */
            return 0; /* (trying again changes nothing: one game changes first) */
        default:
            return 1;
    }
}

/* ---- tests ---- */

static struct {
    char where[24];
    int kind;
} sShown[4];

void portOnlineFailShown(int kind, const char* where, const char* note) {
    char title[160], hint[300];
    int i, slot = -1;
    for (i = 0; i < 4; i++) {
        if (strcmp(sShown[i].where, where) == 0) {
            if (sShown[i].kind == kind) {
                return;
            }
            slot = i;
            break;
        }
        if (slot < 0 && sShown[i].where[0] == '\0') {
            slot = i;
        }
    }
    if (slot < 0) {
        slot = 0;
    }
    snprintf(sShown[slot].where, sizeof(sShown[slot].where), "%s", where);
    sShown[slot].kind = kind;
    portOnlineFailText(kind, note, 0, title, sizeof(title), hint, sizeof(hint));
    ssLog("fail: shown %s (%s): %s | %s", portOnlineFailKey(kind), where, title, hint);
}

void portOnlineFailForget(const char* where) {
    int i;
    for (i = 0; i < 4; i++) {
        if (strcmp(sShown[i].where, where) == 0) {
            sShown[i].where[0] = '\0';
            sShown[i].kind = PORT_FAIL_NONE;
        }
    }
}

const char* portOnlineFailFoot(int back) {
    return portTrGame(back == 2 ? "{A} Choose" : back ? "{A} Choose   {B} Back" : "{A} Choose   {B} Keep waiting");
}
