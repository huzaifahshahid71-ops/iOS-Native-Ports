/* Instant replay of a stylish turn: the game's side (port/include/port/turn_replay.h).
 *
 * Each turn's start is kept whole (the save states' memory and the rest, savestate.h's PortSnap*) in one of
 * two page sets kept through the battle: the memory in 4 KiB pages, an all-zero page not kept at all, and a page
 * the same as the other set's (or the set's own last turn's) shared, not copied again. So the first turn of a
 * battle copies the game's memory that isn't zero, and each turn after it only the pages it changed: a look over
 * the memory (tens of milliseconds, once an action is chosen), no packing. The resume state below shares the
 * same way. The pads of every read since are recorded, all four
 * controllers as the game got them (after co-op's, replays' and the input script's). The turn ends when the
 * command menu opens again (battle_seq_command.c's BattleCommandInit) or the battle's end begins; its score
 * decides the offer. The offer stays its 2 seconds while the next turn goes on (an action picked at once doesn't
 * take it away): that turn is recorded into the other buffer meanwhile.
 *
 * The replay: the game now kept (the resume state, a third buffer, only while it plays), the turn's start put back,
 * and the next reads given the recorded pads, as a replay file plays (the same state and the same input play out
 * the same); the player's own pads only skip (B) and save (Y). Its last read played, the resume state is put back:
 * what the replay did is gone, whatever it did, and the turn under way when it was taken goes on being recorded
 * (the game is exactly where it was). The camera turns round the stage while it plays (view_pc.c, draw only).
 *
 * A saved turn: its start packed (the save states' codec) with its pads, a few at once, for this run. Watched
 * again: the game kept, the start unpacked and put back, the pads played, the game put back. */
#include "port/turn_replay.h"
#include "port/savestate.h"

#include <dolphin/pad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(TTYD_SAVE_STATES)
#include <SDL3/SDL.h>
#include <dolphin/vi.h>
#include <time.h>
#include "battle/battle.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"
#include "port/labs.h"
#include "port/lua_mods.h"
#include "port/mem_guard.h"
#include "port/online.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/rewind.h"
#include "port/snapheap.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/view.h"

#define MAX_REGIONS 512
#define MAX_FRAMES (60 * 45) /* a turn longer than this (a long enemy phase) isn't offered */
#define MIN_FRAMES 20
#define OFFER_FRAMES 130     /* the offer's time: about 2 seconds */
#define DEFAULT_MIN 6
#define PADS PAD_MAX_CONTROLLERS
#define PACK_CHUNK (1u << 20) /* (a whole number of pages) */
#define PAGE 4096u

/* a page of a state, shared by the states that hold the same (counted); never written once made */
typedef struct Page {
    unsigned refs;
    uint8_t data[PAGE];
} Page;

/* a state: the game's memory (its regions one after another) in pages, NULL for an all-zero one */
typedef struct Snap {
    Page** pages;
    size_t count; /* pages */
    size_t size;  /* bytes */
    PortSnapMeta meta;
} Snap;

/* a turn: its start, its reads, what it did */
typedef struct Turn {
    Snap start;
    PADStatus* pads; /* PADS a read */
    unsigned frames, cap;
    int stylish, superguards, damage, defeats, won, score;
    unsigned long long endDigest; /* (the tests' log) */
} Turn;

typedef struct Saved {
    int used;
    uint8_t* packed; /* per chunk: u32 raw size, u32 packed size (0: raw), bytes */
    size_t packedSize, rawSize;
    PortSnapMeta meta;
    PADStatus* pads;
    unsigned frames;
    char info[128];
} Saved;

static Turn sTurns[2];
static int sRec = -1;   /* the turn being recorded, or -1 */
static int sOffer = -1; /* the turn offered, or -1 */
static int sPlay = -1;  /* the turn playing back, or -1 */
static Snap sResume;    /* the game the replay returns to */
static unsigned sAt;    /* playback: reads played */
static int sOfferLeft;
static int sWatching = -1; /* the saved turn being watched, or -1 */
static int sSavedThis;     /* the turn playing back is saved (or one saved being watched) */
static int sLastMenu;      /* the command menu was open at the last frame's end */
static volatile int sMenuOpened, sCommandMade; /* this frame (battle_seq*.c), latched to its end */
static volatile int sTake, sSkip, sSave;
static int sWatchAsk = -1;
static int sWantBegin;
static u16 sLastButtons;
static Saved sSaved[PORT_TURN_REPLAY_SAVED];
static int sLog = -1, sMin = DEFAULT_MIN, sAuto; /* sAuto: 0 none, 1 taken by the code, 2 by the pad, 3 a click,
                                                    4 a tap (portTurnReplayAutoClick) */
static int sAutoDone;
static unsigned sShotNext;
static unsigned long long sDigestBefore;
static int sAfterReplay;
static int sLastTaken = -1; /* the turn buffer taken last (the nearest to the game now), or -1 */
static size_t sPageBytes;   /* pages held, every state's together (the log) */

