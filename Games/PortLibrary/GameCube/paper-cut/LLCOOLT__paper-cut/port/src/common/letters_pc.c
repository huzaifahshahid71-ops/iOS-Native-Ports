/* Letters from friends (port/include/port/letters.h): this device's letters address and key, the letters kept,
 * the addresses heard in rooms, and the relay's box asked (the transport: Aurora's port/settings/features/letters.cpp,
 * or the tests' stand-in). Plain C, every build; nothing here touches the game. */
#include "port/letters.h"
#include "port/labs.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/notes.h"
#include "port/online.h"
#include "port/online_social.h"
#include "port/settings.h"
#include "port/statesync.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture (a literal: kept) */

#define KEY_LENGTH 32
#define KEEP_SECONDS (7 * 24 * 3600) /* a letter's week, from when it was sent (the relay's MAIL_KEEP_MS) */
#define FIRST_CHECK_FRAMES 3600      /* a minute into play */
#define CHECK_FRAMES 54000           /* then every 15 minutes */
#define OPEN_CHECK_MS 60000          /* the Mailbox SP opened: at most once a minute */
#define SAY_FRAMES 1800              /* the address said in a room again every 30 s (and when someone comes) */

typedef struct Letter {
    char id[16];
    char from[PORT_LETTERS_ADDRESS + 1];
    int phrase, word;
    long long sent;
    int unread;
} Letter;

static struct {
    int loaded;
    char address[PORT_LETTERS_ADDRESS + 1];
    char key[KEY_LENGTH + 1];
    Letter letters[PORT_LETTERS_MAX];
    int count;
    char heard[SS_PLAYERS + 1][PORT_LETTERS_ADDRESS + 1];
    unsigned frame, nextCheck, saidAt, saidMask;
    unsigned long long checkedMs;
    int state;
    /* the one request on its way: what it is, its number; the answer handed over by portLettersAnswer */
    int busy; /* 0, 'S' a send, 'T' a take */
    int request;
    const char* sendAnswer;
    int sendWaiting;
    char sendTo[PORT_LETTERS_ADDRESS + 1];
    char answer[4096];
    int answerStatus, answerRequest;
    int answered; /* __atomic: the answer is in */
} L;

static PortLettersPost sPost;

static void path(const char* name, char* out, size_t size) {
    const char* user = portSettingsUserPath();
    snprintf(out, size, "%s/%s", user != NULL ? user : ".", name);
}

static int addressOk(const char* a) {
    size_t i;
    if (a == NULL || strlen(a) != PORT_LETTERS_ADDRESS) {
        return 0;
    }
    for (i = 0; a[i] != '\0'; i++) {
        if (strchr(PORT_ONLINE_CODE_CHARS, a[i]) == NULL) {
            return 0;
        }
    }
    return 1;
}

static int keyOk(const char* k) {
    size_t i;
    if (k == NULL || strlen(k) != KEY_LENGTH) {
        return 0;
    }
    for (i = 0; k[i] != '\0'; i++) {
        if (!((k[i] >= '0' && k[i] <= '9') || (k[i] >= 'a' && k[i] <= 'f'))) {
            return 0;
        }
    }
    return 1;
}

