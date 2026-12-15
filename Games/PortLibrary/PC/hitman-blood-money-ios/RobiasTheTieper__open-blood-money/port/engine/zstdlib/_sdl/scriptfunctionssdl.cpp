#include "engine/eventsbase/scriptc.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/_sdl/scriptmessagessdl.h"
#include "engine/zstdlib/_sdl/scriptcallsdl.h"
#include "engine/zstdlib/_sdl/scriptlevelsdl.h"
#include "openblood/scriptlevel.h"
#include "openblood/crt.h"
#include "engine/eventsbase/_sdl/decalvisiblepcsdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/decalvisible.h"
#include <SDL3/SDL.h>

extern "C" int GetMessageBodySize(ZMSG msg);
extern ZEngineDataBase *g_pEngineData;
bool SF_CheckTimeout();
void SF_Unpack(void *pData, unsigned int length);
void SF_Pack(void *pData, unsigned int length);
void SF_GetZDefine(const char *pStr, void *pData, unsigned int length);
void ScriptTraceMessage(ZMSG msg);
extern uint64 g_ScriptCallCount;

enum {
    SCRIPT_HOST_HANDLE_COUNT = 4096,
    SCRIPT_TABLE_SLOT = 4
};

struct ScriptFunctionTable {
    void (*SetForkStateController)(const STATECONTROLLER *pForkStateController);
    ScriptState *(*GetForkThread)();
    void (*Sleep)(float fTime);
    void (*StopThread)(ScriptState *pSS);
    void (*TerminateThread)(ScriptState *pSS);
    void (*ResumeThread)(ScriptState *pSS);
    int (*CheckTimeout)();
    void (*SendCommand)(uint32 rRef, ZMSG msg, void *pData, uint32 rCaller);
    void (*SendScriptCommand)(uint32 rRef, ZMSG msg, void *pData, uint32 rCaller);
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
    uint32 (*FindScriptStateByRef)(uint32 rRef, const char *pName);
    const FUNCTIONCONTROLLER *(*GetAlienVirtualTableEntry)(uint32 rAlien, int lOffset);
    ScriptState *(*GetAlienScriptState)(uint32 rAlien);
    uint32 (*GetRootScriptStateRef)();
    void *(*Memcpy)(void *dest, const void *source, unsigned int size);
    void (*Memset)(void *dest, const char lVal, unsigned int size);
    int (*GetPriority)(ScriptState *pSS);
    void (*SetPriority)(ScriptState *pSS, int lPriority);
};

typedef char check_script_function_table_size[(sizeof(ScriptFunctionTable) == 27 * sizeof(void *)) ? 1 : -1];

static void *s_aHostHandles[SCRIPT_HOST_HANDLE_COUNT];
static uint32 s_lHostHandleCount;
static const SScriptMessageLayout *s_apMessageLayouts[0x10000];
static bool s_aMessageLayoutResolved[0x10000];

uint32 g_ScriptMessageCounts[0x10000];
uint32 g_lLastScriptMessage;

static uint32 ScriptHostHandle(void *pHost)
{
    if (!pHost)
        return 0;
    uint32 lFree = 0;
    for (uint32 i = 0; i < s_lHostHandleCount; i++) {
        if (s_aHostHandles[i] == pHost)
            return i + 1;
        if (!s_aHostHandles[i] && !lFree)
            lFree = i + 1;
    }
    if (!lFree) {
        if (s_lHostHandleCount == SCRIPT_HOST_HANDLE_COUNT) {
            SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "scripts: out of host handles");
            abort();
        }
        lFree = ++s_lHostHandleCount;
    }
    s_aHostHandles[lFree - 1] = pHost;
    return lFree;
}

static void *ScriptHostPointer(uint32 lHandle)
{
    if (!lHandle || lHandle > s_lHostHandleCount)
        return 0;
    return s_aHostHandles[lHandle - 1];
}

