#pragma once
/* Pixls v2 (0.6.0): every Super Paper Mario Pixl a full partner of its own.
 *
 * The framework (port/src/common/pixl_core_pc.c, pixl_battle_pc.c, pixl_gates_pc.c, pixl_sound_pc.c; the hooks in
 * port/src/aurora/pixl_aurora.c) and one file per Pixl (port/src/common/pixl_<name>_pc.c), each declaring its
 * PixlDef: the field ability on the partner button, its own gates (optional rewards placed per room), its battle
 * moves (custom EVT scripts on its own BattleWeapons), the animation map and text. This header is the spec
 * the Pixl files are written to.
 *
 * A Pixl still wears a TTYD partner's party slot (its host: spm_pixl_party_pc.c's kPixls, the per-host setting
 * spm_pixl_on_<host>): that gives it a party id, HP, rank (the host's, shared), save, menus and the battle unit it
 * moves. Nothing of the host is ever drawn or played for it (the hard rule): not its model, parts, props, motion or
 * field ability. The Pixl's own model (the linked disc's a/FRY_*) is drawn in the host's place, driven by the alias
 * table, the Pixl's own PixlAnimMap, or a script's override (pixlFieldAnim / pixlBtlAnim). */
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

struct PartyEntry;
struct MarioWork;
struct BattleWeapon;
struct BattleUnit;
struct EventEntry;

/* the Pixls, spm.h's order (1..PORT_SPM_PIXLS) */
enum {
    PIXL_NONE = 0,
    PIXL_TIPPI,
    PIXL_THOREAU,
    PIXL_BOOMER,
    PIXL_SLIM,
    PIXL_THUDLEY,
    PIXL_CARRIE,
    PIXL_FLEEP,
    PIXL_CUDGE,
    PIXL_DOTTIE,
    PIXL_BARRY,
    PIXL_DASHELL,
    PIXL_PICCOLO,
    PIXL_TIPTRON,
    PIXL_COUNT /* 14: ids 1..13 */
};

/* ---------------------------------------------------------------- the field */

/* a Pixl's field ability's state: the partner out's, and players 3's and 4's companions' (one runner each, the same
   Pixl never on two at once: its file's statics are one); work[]/iwork[] are the Pixl's own */
typedef struct PixlField {
    int which;                 /* PIXL_* */
    int host;                  /* party id it wears (1..7) */
    struct PartyEntry* party;  /* the host's party entry: the Pixl's body (position, direction, scale) */
    struct MarioWork* mario;
    int frame;                 /* frames since the ability started (0 on the first fieldFrame; passives: a count) */
    int step;                  /* the Pixl's own state machine */
    float pos[3];              /* scratch: a target, a start point... */
    float work[8];
    int iwork[8];
    int actor;                 /* who runs it: 0 the partner out with Mario, 1 player 3's companion, 2 player 4's
                                  (pixlCompanionPress); a companion's move is about its own place, never Mario's */
} PixlField;

enum { PIXL_RUN = 0, PIXL_DONE = 1 };

/* how the partner button is handled while this Pixl is out */
enum {
    PIXL_FIELD_NONE = 0, /* no ability yet: the button gives the buzzer (never the host's ability) */
    PIXL_FIELD_OWN,      /* the Pixl's own: fieldStart/fieldFrame/fieldEnd replace the host's use entirely */
    PIXL_FIELD_RIDE,     /* Yoshi's places only (Carrie, Dashell): the game's ride logic (Mario mounts, the ride's
                            speed and jump) with the Pixl's own look and fieldFrame each frame on top */
};

/* Mario states a Pixl's ability gives, which gates of the matching kind let through (pixlState) */
enum {
    PIXL_STATE_THIN = 1 << 0,   /* Slim: sideways */
    PIXL_STATE_SMALL = 1 << 1,  /* Dottie: shrunk */
    PIXL_STATE_RIDE = 1 << 2,   /* Carrie: Mario rides (hazards) */
    PIXL_STATE_FAST = 1 << 3,   /* Dashell: dashing */
    PIXL_STATE_GUARD = 1 << 4,  /* Barry: spiked guard (foes that touch Mario are hurt: first strike) */
    PIXL_STATE_HIDDEN = 1 << 5, /* untouchable (foes and Vivian-hide checks pass) */
    PIXL_STATE_UNSEEN = 1 << 6, /* field foes don't notice or chase Mario (sight only) */
    PIXL_STATE_HOLD = 1 << 7,   /* Thoreau holds something: no jump, hammer or doors */
};

