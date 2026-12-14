#ifndef PORT_REMAKE_SUBPARAMS_H
#define PORT_REMAKE_SUBPARAMS_H

/* The remake's sub render params (graphics/settings/sub_render_params.data): beside a room's render_params set, a
 * set "<set>_Sub" holds alternative lights, slots C1, C2 ... (room_set.h slot reads them). The remake's
 * scripts move a room's light to one of them during play. Which slot, how fast and after what wait is read at run
 * time from the player's own remake scripts (port/remake_script.h, through the switch table below), never
 * committed. Where a value can't be read from the player's files, our own neutral default stands in
 * (PORT_SUBPARAMS_DEFAULT_MS / _DELAY_MS), never a number of the remake's.
 *
 * Files: port/src/common/remake_subswitch_pc.cpp (the table, on the script reader's prep thread),
 * port/src/common/remake_sublight_pc.c (the load-time slot, the events' calls), port/settings/hd/remake_3d_api/
 * sublight.inc (the light's blend; headless: remake_3d_stubs/subparams.c, nothing). */

#ifdef __cplusplus
extern "C" {
#endif

/* ours: a switch whose time the player's scripts don't give (a value passed in at run time, no remake files) blends
 * over this long, and a wait we can't read is none (the switch comes at the GameCube's moment) */
#define PORT_SUBPARAMS_DEFAULT_MS 500.0f
#define PORT_SUBPARAMS_DEFAULT_DELAY_MS 0.0f

/* ---- the switch table: every sub-params switch of the script modules the port plays, read from the player's own
 * remake scripts on the prep thread (port/remake_script_prep.h), cached in the user folder (remake_subswitch.tsv,
 * remade when the files' sizes or the table's version change). Any thread ---- */
typedef struct PortSubSwitch {
    char slot[16];    /* "C1".. or "default" (the set itself); "?" a slot the script works out */
    float ms;         /* the blend's length; < 0: not readable (the caller takes the default) */
    float atMs;       /* the waits before it in its function, from the function's start; < 0: not readable */
    float delayMs;    /* the wait the use keeps before it (0 none); < 0 not readable */
    char record[64];  /* a placed record the blend's length is taken from ("" none) */
} PortSubSwitch;

/* 1 the table is read (it may be empty: no remake files), 0 not yet (starts the reader; cheap every frame) */
int portRemakeSubSwitchReady(void);
/* the switch the port plays for one of its moments, by our own name for it ("charm_start", "arena_lights_2",
 * "cortez_curtain_close" ...: the list is remake_subswitch_pc.cpp's): its slot, time and the wait it keeps. 1 found
 * (fields that can't be read are < 0), 0 not (not read yet, no remake files, not in the player's scripts: the slot
 * is then the use's own and the times < 0) */
int portRemakeSubSwitchUse(const char* id, PortSubSwitch* out);
/* the slot a use switches to as the port names it ("C1"; "*" or "?" when the script decides) */
const char* portRemakeSubSwitchSlot(const char* id);
/* the script names the load-time reader matches, the player's own (kept as one-way keys in the switch table's file,
 * port/remake_names.h); a key their files don't answer stays a key, and matches nothing */
enum {
    PORT_SUBNAME_ROOM_SWITCH,  /* a room's switch call */
    PORT_SUBNAME_EYE_SWITCH,   /* the camera-height blend's call */
    PORT_SUBNAME_PLACE_SWITCH, /* the house doors' call */
    PORT_SUBNAME_EYE_Y,        /* the camera eye's height in the blend's expression */
    PORT_SUBNAME_MAP_ID,       /* the room-name test */
    PORT_SUBNAME_BOSS1_BEATEN, /* the chapter 1 boss's "beaten" test */
    PORT_SUBNAME_FADE_CLIP     /* the part of a record's clip name that marks its fade */
};
const char* portRemakeSubName(int id);
/* the battle stage `stage`'s (the remake's "<area>_<stage>") timed switches from its stage events, in time order:
 * the count (at most max written) */
int portRemakeSubSwitchStage(const char* stage, PortSubSwitch* out, int max);
/* the length of one of the remake's game frames in ms as its scripts define it; < 0 not readable */
float portRemakeSubFrameMs(void);

/* ---- the light ---- */

/* the slot remake room `room`'s load-time script leaves its light on ("C1".."C12"); "" none (or "default", or a
 * guard that can't be read on the GameCube's state). $TTYD_REMAKE_SUBPARAMS=0: always "". Game thread */
const char* portRemakeSubSlot(const char* room);
/* 1 when portRemakeSubSlot's last answer was "not now" (the bridge table or the script reader not ready yet: a first
 * launch's first room), so the room's light asks again later; 0 when it was the answer */
int portRemakeSubSlotPending(void);

/* during play (sublight.inc; headless: nothing): the light moves to slot `slot` ("C1"..; "default" or "": the set
 * itself), blended over `ms`. Game thread */
void portRemake3dSubParams(const char* slot, float ms);
/* the slot before the last switch ("default" none) */
const char* portRemake3dSubParamsPrev(void);
/* the battle stage the remake look's light is on ("<area>_<stage>"; "" in the field or not matched) */
const char* portRemake3dBattleStage(void);
/* portRemake3dSubParams with a use's switch (portRemakeSubSwitchUse): over the script's time, else the default.
 * Game thread */
void portRemakeSubParamsFrom(const char* id);

/* the level-up (src/battle/battle_seq_end.c): phase 1 the curtain comes down (the stage's light to C1), 2 it goes
 * up with the blocks (C2), 3 the level-up is over (back to default), each over 0.5 s, as the remake's level-up
 * switches them; the stage's own pieces follow each step (portRemake3dStageLevelUp). Game thread */
void portRemakeSubParamsLevelUp(int phase);

/* evt_fade_entry's hook (src/event/evt_fade.c): the fades the remake pairs with a light switch (Cortez's curtain
 * between his forms: the curtain's close takes his defeat event's first switch, its opening the second) */
void portRemakeSubParamsFade(int fadeType);

/* a field switch the room holds (sublight.inc; headless: nothing): as portRemake3dSubParams, and the room's light
 * keeps the slot through its own reloads (a house state, a battle's end) until the next switch or another room; the
 * same slot again does nothing. `record` non-null: over that placed record's fade clip (gor_01's floor change, as
 * the script times it), else, or if it has none, `ms`. Game thread */
void portRemakeSubParamsField(const char* slot, float ms, const char* record);

/* gor_01's bar and inn (house 03; rels/gor gor_01.c): CALL(portEvtRemakeSubHotel, GW(10)) with the floor the
 * GameCube's house03_f1f2_fade put Mario on (1 the bar, 2 the inn upstairs, 0 out: the close callbacks). The slot
 * and its time come from the room script's two hotel changes; out: the set again */
struct EventEntry;
int portEvtRemakeSubHotel(struct EventEntry* event, int isFirstCall);

/* a light switch at the GameCube's moment of a scene: CALL(portEvtRemakeSubParams, STRING("C2"), ms, delay ms) =
 * portRemakeSubParamsField(slot, ms, NULL) now, or `delay` ms later if Mario is still in the room. For cuts (0, 0)
 * and the port's own timings only; a remake event's timed switch takes portEvtRemakeSubSwitch. Does not wait */
int portEvtRemakeSubParams(struct EventEntry* event, int isFirstCall);
/* CALL(portEvtRemakeSubSwitch, STRING("charm_start")): one of the port's moments (portRemakeSubSwitchUse), its slot
 * over the script's time after the script's wait, as portEvtRemakeSubParams. Does not wait */
int portEvtRemakeSubSwitch(struct EventEntry* event, int isFirstCall);
/* the switch portRemakeSubParamsField makes `delayMs` from now, in this room only (sublight.inc) */
void portRemakeSubParamsFieldLater(const char* slot, float ms, float delayMs);
/* the Excess Express cabins (rels/rsh rsh.c evt_rsh_door_open / _close): CALL(portEvtRemakeSubCabin, LW(1), in)
 * with the cabin's room part ("heya_3".."heya_5"): each car's cabins take its set's first slots in order (heya_3 C1,
 * heya_4 C2, heya_5 C3: our own match of the GameCube's cabins to the remake's guest rooms); out the set again */
int portEvtRemakeSubCabin(struct EventEntry* event, int isFirstCall);

/* the field camera's eye this frame (GameCube world; remake_3d_pc.c roomDisp, before the room draws; headless:
 * nothing): a room whose load-time script blends a slot by the camera's height (gon_10's tower) takes it, by the
 * script's own expression */
void portRemake3dSubParamsEye(const float* eye);
/* the eye rule of remake room `room` (portRemakeSubSlot's rows): 1 and the slot plus t = (eye y - base) / span,
 * clamped 0..1, in the remake room's units; 0 none (or its guard is false now); -1 not readable yet. Game thread */
int portRemakeSubEyeRule(const char* room, char* slot, int slotSize, float* base, float* span);

/* a field map's load (remake_3d_pc.c portRemakeMapLoad, before the room is set): the held and due switches go */
void portRemakeSubParamsRoomLoad(void);

#ifdef __cplusplus
}
#endif

#endif
