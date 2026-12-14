/* Race rooms (port/include/port/race_room.h): runners linked only to watch each other's progress.
 *
 * The room is one of the relay's rooms (port/relay/src/index.js "Room": a host, a guest and two peers), reached
 * by its WebSocket (online_link.h) or, for tests, the stand-in's TCP (tools/port/sync_test_relay.py,
 * $TTYD_SYNC_TEST_RELAY). Its messages ride the relay's stream as online play's do, [u32 length][u8 kind][data]
 * (length: the kind and the data), with kinds of their own, so a game of the other kind that found the room
 * (a code typed into the wrong menu) reads none of them:
 *
 *   HELLO  a runner's, to the host:  u32 'PCRR', u32 RACE_PROTO, u32 the whole code's hash, name[32]
 *   SPLIT  a runner's, to the host:  u32 the race (its start's id), u8 chapter, u8 finished, u8 split kind,
 *                                    u8 its arg, u16 splits, u32 frames, split name[24]
 *   BOARD  the host's, to a runner:  u32 'PCRR', u32 the race (0: not started), u8 running, u8 count, u8 the
 *                                    runner it goes to, u8 0, then each runner: name[32], u8 chapter,
 *                                    u8 finished, u8 split kind, u8 its arg, u16 splits, u8 here, u8 0,
 *                                    u32 frames, split name[24]
 *   BYE    a runner leaving
 *   NO     the host's: that runner's hello refused (another code, another race room version)
 *
 * The host's game keeps the board: its own runner and each place's (the guest's, the peers'), and sends it to
 * every runner on each change and every BOARD_EVERY_MS (a runner that dropped and came back has it again).
 * A runner sends its split as it changes and every SPLIT_EVERY_MS. A runner's place is the relay's: a guest
 * first, a peer when the guest's place is taken. The room's half of the code is the relay's room; its other
 * half only the runners know, checked by its hash in the hello.
 *
 * Only the host's sockets here, no game headers (race_room_game_pc.c reads the game). */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#undef select /* port_prefix.h's rename for the game (tik_05.c): this is the host's */
#include "port/mem_guard.h" /* (portMemGuardQuit: the Aurora backend's) */
#include "port/race_room.h"
#include "port/hub.h"
#include "port/online_labs.h"
#include "port/online.h"
#include "port/online_link.h"
#include "port/practice.h"
#include "port/statesync.h"

#if !defined(__EMSCRIPTEN__)
#include "port/online_sock.h"
#define RACE_STAND_IN 1
#endif

#define RACE_MAGIC 0x52524350u /* 'PCRR' */
#define RACE_PROTO 2u /* 2: the board's byte 11 is the course (time trials) */
enum { K_HELLO = 0x60, K_SPLIT = 0x61, K_BOARD = 0x62, K_BYE = 0x63, K_NO = 0x64 };
/* the relay's own wrapping (statesync_net_pc.c's, index.js's) */
#define FROM_PEER 0xF1
#define FROM_GUEST 0xF2
#define TO_PEER 0xFE

#define RUNNER_WIRE 68 /* a runner on the board */
#define SPLIT_WIRE 40
#define HELLO_WIRE 44
/* (0.6.0) the title worn, an id of PORT_RACE_NAME bytes: after the hello's 44 (HELLO_TITLED), and after the
   board's runners, one for each in order; an older game reads neither (it checks only at least its sizes), and
   an older game's messages have none */
#define HELLO_TITLED (HELLO_WIRE + PORT_RACE_NAME)
#define BOARD_EVERY_MS 15000ull
#define SPLIT_EVERY_MS 20000ull
#define HOST_WAIT_MS 20000ull /* a runner in the room this long without the host's board: told */
#define RX_CAP 65536

typedef struct Runner {
    PortRaceRunner r;
    int linked;   /* the host: its place is taken (the relay said so) */
    int helloed;  /* the host: its hello came (its name is known) */
    int ever;     /* the host: it was in this room once (kept on the board, dimmed, after it leaves) */
} Runner;

static struct {
    int state;
    int host;
    int asPeer;      /* a runner: asked for a peer's place (the guest's was taken) */
    int test;        /* the stand-in */
    int framed;      /* the host: the relay wraps the guest's messages (FROM_GUEST) */
    int open;        /* the connection is in the room */
    int heardHost;   /* a runner: the host's board came */
    int tries;       /* consecutive reconnect attempts */
    char code[PORT_ONLINE_CODE_LENGTH + 1];
    char ticket[48];
    char status[200];
    char name[PORT_RACE_NAME];
    unsigned long long tryAt, openedAt, sentAt, boardAt, retryMs;
    uint8_t rx[RX_CAP];
    size_t rxLen;
    /* the race */
    uint32_t race;   /* this game's race (its start's id), 0 none */
    unsigned long long raceMs; /* when this game heard it start */
    int running;
    unsigned frames;
    int lastChapter; /* the chapter as the race started, then each split's */
    int lastTimerSplit;
    Runner runners[PORT_RACE_RUNNERS]; /* the host's: 0 itself, 1 the guest, 2-3 the peers; a runner's: the board */
    int boardCount;
    unsigned version;
    int dirty;       /* the host: the board changed since it was sent */
    int splitDirty;  /* a runner: its split changed since it was sent */
    int course1;     /* the race's course + 1 (courses.h), 0 the story: the host's pick, a runner's from the board */
} R;

static void say(const char* text) {
    snprintf(R.status, sizeof(R.status), "%s", text != NULL ? text : "");
}

