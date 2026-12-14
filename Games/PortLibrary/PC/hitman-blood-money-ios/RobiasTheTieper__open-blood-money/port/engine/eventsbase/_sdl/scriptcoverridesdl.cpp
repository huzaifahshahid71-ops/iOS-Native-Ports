// The scene-script object's port behaviour, kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md):
// - Lua mods see scripts load, run and receive messages (obm.scripts,
//   engine/mods/_sdl/modluascripts.cpp), and can replace or disable them;
// - the native-script diagnostics: runs are traced (OPENBLOOD_TRACE_SCRIPT_RUNS),
//   frames and imports are checked against the sizes the scripts need.
#include "engine/eventsbase/scriptc.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/scheduledevent.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/offsetalloc.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zscriptc.h"
#include "engine/mods/_sdl/modhooks.h"
#include "engine/zstdlib/_sdl/scriptcallsdl.h"
#include "engine/zstdlib/_sdl/scriptlevelsdl.h"
#include "engine/zstdlib/ccom.h"
#include "openblood/crt.h"
#include "openblood/scriptlevel.h"
#include <SDL3/SDL.h>
#if defined(_WIN32)
#include <windows.h>
#endif

// The game unit's state the copies below use (OBM_STATIC in scriptc.cpp).
typedef std::map<zstring, const char *, std::less<zstring>, std::allocator<std::pair<const zstring, const char *> > >
    ScriptStringMap;
extern ScriptStringMap *s_pStringMap;
extern bool s_bLoading;
extern ZScheduledScript *g_pZSC;
extern REF s_CurrentRootScriptCRef;
extern char *g_pZScriptCDataBlock;
extern ZOffsetAlloc *g_pMessageAllocator;
extern "C" int GetNativeMessageBodySize(ZMSG msg);
void ScriptDeliverMessage(void (*pProcessMessage)(ScriptState *, ZMSG, void *), ScriptState *pSS, ZMSG msg, void *pData);
template <class T, class T0, class T1, class T2, class T3>
T *znew_placement(void *pMemory, T0 p0, T1 p1, T2 p2, T3 p3);

// As in scriptc.cpp.
enum {
    MESSAGE_MEMORY_SIZE = 0x1000,
    MESSAGE_MAX_ALLOCS = 32,
    MESSAGE_MEMORY_START = sizeof(ZOffsetAlloc) + MESSAGE_MAX_ALLOCS * sizeof(ZOffsetAlloc::ZLink)
};

void ScriptCheckRemember(REF rScript, const char *pszName, const void *pInfo);
void ScriptCheckInstallCallHook();

// --- Imports: the bytes a script's Imports function reads (SF.Input) ---

static char *s_pImportBytes;
static uint32 s_lImportBytes;
static uint32 s_lImportCapacity;
static bool s_bCapturingImports;

// SF.Input for the native scripts (scriptfunctionssdl.cpp): the game's SF_Input,
// and while a script loads a copy of what it read, which is the data block
// PostLoad built from the scene's properties.
void PortScriptInput(void *pData, unsigned int length)
{
    if (s_bCapturingImports) {
        if (s_lImportBytes + length > s_lImportCapacity) {
            uint32 lCapacity = s_lImportCapacity ? s_lImportCapacity * 2 : 256;
            while (lCapacity < s_lImportBytes + length)
                lCapacity *= 2;
            char *pBytes = static_cast<char *>(SDL_realloc(s_pImportBytes, lCapacity));
            if (pBytes) {
                s_pImportBytes = pBytes;
                s_lImportCapacity = lCapacity;
            }
        }
        if (s_lImportBytes + length <= s_lImportCapacity)
            SDL_memcpy(s_pImportBytes + s_lImportBytes, g_pZScriptCDataBlock, length);
    }
    s_lImportBytes += length;
    SF_Input(pData, length);
}

// The size of the data block PostLoad builds for an import list.
static intptr ImportsSize(const SCRIPTIMPORT *pImports)
{
    intptr lSize = 0;
    for (const SCRIPTIMPORT *c = pImports; c->m_SIT != SIT_END; c++) {
        switch (c->m_SIT) {
        case SIT_BYTE:
            lSize += c->m_lAmount;
            break;
        case SIT_SHORT:
            lSize += c->m_lAmount * sizeof(int16);
            break;
        case SIT_STRING:
            lSize += c->m_lAmount * sizeof(const char *);
            break;
        default:
            lSize += c->m_lAmount * sizeof(int32);
            break;
        }
    }
    return lSize;
}

// A new script loaded (ZScriptC::PostLoad): the load is traced and its imports
// checked, and the Lua mods learn of the script with its imported values.
static void ScriptLoaded(ZScriptC *pScript, const SCRIPTCREATOR *pCreator)
{
    if (pCreator->m_pImports) {
        // Imports and UnpackResources ran.
        const intptr lImportsSize = ImportsSize(pCreator->m_pImports);
        ScriptTraceRun();
        ScriptCheckImports(pCreator->m_pName, s_lImportBytes, lImportsSize);
        ScriptTraceRun();
        // The Lua side reads the values by the import list's layout, so only a
        // capture that holds all of it is passed on: a script that read fewer
        // bytes (which ScriptCheckImports reports) would have it read the previous
        // script's bytes or past the buffer.
        const bool bComplete = s_lImportBytes <= s_lImportCapacity && static_cast<intptr>(s_lImportBytes) >= lImportsSize;
        PortModScriptLoaded(pScript, pCreator->m_pName, pCreator->m_pImports, bComplete ? s_pImportBytes : 0);
    } else {
        // A script without imports is still listed for obm.scripts.
        PortModScriptLoaded(pScript, pCreator->m_pName, 0, 0);
    }
}

