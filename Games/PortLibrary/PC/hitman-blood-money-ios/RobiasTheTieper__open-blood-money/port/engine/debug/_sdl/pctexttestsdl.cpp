// Test hook for the PC text (pc_text; docs/development/port/pc-assets.md#text-and-languages):
// OPENBLOOD_PCTEXT_TEST=news ends the mission 300 frames after 47 is in play, as the
// PC cheat menu's Complete level does (every open objective completed, then
// ZHM3LevelControl::MissionCompleted2), and loads the level's newspaper scene
// (<level>/<level>_news) in place of the statistics screens, so a scripted run
// reaches the newspaper without input. Before
// that it adds the counters OPENBLOOD_PCTEXT_STATS names to the mission's
// statistics ("Witnesses=2,CleanKills=1,InnocentsKilled=1"), which choose the
// article's sentences: one clean kill of an innocent shows the murder template's
// "The victim was", witnesses show Sentences/160, and any kill in M05 shows
// Target1NameShort/4. Without the variable nothing here runs.
#include "engine/debug/_sdl/pctexttestsdl.h"
#include "engine/debug/_sdl/debuggame.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include <SDL3/SDL.h>

enum {
    PCTEXT_TEST_FRAME = 300,
    PCTEXT_OBJECTIVE_FIRST = 1,
    PCTEXT_OBJECTIVE_LAST = 8
};

static uint32 *StatNamed(sStatStruct &Stats, const char *pszName, size_t lLength)
{
    const struct {
        const char *pszName;
        uint32 *plValue;
    } aStats[] = {
        { "Witnesses", &Stats.lWitnesses },
        { "CleanKills", &Stats.lCleanKills },
        { "AccidentKills", &Stats.lAccidentKills },
        { "InnocentsKilled", &Stats.lInnocentsKilled },
        { "EnemiesKilled", &Stats.lEnemiesKilled },
        { "PoliceMenKilled", &Stats.lPoliceMenKilled },
        { "BodiesHidden", &Stats.lBodiesHidden },
        { "BodiesFound", &Stats.lBodiesFound },
    };
    for (size_t i = 0; i < SDL_arraysize(aStats); i++) {
        if (SDL_strlen(aStats[i].pszName) == lLength && SDL_strncasecmp(aStats[i].pszName, pszName, lLength) == 0)
            return aStats[i].plValue;
    }
    return 0;
}

static void AddStats(sStatStruct &Stats, const char *pszList)
{
    const char *p = pszList;
    while (p && *p) {
        const char *pEqual = SDL_strchr(p, '=');
        const char *pEnd = SDL_strchr(p, ',');
        if (!pEnd)
            pEnd = p + SDL_strlen(p);
        if (pEqual && pEqual < pEnd) {
            uint32 *plValue = StatNamed(Stats, p, static_cast<size_t>(pEqual - p));
            if (plValue) {
                *plValue += static_cast<uint32>(SDL_atoi(pEqual + 1));
                SDL_Log("pctext test: %.*s += %d", static_cast<int>(pEqual - p), p, SDL_atoi(pEqual + 1));
            } else {
                SDL_Log("pctext test: no counter %.*s", static_cast<int>(pEqual - p), p);
            }
        }
        p = *pEnd ? pEnd + 1 : pEnd;
    }
}

void PcTextTestFrame()
{
    static const char *s_pszScenario;
    static uint32 s_lFrames;
    if (!s_pszScenario) {
        s_pszScenario = SDL_getenv("OPENBLOOD_PCTEXT_TEST");
        if (!s_pszScenario)
            s_pszScenario = "";
    }
    if (SDL_strcmp(s_pszScenario, "news") != 0)
        return;
    ZHM3GameData *pData = DebugGameData();
    ZHitman3 *pHitman = pData ? pData->GetHitman() : 0;
    ZHM3LevelControl *pLevel = pData ? pData->GetLevelControl() : 0;
    if (!pHitman || !pLevel || !pHitman->m_bActive) {
        s_lFrames = 0;
        return;
    }
    if (++s_lFrames != PCTEXT_TEST_FRAME)
        return;
    char szNews[64];
    const char *pszLevel = pData->GetLevelLinking()->GetCurrentLevelName();
    SDL_snprintf(szNews, sizeof(szNews), "%s/%s_news", pszLevel, pszLevel);
    SDL_Log("pctext test: completing %s, then %s", pszLevel, szNews);
    AddStats(ZHM3LevelControl::m_stats, SDL_getenv("OPENBLOOD_PCTEXT_STATS"));
    for (int32 i = PCTEXT_OBJECTIVE_FIRST; i <= PCTEXT_OBJECTIVE_LAST; i++) {
        if (pLevel->ObjectiveExists(i, false) && !pLevel->IsObjectiveCompleted(i))
            pLevel->CompleteObjective(i, true);
    }
    pLevel->MissionCompleted2();
    // The newspaper reads the statistics MissionCompleted2 stored
    // (ZLevelLinking::SetLastCompletedLevelStats); the scene named last wins.
    g_pEngineData->LoadScene(szNews);
}
