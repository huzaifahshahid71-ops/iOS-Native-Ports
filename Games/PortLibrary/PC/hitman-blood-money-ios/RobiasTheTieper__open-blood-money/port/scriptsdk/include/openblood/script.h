/* The script SDK: write a scene script in C.

   A script is a set of states. The engine runs the current state's run
   function, which waits by returning; the next call resumes it where it left
   off. The macros below produce the same tables and the same calling
   protocol as the scripts on the disc, and call the runtime that every level's
   module contains. docs/internals/scripts/script-sdk.md describes the model. */
#ifndef OPENBLOOD_SCRIPTSDK_SCRIPT_H
#define OPENBLOOD_SCRIPTSDK_SCRIPT_H

#include "openblood/engine.h"

/* ---------------------------------------------------------------------------
   The structures the engine and the scripts share (src/engine/eventsbase/scriptc.h). */

struct _AsyncCall_Struct {
    struct _AsyncCall_Struct *m_pNext;
    float m_fStoredNextRun;
    struct _LocalVarEntry *m_pLVE;
};
typedef char check_async_call_ee_size[(sizeof(void *) != 4 || sizeof(struct _AsyncCall_Struct) == 12) ? 1 : -1];

typedef struct _ScriptState ScriptState;
typedef struct _FUNCTIONCONTROLLER FUNCTIONCONTROLLER;
typedef struct _STATECONTROLLER STATECONTROLLER;
typedef struct _SCRIPTCREATOR SCRIPTCREATOR;

/* A function's frame: this header, then its arguments and local variables. */
typedef struct _LocalVarEntry {
    const FUNCTIONCONTROLLER *m_pFunctionController;
    struct _LocalVarEntry *m_pNextVariables;   /* the frame of a function this one calls */
    struct _LocalVarEntry *m_pPrevVariables;
    unsigned short m_lFunctionIndex;           /* where to resume; bit 15 is set during a message */
    unsigned short m_lExitFunctionIndex;
    unsigned short m_lNextVariablesSize;
    unsigned short m_lAlignment;
} LocalVarEntry;

struct _FUNCTIONCONTROLLER {
    float (*m_pEntryPoint)(ScriptState *pSS);
    unsigned short m_lInputSize;               /* frame header, arguments and locals */
    unsigned short m_lDataSize;                /* locals, cleared on every call */
    unsigned short *m_lStringOffsets;
};

struct _STATECONTROLLER {
    const FUNCTIONCONTROLLER *m_pRun;
    const FUNCTIONCONTROLLER *m_pEnter;
    const FUNCTIONCONTROLLER *m_pDestroy;
    void (*ProcessMessage)(ScriptState *pSS, ZMSG msg, void *pData);
    const void *m_pFunctionsVirtualTable;
    unsigned short m_lLevel;                   /* 1 for the root, one more per nesting */
    unsigned short m_lScriptLevel;
    const STATECONTROLLER *m_pParent;
    unsigned short *m_lStringOffsets;
};

typedef enum { FIXUP_END,
    FIXUP_STRINGS,
    FIXUP_SCRIPTSTATES,
    FIXUP_CODEPOINTERS,
    FIXUP_EVENTREFS,
    FIXUP_CODEPOINTERS_ALT,
    FIXUP_ENTERS } FIXUPCODE;

typedef enum { SIT_BYTE,
    SIT_SHORT,
    SIT_LONG,
    SIT_FLOAT,
    SIT_STRING,
    SIT_REF,
    SIT_END } SCRIPTIMPORTTYPE;

typedef struct {
    unsigned short m_SIT : 3;
    unsigned short m_lAmount : 13;
} SCRIPTIMPORT;

typedef enum { SGST_RAW,
    SGST_STRING,
    SGST_THREAD,
    SGST_STATEREF,
    SGST_EVENTREF,
    SGST_END } SAVEGAMESTATICSTYPE;

