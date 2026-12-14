/* PC script change 1, every level: Alllevels_Perceptionconverter_on_decalvisible and
   _HandleBloodStainPerception as the Steam PC release has them (M00.dll 0x39f5f and
   0x382b2; the same in all 14 DLLs). Included by scriptlibrarysdl.c, so every level
   compiles it against its own copy of the shared script.

   The PC's MSG_decalvisible record has one more word than the PS2's: the time the
   engine sent it (ZCheckVisible::UpdateVisible, PC 0x52da30, sends
   g_pSysInterface->FrameTime, which is what Engine__Gettime returns; the port's copy
   is engine/eventsbase/_sdl/checkvisibleoverridesdl.cpp). A perceiving actor in
   blood-cleaning mode removes the decal only when it takes the message in the frame
   it was sent, not from its message cue later, and as on the PS2 at most once every
   0.5 s in the level. */

#include "Alllevels/Perceptionconverter.h"

extern const SCRIPTCREATOR __ob_script_Alllevels_Perceptionconverter;
void Alllevels_Perceptionconverter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
/* The level's last blood-decal removal, a saved static (module-support.c). */
extern f32 Alllevels_Perceptionconverter_savedStatic10;

/* The PC's MSG_decalvisible record (0x18 bytes; the PS2's is 0x14). */
typedef struct {
    s32 id;
    s32 type;
    v3 position;
    f32 sentTime;
} PcDecalVisible;
typedef char check_pc_decal_visible_size[(sizeof(PcDecalVisible) == 0x18) ? 1 : -1];

/* The PC function's frame (0x54 bytes on the EE, 0x50 for the PS2's): the PS2 frame
   with the record's time after the decal's type. */
typedef struct {
    LocalVarEntry header;
    s32 decalId;
    s32 decalType;
    f32 sentTime;
    v3 position;
    ScriptPerception perception;
} PcBloodStainFrame;
typedef char check_pc_blood_stain_frame_offsets[(SC_MEMBER_OFFSET(PcBloodStainFrame, perception) ==
                                                    sizeof(LocalVarEntry) + 0x18)
        ? 1
        : -1];

static f32 PcPerceptionconverter_HandleBloodStainPerception(ScriptState *pSS);

static const FUNCTIONCONTROLLER PcPerceptionconverter_HandleBloodStainPerception_fc = {
    PcPerceptionconverter_HandleBloodStainPerception,
    sizeof(PcBloodStainFrame),
    SC_LOCALS_SIZE(PcBloodStainFrame, perception),
    0
};

static f32 PcPerceptionconverter_HandleBloodStainPerception(ScriptState *pSS)
{
    enum {
        SuppressBloodStainPerception = 0x2,
        RemoveBloodDecals = 0x400
    };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PcBloodStainFrame *frame = (PcBloodStainFrame *)pFrame;
    const Alllevels_Perceptionconverter_Variables *vars = pSS->m_pScriptVariables;
    f32 *const lastDecalRemoval = &Alllevels_Perceptionconverter_savedStatic10;
    ScriptPerception report;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->flags & SuppressBloodStainPerception) {
            break;
        }
        frame->perception.time = ScriptImports.Engine__Gettime();
        frame->perception.pos = frame->position;
        frame->perception.level = eInterestlevel_Strange;
        frame->perception.type = ePerceptionType_BloodStain;
        frame->perception.distance = ScriptImports.Zgeom__Getdistancetopos(pSS->m_rThis, &frame->position);
        frame->perception.info = ePerceptionInfo_NONE;
        /* The PC's test: the PS2's, and the record sent in this frame. */
        if ((vars->flags & RemoveBloodDecals) && 0.5f < frame->perception.time - *lastDecalRemoval) {
            if (frame->perception.time - frame->sentTime < 0.001f) {
                ScriptImports.Zhm3Actor__Removedecal(pSS->m_rThis, frame->decalId);
                *lastDecalRemoval = frame->perception.time;
                ScriptPatchNote(pSS, "removes decal %d, seen at %.3f s", frame->decalId, frame->sentTime);
            } else {
                ScriptPatchNote(pSS, "keeps decal %d, seen at %.3f s and handled at %.3f s", frame->decalId,
                    frame->sentTime, frame->perception.time);
            }
        }
        report = frame->perception;
        SF.SendScriptCommand(pSS->m_rThis, MSG_perception, &report, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2) != 0) {
            return 0.0f;
        }
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

static void PcPerceptionconverter_on_decalvisible(ScriptState *pSS, ZMSG msg, void *pData)
{
    const PcDecalVisible *event = pData;
    PcBloodStainFrame *frame = SF.Alloc(sizeof(PcBloodStainFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    frame->decalId = event->id;
    frame->decalType = event->type;
    frame->position = event->position;
    frame->sentTime = event->sentTime;
    __ob_rt_call(pSS, &frame->header, 8, &PcPerceptionconverter_HandleBloodStainPerception_fc);
    SF.Free(frame);
}

static void (*s_pPerceptionconverterMessages)(ScriptState *pSS, ZMSG msg, void *pData);

static void PcPerceptionconverter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData)
{
    if (msg == MSG_decalvisible) {
        PcPerceptionconverter_on_decalvisible(pSS, msg, pData);
        return;
    }
    s_pPerceptionconverterMessages(pSS, msg, pData);
}

#define PC_PERCEPTIONCONVERTER_PATCHES \
    { SCRIPT_PATCH_SET_PC, 0, "Alllevels_Perceptionconverter_on_decalvisible", SCRIPT_PATCH_MESSAGES, \
        &__ob_script_Alllevels_Perceptionconverter, 0, (const void *)Alllevels_Perceptionconverter_ProcessMessage, \
        (const void *)PcPerceptionconverter_ProcessMessage, (const void **)&s_pPerceptionconverterMessages },