#if defined(__GNUC__) || defined(__clang__)
static void logLine(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
#endif
static void logLine(const char* fmt, ...) {
    va_list ap;
    printf("[race] ");
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    printf("\n");
    fflush(stdout);
}

/* ---- names and codes ---- */

/* a name as the others see it: at most 31 bytes, no control characters, no markup ('<', '>', '{', '}'),
   never cut inside a UTF-8 letter */
static void cleanName(const char* in, char* out) {
    size_t n = 0, i;
    for (i = 0; in != NULL && in[i] != '\0' && n < PORT_RACE_NAME - 1; i++) {
        const unsigned char c = (unsigned char)in[i];
        if (c < 0x20 || c == 0x7F || c == '<' || c == '>' || c == '{' || c == '}' || c == '\\') {
            continue;
        }
        if (c >= 0xC0) { /* a letter's first byte: the whole letter, or none of it */
            size_t len = c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : 2, k;
            if (n + len > PORT_RACE_NAME - 1) {
                break;
            }
            for (k = 1; k < len; k++) {
                if (((unsigned char)in[i + k] & 0xC0) != 0x80) {
                    break;
                }
            }
            if (k != len) {
                continue;
            }
            memcpy(out + n, in + i, len);
            n += len;
            i += len - 1;
            continue;
        }
        if (c >= 0x80) {
            continue; /* (a stray continuation byte) */
        }
        out[n++] = (char)c;
    }
    out[n] = '\0';
    if (n == 0) {
        snprintf(out, PORT_RACE_NAME, "%s", "Runner");
    }
}

static uint32_t fnv(const char* s, size_t n) {
    uint32_t h = 2166136261u;
    size_t i;
    for (i = 0; i < n && s[i] != '\0'; i++) {
        h = (h ^ (uint8_t)s[i]) * 16777619u;
    }
    return h;
}

/* typed (a dash, spaces, lower case) to the code's 8 letters; 0 when it isn't one */
static int takeCode(const char* typed, char* out) {
    int n = 0;
    for (; typed != NULL && *typed != '\0'; typed++) {
        char c = *typed;
        if (c == '-' || c == ' ') {
            continue;
        }
        if (c >= 'a' && c <= 'z') {
            c = (char)(c - 'a' + 'A');
        }
        if (strchr(PORT_ONLINE_CODE_CHARS, c) == NULL || c == '\0' || n >= PORT_ONLINE_CODE_LENGTH) {
            return 0;
        }
        out[n++] = c;
    }
    out[n] = '\0';
    return n == PORT_ONLINE_CODE_LENGTH;
}

/* a new room's code, drawn as online play's are (statesync_net_pc.c newCode: the system's randomness, each
   character unbiased: bytes past the last whole run of the characters drawn again); 0 when the system has none */
static int newCode(char* out) {
    const int chars = (int)strlen(PORT_ONLINE_CODE_CHARS);
    const int top = 256 - 256 % chars;
    int i;
    for (i = 0; i < PORT_ONLINE_CODE_LENGTH; i++) {
        unsigned char b = 0;
        int ok = 0, tries;
        for (tries = 0; tries < 64 && !ok; tries++) {
            if (!ssNetRandom(&b, 1)) {
                return 0;
            }
            ok = b < top;
        }
        if (!ok) {
            return 0;
        }
        out[i] = PORT_ONLINE_CODE_CHARS[b % chars];
    }
    out[PORT_ONLINE_CODE_LENGTH] = '\0';
    return 1;
}

/* the relay a code's room is on (statesync_net_pc.c's relayOfCode: the same list, the same hash) */
static const char* relayOf(const char* code) {
    int count = 0;
    while (portOnlineRelayAt(count) != NULL) {
        count++;
    }
    return count == 0 ? NULL : portOnlineRelayAt((int)(fnv(code, PORT_ONLINE_ROOM_HALF) % (uint32_t)count));
}

/* ---- the connection: the relay's WebSocket, or the tests' stand-in ---- */

#ifdef RACE_STAND_IN
/* the stand-in: TCP, frames [u32 length][u8 kind][data] (kind 0 binary, 1 text, 2 a refusal and the end) */
static struct {
    Socket s;
    uint8_t raw[RX_CAP];
    size_t rawLen;
    uint8_t bin[RX_CAP];
    size_t binLen;
    char texts[16][96];
    int textHead, textCount;
    int state;
    char error[128];
} T = {BAD_SOCKET};

static void tClose(const char* why) {
    if (T.s != BAD_SOCKET) {
        closeSocket(T.s);
        T.s = BAD_SOCKET;
    }
    snprintf(T.error, sizeof(T.error), "%s", why);
    T.state = PORT_WS_CLOSED;
}

static void tFrame(int kind, const void* data, size_t len) {
    uint8_t head[5];
    const uint32_t n = (uint32_t)(len + 1);
    size_t sent = 0;
    const size_t total = len + 5;
    const unsigned long long start = ssNetMs();
    memcpy(head, &n, 4);
    head[4] = (uint8_t)kind;
    while (T.s != BAD_SOCKET && sent < total) {
        const char* p = sent < 5 ? (const char*)head + sent : (const char*)data + (sent - 5);
        const size_t left = sent < 5 ? 5 - sent : total - sent;
        const int k = (int)send(T.s, p, (int)left, SEND_FLAGS);
        if (k > 0) {
            sent += (size_t)k;
        } else if (!(k < 0 && WOULD_BLOCK() && ssNetMs() - start < 2000)) {
            tClose("The connection to the relay was lost.");
        }
    }
}

static void tPump(void) {
    size_t at = 0;
    int closed = 0;
    if (T.s == BAD_SOCKET) {
        return;
    }
    while (T.rawLen < sizeof(T.raw)) {
        const int k = (int)recv(T.s, (char*)T.raw + T.rawLen, (int)(sizeof(T.raw) - T.rawLen), 0);
        if (k > 0) {
            T.rawLen += (size_t)k;
            continue;
        }
        closed = k == 0 || !WOULD_BLOCK();
        break;
    }
    while (T.rawLen - at >= 5) {
        uint32_t n;
        memcpy(&n, T.raw + at, 4);
        if (n == 0 || n > sizeof(T.raw) - 4) {
            tClose("A bad message from the relay.");
            return;
        }
        if (T.rawLen - at - 4 < n) {
            break;
        }
        if (T.raw[at + 4] == 0) {
            if (T.binLen + n - 1 > sizeof(T.bin)) {
                break; /* (read when there's room) */
            }
            memcpy(T.bin + T.binLen, T.raw + at + 5, n - 1);
            T.binLen += n - 1;
        } else if (T.raw[at + 4] == 1) {
            char text[96];
            snprintf(text, sizeof(text), "%.*s", (int)(n - 1), (const char*)T.raw + at + 5);
            if (strcmp(text, "open") == 0) {
                T.state = PORT_WS_OPEN;
            } else if (T.textCount < 16) {
                snprintf(T.texts[(T.textHead + T.textCount++) % 16], sizeof(T.texts[0]), "%s", text);
            } else {
                break;
            }
        } else if (T.raw[at + 4] == 2) {
            char why[128];
            snprintf(why, sizeof(why), "%.*s", (int)(n - 1), (const char*)T.raw + at + 5);
            tClose(why);
            return;
        }
        at += 4 + n;
    }
    memmove(T.raw, T.raw + at, T.rawLen - at);
    T.rawLen -= at;
    if (closed) {
        tClose("The connection to the relay was lost.");
    }
}

static int tOpen(const char* path) {
    const char* where = getenv("TTYD_SYNC_TEST_RELAY");
    const char* colon = where != NULL ? strrchr(where, ':') : NULL;
    char host[128], port[16], line[300];
    struct addrinfo hints, *res = NULL;
    tClose("");
    T.rawLen = T.binLen = 0;
    T.textHead = T.textCount = 0;
    if (colon == NULL || !onlineNetStart()) {
        tClose("The relay couldn't be reached.");
        return 0;
    }
    snprintf(host, sizeof(host), "%.*s", (int)(colon - where), where);
    snprintf(port, sizeof(port), "%s", colon + 1);
    memset(&hints, 0, sizeof(hints));
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, port, &hints, &res) != 0) {
        tClose("The relay couldn't be reached.");
        return 0;
    }
    T.s = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (T.s == BAD_SOCKET || connect(T.s, res->ai_addr, (int)res->ai_addrlen) != 0) {
        freeaddrinfo(res);
        tClose("The relay couldn't be reached.");
        return 0;
    }
    freeaddrinfo(res);
    onlineNonBlocking(T.s, 1);
    T.state = PORT_WS_OPENING;
    T.error[0] = '\0';
    snprintf(line, sizeof(line), "OPEN %s", path);
    tFrame(1, line, strlen(line));
    return 1;
}

