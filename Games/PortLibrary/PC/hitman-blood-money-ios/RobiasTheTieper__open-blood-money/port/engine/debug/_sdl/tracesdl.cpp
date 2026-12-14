#include "engine/debug/_sdl/tracesdl.h"
#include <SDL3/SDL.h>

static const char *const s_apszTraceNames[TRACE_COUNT] = {
    "OPENBLOOD_TRACE_SCRIPT_CALLS",
    "OPENBLOOD_TRACE_SCRIPT_RUNS",
    "OPENBLOOD_TRACE_SCRIPT_PATCHES",
    "OPENBLOOD_TRACE_MODERN",
    "OPENBLOOD_TRACE_INSTINCT",
    "OPENBLOOD_TRACE_PCMOUSE",
    "OPENBLOOD_TRACE_FRAMERATE",
    "OPENBLOOD_TRACE_MIRRORS",
    "OPENBLOOD_TRACE_DROPS",
    "OPENBLOOD_TRACE_FOG",
    "OPENBLOOD_TRACE_STATIC_SHADOW_MESHES",
    "OPENBLOOD_TRACE_WEATHER",
    "OPENBLOOD_TRACE_SLOW_PRESENT",
    "OPENBLOOD_TRACE_PCMATERIAL",
    "OPENBLOOD_TRACE_DRAW",
    "OPENBLOOD_TRACE_VIEWS",
    "OPENBLOOD_TRACE_DRAWLIST",
    "OPENBLOOD_TRACE_PIPELINES",
    "OPENBLOOD_TRACE_WATER",
    "OPENBLOOD_TRACE_POSTFILTER",
    "OPENBLOOD_TRACE_INPUT_SCRIPT",
    "OPENBLOOD_TRACE_GUIDE_MODELS"
};

static bool s_abTraceRead[TRACE_COUNT];
static int32 s_alTraceLevels[TRACE_COUNT];

static int32 ParseTraceLevel(const char *pszValue)
{
    if (!pszValue || !pszValue[0] || SDL_strcasecmp(pszValue, "off") == 0 || SDL_strcasecmp(pszValue, "false") == 0)
        return 0;
    const int32 lLevel = SDL_atoi(pszValue);
    if (lLevel)
        return lLevel;
    return pszValue[0] == '0' ? 0 : 1;
}

int32 TraceLevelSDL(ETraceSDL eTrace)
{
    if (!s_abTraceRead[eTrace]) {
        s_alTraceLevels[eTrace] = ParseTraceLevel(SDL_getenv(s_apszTraceNames[eTrace]));
        s_abTraceRead[eTrace] = true;
    }
    return s_alTraceLevels[eTrace];
}

const char *TraceEnvNameSDL(int32 lTrace)
{
    return lTrace >= 0 && lTrace < TRACE_COUNT ? s_apszTraceNames[lTrace] : 0;
}

int32 TraceFindSDL(const char *pszName)
{
    const size_t lPrefix = SDL_strlen("OPENBLOOD_TRACE_");
    for (int32 i = 0; i < TRACE_COUNT; i++) {
        if (SDL_strcasecmp(pszName, s_apszTraceNames[i]) == 0 || SDL_strcasecmp(pszName, s_apszTraceNames[i] + lPrefix) == 0)
            return i;
    }
    return -1;
}

void TraceSetSDL(int32 lTrace, const char *pszValue)
{
    if (lTrace < 0 || lTrace >= TRACE_COUNT)
        return;
    if (ParseTraceLevel(pszValue))
        SDL_SetEnvironmentVariable(SDL_GetEnvironment(), s_apszTraceNames[lTrace], pszValue, true);
    else
        SDL_UnsetEnvironmentVariable(SDL_GetEnvironment(), s_apszTraceNames[lTrace]);
    s_abTraceRead[lTrace] = false;
}