void ScriptResetHostHandles()
{
    memset(s_aHostHandles, 0, sizeof(s_aHostHandles));
    s_lHostHandleCount = 0;
}

static const SScriptMessageLayout *FindScriptMessageLayout(ZMSG msg)
{
    if (s_aMessageLayoutResolved[msg])
        return s_apMessageLayouts[msg];
    s_aMessageLayoutResolved[msg] = true;
    const char *pName = msg < 0x800 ? g_pEngineData->GetZMsgName(msg) : 0;
    static const struct {
        const SScriptMessageLayout *m_pLayouts;
        const int *m_pCount;
    } s_aTables[] = {
        { g_aScriptMessageLayouts, &g_lScriptMessageLayoutCount },
        { g_aRecoveredScriptMessageLayouts, &g_lRecoveredScriptMessageLayoutCount },
    };
    for (unsigned lTable = 0; lTable != sizeof(s_aTables) / sizeof(s_aTables[0]); lTable++) {
        for (int i = 0; i < *s_aTables[lTable].m_pCount; i++) {
            const SScriptMessageLayout *pLayout = &s_aTables[lTable].m_pLayouts[i];
            uint32 lMsg = pLayout->m_lMsg ? pLayout->m_lMsg : ScriptEngine::GetRegisterZMessageID(pLayout->m_pName);
            if (lMsg == msg || (pName && !strcmp(pName, pLayout->m_pName))) {
                s_apMessageLayouts[msg] = pLayout;
                return pLayout;
            }
        }
    }
    return 0;
}

extern "C" int GetNativeMessageBodySize(ZMSG msg)
{
    // The PC version's decal record is one word longer (checkvisibleoverridesdl.cpp).
    if (msg == MSG_DecalVisible && Settings().bPcScripts)
        return sizeof(SDecalVisiblePc);
    const SScriptMessageLayout *pLayout = FindScriptMessageLayout(msg);
    if (pLayout)
        return pLayout->m_lNativeSize;
    return GetMessageBodySize(msg);
}

static void PayloadToScript(const SScriptMessageLayout *pLayout, uint8 *pScript, const uint8 *pEngine)
{
    for (int i = 0; i < pLayout->m_lFieldCount; i++) {
        const SScriptMessageField *pField = &pLayout->m_pFields[i];
        uint8 *pTo = pScript + pField->m_lScriptOffset;
        const uint8 *pFrom = pEngine + pField->m_lNativeOffset;
        switch (pField->m_lKind) {
        case SCRIPT_FIELD_BYTE:
            *pTo = *pFrom;
            break;
        case SCRIPT_FIELD_WORD:
            memcpy(pTo, pFrom, 4);
            break;
        case SCRIPT_FIELD_V3:
            memcpy(pTo, pFrom, 12);
            break;
        case SCRIPT_FIELD_REF: {
            REF rRef;
            memcpy(&rRef, pFrom, sizeof(rRef));
            if (rRef > 0xffffffff) {
                SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "script message %s: REF wider than 32 bits", pLayout->m_pName);
                abort();
            }
            uint32 lRef = static_cast<uint32>(rRef);
            memcpy(pTo, &lRef, 4);
            break;
        }
        case SCRIPT_FIELD_LOOSE_REF:
            memcpy(pTo, pFrom, 4);
            break;
        case SCRIPT_FIELD_STRING:
            memcpy(pTo, pFrom, sizeof(const char *));
            break;
        case SCRIPT_FIELD_HANDLE: {
            void *pObject;
            memcpy(&pObject, pFrom, sizeof(pObject));
            uint32 lHandle = ScriptHostHandle(pObject);
            memcpy(pTo, &lHandle, 4);
            break;
        }
        }
    }
}

