/* The remake look's sub-params light, the game's side (port/include/port/remake_subparams.h): the slot a room's
 * load-time script leaves its light on, judged on the GameCube's state; the events' and fades' switches, timed by
 * the player's own remake scripts (the switch table: remake_subswitch_pc.cpp), else by our own defaults.
 * The blend itself: port/settings/hd/remake_3d_api/sublight.inc (headless: nothing). */
#include "port/remake_subparams.h"
#include "port/practice.h"
#include "port/remake_bridge.h"
#include "port/remake_script.h"
#include "port/remake_script_prep.h"
#include "port/remake_theatre.h" /* portRemake3dStageLevelUp */

#include "driver/fadedrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- a load-time row's guard on the GameCube's state: 1 true, 0 false, -1 can't be read ---- */

/* calls the guards make that are a story window (the generator's helpers, remake_3d_staterules.inc: our own
 * matches), and ours: the remake's "Hooktail beaten" call is the GameCube's story from her battle on */
typedef struct SeqCall {
    const char* call;
    const char* from;
    int fromAdd;
    const char* to;
    int toAdd;
} SeqCall;
/* the GameCube number of remake flag/word `name` (kind 'f' / 'w') is the bridge's (its pairs are made on the
 * player's device from their own files): -1 here, the bridge asked next, or -2 not known yet (its table still
 * building: the guard is asked again once it is read) */
static int pairFind(const char* name, char kind) {
    (void)name;
    (void)kind;
    return portRemakeBridgeReady() == 1 ? -1 : -2;
}

static const SeqCall kSeqCalls[] = {
#define REMAKE_CALLWORD(call, word)
#define REMAKE_SEQHELPER(call, from, fromAdd, to, toAdd) {call, from, fromAdd, to, toAdd},
#define REMAKE_SEQPHI(func, phi, from, fromAdd, to, toAdd, inside, outside)
#define REMAKE_CALLOR(call, pos, part, kind, a, aAdd, b, bAdd, value)
#define REMAKE_ROOMTERM(room, term, gcName, gc, value)
#define REMAKE_ITEMPAIR(remake, gcName, gc)
#define REMAKE_FLAGPHI(func, phi, pos, neg)
#define REMAKE_SEQFLAG(name, from, fromAdd)
#include "remake_3d_staterules.inc"
#undef REMAKE_CALLWORD
#undef REMAKE_SEQHELPER
#undef REMAKE_SEQPHI
#undef REMAKE_CALLOR
#undef REMAKE_ROOMTERM
#undef REMAKE_ITEMPAIR
#undef REMAKE_FLAGPHI
#undef REMAKE_SEQFLAG
    {NULL, NULL, 0, NULL, 0},
};
/* (ours, in GameCube story steps: the chapter 1 boss beaten is the story from her battle on) */
static int gcCall(const char* call, int story) {
    if (strcmp(call, portRemakeSubName(PORT_SUBNAME_BOSS1_BEATEN)) == 0) {
        return story >= STORY_STG1_16_HOOKTAIL;
    }
    return -1;
}

static int seqCall(const char* call, int story) {
    int i;
    for (i = 0; kSeqCalls[i].call != NULL; i++) {
        if (strcmp(kSeqCalls[i].call, call) == 0) {
            const int last = rtScriptSeqCount() - 1;
            int lo = 0, hi = last;
            if (kSeqCalls[i].from[0] != '\0') {
                const int f = rtScriptSeqFind(kSeqCalls[i].from);
                if (f < 0) {
                    return -1;
                }
                lo = f + kSeqCalls[i].fromAdd;
            }
            if (kSeqCalls[i].to[0] != '\0') {
                const int t = rtScriptSeqFind(kSeqCalls[i].to);
                if (t < 0) {
                    return -1;
                }
                hi = t + kSeqCalls[i].toAdd;
            }
            if (lo < 0 || hi > last || lo > hi) {
                return lo > hi ? 0 : -1;
            }
            return story >= rtScriptSeqToGc(lo) && story <= rtScriptSeqToGc(hi);
        }
    }
    return gcCall(call, story);
}

static int namedIndex(const PortNamedValue* names, int count, const char* name) {
    int k;
    for (k = 0; k < count; k++) {
        if (strcmp(names[k].name, name) == 0) {
            return names[k].value;
        }
    }
    return -1;
}