static int logging(void) {
    if (sLog < 0) {
        const char* v = getenv("TTYD_TURN_REPLAY_LOG");
        const char* m = getenv("TTYD_TURN_REPLAY_MIN");
        const char* a = getenv("TTYD_TURN_REPLAY_AUTO");
        sLog = v != NULL && v[0] != '\0' && v[0] != '0';
        sMin = m != NULL && m[0] != '\0' ? atoi(m) : DEFAULT_MIN;
        sAuto = a == NULL || a[0] == '\0' || a[0] == '0' ? 0
                : strcmp(a, "pad") == 0                  ? 2
                : strcmp(a, "click") == 0                ? 3
                : strcmp(a, "tap") == 0                  ? 4
                                                         : 1;
        if (sAuto) {
            sLog = 1;
        }
    }
    return sLog;
}

/* --- states --- */

static int allZero(const uint8_t* p, size_t n) {
    size_t i = 0;
    while (i + 64 <= n) {
        uint64_t w[8], acc;
        memcpy(w, p + i, sizeof(w));
        acc = w[0] | w[1] | w[2] | w[3] | w[4] | w[5] | w[6] | w[7];
        if (acc != 0) {
            return 0;
        }
        i += 64;
    }
    for (; i < n; i++) {
        if (p[i] != 0) {
            return 0;
        }
    }
    return 1;
}

static void pageRelease(Page* p) {
    if (p != NULL && --p->refs == 0) {
        free(p);
        sPageBytes -= sizeof(Page);
    }
}

/* a state's pages made from the memory fed in, in order; ref's page at the same place shared when the same */
typedef struct Builder {
    Page** out;
    size_t n, cap;
    const Snap* ref;
    size_t fill, fresh; /* tmp's bytes; pages copied anew */
    int failed;
    uint8_t tmp[PAGE];  /* a page across two regions */
} Builder;

static void buildPage(Builder* b, const uint8_t* src, size_t len) {
    Page* old = b->ref != NULL && b->n < b->ref->count ? b->ref->pages[b->n] : NULL;
    Page* p;
    if (b->failed) {
        return;
    }
    if (b->n >= b->cap) {
        const size_t cap = b->cap == 0 ? (size_t)1 << 15 : b->cap * 2;
        Page** grown = (Page**)realloc(b->out, sizeof(Page*) * cap);
        if (grown == NULL) {
            b->failed = 1;
            return;
        }
        b->out = grown;
        b->cap = cap;
    }
    if (old != NULL && memcmp(old->data, src, len) == 0) {
        p = old;
        p->refs++;
    } else if (allZero(src, len)) {
        p = NULL;
    } else {
        p = (Page*)malloc(sizeof(Page));
        if (p == NULL) {
            b->failed = 1;
            return;
        }
        p->refs = 1;
        memcpy(p->data, src, len);
        memset(p->data + len, 0, PAGE - len);
        sPageBytes += sizeof(Page);
        b->fresh++;
    }
    b->out[b->n++] = p;
}

static void buildFeed(Builder* b, const uint8_t* p, size_t r) {
    while (r > 0 && !b->failed) {
        size_t k;
        if (b->fill == 0 && r >= PAGE) {
            buildPage(b, p, PAGE);
            p += PAGE;
            r -= PAGE;
            continue;
        }
        k = PAGE - b->fill < r ? PAGE - b->fill : r;
        memcpy(b->tmp + b->fill, p, k);
        b->fill += k;
        p += k;
        r -= k;
        if (b->fill == PAGE) {
            buildPage(b, b->tmp, PAGE);
            b->fill = 0;
        }
    }
}

static void snapRelease(Snap* s) {
    size_t i;
    for (i = 0; i < s->count; i++) {
        pageRelease(s->pages[i]);
    }
    free(s->pages);
    s->pages = NULL;
    s->count = s->size = 0;
}

/* the pages built become s's (its old ones let go: those kept were counted again); 0: out of memory, s as it was */
static int buildEnd(Builder* b, Snap* s, size_t size) {
    size_t i;
    if (b->fill > 0) {
        buildPage(b, b->tmp, b->fill);
        b->fill = 0;
    }
    if (b->failed) {
        for (i = 0; i < b->n; i++) {
            pageRelease(b->out[i]);
        }
        free(b->out);
        return 0;
    }
    snapRelease(s);
    s->pages = b->out;
    s->count = b->n;
    s->size = size;
    return 1;
}

static void buildInit(Builder* b, const Snap* ref) {
    b->out = NULL;
    b->n = b->cap = b->fill = b->fresh = 0;
    b->failed = 0;
    b->ref = ref != NULL && ref->count > 0 ? ref : NULL;
}