static void PayloadToEngine(const SScriptMessageLayout *pLayout, uint8 *pEngine, const uint8 *pScript)
{
    for (int i = 0; i < pLayout->m_lFieldCount; i++) {
        const SScriptMessageField *pField = &pLayout->m_pFields[i];
        uint8 *pTo = pEngine + pField->m_lNativeOffset;
        const uint8 *pFrom = pScript + pField->m_lScriptOffset;
        switch (pField->m_lKind) {
        case SCRIPT_FIELD_BYTE:
            *pTo = *pFrom;
            break;
        case SCRIPT_FIELD_WORD:
            memcpy(pTo, pFrom, 4);
            break;
        case SCRIPT_FIELD_V3:
            memcpy(pTo, pFrom, 12);
            break;
        case SCRIPT_FIELD_REF:
        case SCRIPT_FIELD_LOOSE_REF: {
            uint32 lRef;
            memcpy(&lRef, pFrom, 4);
            REF rRef = lRef;
            memcpy(pTo, &rRef, sizeof(rRef));
            break;
        }
        case SCRIPT_FIELD_STRING:
            memcpy(pTo, pFrom, sizeof(const char *));
            break;
        case SCRIPT_FIELD_HANDLE: {
            uint32 lHandle;
            memcpy(&lHandle, pFrom, 4);
            void *pObject = ScriptHostPointer(lHandle);
            memcpy(pTo, &pObject, sizeof(pObject));
            break;
        }
        }
    }
}

void *ScriptPayloadFromScript(ZMSG msg, void *pData, ScriptPayload *pPayload)
{
    pPayload->m_pScript = 0;
    if (!pData)
        return pData;
    const SScriptMessageLayout *pLayout = FindScriptMessageLayout(msg);
    if (!pLayout)
        return pData;
    if (pLayout->m_lNativeSize > sizeof(pPayload->m_aWords)) {
        SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "script message %s: payload too large", pLayout->m_pName);
        abort();
    }
    memset(pPayload->m_aWords, 0, sizeof(pPayload->m_aWords));
    PayloadToEngine(pLayout, reinterpret_cast<uint8 *>(pPayload->m_aWords), static_cast<const uint8 *>(pData));
    pPayload->m_pScript = pData;
    pPayload->m_pLayout = pLayout;
    return pPayload->m_aWords;
}

void ScriptPayloadBackToScript(const ScriptPayload *pPayload)
{
    if (pPayload->m_pScript)
        PayloadToScript(pPayload->m_pLayout, static_cast<uint8 *>(pPayload->m_pScript),
            reinterpret_cast<const uint8 *>(pPayload->m_aWords));
}

void ScriptDeliverMessage(void (*pProcessMessage)(ScriptState *, ZMSG, void *), ScriptState *pSS, ZMSG msg, void *pData)
{
    g_ScriptMessageCounts[msg]++;
    g_lLastScriptMessage = msg;
    const SScriptMessageLayout *pLayout = pData ? FindScriptMessageLayout(msg) : 0;
    if (!pLayout) {
        pProcessMessage(pSS, msg, pData);
        ScriptTraceMessage(msg);
        return;
    }
    if (pLayout->m_lScriptSize > SCRIPT_PAYLOAD_WORDS * sizeof(uint64)) {
        SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "script message %s: payload too large", pLayout->m_pName);
        abort();
    }
    uint64 aScript[SCRIPT_PAYLOAD_WORDS];
    memset(aScript, 0, sizeof(aScript));
    PayloadToScript(pLayout, reinterpret_cast<uint8 *>(aScript), static_cast<const uint8 *>(pData));
    pProcessMessage(pSS, msg, aScript);
    ScriptTraceMessage(msg);
    PayloadToEngine(pLayout, static_cast<uint8 *>(pData), reinterpret_cast<const uint8 *>(aScript));
}

static uint32 PayloadHash(ZMSG msg, const void *pData)
{
    int lSize = GetMessageBodySize(msg);
    if (!pData || lSize <= 0)
        return 0;
    const uint8 *pBytes = static_cast<const uint8 *>(pData);
    uint32 lHash = 2166136261u;
    for (int i = 0; i < lSize; i++)
        lHash = (lHash ^ pBytes[i]) * 16777619u;
    return lHash;
}