/* -- Mario's look and body from a Pixl (all off at 1 / 0 / 0; the framework resets them when the Pixl goes) */
void pixlMarioScale(float s);   /* draw scale (Dottie's shrink) */
void pixlMarioSmallBody(int on);/* Dottie: tube-mode-height box, jump x0.6, walk x0.75 (tube passes stay curse-only) */
void pixlMarioFx(float rotY);   /* draw-only turn (Slim: edge-on); 0 off */
void pixlWaterWalk(int on);
void pixlMarioSpeed(float k);   /* Mario's walk/run speed times k (Barry's guard: 0.5) */     /* deep water holds a moving Mario (a shore-drop limit like Sushie's) */

struct NpcEntry;
/* a field touch that starts the battle with Mario's side striking first with w (its damage, statuses): 1 started */
int pixlFirstStrike(struct NpcEntry* npc, const struct BattleWeapon* w);
/* Mario's spin-jump floor break at xyz within r (only with Super Boots, as his own): 1 if something broke */
int pixlEmitSpinJump(const float xyz[3], float r);

/* ---------------------------------------------------------------- gates (optional content of the Pixl's own) */

enum {
    PIXL_GATE_BLAST = 1, /* Boomer: a cracked wall / rock; pixlGateHit from his blast */
    PIXL_GATE_GRAB,      /* Thoreau: a thing out of reach (a block to throw, an item on a ledge) */
    PIXL_GATE_POUND,     /* Thudley: a stake / floor switch / weak floor */
    PIXL_GATE_SMASH,     /* Cudge: a hammer block */
    PIXL_GATE_FLIP,      /* Fleep: a hidden panel / door behind the paper */
    PIXL_GATE_THIN,      /* Slim: a narrow gap (a barrier while Mario isn't PIXL_STATE_THIN) */
    PIXL_GATE_SMALL,     /* Dottie: a small door / pipe (a barrier while not PIXL_STATE_SMALL) */
    PIXL_GATE_HAZARD,    /* Carrie: spikes / thorns (hurt and a barrier while not PIXL_STATE_RIDE) */
    PIXL_GATE_SPEED,     /* Dashell: a gap or a closing door crossed only at a dash (PIXL_STATE_FAST) */
    PIXL_GATE_SONG,      /* Piccolo: a thing a song changes (a sleeper, a seal, a silent bell) */
    PIXL_GATE_GUARD,     /* Barry: a thing that bounces off spikes (a projectile trap, a thorn foe) */
    PIXL_GATE_HINT,      /* Tippi / Tiptron: a hidden thing shown by pointing at it */
    PIXL_GATE_KINDS
};

typedef struct PixlGate {
    const char* map;            /* the room ("hei_01") */
    unsigned char bit;          /* 0..15: the gate's save bit in its Pixl's range (its reward's is bit + 16) */
    unsigned char kind;         /* PIXL_GATE_* */
    unsigned char block;        /* 1: Mario can't pass its cylinder until solved (or while not in the kind's state) */
    unsigned char pad;
    float x, y, z;              /* its foot */
    float r, h;                 /* its cylinder: radius and height (hits and the barrier) */
    float rotY;                 /* its facing (degrees) */
    float scale;                /* its model's size (0: 1) */
    const char* model;          /* its look: a linked disc's model ("MOBJ_hip_kui", "EFF_block"), NULL invisible */
    const char* idle;           /* the model's animation while unsolved (NULL: its first) */
    const char* solvedAnim;     /* played once when solved (NULL: none); the model hides after unless keepSolved */
    unsigned char keepSolved;   /* 1: the model stays (solvedAnim's last frame) once solved */
    short reward;               /* an item id (ItemType) given where it stood when solved; 0 none; < 0 -n coins */
    short storyMin, storyMax;   /* only while GSW(0) is in [min, max] (-1: no bound) */
    void (*solved)(const struct PixlGate* g, int which); /* optional: the Pixl's own touch when solved */
    float stretchY;             /* its model's height over its width, times (0: as made): a dressed door rig
                                   (SPM's OFF_doorL, a 64 x 48 card) made door-shaped */
} PixlGate;

