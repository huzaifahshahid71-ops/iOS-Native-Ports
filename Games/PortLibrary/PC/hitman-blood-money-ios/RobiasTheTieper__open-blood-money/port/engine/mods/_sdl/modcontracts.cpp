#include "engine/mods/_sdl/modcontracts.h"
#include "engine/mods/_sdl/modjson.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/system/_sdl/userfiles.h"
#include <SDL3/SDL.h>

namespace {

SModContract s_aContracts[MOD_CONTRACT_MAX];
int32 s_lContractCount = 0;
char s_szActiveContractId[64];
bool s_bSeeded = false;

void ContractsDir(char *pszOut, size_t lSize)
{
    char szPath[USER_FILE_MAX_PATH];
    UserExternalPath("contracts", szPath);
    SDL_strlcpy(pszOut, szPath, lSize);
    SDL_CreateDirectory(pszOut);
}

bool ContractPath(const char *pszDir, const char *pszId, char *pszOut, size_t lSize)
{
    if (!ModIdIsValid(pszId))
        return false;
    const int lWritten = SDL_snprintf(pszOut, lSize, "%s/%s.json", pszDir, pszId);
    return lWritten > 0 && static_cast<size_t>(lWritten) < lSize;
}

bool SetString(SModJson *pObject, const char *pszKey, const char *pszValue)
{
    SModJson *pValue = ModJsonNewString(pszValue);
    if (!pValue)
        return false;
    if (!ModJsonObjectSet(pObject, pszKey, pValue)) {
        ModJsonFree(pValue);
        return false;
    }
    return true;
}

// Writes the contract file without rescanning the folder. The serializer
// escapes every field and sizes its own buffer, so nothing is truncated.
bool WriteContractFile(const SModContract &C)
{
    char szDir[USER_FILE_MAX_PATH], szPath[USER_FILE_MAX_PATH];
    ContractsDir(szDir, sizeof(szDir));
    if (!ContractPath(szDir, C.szId, szPath, sizeof(szPath)))
        return false;
    SModJson *pRoot = ModJsonNewObject();
    if (!pRoot)
        return false;
    bool bOk = SetString(pRoot, "id", C.szId) && SetString(pRoot, "title", C.szTitle) &&
        SetString(pRoot, "author", C.szAuthor) && SetString(pRoot, "scene", C.szScene) &&
        SetString(pRoot, "briefing", C.szBriefing) && SetString(pRoot, "kill_method", C.szKillMethod) &&
        SetString(pRoot, "disguise", C.szDisguise);
    if (bOk) {
        // ModJsonObjectSet takes the value only when it succeeds.
        SModJson *pSuit = ModJsonNewBool(C.bSuitOnly);
        bOk = pSuit && ModJsonObjectSet(pRoot, "suit_only", pSuit);
        if (!bOk)
            ModJsonFree(pSuit);
    }
    SModJson *pTargets = bOk ? ModJsonNewArray() : 0;
    bOk = pTargets != 0;
    for (int32 i = 0; bOk && i < C.lTargetCount && i < MOD_CONTRACT_MAX_TARGETS; i++) {
        SModJson *pTarget = ModJsonNewString(C.aszTargets[i]);
        bOk = pTarget && ModJsonArrayPush(pTargets, pTarget);
        if (!bOk)
            ModJsonFree(pTarget);
    }
    if (bOk) {
        bOk = ModJsonObjectSet(pRoot, "targets", pTargets);
        if (!bOk)
            ModJsonFree(pTargets);
    } else {
        ModJsonFree(pTargets);
    }
    char *pszJson = bOk ? ModJsonSerialize(pRoot, true) : 0;
    ModJsonFree(pRoot);
    if (!pszJson)
        return false;
    bOk = SDL_SaveFile(szPath, pszJson, SDL_strlen(pszJson));
    SDL_free(pszJson);
    return bOk;
}

void SeedContract(const char *pszId, const char *pszTitle, const char *pszScene, const char *pszBriefing,
    const char *pszKillMethod, bool bSuitOnly, const char *pszTarget0, const char *pszTarget1)
{
    SModContract C;
    SDL_zero(C);
    SDL_strlcpy(C.szId, pszId, sizeof(C.szId));
    SDL_strlcpy(C.szTitle, pszTitle, sizeof(C.szTitle));
    SDL_strlcpy(C.szAuthor, "ICA Contracts", sizeof(C.szAuthor));
    SDL_strlcpy(C.szScene, pszScene, sizeof(C.szScene));
    SDL_strlcpy(C.szBriefing, pszBriefing, sizeof(C.szBriefing));
    SDL_strlcpy(C.szKillMethod, pszKillMethod, sizeof(C.szKillMethod));
    SDL_strlcpy(C.szDisguise, bSuitOnly ? "Suit Only" : "Any Disguise", sizeof(C.szDisguise));
    C.bSuitOnly = bSuitOnly;
    SDL_strlcpy(C.aszTargets[C.lTargetCount++], pszTarget0, sizeof(C.aszTargets[0]));
    if (pszTarget1)
        SDL_strlcpy(C.aszTargets[C.lTargetCount++], pszTarget1, sizeof(C.aszTargets[0]));
    WriteContractFile(C);
}

void SeedStarterContractsIfEmpty(const char *pszDir)
{
    if (s_bSeeded)
        return;
    s_bSeeded = true;
    int lExisting = 0;
    char **ppList = SDL_GlobDirectory(pszDir, "*.json", 0, &lExisting);
    if (ppList)
        SDL_free(ppList);
    if (lExisting > 0)
        return;
    SeedContract("suburban_phantom", "The Suburban Phantom", "M05/M05_Main",
        "Eliminate the neighborhood jogger and the catering clown during Vinnie's party. Leave no witnesses.",
        "Any Method", true, "Jogger", "Clown");
    SeedContract("mardi_gras_mirage", "Mardi Gras Mirage", "M06/M06_Main",
        "A rogue informant is hiding among the Mardi Gras bartenders. Locate and neutralize the target quietly.",
        "Silenced Pistol", false, "Bartender", 0);
    SeedContract("curtains_understudy", "Curtains Down: Understudy", "M01/M01_Main",
        "The opera's backstage coat-check attendant knows too much about the replica pistol swap. Silence him cleanly.",
        "Fiber Wire", true, "Guard", 0);
}

bool LoadContractFile(const char *pszPath, SModContract *pOut)
{
    SModJson *pRoot = ModJsonLoadFile(pszPath, MOD_JSON_MAX_FILE_SIZE);
    if (!pRoot || pRoot->eType != MOD_JSON_OBJECT) {
        ModJsonFree(pRoot);
        return false;
    }
    SDL_zero(*pOut);
    SDL_strlcpy(pOut->szId, ModJsonString(pRoot, "id", ""), sizeof(pOut->szId));
    SDL_strlcpy(pOut->szTitle, ModJsonString(pRoot, "title", "Untitled Contract"), sizeof(pOut->szTitle));
    SDL_strlcpy(pOut->szAuthor, ModJsonString(pRoot, "author", "Agent 47"), sizeof(pOut->szAuthor));
    SDL_strlcpy(pOut->szScene, ModJsonString(pRoot, "scene", "M05/M05_Main"), sizeof(pOut->szScene));
    SDL_strlcpy(pOut->szBriefing, ModJsonString(pRoot, "briefing", ""), sizeof(pOut->szBriefing));
    SDL_strlcpy(pOut->szKillMethod, ModJsonString(pRoot, "kill_method", "Any Method"), sizeof(pOut->szKillMethod));
    SDL_strlcpy(pOut->szDisguise, ModJsonString(pRoot, "disguise", "Any Disguise"), sizeof(pOut->szDisguise));
    pOut->bSuitOnly = ModJsonBool(pRoot, "suit_only", false);
    const SModJson *pTargets = ModJsonGet(pRoot, "targets");
    if (pTargets && pTargets->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pTargets->lCount && pOut->lTargetCount < MOD_CONTRACT_MAX_TARGETS; i++) {
            const SModJson *pItem = pTargets->ppItems[i];
            if (pItem && pItem->eType == MOD_JSON_STRING && pItem->pszValue && pItem->pszValue[0]) {
                SDL_strlcpy(pOut->aszTargets[pOut->lTargetCount++], pItem->pszValue, sizeof(pOut->aszTargets[0]));
            }
        }
    }
    ModJsonFree(pRoot);
    // The id names the file Delete removes, so a contract with an unusable
    // one is skipped.
    if (!ModIdIsValid(pOut->szId)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "contracts: %s has an invalid id, skipped", pszPath);
        return false;
    }
    return true;
}

} // namespace