/* s's bytes from off on into dst */
static void snapCopyOut(const Snap* s, uint8_t* dst, size_t len, size_t* off) {
    while (len > 0) {
        const size_t i = *off / PAGE, at = *off % PAGE;
        const size_t k = PAGE - at < len ? PAGE - at : len;
        const Page* p = s->pages[i];
        if (p != NULL) {
            memcpy(dst, p->data + at, k);
        } else {
            memset(dst, 0, k);
        }
        dst += k;
        len -= k;
        *off += k;
    }
}

/* the game now into s, sharing ref's pages (ref may be s itself: its last state); fresh: pages copied anew */
static int snapTake(Snap* s, const Snap* ref, size_t* fresh) {
    PortSnapRegion r[MAX_REGIONS];
    Builder b;
    void* heap;
    size_t heapSize, total = 0;
    int n, i;
    portSnapHeapExtent(&heap, &heapSize);
    n = portSnapRegions(r, MAX_REGIONS, heapSize);
    buildInit(&b, ref);
    for (i = 0; i < n; i++) {
        total += r[i].size;
        buildFeed(&b, (const uint8_t*)r[i].addr, r[i].size);
    }
    if (fresh != NULL) {
        *fresh = b.fresh;
    }
    if (!buildEnd(&b, s, total)) {
        return 0;
    }
    return portSnapMetaTake(&s->meta);
}

static int snapPut(const Snap* s) {
    PortSnapRegion r[MAX_REGIONS];
    size_t total = 0, off = 0;
    int n, i;
    if (s->count == 0 || !portSnapHeapCommit(s->meta.heapTop)) {
        return 0;
    }
    n = portSnapRegions(r, MAX_REGIONS, s->meta.heapTop);
    for (i = 0; i < n; i++) {
        total += r[i].size;
    }
    if (total != s->size) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        snapCopyOut(s, (uint8_t*)r[i].addr, r[i].size, &off);
    }
    portSnapMetaPut(&s->meta);
    portLuaSnapPut(s->meta.lua, PORT_LUA_STATE_SLOT);
    return 1;
}

static void snapFree(Snap* s) {
    snapRelease(s);
    memset(s, 0, sizeof(*s));
}

/* --- where it works --- */

static int labOn(void) {
    static Uint64 sLooked;
    static int sOn, sLowSaid;
    const Uint64 now = SDL_GetTicks();
    if (sLooked == 0 || now - sLooked > 500) { /* (looked at twice a second) */
        sLooked = now;
        sOn = portLabOn("stylish_replay");
        /* off on a device short of memory (its Labs row says so: gameplus.cpp's portSettingWhyLocked) */
        if (sOn && portMemGuardLow()) {
            sOn = 0;
            if (!sLowSaid && logging()) {
                sLowSaid = 1;
                printf("[turnreplay] off: this device is low on memory\n");
                fflush(stdout);
            }
        }
    }
    return sOn;
}

static int allowedHere(void) {
    const char* why;
    return labOn() && portSaveStateSupported() && !portReplayActive() && !portStateSyncOn() &&
           !portStateSyncSharedBattle() && !portStateSyncHostWorld() && !portRewindActive() &&
           portSnapAllowed(0, &why);
}

/* a state taken or put back now: the disc thread not mid-read (its place in the read isn't in the state) */
static int quiet(void) {
    return !portSnapDiscBusy();
}

static int inBattle(void) {
    return seqGetSeq() == SEQ_BATTLE && _battleWorkPointer != NULL;
}

static int menuOpen(void) {
    return inBattle() && (_battleWorkPointer->flags & BATTLE_FLAG_COMMAND_INPUT) != 0;
}

static int battleEnding(void) {
    return inBattle() && BattleGetSeq(_battleWorkPointer, SEQ_UNKNOWN) >= 3;
}

static void dropTurn(int* which, const char* why) {
    if (*which >= 0 && logging()) {
        printf("[turnreplay] turn %s: %s (%u reads)\n", which == &sOffer ? "offer dropped" : "dropped", why,
               sTurns[*which].frames);
        fflush(stdout);
    }
    *which = -1;
}

/* --- the turn --- */

void portTurnReplayNote(int what, int amount) {
    Turn* t;
    if (sRec < 0 || sPlay >= 0) {
        return;
    }
    t = &sTurns[sRec];
    switch (what) {
    case PORT_TURN_STYLISH:
        t->stylish++;
        break;
    case PORT_TURN_SUPERGUARD:
        t->superguards++;
        break;
    case PORT_TURN_DAMAGE:
        t->damage += amount;
        break;
    case PORT_TURN_DEFEAT:
        t->defeats++;
        break;
    default:
        break;
    }
}

void portTurnReplayMenu(int opened) {
    if (opened) {
        sMenuOpened = 1;
    } else {
        sCommandMade = 1;
    }
}

