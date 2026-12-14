/* Several Troubles at once and Troubles on the map (port/include/port/troubles_more.h). */
#include "port/troubles_more.h"
#include "port/area_maps.h"
#include "port/discover.h"
#include "port/fast_travel.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "manager/evtmgr.h"
#include "evt/evt_story.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <string.h>

/* the save's words: [0] the Trouble whose working flags and bytes are the game's now (0 none), [1..3] the held */
enum {
    W_OWNER = PORT_GSW_TROUBLES_MORE_FIRST,
    W_HELD = PORT_GSW_TROUBLES_MORE_FIRST + 1,
};
/* each held one's flags and bytes put aside: its slot's 65 flags (17 working flags, then the 6 bytes' 48 bits) */
#define WORK_FLAGS (GSWF_TROUBLE_WORK_LAST - GSWF_TROUBLE_WORK_BASE + 1)
#define WORK_BYTES (GSW_TROUBLE_WORK_LAST - GSW_TROUBLE_WORK_FIRST + 1)
#define SLOT_FLAGS (WORK_FLAGS + 8 * WORK_BYTES)
#if defined(__cplusplus)
static_assert(W_HELD + PORT_TROUBLES_MAX - 1 <= PORT_GSW_TROUBLES_MORE_LAST, "held fit");
#else
_Static_assert(W_HELD + PORT_TROUBLES_MAX - 1 <= PORT_GSW_TROUBLES_MORE_LAST, "held fit");
_Static_assert(PORT_GSWF_TROUBLES_MORE_FIRST + PORT_TROUBLES_MAX * SLOT_FLAGS - 1 <= PORT_GSWF_TROUBLES_MORE_LAST,
               "slots fit");
#endif

static int game(void) {
    const s32 seq = (s32)seqGetSeq();
    return pouchGetPtr() != NULL && (seq == SEQ_GAME || seq == SEQ_BATTLE || seq == SEQ_MAP_CHANGE);
}

int portTroublesMoreOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("troubles_more", 0, 0, 1);
    }
    return sOn != NULL && *sOn != 0;
}

int portTroubleNotesOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("trouble_notes", 1, 0, 1);
    }
    return sOn != NULL && *sOn != 0;
}

static int held(int i) {
    const int id = swByteGet(W_HELD + i);
    return id >= 1 && id <= 30 ? id : 0;
}

static int slotOf(int id) {
    int i;
    for (i = 0; id != 0 && i < PORT_TROUBLES_MAX; i++) {
        if (held(i) == id) {
            return i;
        }
    }
    return -1;
}

static void stash(int slot) {
    const int base = PORT_GSWF_TROUBLES_MORE_FIRST + slot * SLOT_FLAGS;
    int i, b;
    for (i = 0; i < WORK_FLAGS; i++) {
        if (swGet(GSWF_TROUBLE_WORK_BASE + i)) {
            swSet(base + i);
        } else {
            swClear(base + i);
        }
    }
    for (i = 0; i < WORK_BYTES; i++) {
        const int v = swByteGet(GSW_TROUBLE_WORK_FIRST + i);
        for (b = 0; b < 8; b++) {
            if ((v >> b) & 1) {
                swSet(base + WORK_FLAGS + i * 8 + b);
            } else {
                swClear(base + WORK_FLAGS + i * 8 + b);
            }
        }
    }
}

static void unstash(int slot) {
    const int base = PORT_GSWF_TROUBLES_MORE_FIRST + slot * SLOT_FLAGS;
    int i, b;
    for (i = 0; i < WORK_FLAGS; i++) {
        if (swGet(base + i)) {
            swSet(GSWF_TROUBLE_WORK_BASE + i);
        } else {
            swClear(GSWF_TROUBLE_WORK_BASE + i);
        }
    }
    for (i = 0; i < WORK_BYTES; i++) {
        int v = 0;
        for (b = 0; b < 8; b++) {
            v |= (swGet(base + WORK_FLAGS + i * 8 + b) ? 1 : 0) << b;
        }
        swByteSet(GSW_TROUBLE_WORK_FIRST + i, v);
    }
}

