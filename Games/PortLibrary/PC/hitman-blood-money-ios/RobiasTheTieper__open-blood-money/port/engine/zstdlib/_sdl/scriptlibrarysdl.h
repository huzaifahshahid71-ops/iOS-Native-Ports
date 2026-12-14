#ifndef OPENBLOOD_PORT_ENGINE_ZSTDLIB_SDL_SCRIPTLIBRARYSDL_H
#define OPENBLOOD_PORT_ENGINE_ZSTDLIB_SDL_SCRIPTLIBRARYSDL_H

#include "engine/zstdlib/_sdl/scriptpatchsdl.h"

typedef struct {
    unsigned int lImports;
    unsigned int lFunctions;
    const void *pCreators;
    void *pImports;
    void *pFunctions;
    /* The script patches every level carries (scriptpatchsdl.h). */
    const ScriptPatch *pPatches;
    unsigned int lPatches;
} ScriptLibraryTables;

#endif
