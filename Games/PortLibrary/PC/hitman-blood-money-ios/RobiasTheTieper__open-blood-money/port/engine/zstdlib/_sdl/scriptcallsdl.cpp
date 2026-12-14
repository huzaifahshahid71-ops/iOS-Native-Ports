#include "engine/zstdlib/_sdl/scriptcallsdl.h"
#include "openblood/scriptlevel.h"
#include "engine/eventsbase/scriptc.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#include "engine/zstdlib/_sdl/scriptlevelsdl.h"
#include "engine/debug/_sdl/tracesdl.h"

ScriptCallHook g_pScriptCallHook = 0;
// OPENBLOOD_SCRIPT_CHECK=3 (eventsbase/_sdl/scriptcoverridesdl.cpp): a check of
// every script after each interface call and before each script service.
void (*g_pScriptCheckHook)(const char *pszWhat) = 0;
uint64 g_ScriptCallCount = 0;

bool ScriptTracingCalls()
{
    return TraceLevelSDL(TRACE_SCRIPT_CALLS) != 0;
}

// An address's offset in the image that holds it, or 0.
static uintptr ImageOffset(const void *pAddress)
{
    const void *pBase = pAddress ? ScriptImageBase(pAddress) : 0;
    return pBase ? reinterpret_cast<uintptr>(pAddress) - reinterpret_cast<uintptr>(pBase) : 0;
}

static void DumpRunningVariables()
{
    static long s_lCall = 0;
    static long s_lDumpAt = -2;
    if (s_lDumpAt == -2) {
        const char *pszAt = SDL_getenv("OPENBLOOD_DUMP_SCRIPT_VARS_AT");
        s_lDumpAt = pszAt ? SDL_strtol(pszAt, 0, 10) : -1;
    }
    if (s_lCall++ != s_lDumpAt)
        return;
    uint32 lSize = 0;
    const uint32 *pWords = static_cast<const uint32 *>(ScriptRunningVariables(&lSize));
    for (uint32 i = 0; pWords && i < lSize / 4; i++)
        SDL_Log("script vars %x +%04x %08x", ScriptRunningObject(), i * 4, pWords[i]);
}

static void TraceCall(const ScriptInterface *pInterface, const ScriptCall *pCall)
{
    DumpRunningVariables();
    char szArguments[512];
    int lUsed = 0;
    int lInteger = 0;
    int lFloat = 0;
    szArguments[0] = 0;
    for (int i = 0; i < pInterface->m_lParameters && lUsed < static_cast<int>(sizeof(szArguments)) - 32; i++) {
        uint8 lType = pInterface->m_pTypes[i];
        if (lType == SCRIPT_TYPE_FLOAT)
            lUsed += SDL_snprintf(szArguments + lUsed, sizeof(szArguments) - lUsed, " %g",
                lFloat < SCRIPT_CALL_FLOATS ? pCall->m_aFloats[lFloat++] : 0.0f);
        else if (lType == SCRIPT_TYPE_POINTER)
            lUsed += SDL_snprintf(szArguments + lUsed, sizeof(szArguments) - lUsed, " p"), lInteger++;
        else
            lUsed += SDL_snprintf(szArguments + lUsed, sizeof(szArguments) - lUsed, " %x",
                static_cast<uint32>(pCall->m_aIntegers[lInteger++]));
    }
    SDL_Log("script call %x %s%s %s", ScriptRunningObject(), pInterface->m_pszName, szArguments, ScriptRunningName());
}

void ScriptDispatch(const ScriptInterface *pInterface, ScriptCall *pCall)
{
    g_ScriptCallCount++;
    if (ScriptTracingCalls())
        TraceCall(pInterface, pCall);
    if (g_pScriptCallHook && g_pScriptCallHook(pInterface, pCall))
        return;
    pInterface->m_pCall(pCall);
    if (g_pScriptCheckHook)
        g_pScriptCheckHook(pInterface->m_pszName);
}

const ScriptInterface *ScriptFindInterface(const char *pszName)
{
    if (!pszName || !pszName[0])
        return 0;
    for (int i = 0; i < g_lScriptInterfaces; i++) {
        if (SDL_strcasecmp(g_aScriptInterfaces[i].m_pszName, pszName) == 0)
            return &g_aScriptInterfaces[i];
    }
    return 0;
}

void ScriptTraceService(const char *pszName, uint32 lFirst, uint32 lSecond)
{
    if (g_pScriptCheckHook)
        g_pScriptCheckHook(pszName);
    if (ScriptTracingCalls())
        SDL_Log("script sf %x %s %x %x", ScriptRunningObject(), pszName, lFirst, lSecond);
}

