#include "engine/drawing/old/_sdl/drawtracesdl.h"
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_stdinc.h>
#include "engine/debug/_sdl/tracesdl.h"

enum {
    DRAWTRACE_ROWS = 96,
    DRAWTRACE_NAMES = 4,
    DRAWTRACE_NAME_LENGTH = 48,
    DRAWTRACE_MATERIALS = 16,
    DRAWTRACE_PERIOD = 300,
    DRAWTRACE_FIRST_SEEN = 2048
};

struct SDrawTraceSeenSDL {
    const char *pszReason;
    char szName[DRAWTRACE_NAME_LENGTH];
};

static SDrawTraceSeenSDL s_Seen[DRAWTRACE_FIRST_SEEN];
static uint32 s_lNrSeen;

struct SDrawTraceRowSDL {
    const char *pszReason;
    uint32 lMaterial;
    uint32 lCount;
    uint32 lNrNames;
    char aszNames[DRAWTRACE_NAMES][DRAWTRACE_NAME_LENGTH];
};

static SDrawTraceRowSDL s_Rows[DRAWTRACE_ROWS];
static uint32 s_lNrRows;
static uint32 s_lDrawn[DRAWTRACE_MATERIALS];
static uint32 s_lSeen[DRAWTRACE_MATERIALS];
static const char *s_pszReason;
static uint32 s_lLastFrame;

static int TraceLevel()
{
    return TraceLevelSDL(TRACE_DROPS);
}

bool DrawTraceEnabled()
{
    return TraceLevel() != 0;
}

static void LogFirstSeen(uint32 lMaterial, const char *pszReason, const char *pszGeom)
{
    for (uint32 i = 0; i != s_lNrSeen; i++) {
        if (s_Seen[i].pszReason == pszReason && SDL_strcmp(s_Seen[i].szName, pszGeom) == 0)
            return;
    }
    if (s_lNrSeen == DRAWTRACE_FIRST_SEEN)
        return;
    s_Seen[s_lNrSeen].pszReason = pszReason;
    SDL_strlcpy(s_Seen[s_lNrSeen++].szName, pszGeom, DRAWTRACE_NAME_LENGTH);
    SDL_Log("drop: material %u: %s: %s", lMaterial, pszReason, pszGeom);
}

void DrawTraceReason(const char *pszReason)
{
    if (!s_pszReason)
        s_pszReason = pszReason;
}

static SDrawTraceRowSDL *FindRow(uint32 lMaterial, const char *pszReason)
{
    for (uint32 i = 0; i != s_lNrRows; i++) {
        if (s_Rows[i].lMaterial == lMaterial && SDL_strcmp(s_Rows[i].pszReason, pszReason) == 0)
            return &s_Rows[i];
    }
    if (s_lNrRows == DRAWTRACE_ROWS)
        return 0;
    SDrawTraceRowSDL *pRow = &s_Rows[s_lNrRows++];
    SDL_zerop(pRow);
    pRow->lMaterial = lMaterial;
    pRow->pszReason = pszReason;
    return pRow;
}

static void AddName(SDrawTraceRowSDL *pRow, const char *pszGeom)
{
    for (uint32 i = 0; i != pRow->lNrNames; i++) {
        if (SDL_strcmp(pRow->aszNames[i], pszGeom) == 0)
            return;
    }
    if (pRow->lNrNames != DRAWTRACE_NAMES)
        SDL_strlcpy(pRow->aszNames[pRow->lNrNames++], pszGeom, DRAWTRACE_NAME_LENGTH);
}

void DrawTraceEntry(uint32 lMaterial, const char *pszGeom, bool bDrawn)
{
    const char *pszReason = s_pszReason ? s_pszReason : "no draw call";
    s_pszReason = 0;
    lMaterial &= DRAWTRACE_MATERIALS - 1;
    s_lSeen[lMaterial]++;
    if (bDrawn) {
        s_lDrawn[lMaterial]++;
        return;
    }
    if (TraceLevel() > 1)
        LogFirstSeen(lMaterial, pszReason, pszGeom ? pszGeom : "?");
    SDrawTraceRowSDL *pRow = FindRow(lMaterial, pszReason);
    if (!pRow)
        return;
    pRow->lCount++;
    AddName(pRow, pszGeom ? pszGeom : "?");
}

void DrawTraceFrame(uint32 lFrame)
{
    if (lFrame == s_lLastFrame || lFrame % DRAWTRACE_PERIOD)
        return;
    s_lLastFrame = lFrame;
    for (uint32 m = 0; m != DRAWTRACE_MATERIALS; m++) {
        if (s_lSeen[m])
            SDL_Log("drops %u: material %u: %u entries, %u drawn", lFrame, m, s_lSeen[m], s_lDrawn[m]);
    }
    for (uint32 i = 0; i != s_lNrRows; i++) {
        const SDrawTraceRowSDL *pRow = &s_Rows[i];
        SDL_Log("drops %u: material %u: %u x %s (%s%s%s%s%s%s%s)", lFrame, pRow->lMaterial, pRow->lCount, pRow->pszReason, pRow->aszNames[0],
            pRow->lNrNames > 1 ? ", " : "", pRow->lNrNames > 1 ? pRow->aszNames[1] : "", pRow->lNrNames > 2 ? ", " : "",
            pRow->lNrNames > 2 ? pRow->aszNames[2] : "", pRow->lNrNames > 3 ? ", " : "", pRow->lNrNames > 3 ? pRow->aszNames[3] : "");
    }
    SDL_zero(s_Rows);
    s_lNrRows = 0;
    SDL_zero(s_lDrawn);
    SDL_zero(s_lSeen);
}
