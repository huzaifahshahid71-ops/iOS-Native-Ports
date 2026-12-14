/* PC script change 5, M10 (A House of Cards): M10_M10_Scientist_InspectSuitcaseState_run
   as the Steam PC release's M10.dll has it (PC 0x5a397). Included by
   scriptlibrarysdl.c; the record applies in M10 only. */

#include "M10/M10_M10_Scientist_Variables.h"

extern const FUNCTIONCONTROLLER SCRIPT_LEVEL_SYMBOL(M10, M10_M10_Scientist_InspectSuitcaseState_run_fc);
f32 SCRIPT_LEVEL_SYMBOL(M10, M10_M10_Scientist_InspectSuitcaseState_run)(ScriptState *pSS);

enum {
    /* Where the state resumes once Alllevels_Human_PlaceRightHandItemAtObject has put
       the phone down at the drop point (case 11 calls it). */
    INSPECT_SUITCASE_PHONE_PLACED = 12
};

static f32 (*s_pInspectSuitcaseStateRun)(ScriptState *pSS);

/* At resume 12 the PC first puts the phone at the drop point's position and facing
   (Zgeom__Copyobjectposdir(phoneItem, dropPos), which sets its first object's root
   transform from its second's), then goes on as the PS2 does: SetIdleState with
   WaitForSuitcaseCheckState. Every other resume runs the PS2 function alone. */
static f32 PcScientist_InspectSuitcaseState_run(ScriptState *pSS)
{
    const LocalVarEntry *pFrame = __ob_rt_frame(pSS);

    if ((u16)(pFrame->m_lFunctionIndex & SC_EXIT) == INSPECT_SUITCASE_PHONE_PLACED) {
        const M10_M10_Scientist_Variables *vars = pSS->m_pScriptVariables;
        ScriptImports.Zgeom__Copyobjectposdir(vars->phoneItem, vars->dropPos);
        ScriptPatchNote(pSS, "puts the phone %x at the drop point %x", vars->phoneItem, vars->dropPos);
    }
    return s_pInspectSuitcaseStateRun(pSS);
}

#define PC_M10_PATCHES \
    { SCRIPT_PATCH_SET_PC, "M10", "M10_M10_Scientist_InspectSuitcaseState_run", SCRIPT_PATCH_ENTRY_POINT, \
        &SCRIPT_LEVEL_SYMBOL(M10, M10_M10_Scientist_InspectSuitcaseState_run_fc), 0, \
        (const void *)SCRIPT_LEVEL_SYMBOL(M10, M10_M10_Scientist_InspectSuitcaseState_run), \
        (const void *)PcScientist_InspectSuitcaseState_run, (const void **)&s_pInspectSuitcaseStateRun },