static void begin(void) {
    const Uint64 t0 = SDL_GetTicksNS();
    /* the buffer the offer doesn't hold, sharing the offer's pages; with no offer, the last one taken again (its
       unchanged pages kept), the other let go */
    const int b = sOffer >= 0 ? 1 - sOffer : sLastTaken >= 0 ? sLastTaken : 0;
    const Snap* ref = sOffer >= 0 ? &sTurns[sOffer].start : &sTurns[b].start;
    Turn* t = &sTurns[b];
    size_t fresh = 0;
    int ok;
    if (sOffer < 0) {
        snapFree(&sTurns[1 - b].start);
    }
    portSnapQuiesce(0);
    ok = snapTake(&t->start, ref, &fresh);
    portSnapResume(0);
    if (!ok) {
        if (logging()) {
            printf("[turnreplay] turn start not kept (memory)\n");
            fflush(stdout);
        }
        return;
    }
    sRec = b;
    sLastTaken = b;
    t->frames = 0;
    t->stylish = t->superguards = t->damage = t->defeats = t->won = t->score = 0;
    if (logging()) {
        printf("[turnreplay] turn begins at retrace %u: kept %zu MiB (%zu MiB new, %zu MiB held in all) in %.1f ms%s\n",
               (unsigned)VIGetRetraceCount(), t->start.size >> 20, (fresh * PAGE) >> 20, sPageBytes >> 20,
               (double)(SDL_GetTicksNS() - t0) / 1e6,
               sAfterReplay ? " (the battle plays on after a replay)" : "");
        fflush(stdout);
    }
    sAfterReplay = 0;
}

static void judge(void) {
    Turn* t = &sTurns[sRec];
    t->won = battleEnding() && !(_battleWorkPointer->flags & BATTLE_FLAG_ESCAPED);
    t->score = 2 * t->stylish + 3 * t->superguards + t->defeats + t->damage / 4 + (t->won ? 2 : 0);
    t->endDigest = logging() ? portOnlineFingerprint() : 0;
    if (logging()) {
        printf("[turnreplay] turn ends: %u reads, stylish %d, superguards %d, damage %d, defeated %d, won %d: "
               "score %d (offered at %d)\n",
               t->frames, t->stylish, t->superguards, t->damage, t->defeats, t->won, t->score, sMin);
        fflush(stdout);
    }
    if (t->score < sMin || t->frames < MIN_FRAMES) {
        dropTurn(&sRec, "not offered");
        return;
    }
    sOffer = sRec; /* (an older offer's buffer is the one the next turn takes) */
    sRec = -1;
    sOfferLeft = OFFER_FRAMES;
    sTake = 0;
    if (logging()) {
        printf("[turnreplay] offer: score %d\n", t->score);
        fflush(stdout);
    }
    if (sAuto == 1 && !sAutoDone) {
        portShotRequest("turnreplay_offer"); /* (taken at once: its shot now; the pad's test takes it a moment in) */
    }
}

/* the game kept now, a start put back: playback from the next read */
static int startPlayback(int which, const char* what) {
    /* the resume state shares the pages of the state nearest the game now: the turn being recorded, else the
       last one taken, else the one about to play */
    const int nearest = sRec >= 0                                                ? sRec
                        : sLastTaken >= 0 && sTurns[sLastTaken].start.count > 0 ? sLastTaken
                                                                                : which;
    unsigned long long before;
    size_t fresh = 0;
    int ok;
    portSnapQuiesce(1);
    before = portOnlineFingerprint();
    ok = snapTake(&sResume, &sTurns[nearest].start, &fresh);
    if (ok) {
        ok = snapPut(&sTurns[which].start);
        if (!ok) {
            snapPut(&sResume); /* (nothing changed but the heap's commit) */
        }
    }
    portSnapResume(1);
    if (!ok) {
        portSaveStateNotice(portTr("Turn replay: not enough memory."));
        return 0;
    }
    sDigestBefore = before;
    if (logging()) {
        printf("[turnreplay] %s: digest before %016llx (%u reads; resume state %zu MiB new, %zu MiB held in all)\n",
               what, before, sTurns[which].frames, (fresh * PAGE) >> 20, sPageBytes >> 20);
        fflush(stdout);
    }
    sPlay = which;
    sAt = 0;
    sSkip = sSave = 0;
    sShotNext = 0;
    return 1;
}