static void drop(int slot, const char* why) {
    const int id = held(slot);
    int i;
    for (i = slot; i + 1 < PORT_TROUBLES_MAX; i++) {
        /* (the rest move up a place, their flags with them, so the list stays oldest first) */
        const int next = held(i + 1);
        swByteSet(W_HELD + i, next);
        if (next != 0) {
            const int from = PORT_GSWF_TROUBLES_MORE_FIRST + (i + 1) * SLOT_FLAGS;
            const int to = PORT_GSWF_TROUBLES_MORE_FIRST + i * SLOT_FLAGS;
            int k;
            for (k = 0; k < SLOT_FLAGS; k++) {
                if (swGet(from + k)) {
                    swSet(to + k);
                } else {
                    swClear(to + k);
                }
            }
        }
    }
    swByteSet(W_HELD + PORT_TROUBLES_MAX - 1, 0);
    if (swByteGet(W_OWNER) == id) {
        swByteSet(W_OWNER, 0);
    }
    printf("[troubles] #%d leaves the list: %s\n", id, why);
    /* the others' kept progress, as stashed (the tests' signal that a finished one leaves the rest as they were;
       the one taken now has its own live, its stash is old) */
    for (i = 0; i < PORT_TROUBLES_MAX && held(i) != 0; i++) {
        const int base = PORT_GSWF_TROUBLES_MORE_FIRST + i * SLOT_FLAGS;
        int k, b, mask = 0, v[WORK_BYTES];
        for (k = 0; k < WORK_FLAGS; k++) {
            mask |= (swGet(base + k) ? 1 : 0) << k;
        }
        for (k = 0; k < WORK_BYTES; k++) {
            v[k] = 0;
            for (b = 0; b < 8; b++) {
                v[k] |= (swGet(base + WORK_FLAGS + k * 8 + b) ? 1 : 0) << b;
            }
        }
        printf("[troubles] #%d kept%s: flags %05x, bytes %d %d %d %d %d %d\n", held(i),
               held(i) == swByteGet(W_OWNER) ? " (the one taken)" : "", mask, v[0], v[1], v[2], v[3], v[4], v[5]);
    }
    fflush(stdout);
}

/* the list kept true to the game: the finished and given-up ones out, and a file's Trouble taken before the list
 * (an older save, the setting's first use) in it */
static void tidy(void) {
    const int active = swByteGet(GSW_TROUBLE_ACTIVE);
    const int owner = swByteGet(W_OWNER);
    int i;
    for (i = PORT_TROUBLES_MAX - 1; i >= 0; i--) {
        const int id = held(i);
        if (id == 0 && swByteGet(W_HELD + i) != 0) {
            swByteSet(W_HELD + i, 0); /* (a byte out of range: none) */
        } else if (id != 0 && swGet(GSWF_TROUBLE_SOLVED_BASE + id)) {
            drop(i, "solved");
        }
    }
    if (owner != 0 && active == 0 && slotOf(owner) >= 0) {
        drop(slotOf(owner), "finished or given up"); /* (its script set the Trouble taken to 0) */
    }
    if (owner != 0 && slotOf(owner) < 0) {
        swByteSet(W_OWNER, 0);
    }
    if (active >= 1 && active <= 30 && slotOf(active) < 0 && !swGet(GSWF_TROUBLE_SOLVED_BASE + active)) {
        for (i = 0; i < PORT_TROUBLES_MAX; i++) {
            if (held(i) == 0) {
                swByteSet(W_HELD + i, active);
                swByteSet(W_OWNER, active);
                printf("[troubles] #%d held (taken before the list)\n", active);
                fflush(stdout);
                break;
            }
        }
    } else if (active >= 1 && active <= 30 && swByteGet(W_OWNER) == 0) {
        swByteSet(W_OWNER, active);
    }
}

int portTroublesHeld(int* ids) {
    int i, n = 0;
    if (!game()) {
        return 0;
    }
    tidy();
    for (i = 0; i < PORT_TROUBLES_MAX; i++) {
        if (held(i) != 0) {
            ids[n++] = held(i);
        }
    }
    return n;
}

int portTroubleHeld(int id) {
    if (!game() || id < 1 || id > 30) {
        return 0;
    }
    tidy();
    return slotOf(id) >= 0;
}

int portTroubleCanTake(int id) {
    int ids[PORT_TROUBLES_MAX];
    const int n = portTroublesHeld(ids);
    if (id < 1 || id > 30 || swGet(GSWF_TROUBLE_SOLVED_BASE + id) || slotOf(id) >= 0) {
        return 0;
    }
    return portTroublesMoreOn() ? n < PORT_TROUBLES_MAX : n == 0 && swByteGet(GSW_TROUBLE_ACTIVE) == 0;
}