typedef struct {
    unsigned int m_eType : 8;
    unsigned int m_lSize : 24;
    void *m_pAddr;
} SAVEGAMESTATICS;

struct _SCRIPTCREATOR {
    const char *m_pName;
    int m_lScriptVariablesSize;
    int m_lStateVariablesSize;
    const STATECONTROLLER *m_pStateController;
    const SCRIPTCREATOR *m_pParentCreator;
    const void *m_pStatesVirtualTable;
    void (*ProcessMessage)(ScriptState *pSS, ZMSG msg, void *pData);
    void (*Initialize)(void);
    const SAVEGAMESTATICS *m_pSaveGameStatics;
    void (*Imports)(ScriptState *pSS);
    void (*StaticImports)(ScriptState *pSS);
    void (*UnpackResources)(ScriptState *pSS);
    void (*UnpackStaticResources)(ScriptState *pSS);
    const SCRIPTIMPORT *m_pImports;
};

typedef struct _AsyncCall_Struct AsyncCall_Struct;
typedef struct _MessageCue MessageCue;

struct _ScriptState {
    void *m_pScriptVariables;
    const SCRIPTCREATOR *m_pCreator;
    REF m_rThis;                               /* the object the script runs on */
    LocalVarEntry *m_pVariables;               /* the running function's frame */
    void *m_pStateVariables;
    const STATECONTROLLER *m_pStateController;
    const STATECONTROLLER *m_pPreviousStateController;
    const STATECONTROLLER *m_pNextStateController;
    ZMSG m_msgWaitForEvent;
    unsigned short m_Flags;
    AsyncCall_Struct *m_pAsyncCall;
    AsyncCall_Struct *m_pAsyncCallLast;
    const SCRIPTCREATOR *m_pMessageHandler;
    ScriptState *m_pAlienCall;
    const void *m_pFunctionsVirtualTable;
    void *m_pThreadInfo;
    MessageCue *m_pMessageCue;
};

/* The engine's service table, SF. */
typedef struct {
    void (*SetForkStateController)(const STATECONTROLLER *pForkStateController);
    ScriptState *(*GetForkThread)(void);
    void (*Sleep)(float fTime);
    void (*StopThread)(ScriptState *pSS);
    void (*TerminateThread)(ScriptState *pSS);
    void (*ResumeThread)(ScriptState *pSS);
    /* The engine's function returns bool. The scripts' own header gave it a
       32-bit result: the PC build tests all of eax after every call. */
    int (*CheckTimeout)(void);
    void (*SendCommand)(REF rRef, ZMSG msg, void *pData, REF rCaller);
    void (*SendScriptCommand)(REF rRef, ZMSG msg, void *pData, REF rCaller);
    void (*DebugPrint)(const char *szMessage, ...);
    void (*Pack)(void *pData, unsigned int length);
    void (*Unpack)(void *pData, unsigned int length);
    void (*Input)(void *pData, unsigned int length);
    void (*GetZDefine)(const char *pStr, void *pData, unsigned int length);
    void *(*Alloc)(unsigned int lSize);
    void *(*AllocNM)(unsigned int lSize);
    void (*Free)(void *pAddr);
    void (*FreeNM)(void *pAddr);
    void (*RunNoBreak)(ScriptState *pSS);
    REF (*FindScriptStateByRef)(REF rRef, const char *pName);
    const FUNCTIONCONTROLLER *(*GetAlienVirtualTableEntry)(REF rAlien, int lOffset);
    ScriptState *(*GetAlienScriptState)(REF rAlien);
    REF (*GetRootScriptStateRef)(void);
    void *(*Memcpy)(void *dest, const void *source, unsigned int size);
    void (*Memset)(void *dest, const char lVal, unsigned int size);
    int (*GetPriority)(ScriptState *pSS);
    void (*SetPriority)(ScriptState *pSS, int lPriority);
} SCRIPTFUNCTIONS;

