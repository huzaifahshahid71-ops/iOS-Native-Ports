#ifndef OPENBLOOD_PORT_ENGINE_ZSTDLIB_SDL_SCRIPTPATCHSDL_H
#define OPENBLOOD_PORT_ENGINE_ZSTDLIB_SDL_SCRIPTPATCHSDL_H

/* Script patches: changes the port makes to the level scripts at run time, without
   touching src/scripts (docs/development/port/native-scripts.md, "Script patches").

   A patch is port C that every level compiles (scriptlibrarysdl.c includes the patch
   files) and a record that names one pointer in the level's script data: a script's
   message handler, a slot of its functions table or a function controller's entry
   point. When the level attaches with the patch's set enabled, ScriptPatchesApply
   (scriptpatchsdl.cpp) stores the PS2 pointer in the record's m_ppOriginal and puts
   the patch's function in its place; ScriptLevelAttach restores the level's data
   first, so a level attached without the set runs the PS2 scripts unchanged. */

/* A symbol of one level's scripts, named from code that every level compiles.
   tools/port/script_level_objects.py binds the reference to that level's own symbol
   in that level's copy of the code and to OpenBloodScriptAbsent in every other
   level's copy, whose records the applier then skips (they name another level). A
   symbol that every level defines (the runtime's __ob_rt_ functions, SF,
   ScriptImports, the shared Alllevels_ scripts) is named plainly and binds to the
   attaching level's own. */
#define SCRIPT_LEVEL_SYMBOL(level, name) __obm_level_##level##__##name

enum {
    /* The changes the Steam PC release made to the level scripts (pc_scripts). */
    SCRIPT_PATCH_SET_PC = 1
};

enum {
    /* m_pTarget is a SCRIPTCREATOR; its ProcessMessage. */
    SCRIPT_PATCH_MESSAGES = 1,
    /* m_pTarget is a SCRIPTCREATOR; slot m_lSlot of its root state's functions table,
       which every state of the script shares. */
    SCRIPT_PATCH_FUNCTION_SLOT = 2,
    /* m_pTarget is a FUNCTIONCONTROLLER; its entry point. */
    SCRIPT_PATCH_ENTRY_POINT = 3
};

/* What a patch did, for OPENBLOOD_TRACE_SCRIPT_PATCHES=1: logged as
   "Scripts: patch in SCRIPT (REF): TEXT" (scriptpatchsdl.cpp). */
#if defined(__cplusplus)
extern "C" {
#endif
void ScriptPatchNote(const void *pScriptState, const char *pszFormat, ...);
#if defined(__cplusplus)
}
#endif

typedef struct {
    unsigned int m_lSet;
    /* The level the patch belongs to (its directory under src/scripts), or 0 for a
       patch of a shared script that every level gets. */
    const char *m_pszLevel;
    /* What the patch changes, for the log. */
    const char *m_pszWhat;
    unsigned int m_lKind;
    const void *m_pTarget;
    unsigned int m_lSlot;
    /* The PS2 pointer the slot must hold, or 0 to take whatever it holds. */
    const void *m_pExpected;
    /* The patch's message handler, function controller or entry point. */
    const void *m_pReplacement;
    /* Where the patch's code finds the PS2 pointer it replaced. */
    const void **m_ppOriginal;
} ScriptPatch;

#endif
