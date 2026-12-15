/* Hub lobbies (port/include/port/hub.h): the relay's hub room (port/relay/src/index.js, the Hub class), this
 * player's place and pose sent when they change, the other walkers drawn as ghosts on this player's map.
 * Draw-only, as online play's ghosts (statesync_ghost_pc.c): poses of our own in the game's pose pool, made
 * from the game's frame, nothing of the game's changed, no random numbers taken.
 *
 * The way to the relay: its WebSocket (port/include/port/online_link.h, one at a time: a hub never runs with
 * a room's session), or on the headless test build the stand-in relay ($TTYD_SYNC_TEST_RELAY,
 * tools/port/sync_test_relay.py: TCP frames [u32 length][u8 kind][data], kind 0 binary, 1 text, 2 a refusal).
 * Nothing here is sealed: a hub carries only places, poses, emote numbers and set phrases' numbers. */
#include "port/hub.h"
#include "port/house_light.h"
#include "port/labs.h"
#include "port/costume.h"
#include "port/luigi.h"
#include "port/notes.h"
#include "port/online.h"
#include "port/online_link.h"
#include "port/online_menu.h"
#include "port/online_social.h"
#include "port/online_sock.h"
#include "port/race_room.h"
#include "port/statesync.h"
#include "driver/animdrv.h"
#include "driver/dispdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include <dolphin/mtx.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* every hub message's size, checked at compile time on every compiler (as statesync's WIRE_SIZE; this file's
   own name for it, so tools/port/sync_protocol.py records the hub's layout apart from online play's) */
#define HUB_WIRE_SIZE(T, n) _Static_assert(sizeof(T) == (n), #T ": a hub message's layout must be the same in every build")

enum { HUB_POSE = 1, HUB_EMOTE = 2, HUB_SAY = 3 };
#define HUB_AWAY 1 /* HubPose.flags: not on the hub's streets (in a battle, a scene, another place): not drawn */

typedef struct HubPose {
    uint8_t kind; /* HUB_POSE */
    uint8_t chr;  /* the Play as pick (port/luigi.h; 0 Mario) */
    uint8_t costume;
    uint8_t flags;
    char map[16];
    float x, y, z, dir;
    char model[16];
    char anim[24];
} HubPose;
HUB_WIRE_SIZE(HubPose, 76);

typedef struct HubEmote {
    uint8_t kind; /* HUB_EMOTE */
    uint8_t emote;
    uint8_t pad[2];
} HubEmote;
HUB_WIRE_SIZE(HubEmote, 4);

typedef struct HubSay {
    uint8_t kind; /* HUB_SAY */
    uint8_t pad;
    uint16_t phrase, word; /* a paper note's (port/include/port/notes.h) */
    uint16_t pad2;
} HubSay;
HUB_WIRE_SIZE(HubSay, 8);

#define SHARDS 8
#define POSE_EVERY 250       /* ms between poses at least (four a second; the relay passes five) */
#define POSE_REFRESH 30000   /* ms: the same pose again after this long (a quiet link stays open) */
#define SAY_GAP_MS 1600      /* an emote or phrase each 1.6 s at most (the relay passes one each 1.5 s) */
#define HUB_TRIES 5          /* a lost link tried again this many times (1, 2, 4, 8, 15 s apart), then stopped */
#define HUB_STEADY_MS 60000  /* in the hub this long again: the tries count anew */
#define BALLOON_FRAMES 240
#define GHOST_MAGIC 0x48554247u /* "HUBG" */
#define RX_MAX 65536

static const char* const kPlaces[PORT_HUB_PLACES] = {"Rogueport", "Glitzville", "The trophy room"};
static const char* const kPlaceIds[PORT_HUB_PLACES] = {"gor", "tou", "tik"};
static const char* const kEmotes[PORT_HUB_EMOTES] = {"Hello!", "Bye!", "Cheers!", "Ha ha!", "Sorry!",
                                                     "Follow me!", "Wait for me!", "Nice!"};
/* the page's set phrases: a paper note's phrase and word (tools/port/notes_lists.txt) */
static const int kPhrases[PORT_HUB_PHRASES][2] = {
    {12, 0},  /* Thank you! */
    {13, 0},  /* I did it! */
    {14, 0},  /* Don't give up! */
    {9, 31},  /* Praise Mario! */
    {17, 37}, /* Hooray for courage */
    {11, 38}, /* Time for a rest */
    {11, 35}, /* Time for a fight */
    {3, 39},  /* A good view here! */
    {3, 3},   /* Treasure here! */
    {16, 36}, /* Remember patience */
};

typedef struct Walker {
    int here;      /* in the hub */
    char name[32]; /* as the game's font shows it: ASCII */
    int hasPose;
    HubPose pose;      /* as it came */
    float x, y, z;     /* as drawn: eased toward the pose's */
    int pose1;         /* our pose in the pool + 1, 0 none */
    char model[24];
    char anim[32];
    unsigned shown;
    int balloonFrames;
    int emote, phrase, word;
} Walker;