static void endPlayback(const char* why) {
    const Turn* t = &sTurns[sPlay];
    unsigned long long after, played = 0;
    int ok;
    portViewReplaySet(0, 0.0f, 0.0f, 1.0f);
    portSnapQuiesce(1);
    if (logging() && sWatching < 0 && sAt >= t->frames) {
        played = portOnlineFingerprint(); /* (the replay's last frame: the turn's own, when it played out alike) */
    }
    ok = snapPut(&sResume);
    after = portOnlineFingerprint();
    portSnapResume(1);
    if (logging()) {
        printf("[turnreplay] replay ends (%s) after %u reads: back %s, digest before %016llx after %016llx: %s\n",
               why, sAt, ok ? "as it was" : "FAILED", sDigestBefore, after,
               ok && after == sDigestBefore ? "same" : "DIFFERENT");
        if (played != 0) {
            printf("[turnreplay] the replay played out %s the turn (its end %016llx, the turn's %016llx)\n",
                   played == t->endDigest ? "as" : "unlike", played, t->endDigest);
        }
        fflush(stdout);
    }
    if (sAuto && sAutoDone == 1) {
        sAutoDone = 2;
        portShotRequestIn("turnreplay_after", 2);
    }
    if (sWatching >= 0 && sPlay == sRec) {
        sRec = -1; /* (a saved turn was unpacked over the turn being recorded: begun again below) */
    }
    sPlay = -1;
    sWatching = -1;
    sAfterReplay = 1;
    sLastMenu = menuOpen();
    snapFree(&sResume); /* (only while one plays) */
}

/* --- saving --- */

static void savedFree(Saved* s) {
    free(s->packed);
    free(s->pads);
    memset(s, 0, sizeof(*s));
}

static void saveTurn(void) {
    const Turn* t = &sTurns[sPlay];
    Saved* s;
    uint8_t* chunk;
    size_t cap, used = 0, off, at = 0;
    int slot = 0;
    time_t now;
    struct tm tm;
    char when[16];
    if (sSavedThis || sWatching >= 0) {
        return;
    }
    if (sSaved[PORT_TURN_REPLAY_SAVED - 1].used) {
        /* full: the oldest goes, the rest move up */
        savedFree(&sSaved[0]);
        memmove(&sSaved[0], &sSaved[1], sizeof(Saved) * (PORT_TURN_REPLAY_SAVED - 1));
        memset(&sSaved[PORT_TURN_REPLAY_SAVED - 1], 0, sizeof(Saved));
    }
    while (slot < PORT_TURN_REPLAY_SAVED - 1 && sSaved[slot].used) {
        slot++; /* (the newest last) */
    }
    s = &sSaved[slot];
    cap = t->start.size / 8 + (16u << 20); /* (grown as it fills: most of a state is zero runs and repeats) */
    s->packed = (uint8_t*)malloc(cap);
    s->pads = (PADStatus*)malloc(sizeof(PADStatus) * PADS * (t->frames > 0 ? t->frames : 1));
    chunk = (uint8_t*)malloc(PACK_CHUNK); /* (the pages a chunk at a time, for the codec) */
    if (s->packed == NULL || s->pads == NULL || chunk == NULL) {
        free(chunk);
        savedFree(s);
        portSaveStateNotice(portTr("Turn replay: not enough memory to keep it."));
        return;
    }
    for (off = 0; off < t->start.size; off += PACK_CHUNK) {
        const size_t len = t->start.size - off < PACK_CHUNK ? t->start.size - off : PACK_CHUNK;
        uint32_t hdr[2];
        size_t packed;
        if (used + 8 + len > cap) {
            uint8_t* b = (uint8_t*)realloc(s->packed, cap + (64u << 20));
            if (b == NULL) {
                free(chunk);
                savedFree(s);
                portSaveStateNotice(portTr("Turn replay: not enough memory to keep it."));
                return;
            }
            s->packed = b;
            cap += 64u << 20;
        }
        snapCopyOut(&t->start, chunk, len, &at);
        packed = portSnapPack(s->packed + used + 8, len, chunk, len);
        if (packed == 0 || packed >= len) {
            memcpy(s->packed + used + 8, chunk, len);
            packed = 0;
        }
        hdr[0] = (uint32_t)len;
        hdr[1] = (uint32_t)packed;
        memcpy(s->packed + used, hdr, 8);
        used += 8 + (packed != 0 ? packed : len);
    }
    free(chunk);
    {
        uint8_t* b = (uint8_t*)realloc(s->packed, used);
        if (b != NULL) {
            s->packed = b;
        }
    }
    s->packedSize = used;
    s->rawSize = t->start.size;
    s->meta = t->start.meta;
    memcpy(s->pads, t->pads, sizeof(PADStatus) * PADS * t->frames);
    s->frames = t->frames;
    now = time(NULL);
#if defined(_WIN32)
    localtime_s(&tm, &now);
#else
    localtime_r(&now, &tm);
#endif
    strftime(when, sizeof(when), "%H:%M", &tm);
    {
        char what[64] = "";
        size_t at = 0;
        if (t->stylish > 0) {
            at += (size_t)snprintf(what + at, sizeof(what) - at, "Stylish x%d, ", t->stylish);
        }
        if (t->superguards > 0 && at < sizeof(what)) {
            at += (size_t)snprintf(what + at, sizeof(what) - at, "Superguard x%d, ", t->superguards);
        }
        if (at < sizeof(what)) {
            snprintf(what + at, sizeof(what) - at, "%d damage", t->damage);
        }
        snprintf(s->info, sizeof(s->info), "%s  %s  %.16s  (%.1f s)", when, what,
                 gp != NULL ? gp->currentMapName : "?", (double)t->frames / 60.0);
    }
    s->used = 1;
    sSavedThis = 1;
    portSaveStateNotice(portTr("Turn replay saved: Settings, Tools, Practice states."));
    if (logging()) {
        printf("[turnreplay] saved as turn replay %d: %zu MiB packed, %u reads\n", slot + 1, used >> 20, t->frames);
        fflush(stdout);
    }
}