// Port copy of 0x001fb668: ZScriptC::PostLoad (2540 bytes) (src/engine/eventsbase/scriptc.cpp)
bool ZScriptC::PostLoad(ISerializerStream &stream)
{
    // Port: a new script's imports are captured as its Imports function reads them
    // (SF.Input). The creator shares its field with the state this creates, so it
    // is kept for the report at the end.
    const SCRIPTCREATOR *pPortCreator = m_pScriptCreator;
    const bool bPortNewScript = pPortCreator && !stream.IsSavedGame() && !g_pEngineData->m_LoadingGame;
    s_lImportBytes = 0;
    s_bCapturingImports = bPortNewScript;
    if (m_pScriptCreator) {
        const bool bSaveGame = g_pEngineData->m_LoadingGame;
        if (stream.IsSavedGame()) {
            LoadSaveGame(stream);
        } else {
            if (!s_pStringMap) {
                s_pStringMap = new ScriptStringMap;
            }
            s_bLoading = true;
            const SCRIPTCREATOR *pScriptCreator = m_pScriptCreator;
            if (pScriptCreator) {
                if (!bSaveGame) {
                    m_pInitialScriptStateInfo = CreateScript(pScriptCreator);
                }
                if (pScriptCreator->m_pImports) {
                    int sz = 0;
                    int largest = 0;
                    int maxsz;
                    char *pDataBlock = 0;
                    for (const SCRIPTIMPORT *c = pScriptCreator->m_pImports; c->m_SIT != SIT_END; c++) {
                        const int l = c->m_lAmount;
                        switch (c->m_SIT) {
                        case SIT_BYTE:
                            sz += l;
                            break;
                        case SIT_SHORT:
                            sz += l * sizeof(int16);
                            break;
                        case SIT_LONG:
                        case SIT_FLOAT:
                        case SIT_REF:
                            sz += c->m_lAmount * sizeof(int32);
                            break;
                        case SIT_STRING:
                            sz += c->m_lAmount * sizeof(const char *);
                            break;
                        default:
                            ZDebugBreak();
                            break;
                        }
                        if (largest < l) {
                            largest = l;
                        }
                    }
                    maxsz = sz;
                    if (!bSaveGame) {
                        pDataBlock = static_cast<char *>(__builtin_alloca(sz));
                    }
                    sz = 0;
                    // Port: the buffers ee-gcc's variable length arrays were, on the stack.
                    int32 *tmp = static_cast<int32 *>(__builtin_alloca(largest * sizeof(int32)));
                    const char **pStrings = static_cast<const char **>(__builtin_alloca(largest * sizeof(const char *)));
                    for (const SCRIPTIMPORT *c = pScriptCreator->m_pImports; c->m_SIT != SIT_END; c++) {
                        switch (c->m_SIT) {
                        case SIT_BYTE: {
                            stream.ExchangeArray(ZToken::Void, tmp, c->m_lAmount);
                            if (bSaveGame) {
                                break;
                            }
                            int8 *t = static_cast<int8 *>(pDataBlock + sz);
                            for (uint32 i = 0; i < c->m_lAmount; i++) {
                                t[i] = tmp[i];
                            }
                            sz += c->m_lAmount;
                            break;
                        }
                        case SIT_SHORT: {
                            stream.ExchangeArray(ZToken::Void, tmp, c->m_lAmount);
                            if (bSaveGame) {
                                break;
                            }
                            int16 *t = reinterpret_cast<int16 *>(pDataBlock + sz);
                            for (uint32 i = 0; i < c->m_lAmount; i++) {
                                t[i] = tmp[i];
                            }
                            sz += c->m_lAmount * sizeof(int16);
                            break;
                        }
                        case SIT_FLOAT:
                            stream.ExchangeArray(ZToken::Void, reinterpret_cast<float *>(tmp), c->m_lAmount);
                            if (bSaveGame) {
                                break;
                            }
                            memcpy(pDataBlock + sz, tmp, c->m_lAmount * sizeof(int32));
                            sz += c->m_lAmount * sizeof(int32);
                            break;
                        case SIT_STRING: {
                            stream.ExchangeArray(ZToken::Void, pStrings, c->m_lAmount);
                            if (bSaveGame || !m_pInitialScriptStateInfo) {
                                break;
                            }
                            for (uint32 i = 0; i < c->m_lAmount; i++) {
                                zstring s = pStrings[i];
                                if (!(*s_pStringMap)[s]) {
                                    char *pString = static_cast<char *>(ScriptEngine::Alloc(strlen(pStrings[i]) + 1));
                                    strcpy(pString, pStrings[i]);
                                    (*s_pStringMap)[s] = pString;
                                }
                                pStrings[i] = (*s_pStringMap)[s];
                            }
                            memcpy(pDataBlock + sz, pStrings, c->m_lAmount * sizeof(*pStrings));
                            sz += c->m_lAmount * sizeof(*pStrings);
                            break;
                        }
                        case SIT_LONG:
                            stream.ExchangeArray(ZToken::Void, tmp, c->m_lAmount);
                            if (bSaveGame) {
                                break;
                            }
                            memcpy(pDataBlock + sz, tmp, c->m_lAmount * sizeof(int32));
                            sz += c->m_lAmount * sizeof(int32);
                            break;
                        case SIT_REF: {
                            uint8 *pReferenceBytes = 0;
                            if (!bSaveGame) {
                                pReferenceBytes = reinterpret_cast<uint8 *>(pDataBlock + sz);
                            }
                            for (uint32 i = c->m_lAmount; i--;) {
                                const char *id;
                                stream.Exchange(ZToken::Void, id);
                                if (!bSaveGame) {
                                    pReferenceBytes[0] = g_pEngineData->GetREFByName(id);
                                    pReferenceBytes[1] = g_pEngineData->GetREFByName(id) >> 8;
                                    pReferenceBytes[2] = g_pEngineData->GetREFByName(id) >> 16;
                                    pReferenceBytes[3] = g_pEngineData->GetREFByName(id) >> 24;
                                    pReferenceBytes += sizeof(int32);
                                }
                            }
                            sz += c->m_lAmount * sizeof(int32);
                            break;
                        }
                        default:
                            ZDebugBreak();
                            break;
                        }
                    }
                    if (maxsz < sz) {
                        ZDebugBreak();
                    }
                    if ((!bSaveGame && stristr(g_pEngineData->GetSceneName(), "M00_MAIN")) ||
                        stristr(g_pEngineData->GetSceneName(), "Respawn")) {
                        m_pStoredDataBlock = new char[sz];
                        // Port: a saved game builds no data block (the game
                        // copied from an uninitialised pointer here).
                        if (pDataBlock)
                            memcpy(m_pStoredDataBlock, pDataBlock, sz);
                        else
                            memset(m_pStoredDataBlock, 0, sz);
                    } else {
                        m_pStoredDataBlock = 0;
                    }
                    if (!bSaveGame && m_pInitialScriptStateInfo) {
                        g_pZScriptCDataBlock = pDataBlock;
                        ScriptState *pSS = m_pInitialScriptStateInfo->m_pRootScriptState;
                        pScriptCreator->Imports(pSS);
                        pScriptCreator->UnpackResources(pSS);
                    }
                }
            }
        }
    }
    if (!stream.IsSavedGame() && stream.IsTagged()) {
        stream.Skip();
    }
    // Port: the load is traced and its imports checked, and the Lua mods learn of
    // the script with its imported values.
    s_bCapturingImports = false;
    if (bPortNewScript && m_pInitialScriptStateInfo)
        ScriptLoaded(this, pPortCreator);
    // Port: OPENBLOOD_SCRIPT_CHECK remembers every script it loads.
    if (bPortNewScript && SDL_getenv("OPENBLOOD_SCRIPT_CHECK"))
        ScriptCheckRemember(GetRef(), pPortCreator->m_pName, m_pInitialScriptStateInfo);
    return true;
}

