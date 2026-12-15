#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_SCRIPTC_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_SCRIPTC_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zmessage.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/enginedata/scheduledevent.h"
class ZGEOM;

// Save-table reference entry, recovered from the HITMAN3.ELF debug type
// export. It describes one committed save-block pointer and its size.
enum SaveRefType {
    SRT_NULL = 0,
    SRT_VARIABLES = 1,
    SRT_SCRIPTSTATE = 2,
    SRT_SCRIPTVARIABLES = 3,
    SRT_STATEVARIABLES = 4,
    SRT_DYNSTRING = 5,
    SRT_ASYNCCALL_STRUCT = 6,
    SRT_ENTERS = 7,
    SRT_MESSAGECUE = 8,
    SRT_EVENTREF = 9
};

struct SaveRefEntry {
    void *m_pAddr;          // 0x0
    uint32 m_lSize;         // 0x4
    SaveRefType m_srt;      // 0x8
    const void *m_pExtra;   // 0xc
};

#if defined(OPENBLOOD_TARGET_PS2)
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
typedef char check_saverfentry_size[(sizeof(SaveRefEntry) == 0x10) ? 1 : -1];
typedef char check_saverfentry_align[(__alignof__(SaveRefEntry) == 4) ? 1 : -1];
typedef char check_saverfentry_addr_offset[(OPENBLOOD_MEMBER_OFFSET(SaveRefEntry, m_pAddr) == 0x0) ? 1 : -1];
typedef char check_saverfentry_size_offset[(OPENBLOOD_MEMBER_OFFSET(SaveRefEntry, m_lSize) == 0x4) ? 1 : -1];
typedef char check_saverfentry_srt_offset[(OPENBLOOD_MEMBER_OFFSET(SaveRefEntry, m_srt) == 0x8) ? 1 : -1];
typedef char check_saverfentry_extra_offset[(OPENBLOOD_MEMBER_OFFSET(SaveRefEntry, m_pExtra) == 0xc) ? 1 : -1];
#undef OPENBLOOD_MEMBER_OFFSET
#endif

#include "engine/zstdlib/save_memory_manager.h"
#include "common/zstl/zstltree.h"

// Save blocks are handed to the save memory manager rather than to the default
// operator new, so the allocator carries the manager type.
template <class T, class Manager>
class PrivateAllocator {
public:
    typedef T value_type;
    template <class U>
    struct rebind {
        typedef PrivateAllocator<U, Manager> other;
    };
    T *allocate(unsigned int n);
    void deallocate(T *p, unsigned int n) const;
    template <class U>
    PrivateAllocator(const PrivateAllocator<U, Manager> &) {}
    PrivateAllocator() {}
    PrivateAllocator(const PrivateAllocator &) {}
};

template <class T, class Manager>
inline T *PrivateAllocator<T, Manager>::allocate(unsigned int n) {
    return n != 0 ? static_cast<T *>(Manager::Alloc(n * sizeof(T))) : 0;
}

// Save memory is released through the manager that handed the block out, so
// the allocator keeps no state of its own.
template <class T, class Manager>
inline void PrivateAllocator<T, Manager>::deallocate(T *p, unsigned int) const {
    if (p) {
        Manager::Free(p);
    }
}

typedef std::vector<SaveRefEntry, PrivateAllocator<SaveRefEntry, ISaveMemoryManager> > SaveTableVector;
typedef std::map<void *, unsigned int, std::less<void *>,
    PrivateAllocator<std::pair<const void *, unsigned int>, ISaveMemoryManager> >
    SaveTableMap;

struct _ScriptState;
typedef _ScriptState ScriptState;

struct _FUNCTIONCONTROLLER {
    float (*m_pEntryPoint)(ScriptState *pSS);
    uint16 m_lInputSize;
    uint16 m_lDataSize;
    uint16 *m_lStringOffsets;
};

typedef _FUNCTIONCONTROLLER FUNCTIONCONTROLLER;

struct _LocalVarEntry {
    const FUNCTIONCONTROLLER *m_pFunctionController;
    _LocalVarEntry *m_pNextVariables;
    _LocalVarEntry *m_pPrevVariables;
    uint16 m_lFunctionIndex;
    uint16 m_lExitFunctionIndex;
    uint16 m_lNextVariablesSize;
    uint16 m_lAlignment;
};

typedef _LocalVarEntry LocalVarEntry;