void ModContractsRefresh()
{
    char szDir[USER_FILE_MAX_PATH];
    ContractsDir(szDir, sizeof(szDir));
    SeedStarterContractsIfEmpty(szDir);

    s_lContractCount = 0;
    int lCount = 0;
    char **ppFiles = SDL_GlobDirectory(szDir, "*.json", 0, &lCount);
    if (!ppFiles)
        return;
    for (int i = 0; i < lCount && s_lContractCount < MOD_CONTRACT_MAX; i++) {
        char szFull[USER_FILE_MAX_PATH];
        const int lWritten = SDL_snprintf(szFull, sizeof(szFull), "%s/%s", szDir, ppFiles[i]);
        if (lWritten <= 0 || static_cast<size_t>(lWritten) >= sizeof(szFull))
            continue;
        SModContract C;
        if (LoadContractFile(szFull, &C) && !ModContractsFind(C.szId))
            s_aContracts[s_lContractCount++] = C;
    }
    SDL_free(ppFiles);
}

int32 ModContractsCount()
{
    if (s_lContractCount == 0 && !s_bSeeded)
        ModContractsRefresh();
    return s_lContractCount;
}

const SModContract *ModContractsGet(int32 lIndex)
{
    if (lIndex < 0 || lIndex >= s_lContractCount)
        return 0;
    return &s_aContracts[lIndex];
}

