/* Online play's people and words (port/include/port/online_social.h): friends by code, streamer mode, the
 * protocol table for cross-version play, and online notes translated with their values. Plain C, every
 * build; nothing here changes the game or what crosses between games but the hello's spare word (the table's
 * version: statesync_net_pc.c). */
#include "port/online_social.h"
#include "port/labs.h"
#include "port/file_pc.h"
#include "port/hub.h"
#include "port/letters.h"
#include "port/online.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ---- cross-version play ----
 * Which release first played each protocol (PORT_SYNC_PROTOCOL, port/include/port/statesync.h). A bump adds
 * its row here (tools/port/sync_protocol.py fails while the protocol has none): the version that ships it. */
#define SYNC_SINCE(proto, version) {proto, version},
static const struct {
    unsigned proto;
    const char* version;
} kSince[] = {
    SYNC_SINCE(3, "0.5.0")
    SYNC_SINCE(4, "0.5.1")
    SYNC_SINCE(5, "0.5.1")
    SYNC_SINCE(6, "0.6.0")
    SYNC_SINCE(7, "0.6.0")
    SYNC_SINCE(8, "0.6.0")
    SYNC_SINCE(9, "0.7.0") /* (protocol 9 was never released on its own: 0.7.0 is the first release that plays it) */
    SYNC_SINCE(10, "0.7.0")
    SYNC_SINCE(11, "0.7.0")
    SYNC_SINCE(12, "0.7.0")
    SYNC_SINCE(13, "0.7.0")
};

const char* portSyncLowestVersion(unsigned proto) {
    size_t i;
    for (i = 0; i < sizeof(kSince) / sizeof(kSince[0]); i++) {
        if (kSince[i].proto == proto) {
            return kSince[i].version;
        }
    }
    return NULL;
}

unsigned portSyncPackVersion(const char* version) {
    unsigned major = 0, minor = 0, patch = 0;
    if (version == NULL || sscanf(version, "%u.%u.%u", &major, &minor, &patch) < 2 || major > 255 || minor > 255 ||
        patch > 255) {
        return 0;
    }
    return major << 16 | minor << 8 | patch;
}

void portSyncUnpackVersion(unsigned packed, char* out, size_t size) {
    if (packed == 0 || packed > 0xFFFFFFu) {
        snprintf(out, size, "%s", "");
        return;
    }
    snprintf(out, size, "%u.%u.%u", packed >> 16 & 0xFF, packed >> 8 & 0xFF, packed & 0xFF);
}

/* ---- online notes, translated with their values ----
 * The notes with values (statesync_net_pc.c's refusal): each a printf pattern of %s (with a precision or not)
 * conversions only, the same in every language (gen_lang.py checks a translation's conversions). */
static const char* const kNotePatterns[] = {
    "Different disc release (yours %s, your friend's %s): both need the same release.",
    "Different disc release (yours %s revision %.2s, your friend's %.2s): both need the same release.",
    "Can't join: that room's game differs from yours (version, disc, mods). Yours: %s",
};

/* note read by pattern: 1 and its values (at most 3, each at most 159 bytes) */
static int matchPattern(const char* pat, const char* note, char vals[3][160], int* n) {
    *n = 0;
    while (*pat != '\0') {
        if (*pat == '%' && pat[1] != '%') {
            const char* lit;
            size_t litLen = 0;
            const char* at;
            /* the conversion: %s or %.<n>s */
            pat++;
            while (*pat != '\0' && *pat != 's') {
                pat++;
            }
            if (*pat != 's' || *n >= 3) {
                return 0;
            }
            pat++;
            /* the value: up to the pattern's next literal piece */
            lit = pat;
            while (lit[litLen] != '\0' && lit[litLen] != '%') {
                litLen++;
            }
            if (litLen == 0) {
                at = note + strlen(note);
            } else {
                char piece[128];
                snprintf(piece, sizeof(piece), "%.*s", (int)(litLen < sizeof(piece) - 1 ? litLen : sizeof(piece) - 1),
                         lit);
                at = strstr(note, piece);
                if (at == NULL) {
                    return 0;
                }
            }
            if ((size_t)(at - note) >= sizeof(vals[0])) {
                return 0;
            }
            snprintf(vals[*n], sizeof(vals[0]), "%.*s", (int)(at - note), note);
            (*n)++;
            note = at;
            continue;
        }
        if (*pat == '%') {
            pat++; /* (%%: a percent sign) */
        }
        if (*pat != *note) {
            return 0;
        }
        pat++;
        note++;
    }
    return *note == '\0';
}