// --- OPENBLOOD_SCRIPT_CHECK: every script's states checked after each update ---
//
// A debugging aid for the native scripts (docs/development/port/native-scripts.md,
// "Finding a damaged pointer"). With OPENBLOOD_SCRIPT_CHECK=1, every script that
// runs or takes a message is remembered, and after each SchedUpdate and each
// outermost Command every thread of every remembered script is checked: its
// creator chain, state controllers, virtual table and frames' controllers lie in
// the level's image, and every pointer into the script heap (frames, the alien
// call, async calls, the message queue, the variables) has the heap's upper half.
// The first damaged field of each script is logged with the update that left it
// (Scripts: check ...), so the script that ran last is the writer or ran just
// after it. A message allocator in use means a message is being handled; its
// frames live on the stack, so no check runs then.
extern uint64 g_ScriptCallCount;
extern void (*g_pScriptCheckHook)(const char *pszWhat);
static int s_iScriptCheck = -1;
static REF s_aCheckedScripts[4096];
static const char *s_apCheckedNames[4096];
static const void *s_apCheckedInfos[4096];
static bool s_abCheckedReported[4096];
static int s_lCheckedScripts;
static uint64 s_lScriptChecks;
static uint64 s_lScriptCheckReports;

// The offset of a function in the executable, for tools/port/pdb_symbol.py.
static uintptr ScriptCodeOffset(const void *pCode)
{
    const void *pBase = pCode ? ScriptImageBase(pCode) : 0;
    return pBase ? reinterpret_cast<uintptr>(pCode) - reinterpret_cast<uintptr>(pBase) : 0;
}

static bool ScriptChecking()
{
    if (s_iScriptCheck < 0)
        s_iScriptCheck = SDL_getenv("OPENBLOOD_SCRIPT_CHECK") ? SDL_atoi(SDL_getenv("OPENBLOOD_SCRIPT_CHECK")) : 0;
    return s_iScriptCheck != 0;
}

// OPENBLOOD_SCRIPT_WATCH=<script name> (Windows): a hardware write watchpoint on
// the allocator header word of that script's first frame, set when the script
// loads. Each write is logged with the writing instruction and the code
// addresses on the stack, as offsets for tools/port/pdb_symbol.py (Scripts:
// watch ...). Only the first script of that name is watched.
#if defined(_WIN32)
static void *s_pWatchAddress;
static uint32 s_lWatchValue;
static int s_lWatchHits;
enum { SCRIPT_WATCH_ARM = 0xE0B10001 };