static int tText(char* out, size_t cap) {
    tPump();
    if (T.textCount == 0) {
        return 0;
    }
    snprintf(out, cap, "%s", T.texts[T.textHead]);
    T.textHead = (T.textHead + 1) % 16;
    T.textCount--;
    return 1;
}

static size_t tRead(void* out, size_t cap) {
    size_t n;
    tPump();
    n = T.binLen < cap ? T.binLen : cap;
    memcpy(out, T.bin, n);
    memmove(T.bin, T.bin + n, T.binLen - n);
    T.binLen -= n;
    return n;
}
#endif

/* the room's path ("/room/<HALF>?role=..."): on the stand-in as it is, else after the relay's address */
static int pOpen(const char* path) {
#ifdef RACE_STAND_IN
    if (R.test) {
        return tOpen(path);
    }
#endif
    {
        const char* relay = relayOf(R.code);
        char url[600];
        if (relay == NULL || relay[0] == '\0') {
            return 0;
        }
        snprintf(url, sizeof(url), "%s%s", relay, path);
        return portWsOpen(url);
    }
}

static int pState(void) {
#ifdef RACE_STAND_IN
    if (R.test) {
        tPump();
        return T.state;
    }
#endif
    return portWsState();
}

static const char* pError(void) {
#ifdef RACE_STAND_IN
    if (R.test) {
        return T.error;
    }
#endif
    return portWsError();
}

static void pSend(const void* data, size_t len) {
#ifdef RACE_STAND_IN
    if (R.test) {
        tFrame(0, data, len);
        return;
    }
#endif
    portWsSend(data, len);
}

static size_t pRead(void* out, size_t cap) {
#ifdef RACE_STAND_IN
    if (R.test) {
        return tRead(out, cap);
    }
#endif
    return portWsRead(out, cap);
}

static int pText(char* out, size_t cap) {
#ifdef RACE_STAND_IN
    if (R.test) {
        return tText(out, cap);
    }
#endif
    return portWsText(out, cap);
}

static void pClose(void) {
#ifdef RACE_STAND_IN
    if (R.test) {
        tClose("");
        return;
    }
#endif
    portWsClose();
}

/* ---- messages ---- */

static void put32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static uint32_t get32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* one message: [u32 length][u8 kind][data], to the host (a runner's) or, from the host, to place
   (1 the guest, 2-3 the peers) */
static void sendTo(int place, int kind, const uint8_t* data, size_t len) {
    uint8_t m[16 + 8 + PORT_RACE_RUNNERS * (RUNNER_WIRE + PORT_RACE_NAME)];
    size_t at = 0;
    if (len + 9 > sizeof(m) || !R.open) {
        return;
    }
    if (R.host && place >= 2) {
        m[0] = m[1] = m[2] = TO_PEER;
        m[3] = (uint8_t)(place - 2);
        at = 4;
    }
    put32(m + at, (uint32_t)(len + 1));
    m[at + 4] = (uint8_t)kind;
    if (len > 0) {
        memcpy(m + at + 5, data, len);
    }
    pSend(m, at + 5 + len);
    R.sentAt = ssNetMs();
}

static void putRunner(uint8_t* p, const PortRaceRunner* r, int here) {
    memset(p, 0, RUNNER_WIRE);
    memcpy(p, r->name, PORT_RACE_NAME - 1);
    p[32] = (uint8_t)r->chapter;
    p[33] = (uint8_t)(r->finished != 0);
    p[34] = (uint8_t)r->splitKind;
    p[35] = (uint8_t)r->splitArg;
    p[36] = (uint8_t)r->splits;
    p[37] = (uint8_t)(r->splits >> 8);
    p[38] = (uint8_t)(here != 0);
    put32(p + 40, r->frames);
    memcpy(p + 44, r->split, PORT_RACE_SPLIT_NAME - 1);
}

static void getRunner(const uint8_t* p, PortRaceRunner* r) {
    char name[PORT_RACE_NAME];
    memset(r, 0, sizeof(*r));
    memcpy(name, p, PORT_RACE_NAME - 1);
    name[PORT_RACE_NAME - 1] = '\0';
    cleanName(name, r->name);
    r->chapter = p[32] <= 9 ? p[32] : PORT_RACE_CHAPTER_NONE;
    r->finished = p[33] != 0;
    r->splitKind = p[34] <= PORT_RACE_SPLIT_COURSE ? p[34] : PORT_RACE_SPLIT_NONE;
    r->splitArg = p[35];
    r->splits = p[36] | (p[37] << 8);
    r->here = p[38] != 0;
    r->frames = get32(p + 40);
    memcpy(r->split, p + 44, PORT_RACE_SPLIT_NAME - 1);
    r->split[PORT_RACE_SPLIT_NAME - 1] = '\0';
    {
        /* (a timer split's name as the runner's splits file has it: no control characters or markup here) */
        char clean[PORT_RACE_SPLIT_NAME];
        size_t i, n = 0;
        for (i = 0; r->split[i] != '\0'; i++) {
            const unsigned char c = (unsigned char)r->split[i];
            if (c >= 0x20 && c != 0x7F && c != '<' && c != '>' && c != '{' && c != '}') {
                clean[n++] = (char)c;
            }
        }
        clean[n] = '\0';
        memcpy(r->split, clean, n + 1);
    }
}

/* a title's id as it came: letters, digits, '.', '_' and '-' only, else none */
static void cleanTitle(const uint8_t* in, char* out) {
    size_t i;
    out[0] = '\0';
    for (i = 0; i < PORT_RACE_NAME - 1 && in[i] != '\0'; i++) {
        const char c = (char)in[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.' || c == '_' ||
              c == '-')) {
            return;
        }
    }
    memcpy(out, in, i);
    out[i] = '\0';
}