extern SCRIPTFUNCTIONS SF;

/* ---------------------------------------------------------------------------
   The translator's runtime, which every level's module contains. The build
   finds each one in the module by its code. */

extern LocalVarEntry *__ob_rt_frame(ScriptState *pSS);
extern float __ob_rt_return(ScriptState *pSS);
extern void __ob_rt_call(ScriptState *pSS, LocalVarEntry *pFrame, unsigned int lResume,
    const FUNCTIONCONTROLLER *pFunction);
extern void __ob_rt_call_state(ScriptState *pSS, LocalVarEntry *pFrame, unsigned int lResume,
    const FUNCTIONCONTROLLER *pFunction);
extern const FUNCTIONCONTROLLER __ob_rt_change_state;
/* The rest of the runtime, which decompiled scripts call. The names and
   signatures are read from the code and its callers. */
extern void __ob_rt_call_any(ScriptState *pSS, LocalVarEntry *pFrame, unsigned int lResume,
    const FUNCTIONCONTROLLER *pFunction);
extern void __ob_rt_queue_call(ScriptState *pSS, LocalVarEntry *pFrame, unsigned int lResume,
    const FUNCTIONCONTROLLER *pFunction);
extern int __ob_rt_check_timeout(ScriptState *pSS, unsigned int lResume);
extern float __ob_rt_alien_call(ScriptState *pSS, REF rAlien, LocalVarEntry *pFrame, unsigned int lResume,
    const FUNCTIONCONTROLLER *pFunction);
extern void __ob_rt_unwind(ScriptState *pSS);
extern void __ob_rt_state_distance(const STATECONTROLLER *pFrom, const STATECONTROLLER *pTo,
    unsigned short *pUp, unsigned short *pDown);
extern void __ob_rt_free_async(ScriptState *pSS, AsyncCall_Struct *pCall);
extern void *__ob_rt_copy_async(ScriptState *pSS, void *pData, unsigned int lSize);
extern float __ob_rt_change_state_function(ScriptState *pSS);
extern float __ob_rt_transition_function(ScriptState *pSS);
extern const FUNCTIONCONTROLLER __ob_rt_transition;

/* What a function returns to the scheduler besides a time to wait. */
#define SC_YIELD (-7.0f)          /* yield and re-run on next scheduler tick */
#define SC_FORK (-4.0f)           /* fork a new thread at the configured state */
#define SC_CONTINUE (-3.0f)       /* run the frame on top now */
#define SC_TERMINATE (-2.0f)      /* end the script */
#define SC_SUSPEND (-1.0f)        /* run again only when a message wakes it */

/* The argument of the runtime's ChangeState function. */
#define SC_CHANGE_STATE_TARGET 0x1c

/* Resume points: a function's index while it is being left. */
#define SC_EXIT 0x7fff
#define SC_DONE 0x7ffe
#define SC_FRAME_IN_MESSAGE 0x8000

/* Visible-object type masks for Zhm3Actor__Setvisibletypes
   (src/engine/eventsbase/checkvisible.h). */
typedef enum {
    SEEABLE_Item = 0x1,
    SEEABLE_Actor = 0x4,
    SEEABLE_Player = 0x8,
    SEEABLE_GroundDecal = 0x10,
    SEEABLE_WallDecal = 0x20,
    SEEABLE_DecalMask = 0x30,
    SEEABLE_All = 0xFF
} SeeableTypeFlags;

/* Animation playback control flags for Playanimsegment and script anim wrappers
   (src/engine/geomsextend/zlnkobj.h). */
typedef enum {
    ANIMCON_StopMatching = 0x1,
    ANIMCON_NoBlend = 0x2,
    ANIMCON_Loop = 0x4,
    ANIMCON_Controlled = 0x20,
    ANIMCON_Locomotion = 0x80,
    ANIMCON_Priority2 = 0x100,
    ANIMCON_NotifyMovement = 0x1000,
    ANIMCON_CustomBlend = 0x4000,
    ANIMCON_Mirror = 0x8000
} EAnimControl;