enum FixupCode {
    FIXUP_END = 0,
    FIXUP_STRINGS = 1,
    FIXUP_SCRIPTSTATES = 2,
    FIXUP_CODEPOINTERS = 3,
    FIXUP_EVENTREFS = 4,
    FIXUP_CODEPOINTERS_ALT = 5,
    FIXUP_ENTERS = 6
};

enum {
    FIXUP_ENTERS_BLOCK = 5,
    FIXUP_ENTERS_FIRSTCODE = 7,
    FIXUP_ENTERS_SECONDCODE = 8
};

enum {
    LVE_EXIT_INDEX = 0x7fff,
    LVE_INMESSAGE = 0x8000
};

struct _STATECONTROLLER {
    const FUNCTIONCONTROLLER *m_pRun;
    const FUNCTIONCONTROLLER *m_pEnter;
    const FUNCTIONCONTROLLER *m_pDestroy;
    void (*ProcessMessage)(ScriptState *pSS, ZMSG msg, void *pData);
    const void *m_pFunctionsVirtualTable;
    const uint16 m_lLevel;
    const uint16 m_lScriptLevel;
    const _STATECONTROLLER *m_pParent;
    uint16 *m_lStringOffsets;
};

typedef _STATECONTROLLER STATECONTROLLER;

enum _SCRIPTIMPORTTYPE {
    SIT_BYTE = 0,
    SIT_SHORT = 1,
    SIT_LONG = 2,
    SIT_FLOAT = 3,
    SIT_STRING = 4,
    SIT_REF = 5,
    SIT_END = 6
};

typedef _SCRIPTIMPORTTYPE SCRIPTIMPORTTYPE;

struct _SCRIPTIMPORTS {
    uint16 m_SIT : 3;
    uint16 m_lAmount : 13;
};

typedef _SCRIPTIMPORTS SCRIPTIMPORT;

struct _SAVEGAMESTATICS {
    unsigned int m_eType : 8;
    unsigned int m_lSize : 24;
    void *m_pAddr;
};

typedef _SAVEGAMESTATICS SAVEGAMESTATICS;

enum _SAVEGAMESTATICSTYPE {
    SGST_RAW = 0,
    SGST_STRING = 1,
    SGST_THREAD = 2,
    SGST_STATEREF = 3,
    SGST_EVENTREF = 4,
    SGST_END = 5
};

typedef _SAVEGAMESTATICSTYPE SAVEGAMESTATICSTYPE;

struct _SCRIPTCREATOR {
    const char *m_pName;
    int m_lScriptVariablesSize;
    int m_lStateVariablesSize;
    const STATECONTROLLER *m_pStateController;
    const _SCRIPTCREATOR *m_pParentCreator;
    const void *m_pStatesVirtualTable;
    void (*ProcessMessage)(ScriptState *pSS, ZMSG msg, void *pData);
    void (*Initialize)();
    const SAVEGAMESTATICS *m_pSaveGameStatics;
    void (*Imports)(ScriptState *pSS);
    void (*StaticImports)(ScriptState *pSS);
    void (*UnpackResources)(ScriptState *pSS);
    void (*UnpackStaticResources)(ScriptState *pSS);
    const SCRIPTIMPORT *m_pImports;
};

typedef _SCRIPTCREATOR SCRIPTCREATOR;

struct _AsyncCall_Struct {
    _AsyncCall_Struct *m_pNext;
    float m_fStoredNextRun;
    LocalVarEntry *m_pLVE;
};

typedef _AsyncCall_Struct AsyncCall_Struct;

struct _MessageCue {
    _MessageCue *m_pLast;
    _MessageCue *m_pNext;
    ZMSG msg;
};

typedef _MessageCue MessageCue;

enum ScriptStateFlags {
    SSF_DEFER_ASYNC = 0x1,
    SSF_INASYNC = 0x2,
    SSF_BLOCKS_ASYNC = 0x4,
    SSF_INMESSAGE = 0x8,
    SSF_ALIENCALL = 0x10,
    SSF_MESSAGECUE = 0x20,
    SSF_FORCE_TIMEOUT = 0x40,
    SSF_TERMINATED = 0x80,
    SSF_NOMESSAGES = 0x100,
    SSF_INITIAL = 0x224,
    SSF_KEEP_RUNNING = 0x400,
    SSF_KEEP_RUNNING_MASK = 0x600,
    SSF_ALIENASYNC = 0x800,
    SSF_MESSAGECOUNT = 0xf000
};