/* a story word's value now: the remake's name through the bridge to the GameCube's; -1 unknown */
static int sNeedBridge = 0; /* (a literal waited on the bridge's table: the answer is "not now") */

static int wordNow(const char* name, int* out) {
    const char* gc;
    int id;
    if (strncmp(name, "sw::", 4) == 0) {
        name += 4;
    }
    if (strncmp(name, "GSW_", 4) != 0) {
        return 0;
    }
    if ((id = pairFind(name, 'w')) == -2) {
        sNeedBridge = 1;
        return 0;
    }
    if (id < 0 && ((gc = portRemakeBridgeFlagToGc(name)) == NULL || strchr(gc, '+') != NULL ||
                   (id = namedIndex(portGswNames, portGswNamesCount, gc)) < 0)) {
        return 0;
    }
    *out = swByteGet(id);
    return 1;
}

static int cmpOp(int a, const char* op, int b) {
    if (strcmp(op, "==") == 0) return a == b;
    if (strcmp(op, "!=") == 0) return a != b;
    if (strcmp(op, "<") == 0) return a < b;
    if (strcmp(op, "<=") == 0) return a <= b;
    if (strcmp(op, ">") == 0) return a > b;
    if (strcmp(op, ">=") == 0) return a >= b;
    return -1;
}
static int isInt(const char* s) {
    char* end;
    strtol(s, &end, 10);
    return end != s && *end == '\0';
}

static int litEval(const char* lit, const char* room, int story) {
    const int neg = lit[0] == '!';
    const char* name = lit + neg;
    char a[96], op[4], b[96];
    int r = -1;
    if (strncmp(name, "GSWF_", 5) == 0) {
        int id = pairFind(name, 'f');
        if (id == -2) {
            sNeedBridge = 1;
        } else if (id < 0) {
            const char* gc = portRemakeBridgeFlagToGc(name);
            id = gc != NULL && strchr(gc, '+') == NULL ? namedIndex(portGswfNames, portGswfNamesCount, gc) : -1;
        }
        r = id >= 0 ? (swGet(id) ? 1 : 0) : -1;
    } else if (sscanf(name, "%95s %3s %95[^\n]", a, op, b) == 3 && cmpOp(0, op, 0) >= 0) {
        int v;
        const char* mapId = portRemakeSubName(PORT_SUBNAME_MAP_ID);
        if (strcmp(a, mapId) == 0 || strcmp(b, mapId) == 0) {
            const char* q = strcmp(a, mapId) == 0 ? b : a;
            const size_t n = strlen(q);
            if (n >= 2 && q[0] == '"' && q[n - 1] == '"' && (strcmp(op, "==") == 0 || strcmp(op, "!=") == 0)) {
                const int same = strlen(room) == n - 2 && strncmp(q + 1, room, n - 2) == 0;
                r = strcmp(op, "==") == 0 ? same : !same;
            }
        } else if (isInt(a) && wordNow(b, &v)) {
            r = cmpOp((int)strtol(a, NULL, 10), op, v);
        } else if (isInt(b) && wordNow(a, &v)) {
            r = cmpOp(v, op, (int)strtol(b, NULL, 10));
        }
    } else if (strchr(name, '(') != NULL) {
        r = seqCall(name, story);
    }
    return r < 0 ? -1 : (neg ? !r : r);
}

static int termEval(const RtTerm* t, const char* room, int story) {
    int i, unknown = 0;
    if (story < t->gcLo || story > t->gcHi) {
        return 0;
    }
    for (i = 0; i < t->nExcl; i++) {
        if (rtScriptSeqToGc(t->excl[i]) == story) {
            return 0;
        }
    }
    for (i = 0; i < t->nLits; i++) {
        const int r = litEval(t->lits[i], room, story);
        if (r == 0) {
            return 0;
        }
        unknown |= r < 0;
    }
    return unknown ? -1 : 1;
}

static int guardEval(const RtStmt* st, const char* room) {
    const int story = swStoryPeek();
    int i, unknown = 0;
    for (i = 0; i < st->nTerms; i++) {
        const int r = termEval(&st->terms[i], room, story);
        if (r == 1) {
            return 1;
        }
        unknown |= r < 0;
    }
    return unknown ? -1 : 0;
}

/* ---- the load-time slot ---- */

static int sPending = 0;