/* a new address and key, from the system's randomness (each address character unbiased) */
static int makeBox(void) {
    const int chars = (int)strlen(PORT_ONLINE_CODE_CHARS);
    const int top = 256 - 256 % chars;
    unsigned char b[KEY_LENGTH / 2];
    char file[1024];
    FILE* f;
    int i;
    for (i = 0; i < PORT_LETTERS_ADDRESS; i++) {
        unsigned char c = 0;
        int tries = 0;
        do {
            if (!ssNetRandom(&c, 1)) {
                return 0;
            }
        } while (c >= top && ++tries < 64);
        L.address[i] = PORT_ONLINE_CODE_CHARS[c % chars];
    }
    L.address[PORT_LETTERS_ADDRESS] = '\0';
    if (!ssNetRandom(b, sizeof(b))) {
        L.address[0] = '\0';
        return 0;
    }
    for (i = 0; i < (int)sizeof(b); i++) {
        snprintf(L.key + i * 2, 3, "%02x", b[i]);
    }
    path("letters_box.txt", file, sizeof(file));
    f = portFileWriteOpen(file, "w"); /* (to .tmp, renamed over it once whole: a key cut short is a box lost) */
    if (f == NULL) {
        L.address[0] = L.key[0] = '\0';
        return 0;
    }
    fprintf(f, "# Paper Cut: this device's letters address (friends write to it) and its key (keep it private)\n%s %s\n",
            L.address, L.key);
    if (!portFileWriteClose(f, file)) {
        L.address[0] = L.key[0] = '\0';
        return 0;
    }
    printf("[letters] a letters address made: %.2s******\n", L.address);
    fflush(stdout);
    return 1;
}