/* ---------------------------------------------------------------- battle */

typedef struct PixlMoveDef {
    const char* tag;          /* its message tag (name): "pixl_thoreau_grab"; the description is tag + "_desc" */
    const char* nameEn;       /* English name (tr() for the language; port/assets/lang/<code>/pixl-<name>.txt) */
    const char* descEn;       /* English description (the battle menu's help line) */
    struct BattleWeapon* weapon; /* the move: the Pixl's own BattleWeapon (its attackEvtScript the move's script),
                                    NULL: this slot unused (the slot is hidden, never the host's move) */
} PixlMoveDef;

/* A host's four move slots open as the host's: 0 and 1 at the start, 2 at Super rank, 3 at Ultra. */
#define PIXL_MOVES 4

/* the Pixl's own animation for one of the host's (by its whole name, "PNK_A_1", or by its kind letter, "D") */
typedef struct PixlAnimMap {
    const char* want; /* the host's animation name, or one letter: its kind (S W R T D A ... spm_pixl_party_pc.c) */
    const char* anim; /* the Pixl's (one of its model's: "O_2") */
    int fx;           /* PIXL_FX_* played with it (0 none) */
} PixlAnimMap;

/* procedural motion on top of an animation (the Pixls have ~10-19 animations, none for battle): additive,
   on the Pixl's own model, in its own space; presets, or pixlFxSet's raw values */
enum {
    PIXL_FX_NONE = 0,
    PIXL_FX_BOB,         /* a slow float up and down (idle) */
    PIXL_FX_FLINCH,      /* hurt: a squash back and a shake, 20 frames */
    PIXL_FX_SPIN,        /* a full turn about Y, 20 frames (looping while held) */
    PIXL_FX_SPIN_FAST,   /* 8 frames a turn */
    PIXL_FX_SQUASH,      /* land: squash then stretch back, 12 frames */
    PIXL_FX_STRETCH,     /* take-off: stretch up, 8 frames */
    PIXL_FX_WOBBLE,      /* dizzy / confused: a tilt wobble, looping */
    PIXL_FX_SWAY,        /* asleep: a slow sway and sink, looping */
    PIXL_FX_KO,          /* KO: tilt over, sink and dim, 30 frames, held */
    PIXL_FX_SHAKE,       /* charging: a fast shiver, looping */
    PIXL_FX_TILT_FWD,    /* lean into a move, held */
    PIXL_FX_FLASH,       /* a white flash, 10 frames */
    PIXL_FX_COUNT
};

/* ---------------------------------------------------------------- one Pixl */

typedef struct PixlDef {
    int which;            /* PIXL_* */
    const char* name;     /* "thoreau": its files, logs and tags */
    /* the field */
    int fieldMode;        /* PIXL_FIELD_* */
    int (*fieldStart)(PixlField* f);   /* the partner button: 1 go, 0 refused (the buzzer) */
    int (*fieldFrame)(PixlField* f);   /* each frame of it: PIXL_RUN or PIXL_DONE */
    void (*fieldEnd)(PixlField* f);    /* always after it (done, or cut: a battle, a room change, goodbye) */
    void (*fieldPassive)(PixlField* f);/* each field frame while it is out (f->step etc. are not the ability's) */
    unsigned stateWhileUsing;          /* PIXL_STATE_* Mario has while the ability runs (pixlState) */
    const PixlGate* gates;
    int gateCount;
    /* battle */
    PixlMoveDef moves[PIXL_MOVES];
    const PixlAnimMap* anims; /* over the shared alias table, first match wins (field and battle) */
    int animCount;
    /* text: English (tr() for the language) */
    const char* helpEn;       /* the Party tab's help line for it */
    const char* fieldHelpEn;  /* its field ability in one line (the partner button's help) */
    void (*init)(void);       /* once, at the game's start (register messages beyond the moves', etc.) */
    /* battle hooks (while this Pixl fights: self, its own unit, the partner's or a player 3/4 fighter's) */
    int (*btlEnemyAttack)(struct BattleUnit* self, int unitIndex); /* an enemy begins an attack: 1 cancels it */
    void (*btlContactHit)(struct BattleUnit* self, int attackerIndex, int targetIndex); /* a contact attack landed on
                                                                                           Mario's side */
    /* the field's PIXL_STATE_GUARD touch: the first strike with this weapon (NULL: none) */
    const struct BattleWeapon* guardWeapon;
    /* Mario's floor/wall attributes while this Pixl is out (where portPm64MarioAttr filters): the attr it keeps */
    int (*marioAttr)(int attr, const char* hitName);
    /* 1: its field ability also runs from a co-op player's companion (players 3 and 4: pixlCompanionPress). Only a
       Pixl whose fieldStart/fieldFrame/fieldEnd work from pixlFieldAnchor and leave Mario alone when f->actor > 0
       (no marioKeyOff, no pose, no Mario state, scale or speed). 0: the buzzer (PIXL_FIELD_RIDE: the baton) */
    int companionOk;
} PixlDef;

