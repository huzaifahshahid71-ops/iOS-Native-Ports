// M05's port behaviour for the PC version's fixes (Settings().bPcFixes, pc_fixes;
// docs/guide/enhancements.md, docs/development/pc-differences/README.md#classification):
// the garage door's action uses the localised door texts instead of hard-coded English.
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "hitman3/levelcontrol/levelcontrolm05.h"
#include "hitman3/hitman3/hm3audioevents.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/pathfinder4/pf4interface.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/zstdlib/zmath.h"
#include "engine/eventsbase/action.h"
#include "engine/enginedata/eventbuffer.h"
#include "hitman3/background/cuiaction.h"
#include "engine/audio/soundengine/sound.h"
#include "openblood/refcast.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/settingssdl.h"

// As in src/hitman3/levelcontrol/levelcontrolm05.cpp.
static const ZMSG ZMSG_M05_OpenGarageDoor = 0x8c8;
static const ZMSG ZMSG_M05_CloseGarageDoor = 0x8c9;
extern SAudioEvent MyHM3AudioEvents[22];
extern SAudioEventNoiseLevel MyHM3NoiseLevels[5];

// The PS2 names the garage door's action with English text (SetNames' first
// argument is the text the action menu shows, upper-cased), so every language
// shows OPENGARAGEDOOR or CLOSEGARAGEDOOR. The PC version (Init2 0x006be730,
// OpenGarage 0x006bda20, CloseGarage 0x006bdb20) shows the localised
// AllLevels/Actions/OpenDoor and CloseDoor texts, the doors' own. The key stays
// the action's original string, as ZAction::SetActionName keeps it.
static const char *const s_pszOpenDoorKey = "AllLevels/Actions/OpenDoor";
static const char *const s_pszCloseDoorKey = "AllLevels/Actions/CloseDoor";

static const char *DoorText(const char *pszKey)
{
    return g_pEngineData->m_pLocaleResources->GetResourceText("", pszKey);
}

// The game's multi-character constant 'KEYS', as GCC packs it.
static const int32 CHUNK_KEYS = ('K' << 24) | ('E' << 16) | ('Y' << 8) | 'S';

// Port copy of 0x003f0750: ZHM3LevelControlM05::Init2 (464 bytes) (src/hitman3/levelcontrol/levelcontrolm05.cpp)
void ZHM3LevelControlM05::Init2()
{
    m_pGarageGeom = ZGEOM::RefToPtr(m_rGarageDoor);
    m_pGarageGeom->GetRootTM(m_mGarageDoorOffset, m_vGarageDoorOffset);
    CHUNKFILE *pChunk = m_pGarageGeom->GetChunkData(CHUNK_KEYS);
    m_GarageAnim.Create(pChunk, 0, false, 25.0f);
    m_eState = eGOpened;
    m_fGarageAnimTime = 0.0f;
    m_pGarageDoorActionArea = ZGEOM::RefToPtr(m_rGarageDoorActionArea);
    // Port: the PC version's localised text.
    if (Settings().bPcFixes)
        m_rGarageDoorAction = AddCUIAction(m_pGarageDoorActionArea, DoorText(s_pszOpenDoorKey), s_pszOpenDoorKey, AT_GENERIC, ZMSG_M05_OpenGarageDoor, m_pBaseGeom->GetRef(), 1000, 0);
    else
        m_rGarageDoorAction = AddCUIAction(m_pGarageDoorActionArea, "OpenGaragedoor", "Open Garage Door", AT_GENERIC, ZMSG_M05_OpenGarageDoor, m_pBaseGeom->GetRef(), 1000, 0);
    ZBoxPrimitive *pBox = ref_cast<ZBoxPrimitive>(m_rGaragePathfinderExitBox);
    V3 &vMin = m_vGaragePathfinderLinksBoxMin;
    V3 &vMax = m_vGaragePathfinderLinksBoxMax;
    pBox->Getscale(vMin);
    float fMax0 = vMin[0];
    float fMax1 = vMin[1];
    float fMax2 = vMin[2];
    zmath::vset(vMax, fMax0, fMax1, fMax2);
    vneg(vMin);
    pBox->GetRootPoint(vMin);
    pBox->GetRootPoint(vMax);
    CloseGarage();
    if (m_rBBQ) {
        m_pBaseGeom->SendCommandRecursive(m_rBBQ, m_msgDeactivate, 0);
    }
    ZHM3LevelControl::Init2();
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->RegisterAudioEvents(MyHM3AudioEvents, MyHM3NoiseLevels);
    }
    ZGEOM *pDoorSound = ZGEOM::RefToPtr(m_rGarageDoorSound);
    if (pDoorSound) {
        pDoorSound->SendCommand(pDoorSound, m_msgDeactivate, 0);
    }
}

// Port copy of 0x003f1770: ZHM3LevelControlM05::OpenGarage (240 bytes) (src/hitman3/levelcontrol/levelcontrolm05.cpp)
bool ZHM3LevelControlM05::OpenGarage()
{
    ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(m_rGarageDoorAction));
    if (m_eState == eGOpened || m_eState == eGOpening || m_eState == eGClosing) {
        return false;
    }
    m_eState = eGOpening;
    m_fGarageAnimTime = m_GarageAnim.GetFrameEnd() * 0.04f;
    // Port: the PC version's localised text.
    if (Settings().bPcFixes)
        pAction->SetNames(DoorText(s_pszCloseDoorKey), s_pszCloseDoorKey);
    else
        pAction->SetNames("CloseGarageDoor", "Close Garage Door");
    pAction->SetMessage(ZMSG_M05_CloseGarageDoor);
    m_pGarageDoorActionArea->SendCommand(static_cast<ZMSG>(m_msgActionHide), 0, 0);
    ZGEOM *pGarageDoorSound = ZGEOM::RefToPtr(m_rGarageDoorSound);
    if (pGarageDoorSound) {
        pGarageDoorSound->SendCommand(pGarageDoorSound, m_msgActivate, 0);
    }
    return true;
}

// Port copy of 0x003f1860: ZHM3LevelControlM05::CloseGarage (272 bytes) (src/hitman3/levelcontrol/levelcontrolm05.cpp)
bool ZHM3LevelControlM05::CloseGarage()
{
    REF rDoorAction = m_rGarageDoorAction;
    ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(rDoorAction);
    if (m_eState == eGClosed || m_eState == eGClosing || m_eState == eGOpening) {
        return false;
    }
    m_eState = eGClosing;
    m_fGarageAnimTime = 0.0f;
    ZAction *pAction = static_cast<ZAction *>(pEvent);
    if (pAction) {
        // Port: the PC version's localised text.
        if (Settings().bPcFixes)
            pAction->SetNames(DoorText(s_pszOpenDoorKey), s_pszOpenDoorKey);
        else
            pAction->SetNames("OpenGarageDoor", "Open Garage Door");
        pAction->SetMessage(ZMSG_M05_OpenGarageDoor);
    }
    m_pGarageDoorActionArea->SendCommand(static_cast<ZMSG>(m_msgActionHide), 0, 0);
    ZGEOM *pDoorSound = ZGEOM::RefToPtr(m_rGarageDoorSound);
    if (pDoorSound) {
        pDoorSound->SendCommand(pDoorSound, m_msgActivate, 0);
    }
    PF4::ZInterface *pPF = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
    pPF->CloseLinks(m_vGaragePathfinderLinksBoxMin, m_vGaragePathfinderLinksBoxMax, 0xffff);
    return true;
}