const SModContract *ModContractsFind(const char *pszId)
{
    if (!ModIdIsValid(pszId))
        return 0;
    if (s_lContractCount == 0 && !s_bSeeded)
        ModContractsRefresh();
    for (int32 i = 0; i < s_lContractCount; i++) {
        if (SDL_strcasecmp(s_aContracts[i].szId, pszId) == 0)
            return &s_aContracts[i];
    }
    return 0;
}

bool ModContractsMakeId(const char *pszTitle, char *pszOut, size_t lSize)
{
    if (!pszOut || lSize < 16)
        return false;
    char szBase[MOD_ID_MAX_LENGTH + 1];
    size_t lLen = 0;
    bool bGap = false;
    // Room for a "_99" style suffix within MOD_ID_MAX_LENGTH.
    const size_t lBaseMax = MOD_ID_MAX_LENGTH - 4;
    for (const char *p = pszTitle ? pszTitle : ""; *p && lLen < lBaseMax; p++) {
        char c = *p;
        if (c >= 'A' && c <= 'Z')
            c = static_cast<char>(c - 'A' + 'a');
        if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            if (bGap && lLen)
                szBase[lLen++] = '_';
            if (lLen < lBaseMax)
                szBase[lLen++] = c;
            bGap = false;
        } else {
            bGap = true;
        }
    }
    szBase[lLen] = 0;
    if (!lLen)
        SDL_strlcpy(szBase, "contract", sizeof(szBase));
    if (lSize > sizeof(szBase))
        lSize = sizeof(szBase);
    SDL_strlcpy(pszOut, szBase, lSize);
    for (int32 lSuffix = 2; ModContractsFind(pszOut) && lSuffix < 1000; lSuffix++)
        SDL_snprintf(pszOut, lSize, "%s_%d", szBase, static_cast<int>(lSuffix));
    return ModIdIsValid(pszOut);
}

bool ModContractsSave(const SModContract &C)
{
    if (!ModIdIsValid(C.szId))
        return false;
    // Copy first: C may be an entry of s_aContracts, which the refresh rewrites.
    const SModContract Copy = C;
    bool bOk = WriteContractFile(Copy);
    if (bOk)
        ModContractsRefresh();
    return bOk;
}

bool ModContractsDelete(const char *pszId)
{
    if (!ModIdIsValid(pszId))
        return false;
    char szDir[USER_FILE_MAX_PATH], szPath[USER_FILE_MAX_PATH];
    ContractsDir(szDir, sizeof(szDir));
    if (!ContractPath(szDir, pszId, szPath, sizeof(szPath)))
        return false;
    bool bOk = SDL_RemovePath(szPath);
    ModContractsRefresh();
    return bOk;
}

void ModContractsSetActive(const char *pszId)
{
    SDL_strlcpy(s_szActiveContractId, ModIdIsValid(pszId) ? pszId : "", sizeof(s_szActiveContractId));
}

const SModContract *ModContractsActive()
{
    return s_szActiveContractId[0] ? ModContractsFind(s_szActiveContractId) : 0;
}

void ModContractsClearActive()
{
    s_szActiveContractId[0] = 0;
}