static void sendBoard(void) {
    uint8_t m[12 + PORT_RACE_RUNNERS * (RUNNER_WIRE + PORT_RACE_NAME)];
    int place, i, count = 0;
    int order[PORT_RACE_RUNNERS];
    memset(m, 0, sizeof(m));
    snprintf(R.runners[0].r.title, sizeof(R.runners[0].r.title), "%s", portStateSyncTitleOwn()); /* (the host's) */
    for (i = 0; i < PORT_RACE_RUNNERS; i++) {
        if (i == 0 || R.runners[i].ever) {
            order[count++] = i;
        }
    }
    put32(m, RACE_MAGIC);
    put32(m + 4, R.race);
    m[8] = (uint8_t)R.running;
    m[9] = (uint8_t)count;
    m[11] = (uint8_t)R.course1;
    for (i = 0; i < count; i++) {
        const Runner* x = &R.runners[order[i]];
        putRunner(m + 12 + i * RUNNER_WIRE, &x->r, order[i] == 0 || x->linked);
        memcpy(m + 12 + count * RUNNER_WIRE + i * PORT_RACE_NAME, x->r.title, PORT_RACE_NAME - 1);
    }
    for (place = 1; place < PORT_RACE_RUNNERS; place++) {
        if (!R.runners[place].linked || !R.runners[place].helloed) {
            continue;
        }
        m[10] = 0xFF;
        for (i = 0; i < count; i++) {
            if (order[i] == place) {
                m[10] = (uint8_t)i; /* (the board's own row for that runner) */
            }
        }
        sendTo(place, K_BOARD, m, 12 + (size_t)count * (RUNNER_WIRE + PORT_RACE_NAME));
    }
    R.dirty = 0;
}

static void sendHello(void) {
    uint8_t m[HELLO_TITLED];
    memset(m, 0, sizeof(m));
    put32(m, RACE_MAGIC);
    put32(m + 4, RACE_PROTO);
    put32(m + 8, fnv(R.code, PORT_ONLINE_CODE_LENGTH));
    memcpy(m + 12, R.name, PORT_RACE_NAME - 1);
    snprintf((char*)m + HELLO_WIRE, PORT_RACE_NAME, "%s", portStateSyncTitleOwn());
    sendTo(0, K_HELLO, m, sizeof(m));
}

static PortRaceRunner* mine(void) {
    return &R.runners[0].r; /* (a runner's own is kept in place 0 too, apart from the board's copy below) */
}

/* a runner's own, kept apart from the board it shows (R.runners is the board there) */
static PortRaceRunner sOwn;

static PortRaceRunner* own(void) {
    return R.host ? mine() : &sOwn;
}

static void sendSplit(void) {
    uint8_t m[SPLIT_WIRE];
    const PortRaceRunner* o = own();
    memset(m, 0, sizeof(m));
    put32(m, R.race);
    m[4] = (uint8_t)o->chapter;
    m[5] = (uint8_t)(o->finished != 0);
    m[6] = (uint8_t)o->splitKind;
    m[7] = (uint8_t)o->splitArg;
    m[8] = (uint8_t)o->splits;
    m[9] = (uint8_t)(o->splits >> 8);
    put32(m + 12, o->frames);
    memcpy(m + 16, o->split, PORT_RACE_SPLIT_NAME - 1);
    sendTo(0, K_SPLIT, m, sizeof(m));
    R.splitDirty = 0;
}

static void boardChanged(void) {
    R.version++;
    if (R.host) {
        R.dirty = 1;
    }
}

static void logBoard(void) {
    char line[600];
    size_t n = 0;
    int i;
    PortRaceRunner list[PORT_RACE_RUNNERS];
    const int count = portRaceRunners(list, PORT_RACE_RUNNERS);
    n += (size_t)snprintf(line + n, sizeof(line) - n, "board: %d runner%s, %s:", count, count == 1 ? "" : "s",
                          R.running ? "racing" : "waiting");
    for (i = 0; i < count && n < sizeof(line); i++) {
        const PortRaceRunner* r = &list[i];
        n += (size_t)snprintf(line + n, sizeof(line) - n, " | '%s'%s%s%s%s chapter %d, %d splits, last %d/%d at %u",
                              r->name, r->title[0] != '\0' ? " title " : "", r->title, r->me ? " (me)" : "",
                              r->here ? "" : " (left)",
                              r->chapter == PORT_RACE_CHAPTER_NONE ? -1 : r->chapter, r->splits, r->splitKind,
                              r->splitArg, r->frames);
    }
    logLine("%s", line);
}

/* ---- the host's side ---- */

static void placeIn(int place) {
    Runner* x = &R.runners[place];
    if (!x->linked) {
        memset(x, 0, sizeof(*x));
        x->linked = 1;
        logLine("place %d: a runner came into the room", place);
    }
}

static void placeGone(int place) {
    Runner* x = &R.runners[place];
    if (x->linked) {
        x->linked = 0;
        x->r.here = 0;
        logLine("place %d: '%s' left the room", place, x->helloed ? x->r.name : "?");
        boardChanged();
    }
}

static void hostMessage(int place, int kind, const uint8_t* p, size_t n) {
    Runner* x = &R.runners[place];
    if (!x->linked) {
        placeIn(place); /* (its message came before the relay's word: it's here) */
    }
    if (kind == K_HELLO && n >= HELLO_WIRE) {
        char name[PORT_RACE_NAME];
        if (get32(p) != RACE_MAGIC || get32(p + 4) != RACE_PROTO ||
            get32(p + 8) != fnv(R.code, PORT_ONLINE_CODE_LENGTH)) {
            logLine("place %d: a hello for another room or version: turned away", place);
            sendTo(place, K_NO, NULL, 0);
            return;
        }
        memcpy(name, p + 12, PORT_RACE_NAME - 1);
        name[PORT_RACE_NAME - 1] = '\0';
        cleanName(name, x->r.name);
        x->r.title[0] = '\0';
        if (n >= HELLO_TITLED) {
            cleanTitle(p + HELLO_WIRE, x->r.title); /* (an older game's hello has none) */
        }
        x->helloed = 1;
        x->ever = 1;
        x->r.here = 1;
        logLine("place %d: '%s' is in the race room", place, x->r.name);
        boardChanged();
        sendBoard(); /* (at once: it has the board, and whether the race is on) */
    } else if (kind == K_SPLIT && n >= SPLIT_WIRE && x->helloed) {
        const uint32_t race = get32(p);
        PortRaceRunner got;
        uint8_t wire[RUNNER_WIRE];
        /* (as a board row: the same reading, the same checks) */
        memset(wire, 0, sizeof(wire));
        memcpy(wire, x->r.name, PORT_RACE_NAME - 1);
        wire[32] = p[4];
        wire[33] = p[5];
        wire[34] = p[6];
        wire[35] = p[7];
        wire[36] = p[8];
        wire[37] = p[9];
        wire[38] = 1;
        memcpy(wire + 40, p + 12, 4);
        memcpy(wire + 44, p + 16, PORT_RACE_SPLIT_NAME - 1);
        getRunner(wire, &got);
        memcpy(got.title, x->r.title, sizeof(got.title)); /* (its hello's: a split has none) */
        if (race != R.race) {
            /* (a split of a race before this one, or before the start reached it): its chapter only */
            got.splits = 0;
            got.frames = 0;
            got.finished = 0;
            got.splitKind = PORT_RACE_SPLIT_NONE;
            got.split[0] = '\0';
        }
        if (memcmp(&got, &x->r, sizeof(got)) != 0) {
            if (got.splits != x->r.splits && race == R.race) {
                logLine("runner '%s' split %d at %u (kind %d, %d)", got.name, got.splits, got.frames, got.splitKind,
                        got.splitArg);
            }
            x->r = got;
            boardChanged();
        }
    } else if (kind == K_BYE) {
        placeGone(place);
    }
}