void portTroubleTake(int id) {
    int owner, i;
    tidy();
    owner = swByteGet(W_OWNER);
    if (id < 1 || id > 30 || slotOf(id) >= 0) {
        return;
    }
    if (owner != 0 && slotOf(owner) >= 0) {
        stash(slotOf(owner)); /* (the one taken until now: its flags aside) */
    }
    for (i = 0; i < PORT_TROUBLES_MAX; i++) {
        if (held(i) == 0) {
            swByteSet(W_HELD + i, id);
            break;
        }
    }
    swByteSet(W_OWNER, id);
    swByteSet(GSW_TROUBLE_ACTIVE, id); /* (the board's script sets it too: its start event sees it at once) */
    portDiscoverReady("troubles_more");
    portDiscoverReady("trouble_notes");
    if (i > 0 && i < PORT_TROUBLES_MAX) {
        portDiscoverUsed("troubles_more"); /* (a second one held) */
    }
    printf("[troubles] #%d taken (%s)\n", id, i < PORT_TROUBLES_MAX ? "held" : "the list full");
    fflush(stdout);
}

int portTroubleFocus(int id) {
    int owner, slot;
    if (!game()) {
        return 0;
    }
    tidy();
    slot = slotOf(id);
    if (slot < 0) {
        return 0;
    }
    owner = swByteGet(W_OWNER);
    if (owner != id) {
        if (owner != 0 && slotOf(owner) >= 0) {
            stash(slotOf(owner));
        }
        unstash(slot);
        swByteSet(W_OWNER, id);
        printf("[troubles] #%d is the one taken now (was #%d)\n", id, owner);
        fflush(stdout);
    }
    swByteSet(GSW_TROUBLE_ACTIVE, id);
    return 1;
}

/* --- whose working flags an event sees ---------------------------------------------------------------------------
 * A comparison doesn't make a Trouble the one taken for good: it makes it the event's own (that event, its
 * CALL_CHILD parents and the brothers it starts), and each time the event runs (evtmgr.c, a slice of commands) its
 * own Trouble's flags and bytes are the game's, the one taken before put back after. So two held Troubles whose
 * people stand in one room (bom_02 #26 and #30, gor_01 #4 #5 #9 #16 #18) each read and write their own working
 * flags, whichever spoke last. */

#define CTX_MAX 64
static struct {
    const EventEntry* entry;
    s32 id;      /* its eventId (a slot reused by another event: not this one) */
    int trouble; /* 1-30 */
} sCtx[CTX_MAX];

static const EventEntry* sSlice; /* the event running now (NULL outside evtmgrMain's slices) */
static int sSliceDepth;
static int sSwapped, sPrevOwner; /* the slice made another the one taken: who was before */

static int ctxLive(int i) {
    return sCtx[i].entry != NULL && (sCtx[i].entry->flags & EVENT_ACTIVE) && sCtx[i].entry->eventId == sCtx[i].id;
}

static int ctxOwn(const EventEntry* e) {
    int i;
    for (i = 0; e != NULL && i < CTX_MAX; i++) {
        if (sCtx[i].entry == e && ctxLive(i)) {
            return sCtx[i].trouble;
        }
    }
    return 0;
}

/* the event's Trouble: its own, else a CALL_CHILD parent's, else (a brother) the one that started it's */
static int ctxOf(const EventEntry* e) {
    int depth, t;
    for (depth = 0; e != NULL && depth < 16; depth++) {
        if ((t = ctxOwn(e)) != 0) {
            return t;
        }
        e = e->waitingEvent != NULL ? e->waitingEvent : e->brotherEvent;
    }
    return 0;
}

static void ctxPut(const EventEntry* e, int trouble) {
    int i, free = -1;
    for (i = 0; i < CTX_MAX; i++) {
        if (sCtx[i].entry == e && ctxLive(i)) {
            sCtx[i].trouble = trouble;
            return;
        }
        if (free < 0 && !ctxLive(i)) {
            free = i;
        }
    }
    if (free < 0) {
        free = 0; /* (all in use: the oldest slot goes) */
    }
    sCtx[free].entry = e;
    sCtx[free].id = e->eventId;
    sCtx[free].trouble = trouble;
}

/* the event and its CALL_CHILD parents: Trouble id's */
static void ctxSet(const EventEntry* e, int id) {
    int depth;
    for (depth = 0; e != NULL && depth < 16; depth++) {
        ctxPut(e, id);
        e = e->waitingEvent;
    }
}

