#include "openblood/decompiled.h"
#include "payloads.h"
#include "engine/zstdlib/_sdl/scriptlibrarysdl.h"

struct ScriptImportsTable ScriptImports;
SCRIPTFUNCTIONS SF;

extern const char __ob_scene_creators[];

/* What a level's copy of the script patches names when they name another level's
   symbol (SCRIPT_LEVEL_SYMBOL, scriptpatchsdl.h). Nothing calls or reads it: the
   applier skips the records of other levels. */
void OpenBloodScriptAbsent(void)
{
    ZDebugBreak();
}

const char OpenBloodScriptAbsentData[1];

/* The script patches (scriptpatchsdl.h): every level compiles them all. */
#include "engine/zstdlib/_sdl/pcscripts/perceptionconverter.c"
#include "engine/zstdlib/_sdl/pcscripts/m02.c"
#include "engine/zstdlib/_sdl/pcscripts/m03.c"
#include "engine/zstdlib/_sdl/pcscripts/m10.c"

static const ScriptPatch s_aScriptPatches[] = {
    PC_PERCEPTIONCONVERTER_PATCHES
        PC_M02_PATCHES
            PC_M03_PATCHES
                PC_M10_PATCHES
};

#if !defined(__wasm__)
typedef char check_script_state_size[(sizeof(ScriptState) == 0x80) ? 1 : -1];
#endif
#if !defined(__wasm__)
typedef char check_script_creator_size[(sizeof(SCRIPTCREATOR) == 0x68) ? 1 : -1];
#endif
#if !defined(__wasm__)
typedef char check_state_controller_size[(sizeof(STATECONTROLLER) == 0x40) ? 1 : -1];
#endif
#if !defined(__wasm__)
typedef char check_local_var_entry_size[(sizeof(LocalVarEntry) == 0x20) ? 1 : -1];
#endif
#if !defined(__wasm__)
typedef char check_function_controller_size[(sizeof(FUNCTIONCONTROLLER) == 0x18) ? 1 : -1];
#endif
typedef char check_actor_damage_name[(SC_MEMBER_OFFSET(ScriptActorDamage, shitanim) == 0x20) ? 1 : -1];
#if !defined(__wasm__)
typedef char check_actor_damage_link[(SC_MEMBER_OFFSET(ScriptActorDamage, ihitlink) == 0x28) ? 1 : -1];
#endif
#if !defined(__wasm__)
typedef char check_actor_damage_mode[(SC_MEMBER_OFFSET(ScriptActorDamage, ianimmode) == 0x38) ? 1 : -1];
#endif
#if !defined(__wasm__)
typedef char check_actor_damage_size[(sizeof(ScriptActorDamage) == 0x40) ? 1 : -1];
#endif
typedef char check_actor_hurt_size[(sizeof(MSG_actorhurt_Payload) == sizeof(const char *)) ? 1 : -1];
#if !defined(__wasm__)
typedef char check_scene_event_size[(sizeof(ZSC_EVENT) == 0x10 && SC_MEMBER_OFFSET(ZSC_EVENT, pData) == 8) ? 1 : -1];
#endif

const ScriptLibraryTables *OpenBloodScriptLibrary(void)
{
    static const ScriptLibraryTables s_Tables = {
        sizeof(ScriptImports) / sizeof(void *),
        sizeof(SF) / sizeof(void *),
        __ob_scene_creators,
        &ScriptImports,
        &SF,
        s_aScriptPatches,
        sizeof(s_aScriptPatches) / sizeof(s_aScriptPatches[0]),
    };
    return &s_Tables;
}