/* the room's rows, under the script lock; 0 not now (the caller sets sPending) */
static int rowsTake(const char* room, const RtStmt** st, int* n) {
    sNeedBridge = 0;
    if (portRemakeScriptReady() != 1 || !portRemakeScriptTryLock()) {
        return 0;
    }
    *n = rtScriptRoom(room, st);
    return 1;
}

static int slotArg(const RtStmt* s, char* out, size_t size) {
    const char* a = s->nArgs > 0 ? s->args[0] : NULL;
    size_t n = a != NULL ? strlen(a) : 0;
    if (n < 2 || a[0] != '"' || a[n - 1] != '"' || n - 2 >= size) {
        return 0;
    }
    memcpy(out, a + 1, n - 2);
    out[n - 2] = '\0';
    if (out[0] == '\0' || strcmp(out, "default") == 0) {
        out[0] = '\0';
    }
    return 1;
}

/* the rooms whose resting slot is known from the remake's own room scripts as they run at entry (their shared
 * event scripts set it, which the load-time rows don't hold): 1 and the slot ("" the set itself), 0 not one of them.
 * The Pit's last floor: C1 at once until Bonetail is beaten, then its after set (lightState) on its own; the
 * Excess Express's front car rests on its time zone's set and the Palace's last room on its set, no slot either.
 * $TTYD_REMAKE_SUBREST=0: the rows decide, as before */
static int restSlot(const char* room, char* slot, size_t size) {
    const char* e = getenv("TTYD_REMAKE_SUBREST");
    if (e != NULL && e[0] == '0') {
        return 0;
    }
    if (strcmp(room, "jon_06") == 0) {
        snprintf(slot, size, "%s", swGet(GSWF_JON_BONETAIL_DEFEATED) ? "" : "C1");
        return 1;
    }
    if (strcmp(room, "rsh_04") == 0 || strcmp(room, "las_29") == 0) {
        slot[0] = '\0';
        return 1;
    }
    return 0;
}

const char* portRemakeSubSlot(const char* room) {
    static char slot[16];
    const RtStmt* st = NULL;
    int i, n = 0, unread = 0;
    const char* e = getenv("TTYD_REMAKE_SUBPARAMS");
    slot[0] = '\0';
    sPending = 0;
    if (room == NULL || (e != NULL && e[0] == '0')) {
        return slot;
    }
    /* (the switch table's reader joins the prep before anything returns: read before an event asks, also in a room
       whose resting slot is known (the Pit's last floor): its uses were never read there, so a later event's
       switch found no table) */
    portRemakeScriptPrepStart();
    (void)portRemakeSubSwitchReady();
    if (restSlot(room, slot, sizeof(slot))) {
        return slot;
    }
    if (!rowsTake(room, &st, &n)) {
        sPending = portRemakeScriptReady() >= 0;
        return slot;
    }
    for (i = 0; i < n; i++) {
        char s[16];
        const char* act = st[i].action != NULL ? st[i].action : "";
        int g;
        /* (a switch as it loads, by name: not the camera's blend, the house doors' or a slot worked out) */
        const char* sw = portRemakeSubName(PORT_SUBNAME_ROOM_SWITCH);
        if (strncmp(act, sw, strlen(sw)) != 0 || strstr(act, portRemakeSubName(PORT_SUBNAME_EYE_SWITCH)) != NULL ||
            strstr(act, portRemakeSubName(PORT_SUBNAME_PLACE_SWITCH)) != NULL) {
            continue;
        }
        if (!slotArg(&st[i], s, sizeof(s))) {
            unread++;
            continue;
        }
        if ((g = guardEval(&st[i], room)) == 1) {
            snprintf(slot, sizeof(slot), "%s", s); /* (the last that runs is where the light stays) */
        } else if (g < 0) {
            unread++;
        }
    }
    portRemakeScriptUnlock();
    if (sNeedBridge) {
        sPending = 1; /* (a guard's flag waits on the bridge's table: asked again later) */
        slot[0] = '\0';
        return slot;
    }
    if (unread > 0 && getenv("TTYD_REMAKE_SUBPARAMS_LOG") != NULL) {
        printf("[subparams] %s: %d load-time switch(es) the GameCube's state can't answer\n", room, unread);
    }
    return slot;
}

int portRemakeSubSlotPending(void) { return sPending; }