static LONG CALLBACK ScriptWatchHandler(EXCEPTION_POINTERS *pException)
{
    CONTEXT *pContext = pException->ContextRecord;
    if (pException->ExceptionRecord->ExceptionCode == SCRIPT_WATCH_ARM) {
        pContext->Dr0 = reinterpret_cast<DWORD64>(s_pWatchAddress);
        pContext->Dr7 = (1u << 0) | (1u << 16) | (3u << 18);
        pContext->ContextFlags |= CONTEXT_DEBUG_REGISTERS;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (pException->ExceptionRecord->ExceptionCode == EXCEPTION_SINGLE_STEP && (pContext->Dr6 & 1)) {
        pContext->Dr6 = 0;
        const uint32 lValue = *static_cast<const uint32 *>(s_pWatchAddress);
        if (lValue != s_lWatchValue && s_lWatchHits++ < 32) {
            const uintptr lBase = reinterpret_cast<uintptr>(GetModuleHandleA(0));
            const IMAGE_NT_HEADERS *pNt = reinterpret_cast<const IMAGE_NT_HEADERS *>(
                lBase + reinterpret_cast<const IMAGE_DOS_HEADER *>(lBase)->e_lfanew);
            const uintptr lEnd = lBase + pNt->OptionalHeader.SizeOfImage;
            char szStack[512];
            int lUsed = 0;
            const uintptr *pStack = reinterpret_cast<const uintptr *>(pContext->Rsp);
            for (int i = 0; i < 256 && lUsed < 440; i++) {
                if (pStack[i] >= lBase && pStack[i] < lEnd)
                    lUsed += SDL_snprintf(szStack + lUsed, sizeof(szStack) - lUsed, " 0x%llx",
                        static_cast<unsigned long long>(pStack[i] - lBase));
            }
            szStack[lUsed] = 0;
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                "Scripts: watch %p: %08x -> %08x at +0x%llx (script %s, %llu script calls); stack:%s", s_pWatchAddress,
                s_lWatchValue, lValue, static_cast<unsigned long long>(pContext->Rip - lBase), ScriptRunningName(),
                static_cast<unsigned long long>(g_ScriptCallCount), szStack);
        }
        s_lWatchValue = lValue;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

static void ScriptWatch(const char *pszName, const void *pInfo)
{
    const char *pszWatch = SDL_getenv("OPENBLOOD_SCRIPT_WATCH");
    if (s_pWatchAddress || !pszWatch || !pszName || !pInfo || SDL_strcmp(pszWatch, pszName))
        return;
    const ScriptState *pRoot = static_cast<const ScriptStateInfo *>(pInfo)->m_pRootScriptState;
    if (!pRoot || !pRoot->m_pVariables)
        return;
    s_pWatchAddress = reinterpret_cast<char *>(pRoot->m_pVariables) - sizeof(uint32);
    s_lWatchValue = *static_cast<const uint32 *>(s_pWatchAddress);
    AddVectoredExceptionHandler(1, ScriptWatchHandler);
    SDL_Log("Scripts: watching %p (the header of %s's first frame, %08x)", s_pWatchAddress, pszName, s_lWatchValue);
}

// Debug registers belong to a thread: the watch is armed on the thread that
// runs the scripts, at the first update, not on the loading thread.
static void ScriptWatchArm()
{
    static bool s_bArmed;
    if (s_pWatchAddress && !s_bArmed) {
        s_bArmed = true;
        RaiseException(SCRIPT_WATCH_ARM, 0, 0, 0);
        SDL_Log("Scripts: watch armed on thread %lu", GetCurrentThreadId());
    }
}
#else
static void ScriptWatch(const char *, const void *) {}
static void ScriptWatchArm() {}
#endif

void ScriptCheckRemember(REF rScript, const char *pszName, const void *pInfo)
{
    ScriptWatch(pszName, pInfo);
    for (int i = 0; i < s_lCheckedScripts; i++) {
        if (s_aCheckedScripts[i] == rScript)
            return;
    }
    if (s_lCheckedScripts < static_cast<int>(sizeof(s_aCheckedScripts) / sizeof(s_aCheckedScripts[0]))) {
        s_apCheckedNames[s_lCheckedScripts] = pszName;
        s_apCheckedInfos[s_lCheckedScripts] = pInfo;
        s_abCheckedReported[s_lCheckedScripts] = false;
        s_aCheckedScripts[s_lCheckedScripts++] = rScript;
    }
}

// The level's scripts unload (ScriptLevelDetach): the names point into its image
// and the REFs are reused by the next scene's events.
void ScriptCheckForget()
{
    s_lCheckedScripts = 0;
}

// A pointer into the script heap shares the heap's upper half (it is one block
// the level attach allocates); a pointer whose low half was overwritten keeps
// the upper half and fails the range test only, so both are reported.
static bool ScriptHeapPointer(const void *pPointer, uintptr lHeapHigh)
{
    const uintptr lValue = reinterpret_cast<uintptr>(pPointer);
    const uintptr lMessage = reinterpret_cast<uintptr>(g_pMessageAllocator);
    return !pPointer || (lValue >> 32) == lHeapHigh ||
        (lMessage && lValue >= lMessage && lValue < lMessage + MESSAGE_MEMORY_SIZE);
}

static bool ScriptImagePointer(const void *pPointer)
{
    return !pPointer || ScriptEngine::IsScriptCode(pPointer);
}

// The script allocator's header word before a block holds the block's size,
// header included (4-byte aligned, at least the size asked for plus the header).
// A block from the message allocator (on the stack) is not checked.
static bool ScriptBlockHeaderValid(const void *pBlock, uint32 lMinimum)
{
    const char *pStart = static_cast<const char *>(pBlock) - sizeof(uint32);
    const char *pMessage = reinterpret_cast<const char *>(g_pMessageAllocator);
    if (pMessage && pStart >= pMessage && pStart < pMessage + MESSAGE_MEMORY_SIZE)
        return true;
    const uint32 lSize = *reinterpret_cast<const uint32 *>(pStart);
    return !(lSize & 3) && lSize >= lMinimum + sizeof(uint32) && lSize < 0x10000;
}

static const char *ScriptCheckState(const ScriptState *pSS, uintptr lHeapHigh, const void **ppBad, int iDepth)
{
    if (!ScriptHeapPointer(pSS, lHeapHigh)) {
        *ppBad = pSS;
        return "state pointer";
    }
    if (!pSS)
        return 0;
    int i = 0;
    for (const SCRIPTCREATOR *pCreator = pSS->m_pCreator; pCreator && i < 16; pCreator = pCreator->m_pParentCreator, i++) {
        if (!ScriptImagePointer(pCreator)) {
            *ppBad = pCreator;
            return i ? "parent creator" : "creator";
        }
    }
    const void *apImage[] = { pSS->m_pStateController, pSS->m_pPreviousStateController, pSS->m_pNextStateController,
        pSS->m_pMessageHandler, pSS->m_pFunctionsVirtualTable };
    static const char *const s_apImageNames[] = { "state controller", "previous state controller",
        "next state controller", "message handler", "virtual table" };
    for (i = 0; i < 5; i++) {
        if (!ScriptImagePointer(apImage[i])) {
            *ppBad = apImage[i];
            return s_apImageNames[i];
        }
    }
    const void *apHeap[] = { pSS->m_pScriptVariables, pSS->m_pStateVariables, pSS->m_pVariables, pSS->m_pAsyncCall,
        pSS->m_pAsyncCallLast, pSS->m_pAlienCall, pSS->m_pMessageCue };
    static const char *const s_apHeapNames[] = { "script variables", "state variables", "frame", "async call",
        "last async call", "alien call", "message cue" };
    for (i = 0; i < 7; i++) {
        if (!ScriptHeapPointer(apHeap[i], lHeapHigh)) {
            *ppBad = apHeap[i];
            return s_apHeapNames[i];
        }
    }
    i = 0;
    for (const LocalVarEntry *pFrame = pSS->m_pVariables; pFrame && i < 64; pFrame = pFrame->m_pPrevVariables, i++) {
        if (!ScriptHeapPointer(pFrame->m_pPrevVariables, lHeapHigh) || !ScriptHeapPointer(pFrame->m_pNextVariables, lHeapHigh)) {
            *ppBad = pFrame;
            return "frame link";
        }
        if (!ScriptImagePointer(pFrame->m_pFunctionController) && pFrame->m_pFunctionController != g_pForkStateFree) {
            *ppBad = pFrame->m_pFunctionController;
            return "frame controller";
        }
        if (!ScriptBlockHeaderValid(pFrame, sizeof(LocalVarEntry))) {
            *ppBad = pFrame;
            return "frame block header";
        }
    }
    if (pSS->m_pScriptVariables && pSS->m_pCreator && ScriptImagePointer(pSS->m_pCreator) &&
        !ScriptBlockHeaderValid(pSS->m_pScriptVariables, pSS->m_pCreator->m_lScriptVariablesSize)) {
        *ppBad = pSS->m_pScriptVariables;
        return "script variables block header";
    }
    i = 0;
    for (const AsyncCall_Struct *pCall = pSS->m_pAsyncCall; pCall && i < 32; pCall = pCall->m_pNext, i++) {
        if (!ScriptHeapPointer(pCall->m_pNext, lHeapHigh) || !ScriptHeapPointer(pCall->m_pLVE, lHeapHigh)) {
            *ppBad = pCall;
            return "async call link";
        }
    }
    if (pSS->m_pAlienCall && iDepth < 8)
        return ScriptCheckState(pSS->m_pAlienCall, lHeapHigh, ppBad, iDepth + 1);
    return 0;
}

static void ScriptCheckAll(ZScriptC *pRan, const char *pszWhen, const FUNCTIONCONTROLLER *pRun = 0)
{
    if (g_pMessageAllocator && s_iScriptCheck < 3)
        return;
    s_lScriptChecks++;
    for (int iScript = 0; iScript < s_lCheckedScripts; iScript++) {
        if (s_abCheckedReported[iScript])
            continue;
        ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(s_aCheckedScripts[iScript]);
        if (!pEvent || !pEvent->EventName() || SDL_strcmp(pEvent->EventName(), "ScriptC"))
            continue;
        ZScriptC *pScript = static_cast<ZScriptC *>(pEvent);
        ZScheduledScript *pFirst = static_cast<ZScheduledScript *>(pScript->m_pScheduleEvent);
        ZScheduledScript *pThread = pFirst;
        for (int iThread = 0; pThread && iThread < 64; iThread++) {
            const ScriptStateInfo *pInfo = static_cast<const ScriptStateInfo *>(pThread->m_pStoredStack);
            if (pInfo) {
                const uintptr lHeapHigh = reinterpret_cast<uintptr>(pInfo) >> 32;
                const void *pBad = 0;
                const char *pszField = ScriptCheckState(pInfo->m_pRootScriptState, lHeapHigh, &pBad, 0);
                if (!pszField && pInfo->m_pCurrentScriptState != pInfo->m_pRootScriptState)
                    pszField = ScriptCheckState(pInfo->m_pCurrentScriptState, lHeapHigh, &pBad, 0);
                if (pszField) {
                    s_lScriptCheckReports++;
                    if (s_lScriptCheckReports <= 64) {
                        const ScriptState *pRoot = pInfo->m_pRootScriptState;
                        const char *pszName = ScriptHeapPointer(pRoot, lHeapHigh) && pRoot &&
                                ScriptImagePointer(pRoot->m_pCreator) && pRoot->m_pCreator
                            ? pRoot->m_pCreator->m_pName
                            : "?";
                        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                            "Scripts: check %llu (%s of %llx %s, function +0x%llx, %llu script calls): script %llx %s (%s, "
                            "loaded with state info %p) thread %d: %s %p (state info %p, root %p, current %p)",
                            static_cast<unsigned long long>(s_lScriptChecks), pszWhen, static_cast<unsigned long long>(pRan ? pRan->GetRef() : 0),
                            ScriptRunningName(),
                            static_cast<unsigned long long>(pRun ? ScriptCodeOffset(reinterpret_cast<const void *>(pRun->m_pEntryPoint)) : 0),
                            static_cast<unsigned long long>(g_ScriptCallCount),
                            static_cast<unsigned long long>(s_aCheckedScripts[iScript]), pszName, s_apCheckedNames[iScript] ? s_apCheckedNames[iScript] : "-",
                            s_apCheckedInfos[iScript], iThread, pszField, pBad, pInfo, pRoot,
                            pInfo->m_pCurrentScriptState);
                    }
                    // Reported once: the script stays in the list, marked, so that
                    // its next update does not add it again. (Clearing its REF let
                    // ScriptCheckScope add it again, nameless, and report it anew.)
                    s_abCheckedReported[iScript] = true;
                    break;
                }
            }
            pThread = pThread->GetNextThread();
            if (pThread == pFirst)
                break;
        }
    }
}

// A block about to be freed must not hold another script's state info or root
// state: OPENBLOOD_SCRIPT_CHECK reports the free that would leave a script with
// a dangling state (the allocator's header word before the block is its size).
void ScriptCheckFree(const void *pBlock, const char *pszWho)
{
    if (!ScriptChecking() || !pBlock)
        return;
    const char *pStart = static_cast<const char *>(pBlock) - sizeof(uint32);
    const char *pMessage = reinterpret_cast<const char *>(g_pMessageAllocator);
    if (pMessage && pStart >= pMessage && pStart < pMessage + MESSAGE_MEMORY_SIZE)
        return;
    const char *pEnd = pStart + *reinterpret_cast<const uint32 *>(pStart);
    for (int iScript = 0; iScript < s_lCheckedScripts; iScript++) {
        if (s_abCheckedReported[iScript])
            continue;
        ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(s_aCheckedScripts[iScript]);
        if (!pEvent || !pEvent->EventName() || SDL_strcmp(pEvent->EventName(), "ScriptC"))
            continue;
        ZScheduledScript *pFirst = static_cast<ZScheduledScript *>(static_cast<ZScriptC *>(pEvent)->m_pScheduleEvent);
        ZScheduledScript *pThread = pFirst;
        for (int iThread = 0; pThread && iThread < 64; iThread++) {
            const ScriptStateInfo *pInfo = static_cast<const ScriptStateInfo *>(pThread->m_pStoredStack);
            const char *apOwned[] = { reinterpret_cast<const char *>(pInfo),
                pInfo ? reinterpret_cast<const char *>(pInfo->m_pRootScriptState) : 0 };
            for (int i = 0; i < 2; i++) {
                if (apOwned[i] && apOwned[i] >= pStart && apOwned[i] < pEnd && ++s_lScriptCheckReports <= 64) {
                    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                        "Scripts: check: %s frees the %u-byte block %p (script %s, %llu script calls), which holds the %s "
                        "%p of script %llx (%s) thread %d",
                        pszWho, static_cast<unsigned>(pEnd - pStart), pBlock, ScriptRunningName(),
                        static_cast<unsigned long long>(g_ScriptCallCount), i ? "root state" : "state info", apOwned[i],
                        static_cast<unsigned long long>(s_aCheckedScripts[iScript]), s_apCheckedNames[iScript] ? s_apCheckedNames[iScript] : "-", iThread);
                }
            }
            pThread = pThread->GetNextThread();
            if (pThread == pFirst)
                break;
        }
    }
}

