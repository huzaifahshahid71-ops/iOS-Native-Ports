// The PC version's MSG_DecalVisible record (pc_scripts; docs/development/port/pc-data.md,
// "Scene scripts with the PC data"). Kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md).
//
// The PC's ZCheckVisible::UpdateVisible (PC 0x0052da30) sends a decal that has come
// into a seer's view through FUN_0052cab0, which adds one word to the PS2's record: the
// frame time (g_pSysInterface->FrameTime as seconds, which is Engine__Gettime). The
// PC's perception converter takes a decal away only when that time is the frame's
// (port/engine/zstdlib/_sdl/pcscripts/perceptionconverter.c). With pc_scripts the port
// sends the PC's record; otherwise the PS2's.
#include "engine/eventsbase/checkvisible.h"
#include "engine/eventsbase/_sdl/decalvisiblepcsdl.h"
#include "engine/geomsextend/zactor.h"
#include "engine/system/sysinterface.h"
#include "engine/system/_sdl/settingssdl.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/decalvisible.h"
#include "engine/zstdlib/zscriptc_messages.h"

// Port copy of 0x001d6df4: ZCheckVisible::UpdateVisible (544 bytes) (src/engine/eventsbase/checkvisible.cpp)
void ZCheckVisible::UpdateVisible(uint32 lSeer, SeeableID id, bool bVisible, bool bForceMessage)
{
    SSeer &Seer = m_Seers[lSeer];
    SSeerObject &SeerObject = Seer.Objects[id];
    ZSeeable &seeable = m_Seeables[id];
    if (g_lInvisible) {
        if (seeable.type == SEEABLE_Player) {
            bVisible = false;
        }
    }
    if (g_iBlind) {
        bVisible = false;
    }
    if (seeable.IsDecal()) {
        if (bVisible && !SeerObject.GetVisible()) {
            // Port: the PC version's record carries the time it was sent.
            if (Settings().bPcScripts) {
                SDecalVisiblePc Record;
                Record.id = id;
                Record.type = seeable.wDecalType;
                Record.pos = *reinterpret_cast<v3 *>(seeable.pos);
                Record.fSentTime = g_pSysInterface->FrameTime;
                Seer.pSeer->SendCommand(MSG_DecalVisible, &Record, 0);
            } else {
                SendDecalVisible(Seer.pSeer, seeable.wDecalType, *reinterpret_cast<v3 *>(seeable.pos), id);
            }
        }
    } else {
        uint32 data[3];
        data[0] = seeable.pSeeable->GetRef();
        data[1] = 0;
        data[2] = 0;
        if (bVisible) {
            if (seeable.type == SEEABLE_Player) {
                if (IsGeomType<ZActor>(Seer.pSeer)) {
                    ZActor *pActor = static_cast<ZActor *>(Seer.pSeer);
                    bVisible = pActor->VerifyPlayerVisible();
                }
            }
            if ((!SeerObject.GetVisible() && bVisible) || bForceMessage) {
                Seer.pSeer->SendCommand(ZMSG_ObjectVisible, data, GetBaseGeom());
            }
        } else if (SeerObject.GetVisible()) {
            Seer.pSeer->SendCommand(ZMSG_ObjectNotVisible, data, GetBaseGeom());
        }
    }
    SeerObject.SetVisible(bVisible);
}