/* each Pixl's file defines its own: const PixlDef gPixl_<name> (pixl_registry_pc.c lists them) */
const PixlDef* pixlDef(int which);

/* ---------------------------------------------------------------- the framework's calls, for the Pixls' code */

/* the Pixl out with Mario in the field now (PIXL_*, 0 none), and the one fighting in battle */
int pixlOut(void);
int pixlInBattle(void);
/* the Pixl whose field ability runs now (PIXL_*, 0 none): the test harness's idle presses wait for it */
int pixlFieldRunning(void);
/* the host's rank (0 normal, 1 Super, 2 Ultra) for a Pixl */
int pixlRank(int which);

/* -- the place an ability works from: Mario's (live) for the partner (actor 0); for a companion (actor 1, 2) its own
   spot and facing as its move started (it stands for its move: the move drives its position, never its walk) */
void pixlFieldAnchor(const PixlField* f, float xyz[3]);
/* that facing: the game's display angle (degrees: MarioWork/PartyEntry displayDirectionTarget if target, else
   displayDirection) */
float pixlFieldDir(const PixlField* f, int target);

/* -- animation (field: the party out; the override holds until changed or cleared with NULL) */
void pixlFieldAnim(PixlField* f, const char* anim, int loop);
int pixlFieldAnimDone(PixlField* f); /* a once-played override reached its end */
void pixlFieldFx(PixlField* f, int fx);
/* raw transform on top: rotation (degrees about X, Y, Z), scale, offset (model units); all 0 and 1 to clear */
void pixlFieldFxSet(PixlField* f, float rx, float ry, float rz, float sx, float sy, float sz, float ox, float oy,
                    float oz);

/* -- Mario's states from the Pixl (gates, foes) */
unsigned pixlState(void);
void pixlStateSet(unsigned bits, int on);

/* -- gates */
/* the Pixl's own gate hits: gates of kind within r of xyz (and its height) solved; returns how many */
int pixlGateHit(int kind, const float xyz[3], float r);
/* the nearest unsolved gate of kind within r of xyz in this room (for aiming: Thoreau's reach, Tippi's point),
   NULL none */
const PixlGate* pixlGateNear(int kind, const float xyz[3], float r);
int pixlGateSolved(int which, int bit);
/* a gate's reward given at xyz (a GRAB gate's thing landing where it was thrown): solved + reward bits set */
void pixlGateReward(const PixlGate* g, const float xyz[3]);
/* a placed gate's model hidden (1: Thoreau carries it away) or shown again (0); not saved */
void pixlGateHide(const PixlGate* g, int hidden);

/* -- the host's story gates, done honestly by the Pixl's own action (each a host's check, fed from where the
   Pixl's ability acts; see FRAMEWORK.md "host contract"): 1 if something reacted */
int pixlEmitBlast(const float xyz[3]);          /* Bobbery's blast (CASE_COND_BOBBERY walls) */
int pixlEmitShellHit(const float xyz[3], float r); /* Koops' shell hitting (switches, blocks, items: hitobjAction) */
int pixlEmitShellReach(void); /* ... out along Mario's facing to the shell's reach (Pixls whose move stays by him) */
int pixlEmitBreath(const float xyz[3], float dir); /* Flurrie's gust: clears a cloud piece in reach at once */
void pixlEmitHide(int on);                      /* Vivian's hide (vivianGetStatus) */
int pixlEmitSniff(void);                        /* Ms. Mowz's find (hidden items near Mario) */
int pixlEmitTattle(void);                       /* Goombella's field Tattle (the NPC/foe Mario faces) */
/* a host's story gate within r of xyz that the host's ability would open (host = party id: 3 Bobbery's bomb walls,
   5 Flurrie's blow-away pieces), 1 with its spot in at[3] (may be NULL); for a "my friend could do that" hint */