// OPENBLOOD_SCRIPT_CHECK=3 also checks after every interface call and before
// every script service (scriptcallsdl.cpp, scriptfunctionssdl.cpp), messages
// included, which names the call a damage follows.
static void ScriptCheckAfterCall(const char *pszWhat)
{
    ScriptCheckAll(0, pszWhat);
}

void ScriptCheckInstallCallHook()
{
    if (ScriptChecking() && s_iScriptCheck > 2)
        g_pScriptCheckHook = ScriptCheckAfterCall;
}

// Runs the check when a script update or message delivery ends.
struct ScriptCheckScope {
    ZScriptC *m_pScript;
    const char *m_pszWhen;
    ScriptCheckScope(ZScriptC *pScript, const char *pszWhen) : m_pScript(0), m_pszWhen(pszWhen)
    {
        if (ScriptChecking()) {
            ScriptWatchArm();
            if (s_iScriptCheck > 2 && !g_pScriptCheckHook)
                ScriptCheckInstallCallHook();
            m_pScript = pScript;
            ScriptCheckRemember(pScript->GetRef(), 0, 0);
        }
    }
    ~ScriptCheckScope()
    {
        if (m_pScript)
            ScriptCheckAll(m_pScript, m_pszWhen);
    }
};

// Whether a message sent to the script now goes to its handler, rather than to
// its message queue (which SchedUpdate empties through Command later) or nowhere.
static bool ScriptTakesMessageNow(ZScheduledScript *pFirst)
{
    ZScheduledScript *pZSC = pFirst;
    while (pZSC) {
        if (pZSC->m_pStoredStack) {
            ScriptState *pSS = static_cast<ScriptStateInfo *>(pZSC->m_pStoredStack)->m_pRootScriptState;
            if (!(pSS->m_Flags & (SSF_NOMESSAGES | SSF_MESSAGECUE)) && pSS->m_pStateController && pSS->m_pVariables)
                return true;
        }
        pZSC = pZSC->GetNextThread();
        if (pZSC == pFirst)
            break;
    }
    return false;
}