/* a saved turn into a turn buffer (the one the offer doesn't hold: the offer, if any, is dropped first), sharing
   ref's pages where they are the same */
static int unpackSaved(const Saved* s, Turn* t, const Snap* ref) {
    size_t off = 0;
    const uint8_t* p = s->packed;
    uint8_t* chunk;
    Builder b;
    if (s->frames > t->cap) {
        PADStatus* grown = (PADStatus*)realloc(t->pads, sizeof(PADStatus) * PADS * s->frames);
        if (grown == NULL) {
            return 0;
        }
        t->pads = grown;
        t->cap = s->frames;
    }
    chunk = (uint8_t*)malloc(PACK_CHUNK);
    if (chunk == NULL) {
        return 0;
    }
    buildInit(&b, ref);
    while (off < s->rawSize) {
        uint32_t hdr[2];
        memcpy(hdr, p, 8);
        p += 8;
        if (hdr[1] == 0) {
            buildFeed(&b, p, hdr[0]);
            p += hdr[0];
        } else {
            portSnapUnpack(chunk, hdr[0], p, hdr[1]);
            buildFeed(&b, chunk, hdr[0]);
            p += hdr[1];
        }
        off += hdr[0];
    }
    free(chunk);
    if (!buildEnd(&b, &t->start, s->rawSize)) {
        return 0;
    }
    t->start.meta = s->meta;
    memcpy(t->pads, s->pads, sizeof(PADStatus) * PADS * s->frames);
    t->frames = s->frames;
    return 1;
}

/* --- the pads --- */

static u16 newly(u16 now, u16 bit) {
    return (now & bit) && !(sLastButtons & bit);
}

void portTurnReplayPad(PADStatus* pads) {
    u16 own = pads[0].err == PAD_ERR_NONE ? pads[0].button : 0;
    logging();
    if (sAuto == 2 && sAutoDone < 2) {
        /* the test's presses, as a player's controller 1 would make them: Z a moment into the offer, Y halfway
           through the replay */
        if (sPlay < 0 && sOffer >= 0 && !sAutoDone && sOfferLeft <= OFFER_FRAMES - 30) {
            own |= PAD_TRIGGER_Z;
        }
        if (sPlay >= 0 && sAutoDone == 1 && sAt >= sTurns[sPlay].frames / 2 && !sSavedThis) {
            own |= PAD_BUTTON_Y;
        }
    }
    if (sPlay >= 0) {
        const Turn* t = &sTurns[sPlay];
        if (newly(own, PAD_BUTTON_B)) {
            sSkip = 1;
        }
        if (newly(own, PAD_BUTTON_Y)) {
            sSave = 1;
        }
        if (sAuto == 1 && sAutoDone == 1 && sAt == t->frames / 2) {
            sSave = 1; /* (the test saves it halfway) */
        }
        if (sAt < t->frames) {
            memcpy(pads, &t->pads[sAt * PADS], sizeof(PADStatus) * PADS);
            sAt++;
        } else {
            int i;
            for (i = 0; i < PADS; i++) {
                /* (played out, the game waiting on a disc read to be put back: nothing pressed meanwhile) */
                const s8 err = pads[i].err;
                memset(&pads[i], 0, sizeof(pads[i]));
                pads[i].err = err;
            }
        }
        if (sAuto && sAutoDone == 1 && sAt >= sShotNext && sAt < t->frames) {
            char name[32];
            snprintf(name, sizeof(name), "turnreplay_play_%02u", sShotNext / 30);
            portShotRequest(name);
            sShotNext += 30;
        }
        sLastButtons = own;
        return;
    }
    if (sOffer >= 0) {
        /* the game's Z takes it; the game doesn't see the Z while the offer is up */
        if (newly(own, PAD_TRIGGER_Z)) {
            sTake = 1;
        }
        if (sAuto == 1 && !sAutoDone) {
            sTake = 1; /* (the test's: taken at once) */
        }
        pads[0].button &= (u16)~PAD_TRIGGER_Z;
        if (sAuto >= 2 && !sAutoDone && sOfferLeft == OFFER_FRAMES - 15) {
            portShotRequest("turnreplay_offer"); /* (a moment in: the prompt drawn and opened) */
        }
        if (--sOfferLeft <= 0 && !sTake) {
            dropTurn(&sOffer, "not taken");
        }
    }
    if (sRec >= 0) {
        Turn* t = &sTurns[sRec];
        if (t->frames >= MAX_FRAMES) {
            dropTurn(&sRec, "too long");
        } else {
            if (t->frames >= t->cap) {
                const unsigned cap = t->cap == 0 ? 600 : t->cap * 2;
                PADStatus* b = (PADStatus*)realloc(t->pads, sizeof(PADStatus) * PADS * cap);
                if (b == NULL) {
                    dropTurn(&sRec, "no memory");
                    sLastButtons = own;
                    return;
                }
                t->pads = b;
                t->cap = cap;
            }
            memcpy(&t->pads[t->frames * PADS], pads, sizeof(PADStatus) * PADS);
            t->frames++;
        }
    }
    sLastButtons = own;
}