/* RGB color constants passed to Debugfunctions__Displaypermanentscriptline
   and Debugfunctions__Modifypermanentscriptline. */
enum {
    DEBUG_COLOR_GREEN = 0x00FF00,
    DEBUG_COLOR_YELLOW = 0xFFFF00
};

/* ---------------------------------------------------------------------------
   Writing a script. */

/* A script function: an entry point and its controller name##_fc. ARGS is a
   struct of the function's arguments; FUNCTION takes none. Inside, pSS is the
   script state and pFrame the function's frame. */
#define FUNCTION_ARGS(name, ARGS) \
    static float name(ScriptState *pSS); \
    static const FUNCTIONCONTROLLER name##_fc = { name, sizeof(LocalVarEntry) + sizeof(ARGS), 0, 0 }; \
    static float name(ScriptState *pSS)
#define FUNCTION(name) \
    static float name(ScriptState *pSS); \
    static const FUNCTIONCONTROLLER name##_fc = { name, sizeof(LocalVarEntry), 0, 0 }; \
    static float name(ScriptState *pSS)
#define F(name) (&name##_fc)

/* A virtual function slot on the running state. The level tables contain
   pointers to const controllers. Index by slot on both the EE and the host. */
#define SC_VIRTUAL_FUNCTION(state, slot) \
    (((const FUNCTIONCONTROLLER *const *)(state)->m_pFunctionsVirtualTable)[(slot)])

/* A virtual state slot on the running script creator. Index by slot on both
   the EE and the host. */
#define SC_VIRTUAL_STATE(state, slot) \
    (((const STATECONTROLLER *const *)(state)->m_pCreator->m_pStatesVirtualTable)[(slot)])

/* The arguments in the frame, typed. */
#define ARGUMENTS(ARGS) ((ARGS *)(pFrame + 1))

/* The script's variables, typed. */
#define VARIABLES(VARS) ((VARS *)pSS->m_pScriptVariables)

/* The object the script is attached to. */
#define THIS (pSS->m_rThis)

/* A function body is BEGIN ... END_RUN (a state's run: when it finishes it
   waits for messages) or BEGIN ... END (a called function, an enter or a
   destroy: it returns to its caller). A local variable does not keep its
   value across WAIT; keep such values in the script's variables. */
#define BEGIN \
    LocalVarEntry *pFrame = __ob_rt_frame(pSS); \
    switch (pFrame->m_lFunctionIndex & 0x7fff) { \
    case 0:

#define END_RUN \
    pFrame->m_lFunctionIndex = SC_DONE; \
    case SC_DONE: \
        return SC_SUSPEND; \
    case SC_EXIT: \
    default: \
        return sc_leave(pSS, pFrame); \
        } \
        return sc_leave(pSS, pFrame);

#define END \
    case SC_EXIT: \
    default:; \
        } \
        return __ob_rt_return(pSS);

/* Wait for t seconds (0 is the next frame). One WAIT, YIELD or GOTO_STATE per
   source line: the line number is the resume point. */
#define WAIT(t) \
    do { \
        pFrame->m_lFunctionIndex = __LINE__; \
        return (t); \
    case __LINE__:; \
    } while (0)
#define YIELD() WAIT(0.0f)

/* Call a script function and continue when it returns; it may WAIT. SETUP is
   a statement that fills its arguments through pCallee, such as
   ((ReportArgs *)(pCallee + 1))->lCount = 3, or nothing. */
#define CALL(function, SETUP) \
    do { \
        pFrame->m_lFunctionIndex = __LINE__; \
    case __LINE__: \
        if (!pFrame->m_pNextVariables) { \
            LocalVarEntry *pCallee; \
            if (!sc_prepare_call(pFrame, F(function))) \
                return 0.0f; \
            pCallee = pFrame->m_pNextVariables; \
            (void)pCallee; \
            SETUP; \
            __ob_rt_call(pSS, pFrame, __LINE__, F(function)); \
            return SC_CONTINUE; \
        } \
        sc_free_callee(pFrame); \
    } while (0)