static uint32 NarrowRef(REF rRef)
{
    if (rRef > 0xffffffff) {
        SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "script function returned a REF wider than 32 bits");
        abort();
    }
    return static_cast<uint32>(rRef);
}

static void SetForkStateController(const STATECONTROLLER *pForkStateController)
{
    ScriptEngine::SetForkStateController(pForkStateController);
}

static ScriptState *GetForkThread()
{
    return ScriptEngine::GetForkThread();
}

static void Sleep(float fTime)
{
    ScriptTraceService("Sleep", static_cast<uint32>(fTime * 1000.0f), 0);
    ScriptEngine::Sleep(fTime);
}

static void StopThread(ScriptState *pSS)
{
    ScriptEngine::StopThread(pSS);
}

static void TerminateThread(ScriptState *pSS)
{
    ScriptEngine::TerminateThread(pSS);
}

static void ResumeThread(ScriptState *pSS)
{
    ScriptEngine::ResumeThread(pSS);
}

static int CheckTimeout()
{
    bool bTimeout = SF_CheckTimeout();
    ScriptTraceService("CheckTimeout", bTimeout ? 1 : 0, 0);
    return bTimeout;
}

static void SendCommand(uint32 rRef, ZMSG msg, void *pData, uint32 rCaller)
{
    if (ScriptTracingCalls())
        ScriptTraceService("SendCommand", msg | (rRef << 16), PayloadHash(msg, pData));
    ScriptPayload Payload;
    void *pEngineData = ScriptPayloadFromScript(msg, pData, &Payload);
    ScriptEngine::SendCommand(rRef, msg, pEngineData, rCaller);
    ScriptPayloadBackToScript(&Payload);
}

static void SendScriptCommand(uint32 rRef, ZMSG msg, void *pData, uint32 rCaller)
{
    if (ScriptTracingCalls())
        ScriptTraceService("SendScriptCommand", msg | (rRef << 16), PayloadHash(msg, pData));
    ScriptPayload Payload;
    void *pEngineData = ScriptPayloadFromScript(msg, pData, &Payload);
    ScriptEngine::SendScriptCommand(rRef, msg, pEngineData, rCaller);
    ScriptPayloadBackToScript(&Payload);
}

static void DebugPrint(const char *, ...) {}

// --- OPENBLOOD_SCRIPT_REDZONE: guard bytes behind the scripts' own allocations ---
//
// A debugging aid (docs/development/port/native-scripts.md, "Finding a damaged
// pointer"). With OPENBLOOD_SCRIPT_REDZONE=1, every block a script allocates
// (SF.Alloc, SF.AllocNM: the frames it fills for its callees, its message
// frames) is SCRIPT_REDZONE_SIZE bytes longer, the extra bytes are filled with a
// pattern, and SF.Free/SF.FreeNM check the pattern before they free the block.
// A function that writes past the frame its caller allocated is reported with the
// block's size, the script and call that allocated it and the script that frees
// it (Scripts: red zone ...). Blocks the engine frees itself (a thread's frames
// when it ends) are not checked. Off, the wrappers call the engine directly.
enum {
    SCRIPT_REDZONE_SIZE = 32,
    SCRIPT_REDZONE_BLOCKS = 1 << 16,
    SCRIPT_REDZONE_BYTE = 0xfd
};

struct ScriptRedZoneBlock {
    void *m_pBlock;
    uint32 m_lSize;
    uint64 m_lCall;
    const char *m_pszScript;
};

static int s_iRedZone = -1;
static ScriptRedZoneBlock s_aRedZoneBlocks[SCRIPT_REDZONE_BLOCKS];
static uint64 s_lRedZoneReports;

