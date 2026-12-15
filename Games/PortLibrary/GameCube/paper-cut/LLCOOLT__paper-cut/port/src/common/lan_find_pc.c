/* Find games on your network: port/include/port/lan_find.h. A host's datagram once a second while it shows its
 * room; the join page's listener; the rooms heard. Plain C, no game state but the online session's (statesync.h):
 * on the headless build too, which is how two test games on one computer find each other. */
#include "port/lan_find.h"
#include "port/labs.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/online.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __EMSCRIPTEN__ /* (the browser has no UDP: nothing to find, nothing to say) */

void portLanFindFrame(void) {}
void portLanFindListen(void) {}
int portLanFindCount(void) {
    return 0;
}
int portLanFindGet(int i, PortLanRoom* out) {
    (void)i;
    (void)out;
    return 0;
}
int portLanFindShowMine(void) {
    return 0;
}
void portLanFindSetShowMine(int on) {
    (void)on;
}
int portLanFindShowing(void) {
    return 0;
}

#else

#include "port/online_sock.h"

#define MAGIC "PCLAN1 "
#define SAY_EVERY_MS 1000ull
#define ROOM_KEPT_MS 4000ull   /* a room not heard from for this long is gone */
#define LISTEN_KEPT_MS 1000ull /* the listener closes this long after the page last asked */

typedef struct Heard {
    PortLanRoom room;
    unsigned nonce;
    char from[48]; /* the sender's address */
    unsigned long long at;
    int loopback;
} Heard;

static struct {
    int read;
    int port;      /* the datagrams' */
    int findEnv;   /* $TTYD_LAN_FIND */
    int joinEnv;   /* $TTYD_LAN_JOIN: 1 waiting to join, 2 done */
    int* show;     /* online_lan_show */
    Socket say;    /* the host's */
    unsigned long long saidAt;
    unsigned nonce;
    int showing;
    Socket ear;    /* the listener's */
    int earFailed;
    unsigned long long askedAt;
    Heard heard[PORT_LAN_ROOMS];
    int count;
} L;

static void readEnv(void) {
    const char* v;
    if (L.read) {
        return;
    }
    L.read = 1;
    L.say = L.ear = BAD_SOCKET;
    v = getenv("TTYD_LAN_PORT");
    L.port = v != NULL && atoi(v) > 0 && atoi(v) < 65536 ? atoi(v) : PORT_LAN_FIND_PORT;
    v = getenv("TTYD_LAN_FIND");
    L.findEnv = v != NULL && atoi(v) != 0;
    v = getenv("TTYD_LAN_JOIN");
    L.joinEnv = v != NULL && atoi(v) != 0;
    L.findEnv |= L.joinEnv;
    L.show = portSettingsDeclare("online_lan_show", 0, 0, 1);
}

int portLanFindShowMine(void) {
    readEnv();
    return L.show != NULL && *L.show != 0;
}

void portLanFindSetShowMine(int on) {
    readEnv();
    if (L.show != NULL) {
        *L.show = on != 0;
        portSettingsSave();
        printf("[lan] show my room on this network: %s\n", on ? "on" : "off");
        fflush(stdout);
    }
}

int portLanFindShowing(void) {
    return L.showing;
}

/* --- the host: its datagram --- */

static void closeSay(void) {
    if (L.say != BAD_SOCKET) {
        closeSocket(L.say);
        L.say = BAD_SOCKET;
    }
}

static int openSay(void) {
    int one = 1, ttl = 1;
    if (L.say != BAD_SOCKET) {
        return 1;
    }
    if (!onlineNetStart() || (L.say = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)) == BAD_SOCKET) {
        L.say = BAD_SOCKET;
        return 0;
    }
    setsockopt(L.say, SOL_SOCKET, SO_BROADCAST, (const char*)&one, sizeof(one));
    setsockopt(L.say, IPPROTO_IP, IP_TTL, (const char*)&ttl, sizeof(ttl)); /* (never past the first router) */
    onlineNonBlocking(L.say, 1);
    return 1;
}