int portRemakeSubEyeRule(const char* room, char* slot, int slotSize, float* base, float* span) {
    const RtStmt* st = NULL;
    int i, n = 0, found = 0;
    if (room == NULL || !rowsTake(room, &st, &n)) {
        return -1;
    }
    for (i = 0; i < n && !found; i++) {
        const char* act = st[i].action != NULL ? st[i].action : "";
        const char* y;
        char s[16];
        float b, k;
        const char* eyeY = portRemakeSubName(PORT_SUBNAME_EYE_Y);
        if (strstr(act, portRemakeSubName(PORT_SUBNAME_EYE_SWITCH)) == NULL || st[i].nArgs < 2 ||
            !slotArg(&st[i], s, sizeof(s)) || (y = strstr(st[i].args[1], eyeY)) == NULL ||
            sscanf(y + strlen(eyeY), "%f) / %f", &b, &k) != 2 || k == 0.0f) {
            continue;
        }
        if (guardEval(&st[i], room) == 1) {
            snprintf(slot, (size_t)slotSize, "%s", s);
            *base = b;
            *span = k;
            found = 1;
        }
    }
    portRemakeScriptUnlock();
    return sNeedBridge && !found ? -1 : found;
}

/* ---- the events' switches ---- */

static float msOr(float ms) { return ms >= 0.0f ? ms : PORT_SUBPARAMS_DEFAULT_MS; }

static void logSwitch(const char* id, const char* slot, float ms, float delay, int found) {
    printf("[subparams] %s: %s over %.0f ms after %.0f ms (%s)\n", id, slot, ms, delay,
           found ? "from the player's scripts" : "our default: not in the player's scripts");
}

/* a use's slot, time and wait: the script's, else the use's own slot and our defaults; 1 timed by the script */
static int useOr(const char* id, PortSubSwitch* sw) {
    const int found = portRemakeSubSwitchUse(id, sw);
    if (!found) {
        snprintf(sw->slot, sizeof(sw->slot), "%s", portRemakeSubSwitchSlot(id));
        sw->record[0] = '\0';
    }
    if (sw->ms < 0.0f && sw->record[0] == '\0') {
        sw->ms = PORT_SUBPARAMS_DEFAULT_MS;
    }
    if (sw->delayMs < 0.0f) {
        sw->delayMs = PORT_SUBPARAMS_DEFAULT_DELAY_MS;
    }
    return found;
}

void portRemakeSubParamsFrom(const char* id) {
    PortSubSwitch sw;
    const int found = useOr(id, &sw);
    logSwitch(id, sw.slot, sw.ms, 0.0f, found);
    portRemake3dSubParams(sw.slot, sw.ms);
}

/* the level-up's light: C1 with the curtain's close, C2 with its opening, default again at its end, 0.5 s each
 * ($TTYD_REMAKE_LVUP_STAGE=0: no return at the end, the old way). REMAKE_GAP(12.4): the end's moment is ours, once
 * the level-up's cheer and any rank-up are over, before the battle fades out; the remake's own moment isn't read */
#define PORT_SUBPARAMS_LEVELUP_MS 500.0f
void portRemakeSubParamsLevelUp(int phase) {
    const char* e = getenv("TTYD_REMAKE_LVUP_STAGE");
    const int end = phase == 3 && !(e != NULL && e[0] == '0');
    const char* slot = phase == 1 ? "C1" : phase == 2 ? "C2" : end ? "default" : NULL;
    if (slot == NULL) {
        return;
    }
    portRemake3dStageLevelUp(phase); /* (the stage's back curtain and select lamps: remake_3d_stage.inc) */
    logSwitch(phase == 1 ? "levelup_curtain_down" : phase == 2 ? "levelup_curtain_up" : "levelup_end", slot,
              PORT_SUBPARAMS_LEVELUP_MS, 0.0f, 1);
    portRemake3dSubParams(slot, PORT_SUBPARAMS_LEVELUP_MS);
}