int pixlHostGateNear(int host, const float xyz[3], float r, float at[3]);
/* the hooks' side (pixl_aurora.c): a Pixl's gust ray for cloudGetHitBreathout, Vivian's hide for vivianGetStatus */
struct HitEntry* pixlBreathRay(int ray, int* set);
int pixlHideStatus(int* status);
void pixlMarioSpec(void); /* marioSetSpec's post-hook */

/* -- effects: a linked disc model played once at a place (EFF_bakuhatu, EFF_counter, MOBJ_bom...), or TTYD's own
   effects (effdrv) directly. Returns a handle (>= 0) or -1. */
int pixlFxModel(const char* model, const char* anim, const float xyz[3], float scale, float rotY);
void pixlFxModelMove(int handle, const float xyz[3]);
void pixlFxModelEnd(int handle);
/* kept drawn (looping its animation) until pixlFxModelEnd, instead of ending after its animation's first loop */
void pixlFxModelKeep(int handle);

/* -- sound: Super Paper Mario's own (by its BRSAR label: WAVE and SEQ sounds, port/include/port/spm_sound.h) else
 * the TTYD sound. A handle (> 0) for pixlSfxStop, 0 if nothing played. Some SPM sounds loop until stopped (Tippi's
 * SFX_F_SEARCH_START1 / _NEAR1 / _POINT1, Boomer's fuse, Carrie's ride): the Pixl stops them (its end at the latest) */
int pixlSfx(const char* spmLabel, const char* ttydName);
int pixlSfxAt(const char* spmLabel, const char* ttydName, const float xyz[3]);
/* stops a sound pixlSfx started (0: nothing); every looping one is also stopped when a field ability ends */
void pixlSfxStop(int handle);
void pixlSfxStopLoops(void); /* (the framework, at an ability's end) */

/* -- text: a message tag the game's msgSearch finds, its text tr(english) in the game's language */
void pixlMsg(const char* tag, const char* english);

/* -- input: the game's pad (controller, keyboard, mouse and touch all arrive here: input parity) */
unsigned pixlPadHeld(void);
unsigned pixlPadPressed(void);
/* a click / tap / ping placed by player 1 this frame (ping_pc.c: it rides in the pad, so online and replays agree):
   1 and the spot on the ground, else 0 */
#define PIXL_PING 1
int pixlPing(float xyz[3]);

/* -- logs: "[pixl] <Pixl>: ..." (rows match these) */
void pixlLog(int which, const char* fmt, ...);

/* ---------------------------------------------------------------- players 3 and 4's companions (co-op)
 * A companion wearing a Pixl (second_player_pc.c's look) runs that Pixl's field ability from its own place, on its
 * player's X (coop_abilities_pc.c, the one-move-at-a-time rule's owner). The partner's runner (the partner button,
 * pixl_aurora.c) is untouched. Its pad is its player's (pixlPadHeld/Pressed read controller h + 1 while it runs);
 * Mario's states, look and body (pixlStateSet, pixlMario*), a ping and a Pixl first strike (the battle's first act
 * is the partner's) are never a companion's. */
/* helper h (1 player 3, 2 player 4)'s X on companion wearing Pixl pixl: 1 started (or its own move already running:
   the press is that move's), 0 refused (the buzzer: not companionOk, a ride, that Pixl already running anywhere,
   another Pixl ability running, a battle, a replay) */
int pixlCompanionPress(int h, struct PartyEntry* companion, int pixl);
void pixlCompanionFrame(void);                  /* coop_abilities_pc.c's frame: runs helpers 1 and 2's */
void pixlCompanionStop(int h, const char* why); /* a room change, a battle, a scene, the seat left, the look changed */
int pixlCompanionRunning(int h);                /* the Pixl helper h's companion runs now (PIXL_*), 0 none */
/* the runner whose Pixl code runs now: 0 the partner's (or none), 1 / 2 a companion's (pixl_sound_pc.c's loops,
   pixl_mario_pc.c's guards) */
int pixlFieldActorNow(void);
int pixlFieldActorHost(void); /* that companion's partner place (1..7), 0 the partner's runner */
/* spm_pixl_party_pc.c's draw of a companion (party: its field entry) as Pixl which: its running ability's override
   and motion on top (else pixlAnimOf's map alone, 0 from the Mtx); the end of a once-played override */