static bool RedZoneEnabled()
{
    if (s_iRedZone < 0)
        s_iRedZone = SDL_getenv("OPENBLOOD_SCRIPT_REDZONE") ? 1 : 0;
    return s_iRedZone != 0;
}

static ScriptRedZoneBlock *RedZoneSlot(const void *pBlock)
{
    // open addressing on the block address
    uintptr lHash = (reinterpret_cast<uintptr>(pBlock) >> 2) * 0x9e3779b97f4a7c15ull;
    uint32 lIndex = static_cast<uint32>(lHash >> 48) & (SCRIPT_REDZONE_BLOCKS - 1);
    for (uint32 i = 0; i < SCRIPT_REDZONE_BLOCKS; i++) {
        ScriptRedZoneBlock *pSlot = &s_aRedZoneBlocks[(lIndex + i) & (SCRIPT_REDZONE_BLOCKS - 1)];
        if (pSlot->m_pBlock == pBlock || !pSlot->m_pBlock)
            return pSlot;
    }
    return 0;
}

static void *RedZoneAlloc(void *(*pAlloc)(unsigned int), unsigned int lSize)
{
    void *pBlock = pAlloc(lSize + SCRIPT_REDZONE_SIZE);
    if (!pBlock)
        return 0;
    memset(static_cast<char *>(pBlock) + lSize, SCRIPT_REDZONE_BYTE, SCRIPT_REDZONE_SIZE);
    ScriptRedZoneBlock *pSlot = RedZoneSlot(pBlock);
    if (pSlot) {
        pSlot->m_pBlock = pBlock;
        pSlot->m_lSize = lSize;
        pSlot->m_lCall = g_ScriptCallCount;
        pSlot->m_pszScript = ScriptRunningName();
    }
    return pBlock;
}

static void RedZoneFree(void (*pFree)(void *), void *pBlock)
{
    ScriptRedZoneBlock *pSlot = pBlock ? RedZoneSlot(pBlock) : 0;
    if (pSlot && pSlot->m_pBlock == pBlock) {
        const unsigned char *pZone = static_cast<const unsigned char *>(pBlock) + pSlot->m_lSize;
        int lFirst = -1, lLast = -1;
        for (int i = 0; i < SCRIPT_REDZONE_SIZE; i++) {
            if (pZone[i] != SCRIPT_REDZONE_BYTE) {
                if (lFirst < 0)
                    lFirst = i;
                lLast = i;
            }
        }
        if (lFirst >= 0 && ++s_lRedZoneReports <= 64) {
            const uint32 *pWords = reinterpret_cast<const uint32 *>(pZone);
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                "Scripts: red zone of a %u-byte block written at +%d to +%d (allocated by %s at call %llu, freed by %s "
                "at call %llu): %08x %08x %08x %08x %08x %08x %08x %08x",
                pSlot->m_lSize, lFirst, lLast, pSlot->m_pszScript, static_cast<unsigned long long>(pSlot->m_lCall),
                ScriptRunningName(), static_cast<unsigned long long>(g_ScriptCallCount), pWords[0], pWords[1],
                pWords[2], pWords[3], pWords[4], pWords[5], pWords[6], pWords[7]);
        }
        // tombstone-free removal: mark the slot free and reinsert the rest of the run
        pSlot->m_pBlock = 0;
        uint32 lIndex = static_cast<uint32>(pSlot - s_aRedZoneBlocks);
        for (uint32 i = 1; i < SCRIPT_REDZONE_BLOCKS; i++) {
            ScriptRedZoneBlock *pNext = &s_aRedZoneBlocks[(lIndex + i) & (SCRIPT_REDZONE_BLOCKS - 1)];
            if (!pNext->m_pBlock)
                break;
            ScriptRedZoneBlock Moved = *pNext;
            pNext->m_pBlock = 0;
            *RedZoneSlot(Moved.m_pBlock) = Moved;
        }
    }
    pFree(pBlock);
}