const char* portOnlineNoteTr(const char* note, int game) {
    static char out[2][512];
    static int which;
    size_t i;
    if (note == NULL || note[0] == '\0') {
        return "";
    }
    for (i = 0; i < sizeof(kNotePatterns) / sizeof(kNotePatterns[0]); i++) {
        char vals[3][160];
        int n;
        if (strchr(note, '%') == NULL && matchPattern(kNotePatterns[i], note, vals, &n)) {
            const char* tr = game ? portTrGame(kNotePatterns[i]) : portTr(kNotePatterns[i]);
            which ^= 1;
            snprintf(out[which], sizeof(out[which]), tr, vals[0], vals[1], vals[2]);
            return out[which];
        }
    }
    return game ? portTrGame(note) : portTr(note);
}

/* ---- streamer mode ---- */
static int* streamerSetting(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("streamer_mode", 0, 0, 1);
    }
    return sOn;
}

int portStreamerMode(void) {
    return streamerSetting() != NULL && *streamerSetting() != 0 && portLabOn("streamer");
}

void portStreamerSetMode(int on) {
    if (streamerSetting() != NULL) {
        *streamerSetting() = on != 0;
        portSettingsSave();
        printf("[online] streamer mode %s\n", on ? "on" : "off");
        fflush(stdout);
    }
}

void portStreamerCode(const char* code, char* out, size_t size) {
    size_t i;
    if (!portStreamerMode()) {
        if (out != code) { /* (the same buffer: left as it is) */
            snprintf(out, size, "%s", code != NULL ? code : "");
        }
        return;
    }
    /* (a '#' a letter, as tall as them: the game's '*' sits high, so the dash between read as "****_****",
       review) */
    for (i = 0; code != NULL && code[i] != '\0' && i + 1 < size; i++) {
        out[i] = code[i] == '-' || code[i] == ' ' || code[i] == '.' || code[i] == ':' ? code[i] : '#';
    }
    if (size > 0) {
        out[i < size ? i : size - 1] = '\0';
    }
    {
        /* (tests: once a run, that a code or address was hidden: the pictures show where) */
        static int sSaid;
        if (!sSaid && size > 0 && code != NULL && code[0] != '\0') {
            sSaid = 1;
            printf("[online] streamer mode: a code or address shown as %s\n", out);
            fflush(stdout);
        }
    }
}

/* ---- friends by code ----
 * <user>/friends.txt: a line each, most recent first: <CODE> <hosted 0|1> <unix time> <name, percent-encoded>
 * [<letters address>] (0.6.0's letters from friends, port/letters.h: "-" when their game never said it; a build
 * before it reads the first four).
 * Read once, written when it changes (at most once a minute while the same room plays). */
typedef struct Friend {
    char code[PORT_ONLINE_CODE_LENGTH + 1];
    int hosted;
    long long at;
    char name[SS_NAME];
    char mail[PORT_LETTERS_ADDRESS + 1]; /* their letters address, "" unknown */
} Friend;

static Friend sFriends[PORT_FRIENDS_MAX];
static int sFriendCount = -1;
static int sDirty;

static void friendsPath(char* out, size_t size) {
    const char* user = portSettingsUserPath();
    snprintf(out, size, "%s/friends.txt", user != NULL ? user : ".");
}

static int hexOf(char c) {
    return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
}

/* a name as kept: no control characters or markup (< > { }), as the games' names are */
static void cleanName(const char* in, char* out, size_t size, int percent) {
    size_t n = 0;
    while (*in != '\0' && n + 1 < size) {
        unsigned char c = (unsigned char)*in++;
        if (percent && c == '%' && hexOf(in[0]) >= 0 && hexOf(in[1]) >= 0) {
            c = (unsigned char)(hexOf(in[0]) * 16 + hexOf(in[1]));
            in += 2;
        }
        if (c < 0x20 || c == 0x7F || c == '<' || c == '>' || c == '{' || c == '}') {
            continue;
        }
        out[n++] = (char)c;
    }
    out[n] = '\0';
}