int pixlCompanionAnimFor(const struct PartyEntry* party, int which, const char* want, const char** anim, int* fx,
                         int* override);
int pixlCompanionLookMtx(const struct PartyEntry* party, int mapFx, float mtx[3][4]);
void pixlCompanionAnimEnded(const struct PartyEntry* party);
/* the companion entry's field ability places it (a flier's flight height is the ability's then) */
int pixlCompanionPlaced(const struct PartyEntry* party);

/* ---------------------------------------------------------------- battle scripts' user functions (EVT CALLs)
 * Every one takes the unit as BTL_UNIT_SELF etc. like btlevtcmd_*. Battle anims are the Pixl's own, on its own
 * model drawn in the host unit's place; the host's pose underneath may stay anything (it is never drawn). */
#ifdef USER_FUNC /* (include evt/evt_cmd.h before this header) */
/* pixlBtlAnim(unit, "A_1", loop): the Pixl plays its anim (NULL: back to the alias table) */
USER_FUNC(pixlBtlAnim);
/* pixlBtlAnimWait(unit): waits until a once-played anim ends */
USER_FUNC(pixlBtlAnimWait);
/* pixlBtlFx(unit, PIXL_FX_*) */
USER_FUNC(pixlBtlFx);
/* pixlBtlFxSet(unit, FLOAT rx, ry, rz, sx, sy, sz, ox, oy, oz) */
USER_FUNC(pixlBtlFxSet);
/* pixlBtlSfx(unit, "spm label" or 0, "TTYD sound name") */
USER_FUNC(pixlBtlSfx);
/* pixlBtlFxModel(unit, "EFF_bakuhatu", "anim" or 0, FLOAT x, y, z, FLOAT scale) */
USER_FUNC(pixlBtlFxModel);
/* pixlBtlAcPress(unit): a timed A press's window (ac_timing_a, set up and started), in place of the jumps' flag on,
 * half the window, flag off: the move held where its hit lands, the timing ring closing on the game's A, the A lit
 * the whole window (the game's width); btlevtcmd_ResultAC right after */
USER_FUNC(pixlBtlAcPress);
/* the game's own numbers by the command's difficulty (set with btlevtcmd_AcSetDifficulty first: the Simplifiers,
 * Unsimplifiers and Accessibility's wider windows move it), never one difficulty's fixed: into LW(0) (LW(1), LW(2)) */
/* the buttons in order (ac_button_down): Shade Fist's time limit, LW(0) */
#define PIXL_AC_BUTTONS_TIME                                                                                           \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                             \
    SUBTRACT(LW(0), 3)                                                                                                 \
    SWITCH(LW(0))                                                                                                      \
        CASE_LESS_OR_EQUAL(-3)                                                                                         \
        SET_VALUE(LW(0), 420)                                                                                          \
        CASE_EQUAL(-2)                                                                                                 \
        SET_VALUE(LW(0), 330)                                                                                          \
        CASE_EQUAL(-1)                                                                                                 \
        SET_VALUE(LW(0), 270)                                                                                          \
        CASE_EQUAL(0)                                                                                                  \
        SET_VALUE(LW(0), 240)                                                                                          \
        CASE_EQUAL(1)                                                                                                  \
        SET_VALUE(LW(0), 200)                                                                                          \
        CASE_EQUAL(2)                                                                                                  \
        SET_VALUE(LW(0), 160)                                                                                          \
        CASE_DEFAULT                                                                                                   \
        SET_VALUE(LW(0), 120)                                                                                          \
    END_SWITCH
/* hold A, let go when it lights (ac_power_gauge mode 2): Bobbery's Bomb's fill time LW(0) and lit span LW(1) */
#define PIXL_AC_BOMB_GAUGE                                                                                             \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                             \
    SUBTRACT(LW(0), 3)                                                                                                 \
    SET_VALUE(LW(1), LW(0))                                                                                            \
    SET_VALUE(LW(0), 120)                                                                                              \
    SWITCH(LW(1))                                                                                                      \
        CASE_LESS_OR_EQUAL(-3)                                                                                         \
        SET_VALUE(LW(1), 60)                                                                                           \
        CASE_EQUAL(-2)                                                                                                 \
        SET_VALUE(LW(1), 45)                                                                                           \
        CASE_EQUAL(-1)                                                                                                 \
        SET_VALUE(LW(1), 30)                                                                                           \
        CASE_EQUAL(0)                                                                                                  \
        SET_VALUE(LW(1), 25)                                                                                           \
        CASE_EQUAL(1)                                                                                                  \
        SET_VALUE(LW(1), 20)                                                                                           \
        CASE_EQUAL(2)                                                                                                  \
        SET_VALUE(LW(1), 12)                                                                                           \
        CASE_DEFAULT                                                                                                   \
        SET_VALUE(LW(1), 6)                                                                                            \
    END_SWITCH