/* Trouble id's flags and bytes made the game's for this slice (loud: a comparison's, logged) */
static void sliceEnter(int id, int loud) {
    int owner, slot;
    tidy();
    owner = swByteGet(W_OWNER);
    slot = slotOf(id);
    if (owner == id || slot < 0) {
        return;
    }
    if (!sSwapped) {
        sSwapped = 1;
        sPrevOwner = owner;
    }
    if (owner != 0 && slotOf(owner) >= 0) {
        stash(slotOf(owner));
    }
    unstash(slot);
    swByteSet(W_OWNER, id);
    swByteSet(GSW_TROUBLE_ACTIVE, id);
    if (loud) {
        printf("[troubles] #%d is the event's (the one taken: #%d)\n", id, sPrevOwner);
        fflush(stdout);
    }
}

/* several held at once: the setting on, or a file that holds several from when it was (they work until done) */
static int several(void) {
    return portTroublesMoreOn() || held(1) != 0;
}

void portTroubleEvtBegin(const EventEntry* entry) {
    int t;
    if (sSliceDepth++ > 0) {
        return; /* (an event run inside another's slice: the outer one's) */
    }
    sSlice = entry;
    sSwapped = 0;
    if (!game() || !several() || (t = ctxOf(entry)) == 0) {
        return;
    }
    sliceEnter(t, 0);
}

void portTroubleEvtEnd(void) {
    int owner;
    if (sSliceDepth > 0 && --sSliceDepth > 0) {
        return;
    }
    sSlice = NULL;
    if (!sSwapped) {
        return;
    }
    sSwapped = 0;
    if (!game()) {
        return;
    }
    tidy(); /* (the event's Trouble finished or given up: it leaves the list first) */
    owner = swByteGet(W_OWNER);
    if (sPrevOwner != 0 && sPrevOwner != owner && slotOf(sPrevOwner) >= 0) {
        if (owner != 0 && slotOf(owner) >= 0) {
            stash(slotOf(owner));
        }
        unstash(slotOf(sPrevOwner));
        swByteSet(W_OWNER, sPrevOwner);
        swByteSet(GSW_TROUBLE_ACTIVE, sPrevOwner);
    }
}

int portTroubleCompare(int cur, int want) {
    int ids[PORT_TROUBLES_MAX];
    if (!game() || !several()) {
        return cur; /* (off and one held: as the game) */
    }
    if (want >= 1 && want <= 30) {
        if (!portTroubleHeld(want)) {
            return cur;
        }
        if (sSlice != NULL) {
            ctxSet(sSlice, want); /* (the event's own from now: each of its slices sees its flags) */
            sliceEnter(want, 1);
        } else if (cur != want) {
            portTroubleFocus(want); /* (no event running: as before, the one taken for good) */
        }
        return want;
    }
    if (want == 0 && portTroublesHeld(ids) > 0) {
        return cur != 0 ? cur : ids[0]; /* ("none taken?": not while one is held; nothing swapped) */
    }
    return cur;
}

static struct {
    const void* entry;
    int depth;
} sSwitch[8];

void portTroubleSwitchMark(const void* entry, int depth, int on) {
    int i, free = -1;
    for (i = 0; i < 8; i++) {
        if (sSwitch[i].entry == entry && sSwitch[i].depth == depth) {
            if (!on) {
                sSwitch[i].entry = NULL;
            }
            return;
        }
        if (sSwitch[i].entry == NULL && free < 0) {
            free = i;
        }
    }
    if (on) {
        if (free < 0) {
            free = 0;
        }
        sSwitch[free].entry = entry;
        sSwitch[free].depth = depth;
    }
}

int portTroubleSwitchMarked(const void* entry, int depth) {
    int i;
    for (i = 0; entry != NULL && i < 8; i++) {
        if (sSwitch[i].entry == entry && sSwitch[i].depth == depth) {
            return 1;
        }
    }
    return 0;
}

/* --- the places --- */

/* each Trouble's rooms (the rooms its scripts run in, the client's first; the Pit's floors are no room of the
 * map's), and the client's place in English */