static void *Alloc(unsigned int lSize)
{
    ScriptTraceService("Alloc", lSize, 0);
    void *pAddr = RedZoneEnabled() ? RedZoneAlloc(ScriptEngine::Alloc, lSize) : ScriptEngine::Alloc(lSize);
    if (!pAddr)
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Scripts: out of script memory allocating %u bytes (script %s)", lSize,
            ScriptRunningName());
    return pAddr;
}

static void *AllocNM(unsigned int lSize)
{
    return RedZoneEnabled() ? RedZoneAlloc(ScriptEngine::AllocNM, lSize) : ScriptEngine::AllocNM(lSize);
}

void ScriptCheckFree(const void *pBlock, const char *pszWho);

static void Free(void *pAddr)
{
    ScriptCheckFree(pAddr, "SF.Free");
    if (RedZoneEnabled())
        RedZoneFree(ScriptEngine::Free, pAddr);
    else
        ScriptEngine::Free(pAddr);
}

static void FreeNM(void *pAddr)
{
    ScriptCheckFree(pAddr, "SF.FreeNM");
    if (RedZoneEnabled())
        RedZoneFree(ScriptEngine::FreeNM, pAddr);
    else
        ScriptEngine::FreeNM(pAddr);
}

static void RunNoBreak(ScriptState *pSS)
{
    ScriptTraceService("RunNoBreak", 0, 0);
    ScriptEngine::RunNoBreak(pSS);
}

static uint32 FindScriptStateByRef(uint32 rRef, const char *pName)
{
    REF rFound = ScriptEngine::FindScriptStateByRef(rRef, pName);
    ScriptTraceService("FindScriptStateByRef", rRef, static_cast<uint32>(rFound));
    return NarrowRef(rFound);
}

static const FUNCTIONCONTROLLER *GetAlienVirtualTableEntry(uint32 rAlien, int lOffset)
{
    int lSlot = lOffset / SCRIPT_TABLE_SLOT;
    ScriptTraceService("GetAlienVirtualTableEntry", rAlien, lSlot);
    return ScriptEngine::GetAlienVirtualTableEntry(rAlien, lSlot * static_cast<int>(sizeof(const FUNCTIONCONTROLLER *)));
}

static ScriptState *GetAlienScriptState(uint32 rAlien)
{
    return ScriptEngine::GetAlienScriptState(rAlien);
}

static uint32 GetRootScriptStateRef()
{
    return NarrowRef(ScriptEngine::GetRootScriptStateRef());
}

static void *Memcpy(void *dest, const void *source, unsigned int size)
{
    return memcpy(dest, source, size);
}

static void Memset(void *dest, const char lVal, unsigned int size)
{
    memset(dest, lVal, size);
}

static int GetPriority(ScriptState *pSS)
{
    return ScriptEngine::GetPriority(pSS);
}

static void SetPriority(ScriptState *pSS, int lPriority)
{
    ScriptTraceService("SetPriority", lPriority, 0);
    ScriptEngine::SetPriority(pSS, lPriority);
}

void ScriptInstallFunctions(void *pTable)
{
    ScriptFunctionTable Functions = {
        SetForkStateController,
        GetForkThread,
        Sleep,
        StopThread,
        TerminateThread,
        ResumeThread,
        CheckTimeout,
        SendCommand,
        SendScriptCommand,
        DebugPrint,
        SF_Pack,
        SF_Unpack,
        PortScriptInput,
        SF_GetZDefine,
        Alloc,
        AllocNM,
        Free,
        FreeNM,
        RunNoBreak,
        FindScriptStateByRef,
        GetAlienVirtualTableEntry,
        GetAlienScriptState,
        GetRootScriptStateRef,
        Memcpy,
        Memset,
        GetPriority,
        SetPriority,
    };
    memcpy(pTable, &Functions, sizeof(Functions));
}