static void sendTo(const char* text, int len, unsigned long address) {
    struct sockaddr_in to;
    memset(&to, 0, sizeof(to));
    to.sin_family = AF_INET;
    to.sin_port = htons((unsigned short)L.port);
    to.sin_addr.s_addr = htonl(address);
    (void)sendto(L.say, text, len, SEND_FLAGS, (const struct sockaddr*)&to, (int)sizeof(to));
}

/* the room this game hosts, as the datagram says it: 1 and its port or code; 0 none (or full) */
static int hostedRoom(int* port, char* code, size_t size, int* players) {
    const char* shown;
    size_t n = 0;
    if (!portStateSyncOn() || !ssNetIsHost() || portStateSyncWatcher()) {
        return 0;
    }
    if (portStateSyncPhase() != PORT_SYNC_WAITING && portStateSyncPhase() != PORT_SYNC_LINKED) {
        return 0;
    }
    *players = portStateSyncPlayersLinked();
    if (*players < 1) {
        *players = 1;
    }
    if (*players >= SS_PLAYERS) {
        return 0; /* (full: nobody else can come in) */
    }
    *port = portStateSyncPort();
    code[0] = '\0';
    if (*port > 0) {
        return 1;
    }
    for (shown = portStateSyncCode(); *shown != '\0' && n + 1 < size; shown++) {
        if (*shown != '-') {
            code[n++] = *shown;
        }
    }
    code[n] = '\0';
    return n == PORT_ONLINE_CODE_LENGTH; /* (a room: once the relay gave its code) */
}

static void sayFrame(unsigned long long now) {
    char code[16], text[160], name[40];
    const char* own;
    int port = 0, players = 1, len, i;
    const int showing = portLanFindShowMine() && hostedRoom(&port, code, sizeof(code), &players);
    if (showing != L.showing) {
        L.showing = showing;
        if (showing) {
            L.nonce = (unsigned)(now * 2654435761ull) ^ (unsigned)port ^ 0x5A17u;
            printf("[lan] showing the room on this network: %s\n", port > 0 ? "by address" : "a room by its code");
        } else {
            printf("[lan] not showing a room on this network now\n");
        }
        fflush(stdout);
    }
    if (!showing) {
        closeSay();
        return;
    }
    if (L.saidAt != 0 && now - L.saidAt < SAY_EVERY_MS) {
        return;
    }
    L.saidAt = now;
    if (!openSay()) {
        return;
    }
    /* the name: the host's (this game's player 1), its spaces kept, at most 31 bytes, no line ends */
    own = portStateSyncPlayerName(1);
    snprintf(name, sizeof(name), "%.31s", own != NULL ? own : "");
    for (i = 0; name[i] != '\0'; i++) {
        if (name[i] == '\r' || name[i] == '\n') {
            name[i] = ' ';
        }
    }
    len = snprintf(text, sizeof(text), MAGIC "%d %.6s %d %s %d %d %08x %s", PORT_SYNC_PROTOCOL, PORT_GAME_ID, port,
                   code[0] != '\0' ? code : "-", players, SS_PLAYERS, L.nonce, name);
    if (len <= 0 || len >= (int)sizeof(text)) {
        return;
    }
    sendTo(text, len, 0x7F000001ul); /* another game on this computer */
    sendTo(text, len, 0xFFFFFFFFul); /* and this network's broadcast (its routers never pass it on) */
}

/* --- the listener --- */

static void closeEar(void) {
    if (L.ear != BAD_SOCKET) {
        closeSocket(L.ear);
        L.ear = BAD_SOCKET;
        printf("[lan] stopped listening for rooms on this network\n");
        fflush(stdout);
    }
    L.count = 0;
    L.earFailed = 0; /* (the page opened again: tried again) */
}

static int openEar(void) {
    struct sockaddr_in at;
    int one = 1;
    if (L.ear != BAD_SOCKET) {
        return 1;
    }
    if (L.earFailed || !onlineNetStart() || (L.ear = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)) == BAD_SOCKET) {
        L.ear = BAD_SOCKET;
        return 0;
    }
    /* (shared: two games on one computer can both listen) */
    setsockopt(L.ear, SOL_SOCKET, SO_REUSEADDR, (const char*)&one, sizeof(one));