static struct {
    int state, place, shard, slot, max;
    int testRelay;
    char note[200];
    Walker w[PORT_HUB_WALKERS];
    uint8_t rx[RX_MAX];
    size_t rxLen;
    HubPose sent;
    unsigned long long lastPoseMs, lastSayMs, joinStartMs; /* (by the clock: a test game runs faster than 60 frames a second) */
    unsigned frame;
    int sentAny;
    int reconnects;                /* the lost link's tries since the hub was last steady (retryLater) */
    int wasIn;                     /* joined once since portHubJoin: a lost link is tried again */
    unsigned long long retryAtMs;  /* a lost link's next try (ssNetMs), 0 none waiting */
    unsigned long long inSinceMs;  /* when "hub" last came (joined) */
    /* this player's own balloon (its emote or phrase, over Mario here too) */
    int selfBalloon, selfEmote, selfPhrase, selfWord;
} H = {PORT_HUB_OFF, -1, 0, -1, PORT_HUB_WALKERS};

/* ---- the stand-in relay (tests) ---- */
static struct {
    Socket s;
    int state;
    char error[160];
    uint8_t raw[RX_MAX];
    size_t rawLen;
    char texts[32][96];
    int textHead, textCount;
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
    uint8_t buf[5 + 256];
    const uint32_t n = (uint32_t)(len + 1);
    size_t sent = 0;
    if (T.s == BAD_SOCKET || len > 256) {
        return;
    }
    memcpy(buf, &n, 4);
    buf[4] = (uint8_t)kind;
    memcpy(buf + 5, data, len);
    const unsigned long long start = ssNetMs();
    while (sent < len + 5) {
        const int k = (int)send(T.s, (const char*)buf + sent, (int)(len + 5 - sent), SEND_FLAGS);
        if (k > 0) {
            sent += (size_t)k;
        } else if (!(k < 0 && WOULD_BLOCK()) || ssNetMs() - start >= 2000) {
            tClose("The connection to the relay was lost.");
            return;
        }
    }
}