/* the host's stream: each message framed by the relay (FROM_GUEST, FROM_PEER and its place) when it frames,
   else the guest's own */
static void hostStream(void) {
    size_t at = 0;
    while (R.rxLen - at >= 5) {
        const uint32_t len = get32(R.rx + at);
        const uint8_t* m = R.rx + at + 4;
        if (len == 0 || len > RX_CAP - 8) {
            R.rxLen = 0; /* (a length that lies: the rest can't be read) */
            return;
        }
        if (R.rxLen - at - 4 < len) {
            break;
        }
        if (m[0] == FROM_GUEST || (m[0] == FROM_PEER && len >= 2 && m[1] < 2)) {
            /* the player's own messages inside it: each [u32 length][u8 kind][data] */
            const int place = m[0] == FROM_GUEST ? 1 : 2 + m[1];
            const uint8_t* q = m + (m[0] == FROM_GUEST ? 1 : 2);
            size_t left = len - (size_t)(m[0] == FROM_GUEST ? 1 : 2);
            while (left >= 5) {
                const uint32_t inner = get32(q);
                if (inner == 0 || inner > left - 4) {
                    break;
                }
                if (q[4] < 0xF0) {
                    hostMessage(place, q[4], q + 5, inner - 1);
                }
                q += 4 + inner;
                left -= 4 + inner;
            }
        } else if (!R.framed && m[0] < 0xF0) {
            hostMessage(1, m[0], m + 1, len - 1);
        }
        at += 4 + len;
    }
    memmove(R.rx, R.rx + at, R.rxLen - at);
    R.rxLen -= at;
}

/* ---- a runner's side ---- */

static void runnerStream(void) {
    size_t at = 0;
    while (R.rxLen - at >= 5) {
        const uint32_t len = get32(R.rx + at);
        const uint8_t* m = R.rx + at + 4;
        if (len == 0 || len > RX_CAP - 8) {
            R.rxLen = 0;
            return;
        }
        if (R.rxLen - at - 4 < len) {
            break;
        }
        if (m[0] == K_BOARD && len >= 13 && get32(m + 1) == RACE_MAGIC) {
            const uint8_t* p = m + 1;
            const uint32_t race = get32(p + 4);
            const int running = p[8] != 0;
            int count = p[9], i;
            const int you = p[10];
            R.course1 = p[11];
            if (count > PORT_RACE_RUNNERS || (size_t)(len - 1) < 12 + (size_t)count * RUNNER_WIRE) {
                count = 0;
            }
            if (running && race != 0 && race != R.race) {
                /* the race starts (or starts again): this game's clock from now */
                R.race = race;
                R.running = 1;
                R.frames = 0;
                R.raceMs = ssNetMs();
                sOwn.splits = 0;
                sOwn.frames = 0;
                sOwn.finished = 0;
                sOwn.splitKind = PORT_RACE_SPLIT_NONE;
                sOwn.split[0] = '\0';
                R.lastChapter = portRaceChapterNow();
                R.lastTimerSplit = portSplitNext();
                R.splitDirty = 1;
                logLine("the race starts (%08x)", (unsigned)race);
            } else if (!running && R.running) {
                R.running = 0;
                logLine("the host stopped the race");
            }
            R.boardCount = count;
            for (i = 0; i < count; i++) {
                getRunner(p + 12 + i * RUNNER_WIRE, &R.runners[i].r);
                R.runners[i].r.me = i == you;
                if ((size_t)(len - 1) >= 12 + (size_t)count * (RUNNER_WIRE + PORT_RACE_NAME)) {
                    /* (the titles after the runners: an older host's board has none) */
                    cleanTitle(p + 12 + count * RUNNER_WIRE + i * PORT_RACE_NAME, R.runners[i].r.title);
                }
            }
            if (!R.heardHost) {
                R.heardHost = 1;
                say("In the race room.");
            }
            R.version++;
            logBoard();
        } else if (m[0] == K_NO) {
            say("The room's host turned this game away: check the code (and that both have this Paper Cut).");
            logLine("turned away by the host");
            pClose();
            R.open = 0;
            R.state = PORT_RACE_ENDED;
            R.rxLen = 0;
            return;
        }
        at += 4 + len;
    }
    memmove(R.rx, R.rx + at, R.rxLen - at);
    R.rxLen -= at;
}

/* ---- the connection's life ---- */

static int openRoom(void) {
    char path[160];
    snprintf(path, sizeof(path), "/room/%.*s?role=%s%s%s%s", PORT_ONLINE_ROOM_HALF, R.code,
             R.host ? "host" : R.asPeer ? "peer" : "guest", R.ticket[0] != '\0' ? "&ticket=" : "", R.ticket,
             R.host ? "&framed=1" : "");
    R.framed = 0;
    R.open = 0;
    R.rxLen = 0;
    R.tryAt = ssNetMs();
    if (!pOpen(path)) {
        say(R.test ? pError() : "There's no relay in this build.");
        logLine("couldn't open the room: %s", R.status);
        return 0;
    }
    R.state = PORT_RACE_CONNECTING;
    say("Connecting to the relay...");
    return 1;
}