/* Leave the current state for another; its enter runs, and the states being
   left run their destroy. */
#define GOTO_STATE(state) \
    do { \
        pFrame->m_lFunctionIndex = __LINE__; \
    case __LINE__: \
        if (!sc_prepare_change(pFrame, &(state))) \
            return 0.0f; \
        __ob_rt_call_state(pSS, pFrame, SC_EXIT, &__ob_rt_change_state); \
        return SC_CONTINUE; \
    } while (0)

/* A state. LEVEL is 1 for the root and one more than the parent's for a
   nested state; RUN, ENTER and DESTROY are F(function) or 0. A state without
   a run function waits for messages. */
#define DECLARE_STATE(name) static const STATECONTROLLER name
#define STATE(name, parent, level, run, enter, destroy, messages) \
    static const STATECONTROLLER name = { (run) ? (run) : &sc_idle_fc, enter, destroy, messages, \
        sc_no_functions, level, 1, &(parent), 0 }

/* The root state: runs ENTER (F(function) or 0) when the script starts, then
   goes to INITIAL. */
#define ROOT_STATE(name, enter, initial, messages) \
    DECLARE_STATE(initial); \
    static float name##_boot(ScriptState *pSS) \
    { \
        const FUNCTIONCONTROLLER *pEnter = enter; \
        LocalVarEntry *pFrame = __ob_rt_frame(pSS); \
        switch (pFrame->m_lFunctionIndex & 0x7fff) { \
        case 0: \
            pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable; \
            if (pEnter) { \
                if (!sc_prepare_call(pFrame, pEnter)) \
                    return 0.0f; \
                __ob_rt_call(pSS, pFrame, 1, pEnter); \
                return SC_CONTINUE; \
            } \
        case 1: \
            sc_free_callee(pFrame); \
            GOTO_STATE(initial); \
        case SC_EXIT: \
        default: \
            return sc_leave(pSS, pFrame); \
        } \
        return sc_leave(pSS, pFrame); \
    } \
    static const FUNCTIONCONTROLLER name##_boot_fc = { name##_boot, sizeof(LocalVarEntry), 0, 0 }; \
    static const STATECONTROLLER name = { &name##_boot_fc, 0, 0, messages, sc_no_functions, 1, 1, 0, 0 }

/* A message handler: MESSAGES(name) { ON(MSG_x, Function) ... } END_MESSAGES.
   ON runs a FUNCTION_ARGS(Function, MessageArgs) at once, with the message's
   data in ARGUMENTS(MessageArgs)->pData; it may not WAIT. Messages a handler
   does not take go to the script's own handler and then its base's. */
typedef struct {
    void *pData;
} MessageArgs;

#define MESSAGES(name) \
    static void name(ScriptState *pSS, ZMSG msg, void *pData) \
    { \
        switch (msg) {
#define ON(message, function) \
    case message: \
        sc_call_now(pSS, F(function), pData); \
        return;
#define END_MESSAGES \
    } \
    sc_forward_message(pSS, msg, pData); \
    }

/* The script. VARS is the struct of its variables, PROPERTIES its property
   list (PROPERTIES_NONE for none) and IMPORTS the function that reads them
   (IMPORTS_NONE for none). */
#define SCRIPT(name, VARS, root, properties, imports, messages) \
    static const SAVEGAMESTATICS name##_statics[] = { { SGST_END, 0, 0 } }; \
    const SCRIPTCREATOR __ob_script_##name = { \
        #name, sizeof(VARS), 4, &(root), 0, 0, messages, sc_nothing, name##_statics, \
        imports, sc_no_imports, sc_no_imports, sc_no_imports, properties \
    }

