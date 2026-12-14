#ifndef OPENBLOOD_INCLUDE_ENGINE_GLOBALS_GLOBALS_H
#define OPENBLOOD_INCLUDE_ENGINE_GLOBALS_GLOBALS_H

class ZSysInterface;
class ZSysFile;
class ZGameData;
class ZDllBase;

// The game data factory owns the process-wide game data object. Only the two
// virtual entry points this unit calls are modelled.
class ZGameDataFactoryBase {
public:
    virtual void CreateGameData() = 0;
    virtual void DestroyGameData() = 0;
};

extern ZSysInterface *g_pSysInterface;
extern ZGameData *g_pGameData;
// The scripting DLLs the engine unloads when it nukes itself; each is deleted
// through the base interface after its own End() runs.
extern ZDllBase *g_pScriptDll;
extern ZDllBase *g_pScriptIfDll;
extern ZGameDataFactoryBase *g_pGameDataFactory;

#endif