#ifdef SO_REUSEPORT
    setsockopt(L.ear, SOL_SOCKET, SO_REUSEPORT, (const char*)&one, sizeof(one));
#endif
    memset(&at, 0, sizeof(at));
    at.sin_family = AF_INET;
    at.sin_port = htons((unsigned short)L.port);
    at.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(L.ear, (const struct sockaddr*)&at, sizeof(at)) != 0) {
        printf("[lan] can't listen for rooms on this network (port %d taken?)\n", L.port);
        fflush(stdout);
        closeSocket(L.ear);
        L.ear = BAD_SOCKET;
        L.earFailed = 1; /* (said once; not tried every frame) */
        return 0;
    }
    onlineNonBlocking(L.ear, 1);
    printf("[lan] listening for rooms on this network (port %d)\n", L.port);
    fflush(stdout);
    return 1;
}

/* an address on this network only: 10/8, 172.16/12, 192.168/16, 169.254/16 (link-local), 127/8 */
static int nearby(unsigned long a, int* loopback) {
    *loopback = (a >> 24) == 127;
    return *loopback || (a >> 24) == 10 || (a >> 20) == 0xAC1 || (a >> 16) == 0xC0A8 || (a >> 16) == 0xA9FE;
}

/* another player's name as it came: UTF-8 kept, control characters and the menus' markup (< > { }) out */
static void cleanName(const char* in, char* out, size_t size) {
    size_t n = 0;
    for (; in != NULL && *in != '\0' && n + 1 < size; in++) {
        const unsigned char c = (unsigned char)*in;
        if (c < 0x20 || c == 0x7F || c == '<' || c == '>' || c == '{' || c == '}') {
            continue;
        }
        if (c >= 0xC0) {
            const size_t len = c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : 2;
            size_t k;
            if (n + len >= size) {
                break;
            }
            for (k = 1; k < len; k++) {
                if (((unsigned char)in[k] & 0xC0) != 0x80) {
                    break;
                }
            }
            if (k != len) {
                continue;
            }
            memcpy(out + n, in, len);
            n += len;
            in += len - 1;
            continue;
        }
        if (c >= 0x80) {
            continue;
        }
        out[n++] = (char)c;
    }
    out[n] = '\0';
}

static int validCode(const char* code) {
    size_t i;
    if (strlen(code) != PORT_ONLINE_CODE_LENGTH) {
        return 0;
    }
    for (i = 0; i < PORT_ONLINE_CODE_LENGTH; i++) {
        if (strchr(PORT_ONLINE_CODE_CHARS, code[i]) == NULL) {
            return 0;
        }
    }
    return 1;
}

static void heard(const char* text, unsigned long from, unsigned long long now) {
    int protocol = 0, port = 0, players = 0, max = 0, used = 0, loopback = 0, i;
    char game[8], code[16], fromText[48], name[40];
    unsigned nonce = 0;
    Heard h;
    struct in_addr a;
    if (strncmp(text, MAGIC, strlen(MAGIC)) != 0 || !nearby(from, &loopback)) {
        return;
    }
    if (sscanf(text + strlen(MAGIC), "%d %7s %d %15s %d %d %8x %n", &protocol, game, &port, code, &players, &max,
               &nonce, &used) != 7 ||
        used <= 0) {
        return;
    }
    if (port < 0 || port > 65535 || players < 1 || max < players || max > 8 ||
        (port == 0 && !validCode(code)) || (port > 0 && strcmp(code, "-") != 0)) {
        return;
    }
    if (L.showing && nonce == L.nonce) {
        return; /* (this game's own) */
    }
    a.s_addr = htonl(from);
    if (inet_ntop(AF_INET, &a, fromText, sizeof(fromText)) == NULL) {
        return;
    }
    memset(&h, 0, sizeof(h));
    cleanName(text + strlen(MAGIC) + used, h.room.name, sizeof(h.room.name));
    (void)name;
    h.room.byAddress = port > 0;
    if (port > 0) {
        snprintf(h.room.where, sizeof(h.room.where), "%s:%d", fromText, port);
    } else {
        snprintf(h.room.where, sizeof(h.room.where), "%s", code);
    }
    h.room.players = players;
    h.room.max = max;
    h.room.ok = protocol == PORT_SYNC_PROTOCOL && strcmp(game, PORT_GAME_ID) == 0 &&
                (port > 0 || portOnlineRelay()[0] != '\0');
    h.nonce = nonce;
    h.at = now;
    h.loopback = loopback;
    snprintf(h.from, sizeof(h.from), "%s", fromText);
    for (i = 0; i < L.count; i++) {
        if (L.heard[i].nonce == nonce) {
            /* (the same room twice, by the broadcast and by the loopback: the loopback's address kept, this
               computer's own game) */
            if (L.heard[i].loopback && !loopback) {
                L.heard[i].at = now;
                return;
            }
            L.heard[i] = h;
            return;
        }
    }
    if (L.count == PORT_LAN_ROOMS) {
        L.count--; /* (the oldest goes) */
    }
    memmove(&L.heard[1], &L.heard[0], sizeof(Heard) * (size_t)L.count);
    L.heard[0] = h;
    L.count++;
    printf("[lan] found a room on this network: %s, %d of %d playing%s (%s)\n",
           h.room.byAddress ? "by address" : "by its code", players, max, h.room.ok ? "" : ", another version",
           loopback ? "this computer" : "another computer");
    fflush(stdout);
}