static int codeOk(const char* code) {
    size_t i;
    if (strlen(code) != PORT_ONLINE_CODE_LENGTH) {
        return 0;
    }
    for (i = 0; code[i] != '\0'; i++) {
        if (strchr(PORT_ONLINE_CODE_CHARS, code[i]) == NULL) {
            return 0;
        }
    }
    return 1;
}

static void friendsLoad(void) {
    char path[1024], line[256];
    FILE* f;
    if (sFriendCount >= 0) {
        return;
    }
    sFriendCount = 0;
    friendsPath(path, sizeof(path));
    f = portFopen(path, "r");
    if (f == NULL) {
        return;
    }
    while (sFriendCount < PORT_FRIENDS_MAX && fgets(line, sizeof(line), f) != NULL) {
        Friend* F = &sFriends[sFriendCount];
        char code[16], name[160], mail[16] = "";
        int hosted;
        long long at;
        if (line[0] == '#' || sscanf(line, "%15s %d %lld %159s %15s", code, &hosted, &at, name, mail) < 4 ||
            !codeOk(code)) {
            continue;
        }
        snprintf(F->code, sizeof(F->code), "%s", code);
        snprintf(F->mail, sizeof(F->mail), "%s", codeOk(mail) ? mail : "");
        F->hosted = hosted != 0;
        F->at = at;
        cleanName(name, F->name, sizeof(F->name), 1);
        if (F->name[0] != '\0') {
            sFriendCount++;
        }
    }
    fclose(f);
}