/* a flying Pixl's speed in battle (units a frame, btlevtcmd_MovePosition with 0 frames: by the distance), as
   quick as TTYD's partners go to a foe. Fixed 90-150 frame flights held the command back 2-3 s (playtest1) */
#define PIXL_FLY_SPEED 6.0f
/* mash A to fill the gauge (ac_repeatedly_lv): Bob-ombast's time LW(0), gain LW(1) and loss LW(2) */
#define PIXL_AC_MASH_GAUGE                                                                                             \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                             \
    SUBTRACT(LW(0), 3)                                                                                                 \
    SWITCH(LW(0))                                                                                                      \
        CASE_LESS_OR_EQUAL(-3)                                                                                         \
        SET_VALUE(LW(0), 300)                                                                                          \
        SET_VALUE(LW(1), 20)                                                                                           \
        SET_VALUE(LW(2), 20)                                                                                           \
        CASE_EQUAL(-2)                                                                                                 \
        SET_VALUE(LW(0), 270)                                                                                          \
        SET_VALUE(LW(1), 18)                                                                                           \
        SET_VALUE(LW(2), 22)                                                                                           \
        CASE_EQUAL(-1)                                                                                                 \
        SET_VALUE(LW(0), 255)                                                                                          \
        SET_VALUE(LW(1), 17)                                                                                           \
        SET_VALUE(LW(2), 23)                                                                                           \
        CASE_EQUAL(0)                                                                                                  \
        SET_VALUE(LW(0), 225)                                                                                          \
        SET_VALUE(LW(1), 16)                                                                                           \
        SET_VALUE(LW(2), 24)                                                                                           \
        CASE_EQUAL(1)                                                                                                  \
        SET_VALUE(LW(0), 210)                                                                                          \
        SET_VALUE(LW(1), 15)                                                                                           \
        SET_VALUE(LW(2), 26)                                                                                           \
        CASE_EQUAL(2)                                                                                                  \
        SET_VALUE(LW(0), 180)                                                                                          \
        SET_VALUE(LW(1), 14)                                                                                           \
        SET_VALUE(LW(2), 28)                                                                                           \
        CASE_DEFAULT                                                                                                   \
        SET_VALUE(LW(0), 150)                                                                                          \
        SET_VALUE(LW(1), 13)                                                                                           \
        SET_VALUE(LW(2), 28)                                                                                           \
    END_SWITCH
/* pixlBtlRank(LW(n)): the Pixl's (host's) rank 0..2 */
USER_FUNC(pixlBtlRank);
/* pixlBtlLog(unit, "text"): a "[pixl] <Pixl>: text" line (rows) */
USER_FUNC(pixlBtlLog);
/* pixlBtlReleaseHeld(): at a move's end (LABEL(90)): a foe still frozen in a Gulp-style hold (damage pattern 2)
 * let go, home and shown; a move that holds a foe calls it so a missed throw never leaves the battle waiting */
USER_FUNC(pixlBtlReleaseHeld);
/* pixlBtlSelfStatus(unit, weapon): the weapon's buffs straight on the Pixl's own unit; never a damage check on the
 * acting unit itself (its damage event replaces the move's script) */
USER_FUNC(pixlBtlSelfStatus);
/* pixlBtlPlanted(unit, 1|0): the Pixl stays out of its home spot on purpose between turns (Boomer's Remote Blast,
 * planted on a foe until it blows): the after-move check (pixlBtlAfterMove) lets it be; 0 when it is home again */
USER_FUNC(pixlBtlPlanted);
#endif
/* battle_event_cmd.c (btlevtcmd_CheckDamage, TARGET_PC): attacker's move cut short by a counter; a Pixl's look
 * back to plain and any held foe let go */
