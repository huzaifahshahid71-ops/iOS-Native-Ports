/* PC script change 4, M03 (Curtains Down): two of M03_M03_Levelcontrol's message
   handlers as the Steam PC release's M03.dll has them (PC 0x507e7 and 0x5089a, which
   its ProcessMessage at 0x508e2 calls). Included by scriptlibrarysdl.c; the record
   applies in M03 only. */

#include "M03/M03_M03_Levelcontrol_Variables.h"

extern const SCRIPTCREATOR SCRIPT_LEVEL_SYMBOL(M03, __ob_script_M03_M03_Levelcontrol);
void SCRIPT_LEVEL_SYMBOL(M03, M03_M03_Levelcontrol_ProcessMessage)(ScriptState *pSS, ZMSG msg, void *pData);

/* 47 reached the exit: the PC first kills the first target if he is still alive, so
   the singer's killer cannot leave him behind; then, as on the PS2, the event camera
   goes and the second cut sequence scene starts. */
static void PcLevelcontrolM03_on_evm03_exitboxenter(ScriptState *pSS, ZMSG msg, void *pData)
{
    M03_M03_Levelcontrol_Variables *vars = pSS->m_pScriptVariables;
    REF target = vars->objectiveOneTarget;
    s32 messageData;

    if (!ScriptImports.Zactor__Isdead(target)) {
        ScriptPatchNote(pSS, "evm03_exitboxenter kills the first target %x", target);
        ScriptImports.Zhm3Actor__Die(target);
    }
    ScriptImports.Silevelcontrol__Remove_Existing_Eventcam();
    messageData = 0;
    SF.SendCommand(vars->sceneTwoCutSequence, MSG_cutsequence_startscene2, &messageData, pSS->m_rThis);
}

/* The first target died: the PS2's map icon and objective, and then, as the PS2 does
   only for MSG_characterkilled, the exit is shown once both objectives are done. */
static void PcLevelcontrolM03_on_evm03_singerdead(ScriptState *pSS, ZMSG msg, void *pData)
{
    M03_M03_Levelcontrol_Variables *vars = pSS->m_pScriptVariables;

    ScriptImports.Zhm3Actor__Changemapiconandcharactertype(vars->objectiveOneTarget, eCharacterType_Target, 1);
    vars->objectiveOneDone = 1;
    ScriptImports.Silevelcontrol__Completeobjective(1);
    if (vars->objectiveOneDone && vars->objectiveTwoDone) {
        ScriptPatchNote(pSS, "evm03_singerdead with both objectives done shows the exit (%x)", vars->actionReceiver);
        SF.SendCommand(vars->actionReceiver, MSG_actionshow, NULL, pSS->m_rThis);
    }
}

static void (*s_pLevelcontrolM03Messages)(ScriptState *pSS, ZMSG msg, void *pData);

static void PcLevelcontrolM03_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData)
{
    switch (msg) {
    case MSG_evm03_exitboxenter:
        PcLevelcontrolM03_on_evm03_exitboxenter(pSS, msg, pData);
        return;
    case MSG_evm03_singerdead:
        PcLevelcontrolM03_on_evm03_singerdead(pSS, msg, pData);
        return;
    }
    s_pLevelcontrolM03Messages(pSS, msg, pData);
}

#define PC_M03_PATCHES \
    { SCRIPT_PATCH_SET_PC, "M03", "M03_M03_Levelcontrol_on_evm03_exitboxenter and _on_evm03_singerdead", \
        SCRIPT_PATCH_MESSAGES, &SCRIPT_LEVEL_SYMBOL(M03, __ob_script_M03_M03_Levelcontrol), 0, \
        (const void *)SCRIPT_LEVEL_SYMBOL(M03, M03_M03_Levelcontrol_ProcessMessage), \
        (const void *)PcLevelcontrolM03_ProcessMessage, (const void **)&s_pLevelcontrolM03Messages },