static const struct {
    const char* rooms[6];
    const char* place;
} kPlaces[31] = {
    {{NULL}, NULL},
    {{"gor_02", "gor_01"}, "Rogueport's east side"},                  /* #1 */
    {{"gor_02", "gor_01"}, "Rogueport's east side"},                  /* #2 */
    {{"gor_02"}, "Rogueport's east side"},                            /* #3 */
    {{"gor_01", "gor_00", "gor_02"}, "Rogueport's plaza"},            /* #4 */
    {{"gor_01"}, "Rogueport's plaza"},                                /* #5 */
    {{"gor_00"}, "Rogueport's harbor"},                               /* #6 */
    {{"gon_08"}, "Hooktail Castle"},                                  /* #7 */
    {{"nok_01"}, "Petalburg"},                                        /* #8 */
    {{"gor_01"}, "Rogueport's plaza"},                                /* #9 */
    {{"mri_01"}, "The Great Tree"},                                   /* #10 */
    {{"gor_03"}, "Rogueport's west side"},                            /* #11 */
    {{"tik_06"}, "Rogueport Sewers"},                                 /* #12 */
    {{"tou_05", "tou_06", "gor_02"}, "Glitz Pit"},                /* #13 */
    {{"nok_01", "tik_12"}, "Petalburg"},                              /* #14 */
    {{"nok_00"}, "Petalburg"},                                        /* #15 */
    {{"gor_01", "gon_11"}, "Rogueport's plaza"},                      /* #16 */
    {{"usu_00", "mri_01", "nok_01"}, "Twilight Town"},                /* #17 */
    {{"gor_01"}, "Rogueport's plaza"},                                /* #18 */
    {{"gor_03", "gor_02"}, "Rogueport's west side"},                  /* #19 */
    {{"usu_01", "gor_01"}, "Twilight Town"},                          /* #20 */
    {{"dou_04"}, "Pirate's Grotto"},                                  /* #21 */
    {{"rsh_03"}, "The Excess Express"},                               /* #22 */
    {{"pik_00", "tou_05"}, "Poshley Heights"},                        /* #23 */
    {{"tou_01"}, "Glitzville"},                                       /* #24 */
    {{"bom_02", "bom_01", "pik_00", "gor_01", "tou_01"}, "Fahr Outpost"}, /* #25 */
    {{"bom_02"}, "Fahr Outpost"},                                     /* #26 */
    {{"pik_01"}, "Poshley Heights"},                                  /* #27 */
    {{"win_00"}, "Boggly Woods"},                                     /* #28 */
    {{"pik_01", "pik_00"}, "Poshley Heights"},                        /* #29 */
    {{"bom_02"}, "Fahr Outpost"},                                     /* #30 */
};

int portTroubleRooms(int id, const char** maps, int max) {
    int n = 0;
    if (id < 1 || id > 30) {
        return 0;
    }
    while (n < max && n < 6 && kPlaces[id].rooms[n] != NULL) {
        maps[n] = kPlaces[id].rooms[n];
        n++;
    }
    return n;
}

const char* portTroublePlace(int id) {
    return id >= 1 && id <= 30 ? kPlaces[id].place : NULL;
}

int portTroubleReachable(int id) {
    int i;
    if (!game() || id < 1 || id > 30) {
        return 0;
    }
    for (i = 0; i < 6 && kPlaces[id].rooms[i] != NULL; i++) {
        const char* map = kPlaces[id].rooms[i];
        const int room = portAreaRoomFind(map);
        if (room >= 0 && portTravelRoomKnown(room) && portTravelStoryLets(map)) {
            return 1;
        }
    }
    return 0;
}

const char* portTroubleNoteArea(int id, int i) {
    static char sArea[8];
    const char* map;
    int k, n = 0;
    if (id < 1 || id > 30) {
        return NULL;
    }
    /* each area once (a Trouble in three of Rogueport's rooms has one note there) */
    for (k = 0; k < 6 && (map = kPlaces[id].rooms[k]) != NULL; k++) {
        int seen = 0, j;
        for (j = 0; j < k; j++) {
            seen |= strncmp(kPlaces[id].rooms[j], map, 3) == 0;
        }
        if (seen) {
            continue;
        }
        if (n++ == i) {
            /* (the train runs from Rogueport to Riverside Station: its note at the station's place) */
            snprintf(sArea, sizeof(sArea), "%.3s", strncmp(map, "rsh", 3) == 0 ? "eki" : map);
            return sArea;
        }
    }
    return NULL;
}

/* --- the Trouble Center's clerk: "which one?" with several held (gor_irai.c's gor_irai_tenshu_main) --- */