/* A property list: PROPERTY(type) ... END_PROPERTIES; read them in Imports
   with READ_PROPERTY, in the same order. */
#define PROPERTY(type) { type, 1 }
#define PROPERTY_ARRAY(type, count) { type, count }
#define END_PROPERTIES { SIT_END, 0 }
#define PROPERTIES_NONE 0
#define IMPORTS_NONE sc_no_imports
#define READ_PROPERTY(field) SF.Input(&(field), sizeof(field))

/* ---------------------------------------------------------------------------
   Support for the macros. */

#define SC_UNUSED __attribute__((unused))

static const void *const sc_no_functions[1] SC_UNUSED = { 0 };
static void SC_UNUSED sc_nothing(void) {}
static void SC_UNUSED sc_no_imports(ScriptState *pSS) { (void)pSS; }

/* The EE scheduler reads the adjacent wait message and flags as one word.
   Keep the scalar members available for callers that read only the flags. */
typedef struct {
    unsigned int waitForEvent : 16;
    unsigned int : 1;
    unsigned int runningAsync : 1;
    unsigned int blocksAsync : 1;
    unsigned int inMessage : 1;
} ScriptSchedulerStatus;

enum {
    SC_DEFER_ASYNC_CALLS = 0x1,
    SC_RUNNING_ASYNC = 0x2,
    SC_BLOCKS_ASYNC = 0x4,
    SC_IN_MESSAGE = 0x8,
    SC_WAITING_ON_ALIEN_CALL = 0x10,
    SC_MESSAGE_CUE = 0x20,
    SC_FORCE_TIMEOUT = 0x40,
    SC_NO_MESSAGES = 0x100,
    SC_KEEP_RUNNING = 0x400,
    SC_KEEP_RUNNING_MASK = 0x600,
    SC_ALIEN_RETURN_TO_ASYNC = 0x800
};

#if __GNUC__ == 3
/* The standalone EE compiler distribution has no stddef.h. */
#define SC_MEMBER_OFFSET(type, member) ((__SIZE_TYPE__)&((type *)0)->member)
#else
#define SC_MEMBER_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
#define SC_LOCALS_SIZE(frame, firstLocal) (sizeof(frame) - SC_MEMBER_OFFSET(frame, firstLocal))
#define SC_MEMBER_END(type, member) (SC_MEMBER_OFFSET(type, member) + sizeof(((type *)0)->member))
/* The vehicle script consumes this payload for MSG_car_follow_path. */
#ifdef __cplusplus
typedef bool ScriptBool;
#else
typedef _Bool ScriptBool;
#endif
typedef struct {
    REF path;
    float speedMultiplier;
    ScriptBool initDirPos;
    REF notifyOnFinish;
} ScriptCarFollowPath;
typedef char check_car_follow_path_layout[(sizeof(ScriptBool) == 1 && sizeof(ScriptCarFollowPath) == 16 &&
                                              SC_MEMBER_OFFSET(ScriptCarFollowPath, speedMultiplier) == 4 &&
                                              SC_MEMBER_OFFSET(ScriptCarFollowPath, initDirPos) == 8 &&
                                              SC_MEMBER_OFFSET(ScriptCarFollowPath, notifyOnFinish) == 12)
        ? 1
        : -1];

