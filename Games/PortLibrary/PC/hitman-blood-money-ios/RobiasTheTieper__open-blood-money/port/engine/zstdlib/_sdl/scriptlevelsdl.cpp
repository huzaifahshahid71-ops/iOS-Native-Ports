#include "openblood/scriptlevel.h"
#include "engine/zstdlib/_sdl/scriptlevelsdl.h"
#include "engine/zstdlib/_sdl/scriptlibrarysdl.h"
#include "engine/zstdlib/_sdl/scriptcallsdl.h"
#include "engine/mods/_sdl/modhooks.h"
#include "engine/system/_sdl/portstring.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dlfcn.h>
#endif

enum {
    SCRIPT_FUNCTION_COUNT = 27
};

#define SCRIPT_LEVELS(LEVEL) \
    LEVEL(HIDEOUT) \
    LEVEL(M00) \
    LEVEL(M01) \
    LEVEL(M02) \
    LEVEL(M03) \
    LEVEL(M04) \
    LEVEL(M05) \
    LEVEL(M06) \
    LEVEL(M08) \
    LEVEL(M09) \
    LEVEL(M10) \
    LEVEL(M11) \
    LEVEL(M12) \
    LEVEL(M13)

#define SCRIPT_LEVEL_ENTRY(level) extern "C" const ScriptLibraryTables *__obm_##level##_OpenBloodScriptLibrary();

#if defined(_WIN32)
#define SCRIPT_LEVEL_SECTION(level) \
    __attribute__((section(".data$obm_scripts_" #level "_a"))) static char s_aDataStart##level[1] = { 1 }; \
    __attribute__((section(".data$obm_scripts_" #level "_z"))) static char s_aDataEnd##level[1] = { 1 };
#define SCRIPT_LEVEL_IMAGE(level) { #level, __obm_##level##_OpenBloodScriptLibrary, s_aDataStart##level, s_aDataEnd##level },
#elif defined(__APPLE__)
#define SCRIPT_LEVEL_SECTION(level) \
    extern "C" char s_aDataStart##level[] __asm__("section$start$__DATA$__obm_" #level); \
    extern "C" char s_aDataEnd##level[] __asm__("section$end$__DATA$__obm_" #level);
#define SCRIPT_LEVEL_IMAGE(level) { #level, __obm_##level##_OpenBloodScriptLibrary, s_aDataStart##level, s_aDataEnd##level },
#else
#define SCRIPT_LEVEL_SECTION(level) extern "C" char __start_obm_scripts_##level[], __stop_obm_scripts_##level[];
#define SCRIPT_LEVEL_IMAGE(level) \
    { #level, __obm_##level##_OpenBloodScriptLibrary, __start_obm_scripts_##level, __stop_obm_scripts_##level },
#endif

SCRIPT_LEVELS(SCRIPT_LEVEL_ENTRY)
SCRIPT_LEVELS(SCRIPT_LEVEL_SECTION)

struct ScriptLevelImage {
    const char *m_pszName;
    const ScriptLibraryTables *(*m_pTables)();
    char *m_pData;
    char *m_pDataEnd;
};

static const ScriptLevelImage s_aLevels[] = { SCRIPT_LEVELS(SCRIPT_LEVEL_IMAGE) };

enum {
    SCRIPT_LEVEL_COUNT = sizeof(s_aLevels) / sizeof(s_aLevels[0])
};

static char *s_apInitialData[SCRIPT_LEVEL_COUNT];

static void LevelName(const char *pName, char *pszLevel, int lSize)
{
    const char *pszBase = PortBaseName(pName);
    int lLength = 0;
    for (const char *p = pszBase; *p && *p != '.' && *p != ';' && lLength < lSize - 1; p++)
        pszLevel[lLength++] = static_cast<char>(SDL_toupper(*p));
    pszLevel[lLength] = 0;
}

#if defined(_WIN32)
const void *ScriptImageBase(const void *pAddress)
{
    HMODULE hModule = 0;
    if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            static_cast<LPCSTR>(pAddress), &hModule))
        return 0;
    return hModule;
}
#else
const void *ScriptImageBase(const void *pAddress)
{
    Dl_info Info;
    return dladdr(pAddress, &Info) ? Info.dli_fbase : 0;
}
#endif

static int FindLevel(const char *pszLevel)
{
    for (int i = 0; i < SCRIPT_LEVEL_COUNT; i++) {
        if (!SDL_strcmp(s_aLevels[i].m_pszName, pszLevel))
            return i;
    }
    return -1;
}

// The first attach keeps a copy of the level's data as built; every later one
// puts it back. False when there is no memory for the copy: the level must not
// run then, as a later attach could not give it fresh statics.
static bool ResetLevelData(int lLevel)
{
    const ScriptLevelImage &Level = s_aLevels[lLevel];
    const size_t lDataSize = static_cast<size_t>(Level.m_pDataEnd - Level.m_pData);
    if (s_apInitialData[lLevel]) {
        SDL_memcpy(Level.m_pData, s_apInitialData[lLevel], lDataSize);
        return true;
    }
    s_apInitialData[lLevel] = static_cast<char *>(SDL_malloc(lDataSize));
    if (!s_apInitialData[lLevel])
        return false;
    SDL_memcpy(s_apInitialData[lLevel], Level.m_pData, lDataSize);
    return true;
}

bool ScriptLevelAttach(const char *pName, ScriptLevel *pLevel)
{
    char szLevel[32];
    LevelName(pName, szLevel, sizeof(szLevel));
    const int lLevel = FindLevel(szLevel);
    if (lLevel < 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Scripts: %s has no scripts in this build", szLevel);
        return false;
    }
    const ScriptLevelImage &Level = s_aLevels[lLevel];
    const ScriptLibraryTables *pTables = Level.m_pTables();
    if (pTables->lImports != static_cast<unsigned int>(g_lScriptInterfaces) || pTables->lFunctions != SCRIPT_FUNCTION_COUNT) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Scripts: %s was built against other interface tables", szLevel);
        return false;
    }
    const char *pCreators = static_cast<const char *>(pTables->pCreators);
    if (pCreators < Level.m_pData || pCreators >= Level.m_pDataEnd) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Scripts: %s keeps its creators outside its data", szLevel);
        return false;
    }
    if (!ResetLevelData(lLevel)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Scripts: %s: no memory for a copy of its %ld bytes of data", szLevel,
            static_cast<long>(Level.m_pDataEnd - Level.m_pData));
        return false;
    }
    ScriptPatchesApply(szLevel, pTables, Level.m_pData, Level.m_pDataEnd);
    ScriptInstallFunctions(pTables->pFunctions);
    void **ppImports = static_cast<void **>(pTables->pImports);
    for (int i = 0; i < g_lScriptInterfaces; i++)
        ppImports[i] = g_aScriptInterfaces[i].m_pAdapter;
    pLevel->m_pImage = Level.m_pData;
    pLevel->m_lImageSize = static_cast<uint32>(Level.m_pDataEnd - Level.m_pData);
    pLevel->m_ppCreators = reinterpret_cast<_SCRIPTCREATOR **>(const_cast<void *>(pTables->pCreators));
    SDL_Log("Scripts: %s as native code, built into the executable", szLevel);
    return true;
}

void ScriptCheckForget();

void ScriptLevelDetach()
{
    PortModScriptsUnloaded();
    ScriptCheckForget();
    ScriptResetHostHandles();
}