static bool TracingRuns()
{
    return TraceLevelSDL(TRACE_SCRIPT_RUNS) != 0;
}

void ScriptTraceRun(float fResult)
{
    if (!TracingRuns())
        return;
    uint32 lBits;
    memcpy(&lBits, &fResult, sizeof(lBits));
    SDL_Log("script ran %x f %08x", ScriptRunningObject(), lBits);
}

void ScriptTraceRun()
{
    if (TracingRuns())
        SDL_Log("script ran %x v 00000000", ScriptRunningObject());
}

void ScriptTraceMessage(ZMSG msg)
{
    if (TracingRuns())
        SDL_Log("script ran %x m %08x", ScriptRunningObject(), msg);
}

void ScriptCheckImports(const char *pszScript, intptr lRead, intptr lSize)
{
    if (lRead != lSize)
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Scripts: %s read %d bytes of its %d bytes of properties", pszScript,
            static_cast<int>(lRead), static_cast<int>(lSize));
}

void ScriptCheckFrame(const void *pFrame, uint32 lInputSize, const void *pMessageMemory)
{
    const char *pBytes = static_cast<const char *>(pFrame);
    const char *pMessage = static_cast<const char *>(pMessageMemory);
    if (!pFrame || (pMessage && pBytes >= pMessage && pBytes < pMessage + 0x1000))
        return;
    const LocalVarEntry *pEntry = static_cast<const LocalVarEntry *>(pFrame);
    if (pEntry->m_pFunctionController && !ScriptEngine::IsScriptCode(pEntry->m_pFunctionController) &&
        pEntry->m_pFunctionController != g_pForkStateFree) {
        uintptr lCaller = 0;
        const LocalVarEntry *pPrev = pEntry->m_pPrevVariables;
        if (pPrev && ScriptEngine::IsScriptCode(pPrev->m_pFunctionController))
            lCaller = ImageOffset(reinterpret_cast<void *>(pPrev->m_pFunctionController->m_pEntryPoint));
        // The first twelve words of the frame, or as many as its block holds: a
        // frame can be smaller than that, and the words after it are the next
        // block's.
        const uint32 lBlockSize = ScriptEngine::AllocSize(const_cast<void *>(pFrame));
        const uint32 *pWords = reinterpret_cast<const uint32 *>(pFrame);
        char szWords[12 * 9 + 1];
        int lUsed = 0;
        szWords[0] = 0;
        for (uint32 i = 0; i != 12 && (i + 1) * sizeof(uint32) <= lBlockSize; i++)
            lUsed += SDL_snprintf(szWords + lUsed, sizeof(szWords) - lUsed, " %08x", pWords[i]);
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Scripts: frame %p of %u bytes holds controller %p (caller +0x%lx, script %s):%s",
            pFrame, lBlockSize, pEntry->m_pFunctionController, static_cast<unsigned long>(lCaller), ScriptRunningName(),
            szWords);
        return;
    }
    uint32 lSize = ScriptEngine::AllocSize(const_cast<void *>(pFrame));
    if (lSize >= lInputSize)
        return;
    static const void *s_apReported[256];
    static int s_lReported;
    const void *pController = static_cast<const LocalVarEntry *>(pFrame)->m_pFunctionController;
    for (int i = 0; i < s_lReported; i++) {
        if (s_apReported[i] == pController)
            return;
    }
    if (s_lReported < 256)
        s_apReported[s_lReported++] = pController;
    const FUNCTIONCONTROLLER *pFC = static_cast<const FUNCTIONCONTROLLER *>(pController);
    uintptr lEntry = 0;
    if (pFC)
        lEntry = ImageOffset(reinterpret_cast<void *>(pFC->m_pEntryPoint));
    uintptr lCaller = 0;
    const LocalVarEntry *pPrev = static_cast<const LocalVarEntry *>(pFrame)->m_pPrevVariables;
    // As above: the caller's controller may be the fork marker or damaged.
    if (pPrev && ScriptEngine::IsScriptCode(pPrev->m_pFunctionController))
        lCaller = ImageOffset(reinterpret_cast<void *>(pPrev->m_pFunctionController->m_pEntryPoint));
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
        "Scripts: function at +0x%lx runs in a %u-byte frame but needs %u (caller +0x%lx, script %s)",
        static_cast<unsigned long>(lEntry), lSize, lInputSize, static_cast<unsigned long>(lCaller), ScriptRunningName());
}
