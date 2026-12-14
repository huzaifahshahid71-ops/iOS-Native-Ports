// Applies the script patches a level carries (scriptpatchsdl.h) when it attaches.
#include "engine/zstdlib/_sdl/scriptpatchsdl.h"
#include "engine/zstdlib/_sdl/scriptlibrarysdl.h"
#include "engine/zstdlib/_sdl/scriptlevelsdl.h"
#include "engine/eventsbase/scriptc.h"
#include "engine/system/_sdl/settingssdl.h"
#include <SDL3/SDL.h>
#include <stdarg.h>
#include <stdio.h>
#include "engine/debug/_sdl/tracesdl.h"

extern "C" void ScriptPatchNote(const void *pScriptState, const char *pszFormat, ...)
{
    if (!TraceLevelSDL(TRACE_SCRIPT_PATCHES))
        return;
    const ScriptState *pSS = static_cast<const ScriptState *>(pScriptState);
    char szText[256];
    va_list Arguments;
    va_start(Arguments, pszFormat);
    vsnprintf(szText, sizeof(szText), pszFormat, Arguments);
    va_end(Arguments);
    SDL_Log("Scripts: patch in %s (%x): %s", pSS && pSS->m_pCreator ? pSS->m_pCreator->m_pName : "?",
        pSS ? static_cast<unsigned int>(pSS->m_rThis) : 0, szText);
}

// The patch sets the settings turn on: the PC version's (pc_scripts).
unsigned int ScriptPatchSets()
{
    return Settings().bPcScripts ? SCRIPT_PATCH_SET_PC : 0;
}

static const char *ScriptPatchSetKey(unsigned int lSet)
{
    return lSet == SCRIPT_PATCH_SET_PC ? "pc_scripts" : "?";
}

static void **PatchSlot(const ScriptPatch &Patch)
{
    void *pTarget = const_cast<void *>(Patch.m_pTarget);
    switch (Patch.m_lKind) {
    case SCRIPT_PATCH_MESSAGES:
        return reinterpret_cast<void **>(&static_cast<SCRIPTCREATOR *>(pTarget)->ProcessMessage);
    case SCRIPT_PATCH_FUNCTION_SLOT: {
        const STATECONTROLLER *pRoot = static_cast<SCRIPTCREATOR *>(pTarget)->m_pStateController;
        if (!pRoot || !pRoot->m_pFunctionsVirtualTable)
            return 0;
        return reinterpret_cast<void **>(const_cast<void *>(pRoot->m_pFunctionsVirtualTable)) + Patch.m_lSlot;
    }
    case SCRIPT_PATCH_ENTRY_POINT:
        return reinterpret_cast<void **>(&static_cast<FUNCTIONCONTROLLER *>(pTarget)->m_pEntryPoint);
    }
    return 0;
}

static bool InLevel(const void *pAddress, const char *pData, const char *pDataEnd)
{
    const char *p = static_cast<const char *>(pAddress);
    return p >= pData && p < pDataEnd;
}

void ScriptPatchesApply(const char *pszLevel, const ScriptLibraryTables *pTables, char *pData, char *pDataEnd)
{
    const unsigned int lSets = ScriptPatchSets();
    for (unsigned int i = 0; i != pTables->lPatches; i++) {
        const ScriptPatch &Patch = pTables->pPatches[i];
        if (!(Patch.m_lSet & lSets) || (Patch.m_pszLevel && SDL_strcmp(Patch.m_pszLevel, pszLevel)))
            continue;
        // The target and the table the slot is in are script data, which the level's
        // restore puts back to the PS2 pointers on every attach.
        void **ppSlot = InLevel(Patch.m_pTarget, pData, pDataEnd) ? PatchSlot(Patch) : 0;
        if (!ppSlot || !InLevel(ppSlot, pData, pDataEnd)) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Scripts: %s: the patch %s names nothing in the level's script data", pszLevel,
                Patch.m_pszWhat);
            continue;
        }
        if (Patch.m_pExpected && *ppSlot != Patch.m_pExpected) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Scripts: %s: the patch %s finds another function than the PS2's", pszLevel,
                Patch.m_pszWhat);
            continue;
        }
        if (Patch.m_ppOriginal)
            *Patch.m_ppOriginal = *ppSlot;
        *ppSlot = const_cast<void *>(Patch.m_pReplacement);
        SDL_Log("Scripts: %s: %s patch: %s", pszLevel, ScriptPatchSetKey(Patch.m_lSet), Patch.m_pszWhat);
    }
}