// MSG_ActorDamage (hitman3/characters/hm3actor.h): the damage an actor's script takes.
static const ZMSG MOD_MSG_ACTOR_DAMAGE = 0x921;

// Port copy of 0x001fccd0: ZScriptC::Command (832 bytes) (src/engine/eventsbase/scriptc.cpp)
int32 ZScriptC::Command(ZMSG Msg, void *pData)
{
    static int lMessageAllocatorCount = 0;
    // Port: OPENBLOOD_SCRIPT_CHECK checks every script when the message is delivered.
    ScriptCheckScope Check(this, "message");
    // Port: the damage intercept learns who sent the damage the script will take.
    if (Msg == MOD_MSG_ACTOR_DAMAGE && pData && GetBaseGeom())
        PortModNoteActorDamageMessage(GetBaseGeom()->GetRef(), pData);
    // Port: a Lua replacement or hook can take a message the script would handle now.
    if (ScriptTakesMessageNow(static_cast<ZScheduledScript *>(m_pScheduleEvent)) && !PortModScriptOnMessage(this, Msg, pData))
        return 0;
    ZScheduledScript *pFirst = static_cast<ZScheduledScript *>(m_pScheduleEvent);
    ZScheduledScript *pZSC = pFirst;
    while (pZSC) {
        if (pZSC->m_pStoredStack) {
            ScriptState *pSS = static_cast<ScriptStateInfo *>(pZSC->m_pStoredStack)->m_pRootScriptState;
            bool bWasInMessage;
            const SCRIPTCREATOR *pMH;
            const SCRIPTCREATOR *pOrgMH;
            bool bGotAsync;
            const STATECONTROLLER *pStateController;
            AsyncCall_Struct *pACS;
            g_pZSC = pZSC;
            if (!(pSS->m_Flags & SSF_NOMESSAGES)) {
                if (pSS->m_Flags & SSF_MESSAGECUE) {
                    int lNumMessages = (pSS->m_Flags & SSF_MESSAGECOUNT) >> SSF_MESSAGECOUNT_SHIFT;
                    if (lNumMessages != SSF_MAXMESSAGES) {
                        int lMsgBodySize = GetNativeMessageBodySize(Msg);
                        if (lMsgBodySize >= 0) {
                            MessageCue *pEntry = pSS->m_pMessageCue;
                            MessageCue *pNewEntry;
                            while (pEntry) {
                                if (pEntry->msg == Msg && !memcmp(pEntry + 1, pData, lMsgBodySize)) {
                                    goto AlreadyQueued;
                                }
                                pEntry = pEntry->m_pNext;
                            }
                            pNewEntry = static_cast<MessageCue *>(ScriptEngine::AllocNM(lMsgBodySize + sizeof(MessageCue)));
                            if (pNewEntry) {
                                pNewEntry->msg = Msg;
                                if (lMsgBodySize && pData) {
                                    memcpy(pNewEntry + 1, pData, lMsgBodySize);
                                }
                                if (pSS->m_pMessageCue) {
                                    pSS->m_pMessageCue->m_pLast->m_pNext = pNewEntry;
                                    pSS->m_pMessageCue->m_pLast = pNewEntry;
                                } else {
                                    pSS->m_pMessageCue = pNewEntry;
                                    pNewEntry->m_pLast = pNewEntry;
                                    pSS->m_pMessageCue->m_pNext = 0;
                                }
                                lNumMessages++;
                                pSS->m_Flags = (pSS->m_Flags & ~SSF_MESSAGECOUNT) | (lNumMessages << SSF_MESSAGECOUNT_SHIFT);
                            }
                        AlreadyQueued:;
                        }
                    }
                } else {
                    pMH = pSS->m_pCreator;
                    pOrgMH = pSS->m_pMessageHandler;
                    bWasInMessage = (pSS->m_Flags & SSF_INMESSAGE) != 0;
                    pSS->m_Flags |= SSF_INMESSAGE;
                    pSS->m_pMessageHandler = pMH;
                    if (!g_pMessageAllocator) {
                        char *pMemory = static_cast<char *>(__builtin_alloca(MESSAGE_MEMORY_SIZE));
                        g_pMessageAllocator = reinterpret_cast<ZOffsetAlloc *>(pMemory);
                        ZOffsetAlloc::ZLink *pBuffer = reinterpret_cast<ZOffsetAlloc::ZLink *>(pMemory + sizeof(ZOffsetAlloc));
                        znew_placement<ZOffsetAlloc, int, int, int, ZOffsetAlloc::ZLink *>(pMemory, MESSAGE_MEMORY_START, MESSAGE_MEMORY_SIZE, MESSAGE_MAX_ALLOCS, pBuffer);
                    }
                    bGotAsync = pSS->m_pAsyncCall != 0;
                    lMessageAllocatorCount++;
                    pStateController = pSS->m_pStateController;
                    if (pStateController && pSS->m_pVariables) {
                        bool bMessage = (pSS->m_pVariables->m_lFunctionIndex & LVE_INMESSAGE) != 0;
                        pSS->m_pVariables->m_lFunctionIndex |= LVE_INMESSAGE;
                        if (pStateController->ProcessMessage) {
                            ScriptDeliverMessage(pStateController->ProcessMessage, pSS, Msg, pData);
                        } else {
                            while (pMH) {
                                pSS->m_pMessageHandler = pMH->m_pParentCreator;
                                if (pMH->ProcessMessage) {
                                    ScriptDeliverMessage(pMH->ProcessMessage, pSS, Msg, pData);
                                    break;
                                }
                                pMH = pSS->m_pMessageHandler;
                            }
                        }
                        if (!bMessage) {
                            pSS->m_pVariables->m_lFunctionIndex &= ~LVE_INMESSAGE;
                        }
                    }
                    pSS->m_pMessageHandler = pOrgMH;
                    if (!bWasInMessage) {
                        pSS->m_Flags &= ~SSF_INMESSAGE;
                    }
                    pACS = pSS->m_pAsyncCall;
                    if (!bGotAsync && pACS) {
                        pACS->m_fStoredNextRun = pZSC->m_tNextRun;
                        pZSC->Sleep(0.0f);
                    }
                    lMessageAllocatorCount--;
                }
            }
        }
        if (Msg == m_msgEnterCamera && static_cast<int>(pZSC->m_lPriority) >= 7) {
            pZSC->SetPriority(6);
        }
        pZSC = pZSC->GetNextThread();
        if (pZSC == pFirst) {
            break;
        }
    }
    if (g_pMessageAllocator && !lMessageAllocatorCount) {
        g_pMessageAllocator = 0;
    }
    g_pZSC = 0;
    return 0;
}