/* Callback arguments forwarded to the engine's Playanimsegment interface. */
typedef struct {
    LocalVarEntry header;
    int mode;
    float from;
    float speed;
    float to;
    anim clip;
} ScriptAnimationSegmentFrame;
typedef char check_animation_segment_frame[(sizeof(void *) != 4 || (sizeof(ScriptAnimationSegmentFrame) == 0x28 && SC_MEMBER_OFFSET(ScriptAnimationSegmentFrame, mode) == 0x14 && SC_MEMBER_OFFSET(ScriptAnimationSegmentFrame, from) == 0x18 && SC_MEMBER_OFFSET(ScriptAnimationSegmentFrame, speed) == 0x1c && SC_MEMBER_OFFSET(ScriptAnimationSegmentFrame, to) == 0x20 && SC_MEMBER_OFFSET(ScriptAnimationSegmentFrame, clip) == 0x24)) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER **enterStates;
    unsigned short enterCount;
    unsigned short exitCount;
    const STATECONTROLLER *target;
} ScriptStateChangeArguments;
typedef char check_state_change_target[(sizeof(void *) != 4 ||
                                           SC_MEMBER_OFFSET(ScriptStateChangeArguments, target) == SC_CHANGE_STATE_TARGET)
        ? 1
        : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER **enterStates;
    unsigned short enterCount;
    unsigned short exitCount;
    const STATECONTROLLER *target;
    const STATECONTROLLER *previousState;
} ScriptStateTransitionFrame;
typedef char check_state_transition_frame[(sizeof(void *) != 4 ||
                                              (sizeof(ScriptStateTransitionFrame) == 0x24 &&
                                                  SC_MEMBER_OFFSET(ScriptStateTransitionFrame, enterStates) == 0x14 &&
                                                  SC_MEMBER_OFFSET(ScriptStateTransitionFrame, target) == SC_CHANGE_STATE_TARGET &&
                                                  SC_MEMBER_OFFSET(ScriptStateTransitionFrame, previousState) == 0x20))
        ? 1
        : -1];

/* src/external/j/jamout_hitman3/scriptc/headers/messages/hm3underfire.h */
typedef struct {
    unsigned char firedToTheLeft;
    REF attacker;
    REF weapon;
    v3 origin;
    v3 direction;
} ScriptUnderFire;
typedef char check_under_fire_layout[(sizeof(ScriptUnderFire) == 36 &&
                                         SC_MEMBER_OFFSET(ScriptUnderFire, attacker) == 4)
        ? 1
        : -1];

/* State variables of a script that waits, then sends a command. */
typedef struct {
    float delay;
    REF target;
    ZSC_EVENT event;
} ScriptDelayedCommand;
typedef char check_delayed_command_layout[(sizeof(void *) != 4 ||
                                              (sizeof(ScriptDelayedCommand) == 16 && SC_MEMBER_OFFSET(ScriptDelayedCommand, target) == 4 &&
                                                  SC_MEMBER_OFFSET(ScriptDelayedCommand, event) == 8 && SC_MEMBER_OFFSET(ZSC_EVENT, pData) == 4))
        ? 1
        : -1];

/* The fork callback receives the command in its frame and writes back the spawned thread. */
typedef struct {
    LocalVarEntry header;
    ScriptState *result;
    volatile ScriptDelayedCommand arguments;
    ScriptState *volatile thread;
} ScriptDelayedCommandFrame;
typedef char check_command_frame_layout[(sizeof(void *) != 4 ||
                                            (sizeof(ScriptDelayedCommandFrame) == 0x2c && SC_MEMBER_OFFSET(ScriptDelayedCommandFrame, result) == 0x14 &&
                                                SC_MEMBER_OFFSET(ScriptDelayedCommandFrame, arguments) == 0x18 &&
                                                SC_MEMBER_OFFSET(ScriptDelayedCommandFrame, thread) == 0x28))
        ? 1
        : -1];

typedef char check_scheduler_status_size[sizeof(ScriptSchedulerStatus) == sizeof(ZMSG) + sizeof(unsigned short) ? 1 : -1];
typedef char check_scheduler_flags_offset[SC_MEMBER_OFFSET(ScriptState, m_Flags) ==
            SC_MEMBER_OFFSET(ScriptState, m_msgWaitForEvent) + sizeof(ZMSG)
        ? 1
        : -1];