static void earFrame(unsigned long long now) {
    int i, n;
    const int wanted = L.findEnv || (L.askedAt != 0 && now - L.askedAt < LISTEN_KEPT_MS);
    if (!wanted || (portStateSyncOn() && portStateSyncPhase() != PORT_SYNC_OFF && !L.findEnv)) {
        closeEar(); /* (in a room: nothing to join; the page asks again once out) */
        return;
    }
    if (!openEar()) {
        return;
    }
    for (n = 0; n < 32; n++) {
        char text[200];
        struct sockaddr_in from;
        socklen_t size = sizeof(from);
        const int got = (int)recvfrom(L.ear, text, (int)(sizeof(text) - 1), 0, (struct sockaddr*)&from, &size);
        if (got <= 0) {
            break;
        }
        text[got] = '\0';
        if (from.sin_family == AF_INET) {
            heard(text, (unsigned long)ntohl(from.sin_addr.s_addr), now);
        }
    }
    for (i = L.count - 1; i >= 0; i--) {
        if (now - L.heard[i].at > ROOM_KEPT_MS) {
            printf("[lan] a room on this network is gone\n");
            fflush(stdout);
            memmove(&L.heard[i], &L.heard[i + 1], sizeof(Heard) * (size_t)(L.count - i - 1));
            L.count--;
        }
    }
    /* $TTYD_LAN_JOIN (tests): the first room that can be joined, as its row's A */
    if (L.joinEnv == 1 && !(portStateSyncOn() && portStateSyncPhase() != PORT_SYNC_OFF)) {
        for (i = 0; i < L.count; i++) {
            if (L.heard[i].room.ok) {
                L.joinEnv = 2;
                printf("[lan] test: joining the room found on this network (%s)\n",
                       L.heard[i].room.byAddress ? "by address" : "by its code");
                fflush(stdout);
                if (!portStateSyncJoin(L.heard[i].room.where)) {
                    printf("[lan] test: the join was refused: %s\n", portStateSyncNote());
                    fflush(stdout);
                }
                break;
            }
        }
    }
}

void portLanFindListen(void) {
    readEnv();
    L.askedAt = ssNetMs();
    if (L.askedAt == 0) {
        L.askedAt = 1;
    }
}

void portLanFindFrame(void) {
    unsigned long long now;
    if (!portLabOn("lan_find")) {
        if (L.read) {
            closeSay();
            closeEar();
            L.showing = 0;
            L.count = 0;
        }
        return; /* (a Lab off: nothing said or heard on the network, port/include/port/labs.h) */
    }
    readEnv();
    now = ssNetMs();
    sayFrame(now);
    earFrame(now);
}

int portLanFindCount(void) {
    return L.count;
}

int portLanFindGet(int i, PortLanRoom* out) {
    if (i < 0 || i >= L.count) {
        return 0;
    }
    *out = L.heard[i].room;
    return 1;
}

#endif