/* the connection closed: why, and whether to try again (and how) */
static void closed(const char* why) {
    const int noHost = strstr(why, "No one is hosting") != NULL;
    const int guestTaken = strstr(why, "room is full") != NULL || strstr(why, "second player") != NULL;
    const int full = strstr(why, "as many players") != NULL;
    const int hostTaken = strstr(why, "already has a host") != NULL;
    const int permanent = strstr(why, "full for today") != NULL || strstr(why, "isn't right") != NULL ||
                          strstr(why, "no relay") != NULL || (guestTaken && R.asPeer);
    R.open = 0;
    R.heardHost = 0;
    if (R.host) {
        int i;
        for (i = 1; i < PORT_RACE_RUNNERS; i++) {
            R.runners[i].linked = 0;
            R.runners[i].r.here = 0;
        }
        boardChanged();
    }
    logLine("the connection closed: %s", why[0] != '\0' ? why : "(no words)");
    if (!R.host && guestTaken && !R.asPeer) {
        R.asPeer = 1; /* (the guest's place is taken: a peer's) */
        R.ticket[0] = '\0';
        R.retryMs = 0;
    } else if (full || permanent || (R.host && hostTaken && R.ticket[0] == '\0') || strncmp(why, "Removed", 7) == 0 ||
               R.tries >= 10) {
        say(full ? "The race room is full (four runners)."
                 : hostTaken ? "That room already has a host."
                             : why[0] != '\0' ? why : "The connection to the relay was lost.");
        pClose();
        R.state = PORT_RACE_ENDED;
        return;
    } else if (noHost) {
        say("No one is hosting that room yet: waiting for its host...");
        R.ticket[0] = '\0';
        R.retryMs = 3000;
        R.tries++;
    } else {
        say("The connection to the relay was lost: trying again...");
        R.retryMs = R.retryMs == 0 ? 1000 : R.retryMs * 2 > 30000 ? 30000 : R.retryMs * 2;
        R.tries++;
    }
    R.state = PORT_RACE_CONNECTING;
    R.tryAt = ssNetMs() + R.retryMs;
    R.openedAt = 0;
}

static void roomText(const char* t) {
    if (strncmp(t, "ticket ", 7) == 0) {
        snprintf(R.ticket, sizeof(R.ticket), "%.47s", t + 7);
    } else if (strcmp(t, "framed") == 0) {
        R.framed = R.host;
    } else if (strcmp(t, "peer") == 0) {
        if (R.host) {
            placeIn(1);
        } else {
            sendHello(); /* (the host is here: this runner's name, then its split) */
            sendSplit();
        }
    } else if (strcmp(t, "gone") == 0) {
        if (R.host) {
            placeGone(1);
        } else {
            R.heardHost = 0;
            say("The room's host left: waiting for them to come back...");
            logLine("the host left the room");
        }
    } else if (strncmp(t, "peer ", 5) == 0 && R.host) {
        const int n = atoi(t + 5);
        if (n >= 0 && n < 2) {
            placeIn(2 + n);
        }
    } else if (strncmp(t, "peergone ", 9) == 0 && R.host) {
        const int n = atoi(t + 9);
        if (n >= 0 && n < 2) {
            placeGone(2 + n);
        }
    }
    /* (the rest is the relay's news for online play: "you", "where", "busy", "caps split", "watch ...") */
}

static void pump(void) {
    char text[128];
    const unsigned long long now = ssNetMs();
    int st;
    if (R.state == PORT_RACE_CONNECTING && !R.open && R.openedAt == 0) {
        if (now < R.tryAt) {
            return;
        }
        if (!openRoom()) {
            closed(pError()[0] != '\0' ? pError() : R.status);
            return;
        }
        R.openedAt = now;
        if (R.state != PORT_RACE_CONNECTING) {
            return;
        }
    }
    st = pState();
    if (!R.open && st == PORT_WS_OPEN) {
        R.open = 1;
        R.retryMs = 0;
        R.tries = 0;
        R.state = PORT_RACE_IN;
        say(R.host ? "In the race room: share its code." : "In the room: waiting for its host...");
        logLine("in the room %.4s-%.4s as %s", R.code, R.code + 4, R.host ? "its host" : R.asPeer ? "a peer" : "the guest");
        if (R.host) {
            R.runners[0].ever = 1;
            boardChanged();
        }
    }
    while (pText(text, sizeof(text))) {
        roomText(text);
    }
    if (R.state == PORT_RACE_ENDED) {
        return;
    }
    for (;;) {
        const size_t got = R.rxLen < RX_CAP ? pRead(R.rx + R.rxLen, RX_CAP - R.rxLen) : 0;
        if (got == 0) {
            break;
        }
        R.rxLen += got;
    }
    if (R.host) {
        hostStream();
    } else {
        runnerStream();
    }
    if (R.state == PORT_RACE_ENDED) {
        return;
    }
    st = pState();
    if ((st == PORT_WS_CLOSED || st == PORT_WS_IDLE) && (R.open || R.openedAt != 0)) {
        closed(st == PORT_WS_CLOSED ? pError() : "The connection to the relay was lost.");
        return;
    }
    if (R.open && !R.host && !R.heardHost && R.openedAt != 0 && now - R.openedAt > HOST_WAIT_MS) {
        say("No answer from the room's host yet: check the code, or wait for them.");
    }
}

/* ---- this game's own race: the clock and the splits ---- */

static void ownSplit(int kind, int arg, const char* name) {
    PortRaceRunner* o = own();
    o->splits++;
    o->frames = R.frames;
    o->splitKind = kind;
    o->splitArg = arg;
    snprintf(o->split, sizeof(o->split), "%s", name != NULL ? name : "");
    if (kind == PORT_RACE_SPLIT_END) {
        o->finished = 1;
    }
    logLine("split %d at %u: kind %d, %d%s%s", o->splits, R.frames, kind, arg, name != NULL ? " " : "",
            name != NULL ? name : "");
    if (R.host) {
        boardChanged();
    } else {
        R.splitDirty = 1;
    }
}

/* $TTYD_RACE_TEST_SPLIT: is this race frame one of its? */
/* $TTYD_RACE_TEST_SPLIT: each entry a race frame, or "<n>ms" n milliseconds of the wall clock into this game's
   race (a test's games run faster than 60 frames a second: a drop's seconds are the wall clock's); each once */
static int testSplitAt(unsigned frame) {
    static unsigned sDone; /* (the entries taken, by place: up to 32) */
    static uint32_t sRace;
    const char* p = getenv("TTYD_RACE_TEST_SPLIT");
    int i = 0;
    if (sRace != R.race) {
        sRace = R.race;
        sDone = 0;
    }
    for (; p != NULL && *p != '\0' && i < 32; i++) {
        char* end = NULL;
        const unsigned long v = strtoul(p, &end, 10);
        const int ms = end != NULL && end[0] == 'm' && end[1] == 's';
        if (!(sDone & (1u << i)) && (ms ? ssNetMs() - R.raceMs >= v : frame >= v)) {
            sDone |= 1u << i;
            return 1;
        }
        p = strchr(p, ',');
        p = p != NULL ? p + 1 : NULL;
    }
    return 0;
}