struct BattleUnit;
void pixlBtlMoveCut(struct BattleUnit* attacker);
/* battle_event_cmd.c (btlevtcmd_StartWaitEvent, TARGET_PC): a Pixl's turn over: logs whether it is back home, shown
 * and plain ("[pixl] X: after the move: home and shown" / "NOT BACK (why)": the battle rows fail on the latter) */
void pixlBtlAfterMove(struct BattleUnit* unit);
/* battle_event_cmd.c (btlevtcmd_ResultAC): 1 when a Pixl's action command kept its move waiting 15 s (ended as a
 * miss, logged); first: the call's first frame */
struct BattleWork;
int pixlBtlAcStuck(struct BattleWork* wp, int first);
/* battle_event_cmd.c (btlevtcmd_StartAC): 1 while a Pixl's StartAC came in the same frame as its SetupAC (the
 * command never ran its first frame: its numbers unset, so it misses or never ends); waits the game's own 22 frames */
int pixlBtlAcStartWait(struct BattleWork* wp, int first);

/* ---------------------------------------------------------------- the framework's own wiring (not for Pixl files) */
void pixlInit(void);
void portPixlInit(void); /* port/src/aurora/pixl_aurora.c: the hooks */
void pixlFrame(void);   /* each frame, from portSpmModelsFrame */
int pixlFieldUse(struct PartyEntry* party, int host); /* the host's use_func pre-hook: 1 handled */
void pixlRideFrame(struct PartyEntry* party);         /* yoshi_use's post-hook */
int pixlAnimFor(int host, int battle, const char* want, const char** anim, int* fx, int* override);
/* Pixl which's own animation map alone, no script's override (a co-op player's companion drawn as it) */
int pixlAnimOf(int which, const char* want, const char** anim, int* fx);
struct BattleCommand;
int pixlOwnMoves(void); /* "Pixl moves": 1 their own (default), 0 TTYD (the host partner's moves, look only) */
int pixlHasMoves(int which);
int pixlMovesV2(int which, struct BattleCommand* cmd, int from, int* num); /* 1: the list is the Pixl's own */
int pixlFieldButton(int* ok);                /* partyDoWork's pre-hook: 1 handled, *ok its answer */
void pixlFieldButtonWhy(int main);           /* marioUseParty(Main)'s pre-hooks: logs why a press went */
void pixlAnimEnded(int host, int battle);    /* a once-played override reached its end */
int pixlLookMtx(int host, int battle, int mapFx, float mtx[3][4]);
int pixlBarrierPush(void);
struct NpcEntry* pixlFieldTouch(struct NpcEntry* npc, unsigned* kind); /* npcdrv.c's touch check */
/* a Pixl's field strike waits for the touch check: npcdrv.c takes it even while the Pixl's ability holds Mario's keys
   (Cudge's swing, Fleep's flip, Thudley's thud; the check skipped every keys-off frame, so it never landed) */
int pixlStrikePending(void);
struct BattleWeapon* pixlFirstAttackWeapon(void);
/* battle_seq.c's first act: a Pixl's first strike runs its move's own script (GetSelectEnemy, the menu's weapon), so
   the move is given the struck foe as its one target and w as the weapon picked (NULL: none, every first act's start).
   pixlFirstActWeapon: that weapon while the first act runs (battle_seq_command.c BattleGetSelectWeapon), else NULL */
void pixlFirstAct(struct BattleWork* wp, struct BattleWeapon* w, struct BattleUnit* target);
struct BattleWeapon* pixlFirstActWeapon(void);
int pixlBtlEnemyAttack(int unitIndex); /* battle_seq.c, an enemy's act: 1 the Pixl's btlEnemyAttack stopped it */
struct BattleUnit;
void pixlBtlDamage(struct BattleUnit* attacker, struct BattleUnit* target, struct BattleWeapon* weapon); /* battle_seq.c: the Pixl's first strike (type 7), NULL none */
struct HitEntry;
int pixlMarioAttr(int attr, struct HitEntry* hit); /* the out Pixl's marioAttr (pm64_field_pc.c portPm64MarioAttr) */                   /* pixl_gates_pc.c */
int pixlPlayChanged(void); /* any Pixl's custom move or gate on: changes play (online room check, replays) */

#ifdef __cplusplus
}
#endif