enum ScriptReturnCode {
    SCR_YIELD = -7,
    SCR_SET_PRIORITY = -6,
    SCR_KEEP_RUNNING = -5,
    SCR_FORK = -4,
    SCR_CONTINUE = -3,
    SCR_TERMINATE = -2
};

enum {
    SSF_MESSAGECOUNT_SHIFT = 12,
    SSF_MAXMESSAGES = 15
};

struct _ScriptState {
    void *m_pScriptVariables;
    const SCRIPTCREATOR *m_pCreator;
#if defined(OPENBLOOD_TARGET_PS2)
    REF m_rThis;
#else
    uint32 m_rThis;
#endif
    LocalVarEntry *m_pVariables;
    void *m_pStateVariables;
    const STATECONTROLLER *m_pStateController;
    const STATECONTROLLER *m_pPreviousStateController;
    const STATECONTROLLER *m_pNextStateController;
    ZMSG m_msgWaitForEvent;
    uint16 m_Flags;
    AsyncCall_Struct *m_pAsyncCall;
    AsyncCall_Struct *m_pAsyncCallLast;
    const SCRIPTCREATOR *m_pMessageHandler;
    ScriptState *m_pAlienCall;
    const void *m_pFunctionsVirtualTable;
    ZScheduledScript *m_pThreadInfo;
    MessageCue *m_pMessageCue;
};

struct ScriptStateInfo {
    ScriptState *m_pRootScriptState;
    ScriptState *m_pCurrentScriptState;
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_scriptstate_size[(sizeof(_ScriptState) == 0x40) ? 1 : -1];
typedef char check_scriptcreator_size[(sizeof(_SCRIPTCREATOR) == 0x38) ? 1 : -1];
typedef char check_statecontroller_size[(sizeof(_STATECONTROLLER) == 0x20) ? 1 : -1];
typedef char check_localvarentry_size[(sizeof(_LocalVarEntry) == 0x14) ? 1 : -1];
#else
#if !defined(__wasm__)
typedef char check_scriptstate_size[(sizeof(_ScriptState) == 0x80) ? 1 : -1];
#endif
#if !defined(__wasm__)
typedef char check_scriptcreator_size[(sizeof(_SCRIPTCREATOR) == 0x68) ? 1 : -1];
#endif
#if !defined(__wasm__)
typedef char check_statecontroller_size[(sizeof(_STATECONTROLLER) == 0x40) ? 1 : -1];
#endif
#if !defined(__wasm__)
typedef char check_localvarentry_size[(sizeof(_LocalVarEntry) == 0x20) ? 1 : -1];
#endif
#endif

#include "engine/zstdlib/zscriptc.h"

float ForkStateFree(ScriptState *pSS);

class ISerializerStream;
class ZEventBase;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
struct ZRTString;
class ZScriptC : public CBaseEvent<ZGEOM> {
public:
    ZScriptC();
    virtual ~ZScriptC();
    void PostSave(ISerializerStream &);
    bool PostLoad(ISerializerStream &);
    void Init2();
    void PreSaveGame();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void SchedUpdate();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgEnterCamera;
    static void NukeAndRestart();
    void CopyData(ZEventBase *pSource);
    void PreSave(ISerializerStream &stream);
    void PreLoad(ISerializerStream &stream);
    void End();
    void PostInit();
    ScriptState *GetRootScriptState();
    void GetName(ZRTString &name);
    void SetName(const ZRTString &name);
    int GetNrThreads();
    bool IsValidThread(ScriptState *pScriptState);
    bool FreeThread(ScriptStateInfo *pScriptStateInfo);
    bool TerminateScript();
    static const SCRIPTCREATOR *FindScript(const char *name);
    void LoadSaveGame(ISerializerStream &stream);
private:
    ScriptStateInfo *CreateScript(const SCRIPTCREATOR *pScriptCreator);
    ScriptState *ForkState(const STATECONTROLLER *pStateController);
    union {
        const SCRIPTCREATOR *m_pScriptCreator;
        ScriptStateInfo *m_pInitialScriptStateInfo;
    };
    char *m_pStoredDataBlock;
};

typedef char check_zscriptc_size[(sizeof(void *) != 4 || (sizeof(ZScriptC) == 0x38)) ? 1 : -1];

void ScriptSendCommand(ZGEOM *pGeom, ZMSG msg, void *pData);

#endif