static void ownFrame(void) {
    PortRaceRunner* o = own();
    const int chapter = portRaceChapterNow();
    if (chapter != o->chapter) {
        o->chapter = chapter;
        if (R.host) {
            boardChanged();
        } else {
            R.splitDirty = 1;
        }
    }
    if (!R.running || o->finished) {
        return;
    }
    R.frames++;
    if (R.course1 != 0) {
        return; /* a time trial: its checkpoints are the splits (portRaceCourseSplit) */
    }
    if (chapter != PORT_RACE_CHAPTER_NONE) {
        if (R.lastChapter == PORT_RACE_CHAPTER_NONE) {
            R.lastChapter = chapter; /* (the race started on the title: the file's chapter is where it begins) */
        } else if (chapter > R.lastChapter && chapter >= 1 && chapter <= 8) {
            R.lastChapter = chapter;
            ownSplit(PORT_RACE_SPLIT_CHAPTER, chapter, NULL);
        }
        if (portRaceStoryDone()) {
            ownSplit(PORT_RACE_SPLIT_END, 0, NULL);
            return;
        }
    }
    {
        /* the practice timer's splits (Practice > Timer, when it runs) */
        const int next = portSplitNext();
        if (portTimerState() != PORT_TIMER_IDLE && next > R.lastTimerSplit && next > 0) {
            ownSplit(PORT_RACE_SPLIT_TIMER, next, portSplitName(next - 1));
        }
        R.lastTimerSplit = next;
    }
    if (testSplitAt(R.frames)) {
        ownSplit(PORT_RACE_SPLIT_TEST, 0, "Test");
    }
}

/* ---- the API ---- */

static void begin(int host, const char* code, const char* name) {
    memset(&R, 0, sizeof(R));
    memset(&sOwn, 0, sizeof(sOwn));
    R.host = host;
    R.test = getenv("TTYD_SYNC_TEST_RELAY") != NULL;
    snprintf(R.code, sizeof(R.code), "%s", code);
    cleanName(name, R.name);
    R.lastChapter = PORT_RACE_CHAPTER_NONE;
    R.state = PORT_RACE_CONNECTING;
    R.tryAt = 0;
    R.runners[0].r.me = 1;
    R.runners[0].r.here = 1;
    R.runners[0].r.chapter = PORT_RACE_CHAPTER_NONE;
    snprintf(R.runners[0].r.name, PORT_RACE_NAME, "%s", R.name);
    sOwn = R.runners[0].r;
    R.version++;
    if (host && getenv("TTYD_RACE_COURSE") != NULL) {
        /* tests: the host's race is that time trial's course (its index, courses.h) */
        R.course1 = atoi(getenv("TTYD_RACE_COURSE")) + 1;
    }
    logLine("%s %.4s-%.4s as '%s'", host ? "hosting" : "joining", R.code, R.code + 4, R.name);
}

static int unavailable(const char** why) {
    if (!portOnlineLabOr("ghost_races", "a race room")) {
        *why = "Race rooms are in Labs: switch them on there first."; /* (Ghost races and race rooms, a Lab) */
        return 1;
    }
    if (portStateSyncOn()) {
        *why = "Not during online play: leave its room first.";
        return 1;
    }
    if (portHubState() != PORT_HUB_OFF) {
        portHubLeave();
    }
    if (getenv("TTYD_SYNC_TEST_RELAY") == NULL && (portOnlineRelay()[0] == '\0' || portOnlineRelayAt(0) == NULL)) {
        *why = "Race rooms need the online relay, which this build has none of.";
        return 1;
    }
    return 0;
}

int portRaceHost(const char* name, const char** why) {
    char code[PORT_ONLINE_CODE_LENGTH + 1];
    const char* fixed = getenv("TTYD_RACE_HOST"); /* (tests: a code of their own) */
    if (unavailable(why)) {
        return 0;
    }
    portRaceLeave();
    if ((fixed == NULL || !takeCode(fixed, code)) && !newCode(code)) {
        *why = "This device's randomness couldn't be read for the room's code: try again.";
        return 0;
    }
    begin(1, code, name);
    return 1;
}

int portRaceJoin(const char* typed, const char* name, const char** why) {
    char code[PORT_ONLINE_CODE_LENGTH + 1];
    if (unavailable(why)) {
        return 0;
    }
    if (!takeCode(typed, code)) {
        *why = "A race room's code is 8 letters and digits (K7P2-QX9M).";
        return 0;
    }
    portRaceLeave();
    begin(0, code, name);
    return 1;
}

void portRaceLeave(void) {
    if (R.state == PORT_RACE_OFF) {
        return;
    }
    if (R.open && !R.host) {
        sendTo(0, K_BYE, NULL, 0);
    }
    if (R.open || R.state == PORT_RACE_CONNECTING || R.state == PORT_RACE_ENDED) {
        if ((!portStateSyncOn() && portHubState() == PORT_HUB_OFF) || R.test) {
            pClose();
        }
    }
    logLine("left the race room");
    memset(&R, 0, sizeof(R));
    R.version = 1;
}

int portRaceState(void) {
    return R.state;
}

int portRaceIsHost(void) {
    return R.state != PORT_RACE_OFF && R.host;
}

const char* portRaceCode(void) {
    static char text[PORT_ONLINE_CODE_LENGTH + 2];
    if (R.state == PORT_RACE_OFF) {
        return "";
    }
    snprintf(text, sizeof(text), "%.4s-%.4s", R.code, R.code + 4);
    return text;
}

const char* portRaceStatus(void) {
    return R.status;
}

int portRaceStart(const char** why) {
    int i;
    if (R.state == PORT_RACE_OFF || !R.host) {
        *why = "Only the room's host starts the race.";
        return 0;
    }
    {
        /* (a race's id, new each start: the system's randomness, as the room's code) */
        uint32_t id = 0;
        while (id == 0 || id == R.race) {
            if (!ssNetRandom(&id, sizeof(id))) {
                id = (uint32_t)(ssNetMs() * 2654435761u) ^ (R.race * 31u + 1u); /* (none: only an id, not a secret) */
            }
        }
        R.race = id;
    }
    R.running = 1;
    R.frames = 0;
    R.raceMs = ssNetMs();
    R.lastChapter = portRaceChapterNow();
    R.lastTimerSplit = portSplitNext();
    for (i = 0; i < PORT_RACE_RUNNERS; i++) {
        PortRaceRunner* r = &R.runners[i].r;
        r->splits = 0;
        r->frames = 0;
        r->finished = 0;
        r->splitKind = PORT_RACE_SPLIT_NONE;
        r->split[0] = '\0';
    }
    logLine("the race starts (%08x)", (unsigned)R.race);
    boardChanged();
    return 1;
}

int portRaceRunning(void) {
    return R.state != PORT_RACE_OFF && R.running;
}

unsigned portRaceFrames(void) {
    return R.frames;
}

void portRaceSetCourse(int course) {
    if (!R.host || course + 1 == R.course1) {
        return;
    }
    R.course1 = course >= 0 && course < 255 ? course + 1 : 0;
    logLine("the course: %d", R.course1 - 1);
    boardChanged();
}

int portRaceCourse(void) {
    return R.state != PORT_RACE_OFF ? R.course1 - 1 : -1;
}