static int tOpen(const char* path) {
    const char* where = getenv("TTYD_SYNC_TEST_RELAY");
    const char* colon = where != NULL ? strrchr(where, ':') : NULL;
    char host[128], port[16], line[300];
    struct addrinfo hints, *res = NULL;
    tClose("");
    T.rawLen = 0;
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

/* what came: binary into H.rx, texts queued, a refusal closes */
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
        if (k == 0 || !WOULD_BLOCK()) {
            closed = 1;
        }
        break;
    }
    while (T.rawLen - at >= 5) {
        uint32_t n;
        int kind;
        memcpy(&n, T.raw + at, 4);
        if (n == 0 || T.rawLen - at - 4 < n) {
            break;
        }
        kind = T.raw[at + 4];
        if (kind == 0) {
            if (H.rxLen + n - 1 > sizeof(H.rx)) {
                break;
            }
            memcpy(H.rx + H.rxLen, T.raw + at + 5, n - 1);
            H.rxLen += n - 1;
        } else if (kind == 1) {
            char text[96];
            snprintf(text, sizeof(text), "%.*s", (int)(n - 1 < 95 ? n - 1 : 95), (const char*)T.raw + at + 5);
            if (!strcmp(text, "open")) {
                T.state = PORT_WS_OPEN;
            } else if (T.textCount < 32) {
                snprintf(T.texts[(T.textHead + T.textCount++) % 32], sizeof(T.texts[0]), "%s", text);
            } else {
                break;
            }
        } else {
            char why[160];
            snprintf(why, sizeof(why), "%.*s", (int)(n - 1 < 159 ? n - 1 : 159), (const char*)T.raw + at + 5);
            if (strncmp(why, "close ", 6) == 0) {
                /* (the stand-in's WebSocket close with its code: --restart, --lifetime; online_ws_pc.c's words for
                   the same codes, as statesync_net_pc.c's stand-in pipe) */
                const int code = atoi(why + 6);
                snprintf(why, sizeof(why), "%s",
                         code == 1001 || code == 1009 || code == 1011 || code == 1012 || code == 1013
                             ? PORT_WS_RESTARTED
                         : code == 1008 ? "The relay closed the connection: this game sent too much at once."
                                        : "The relay closed the room.");
            }
            tClose(why);
            T.rawLen = 0;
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

/* ---- the way to the relay: the stand-in's or the WebSocket ---- */
static int pipeOpen(const char* path) {
    char url[512];
    const char* relay;
    if (H.testRelay) {
        return tOpen(path);
    }
    relay = portOnlineRelayAt(0);
    if (relay == NULL || relay[0] == '\0') {
        return 0;
    }
    snprintf(url, sizeof(url), "%s%s", relay, path);
    return portWsOpen(url);
}

static int pipeState(void) {
    if (H.testRelay) {
        tPump();
        return T.state;
    }
    return portWsState();
}

static const char* pipeError(void) {
    return H.testRelay ? T.error : portWsError();
}

static void pipeSend(const void* data, size_t len) {
    if (H.testRelay) {
        tFrame(0, data, len);
    } else {
        portWsSend(data, len);
    }
}

static int pipeText(char* out, size_t cap) {
    if (H.testRelay) {
        tPump();
        if (T.textCount == 0) {
            return 0;
        }
        snprintf(out, cap, "%s", T.texts[T.textHead]);
        T.textHead = (T.textHead + 1) % 32;
        T.textCount--;
        return 1;
    }
    return portWsText(out, cap);
}

static void pipeRead(void) {
    if (H.testRelay) {
        tPump();
    } else if (H.rxLen < sizeof(H.rx)) {
        H.rxLen += portWsRead(H.rx + H.rxLen, sizeof(H.rx) - H.rxLen);
    }
}

static void pipeClose(void) {
    if (H.testRelay) {
        tClose("");
        T.state = PORT_WS_IDLE;
    } else {
        portWsClose();
    }
}

/* ---- the ghosts ---- */
static int ours(int i) {
    AnimationPose* p;
    unsigned magic;
    if (H.w[i].pose1 == 0) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(H.w[i].pose1 - 1);
    memcpy(&magic, p->pad_16C, sizeof(magic));
    return (p->flags & ANIM_POSE_FLAG_USED) && magic == GHOST_MAGIC + (unsigned)i &&
           !strcmp(animPoseGetAnimBaseDataPtr(H.w[i].pose1 - 1)->fileName, H.w[i].model);
}

static void letGo(int i) {
    if (ours(i)) {
        AnimationPose* p = animPoseGetAnimPosePtr(H.w[i].pose1 - 1);
        memset(p->pad_16C, 0, sizeof(p->pad_16C));
        animPoseRelease(H.w[i].pose1 - 1);
    }
    H.w[i].pose1 = 0;
    H.w[i].model[0] = H.w[i].anim[0] = '\0';
}

static int hasAnim(int pose, const char* anim) {
    AnimationPoseData* d = animPoseGetAnimBaseDataPtr(pose);
    int i;
    for (i = 0; i < d->animCount; i++) {
        if (!strcmp(d->anims[i].name, anim)) {
            return 1;
        }
    }
    return 0;
}

/* a model name from another game fit to load: a file of a/ by its name alone */
static int modelNameOk(const char* m) {
    const size_t n = strlen(m);
    return n > 0 && strpbrk(m, "/\\:") == NULL && strstr(m, "..") == NULL && m[n - 1] != '-';
}

static int load(int i, const char* model) {
    Walker* w = &H.w[i];
    int id;
    if (!modelNameOk(model)) {
        return 0;
    }
    if (w->pose1 != 0 && !ours(i)) {
        w->pose1 = 0; /* (freed with the room's poses) */
    }
    if (w->pose1 != 0 && strcmp(w->model, model) != 0) {
        letGo(i);
    }
    if (w->pose1 != 0) {
        return 1;
    }
    if (!portCosmeticPoolRoom()) {
        return 0;
    }
    id = animPoseEntry(model, 2);
    if (id < 0) {
        return 0;
    }
    {
        const unsigned magic = GHOST_MAGIC + (unsigned)i;
        memcpy(animPoseGetAnimPosePtr(id)->pad_16C, &magic, sizeof(magic));
    }
    w->pose1 = id + 1;
    snprintf(w->model, sizeof(w->model), "%s", model);
    w->anim[0] = '\0';
    return 1;
}

static void ghostDisp(CameraId camId, void* param) {
    const int i = (int)(intptr_t)param;
    Walker* w = &H.w[i];
    MarioWork* mario = marioGetPtr();
    AnimationPose* p;
    Mtx m, t;
    float scale, dir;
    int xlu;
    (void)camId;
    if (!ours(i) || mario == NULL) {
        return;
    }
    scale = marioGetScale() * (w->pose.chr > 0 && strncmp(w->model, "a_mario", 7) != 0 ? portPlayAsScale(w->pose.chr)
                                                                                         : 1.0f);
    PSMTXScale(m, scale, scale, scale);
    dir = fmodf(w->pose.dir, 360.0f);
    if (dir < 0.0f) {
        dir += 360.0f;
    }
    if (dir >= 90.0f && dir <= 270.0f) {
        PSMTXScale(t, 1.0f, 1.0f, -1.0f);
        PSMTXConcat(t, m, m);
    }
    PSMTXRotRad(t, 'y', 0.017453292f * (w->pose.dir - mario->targetYaw));
    PSMTXConcat(t, m, m);
    PSMTXTrans(t, w->x, w->y, w->z);
    PSMTXConcat(t, m, m);
    p = animPoseGetAnimPosePtr(w->pose1 - 1);
    if (portStateSyncGhostSeeThrough()) {
        p->materialFlag |= ANIM_MATERIAL_FLAG_EVT_COLOR;
        p->materialColor = (GXColor){0xFF, 0xFF, 0xFF, 0x90};
    } else if (p->materialFlag & ANIM_MATERIAL_FLAG_EVT_COLOR) {
        p->materialFlag &= ~ANIM_MATERIAL_FLAG_EVT_COLOR;
        p->materialColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    }
    portPoseLitLikeMario(w->pose1 - 1); /* (in a house with him: lit, not blended away) */
    for (xlu = 2; xlu >= 1; xlu--) {
        animPoseDrawMtx(w->pose1 - 1, m, xlu, 0.0f, 1.0f);
        if (w->pose.costume > 0) {
            /* (fitted to their pick when it stands in, else on Mario's own model) */
            portCostumeDrawOther(w->pose.costume, strncmp(w->model, "a_mario", 7) != 0 ? w->pose.chr : 0, w->pose1 - 1,
                                 m, xlu, 0.0f, 1.0f);
        }
    }
}

/* the walker shown on this map now: drawn this frame */
static int drawGhost(int i) {
    Walker* w = &H.w[i];
    char model[24], anim[32];
    const char* stand = NULL;
    Vec v;
    snprintf(model, sizeof(model), "%.*s", (int)sizeof(w->pose.model), w->pose.model);
    snprintf(anim, sizeof(anim), "%.*s", (int)sizeof(w->pose.anim), w->pose.anim);
    /* their pick, standing in for Mario's field model, when its own animation has a version of this one */
    if (w->pose.chr > 0 && !strncmp(model, "a_mario", 7)) {
        stand = portPlayAsGhostModel(w->pose.chr, anim);
    }
    if (stand != NULL && load(i, stand)) {
        const char* a = portPlayAsGhostAnim(w->pose.chr, anim, w->pose1 - 1);
        if (a != NULL && hasAnim(w->pose1 - 1, a)) {
            snprintf(anim, sizeof(anim), "%s", a);
        } else {
            stand = NULL;
        }
    } else {
        stand = NULL;
    }
    if (stand == NULL && !load(i, model)) {
        return 0;
    }
    if (strcmp(w->anim, anim) != 0 && anim[0] != '\0' && hasAnim(w->pose1 - 1, anim)) {
        animPoseSetAnim(w->pose1 - 1, anim, 1);
        snprintf(w->anim, sizeof(w->anim), "%s", anim);
    }
    if (w->shown != gp->retraceCount) {
        animPoseMain(w->pose1 - 1);
    }
    w->shown = gp->retraceCount;
    if (w->pose.costume > 0) {
        portCostumeWantOther(w->pose.costume);
    }
    v.x = w->x;
    v.y = w->y;
    v.z = w->z;
    dispEntry(CAMERA_3D, dispCalcZ(&v), 1, ghostDisp, (void*)(intptr_t)i);
    return 1;
}

/* ---- the hub ---- */
const char* portHubPlaceName(int place) {
    return place >= 0 && place < PORT_HUB_PLACES ? kPlaces[place] : "";
}

int portHubPlaceOfMap(const char* map) {
    if (map == NULL) {
        return -1;
    }
    if (!strncmp(map, "gor_", 4)) {
        return PORT_HUB_ROGUEPORT;
    }
    if (!strncmp(map, "tou_", 4)) {
        return PORT_HUB_GLITZVILLE;
    }
    if (!strcmp(map, "tik_t0")) { /* (the trophy room: trophy_room_aurora.c's map) */
        return PORT_HUB_TROPHY_ROOM;
    }
    return -1;
}

const char* portHubEmoteName(int emote) {
    return emote >= 0 && emote < PORT_HUB_EMOTES ? kEmotes[emote] : "";
}

void portHubPhraseOf(int i, int* phrase, int* word) {
    i = i < 0 ? 0 : i >= PORT_HUB_PHRASES ? PORT_HUB_PHRASES - 1 : i;
    *phrase = kPhrases[i][0];
    *word = kPhrases[i][1];
}

static void forgetWalkers(void) {
    int i;
    for (i = 0; i < PORT_HUB_WALKERS; i++) {
        letGo(i);
        memset(&H.w[i], 0, sizeof(H.w[i]));
        H.w[i].emote = H.w[i].phrase = -1;
    }
    H.rxLen = 0;
    H.sentAny = 0;
}

static int openShard(void) {
    char path[160], name[80];
    /* the name as this game's Online page has it ($TTYD_SYNC_NAME: tests, the headless build), percent-encoded:
       letters and digits as they are (the relay cleans it again) */
    const char* own = getenv("TTYD_SYNC_NAME");
    size_t i, n = 0;
#ifdef TTYD_BACKEND_AURORA
    if (own == NULL) {
        own = portOnlineMenuName();
    }
#endif
    for (i = 0; own != NULL && own[i] != '\0' && n + 4 < sizeof(name); i++) {
        const unsigned char c = (unsigned char)own[i];
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            name[n++] = (char)c;
        } else {
            n += (size_t)snprintf(name + n, sizeof(name) - n, "%%%02X", c);
        }
    }
    name[n] = '\0';
    snprintf(path, sizeof(path), "/hub/%s%d?hp=%d&name=%s", kPlaceIds[H.place], H.shard, PORT_HUB_PROTOCOL, name);
    forgetWalkers();
    H.joinStartMs = ssNetMs();
    printf("[hub] joining %s%d\n", kPlaceIds[H.place], H.shard);
    fflush(stdout);
    return pipeOpen(path);
}

/* A link that closed: tried again later (1 = a try waits, H.retryAtMs) or not (0: the caller stops the hub).
 * The relay's restart, deploy or cut (PORT_WS_RESTARTED) at once, as before; once the hub was joined, a link
 * lost on the way (a phone's Wi-Fi to mobile data, a router's restart, the relay away a moment) after 1, 2, 4, 8
 * and 15 s, as a race room's link (race_room_pc.c closed()), never the relay's refusals (full, closed for today,
 * refused) or a close of its own. The walkers go and come back with the hub's "here" lines. */
static int retryLater(const char* why) {
    static const unsigned kWaitMs[HUB_TRIES] = {1000, 2000, 4000, 8000, 15000};
    char e[160]; /* (a copy: why is the link's own error, which pipeClose below clears; the log said "closed ()") */
    snprintf(e, sizeof(e), "%s", why);
    const int restarted = !strcmp(e, PORT_WS_RESTARTED);
    const int lost = H.wasIn && (!strcmp(e, "The connection to the relay was lost.") ||
                                 !strcmp(e, "The relay couldn't be reached.") || !strcmp(e, "The relay didn't answer.") ||
                                 !strcmp(e, "The relay wasn't found (no internet?).") ||
                                 !strncmp(e, "The relay isn't answering right now", 35));
    unsigned wait;
    if ((!restarted && !lost) || H.reconnects >= HUB_TRIES) {
        return 0;
    }
    wait = restarted && H.reconnects == 0 ? 0 : kWaitMs[H.reconnects];
    H.reconnects++;
    pipeClose();
    forgetWalkers();
    H.state = PORT_HUB_JOINING;
    H.retryAtMs = ssNetMs() + wait + 1; /* (+1: never 0, "none waiting") */
    printf("[hub] the link to %s%d closed (%s): joining again in %u ms, try %d of %d\n", kPlaceIds[H.place], H.shard,
           e, wait, H.reconnects, HUB_TRIES);
    fflush(stdout);
    return 1;
}

int portHubJoin(int place, const char** why) {
    const char* test = getenv("TTYD_SYNC_TEST_RELAY");
    if (!portLabOn("hub")) {
        *why = "Hub lobbies are in Labs: switch them on there first.";
        return 0;
    }
    if (place < 0 || place >= PORT_HUB_PLACES) {
        *why = "That isn't a hub.";
        return 0;
    }
    if (portStateSyncOn()) {
        *why = "Leave the room first: you can't be in a room and a hub at once.";
        return 0;
    }
    if (portRaceState() == PORT_RACE_CONNECTING || portRaceState() == PORT_RACE_IN) {
        *why = "Leave the race room first: you can't be in a race room and a hub at once.";
        return 0;
    }
    if (H.state != PORT_HUB_OFF) {
        portHubLeave();
    }
    H.testRelay = test != NULL && *test != '\0';
    if (!H.testRelay && (portOnlineRelayAt(0) == NULL || portOnlineRelayAt(0)[0] == '\0')) {
        *why = "There's no relay in this build: hub lobbies need one.";
        return 0;
    }
    H.place = place;
    H.shard = 1;
    H.slot = -1;
    H.note[0] = '\0';
    H.reconnects = 0;
    H.wasIn = 0;
    H.retryAtMs = 0;
    if (!openShard()) {
        snprintf(H.note, sizeof(H.note), "%s", pipeError()[0] != '\0' ? pipeError() : "The relay couldn't be reached.");
        H.state = PORT_HUB_FAILED;
        *why = H.note;
        return 0;
    }
    H.state = PORT_HUB_JOINING;
    return 1;
}

void portHubLeave(void) {
    if (H.state == PORT_HUB_OFF) {
        return;
    }
    pipeClose();
    forgetWalkers();
    printf("[hub] left %s%d\n", H.place >= 0 ? kPlaceIds[H.place] : "?", H.shard);
    fflush(stdout);
    H.state = PORT_HUB_OFF;
    H.retryAtMs = 0;
    H.place = -1;
    H.slot = -1;
    H.selfBalloon = 0;
}

int portHubState(void) {
    return H.state;
}

int portHubPlace(void) {
    return H.state == PORT_HUB_OFF ? -1 : H.place;
}

const char* portHubNote(void) {
    return H.note;
}

int portHubWalkers(void) {
    int i, n = 0;
    if (H.state != PORT_HUB_IN) {
        return 0;
    }
    for (i = 0; i < PORT_HUB_WALKERS; i++) {
        n += H.w[i].here;
    }
    return n + 1;
}

static int onStreets(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && portHubPlaceOfMap(gp->currentMapName) == H.place;
}

int portHubOnStreets(void) {
    return H.state == PORT_HUB_IN && onStreets();
}

static int sameMap(const Walker* w) {
    return w->here && w->hasPose && !(w->pose.flags & HUB_AWAY) && gp != NULL &&
           !strncmp(w->pose.map, gp->currentMapName, sizeof(w->pose.map));
}

int portHubNearby(void) {
    int i, n = 0;
    if (!portHubOnStreets()) {
        return 0;
    }
    for (i = 0; i < PORT_HUB_WALKERS; i++) {
        n += sameMap(&H.w[i]);
    }
    return n;
}

static int saySoon(const char** why) {
    if (H.state != PORT_HUB_IN) {
        *why = "You're not in a hub.";
        return 1;
    }
    if (ssNetMs() - H.lastSayMs < SAY_GAP_MS && H.lastSayMs != 0) {
        *why = "A moment: one at a time.";
        return 1;
    }
    return 0;
}

int portHubEmote(int emote, const char** why) {
    HubEmote e;
    if (emote < 0 || emote >= PORT_HUB_EMOTES) {
        *why = "That isn't an emote.";
        return 0;
    }
    if (saySoon(why)) {
        return 0;
    }
    memset(&e, 0, sizeof(e));
    e.kind = HUB_EMOTE;
    e.emote = (uint8_t)emote;
    pipeSend(&e, sizeof(e));
    H.lastSayMs = ssNetMs();
    H.selfBalloon = BALLOON_FRAMES;
    H.selfEmote = emote;
    H.selfPhrase = -1;
    printf("[hub] sent emote %d (%s)\n", emote, kEmotes[emote]);
    fflush(stdout);
    return 1;
}

int portHubSay(int phrase, int word, const char** why) {
    HubSay s;
    if (phrase < 0 || phrase >= portNotePhraseCount() || word < 0 || word >= portNoteWordCount()) {
        *why = "That isn't a set phrase.";
        return 0;
    }
    if (saySoon(why)) {
        return 0;
    }
    memset(&s, 0, sizeof(s));
    s.kind = HUB_SAY;
    s.phrase = (uint16_t)phrase;
    s.word = (uint16_t)(portNotePhraseTakesWord(phrase) ? word : 0);
    pipeSend(&s, sizeof(s));
    H.lastSayMs = ssNetMs();
    H.selfBalloon = BALLOON_FRAMES;
    H.selfEmote = -1;
    H.selfPhrase = s.phrase;
    H.selfWord = s.word;
    printf("[hub] sent phrase %d word %d\n", s.phrase, s.word);
    fflush(stdout);
    return 1;
}

/* a walker's name as the relay sent it (percent-encoded), as the game's font shows it: ASCII only */
static void takeName(const char* in, char* out, size_t size) {
    size_t n = 0;
    while (*in != '\0' && n + 1 < size) {
        unsigned c = (unsigned char)*in++;
        if (c == '%' && in[0] != '\0' && in[1] != '\0') {
            char hex[3] = {in[0], in[1], '\0'};
            c = (unsigned)strtoul(hex, NULL, 16);
            in += 2;
        }
        if (c < 0x20 || c == '<' || c == '>' || c == '{' || c == '}' || c == '%' || c == '\\') {
            continue;
        }
        out[n++] = c < 0x7F ? (char)c : '?';
    }
    out[n] = '\0';
}

static void gotText(const char* t) {
    int slot;
    char name[96];
    if (sscanf(t, "hub %d %d", &slot, &H.max) == 2) {
        H.slot = slot;
        H.state = PORT_HUB_IN;
        H.wasIn = 1;
        H.inSinceMs = ssNetMs();
        printf("[hub] joined %s%d as walker %d (of %d)\n", kPlaceIds[H.place], H.shard, slot, H.max);
        fflush(stdout);
    } else if (sscanf(t, "here %d %95s", &slot, name) == 2 && slot >= 0 && slot < PORT_HUB_WALKERS &&
               slot != H.slot) {
        Walker* w = &H.w[slot];
        if (!w->here) {
            memset(w, 0, sizeof(*w));
            w->emote = w->phrase = -1;
        }
        w->here = 1;
        takeName(name, w->name, sizeof(w->name));
        printf("[hub] walker %d '%s' here\n", slot, w->name);
        fflush(stdout);
        H.sentAny = 0; /* (the newcomer gets this game's pose soon: the relay keeps the last one too) */
    } else if (sscanf(t, "left %d", &slot) == 1 && slot >= 0 && slot < PORT_HUB_WALKERS) {
        printf("[hub] walker %d '%s' left\n", slot, H.w[slot].name);
        fflush(stdout);
        letGo(slot);
        memset(&H.w[slot], 0, sizeof(H.w[slot]));
        H.w[slot].emote = H.w[slot].phrase = -1;
    }
}

/* the walkers' messages, [u8 length][u8 slot][message] each */
static void gotMessages(void) {
    size_t at = 0;
    while (H.rxLen - at >= 2) {
        const size_t n = H.rx[at];
        const int slot = H.rx[at + 1];
        const uint8_t* m = H.rx + at + 2;
        Walker* w;
        if (H.rxLen - at - 2 < n) {
            break;
        }
        at += 2 + n;
        if (slot >= PORT_HUB_WALKERS || slot == H.slot || n == 0) {
            continue;
        }
        w = &H.w[slot];
        w->here = 1;
        if (m[0] == HUB_POSE && n == sizeof(HubPose)) {
            HubPose p;
            memcpy(&p, m, sizeof(p));
            /* (another game's numbers: not drawn when they aren't numbers, or far off any map) */
            if (!isfinite(p.x) || !isfinite(p.y) || !isfinite(p.z) || !isfinite(p.dir) || fabsf(p.x) > 1e5f ||
                fabsf(p.y) > 1e5f || fabsf(p.z) > 1e5f || memchr(p.map, '\0', sizeof(p.map)) == NULL ||
                memchr(p.model, '\0', sizeof(p.model)) == NULL || memchr(p.anim, '\0', sizeof(p.anim)) == NULL) {
                continue;
            }
            if (!w->hasPose || strncmp(w->pose.map, p.map, sizeof(p.map)) != 0) {
                w->x = p.x; /* (a new map: there at once, not eased across it) */
                w->y = p.y;
                w->z = p.z;
            }
            w->pose = p;
            w->hasPose = 1;
        } else if (m[0] == HUB_EMOTE && n == sizeof(HubEmote) && m[1] < PORT_HUB_EMOTES) {
            w->emote = m[1];
            w->phrase = -1;
            w->balloonFrames = BALLOON_FRAMES;
            printf("[hub] walker %d says emote %d\n", slot, m[1]);
            fflush(stdout);
        } else if (m[0] == HUB_SAY && n == sizeof(HubSay)) {
            HubSay s;
            memcpy(&s, m, sizeof(s));
            if (s.phrase < portNotePhraseCount() && s.word < portNoteWordCount()) {
                w->phrase = s.phrase;
                w->word = s.word;
                w->emote = -1;
                w->balloonFrames = BALLOON_FRAMES;
                printf("[hub] walker %d says phrase %d word %d\n", slot, s.phrase, s.word);
                fflush(stdout);
            }
        }
    }
    memmove(H.rx, H.rx + at, H.rxLen - at);
    H.rxLen -= at;
}

/* this player's place and pose, when they changed (and now and then, so a quiet link stays open) */
static void sendPose(void) {
    HubPose p;
    MarioWork* mario = marioGetPtr();
    memset(&p, 0, sizeof(p));
    p.kind = HUB_POSE;
    if (onStreets() && mario != NULL) {
        const int c = portCostumeCurrent();
        const s32 pose = mario->paperAnimGroupId[marioAnimeId()];
        snprintf(p.map, sizeof(p.map), "%s", gp->currentMapName);
        p.x = mario->position.x;
        p.y = mario->position.y;
        p.z = mario->position.z;
        p.dir = mario->displayDirection;
        p.chr = (uint8_t)portPlayAs();
        p.costume = (uint8_t)(c > 0 && portCostumeUnlocked(c - 1) && portCostumeFits(c - 1) ? c : 0);
        if (pose >= 0) {
            snprintf(p.model, sizeof(p.model), "%s", animPoseGetAnimBaseDataPtr(pose)->fileName);
        }
        snprintf(p.anim, sizeof(p.anim), "%s", mario->animName != NULL ? mario->animName : "");
    } else {
        p.flags = HUB_AWAY;
    }
    if (H.sentAny && !memcmp(&p, &H.sent, sizeof(p)) && ssNetMs() - H.lastPoseMs < POSE_REFRESH) {
        return;
    }
    if (H.sentAny && ssNetMs() - H.lastPoseMs < POSE_EVERY) {
        return;
    }
    if (H.sentAny && (p.flags & HUB_AWAY) && (H.sent.flags & HUB_AWAY) && ssNetMs() - H.lastPoseMs < POSE_REFRESH) {
        return; /* (away and said so: nothing more until back) */
    }
    pipeSend(&p, sizeof(p));
    if (!H.sentAny || (p.flags & HUB_AWAY) != (H.sent.flags & HUB_AWAY)) {
        printf("[hub] %s\n", p.flags & HUB_AWAY ? "away from the hub's streets" : "on the hub's streets");
        fflush(stdout);
    }
    H.sent = p;
    H.sentAny = 1;
    H.lastPoseMs = ssNetMs();
}

/* tests: $TTYD_HUB_JOIN at the start (or at frame $TTYD_HUB_JOIN_AT), $TTYD_HUB_EMOTE_AT / $TTYD_HUB_SAY_AT at a
   frame */
static void testDrive(void) {
    static int sJoined, sEmoted, sSaid;
    const char* env;
    const char* joinAt = getenv("TTYD_HUB_JOIN_AT");
    unsigned at;
    int a, b;
    if (!sJoined && (env = getenv("TTYD_HUB_JOIN")) != NULL && *env && gp != NULL && seqGetSeq() == SEQ_GAME &&
        (joinAt == NULL || H.frame >= (unsigned)strtoul(joinAt, NULL, 10))) {
        const char* why = NULL;
        int place;
        sJoined = 1;
        for (place = 0; place < PORT_HUB_PLACES; place++) {
            if (!strcmp(env, kPlaceIds[place])) {
                break;
            }
        }
        if (!portHubJoin(place, &why)) {
            printf("[hub] test join refused: %s\n", why);
            fflush(stdout);
        }
    }
    /* (each at its frame, or once in the hub if that is later: the frames count from the start, and a slow link's
       join came after an early one, "not in a hub"; refused only when still out 1800 frames on) */
    if (!sEmoted && (env = getenv("TTYD_HUB_EMOTE_AT")) != NULL && sscanf(env, "%u:%d", &at, &a) == 2 &&
        H.frame >= at && (H.state == PORT_HUB_IN || H.frame >= at + 1800)) {
        const char* why = NULL;
        sEmoted = 1;
        if (!portHubEmote(a, &why)) {
            printf("[hub] test emote refused: %s\n", why);
        }
    }
    if (!sSaid && (env = getenv("TTYD_HUB_SAY_AT")) != NULL && sscanf(env, "%u:%d:%d", &at, &a, &b) == 3 &&
        H.frame >= at && (H.state == PORT_HUB_IN || H.frame >= at + 1800)) {
        const char* why = NULL;
        sSaid = 1;
        if (!portHubSay(a, b, &why)) {
            printf("[hub] test phrase refused: %s\n", why);
        }
    }
}

void portHubFrame(void) {
    char text[128];
    int i, st;
    H.frame++;
    portFriendsFrame();
    testDrive();
    if (H.state == PORT_HUB_OFF || H.state == PORT_HUB_FAILED) {
        return;
    }
    if (portStateSyncOn() || portRaceState() == PORT_RACE_CONNECTING || portRaceState() == PORT_RACE_IN) {
        /* (a room's session took the relay's link: the hub let go, its WebSocket left alone, the room's now; the
           stand-in's connection is the hub's own and closes) */
        if (H.testRelay) {
            pipeClose();
        }
        forgetWalkers();
        printf("[hub] left %s%d for a room\n", kPlaceIds[H.place], H.shard);
        fflush(stdout);
        snprintf(H.note, sizeof(H.note), "%s", "You left the hub for a room.");
        H.state = PORT_HUB_OFF;
        H.place = -1;
        H.slot = -1;
        H.selfBalloon = 0;
        return;
    }
    if (H.retryAtMs != 0) {
        /* (a lost link's next try, when its wait is over: openShard's failure comes back through the closed
           pipe below, as a try's own) */
        if (ssNetMs() < H.retryAtMs) {
            return;
        }
        H.retryAtMs = 0;
        if (!openShard() && !retryLater(pipeError()[0] != '\0' ? pipeError() : "The relay couldn't be reached.")) {
            snprintf(H.note, sizeof(H.note), "%s", pipeError()[0] != '\0' ? pipeError() : "The relay couldn't be reached.");
            printf("[hub] stopped: %s\n", H.note);
            fflush(stdout);
            pipeClose();
            H.state = PORT_HUB_FAILED;
        }
        return;
    }
    if (H.state == PORT_HUB_IN && H.reconnects > 0 && ssNetMs() - H.inSinceMs > HUB_STEADY_MS) {
        H.reconnects = 0; /* (in a while again: a later loss gets every try anew) */
    }
    st = pipeState();
    while (pipeText(text, sizeof(text))) {
        gotText(text);
    }
    if (st == PORT_WS_CLOSED || st == PORT_WS_IDLE ||
        (H.state == PORT_HUB_JOINING && ssNetMs() - H.joinStartMs > 15000)) {
        const char* e = st == PORT_WS_CLOSED ? pipeError() : "The relay didn't answer.";
        if (strstr(e, "second player") != NULL && H.state == PORT_HUB_JOINING && H.shard < SHARDS) {
            /* (the relay's "full" for a hub: the next shard) */
            printf("[hub] %s%d is full: trying %s%d\n", kPlaceIds[H.place], H.shard, kPlaceIds[H.place], H.shard + 1);
            fflush(stdout);
            H.shard++;
            if (openShard()) {
                return;
            }
        }
        if (retryLater(e)) {
            return;
        }
        snprintf(H.note, sizeof(H.note), "%s",
                 strstr(e, "second player") != NULL ? "Every Rogueport, Glitzville and trophy room hub is full: try again later."
                 : strstr(e, "full for today") != NULL ? "The hub lobbies are closed for today: they open again at midnight UTC. Rooms with friends still work."
                 : e[0] != '\0'                        ? e
                                                       : "The connection to the relay was lost.");
        printf("[hub] stopped: %s\n", H.note);
        fflush(stdout);
        pipeClose();
        forgetWalkers();
        H.state = PORT_HUB_FAILED;
        return;
    }
    if (H.state != PORT_HUB_IN) {
        return;
    }
    pipeRead();
    gotMessages();
    sendPose();
    portHubBalloonsFrame();
    if (H.selfBalloon > 0) {
        H.selfBalloon--;
    }
    for (i = 0; i < PORT_HUB_WALKERS; i++) {
        Walker* w = &H.w[i];
        if (w->balloonFrames > 0) {
            w->balloonFrames--;
        }
        if (!sameMap(w) || !onStreets()) {
            if (w->pose1 != 0) {
                letGo(i);
            }
            continue;
        }
        /* eased toward the pose that came (four a second): a third of the way each frame */
        w->x += (w->pose.x - w->x) * 0.33f;
        w->y += (w->pose.y - w->y) * 0.33f;
        w->z += (w->pose.z - w->z) * 0.33f;
        if (drawGhost(i) && H.frame % 300 == 0) {
            printf("[hub] walker %d '%s' drawn on %s at (%.0f, %.0f, %.0f) %s/%s\n", i, w->name, gp->currentMapName,
                   w->x, w->y, w->z, w->model, w->anim);
            fflush(stdout);
        }
    }
}

int portHubShownCount(void) {
    return PORT_HUB_WALKERS + 1;
}

int portHubShownGet(int i, PortHubShown* out) {
    memset(out, 0, sizeof(*out));
    out->emote = out->phrase = -1;
    if (!portHubOnStreets() || i < 0 || i > PORT_HUB_WALKERS) {
        return 0;
    }
    if (i == PORT_HUB_WALKERS) {
        /* this player's own balloon, over Mario (no name) */
        MarioWork* mario = marioGetPtr();
        if (mario == NULL || H.selfBalloon <= 0) {
            return 0;
        }
        out->x = mario->position.x;
        out->y = mario->position.y;
        out->z = mario->position.z;
        out->balloonFrames = H.selfBalloon;
        out->emote = H.selfEmote;
        out->phrase = H.selfPhrase;
        out->word = H.selfWord;
        return 1;
    }
    if (!sameMap(&H.w[i])) {
        return 0;
    }
    out->x = H.w[i].x;
    out->y = H.w[i].y;
    out->z = H.w[i].z;
    if (portStreamerMode()) {
        out->name[0] = '\0'; /* (streamer mode: no names on screen) */
    } else {
        snprintf(out->name, sizeof(out->name), "%s", H.w[i].name);
    }
    out->balloonFrames = H.w[i].balloonFrames;
    out->emote = H.w[i].emote;
    out->phrase = H.w[i].phrase;
    out->word = H.w[i].word;
    return 1;
}
