#ifndef PORT_REMAKE_SCRIPT_H
#define PORT_REMAKE_SCRIPT_H
/* The remake's room scripts at run time: its compiled AngelScript modules (script/<dir>/<name>.bin.zst: zstd, an "ASF" header
 * with the imported modules' paths, then the stock AngelScript 2.35.0 asCWriter stream with no debug info), read from
 * the player's own remake files through port/remake_elf.h, never shipped. A symbolic reader turns every script
 * function into its statements (calls with side effects, global stores) each with the GUARD it runs under: an OR of
 * ANDs over literals such as a story flag, a call's "!ns::fn()", "seq < STG2_25" (seq = the story step). Per room it
 * walks what runs when the room loads (prepare(), start(), every map object record's evt_init + evt_init2 and every
 * NPC record's evt_init, into module calls and run("ns::fn")), the same
 * rows as the game-data extractor's conditions.csv (states.csv = the rows whose action changes what is drawn).
 * Story steps are the remake's EventFlg names (data/event/EventFlg.elf); their GameCube sequence (GSW 0) is
 * index + (index >= 186 ? 1 : 0) (GC 186 has no remake step).
 * Game thread or one worker, not both at once. */
#ifdef __cplusplus
extern "C" {
#endif

/* one AND term of a condition. The story step is folded into a window over the remake's EventFlg indices
 * (seqLo..seqHi, inclusive, minus excl[]) and the same window in GameCube sequence values (gcLo..gcHi) */
typedef struct RtTerm {
    int seqLo, seqHi;
    int gcLo, gcHi;
    int nExcl;
    const int* excl;          /* remake EventFlg indices left out of the window */
    int nLits;
    const char* const* lits;  /* the other literals, sorted: "GSWF_X", "!GSWF_X", "ns::fn()",
                               * "sw::GSW_X == 3", "<complex>" (too big to keep), "loop_v12 < ..." (opaque) */
} RtTerm;

typedef struct RtStmt {
    const char* target;      /* "mobj:<record>", "aobj:", "npc:", "item:", "party:", "eft:", "gmap:<name>"; "" none */
    const char* action;      /* "chr::Show", "gmap::<call>", ...; "=" for a store (target = the variable). The
                              * player's names: the tables' keys compare with rtNameEq (port/remake_names.h) */
    int nArgs;
    const char* const* args; /* the call's other arguments as text ("\"C2\"", "1.5", "GSWF_X"), the stored value */
    int nTerms;              /* OR of these (never 0: rows that can never run are left out) */
    const RtTerm* terms;
    const char* condition;   /* the condition as conditions.csv writes it ("always", "a && b || ...") */
    const char* gcSeq;       /* "lo-hi lo-hi" GameCube sequence windows, as conditions.csv writes them */
    const char* func;        /* the script function it is in ("gor_01::nancy_init") */
    const char* entry;       /* what ran it: "prepare", "start", "mobj:<record>.evt_init", "npc:<name>.evt_init" */
    const char* module;      /* the module's file name ("gor_01.bin") */
    int isState;             /* 1: one of states.csv's actions (show/hide, anims, positions, nodes, collision) */
} RtStmt;

/* the remake folder to read (NULL: the port's, port/remake_music.h), and the user folder for the cache (NULL: none).
 * Clears what was read before. */
void rtScriptSetup(const char* remakeRoot, const char* userDir);

/* the load-time statements of one room (a MapId name: "gor_01"), in the extractor's order; the count, 0 none,
 * -1 when the remake's files can't be read (no remake folder, no Zstandard in this build). Read into statements on
 * the first ask, then kept; the pointers stay valid until rtScriptSetup/rtScriptReset */
int rtScriptRoom(const char* room, const RtStmt** out);
/* every room at once: from <userDir>/remake_script_rooms.tsv when it was made from the same files (their sizes),
 * else read into statements, then cached. The number of rows; -1 as above */
int rtScriptLoadAll(void);
int rtScriptRoomCount(void);             /* MapId's rooms, in its order */
const char* rtScriptRoomName(int i);
void rtScriptReset(void);

/* the story steps (EventFlg): count, name, the index of a name (-1 none), the GameCube sequence value of an index */
int rtScriptSeqCount(void);
const char* rtScriptSeqName(int i);
int rtScriptSeqFind(const char* name);
int rtScriptSeqToGc(int i);

/* ---- one module, for tools that need more than the rooms' load-time rows (flag usage, cutscene shots) ---- */
typedef struct RtScript RtScript;
/* "script/wld/fld/map/gor/gor_01.bin" (".zst" is added when the file is compressed); NULL when it can't */
RtScript* rtScriptLoad(const char* rel);
/* the same, with two more things followed in its functions' statements: a local that holds a different whole number
 * on each way in turns a test of it into those ways' conditions (no opaque "phi_vN == 3" literals), and a value
 * assigned onto an object the function made (a Vec3 local) is that value where it is passed ("Vec3(1, 2, 3)") */
RtScript* rtScriptLoadFolded(const char* rel);
/* the same, with an object's members told apart by their place: a member read is "this.prop@<n>" and a write onto a
 * member a store (action "=") to "prop@<n>", so a value a function puts into an event's argument object can be
 * followed to the event that reads it */
RtScript* rtScriptLoadProps(const char* rel);
void rtScriptFree(RtScript* s);
int rtScriptDepCount(const RtScript* s);              /* the modules it imports (paths as above) */
const char* rtScriptDep(const RtScript* s, int i);
int rtScriptFuncCount(const RtScript* s); /* functions with code: module functions, class methods, virtual method bodies */
const char* rtScriptFuncName(const RtScript* s, int i);      /* "nancy_init" */
const char* rtScriptFuncNamespace(const RtScript* s, int i); /* "gor_01" ("" for methods and global ones) */
const char* rtScriptFuncQualName(const RtScript* s, int i);  /* "gor_01::nancy_init", "Class::method" */
int rtScriptFuncFind(const RtScript* s, const char* qualName); /* -1 none */
/* the distinct globals of one script type a function pushes, in bytecode order (type "sw::gswf": story flags,
 * "sw::gsw": story words); names stay valid with the module. The count (at most max are written) */
int rtScriptFuncGlobals(const RtScript* s, int i, const char* type, const char** names, int max);
/* the module's globals, declared and used, whose names start with prefix (NULL or "": all), declared first; names
 * stay valid with the module; a name may repeat. The count (at most max are written) */
int rtScriptGlobalNames(const RtScript* s, const char* prefix, const char** names, int max);
/* the globals of one script type the module declares, in declaration order (type as rtScriptFuncGlobals); names stay
 * valid with the module. The count (at most max are written) */
int rtScriptDeclGlobals(const RtScript* s, const char* type, const char** names, int max);
/* every statement of a function (calls with side effects, stores) with its guard, in code order; target/entry are
 * "" (no walk), action = the called function's qualified name; args include a method's object first. The count;
 * valid until the module is freed */
int rtScriptFuncStmts(RtScript* s, int i, const RtStmt** out);

/* ---- cutscene camera shots: the camera calls of every function in a room's modules (its own and the /fld/map/
 * modules it imports: the room's parts), module by module, in code order. Names are the player's (compare with
 * rtNameEq, port/remake_names.h) ---- */
typedef struct RtCamShot {
    const char* room;      /* the MapId room asked for */
    const char* module;    /* "<module>.bin" */
    const char* func;      /* "dmo_00::<function>" */
    int order;             /* its index among the function's camera calls */
    const char* kind;      /* the camera call's name past "cam::" (remake_script_pc.cpp's kKinds: the event shot, its
                            * recast and relative forms, the timed state calls, the road, the helper's event shot as
                            * "Evt::...", and the two one-point calls, eye or at) */
    /* how far the points can be worked out without running the game: 'a' Vec3 literals; 'b' constant expressions
     * (script globals such as OFFSET_<room> and the scale, Vec3 arithmetic): folded into eye/at; 'c' relative to
     * characters: rtScriptCamShotEval with the live positions (and eyeChr/atChr + offsets when one character's
     * position plus a constant); 'd' needs other run-time values (parameters, loops, timers, other calls); 0 no points */
    char evalClass;
    float eye[3], at[3];   /* remake units (after the scale and OFFSET_<room>); NaN when not folded */
    float recast[3];       /* the recast call's third point (NaN otherwise) */
    const char* eyeTail;   /* what the script does to a Vec3 literal: "" (remake units), ".opMul(<the scale>).opAdd(OFFSET_
                            * gor_01)" (GameCube units: compare with evt_cam3d_evt_set's literals), other expressions */
    const char* atTail;
    int gcUnits;           /* 1: eye and at are GameCube literals (both tails start ".opMul(<the scale>)") */
    float gcEye[3], gcAt[3]; /* gcUnits: the GameCube literals themselves (NaN otherwise) */
    int relative;          /* 1: offsets from a character (the relative call) */
    const char* eyeChr;    /* class 'c' with one character: "player:", "npc:<JP name>", "mobj:<record>", "party:<..>",
                            * "chr:<name>"; "" otherwise. eye = that character's remake position + eyeOfs */
    float eyeOfs[3];
    const char* atChr;
    float atOfs[3];
    float ms;              /* the move time (NaN none) */
    const char* moveType;  /* the move's type or easing argument as text, "" */
    const char* condition; /* the guard inside the function (conditions.csv's text) */
    const char* eyeExpr;   /* the eye and at arguments as the reader writes them */
    const char* atExpr;
    const char* args;      /* every argument as text, " | " between */
} RtCamShot;
/* the room's shots (a MapId name); the count, -1 no remake files. Kept until rtScriptSetup/rtScriptReset */
int rtScriptCamShots(const char* room, const RtCamShot** out);

/* a character's live position in REMAKE units (the caller converts from the GameCube actor with the room's fit):
 * kind "player" (Mario), "party" (the partner: name "following" for the following partner's handle, else the
 * script's argument), "npc"/"chr" (name = the remake's JP NPC name; "me" = the NPC whose event is running),
 * "mobj"/"aobj"/"item" (record name). what 0: position -> out[0..2]; 1: render height, 2: hit height -> out[0].
 * Return 1 when known, 0 not */
typedef int (*RtCamResolve)(void* user, const char* kind, const char* name, int what, float out[3]);
/* eye and at of a shot of class 'a', 'b' or 'c' (resolver needed for 'c'); 1 done, 0 can't */
int rtScriptCamShotEval(const RtCamShot* shot, RtCamResolve resolve, void* user, float eye[3], float at[3]);
/* any expression text of the room's scripts: 1 a number (out[0]), 3 a vector, 0 can't */
int rtScriptEvalExpr(const char* room, const char* text, RtCamResolve resolve, void* user, float out[3]);
/* the remake's scale global (GameCube units -> remake units) as the room's scripts define it; NaN unknown */
float rtScriptGcScale(const char* room);

#ifdef __cplusplus
}
#endif
#endif