static void saveLetters(void) {
    char file[1024], tmp[1040];
    FILE* f;
    int i;
    path("letters.txt", file, sizeof(file));
    snprintf(tmp, sizeof(tmp), "%s.new", file);
    f = portFopen(tmp, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut: letters from friends, newest first: id, from, phrase, word, sent, unread\n");
    for (i = 0; i < L.count; i++) {
        const Letter* l = &L.letters[i];
        fprintf(f, "%s %s %d %d %lld %d\n", l->id, l->from, l->phrase, l->word, l->sent, l->unread);
    }
    if (!portCloseWritten(f)) {
        portRemove(tmp); /* (a full disk: letters.txt stays as it was) */
        return;
    }
    portRename(tmp, file);
}

/* past their week: gone */
static void dropOld(void) {
    const long long now = (long long)time(NULL);
    int i, n = 0, dropped = 0;
    for (i = 0; i < L.count; i++) {
        if (now - L.letters[i].sent < KEEP_SECONDS) {
            L.letters[n++] = L.letters[i];
        } else {
            dropped++;
        }
    }
    L.count = n;
    if (dropped > 0) {
        saveLetters();
    }
}

static void load(void) {
    char file[1024], line[256];
    FILE* f;
    if (L.loaded) {
        return;
    }
    L.loaded = 1;
    path("letters_box.txt", file, sizeof(file));
    f = portFopen(file, "r");
    if (f != NULL) {
        while (fgets(line, sizeof(line), f) != NULL) {
            char a[32], k[64];
            if (line[0] != '#' && sscanf(line, "%31s %63s", a, k) == 2 && addressOk(a) && keyOk(k)) {
                snprintf(L.address, sizeof(L.address), "%s", a);
                snprintf(L.key, sizeof(L.key), "%s", k);
                break;
            }
        }
        fclose(f);
    }
    path("letters.txt", file, sizeof(file));
    f = portFopen(file, "r");
    if (f != NULL) {
        while (L.count < PORT_LETTERS_MAX && fgets(line, sizeof(line), f) != NULL) {
            Letter* l = &L.letters[L.count];
            char from[32];
            if (line[0] != '#' &&
                sscanf(line, "%15s %31s %d %d %lld %d", l->id, from, &l->phrase, &l->word, &l->sent, &l->unread) ==
                    6 &&
                addressOk(from) && l->phrase >= 0 && l->word >= 0) {
                snprintf(l->from, sizeof(l->from), "%s", from);
                l->unread = l->unread != 0;
                L.count++;
            }
        }
        fclose(f);
    }
    dropOld();
}

const char* portLettersAddress(void) {
    load();
    if (L.address[0] == '\0' && portSettingsUserPath() != NULL) {
        makeBox();
    }
    return L.address;
}

void portLettersHeard(int player, const char* address) {
    if (!portLabOn("friends")) {
        return; /* (a Lab off: port/include/port/labs.h) */
    }
    if (player < 1 || player > SS_PLAYERS || !addressOk(address)) {
        return;
    }
    if (strcmp(L.heard[player], address) != 0) {
        snprintf(L.heard[player], sizeof(L.heard[player]), "%s", address);
        printf("[letters] player %d's letters address heard\n", player);
        fflush(stdout);
    }
}

const char* portLettersOf(int player) {
    if (player < 1 || player > SS_PLAYERS || L.heard[player][0] == '\0') {
        return NULL;
    }
    return L.heard[player];
}

/* --- the relay --- */

void portLettersSetPost(PortLettersPost post) {
    sPost = post;
}

void portLettersAnswer(int request, int status, const char* text) {
    if (__atomic_load_n(&L.answered, __ATOMIC_ACQUIRE)) {
        return; /* (one request at a time: the last one's answer not taken yet can't be) */
    }
    L.answerRequest = request;
    L.answerStatus = status;
    snprintf(L.answer, sizeof(L.answer), "%s", text != NULL ? text : "");
    __atomic_store_n(&L.answered, 1, __ATOMIC_RELEASE);
}

/* the box's letters ("letters <N>", then "<ID> <FROM> <PHRASE> <WORD> <SENT>" lines) taken in */
static void tookLetters(const char* text) {
    int fresh = 0;
    const char* at = strchr(text, '\n');
    char firstFrom[64] = "";
    while (at != NULL && at[1] != '\0') {
        Letter l;
        char from[32];
        int i, known = 0;
        memset(&l, 0, sizeof(l));
        if (sscanf(at + 1, "%15s %31s %d %d %lld", l.id, from, &l.phrase, &l.word, &l.sent) == 5 && addressOk(from) &&
            l.phrase >= 0 && l.phrase < 256 && l.word >= 0 && l.word < 1024) {
            snprintf(l.from, sizeof(l.from), "%s", from);
            l.unread = 1;
            for (i = 0; i < L.count; i++) {
                known |= !strcmp(L.letters[i].id, l.id);
            }
            if (!known) {
                if (L.count == PORT_LETTERS_MAX) {
                    L.count--; /* (the oldest goes) */
                }
                memmove(&L.letters[1], &L.letters[0], sizeof(Letter) * (size_t)L.count);
                L.letters[0] = l;
                L.count++;
                fresh++;
                if (firstFrom[0] == '\0' && !portFriendsNameOfMail(from, firstFrom, sizeof(firstFrom))) {
                    snprintf(firstFrom, sizeof(firstFrom), "%s", "?");
                }
            }
        }
        at = strchr(at + 1, '\n');
    }
    dropOld();
    if (fresh > 0) {
        saveLetters();
        printf("[letters] %d new letter%s (the first from '%s')\n", fresh, fresh == 1 ? "" : "s", firstFrom);
        fflush(stdout);
        portCoopNotice(fresh == 1 ? "A letter from a friend came: read it at the Mailbox SP."
                                  : "Letters from friends came: read them at the Mailbox SP.");
    }
}

/* a send's refusal ("<why>: <words>") in the page's English */
static const char* sendRefusal(int status, const char* text) {
    if (status == 0) {
        return "The relay couldn't be reached.";
    }
    if (status == 404) {
        return "Letters aren't on this relay yet.";
    }
    if (!strncmp(text, "today:", 6)) {
        return strstr(text, "midnight") != NULL ? "Letters rest until midnight UTC: the relay's day is nearly used."
                                                : "No more letters to that friend today: try tomorrow.";
    }
    if (!strncmp(text, "full:", 5)) {
        return "That friend's letters box is full: it empties as they read them.";
    }
    return "The relay refused it.";
}

static void answered(int status, const char* text) {
    const int what = L.busy;
    L.busy = 0;
    if (what == 'S') {
        L.sendWaiting = 0;
        if (status == 200 && !strncmp(text, "ok ", 3)) {
            L.sendAnswer = "Sent: it waits for them a week, and they read it at the Mailbox SP.";
        } else {
            L.sendAnswer = sendRefusal(status, text);
        }
        printf("[letters] send to %.2s******: %d %.60s\n", L.sendTo, status, text);
        fflush(stdout);
        return;
    }
    if (status == 200 && !strncmp(text, "letters ", 8)) {
        L.state = PORT_LETTERS_IDLE;
        printf("[letters] the box looked at: %d waiting\n", atoi(text + 8));
        fflush(stdout);
        tookLetters(text);
        return;
    }
    L.state = status == 404 ? PORT_LETTERS_NO_RELAY : PORT_LETTERS_FAILED;
    printf("[letters] the box: %d %.60s\n", status, text);
    fflush(stdout);
    if (status == 403 && !strncmp(text, "key:", 4)) {
        /* (another key holds this address's box, which can't be ours: a new address; friends learn it in a room) */
        printf("[letters] the box is another key's: a new letters address\n");
        makeBox();
    }
}

/* the request on its way: 1, or 0 (no way to the relay) */
static int ask(int what, const char* to, const char* body) {
    char where[64];
    snprintf(where, sizeof(where), "/mail?to=%s", to);
    if (getenv("TTYD_SYNC_TEST_RELAY") != NULL) {
        /* (the tests' stand-in, before the services' address: the tests point that at nothing, port 9, and the
           Aurora build always has its poster, so every letter went there and none reached the stand-in.
           Asked here and now, on the game's thread) */
        static char out[4096];
        const int status = ssNetTestAsk(where, body, out, sizeof(out));
        L.busy = what;
        answered(status, out);
        return 1;
    }
    if (sPost != NULL) {
        L.busy = what;
        L.request++;
        sPost(where, body, L.request);
        return 1;
    }
    return 0;
}

static void check(void) {
    char body[64];
    load();
    if (L.busy || L.address[0] == '\0' || portFriendsCount() == 0) {
        return; /* (no address said in a room yet, or nobody to write: no box anyone could have written to) */
    }
    snprintf(body, sizeof(body), "take %s", L.key);
    L.state = PORT_LETTERS_CHECKING;
    L.checkedMs = ssNetMs();
    if (!ask('T', L.address, body)) {
        L.state = PORT_LETTERS_NO_RELAY;
    }
}

void portLettersCheck(void) {
    load();
    if (L.checkedMs != 0 && ssNetMs() - L.checkedMs < OPEN_CHECK_MS && L.state != PORT_LETTERS_FAILED) {
        return;
    }
    check();
}

int portLettersState(void) {
    return L.busy == 'T' ? PORT_LETTERS_CHECKING : L.state;
}

int portLettersCanWrite(int friendIndex) {
    char mail[16];
    return portFriendsMail(friendIndex, mail, sizeof(mail));
}

int portLettersSend(int friendIndex, int phrase, int word, const char** why) {
    char body[64];
    if (!portFriendsMail(friendIndex, L.sendTo, sizeof(L.sendTo))) {
        *why = "Their letters address isn't known yet: play together in a room once more (both on Paper Cut 0.6.0 "
               "or newer).";
        return 0;
    }
    if (phrase < 0 || phrase >= portNotePhraseCount() || word < 0 || word >= portNoteWordCount()) {
        *why = "Choose a phrase first.";
        return 0;
    }
    if (L.busy) {
        *why = "A moment: the last one is still on its way.";
        return 0;
    }
    if (portLettersAddress()[0] == '\0') {
        *why = "Letters need a user folder to keep their address in.";
        return 0;
    }
    snprintf(body, sizeof(body), "send %s %d %d", L.address, phrase, portNotePhraseTakesWord(phrase) ? word : 0);
    L.sendAnswer = NULL;
    L.sendWaiting = 1;
    if (!ask('S', L.sendTo, body)) {
        L.sendWaiting = 0;
        *why = "There's no relay to send letters through.";
        return 0;
    }
    return 1;
}

const char* portLettersSendAnswer(void) {
    return L.sendWaiting ? NULL : L.sendAnswer;
}

int portLettersCount(void) {
    load();
    return L.count;
}

int portLettersGet(int i, char* from, size_t fromSize, int* phrase, int* word, long long* sent, int* unread) {
    load();
    if (i < 0 || i >= L.count) {
        return 0;
    }
    if (!portFriendsNameOfMail(L.letters[i].from, from, fromSize)) {
        snprintf(from, fromSize, "%s", "");
    }
    *phrase = L.letters[i].phrase;
    *word = L.letters[i].word;
    *sent = L.letters[i].sent;
    *unread = L.letters[i].unread;
    return 1;
}

int portLettersUnread(void) {
    int i, n = 0;
    load();
    for (i = 0; i < L.count; i++) {
        n += L.letters[i].unread;
    }
    return n;
}

void portLettersMarkRead(void) {
    int i, changed = 0;
    for (i = 0; i < L.count; i++) {
        changed |= L.letters[i].unread;
        L.letters[i].unread = 0;
    }
    if (changed) {
        saveLetters();
    }
}

void portLettersDelete(int i) {
    if (i < 0 || i >= L.count) {
        return;
    }
    memmove(&L.letters[i], &L.letters[i + 1], sizeof(Letter) * (size_t)(L.count - i - 1));
    L.count--;
    saveLetters();
}

/* tests: $TTYD_LETTER_SEND=<frame>:<phrase>:<word> sends one to the newest friend at that frame (once);
   $TTYD_LETTERS_CHECK_AT=<frame>[,<frame>...] looks at the box at those frames */
static void testFrame(void) {
    static int sSent;
    const char* send = getenv("TTYD_LETTER_SEND");
    const char* at = getenv("TTYD_LETTERS_CHECK_AT");
    if (send != NULL && !sSent) {
        unsigned frame = 0;
        int phrase = 0, word = 0;
        if (sscanf(send, "%u:%d:%d", &frame, &phrase, &word) == 3 && L.frame >= frame) {
            const char* why = NULL;
            sSent = 1;
            if (!portLettersSend(0, phrase, word, &why)) {
                printf("[letters] test send refused: %s\n", why);
                fflush(stdout);
            }
        }
    }
    while (at != NULL && *at != '\0') {
        if ((unsigned)strtoul(at, NULL, 10) == L.frame) {
            check();
        }
        at = strchr(at, ',');
        at = at != NULL ? at + 1 : NULL;
    }
}

void portLettersFrame(void) {
    int p;
    unsigned mask = 0;
    L.frame++;
    if (__atomic_load_n(&L.answered, __ATOMIC_ACQUIRE)) {
        const int status = L.answerStatus, request = L.answerRequest;
        static char text[sizeof(L.answer)];
        snprintf(text, sizeof(text), "%s", L.answer);
        __atomic_store_n(&L.answered, 0, __ATOMIC_RELEASE);
        if (L.busy && request == L.request) {
            answered(status, text);
        }
    }
    /* the addresses heard: forgotten with their player (a new player in that number says their own) */
    for (p = 1; p <= SS_PLAYERS; p++) {
        if (p != ssNetMe() && ssPeerOf(p)->valid) {
            mask |= 1u << p;
        } else if (p != ssNetMe()) {
            L.heard[p][0] = '\0';
        }
    }
    if (portStateSyncLinked() && mask != 0 && (mask != L.saidMask || L.frame - L.saidAt >= SAY_FRAMES)) {
        L.saidMask = mask;
        L.saidAt = L.frame;
        portStateSyncMailSay(portLettersAddress());
    } else if (!portStateSyncLinked()) {
        L.saidMask = 0;
    }
    testFrame();
    if (L.frame == FIRST_CHECK_FRAMES || (L.frame > FIRST_CHECK_FRAMES && L.frame - FIRST_CHECK_FRAMES == L.nextCheck)) {
        L.nextCheck = L.frame - FIRST_CHECK_FRAMES + CHECK_FRAMES;
        if (portFriendsCount() > 0) {
            check();
        }
    }
}