// Port copy of 0x001fc3bc: ZScriptC::SchedUpdate (1344 bytes) (src/engine/eventsbase/scriptc.cpp)
void ZScriptC::SchedUpdate()
{
    // Port: OPENBLOOD_SCRIPT_CHECK checks every script when the update ends.
    ScriptCheckScope Check(this, "update");
    // Port: a script that Lua replaced or disabled runs as Lua instead.
    if (PortModScriptUpdate(this)) {
        m_pScheduleEvent->m_tNextRun = 0.0f;
        return;
    }
    ScriptStateInfo *pScriptStateInfo = static_cast<ScriptStateInfo *>(m_pScheduleEvent->m_pStoredStack);
    if (!pScriptStateInfo) {
        DeactivateScheduleUpdate();
        m_lRoutCases &= ~ROUTCASE_Command;
        Remove();
        return;
    }
    s_CurrentRootScriptCRef = GetRef();
    ScriptEngine::SetRunningThread(pScriptStateInfo->m_pRootScriptState);
    ScriptState *pSS = pScriptStateInfo->m_pCurrentScriptState;
    g_lCurrentScriptMaxTime = g_pSysInterface->TimeStampCounter(0, 0);
    bool bRunningAlienAsync = false;
    for (;;) {
        if (!pSS || !pSS->m_pVariables) {
            break;
        }
        float fStoredNextRun = 0.0f;
        const FUNCTIONCONTROLLER *pFC;
        AsyncCall_Struct *pACS;
        float fRes;
        if (pSS->m_Flags & SSF_ALIENCALL) {
            for (ScriptState *pASS = pScriptStateInfo->m_pRootScriptState; pASS; pASS = pASS->m_pAlienCall) {
                if (pASS->m_Flags & SSF_INASYNC) {
                    continue;
                }
                pACS = (pASS->m_Flags & (SSF_DEFER_ASYNC | SSF_BLOCKS_ASYNC)) ? 0 : pASS->m_pAsyncCall;
                if (pACS) {
                    pSS = pASS;
                    bRunningAlienAsync = true;
                    goto RunAsyncCall;
                }
            }
        }
        for (;;) {
            pACS = (pSS->m_Flags & (SSF_DEFER_ASYNC | SSF_BLOCKS_ASYNC)) ? 0 : pSS->m_pAsyncCall;
            if (pACS) {
                break;
            }
            if (!bRunningAlienAsync) {
                break;
            }
            bRunningAlienAsync = false;
            pSS = pScriptStateInfo->m_pCurrentScriptState;
        }
        if (pACS) {
        RunAsyncCall:
            fStoredNextRun = pACS->m_fStoredNextRun;
            pFC = pACS->m_pLVE->m_pFunctionController;
            pSS->m_Flags |= SSF_INASYNC;
        } else {
            if (!(pSS->m_Flags & SSF_MESSAGECUE)) {
                MessageCue *pCue = pSS->m_pMessageCue;
                if (pCue) {
                    if (!(pSS->m_Flags & SSF_NOMESSAGES)) {
                        Command(pCue->msg, pCue + 1);
                    }
                    pSS->m_pMessageCue = pCue->m_pNext;
                    if (pSS->m_pMessageCue) {
                        pSS->m_pMessageCue->m_pLast = pCue->m_pLast;
                    }
                    ScriptCheckFree(pCue, "SchedUpdate (message cue)");
                    ScriptEngine::Free(pCue);
                    int lNumMessages = (pSS->m_Flags & SSF_MESSAGECOUNT) >> SSF_MESSAGECOUNT_SHIFT;
                    lNumMessages--;
                    pSS->m_Flags = (pSS->m_Flags & ~SSF_MESSAGECOUNT) | (lNumMessages << SSF_MESSAGECOUNT_SHIFT);
                    goto Timeout;
                }
            }
            if (!pSS->m_pVariables->m_pFunctionController) {
                ScriptCheckFree(pSS->m_pVariables, "SchedUpdate (run frame)");
                ScriptEngine::Free(pSS->m_pVariables);
                uint32 lSize = pSS->m_pStateController->m_pRun->m_lInputSize;
                lSize = lSize < sizeof(LocalVarEntry) ? sizeof(LocalVarEntry) : lSize;
                pSS->m_pVariables = static_cast<LocalVarEntry *>(ScriptEngine::Alloc(lSize));
                if (!pSS->m_pVariables) {
                    return;
                }
                pSS->m_pVariables->m_pFunctionController = pSS->m_pStateController->m_pRun;
                if (!pSS->m_pVariables->m_pFunctionController) {
                    ZDebugBreak();
                }
                pSS->m_pVariables->m_lFunctionIndex = 0;
                pSS->m_pVariables->m_lExitFunctionIndex = -1;
            }
            pFC = pSS->m_pVariables->m_pFunctionController;
        }
        // Port: the native script's frame is checked against the size its function
        // needs, and the run is traced (OPENBLOOD_TRACE_SCRIPT_RUNS).
        ScriptCheckFrame(pACS ? pACS->m_pLVE : pSS->m_pVariables, pFC->m_lInputSize, g_pMessageAllocator);
        fRes = pFC->m_pEntryPoint(pSS);
        // Port: OPENBLOOD_SCRIPT_CHECK=2 checks every script after every function run.
        if (s_iScriptCheck > 1)
            ScriptCheckAll(this, "run", pFC);
        ScriptTraceRun(fRes);
        pSS->m_Flags &= ~SSF_FORCE_TIMEOUT;
        if (!bRunningAlienAsync && (pSS->m_Flags & SSF_ALIENCALL)) {
            if (pSS->m_pAlienCall) {
                pSS = pSS->m_pAlienCall;
            }
            if (!pSS->m_pVariables->m_pFunctionController) {
                ScriptState *pAlienCall = pSS;
                pSS = pScriptStateInfo->m_pRootScriptState;
                while (pSS->m_pAlienCall != pAlienCall) {
                    pSS = pSS->m_pAlienCall;
                }
                if (pSS == pScriptStateInfo->m_pRootScriptState) {
                    pSS->m_Flags &= ~SSF_ALIENCALL;
                }
                if (pAlienCall->m_Flags & SSF_ALIENASYNC) {
                    pSS->m_Flags &= ~SSF_ALIENASYNC;
                    pACS = pSS->m_pAsyncCall;
                    pAlienCall->m_pVariables->m_pPrevVariables = pACS->m_pLVE;
                    pACS->m_pLVE->m_pNextVariables = pAlienCall->m_pVariables;
                    ScriptCheckFree(pAlienCall, "SchedUpdate (alien call)");
                    ScriptEngine::Free(pAlienCall);
                } else {
                    pAlienCall->m_pVariables->m_pPrevVariables = pSS->m_pVariables;
                    pSS->m_pVariables->m_pNextVariables = pAlienCall->m_pVariables;
                    ScriptCheckFree(pAlienCall, "SchedUpdate (alien call)");
                    ScriptEngine::Free(pAlienCall);
                }
                pSS->m_pAlienCall = 0;
            }
            pScriptStateInfo->m_pCurrentScriptState = pSS;
        }
        if ((pSS->m_Flags & (SSF_DEFER_ASYNC | SSF_INASYNC)) == (SSF_DEFER_ASYNC | SSF_INASYNC)) {
            pSS->m_Flags &= ~SSF_DEFER_ASYNC;
        }
        if ((pSS->m_Flags & (SSF_INASYNC | SSF_BLOCKS_ASYNC)) == (SSF_INASYNC | SSF_BLOCKS_ASYNC)) {
            pSS->m_Flags &= ~SSF_INASYNC;
            goto Timeout;
        }
        if ((pSS->m_Flags & SSF_INASYNC) && !pSS->m_pAsyncCall) {
            pSS->m_Flags &= ~SSF_INASYNC;
            TIMETYPE t = fStoredNextRun;
            if (t > 0) {
                t -= g_pSysInterface->FrameTime;
                if (t.secs < 0) {
                    t = 0;
                }
            }
            if (t.secs == 0) {
                goto Timeout;
            }
            m_pScheduleEvent->m_tNextRun = t;
            goto CheckFlags;
        } else {
            switch (static_cast<int>(fRes)) {
            case SCR_TERMINATE:
                m_pScheduleEvent->m_tNextRun = SCR_TERMINATE;
                TerminateScript();
                return;
            case SCR_YIELD:
                m_pScheduleEvent->m_tNextRun = 0.0f;
                return;
            case SCR_SET_PRIORITY: {
                uint32 lPriority = ScriptEngine::SpecialScriptReturn().m_lPriority;
                lPriority = lPriority < 16 ? lPriority : 15;
                m_pScheduleEvent->SetPriority(lPriority);
                continue;
            }
            case SCR_KEEP_RUNNING:
                continue;
            case SCR_FORK:
                ScriptEngine::SpecialScriptReturn().m_pForkReturnScriptState =
                    ForkState(ScriptEngine::SpecialScriptReturn().m_pForkStateController);
                continue;
            case SCR_CONTINUE:
                goto Timeout;
            default:
                goto Assign;
            }
        }
    Timeout:
        fRes = 0.0f;
        if (g_pSysInterface->TimeStampCounter(0, 0) - g_lCurrentScriptMaxTime < 5000) {
            continue;
        }
    Assign:
        m_pScheduleEvent->m_tNextRun = fRes;
    CheckFlags:
        if (!(pSS->m_Flags & SSF_KEEP_RUNNING_MASK)) {
            return;
        }
    }
    m_pScheduleEvent->m_tNextRun = SCR_TERMINATE;
}

// Port copy of 0x00127ec0: ScriptEngine::RunNoBreak (76 bytes) (src/engine/zstdlib/zscriptc.cpp)
void ScriptEngine::RunNoBreak(ScriptState *pSS)
{
    while (pSS->m_pVariables) {
        if (!pSS->m_pVariables->m_pFunctionController) {
            break;
        }
        float (*pEntryPoint)(ScriptState *) = static_cast<float (*)(ScriptState *)>(
            pSS->m_pVariables->m_pFunctionController->m_pEntryPoint);
        // Port: the run is traced (OPENBLOOD_TRACE_SCRIPT_RUNS).
        ScriptTraceRun(pEntryPoint(pSS));
    }
}