/* --- between frames --- */

static void freeAll(void) {
    int i;
    for (i = 0; i < 2; i++) {
        snapFree(&sTurns[i].start); /* (the pads, small, are kept) */
    }
    sLastTaken = -1;
}

void portTurnReplayFrame(void) {
    const int menu = menuOpen();
    const int opened = sMenuOpened || (menu && !sLastMenu);
    const int chose = sCommandMade || (sLastMenu && !menu);
    sMenuOpened = sCommandMade = 0;
    logging();
    if (sPlay >= 0) {
        const float t = sTurns[sPlay].frames > 0 ? (float)sAt / (float)sTurns[sPlay].frames : 1.0f;
        /* round the stage from the left to a little right of the game's own, a little higher and nearer */
        portViewReplaySet(1, -0.55f + 0.75f * t, 0.22f, 0.82f);
        if (sSave) {
            sSave = 0;
            saveTurn();
        }
        if ((sSkip || sAt >= sTurns[sPlay].frames || !inBattle()) && quiet()) {
            endPlayback(sSkip ? "skipped" : sAt >= sTurns[sPlay].frames ? "played" : "left the battle");
        }
        return;
    }
    if (sWatchAsk >= 0) {
        if (!quiet()) {
            sLastMenu = menu;
            return; /* (the next frame without a disc read) */
        }
        {
            const int i = sWatchAsk;
            sWatchAsk = -1;
            if (i < PORT_TURN_REPLAY_SAVED && sSaved[i].used && allowedHere() &&
                (seqGetSeq() == SEQ_GAME || seqGetSeq() == SEQ_BATTLE)) {
                const int b = sRec == 1 ? 0 : 1; /* (the turn being recorded keeps its buffer if it can) */
                dropTurn(&sOffer, "a saved turn watched");
                if (sRec == b) {
                    dropTurn(&sRec, "a saved turn watched");
                }
                if (unpackSaved(&sSaved[i], &sTurns[b], &sTurns[1 - b].start)) {
                    sWatching = i;
                    sSavedThis = 1;
                    if (!startPlayback(b, "watching a saved turn")) {
                        sWatching = -1;
                    }
                } else {
                    portSaveStateNotice(portTr("Turn replay: not enough memory."));
                }
                sLastMenu = menu;
                return;
            }
            portSaveStateNotice(portTr("Turn replays play in the field or a battle, where save states work."));
        }
    }
    if (!inBattle() || !allowedHere()) {
        dropTurn(&sOffer, !inBattle() ? "the battle is over" : "not here");
        dropTurn(&sRec, !inBattle() ? "the battle is over" : "not here");
        sWantBegin = 0;
        freeAll(); /* (their memory back: between battles, and wherever it's off, a device short of memory too) */
        sLastMenu = menu;
        return;
    }
    if (sOffer >= 0 && sTake && quiet()) {
        const int which = sOffer;
        sTake = 0;
        if (sAuto && !sAutoDone) {
            sAutoDone = 1;
        }
        sSavedThis = 0;
        sOffer = -1;
        startPlayback(which, "replay taken");
        sLastMenu = menu;
        return;
    }
    if (sRec >= 0 && (opened || battleEnding())) {
        judge();
    }
    if (chose && sRec < 0 && !battleEnding()) {
        sWantBegin = 1; /* an action chosen: the turn's start kept now, or at the next frame without a disc read */
    }
    if ((menu && !chose) || battleEnding() || sRec >= 0) {
        sWantBegin = 0;
    }
    if (sWantBegin && quiet()) {
        sWantBegin = 0;
        begin();
    }
    sLastMenu = menu;
}

int portTurnReplayPlaying(void) {
    return sPlay >= 0;
}

int portTurnReplayOffer(float* left, int* scoreOut) {
    if (sOffer < 0 || sPlay >= 0) {
        return 0;
    }
    if (left != NULL) {
        *left = (float)sOfferLeft / (float)OFFER_FRAMES;
    }
    if (scoreOut != NULL) {
        *scoreOut = sTurns[sOffer].score;
    }
    return 1;
}

