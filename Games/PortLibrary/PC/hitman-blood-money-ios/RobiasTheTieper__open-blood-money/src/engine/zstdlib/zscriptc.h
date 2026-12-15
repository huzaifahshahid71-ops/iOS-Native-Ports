#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZSCRIPTC_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZSCRIPTC_H

#include "openblood/engine_types.h"

// Resident script image used by the scene script loader. The definition lives
// in this translation unit; only the pointer is needed by the accessors.
extern char *g_pScripts;

// Script creators of the resident scene script. ScriptsPtr is the entry table
// handed to the script interpreter, g_pScripts the code image itself.
struct _SCRIPTCREATOR;
typedef _SCRIPTCREATOR SCRIPTCREATOR;
extern SCRIPTCREATOR **ScriptsPtr;

// Current read position in the packed script data block being loaded.
extern char *g_pZScriptCDataBlock;

// Debugging hook: the interpreter refuses to convert this pointer to a script
// code offset because it is the fork-state free list head sentinel.
extern void *g_pForkStateFree;

// Timestamp at which the running script last reset its watchdog.
extern ee_long g_lCurrentScriptMaxTime;
enum { SCRIPT_TIME_BUDGET = 5000 };

struct _ScriptState;
typedef _ScriptState ScriptState;
struct _STATECONTROLLER;
typedef _STATECONTROLLER STATECONTROLLER;
struct _FUNCTIONCONTROLLER;
typedef _FUNCTIONCONTROLLER FUNCTIONCONTROLLER;

class ZSysInterface;
class ZOffsetAlloc;
extern ZSysInterface *g_pSysInterface;
extern ZOffsetAlloc *g_pMessageAllocator;

struct ZScriptC_Indexes {
    unsigned short m_lNextIndex;
    unsigned short m_lUniqueText;
    unsigned short m_lZMsgID;
};

// Entry of the import table a resident script names its foreign functions by.
struct Symbol {
    const char *m_pSymbolName;
    void *m_pSymbolAddr;
};

// Entry points of the script interface table a resident script can import.
extern void *ScriptInterfaces[716];

// One code patch the script image carries, applied after the image is loaded.
struct RelocInfo {
    uint32 m_lSymbolIndex;
    uint32 m_lOffset;
    uint32 m_lType;
};

struct ZScriptC_ZMessage {
    const char *m_pKeys;
    const ZScriptC_Indexes *m_pIndexes;
};

union _SpecialScriptReturnType {
    const STATECONTROLLER *m_pForkStateController;
    ScriptState *m_pForkReturnScriptState;
    const char *m_pScriptName;
    unsigned int m_lPriority;
};

class ScriptEngine {
public:
    static void NukeAndRestart();
    static bool AttachSceneScripts(const char *pName);
    static void DetachSceneScripts();
    static void SetRunningThread(ScriptState *pThread);
    static char *GetScriptBaseAddress();
    static uint32 GetScriptSize();
    static void RunNoBreak(ScriptState *pSS);
    static void *Alloc(unsigned int lSize);
    static void *AllocNM(unsigned int lSize);
    static void Free(void *pAddr);
    static void FreeNM(void *pAddr);
    static void SetForkStateController(const STATECONTROLLER *pForkStateController);
    static ScriptState *GetForkThread();
    static uint32 AllocSize(void *pAddr);
    static bool IsScriptCode(const void *pPtr);
    static uint32 GetOffsetInScriptCode(const void *pPtr);
    static void *GetAddressInScriptCode(REF rRef);
    static void InstallScriptMessages(const ZScriptC_ZMessage *pZMessages, const char **pUniques);
    static void DestroyScriptMessages();
    static ZMSG GetRegisterZMessageID(const char *pMessage);
    static void TerminateThread(ScriptState *pSS);
    static void Sleep(float fTime);
    static void ResumeThread(ScriptState *pSS);
    static void StopThread(ScriptState *pSS);
    static REF GetRootScriptStateRef();
    static ScriptState *GetAlienScriptState(REF rAlien);
    static const FUNCTIONCONTROLLER *GetAlienVirtualTableEntry(REF rAlien, int lOffset);
    static void SendCommand(REF Ref, ZMSG msg, void *pData, REF rCaller);
    static void SendScriptCommand(REF Ref, ZMSG msg, void *pData, REF rCaller);
    static REF FindScriptStateByRef(REF GeomRef, const char *pScriptType);
    static int GetPriority(ScriptState *pSS);
    static void SetPriority(ScriptState *pSS, int lPriority);
    static _SpecialScriptReturnType &SpecialScriptReturn() { return m_SpecialScriptReturnType; }

private:
    static _SpecialScriptReturnType m_SpecialScriptReturnType;
};

uint32 fptoui(float f);

#endif