void portRemakeSubParamsFade(int fadeType) {
    /* Cortez's curtain between his forms: his defeat event's switches, the first with the close, the second with
     * the opening */
    const char* id = fadeType == FADE_CURTAIN_SIDES_A1_3D   ? "cortez_curtain_close"
                     : fadeType == FADE_CURTAIN_SIDES_A2_3D ? "cortez_curtain_open"
                                                            : NULL;
    PortSubSwitch sw;
    if (id == NULL) {
        return;
    }
    if (!portRemakeSubSwitchUse(id, &sw) || strcmp(sw.slot, "?") == 0 || strcmp(sw.slot, "*") == 0) {
        printf("[subparams] %s: no switch in the player's scripts\n", id);
        return;
    }
    if (sw.ms < 0.0f) {
        sw.ms = PORT_SUBPARAMS_DEFAULT_MS;
    }
    logSwitch(id, sw.slot, sw.ms, 0.0f, 1);
    portRemake3dSubParams(sw.slot, sw.ms);
}

static void fieldSwitch(const char* slot, float ms, float delay) {
    if (delay > 0.0f) {
        portRemakeSubParamsFieldLater(slot, ms, delay);
    } else {
        portRemakeSubParamsField(slot, ms, NULL);
    }
}

int portEvtRemakeSubParams(EventEntry* event, int isFirstCall) {
    const char* slot = (const char*)evtGetValue(event, event->args[0]);
    const float ms = (float)evtGetValue(event, event->args[1]);
    const float delay = (float)evtGetValue(event, event->args[2]);
    (void)isFirstCall;
    fieldSwitch(slot != NULL ? slot : "default", ms, delay);
    return EVT_RETURN_DONE;
}

int portEvtRemakeSubSwitch(EventEntry* event, int isFirstCall) {
    const char* id = (const char*)evtGetValue(event, event->args[0]);
    PortSubSwitch sw;
    int found;
    (void)isFirstCall;
    if (id == NULL) {
        return EVT_RETURN_DONE;
    }
    found = useOr(id, &sw);
    logSwitch(id, sw.slot, sw.ms, sw.delayMs, found);
    fieldSwitch(sw.slot, sw.ms, sw.delayMs);
    return EVT_RETURN_DONE;
}

/* house03_f1f2_fade calls it every frame: the floor's switch is worked out and logged once per floor per run of
 * that loop (its event id: a new visit to the house, a new run), not again until Mario changes floors; while the
 * switch table is still being read, asked again next frame, quietly */
static s32 sHotelEvt = -1;
static int sHotelFloor = 0;

int portEvtRemakeSubHotel(EventEntry* event, int isFirstCall) {
    const int floor = (int)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (floor == 1 || floor == 2) {
        const char* id = floor == 1 ? "hotel_bar" : "hotel_inn";
        PortSubSwitch sw;
        if (event->eventId == sHotelEvt && floor == sHotelFloor) {
            return EVT_RETURN_DONE;
        }
        if (!portRemakeSubSwitchReady()) {
            return EVT_RETURN_DONE;
        }
        sHotelEvt = event->eventId;
        sHotelFloor = floor;
        if (portRemakeSubSwitchUse(id, &sw) && strcmp(sw.slot, "?") != 0) {
            printf("[subparams] %s: %s over %s (the player's scripts)\n", id, sw.slot,
                   sw.record[0] != '\0' ? "its record's clip" : "our default");
            portRemakeSubParamsField(sw.slot, sw.ms >= 0.0f ? sw.ms : PORT_SUBPARAMS_DEFAULT_MS,
                                     sw.record[0] != '\0' ? sw.record : NULL);
        } else {
            printf("[subparams] %s: no switch in the player's scripts\n", id);
        }
    } else {
        sHotelEvt = -1;
        sHotelFloor = 0;
        portRemakeSubParamsField("default", PORT_SUBPARAMS_DEFAULT_MS, NULL);
    }
    return EVT_RETURN_DONE;
}

int portEvtRemakeSubCabin(EventEntry* event, int isFirstCall) {
    const char* part = (const char*)evtGetValue(event, event->args[0]);
    const int in = (int)evtGetValue(event, event->args[1]);
    PortSubSwitch sw;
    int n = -1;
    char slot[8];
    (void)isFirstCall;
    if (part == NULL || sscanf(part, "heya_%d", &n) != 1 || n < 3 || n > 5) {
        return EVT_RETURN_DONE;
    }
    /* the guest door's switch time (the script's own; the slot it works out from the cabin, ours as above) */
    useOr("cabin_door", &sw);
    snprintf(slot, sizeof(slot), "C%d", n - 2);
    portRemakeSubParamsField(in ? slot : "default", sw.ms, NULL);
    return EVT_RETURN_DONE;
}