static void friendsSave(void) {
    char path[1024], tmp[1040];
    FILE* f;
    int i;
    friendsPath(path, sizeof(path));
    snprintf(tmp, sizeof(tmp), "%s.new", path);
    f = portFopen(tmp, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut: people you've played with online (this device only): code, hosted, time, name\n");
    for (i = 0; i < sFriendCount; i++) {
        const unsigned char* c;
        fprintf(f, "%s %d %lld ", sFriends[i].code, sFriends[i].hosted, sFriends[i].at);
        for (c = (const unsigned char*)sFriends[i].name; *c != '\0'; c++) {
            if ((*c >= '0' && *c <= '9') || (*c >= 'A' && *c <= 'Z') || (*c >= 'a' && *c <= 'z') || *c == '-' ||
                *c == '_' || *c == '.') {
                fputc(*c, f);
            } else {
                fprintf(f, "%%%02X", *c);
            }
        }
        fprintf(f, " %s\n", sFriends[i].mail[0] != '\0' ? sFriends[i].mail : "-");
    }
    if (!portCloseWritten(f)) { /* (the error flag too: a write the flush didn't see failing) */
        portRemove(tmp);
        return;
    }
    portRename(tmp, path);
    sDirty = 0;
}

/* name met in the room code (hosted: this game hosted it; mail: their letters address, NULL when their game
   hasn't said it): first in the list, kept or added */
static void remember(const char* code, const char* name, int hosted, const char* mail) {
    Friend F;
    int i, at = -1;
    friendsLoad();
    for (i = 0; i < sFriendCount; i++) {
        if (!strcmp(sFriends[i].code, code) && !strcmp(sFriends[i].name, name)) {
            at = i;
            break;
        }
    }
    if (at == 0 && sFriends[0].hosted == hosted && (mail == NULL || !strcmp(sFriends[0].mail, mail))) {
        sFriends[0].at = (long long)time(NULL);
        return; /* (already first: its time kept in memory, written with the next change) */
    }
    memset(&F, 0, sizeof(F));
    snprintf(F.code, sizeof(F.code), "%s", code);
    snprintf(F.name, sizeof(F.name), "%s", name);
    snprintf(F.mail, sizeof(F.mail), "%s", mail != NULL ? mail : at >= 0 ? sFriends[at].mail : "");
    if (mail != NULL && (at < 0 || strcmp(sFriends[at].mail, mail) != 0)) {
        printf("[friends] '%s' can be written to (letters address %.2s******)\n", name, mail);
    }
    F.hosted = hosted;
    F.at = (long long)time(NULL);
    if (at < 0) {
        at = sFriendCount < PORT_FRIENDS_MAX ? sFriendCount++ : PORT_FRIENDS_MAX - 1; /* (the oldest goes) */
    }
    memmove(&sFriends[1], &sFriends[0], sizeof(Friend) * (size_t)at);
    sFriends[0] = F;
    sDirty = 1;
    printf("[friends] remembered player '%s' of room %.4s-****%s\n", name, code, hosted ? " (hosted)" : "");
    fflush(stdout);
}

void portFriendsFrame(void) {
    static unsigned sFrame;
    char code[16];
    const char* shown;
    int p, n = 0;
    if (!portLabOn("friends")) {
        return; /* (a Lab off: nobody remembered, no letters: port/include/port/labs.h) */
    }
    portLettersFrame(); /* (letters from friends: each frame) */
    if (++sFrame % 120 != 0) {
        return;
    }
    if (sDirty && sFrame % 3600 == 0) {
        friendsSave();
    }
    if (!portStateSyncOn() || portStateSyncPhase() != PORT_SYNC_LINKED) {
        if (sDirty) {
            friendsSave(); /* (the room over: written now) */
        }
        return;
    }
    shown = portStateSyncCode();
    for (; *shown != '\0' && n + 1 < (int)sizeof(code); shown++) {
        if (*shown != '-') {
            code[n++] = *shown;
        }
    }
    code[n] = '\0';
    if (!codeOk(code)) {
        return; /* (by address: no code to come back to) */
    }
    for (p = 1; p <= SS_PLAYERS; p++) {
        char name[SS_NAME];
        if (p == ssNetMe() || !ssPeerOf(p)->valid) {
            continue;
        }
        cleanName(portStateSyncPlayerName(p), name, sizeof(name), 0);
        if (name[0] != '\0') {
            remember(code, name, ssNetIsHost(), portLettersOf(p));
        }
    }
}

int portFriendsCount(void) {
    if (!portLabOn("friends")) {
        return 0;
    }
    friendsLoad();
    return sFriendCount;
}

int portFriendsGet(int i, char* name, size_t nameSize, char* code, size_t codeSize, int* hosted) {
    friendsLoad();
    if (i < 0 || i >= sFriendCount) {
        return 0;
    }
    snprintf(name, nameSize, "%s", sFriends[i].name);
    snprintf(code, codeSize, "%s", sFriends[i].code);
    *hosted = sFriends[i].hosted;
    return 1;
}

void portFriendsForget(int i) {
    friendsLoad();
    if (i < 0 || i >= sFriendCount) {
        return;
    }
    memmove(&sFriends[i], &sFriends[i + 1], sizeof(Friend) * (size_t)(sFriendCount - i - 1));
    sFriendCount--;
    friendsSave();
}

int portFriendsPlayAgain(int i, const char** why) {
    char code[16];
    int hosted;
    friendsLoad();
    if (i < 0 || i >= sFriendCount) {
        *why = "That friend isn't in the list any more.";
        return 0;
    }
    if (portStateSyncOn()) {
        *why = "Leave the room you're in first.";
        return 0;
    }
    if (portHubState() != PORT_HUB_OFF) {
        portHubLeave(); /* (a room and a hub never at once) */
    }
    snprintf(code, sizeof(code), "%s", sFriends[i].code);
    hosted = sFriends[i].hosted;
    if (!(hosted ? portStateSyncHostCode(code) : portStateSyncJoin(code))) {
        *why = portStateSyncNote()[0] != '\0' ? portStateSyncNote() : "Couldn't join.";
        return 0;
    }
    return 1;
}

int portFriendsInviteLink(int i, char* out, size_t size) {
    friendsLoad();
    if (i < 0 || i >= sFriendCount) {
        return 0;
    }
    snprintf(out, size, "papercut://join/%.4s-%.4s", sFriends[i].code, sFriends[i].code + 4);
    return 1;
}

int portFriendsMail(int i, char* out, size_t size) {
    friendsLoad();
    if (i < 0 || i >= sFriendCount || sFriends[i].mail[0] == '\0') {
        return 0;
    }
    snprintf(out, size, "%s", sFriends[i].mail);
    return 1;
}

int portFriendsNameOfMail(const char* mail, char* name, size_t size) {
    int i;
    friendsLoad();
    for (i = 0; mail != NULL && mail[0] != '\0' && i < sFriendCount; i++) {
        if (!strcmp(sFriends[i].mail, mail)) {
            snprintf(name, size, "%s", sFriends[i].name);
            return 1;
        }
    }
    return 0;
}