#ifdef PORT_MODS
#include "port/mod_host.h"
#include "port/qol.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"

static int sjis(void) {
    return PORT_GAME_ID[3] == 'J';
}

static const char* gt(const char* english) {
    if (portStateSyncOn() || portReplayActive()) {
        return english;
    }
    if (sjis()) {
        return portTrGameNoPlayAs(english);
    }
    if (portTrLanguage() == 5) { /* (the US and EU releases' font has no Japanese) */
        return english;
    }
    return portTrNoPlayAs(english);
}

static int sWhich[PORT_TROUBLES_MAX];
static int sWhichCount;

/* out: how many are held; the question and its rows set (the held ones by number and client, then Never mind) */
USER_FUNC(evt_trm_which_setup) {
    static char sRows[1024];
    char client[96], contents[512], row[160];
    int i, widest = 0, at;
    (void)isFirstCall;
    sWhichCount = portTroublesHeld(sWhich);
    if (sWhichCount > 1) {
        const char* never = gt("Never mind");
        for (i = 0; i < sWhichCount; i++) {
            int w;
            portNotesTroubleText(sWhich[i], client, sizeof(client), contents, sizeof(contents));
            if (sjis()) {
                snprintf(row, sizeof(row), "#%d %s", sWhich[i], client);
            } else {
                char utf[128];
                portTextFromGame(client, utf, sizeof(utf));
                snprintf(row, sizeof(row), "#%d %s", sWhich[i], utf);
            }
            w = (int)portModsMessageWidth(row);
            widest = w > widest ? w : widest;
        }
        widest = (int)portModsMessageWidth(never) > widest ? (int)portModsMessageWidth(never) : widest;
        at = snprintf(sRows, sizeof(sRows), "<select 0 %d %d %d>", sWhichCount, widest + 110 > 520 ? 520 : widest + 110,
                      999); /* (the top 999: placed clear of the question, msgdrv.c portSelectPlace) */
        for (i = 0; i < sWhichCount && at > 0 && at < (int)sizeof(sRows); i++) {
            portNotesTroubleText(sWhich[i], client, sizeof(client), contents, sizeof(contents));
            if (sjis()) {
                at += snprintf(sRows + at, sizeof(sRows) - (size_t)at, "\n#%d %s", sWhich[i], client);
            } else {
                char utf[128];
                portTextFromGame(client, utf, sizeof(utf));
                at += snprintf(sRows + at, sizeof(sRows) - (size_t)at, "\n#%d %s", sWhich[i], utf);
            }
        }
        if (at > 0 && at < (int)sizeof(sRows)) {
            snprintf(sRows + at, sizeof(sRows) - (size_t)at, "\n%s", never);
        }
        portModsSetMessage("pc_trm_rows", sRows);
        portModsSetMessage("pc_trm_which", gt("Which one of your Troubles?"));
    }
    evtSetValue(event, event->args[0], sWhichCount);
    return EVT_RETURN_DONE;
}

/* in: the row picked; out: 1 a Trouble picked (made the one taken), 0 Never mind */
USER_FUNC(evt_trm_which_pick) {
    const int row = evtGetValue(event, event->args[0]);
    int ok = 0;
    (void)isFirstCall;
    if (row >= 0 && row < sWhichCount) {
        ok = portTroubleFocus(sWhich[row]);
        printf("[troubles] the clerk: #%d picked\n", sWhich[row]);
    } else {
        printf("[troubles] the clerk: never mind\n");
    }
    fflush(stdout);
    evtSetValue(event, event->args[1], ok);
    return EVT_RETURN_DONE;
}

/* LW(15): 1 go on with the Trouble picked (or the one held), 0 Never mind */
EVT_BEGIN(portTroubleClerkWhich)
    CALL(evt_trm_which_setup, LW(14))
    SET_VALUE(LW(15), 1)
    IF_INT_GREATER(LW(14), 1)
        CALL(evt_msg_print_add, 0, STRING("pc_trm_which"))
        CALL(evt_msg_select, 0, STRING("pc_trm_rows"))
        CALL(evt_trm_which_pick, LW(0), LW(15))
    END_IF
    RETURN
EVT_END()
#else
/* (headless: no messages of Paper Cut's own; the clerk speaks of the one taken) */
#include "evt/evt_cmd.h"
EVT_BEGIN(portTroubleClerkWhich)
    SET_VALUE(LW(15), 1)
    RETURN
EVT_END()
#endif