/* the banner's strip (Replay, Skip, Save or Saved) is closed this many frames before the turn's end: the turn's
   last moments are the game's HUD sliding back in at the top left, where the strip stands, and the strip's own
   close (PORT_UI_OPEN_FRAMES) is over before the HUD comes (judged: "Saved" stood over Goombella's HP while the
   HUD slid back); skipped, it closes at once */
#define STRIP_LEAD 45

int portTurnReplayProgress(float* done, int* saved, int* watching) {
    if (sPlay < 0 || sSkip || sAt + STRIP_LEAD >= sTurns[sPlay].frames) {
        return 0;
    }
    if (done != NULL) {
        *done = sTurns[sPlay].frames > 0 ? (float)sAt / (float)sTurns[sPlay].frames : 1.0f;
    }
    if (saved != NULL) {
        *saved = sSavedThis;
    }
    if (watching != NULL) {
        *watching = sWatching >= 0;
    }
    return 1;
}

void portTurnReplayTake(void) {
    if (sOffer >= 0 && sPlay < 0) {
        sTake = 1;
    }
}

void portTurnReplaySkip(void) {
    if (sPlay >= 0) {
        sSkip = 1;
    }
}

void portTurnReplaySave(void) {
    if (sPlay >= 0) {
        sSave = 1;
    }
}

int portTurnReplayAutoClick(int* finger) {
    static int sAsked;
    logging();
    if (finger != NULL) {
        *finger = sAuto == 4;
    }
    if (sAuto < 3 || sAutoDone >= 2) {
        return 0;
    }
    /* (the same moments as the pad's presses: a moment into the offer, halfway through the replay) */
    if (sPlay < 0 && sOffer >= 0 && !sAutoDone && sOfferLeft <= OFFER_FRAMES - 30 && !(sAsked & 1)) {
        sAsked |= 1;
        return 1;
    }
    if (sPlay >= 0 && sAutoDone == 1 && sAt >= sTurns[sPlay].frames / 2 && !sSavedThis && !(sAsked & 2)) {
        sAsked |= 2;
        return 2;
    }
    return 0;
}

int portTurnReplaySavedCount(void) {
    int i, n = 0;
    for (i = 0; i < PORT_TURN_REPLAY_SAVED; i++) {
        n += sSaved[i].used;
    }
    return n;
}

const char* portTurnReplaySavedInfo(int i) {
    return i >= 0 && i < PORT_TURN_REPLAY_SAVED && sSaved[i].used ? sSaved[i].info : NULL;
}

int portTurnReplayWatch(int i, const char** why) {
    if (i < 0 || i >= PORT_TURN_REPLAY_SAVED || !sSaved[i].used) {
        *why = "That turn replay is gone.";
        return 0;
    }
    if (sPlay >= 0) {
        *why = "A turn replay is already playing.";
        return 0;
    }
    if (!allowedHere() || (seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_BATTLE)) {
        *why = "Turn replays play in the field or a battle, where save states work.";
        return 0;
    }
    sWatchAsk = i;
    return 1;
}

void portTurnReplayDelete(int i) {
    if (i < 0 || i >= PORT_TURN_REPLAY_SAVED || !sSaved[i].used || sWatching == i) {
        return;
    }
    savedFree(&sSaved[i]);
    memmove(&sSaved[i], &sSaved[i + 1], sizeof(Saved) * (PORT_TURN_REPLAY_SAVED - 1 - i));
    memset(&sSaved[PORT_TURN_REPLAY_SAVED - 1], 0, sizeof(Saved));
}

#else /* no save states in this build: never offered */

void portTurnReplayNote(int what, int amount) {
    (void)what;
    (void)amount;
}
void portTurnReplayMenu(int opened) {
    (void)opened;
}
void portTurnReplayPad(struct PADStatus* pads) {
    (void)pads;
}
void portTurnReplayFrame(void) {}
int portTurnReplayPlaying(void) {
    return 0;
}
int portTurnReplayOffer(float* left, int* score) {
    (void)left;
    (void)score;
    return 0;
}
int portTurnReplayProgress(float* done, int* saved, int* watching) {
    (void)done;
    (void)saved;
    (void)watching;
    return 0;
}
void portTurnReplayTake(void) {}
void portTurnReplaySkip(void) {}
void portTurnReplaySave(void) {}
int portTurnReplayAutoClick(int* finger) {
    if (finger != NULL) {
        *finger = 0;
    }
    return 0;
}
int portTurnReplaySavedCount(void) {
    return 0;
}
const char* portTurnReplaySavedInfo(int i) {
    (void)i;
    return NULL;
}
int portTurnReplayWatch(int i, const char** why) {
    (void)i;
    *why = "Turn replays need save states, which this build doesn't have.";
    return 0;
}
void portTurnReplayDelete(int i) {
    (void)i;
}

#endif
