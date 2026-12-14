#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODCONTRACTS_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODCONTRACTS_H

#include "openblood/engine_types.h"
#include <stddef.h>

enum {
    MOD_CONTRACT_MAX = 64,
    MOD_CONTRACT_MAX_TARGETS = 4
};

struct SModContract {
    // Names the file <user>/contracts/<id>.json, so it follows ModIdIsValid.
    char szId[64];
    char szTitle[96];
    char szAuthor[64];
    char szScene[64];
    char szBriefing[256];
    char szKillMethod[64];
    char szDisguise[64];
    bool bSuitOnly;
    int32 lTargetCount;
    char aszTargets[MOD_CONTRACT_MAX_TARGETS][96];
};

void ModContractsRefresh();
int32 ModContractsCount();
const SModContract *ModContractsGet(int32 lIndex);
// Find, Save and Delete refuse ids that fail ModIdIsValid.
const SModContract *ModContractsFind(const char *pszId);
bool ModContractsSave(const SModContract &Contract);
bool ModContractsDelete(const char *pszId);
// Makes a valid contract id from a title ("Curtains Down!" -> "curtains_down"),
// adding _2, _3 ... when a contract already has it. Returns false only when
// pszOut is too small.
bool ModContractsMakeId(const char *pszTitle, char *pszOut, size_t lSize);

// Active/pending contract selected from Launcher CONTRACTS screen or Lua obm.contracts.start().
void ModContractsSetActive(const char *pszId);
const SModContract *ModContractsActive();
void ModContractsClearActive();

#endif