unsigned portRaceId(void) {
    return R.running ? R.race : 0;
}

void portRaceCourseSplit(int checkpoint, unsigned frames, int finished) {
    if (!R.running || R.course1 == 0 || own()->finished) {
        return;
    }
    ownSplit(finished ? PORT_RACE_SPLIT_END : PORT_RACE_SPLIT_COURSE, checkpoint, NULL);
    own()->frames = frames; /* (the course's own clock: each runner's starts on their first step) */
}

int portRaceRunners(PortRaceRunner* out, int max) {
    int n = 0, i;
    if (R.state == PORT_RACE_OFF) {
        return 0;
    }
    if (R.host) {
        for (i = 0; i < PORT_RACE_RUNNERS && n < max; i++) {
            if (i == 0 || R.runners[i].ever) {
                out[n] = R.runners[i].r;
                out[n].me = i == 0;
                out[n].here = i == 0 || R.runners[i].linked;
                n++;
            }
        }
        return n;
    }
    if (R.boardCount == 0 && max > 0) {
        out[n++] = sOwn; /* (no board yet: this runner alone) */
        out[0].me = 1;
        out[0].here = 1;
        return n;
    }
    for (i = 0; i < R.boardCount && n < max; i++) {
        out[n++] = R.runners[i].r;
    }
    return n;
}

unsigned portRaceBoardVersion(void) {
    return R.version;
}

/* tests: $TTYD_RACE_* (race_room.h) */
/* the board as this game has it: n runners or more, each with at least splits splits */
static int boardHas(int n, int splits) {
    PortRaceRunner list[PORT_RACE_RUNNERS];
    const int count = portRaceRunners(list, PORT_RACE_RUNNERS);
    int i, ok = count >= n;
    for (i = 0; i < count && ok; i++) {
        ok = list[i].splits >= splits;
    }
    return ok;
}

static void testFrame(unsigned frame) {
    static int sStarted, sWent, sLeft;
    static unsigned long long sDoneAt;
    const char* goWhen = getenv("TTYD_RACE_GO_WHEN");
    const char* exitWhen = getenv("TTYD_RACE_EXIT_WHEN");
    const char* host = getenv("TTYD_RACE_HOST");
    const char* join = getenv("TTYD_RACE_JOIN");
    const char* at = getenv("TTYD_RACE_AT");
    const char* goAt = getenv("TTYD_RACE_GO_AT");
    const char* leaveAt = getenv("TTYD_RACE_LEAVE_AT");
    const char* exitAt = getenv("TTYD_RACE_EXIT_AT");
    const char* name = getenv("TTYD_SYNC_NAME");
    const char* why = NULL;
    if (!sStarted && (host != NULL || join != NULL) && frame >= (at != NULL ? (unsigned)atoi(at) : 1u)) {
        sStarted = 1;
        if (!(host != NULL ? portRaceHost(name != NULL ? name : "Host", &why)
                           : portRaceJoin(join, name != NULL ? name : "Runner", &why))) {
            logLine("test: couldn't %s: %s", host != NULL ? "host" : "join", why);
        }
    }
    if (!sWent && goAt != NULL && frame >= (unsigned)atoi(goAt) && R.host && R.state == PORT_RACE_IN) {
        sWent = 1;
        portRaceStart(&why);
    }
    /* $TTYD_RACE_GO_WHEN=<n>: the host starts the race once n runners are in (itself among them) */
    if (!sWent && goWhen != NULL && R.host && R.state == PORT_RACE_IN) {
        int i, in = 1;
        for (i = 1; i < PORT_RACE_RUNNERS; i++) {
            in += R.runners[i].linked && R.runners[i].helloed;
        }
        if (in >= atoi(goWhen)) {
            sWent = 1;
            portRaceStart(&why);
        }
    }
    /* $TTYD_RACE_EXIT_WHEN=<n>:<splits>: the program ends 3 s (the wall clock's) after this game's board has n
       runners with that many splits each (the others had time to hear the last of it) */
    if (exitWhen != NULL && sDoneAt == 0 && R.running && strchr(exitWhen, ':') != NULL &&
        boardHas(atoi(exitWhen), atoi(strchr(exitWhen, ':') + 1))) {
        sDoneAt = ssNetMs();
        logLine("test: everyone's splits are on the board");
    }
    if (sDoneAt != 0 && ssNetMs() - sDoneAt > 3000) {
        logBoard();
        logLine("test: done");
#ifdef TTYD_BACKEND_AURORA
        portMemGuardQuit(); /* (the memory guard's record and the run's peak: a clean end) */
#endif
        _Exit(0);
    }
    if (!sLeft && leaveAt != NULL && frame >= (unsigned)atoi(leaveAt)) {
        sLeft = 1;
        portRaceLeave();
    }
    if (exitAt != NULL && frame >= (unsigned)atoi(exitAt)) {
        logBoard();
        logLine("test: done");
        if (R.open && !R.host) {
            sendTo(0, K_BYE, NULL, 0);
        }
#ifdef TTYD_BACKEND_AURORA
        portMemGuardQuit(); /* (the memory guard's record and the run's peak: a clean end) */
#endif
        _Exit(0);
    }
}

void portRaceFrame(void) {
    static unsigned sFrame;
    static int sPace = -1;
    const unsigned long long now = ssNetMs();
    sFrame++;
    if (sPace < 0) {
        /* tests: $TTYD_RACE_PACE=<ms> a frame at least that long, so a script's frames are wall time too (the
           race's start comes over the relay in wall time, before the script's story moves on) */
        const char* v = getenv("TTYD_RACE_PACE");
        sPace = v != NULL && atoi(v) > 0 ? atoi(v) : 0;
    }
    if (sPace > 0) {
        ssNetSleep(sPace);
    }
    testFrame(sFrame);
    if (R.state == PORT_RACE_OFF || R.state == PORT_RACE_ENDED) {
        return;
    }
    if (portStateSyncOn() && !R.test) {
        /* online play took the relay's connection (the same one): the race room is left, without closing it */
        logLine("online play started: the race room is left");
        memset(&R, 0, sizeof(R));
        say("Left the race room: online play started.");
        R.state = PORT_RACE_ENDED;
        R.version = 1;
        return;
    }
    pump();
    if (R.state == PORT_RACE_ENDED) {
        return;
    }
    ownFrame();
    if (!R.open) {
        return;
    }
    if (R.host) {
        if (R.dirty || now - R.boardAt > BOARD_EVERY_MS) {
            const int changed = R.dirty;
            sendBoard();
            R.boardAt = now;
            if (changed) {
                logBoard();
            }
        }
        R.runners[0].r.here = 1;
    } else if (R.splitDirty || (R.heardHost && now - R.sentAt > SPLIT_EVERY_MS)) {
        sendSplit();
    }
}