static inline unsigned int sc_scheduler_word(const ScriptState *pSS)
{
    unsigned int status;
    __builtin_memcpy(&status, &pSS->m_msgWaitForEvent, sizeof(status));
    return status;
}

static inline int sc_uses_async_frame(const ScriptState *pSS)
{
    ScriptSchedulerStatus status;
    __builtin_memcpy(&status, (const unsigned char *)pSS + SC_MEMBER_OFFSET(ScriptState, m_msgWaitForEvent),
        sizeof(status));
    return status.runningAsync && !status.inMessage;
}

static inline int sc_can_resume_async(const ScriptState *pSS)
{
    ScriptSchedulerStatus status;
    __builtin_memcpy(&status, (const unsigned char *)pSS + SC_MEMBER_OFFSET(ScriptState, m_msgWaitForEvent),
        sizeof(status));
    return status.runningAsync && !status.blocksAsync && !status.inMessage;
}

/* Allocates the frame of a function about to be called. */
static inline int sc_prepare_call(LocalVarEntry *pFrame, const FUNCTIONCONTROLLER *pFunction)
{
    LocalVarEntry *pCallee = (LocalVarEntry *)SF.Alloc(pFunction->m_lInputSize);
    pFrame->m_pNextVariables = pCallee;
    if (!pCallee)
        return 0;
    SF.Memset(pCallee, 0, pFunction->m_lInputSize);
    pFrame->m_lNextVariablesSize = pFunction->m_lInputSize;
    pFrame->m_lExitFunctionIndex = SC_EXIT;
    return 1;
}

static inline void sc_free_callee(LocalVarEntry *pFrame)
{
    if (pFrame->m_pNextVariables) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = 0;
    }
}

static inline int sc_prepare_change(LocalVarEntry *pFrame, const STATECONTROLLER *pState)
{
    sc_free_callee(pFrame);
    if (!sc_prepare_call(pFrame, &__ob_rt_change_state))
        return 0;
    *(const STATECONTROLLER **)((char *)pFrame->m_pNextVariables + SC_CHANGE_STATE_TARGET) = pState;
    return 1;
}

/* A state's run function is being left: free what it called and stop. */
static inline float sc_leave(ScriptState *pSS, LocalVarEntry *pFrame)
{
    sc_free_callee(pFrame);
    pSS->m_pVariables->m_pFunctionController = 0;
    return 0.0f;
}

/* The run function of a state that has none. */
static float SC_UNUSED sc_idle(ScriptState *pSS)
{
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    if ((pFrame->m_lFunctionIndex & 0x7fff) == SC_EXIT)
        return sc_leave(pSS, pFrame);
    pFrame->m_lFunctionIndex = SC_DONE;
    return SC_SUSPEND;
}
static const FUNCTIONCONTROLLER sc_idle_fc SC_UNUSED = { sc_idle, sizeof(LocalVarEntry), 0, 0 };

static inline void sc_call_now(ScriptState *pSS, const FUNCTIONCONTROLLER *pFunction, void *pData)
{
    LocalVarEntry *pCallee = (LocalVarEntry *)SF.Alloc(pFunction->m_lInputSize);
    if (!pCallee)
        return;
    SF.Memset(pCallee, 0, pFunction->m_lInputSize);
    if (pFunction->m_lInputSize >= sizeof(LocalVarEntry) + sizeof(void *))
        ((MessageArgs *)(pCallee + 1))->pData = pData;
    __ob_rt_call(pSS, pCallee, 10, pFunction);
    SF.Free(pCallee);
}

static inline void sc_forward_message(ScriptState *pSS, ZMSG msg, void *pData)
{
    while (pSS->m_pMessageHandler) {
        const SCRIPTCREATOR *pHandler = pSS->m_pMessageHandler;
        pSS->m_pMessageHandler = pHandler->m_pParentCreator;
        if (pHandler->ProcessMessage) {
            pHandler->ProcessMessage(pSS, msg, pData);
            return;
        }
    }
}

#endif
