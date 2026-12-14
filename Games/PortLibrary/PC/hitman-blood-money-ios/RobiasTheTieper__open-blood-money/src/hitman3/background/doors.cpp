#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/doors.h"
#include "engine/eventsbase/zshotactivate.h"
#include "engine/system/sysinterface.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/zstdlib/zmath.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/geomsbase/zroom.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3actormovesets.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3actioncontrol.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/dooropen.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/doorclose.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/enginedata/exchange_templates.h"
#include "hitman3/characters/picklockrequest.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/ScriptInterfaces/audioevent.h"

static const uint16 NO_EXIT_INDEX = 0xffff;
static const uint8 UNSET_REFERENCE_AXIS = 0xff;

template <class T> static inline void ExchangeField(IOutputSerializerStream &stream, const char *name, T &data) {
    stream.Exchange(stream.GetToken(name), data);
}

ZMessageResolver CDoorAnim::m_msgMoveModify("MSG_MOVEMODIFY");
V3 ZOpeningBase::m_vRefNormal[3] = { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };

ZROUTCLASSINFO ZGEOM_SingleDoor_ClassInfo("ZGEOM_SingleDoor", sizeof(CDoor), 0,
    "SingleDoor", "ZGEOM", 0, 0x480 | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CDoor> CDoor_Producer("ZGEOM_SingleDoor", ZGEOM_SingleDoor_ClassInfo);
ZFactoryProducer<CDoor> CDoor_Producer2("SingleDoor", ZGEOM_SingleDoor_ClassInfo);
ZROUTCLASSINFO ZGROUP_MultiDoor_ClassInfo("ZGROUP_MultiDoor", sizeof(CMultiDoor), 0,
    "MultiDoor", "ZGROUP", 0, 0x480 | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CMultiDoor> CMultiDoor_Producer("ZGROUP_MultiDoor", ZGROUP_MultiDoor_ClassInfo);
ZFactoryProducer<CMultiDoor> CMultiDoor_Producer2("MultiDoor", ZGROUP_MultiDoor_ClassInfo);
ZROUTCLASSINFO ZGEOM_WindowNormal_ClassInfo("ZGEOM_WindowNormal", sizeof(ZWindowNormal), 0,
    "WindowNormal", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZWindowNormal> ZWindowNormal_Producer("ZGEOM_WindowNormal", ZGEOM_WindowNormal_ClassInfo);
ZFactoryProducer<ZWindowNormal> ZWindowNormal_Producer2("WindowNormal", ZGEOM_WindowNormal_ClassInfo);
ZMessageResolver ZWindowNormal::m_msgAdjustOpenness("MsgAdjustSoundGraph");
ZMessageResolver CDoorBase::s_msgGetStatus("DoorStatus");
ZMessageResolver CDoorBase::s_msgProtect("DoorProtect");
ZMessageResolver CDoorBase::s_msgUnProtect("DoorUnProtect");
ZMessageResolver CDoorBase::s_msgGetInventoryListPtr("MSG_GETINVENTORYLISTPTR");
ZMessageResolver CDoorBase::s_msgLockDoor("MSG_LOCKDOOR");
ZMessageResolver CDoorBase::s_msgUnlockDoor("MSG_UNLOCKDOOR");
ZMessageResolver CDoorBase::s_msgPickDoor("MSG_PICKLOCKREQUEST");
ZMessageResolver CDoorBase::s_msgPickLockDoorUnlocked("MSG_PICKLOCKDOORUNLOCKED");
ZMessageResolver CDoorBase::s_msgPeekHole("MSG_PEEKHOLEREQUEST");
ZMessageResolver CDoorBase::s_msgOnSoundStopped("MSG_SOUNDNOTIFYSTOPPED");
ZMessageResolver CDoorBase::s_msgRequestKeyholePos("MSG_REQUESTKEYHOLEPOS");
ZMessageResolver CDoorBase::s_msgOpenBoxes("msg_OpenBoxes");
ZMessageResolver CDoorBase::s_msgSetLockability("MSG_SETLOCKABILITY");
ZMessageResolver CDoorBase::s_msgPicklockProgessReset("MSG_PICKLOCKPROGESSRESET");
ZMessageResolver CDoorBase::s_msgPicklockStop("MSG_PICKLOCKSTOP");
ZMessageResolver CDoorBase::s_msgPicklockStart("MSG_PICKLOCKSTART");
ZMessageResolver CDoorBase::s_msgProjectileHit("ProjectileHit");
ZMessageResolver CDoorBase::s_msgOperateDoor("OperateDoor");
ZMessageResolver CDoorBase::s_msgRequestDoorInfo("RequestDoorInfo");
ZMessageResolver CDoorBase::s_msgRegisterKeyCardReader("MSG_REGISTERKEYCARDREADER");
ZMessageResolver CDoorBase::s_msgDoorClosed("MSG_DOORCLOSED");
ZMessageResolver CDoorBase::s_msgPreventOpen("DoorPreventOpen");
ZMessageResolver CDoorBase::s_msgSetIgnoreBlockingProperty("SetIgnoreBlockingProperty");
ZMessageResolver CDoorBase::s_msgSetLinkedDoor("SetLinkedDoor");
ZMessageResolver CDoorBase::s_msgIsLinkedDoorBlocked("IsLinkedDoorBlocked");
ZMessageResolver CDoorBase::s_msgGetLinkedDoorOpenPercentage("GetLinkedDoorPercentage");
ZMessageResolver CDoorBase::s_msgCanHMUnlockDoor("CanHMUnlockDoor");
ZMessageResolver CDoorBase::s_msgRegisterNearbyUser("RegisterNearbyUser");
ZMessageResolver CDoorBase::s_msgUnregisterNearbyUser("UnregisterNearbyUser");
ZMessageResolver CDoorBase::s_msgGetUserInFrontOfMe("GetUserInFrontOfMe");
ZMessageResolver CDoorBase::s_msgCanPenetrate("CanPenetrate");
ZMessageResolver CDoorBase::s_msgForceFastClose("ForceFastCloseDoor");
ZMessageResolver CDoorBase::s_msgSetAutoClose("SetAutoClose");

// 0x002cbb70: CDoorBase::GetInitialState (8 bytes)
void CDoorBase::GetInitialState(EInitialDoorState &initial_state) {}

// 0x002cbb78: CDoorBase::SetInitialState (120 bytes)
void CDoorBase::SetInitialState(const EInitialDoorState &initial_state) {
    switch (initial_state) {
    case IDS_CLOSED:
        m_fPercentOpen = 0.0f;
        m_eDoorState = DSCLOSED;
        flags.m_bLocked = false;
        break;
    case IDS_OPEN:
        m_fPercentOpen = 0.0f;
        m_eDoorState = DSOPEN;
        flags.m_bLocked = false;
        break;
    case IDS_LOCKED:
        m_fPercentOpen = 0.0f;
        m_eDoorState = DSCLOSED;
        flags.m_bLocked = true;
        break;
    default:
        ZDebugBreak();
        break;
    }
}

// 0x002cbbf0: CDoor::GetInitialState (24 bytes)
void CDoor::GetInitialState(EInitialDoorState &initial_state) {
    CDoorBase::GetInitialState(initial_state);
}

// 0x002cbc08: CDoor::SetInitialState (24 bytes)
void CDoor::SetInitialState(const EInitialDoorState &initial_state) {
    CDoorBase::SetInitialState(initial_state);
}

// 0x002cbc20: CMultiDoor::GetBaseGeom (8 bytes)
ZGEOM &CMultiDoor::GetBaseGeom() const {
    return *m_pBaseGeom;
}

// 0x002cbc28: CMultiDoor::GetBaseEvent (8 bytes)
ZEventBase *CMultiDoor::GetBaseEvent() const {
    return const_cast<ZEventBase *>(static_cast<const ZEventBase *>(this));
}

// 0x002cbc30: CMultiDoor::GetInitialState (24 bytes)
void CMultiDoor::GetInitialState(EInitialDoorState &initial_state) {
    CDoorBase::GetInitialState(initial_state);
}

// 0x002cbc48: CMultiDoor::SetInitialState (24 bytes)
void CMultiDoor::SetInitialState(const EInitialDoorState &initial_state) {
    CDoorBase::SetInitialState(initial_state);
}

// 0x002cbc60: ZOpeningBase::ZOpeningBase (28 bytes)
ZOpeningBase::ZOpeningBase() {
    m_nReferenceAxis = UNSET_REFERENCE_AXIS;
    m_ExitIndices = NO_EXIT_INDEX;
}

// 0x002cbc7c: ZOpeningBase::~ZOpeningBase (16 bytes)
ZOpeningBase::~ZOpeningBase() {}

// 0x002cbc8c: ZOpeningBase::~ZOpeningBase (16 bytes)

// 0x002cbc9c: ZOpeningBase::~ZOpeningBase (32 bytes)

// 0x002cbcbc: ZOpeningBase::Init (36 bytes)
void ZOpeningBase::Init() {
    FindReferenceNormal();
}

// 0x002cbce0: ZOpeningBase::Init2 (36 bytes)
void ZOpeningBase::Init2() {
    FindGates();
}

// 0x002cbd04: ZOpeningBase::AdjustOpenness (196 bytes)
void ZOpeningBase::AdjustOpenness(float fPct, float fInsulation) {
    if (fPct < 0.0f) {
        fPct = -fPct;
    }
    if (!g_pSysInterface->m_pSoundDll) {
        return;
    }
    ZROOM *pRoom = GetBaseGeom().m_pBaseGeom->GetOwnerRoom();
    if (fInsulation < 1.0f) {
        fPct = (1.0f - fInsulation) + fPct * fInsulation;
    }
    if (m_ExitIndices != NO_EXIT_INDEX) {
        g_pSysInterface->m_pSoundDll->AdjustExit(pRoom, m_ExitIndices, fPct);
    }
}

// 0x002cbdc8: ZOpeningBase::FindReferenceNormal (164 bytes)
void ZOpeningBase::FindReferenceNormal() {
    if (m_nReferenceAxis == UNSET_REFERENCE_AXIS) {
        m_nReferenceAxis = 0;
        float size[3];
        GetBaseGeom().GetSize(size);
        if (size[1] < size[m_nReferenceAxis])
            m_nReferenceAxis = 1;
        if (size[2] < size[m_nReferenceAxis])
            m_nReferenceAxis = 2;
    }
    FindRootNormal();
}

// 0x002cbe6c: ZWindowNormal::FindRootNormal (108 bytes)
void ZWindowNormal::FindRootNormal() {
    float *rootNormal = m_vRootNormal;
    const float *refNormal = m_vRefNormal[m_nReferenceAxis];
    float x = refNormal[0];
    float y = refNormal[1];
    float z = refNormal[2];
    rootNormal[0] = x;
    rootNormal[1] = y;
    rootNormal[2] = z;
    GetBaseGeom().GetRootVect(rootNormal);
    vnorm(rootNormal);
}

// 0x002cbed8: CDoor::FindRootNormal (108 bytes)
void CDoor::FindRootNormal() {
    float *rootNormal = m_vRootNormal;
    const float *refNormal = m_vRefNormal[m_nReferenceAxis];
    float x = refNormal[0];
    float y = refNormal[1];
    float z = refNormal[2];
    rootNormal[0] = x;
    rootNormal[1] = y;
    rootNormal[2] = z;
    GetBaseGeom().GetRootVect(rootNormal);
    vnorm(rootNormal);
}

// 0x002cbf44: CMultiDoor::FindRootNormal (108 bytes)
void CMultiDoor::FindRootNormal() {
    float *rootNormal = m_vRootNormal;
    const float *refNormal = m_vRefNormal[m_nReferenceAxis];
    float x = refNormal[0];
    float y = refNormal[1];
    float z = refNormal[2];
    rootNormal[0] = x;
    rootNormal[1] = y;
    rootNormal[2] = z;
    GetBaseGeom().GetRootVect(rootNormal);
    vnorm(rootNormal);
}

// 0x002cbfb0: ZOpeningBase::FindGates (576 bytes)
void ZOpeningBase::FindGates() {
    m_ExitIndices = NO_EXIT_INDEX;
    g_pEngineData->UnlockMinMax();
    GetBaseGeom().m_pBaseGeom->CalcMaxMin();
    g_pEngineData->LockMinMax();
    M33 mBox;
    mreset(mBox);
    V3 vSize;
    V3 vCen;
    V3 s0;
    v3copy(vSize, GetBaseGeom().m_pBaseGeom->m_vSize);
    v3copy(vCen, GetBaseGeom().m_pBaseGeom->m_vCen);
    vscalar(s0, vSize, 2.0f);
    if (m_vRefNormal[m_nReferenceAxis][0] != 0.0f) {
        vSize[0] += 10.0f;
    } else if (m_vRefNormal[m_nReferenceAxis][1] != 0.0f) {
        vSize[1] += 10.0f;
    } else {
        vSize[2] += 10.0f;
    }
    GetBaseGeom().GetRootMatPos(mBox, vCen);
    ZROOM *pRoom = GetBaseGeom().m_pBaseGeom->GetOwnerRoom();
    uint16 ExitIndices[16];
    char szDebugText[128];
    uint32 lNumExits = pRoom->GetExitsIndicesInsideBox(ExitIndices, 16, mBox, vCen, vSize);
    for (uint32 i = 0; i != lNumExits; i++) {
        const ZROOM::ZExit *pExit = pRoom->GetExit(ExitIndices[i]);
        const bool bConnected = (pExit->m_lControl >> 1) & 1;
        if (bConnected && !pExit->IsDynamic() && m_ExitIndices == NO_EXIT_INDEX) {
            m_ExitIndices = ExitIndices[i];
        }
    }
}

// 0x002cc1f0: ZWindowNormal::RegisterMessages (8 bytes)
void ZWindowNormal::RegisterMessages() {}

// 0x002cc1f8: ZWindowNormal::Init (24 bytes)
void ZWindowNormal::Init() {
    ZOpeningBase::Init();
}

// 0x002cc210: ZWindowNormal::Init2 (44 bytes)
void ZWindowNormal::Init2() {
    ZOpeningBase::Init2();
    RegisterMessages();
}

// 0x002cc23c: ZWindowNormal::PostInit2 (232 bytes)
void ZWindowNormal::PostInit2() {
    bool bBaseOpen = false;
    float fInsulation = 1.0f;
    CDoor *pDoor = static_cast<CDoor *>(GetBaseGeom().GetEventData("SingleDoor"));
    if (pDoor) {
        CDoorBase *pBase = pDoor;
        bBaseOpen = pBase->m_eDoorState == DSOPEN;
        fInsulation = pBase->m_fSoundInsulation;
    } else {
        CMultiDoor *pMultiDoor = static_cast<CMultiDoor *>(GetBaseGeom().GetEventData("MultiDoor"));
        if (pMultiDoor) {
            CDoorBase *pBase = pMultiDoor;
            bBaseOpen = pBase->m_eDoorState == DSOPEN;
            fInsulation = pBase->m_fSoundInsulation;
        }
    }
    if (m_bClosed && !bBaseOpen) {
        AdjustOpenness(0.0f, fInsulation);
    } else {
        AdjustOpenness(1.0f, fInsulation);
    }
}

// 0x002cc324: ZWindowNormal::Command (76 bytes)
int32 ZWindowNormal::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgAdjustOpenness) {
        AdjustOpenness(*static_cast<float *>(pData), 1.0f);
    }
    return 0;
}

// 0x002cc370: CDoorBase::ExpandBounds (512 bytes)
void CDoorBase::ExpandBounds(float *mMat, float *vCen, float *vSize, ZBaseGeom *pBaseGeom) {
    FindReferenceNormal();
    CreateAnimations(m_eDoorType);
    CalcSizes();
    DeleteAnimations();
    V3 v1;
    V3 v2;
    V3 v3;
    V3 v4;
    v3add(v1, m_vOpenNegCen, m_vOpenSize);
    v3sub(v2, m_vOpenNegCen, m_vOpenSize);
    v3add(v3, m_vOpenPosCen, m_vOpenSize);
    v3sub(v4, m_vOpenPosCen, m_vOpenSize);
    vmax(v1, v3);
    vmin(v2, v4);
    v3add(vCen, v1, v2);
    vscalar(vCen, 0.5f);
    v3sub(vSize, v1, v2);
    vscalar(vSize, 0.5f);
    vabs(vSize);
    M33 mStartMat;
    quattomat(mStartMat, m_qStartMat);
    mcpy(mMat, mStartMat);
    GetBaseGeom().GetRootMatPos(mMat, vCen);
    mcpy(mMat, mStartMat);
}

// 0x002cc570: CDoorBase::VerifyCollision (208 bytes)
void CDoorBase::VerifyCollision(ZBaseGeom *pBaseGeom) {
    char szDebugText[128];
    ZBaseGeom *pColiObject = FindColiObject(pBaseGeom);
    uint32 lCurPrim = pColiObject->GetPrimHandle();
    do {
        if (g_pRenderDll->m_pPrimControl->GetPrimColiBits(lCurPrim) & 0x20) {
            int32 iNumVerts = g_pRenderDll->m_pPrimControl->GetNumEntries(lCurPrim, PRIMDATA_VERTICES);
            if (iNumVerts >= 0x101) {
                pColiObject->SetControl(0, COLIMASK_Sight);
            } else if (iNumVerts >= 0x81) {
                return;
            }
        }
        lCurPrim = g_pRenderDll->m_pPrimControl->GetSubPrim(lCurPrim, 1);
    } while (lCurPrim);
}

// 0x002cc640: CDoorBase::CDoorBase (560 bytes)
CDoorBase::CDoorBase() : m_DoorParts(4, 1) {
    m_fPercentOpen = 0.0f;
    m_eDoorState = DSCLOSED;
    m_eSoundState = SSDEFAULT;
    flags.m_bAutoClose = true;
    m_pProtectors = 0;

    flags.m_bHitmanOperator = false;
    m_sndOpen = 0;
    m_sndClose = 0;
    m_sndClosed = 0;
    m_sndOpened = 0;
    m_sndOpenLoop = 0;
    m_sndCloseLoop = 0;
    m_eStartSoundState = PARALLEL;
    m_eStopSoundState = SERIAL;
    m_pAction = 0;
    m_fOpenTime = 0.1f;
    m_szKeyCard = 0;
    m_iPathfinderDoorKeyMask = 0;
    flags.m_bLocked = false;
    flags.m_bSyncSoundWithAnim = false;
    m_rFirstSound = 0;
    m_rSecondSound = 0;
    m_rThirdSound = 0;
    m_fPickLockProgress = 0.0f;
    m_fSoundInsulation = 1.0f;
    flags.m_bBeingLockpicked = false;

    flags.m_bIgnoreBlockingObject = false;

    m_rKeyCardReader = 0;
    m_rKeyCardReader2 = 0;
    m_rLinkedDoor = 0;

    m_fPauseEnd = 0.0f;
    flags.m_bOpenedByShot = false;
    flags.m_bOpenSlow = false;
    flags.m_bHitmanSneaking = false;
    m_fSwingStartTime = 0.0f;

    for (int i = 0; i < 3; i++) {
        m_NearbyUser[i].Reset();
    }
}

// 0x002cc870: CDoorBase::~CDoorBase (172 bytes)
CDoorBase::~CDoorBase() {
    delete m_pProtectors;
}

// 0x002cc91c: CDoorBase::~CDoorBase (172 bytes)

// 0x002cc9c8: CDoorBase::~CDoorBase (176 bytes)

// 0x002cca78: CDoorBase::DeleteAnimations (124 bytes)
void CDoorBase::DeleteAnimations() {
    if (&m_DoorParts) {
        RefRun run;
        (&m_DoorParts)->RunInitNxtRef(&run);
        for (;;) {
            SDoorPart *part = reinterpret_cast<SDoorPart *>((&m_DoorParts)->RunNxtRefPtr(&run));
            if (!part)
                break;
            delete part->pAnimation;
        }
    }
    m_DoorParts.Clear();
}

// 0x002ccaf4: CDoorBase::End (20 bytes)
void CDoorBase::End() {
    DeleteAnimations();
}

// 0x002ccb08: CDoorBase::FindColiObject (416 bytes)
ZBaseGeom *CDoorBase::FindColiObject(ZBaseGeom *pBaseGeom) {
    if (!IsGeomType<ZGROUP>(pBaseGeom)) {
        return pBaseGeom;
    }
    ZGROUP *pGroup = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom);
    ZBaseGeom *pMax = 0;
    float fMaxSize = 0.0f;
    ZBaseGeom *pBase = pGroup->m_pGroupFirst;
    for (; pBase; pBase = pBase->Next()) {
        if (pBase->m_lControl & COLIMASK_Sight) {
            V3 vSize;
            char szDebugText[128];
            pBase->GetSize(vSize);
            float fSize = vSize[0] * vSize[1] * vSize[2];
            if (fMaxSize < fSize) {
                fMaxSize = fSize;
                pMax = pBase;
            }
        }
    }
    if (!pMax) {
        return 0;
    }
    for (pBase = pGroup->m_pGroupFirst; pBase; pBase = pBase->Next()) {
        if (pBase == pMax)
            continue;
        if (!(pBase->m_lControl & COLIMASK_Sight))
            continue;
        if (stristr(BaseGeomName(pBase), "glas"))
            continue;
        if (stristr(BaseGeomName(pBase), "shatter"))
            continue;
        pBase->SetControl(0, COLIMASK_Sight);
    }
    return pMax;
}

// 0x002ccca8: CDoorBase::CalcSizes (768 bytes)
void CDoorBase::CalcSizes() {
    V3 cClosed;
    V3 cPos;
    V3 cNeg;
    V3 sClosed;
    V3 sPos;
    V3 sNeg;
    V3 vMin0;
    V3 vMin1;
    V3 vMax0;
    V3 vMax1;
    M33 mStartMat;

    GetBaseGeom().GetRootTM(mStartMat, m_vStartPos);
    mattoquat(m_qStartMat, mStartMat);

    const float *pStartPos = m_vStartPos;
    v3copy(vMin0, pStartPos);

    CalcBox(0.0f, cClosed, sClosed);
    vadd(vMax0, cClosed, sClosed);
    vsub(vMin0, cClosed, sClosed);

    CalcBox(1.0f, cPos, sPos);
    vadd(vMax1, cPos, sPos);
    vmax(vMax1, vMax0);
    vsub(vMin1, cPos, sPos);
    vmin(vMin1, vMin0);

    float *pPosCen = m_vOpenPosCen;
    vadd(pPosCen, vMax1, vMin1);
    vscalar(pPosCen, 0.5f);
    float *pSize = m_vOpenSize;
    vsub(pSize, vMax1, vMin1);
    vscalar(pSize, 0.5f);

    CalcBox(-1.0f, cNeg, sNeg);
    vadd(vMax1, cNeg, sNeg);
    vmax(vMax1, vMax0);
    vsub(vMin1, cNeg, sNeg);
    vmin(vMin1, vMin0);

    float *pNegCen = m_vOpenNegCen;
    vadd(pNegCen, vMax1, vMin1);
    vscalar(pNegCen, 0.5f);
}

// 0x002ccfa8: CDoorBase::Init2 (172 bytes)
void CDoorBase::Init2() {
    ZOpeningBase::Init2();
    AdjustOpenness(m_fPercentOpen, m_fSoundInsulation);
    if (m_eDoorState != DSOPEN) {
        CloseGates();
    } else {
        AdjustOpenness(1.0f, m_fSoundInsulation);
    }
    GetBaseGeom().GetRootPoint(m_vOpenPosCen);
    GetBaseGeom().GetRootPoint(m_vOpenNegCen);
}

// 0x002cd054: CDoorBase::PostInit2 (296 bytes)
void CDoorBase::PostInit2() {
    if (m_pAction || flags.m_bHideAction)
        return;
    ZEventBase *pEv = GetBaseGeom().FindEvent("Action");
    if (pEv) {
        ZAction *pFound = static_cast<ZAction *>(pEv)->FindAction(0, 0, AT_OPERATEDOOR, 0);
        m_pAction = pFound;
    }
    if (!flags.m_bHideAction && !m_pAction) {
        const char *szActionName = "AllLevels/Actions/OperateDoor";
        m_pAction = ZAction::AddAction(&GetBaseGeom(), szActionName, szActionName,
            AT_OPERATEDOOR, s_msgOperateDoor, 0, 400, 0);
    }
    GetBaseGeom().SetMoving(true);
}

// 0x002cd17c: CDoorBase::LoadObject (1020 bytes)
void CDoorBase::LoadObject(IInputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        uint32 nVal = 0;
        int32 nsVal = 0;
        bool bVal = false;
        stream.Exchange("m_fPercentOpen", m_fPercentOpen);
        stream.Exchange("m_fOpenTime", m_fOpenTime);
        stream.Exchange("m_fNormalOpenTime", m_fNormalOpenTime);
        stream.Exchange("m_fSlowOpenTime", m_fSlowOpenTime);
        stream.Exchange("m_fSwingStartTime", m_fSwingStartTime);
        stream.Exchange("m_fPickLockProgress", m_fPickLockProgress);
        stream.Exchange("m_fPauseEnd", m_fPauseEnd);
        stream.Exchange("m_rFirstSound", m_rFirstSound);
        stream.Exchange("m_rSecondSound", m_rSecondSound);
        stream.Exchange("m_rThirdSound", m_rThirdSound);
        stream.Exchange("m_bBeingLockpicked", bVal);
        flags.m_bBeingLockpicked = bVal;
        stream.Exchange("m_bHitmanOperator", bVal);
        flags.m_bHitmanOperator = bVal;
        stream.Exchange("m_bLocked", bVal);
        flags.m_bLocked = bVal;
        stream.Exchange("m_bIgnoreBlockingObject", bVal);
        flags.m_bIgnoreBlockingObject = bVal;
        stream.Exchange("m_bOpenedByShot", bVal);
        flags.m_bOpenedByShot = bVal;
        stream.Exchange("m_bOpenSlow", bVal);
        flags.m_bOpenSlow = bVal;
        stream.Exchange("m_bHitmanSneaking", bVal);
        flags.m_bHitmanSneaking = bVal;
        stream.Exchange("m_bAutoClose", bVal);
        flags.m_bAutoClose = bVal;
        stream.Exchange("m_lOpenedDirection", nsVal);
        m_lOpenedDirection = nsVal;
        stream.Exchange("m_eDoorState", nVal);
        m_eDoorState = (EDoorState)nVal;
        stream.Exchange("m_eSoundState", nVal);
        m_eSoundState = (ESoundState)nVal;
        stream.Exchange("m_eLockPickable", nVal);
        m_eLockPickable = (ELockPickable)nVal;
        for (int32 i = 0; i < 3; i++) {
            stream.Exchange("time", m_NearbyUser[i].time);
            stream.Exchange("actor", m_NearbyUser[i].actor);
            bool booltype;
            stream.Exchange("direction", booltype);
            m_NearbyUser[i].direction = booltype;
            stream.Exchange("keepDoorOpen", booltype);
            m_NearbyUser[i].keepDoorOpen = booltype;
        }
    }
}

// 0x002cd578: CDoorBase::SaveObject (1372 bytes)
void CDoorBase::SaveObject(IOutputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        bool booltype;
        bool bBeingLockpicked;
        bool bHitmanOperator;
        bool bLocked;
        bool bIgnoreBlockingObject;
        bool bOpenedByShot;
        bool bOpenSlow;
        bool bHitmanSneaking;
        bool bAutoClose;
        uint32 nVal = 0;
        int32 nsVal = 0;
        ExchangeField(stream, "m_fPercentOpen", m_fPercentOpen);
        ExchangeField(stream, "m_fOpenTime", m_fOpenTime);
        ExchangeField(stream, "m_fNormalOpenTime", m_fNormalOpenTime);
        ExchangeField(stream, "m_fSlowOpenTime", m_fSlowOpenTime);
        ExchangeField(stream, "m_fSwingStartTime", m_fSwingStartTime);
        ExchangeField(stream, "m_fPickLockProgress", m_fPickLockProgress);
        ExchangeField(stream, "m_fPauseEnd", m_fPauseEnd);
        ExchangeField(stream, "m_rFirstSound", m_rFirstSound);
        ExchangeField(stream, "m_rSecondSound", m_rSecondSound);
        ExchangeField(stream, "m_rThirdSound", m_rThirdSound);
        bBeingLockpicked = flags.m_bBeingLockpicked;
        ExchangeField(stream, "m_bBeingLockpicked", bBeingLockpicked);
        bHitmanOperator = flags.m_bHitmanOperator;
        ExchangeField(stream, "m_bHitmanOperator", bHitmanOperator);
        bLocked = flags.m_bLocked;
        ExchangeField(stream, "m_bLocked", bLocked);
        bIgnoreBlockingObject = flags.m_bIgnoreBlockingObject;
        ExchangeField(stream, "m_bIgnoreBlockingObject", bIgnoreBlockingObject);
        bOpenedByShot = flags.m_bOpenedByShot;
        ExchangeField(stream, "m_bOpenedByShot", bOpenedByShot);
        bOpenSlow = flags.m_bOpenSlow;
        ExchangeField(stream, "m_bOpenSlow", bOpenSlow);
        bHitmanSneaking = flags.m_bHitmanSneaking;
        ExchangeField(stream, "m_bHitmanSneaking", bHitmanSneaking);
        bAutoClose = flags.m_bAutoClose;
        ExchangeField(stream, "m_bAutoClose", bAutoClose);
        nsVal = m_lOpenedDirection;
        ExchangeField(stream, "m_lOpenedDirection", nsVal);
        nVal = m_eDoorState;
        ExchangeField(stream, "m_eDoorState", nVal);
        nVal = m_eSoundState;
        ExchangeField(stream, "m_eSoundState", nVal);
        nVal = m_eLockPickable;
        ExchangeField(stream, "m_eLockPickable", nVal);
        for (int32 i = 0; i < 3; i++) {
            stream.Exchange("time", m_NearbyUser[i].time);
            stream.Exchange("actor", m_NearbyUser[i].actor);
            booltype = m_NearbyUser[i].direction;
            stream.Exchange("direction", booltype);
            booltype = m_NearbyUser[i].keepDoorOpen;
            stream.Exchange("keepDoorOpen", booltype);
        }
    }
}

// 0x002cdad4: CDoorBase::OpenGates (136 bytes)
void CDoorBase::OpenGates() {
    ZROOM *room = GetBaseGeom().m_pBaseGeom->GetOwnerRoom();
    if (m_bNotifyGate && m_ExitIndices != NO_EXIT_INDEX) {
        ZROOM::ZExit *exit = &room->m_pExits[m_ExitIndices];
        exit->m_lControl &= ~ZROOM::ZExit::EXIT_CLOSED;
        ZROOM::ZExit *neighborExit = &exit->m_pNeighbor->m_pExits[exit->m_lNeighborExitIndex];
        neighborExit->m_lControl &= ~ZROOM::ZExit::EXIT_CLOSED;
    }
}

// 0x002cdb5c: CDoorBase::CloseGates (156 bytes)
void CDoorBase::CloseGates() {
    ZROOM *room = GetBaseGeom().m_pBaseGeom->GetOwnerRoom();
    if (m_bNotifyGate && m_ExitIndices != NO_EXIT_INDEX) {
        ZROOM::ZExit *exit = &room->m_pExits[m_ExitIndices];
        exit->m_lControl |= ZROOM::ZExit::EXIT_CLOSED;
        ZROOM::ZExit *neighborExit = &exit->m_pNeighbor->m_pExits[exit->m_lNeighborExitIndex];
        neighborExit->m_lControl |= ZROOM::ZExit::EXIT_CLOSED;
    }
    AdjustOpenness(0.0f, m_fSoundInsulation);
}

// 0x002cdbf8: CDoorBase::AddDoorPart (432 bytes)
void CDoorBase::AddDoorPart(EDoorType eDoorType, REF rPart) {
    char szDebugText[128];
    ZGeomBuffer *buffer = ZGeomBuffer::m_Instance;
    ZBaseGeom *base = buffer->GeomRefToBasePtr(rPart);
    CDoorAnim **animation = reinterpret_cast<CDoorAnim **>(m_DoorParts.Add(rPart));
    ZBaseGeom *collision = FindColiObject(base);
    switch (eDoorType) {
    case DT_MATPOSANIM:
        if (base->m_pExtraGeom && base->m_pExtraGeom->GetChunkData(0x4b455953)) {
            *animation = new CMatPosDoorAnim(base, collision);
            break;
        }
    case DT_NORMAL: {
        V3 normal;
        v3copy(normal, m_vRefNormal[m_nReferenceAxis]);
        GetBaseGeom().GetRootVect(normal);
        base->GetLocalVect(normal);
        *animation = new CSwingDoorAnim(base, collision, normal);
        break;
    }
    case DT_VERTANIM:
        ZDebugBreak();
    default:
        *animation = 0;
        break;
    }
    float duration = (*animation)->GetAnimationTime();
    m_fNormalOpenTime = ZMAX(m_fOpenTime, duration);
    m_fOpenTime = m_fNormalOpenTime;
    m_fSlowOpenTime = m_fOpenTime + m_fOpenTime;
}

// 0x002cdda8: CDoorBase::SetPercentOpen (232 bytes)
void CDoorBase::SetPercentOpen(float fPct) {
    if (fPct < -1.0f)
        fPct = -1.0f;
    if (fPct > 1.0f)
        fPct = 1.0f;
    m_fPercentOpen = fPct;
    if (m_rLinkedDoor) {
        GetBaseGeom().SendCommand(m_rLinkedDoor, s_msgGetLinkedDoorOpenPercentage, &m_fPercentOpen);
        fPct = m_fPercentOpen;
    }
    if (&m_DoorParts) {
        RefRun run;
        (&m_DoorParts)->RunInitNxtRef(&run);
        REF *rPart = (&m_DoorParts)->RunNxtRefPtr(&run);
        while (rPart) {
            CDoorAnim *pAnim = reinterpret_cast<SDoorPart *>(rPart)->pAnimation;
            pAnim->Animate(fPct);
            rPart = (&m_DoorParts)->RunNxtRefPtr(&run);
        }
    }
}

// 0x002cde90: CDoorBase::CalcBox (892 bytes)
void CDoorBase::CalcBox(float fPctOpen, float *c0, float *s0) {
    float fOldPercent = m_fPercentOpen;
    V3 vStartPos;
    M33 mStartMat;
    V3 s1;
    V3 c1;
    V3 vMin;
    V3 vMax;
    M33 m1;
    V3 UMin;
    V3 UMax;
    v3copy(vStartPos, GetBaseGeom().BaseGeom()->Pos());
    mcpy(mStartMat, GetBaseGeom().BaseGeom()->m_mMat);
    SetPercentOpen(fPctOpen);
    zmath::vset(UMin, 1.0e38f, 1.0e38f, 1.0e38f);
    zmath::vset(UMax, -1.0e38f, -1.0e38f, -1.0e38f);
    if (&m_DoorParts) {
        RefRun RRun;
        (&m_DoorParts)->RunInitNxtRef(&RRun);
        REF rPart = (&m_DoorParts)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZBaseGeom *pBase = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rPart);
            pBase->SetControl(BASEGEOM_InMovedList, 0);
            pBase->ForceCalcMaxMin();
            pBase->GetCen(c1);
            pBase->GetSize(s1);
            mreset(m1);
            v3add(vMax, c1, s1);
            v3sub(vMin, c1, s1);
            pBase->GetRootPoint(vMax);
            pBase->GetRootPoint(vMin);
            GetBaseGeom().Parent()->GetLocalPoint(vMin);
            GetBaseGeom().Parent()->GetLocalPoint(vMax);
            v3sub(vMax, vStartPos);
            vmtmul(vMax, mStartMat);
            v3sub(vMin, vStartPos);
            vmtmul(vMin, mStartMat);
            vmax(UMax, vMax);
            vmax(UMax, vMin);
            vmin(UMin, vMax);
            vmin(UMin, vMin);
            rPart = (&m_DoorParts)->RunNxtRef(&RRun);
        }
    }
    SetPercentOpen(fOldPercent);
    v3add(c0, UMax, UMin);
    v3sub(s0, UMax, UMin);
    vscalar(c0, 0.5f);
    vscalar(s0, 0.5f);
    vabs(s0);
}

// 0x002ce20c: CalcActorBoundingBox (904 bytes)
void CalcActorBoundingBox(ZLNKOBJ *pLnkObj, float *s) {
    M33 m0;
    V3 v0;
    V3 c[5];
    float fMaxX, fMinX;
    float fMaxY, fMinY;
    float fMaxZ, fMinZ;
    pLnkObj->GetRootTM(m0, v0);
    pLnkObj->GetBoneMatPos(m0, c[0], Animation::LLLeg);
    pLnkObj->GetRootPoint(c[0]);
    v3sub(c[0], v0);
    pLnkObj->GetBoneMatPos(m0, c[1], Animation::RAnkle);
    pLnkObj->GetRootPoint(c[1]);
    v3sub(c[1], v0);
    pLnkObj->GetBoneMatPos(m0, c[2], Animation::LLArm);
    pLnkObj->GetRootPoint(c[2]);
    v3sub(c[2], v0);
    pLnkObj->GetBoneMatPos(m0, c[3], Animation::RClavicle);
    pLnkObj->GetRootPoint(c[3]);
    v3sub(c[3], v0);
    pLnkObj->GetBoneMatPos(m0, c[4], Animation::RForeTwist1);
    pLnkObj->GetRootPoint(c[4]);
    v3sub(c[4], v0);
    fMaxX = c[0][0];
    for (int i = 1; i < 5; i++) {
        if (fMaxX < c[i][0])
            fMaxX = c[i][0];
    }
    fMaxY = c[0][1];
    for (int i = 1; i < 5; i++) {
        if (fMaxY < c[i][0])
            fMaxY = c[i][0];
    }
    fMaxZ = c[0][2];
    for (int i = 1; i < 5; i++) {
        if (fMaxZ < c[i][0])
            fMaxZ = c[i][0];
    }
    fMinX = c[0][0];
    for (int i = 1; i < 5; i++) {
        if (fMinX > c[i][0])
            fMinX = c[i][0];
    }
    fMinY = c[0][1];
    for (int i = 1; i < 5; i++) {
        if (fMinY > c[i][0])
            fMinY = c[i][0];
    }
    fMinZ = c[0][2];
    for (int i = 1; i < 5; i++) {
        if (fMinZ > c[i][0])
            fMinZ = c[i][0];
    }
    s[0] = (fMaxX - fMinX) * 0.5f;
    s[1] = (fMaxY - fMinY) * 0.5f;
    s[2] = (fMaxZ - fMinZ) * 0.5f;
    if (s[0] > 90.0f)
        s[0] = 90.0f;
    if (s[1] > 90.0f)
        s[1] = 90.0f;
    if (s[2] > 90.0f)
        s[2] = 90.0f;
}

// 0x002ce594: CDoorBase::BlockingObject (1428 bytes)
ZBaseGeom *CDoorBase::BlockingObject(int32 lDirection) {
    if (flags.m_bIgnoreBlockingObject)
        return 0;
    if (!lDirection)
        lDirection = m_lOpenedDirection;
    if (m_rLinkedDoor) {
        SLinkedDoorBlockQuery Query;
        Query.iDir = lDirection;
        GetBaseGeom().SendCommand(m_rLinkedDoor, s_msgIsLinkedDoorBlocked, &Query);
        if (Query.rBlocker)
            return ZGEOM::RefToPtr(Query.rBlocker)->m_pBaseGeom;
        return 0;
    }

    REFTAB32 rt;
    V3 s0;
    V3 c0;
    V3 v0;
    ZBaseGeom *pBaseGeoms[32];
    ZBaseGeom *pBaseGeoms2[32];
    M33 mStartMat;
    uint32 iNumGeoms;
    M33 m0;
    int n_PrimIdx;
    int n_HMidx;
    uint32 i;

    if (lDirection < 0) {
        v3copy(s0, m_vOpenSize);
        v3copy(c0, m_vOpenNegCen);
    } else {
        v3copy(s0, m_vOpenSize);
        v3copy(c0, m_vOpenPosCen);
    }
    vreset(v0);
    GetBaseGeom().GetRootPoint(v0);
    v3sub(c0, m_vStartPos);
    v3add(c0, c0, v0);
    quattomat(mStartMat, m_qStartMat);
    iNumGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(
        pBaseGeoms2, &pBaseGeoms2[32], GT_Groups, mStartMat, c0, s0, COLIMASK_Background | COLIMASK_NoWalk, false, true, true);
    if (iNumGeoms) {
        mcpy(m0, mStartMat);
        vscalar(&m0[6], s0[0]);
        vscalar(&m0[3], s0[1]);
        vscalar(&m0[0], s0[2]);
    }
    n_HMidx = -1;
    n_PrimIdx = 0;
    for (i = 0; i < iNumGeoms; i++) {
        ZBaseGeom *pGeom = static_cast<ZGROUP *>(pBaseGeoms2[i]->m_pExtraGeom)->m_pGroupFirst;
        for (; pGeom; pGeom = pGeom->Next()) {
            if (IsGeomType<ZActor>(pGeom)) {
                pBaseGeoms[n_PrimIdx] = pBaseGeoms2[i];
                n_PrimIdx++;
            } else if (IsGeomType<ZHitman3>(pGeom)) {
                n_HMidx = i;
            }
        }
    }
    if (n_HMidx >= 0)
        pBaseGeoms[n_PrimIdx++] = pBaseGeoms2[n_HMidx];
    for (i = 0; i < n_PrimIdx; i++) {
        ZBaseGeom *pGroup = static_cast<ZGROUP *>(pBaseGeoms[i]->m_pExtraGeom)->m_pGroupFirst;
        for (; pGroup; pGroup = pGroup->Next()) {
            if (!IsGeomType<ZLNKOBJ>(pGroup))
                continue;
            ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGroup->m_pExtraGeom);
            V3 p1;
            V3 s1;
            M33 m1;
            M33 mBoneMat;
            v3copy(p1, pLnkObj->m_pBoneModify->Center());
            if (IsGeomType<ZHitman3>(pLnkObj)) {
                zmath::vset(s1, 35.0f, 100.0f, 35.0f);
            } else if (IsGeomType<ZActor>(pLnkObj)) {
                ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pLnkObj);
                if (pActor->GetActorState() == ZActor::ACTORSTATE_AWAKE) {
                    zmath::vset(s1, 35.0f, 100.0f, 35.0f);
                } else if (pActor->m_pDragPerson->GetRef() || m_eDoorType == DT_NORMAL) {
                    CalcActorBoundingBox(pActor, s1);
                    pActor->GetBoneMatPos(mBoneMat, p1, PELVIS);
                } else {
                    continue;
                }
            } else {
                continue;
            }
            mreset(m1);
            pLnkObj->GetRootMat(m1);
            pLnkObj->GetRootPoint(p1);
            vscalar(&m1[6], s1[0]);
            vscalar(&m1[3], s1[1]);
            vscalar(&m1[0], s1[2]);
            if (rectBoxColi2(m1, p1, m0, c0))
                return pGroup;
        }
    }
    return 0;
}

// 0x002ceb28: CDoorBase::Open (112 bytes)
void CDoorBase::Open(int32 lDirection) {
    if (m_eDoorState != DSOPENING && m_eDoorState != DSOPEN) {
        m_lOpenedDirection = lDirection;
        m_eDoorState = DSOPENING;
        m_eSoundState = SSOPEN;
        GetBaseEvent()->ActivateFrameUpdate(false);
        OpenGates();
    }
}

// 0x002ceb98: CDoorBase::OpenSound (124 bytes)
void CDoorBase::OpenSound() {
    StopSound(m_rFirstSound);
    StopSound(m_rSecondSound);
    switch (m_eStartSoundState) {
    case SERIAL:
        m_rFirstSound = PlaySound(m_sndOpen);
        break;
    case PARALLEL:
        m_rFirstSound = PlaySound(m_sndOpen);
        m_rSecondSound = PlaySound(m_sndOpenLoop);
        break;
    }
}

// 0x002cec14: CDoorBase::Close (108 bytes)
void CDoorBase::Close() {
    if (m_eDoorState != DSCLOSING && m_eDoorState != DSCLOSED) {
        m_eDoorState = DSCLOSING;
        m_eSoundState = SSCLOSE;
        UnPause();
        GetBaseEvent()->ActivateFrameUpdate(false);
    }
}

// 0x002cec80: CDoorBase::CloseSound (124 bytes)
void CDoorBase::CloseSound() {
    StopSound(m_rFirstSound);
    switch (m_eStartSoundState) {
    case SERIAL:
        m_rFirstSound = PlaySound(m_sndClose);
        break;
    case PARALLEL:
        StopSound(m_rSecondSound);
        m_rFirstSound = PlaySound(m_sndClose);
        m_rSecondSound = PlaySound(m_sndCloseLoop);
        break;
    }
}

// 0x002cecfc: CDoorBase::OnClosed (268 bytes)
void CDoorBase::OnClosed() {
    m_eDoorState = DSCLOSED;
    GetBaseEvent()->DeactivateFrameUpdate();
    if (m_rKeyCardReader) {
        GetBaseGeom().SendCommand(m_rKeyCardReader, s_msgDoorClosed, 0);
    }
    if (m_rKeyCardReader2) {
        GetBaseGeom().SendCommand(m_rKeyCardReader2, s_msgDoorClosed, 0);
    }
    AUDIOREF sound = m_sndClosed;
    if (sound) {
        switch (m_eStopSoundState) {
        case SERIAL:
            StopSound(m_rFirstSound);
            StopSound(m_rSecondSound);
            sound = m_sndClosed;
        case PARALLEL:
            m_rThirdSound = PlaySound(sound);
            break;
        }
    }
    CloseGates();
}

// 0x002cee08: CDoorBase::OnOpened (200 bytes)
void CDoorBase::OnOpened() {
    AUDIOREF sound = m_sndOpened;
    if (sound) {
        switch (m_eStopSoundState) {
        case SERIAL:
            StopSound(m_rFirstSound);
            StopSound(m_rSecondSound);
            m_rThirdSound = PlaySound(m_sndOpened);
            break;
        case PARALLEL:
            m_rThirdSound = PlaySound(sound);
            break;
        }
    }
    if (flags.m_bAutoClose) {
        m_fOpenTime = m_fNormalOpenTime;
        m_eDoorState = DSCLOSEWAIT;
        SetPause(5.0f);
    } else {
        m_eDoorState = DSOPEN;
        GetBaseEvent()->DeactivateFrameUpdate();
    }
}

// 0x002ceed0: CDoorBase::CanOpen (8 bytes)
bool CDoorBase::CanOpen(ZGEOM *pOperator) {
    return true;
}

// 0x002ceed8: CDoorBase::CanClose (108 bytes)
bool CDoorBase::CanClose(ZGEOM *pOperator) {
    if (KeepDoorOpen()) {
        return false;
    }
    ZBaseGeom *pBlock = BlockingObject(0);
    if (!pBlock || (pOperator && pBlock == pOperator->m_pBaseGeom)) {
        return true;
    }
    return false;
}

// 0x002cef44: CDoorBase::CanLockUnlock (136 bytes)
bool CDoorBase::CanLockUnlock(ZGEOM *pOperator) {
    if (!IsGeomType<ZHitman3>(pOperator)) {
        return true;
    }
    const char *pKeyCard = m_szKeyCard;
    if (!pKeyCard) {
        return false;
    }
    return IsItemInInventory(pOperator, pKeyCard, false) != 0;
}

// 0x002cefcc: CDoorBase::RequestOpen (1164 bytes)
bool CDoorBase::RequestOpen(ZGEOM *pOperator) {
    V3 vOperatorPos;
    vsetzero(vOperatorPos);
    int lDirection;
    if (pOperator) {
        if (!CanOpen(pOperator)) {
            return false;
        }
        pOperator->GetRootPoint(vOperatorPos);
    }
    if (flags.m_bBeingLockpicked) {
        REF rHitman = g_pGameData->GetPlayer(0)->GetRef();
        GetBaseGeom().SendCommand(rHitman, s_msgPicklockStop, 0);
    }
    GetBaseGeom().GetLocalPoint(vOperatorPos);
    const float *pCen = GetBaseGeom().BaseGeom()->Cen();
    vsub(vOperatorPos, pCen, vOperatorPos);
    float fDot = ZDot(vOperatorPos, m_vRefNormal[m_nReferenceAxis]);
    if (flags.m_bOpenedByShot) {
        flags.m_bOpenedByShot = false;
        m_fOpenTime = m_fNormalOpenTime * 0.5f;
    } else {
        SetupVariableArcordingToHitman(pOperator);
    }
    switch (m_eDoorState) {
    case DSOPEN:
    case DSOPENING:
        return true;
    case DSCLOSED:
    case DSCLOSING: {
        if (m_eDoorState == DSCLOSED) {
            switch (m_eOpenDirection) {
            case AWAY:
            default:
                lDirection = fDot < 0.0f ? -1 : 1;
                break;
            case TOWARDS:
                lDirection = fDot < 0.0f ? 1 : -1;
                break;
            case _IN:
                lDirection = 1;
                break;
            case _OUT:
                lDirection = -1;
                break;
            }
            if (static_cast<uint32>(m_eOpenDirection) < 2 && BlockingObject(lDirection) && !BlockingObject(-lDirection)) {
                lDirection = -lDirection;
            }
        } else {
            lDirection = m_fPercentOpen < 0.0f ? -1 : 1;
        }
        if (pOperator && IsGeomType<ZHitman3>(pOperator)) {
            flags.m_bHitmanOperator = true;
        } else {
            flags.m_bHitmanOperator = false;
        }
        Open(lDirection);
        if (!m_pProtectors || !m_pProtectors->Count()) {
            return true;
        }
        ZMSG msgProtectedOpen = g_pEngineData->RegisterZMsg("DoorProtectOpen", 0, 0, 0);
        REF rBaseGeom = GetBaseGeom().GetRef();
        bool bMayOpen = false;
        REFTAB32 rt0;
        RefRun RRun;
        if (m_pProtectors) {
            m_pProtectors->RunInitNxtRef(&RRun);
            REF rProtector = m_pProtectors->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                rt0.Add(rProtector);
                rProtector = m_pProtectors->RunNxtRef(&RRun);
            }
        }
        rt0.RunInitNxtRef(&RRun);
        REF rProtector = rt0.RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            zmsg_doorprotectopen message;
            message.rBaseGeom = rBaseGeom;
            message.rOperator = pOperator->GetRef();
            GetBaseGeom().SendCommand(rProtector, msgProtectedOpen, &message);
            bMayOpen = m_eDoorState == DSOPENING;
            rProtector = rt0.RunNxtRef(&RRun);
        }
        if (bMayOpen) {
            return false;
        }
        return true;
    }
    case DSCLOSEWAIT:
        SetPause(5.0f);
        return true;
    }
    return true;
}

// 0x002cf458: CDoorBase::RequestClose (144 bytes)
bool CDoorBase::RequestClose(ZGEOM *pOperator) {
    if (!CanClose(pOperator)) {
        return false;
    }
    UnPause();
    SetupVariableArcordingToHitman(pOperator);
    switch (m_eDoorState) {
    case DSOPEN:
    case DSOPENING:
    case DSCLOSEWAIT:
        Close();
        return true;
    case DSCLOSED:
    case DSCLOSING:
        return false;
    default:
        return false;
    }
}

// 0x002cf4e8: CDoorBase::SetupVariableArcordingToHitman (276 bytes)
void CDoorBase::SetupVariableArcordingToHitman(ZGEOM *pOperator) {
    if (pOperator && IsGeomType<ZHitman3>(pOperator)) {
        ZHitman3 *pHitman = static_cast<ZHitman3 *>(g_pGameData->GetPlayer(0));
        if (pHitman->IsSneaking()) {
            flags.m_bOpenSlow = true;
            m_fOpenTime = m_fSlowOpenTime;
            flags.m_bHitmanSneaking = true;
            return;
        }
        if (!pHitman->IsRunning() && !pHitman->ActionRun()) {
            flags.m_bOpenSlow = true;
            m_fOpenTime = m_fSlowOpenTime;
            flags.m_bHitmanSneaking = false;
            return;
        }
    }
    flags.m_bOpenSlow = false;
    m_fOpenTime = m_fNormalOpenTime;
    flags.m_bHitmanSneaking = false;
}

// 0x002cf5fc: CDoorBase::StopSound (84 bytes)
void CDoorBase::StopSound(REF rSound) {
    if (rSound) {
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSound);
        if (pSound) {
            delete pSound;
        }
    }
}

// 0x002cf650: CDoorBase::PlaySound (644 bytes)
SREF CDoorBase::PlaySound(AUDIOREF rSound) {
    if (!g_pSysInterface->m_pSoundDll)
        return 0;
    ZGROUP *pGroup = GetBaseGeom().Parent();
    if (rSound) {
        M33 m0;
        V3 p0;
        bool bHitmanOpening = false;
        SREF rSoundObj = 0;
        GetBaseGeom().GetMatPos(m0, p0);
        rSoundObj = pGroup->AddSound3d(m0, p0, rSound, eAudioEvent_DOOR, GetBaseGeom().GetRef(), 0);
        ZSoundObject *pSnd = g_pEngineData->SRefToPtr(rSoundObj);
        if (pSnd) {
            pSnd->ChangeCon(SOUNDCON_IgnoreOcclusion, 0);
            pSnd->AddNotifyTarget(GetBaseGeom().GetRef());
            if (flags.m_bHitmanOperator) {
                if (m_eDoorState == DSOPENING) {
                    bHitmanOpening = true;
                    V3 vPos;
                    vsetzero(vPos);
                    v3copy(pSnd->m_vLocalPos, vPos);
                    pSnd->ChangeCon(SOUNDCON_ListenerRelative, 0);
                }
                if (flags.m_bOpenSlow) {
                    if (flags.m_bHitmanSneaking) {
                        pSnd->SetVolumeAttenuation(pSnd->m_fVolumeAttenuation[0] / 6.0f, 0);
                    } else {
                        pSnd->SetVolumeAttenuation(pSnd->m_fVolumeAttenuation[0] / 3.0f, 0);
                    }
                }
            }
            if (bHitmanOpening)
                return rSoundObj;
            ZGEOM *pPlayer = g_pSysInterface->m_pSoundDll->GetPlayerListener();
            if (pPlayer) {
                ZROOM *pPlayerRoom = pPlayer->m_pBaseGeom->GetOwnerRoom();
                ZROOM *pDoorRoom = pGroup->m_pBaseGeom->GetOwnerRoom();
                for (int32 a = 0; a != pPlayerRoom->m_lNrExits; a++) {
                    ZROOM *pNeighborRoom = pPlayerRoom->m_pExits[a].m_pNeighbor;
                    if (pNeighborRoom == pDoorRoom) {
                        pSnd->ChangeCon(0, 4);
                        break;
                    }
                }
            }
        }
        return rSoundObj;
    }
    return 0;
}

// 0x002cf8d4: CDoorBase::FrameUpdate (1704 bytes)
void CDoorBase::FrameUpdate() {
    if (g_pSysInterface->FrameTime < m_fPauseEnd)
        return;
    CheckForNearbyUserTimeouts();
    float fStep = g_pSysInterface->DeltaFrameTime * m_lOpenedDirection / m_fOpenTime;
    float fPct = m_fPercentOpen;
    float fPercentOpen = fPct;
    switch (m_eDoorState) {
    case DSOPENING:
        fPct += fStep;
        if (fStep < 0.0f && fPct <= -1.0f) {
            fPct = -1.0f;
            if (m_fOpenTime == m_fNormalOpenTime * 0.5f && m_eDoorType == DT_NORMAL) {
                m_eDoorState = DSSWINGING;
                m_fOpenTime = m_fSlowOpenTime;
                m_fSwingStartTime = g_pSysInterface->FrameTime;
            } else {
                OnOpened();
            }
        } else if (fStep > 0.0f && fPct >= 1.0f) {
            fPct = 1.0f;
            if (m_fOpenTime == m_fNormalOpenTime * 0.5f && m_eDoorType == DT_NORMAL) {
                m_eDoorState = DSSWINGING;
                m_fOpenTime = m_fSlowOpenTime;
                m_fSwingStartTime = g_pSysInterface->FrameTime;
            } else {
                OnOpened();
            }
        }
        break;
    case DSCLOSING:
        fPct -= fStep;
        if (fPct * fPercentOpen <= 0.0f)
            fPct = 0.0f;
        break;
    case DSCLOSEWAIT:
        if (BlockingObject(0) || KeepDoorOpen())
            SetPause(5.0f);
        else
            Close();
        break;
    case DSSWINGING:
        if (g_pSysInterface->FrameTime < m_fSwingStartTime + 0.25f) {
            fPct -= fStep;
            break;
        }
        fPct += fStep;
        if (fStep < 0.0f && fPct <= -1.0f) {
            fPct = -1.0f;
            OnOpened();
        } else if (fStep > 0.0f && fPct >= 1.0f) {
            fPct = 1.0f;
            m_fSwingStartTime = 0.0f;
            OnOpened();
        }
        break;
    default:
        GetBaseEvent()->DeactivateFrameUpdate();
        break;
    }
    if (&m_DoorParts) {
        RefRun RRun;
        (&m_DoorParts)->RunInitNxtRef(&RRun);
        REF *pPart = (&m_DoorParts)->RunNxtRefPtr(&RRun);
        while (pPart) {
            CDoorAnim *pAnim = reinterpret_cast<SDoorPart *>(pPart)->pAnimation;
            float tAnim = pAnim->CheckAnimate(m_fPercentOpen, fPct);
            if (m_fPercentOpen < fPct)
                fPct = fPct < tAnim ? fPct : tAnim;
            else
                fPct = fPct > tAnim ? fPct : tAnim;
            pPart = (&m_DoorParts)->RunNxtRefPtr(&RRun);
        }
    }
    SetPercentOpen(fPct);
    if (m_eDoorState == DSCLOSING && fPct == 0.0f)
        OnClosed();
    switch (m_eSoundState) {
    case SSOPEN:
        if (fPct >= -0.2f && fPct <= 0.2f) {
            if (m_fPercentOpen != 1.0f && m_fPercentOpen != 0.0f) {
                OpenSound();
                m_eSoundState = SSDEFAULT;
            }
        }
        break;
    case SSCLOSE:
        if (fPct >= -0.8f && fPct <= 0.8f) {
            if (m_fPercentOpen != 1.0f && m_fPercentOpen != 0.0f) {
                CloseSound();
                m_eSoundState = SSDEFAULT;
            }
        }
        break;
    case SSDEFAULT:
        break;
    }
    if (m_fPercentOpen != 1.0f && m_fPercentOpen != 0.0f) {
        if (fPercentOpen == m_fPercentOpen) {
            if (m_rFirstSound) {
                ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rFirstSound);
                if (pSound)
                    delete pSound;
                m_rFirstSound = 0;
            }
            if (m_rSecondSound) {
                ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rSecondSound);
                if (pSound)
                    delete pSound;
                m_rSecondSound = 0;
            }
        } else {
            switch (m_eDoorState) {
            case DSOPENING:
                if (fPct >= 0.2f && fPct <= -0.2f) {
                    switch (m_eStartSoundState) {
                    case SERIAL:
                        if (!m_rFirstSound)
                            m_rFirstSound = PlaySound(m_sndOpen);
                        break;
                    case PARALLEL:
                        if (!m_rFirstSound)
                            m_rFirstSound = PlaySound(m_sndOpen);
                        if (!m_rSecondSound)
                            m_rSecondSound = PlaySound(m_sndOpenLoop);
                        break;
                    }
                }
            case DSCLOSING:
                if (fPct >= 0.8f && fPct <= -0.8f) {
                    switch (m_eStartSoundState) {
                    case SERIAL:
                        if (!m_rFirstSound)
                            m_rFirstSound = PlaySound(m_sndClose);
                        break;
                    case PARALLEL:
                        if (!m_rFirstSound)
                            m_rFirstSound = PlaySound(m_sndClose);
                        if (!m_rSecondSound)
                            m_rSecondSound = PlaySound(m_sndCloseLoop);
                        break;
                    }
                }
                break;
            }
        }
    }
    AdjustOpenness(m_fPercentOpen, m_fSoundInsulation);
}

// 0x002cff7c: CDoorBase::PeekKeyHole (508 bytes)
void CDoorBase::PeekKeyHole(SPeekKeyHoleRequest *pRequest) {
    V3 vCen;
    if (m_eDoorState != DSCLOSED) {
        pRequest->bDeny = true;
        return;
    }
    pRequest->bDeny = false;
    if (!pRequest->rPeeker) {
        return;
    }
    V3 vUp = { 0.0f, 1.0f, 0.0f };
    V3 vPeeker;
    M33 mLookDir;
    GetKeyholePos(vCen);
    GetBaseGeom().GetLocalVect(vUp);
    vreset(vPeeker);
    ZGEOM *pPeeker = ZGEOM::RefToPtr(pRequest->rPeeker);
    pPeeker->GetRootPoint(vPeeker);
    GetBaseGeom().GetLocalPoint(vPeeker);
    if (ZDot(vPeeker, m_vRefNormal[m_nReferenceAxis]) > 0.0f) {
        V3 vRev;
        vaddscalar(vCen, m_vRefNormal[m_nReferenceAxis], -10.0f);
        vneg(vRev, m_vRefNormal[m_nReferenceAxis]);
        createmat(mLookDir, vRev, vUp);
    } else {
        vaddscalar(vCen, m_vRefNormal[m_nReferenceAxis], 10.0f);
        createmat(mLookDir, m_vRefNormal[m_nReferenceAxis], vUp);
    }
    GetBaseGeom().GetRootMatPos(mLookDir, vCen);
    mcpy(pRequest->mCamMat, mLookDir);
    v3copy(pRequest->vCamPos, vCen);
}

// 0x002d0178: CDoorBase::GetKeyholePos (652 bytes)
void CDoorBase::GetKeyholePos(float *p0) {
    V3 vUp = { 0.0f, 1.0f, 0.0f };
    V3 vCen;
    V3 vSize;
    V3 vBottom;
    if (m_DoorParts.Count() == 1) {
        REF rDoor = m_DoorParts.GetRefNr(0);
        ZGEOM *pDoor = ZGEOM::RefToPtr(rDoor);
        V3 vHorz;
        pDoor->GetCen(vCen);
        pDoor->GetSize(vSize);
        v3sub(vBottom, vCen, vSize);
        pDoor->GetRootVect(vCen);
        GetBaseGeom().GetLocalVect(vCen);
        GetBaseGeom().GetLocalVect(vUp);
        vcross(vHorz, m_vRefNormal[m_nReferenceAxis], vUp);
        float fScale = 2.0f * ZDot(vHorz, vCen);
        if (fScale < 0.0f) {
            fScale += 10.0f;
        } else {
            fScale -= 10.0f;
        }
        vscalar(vHorz, fScale);
        GetBaseGeom().GetRootVect(vHorz);
        vHorz[1] = vBottom[1] + 90.0f;
        v3copy(vCen, vHorz);
        pDoor->GetLocalVect(vCen);
        pDoor->GetRootPoint(vCen);
        GetBaseGeom().GetLocalPoint(vCen);
    } else {
        GetBaseGeom().GetCen(vCen);
        vCen[1] = vCen[1] - GetBaseGeom().BaseGeom()->Size()[1] + 90.0f;
    }
    v3copy(p0, vCen);
}

// 0x002d0404: CDoorBase::Command (2416 bytes)
int32 CDoorBase::Command(ZMSG Msg, void *pData) {
    switch (Msg) {
    case ZMSG_RequestDoorOpen: {
        ZGEOM *pOperator = 0;
        if (pData)
            pOperator = ZGEOM::RefToPtr(static_cast<zmsg_dooropen *>(pData)->roperator);
        if (pOperator && IsLocked()) {
            if (CanLockUnlock(pOperator)) {
                RequestOpen(pOperator);
                if (IsGeomType<ZHitman3>(pOperator))
                    Unlock();
            } else if (IsGeomType<ZCTRLIKLNKOBJ>(pOperator))
                static_cast<ZCTRLIKLNKOBJ *>(pOperator)->GetController();
        } else
            RequestOpen(pOperator);
        break;
    }
    case ZMSG_RequestDoorClose:
        if (pData)
            RequestClose(ZGEOM::RefToPtr(static_cast<zmsg_doorclose *>(pData)->roperator));
        else
            RequestClose(0);
        break;
    case ZMSG_DoorClose:
        Close();
        break;
    default:
        if (Msg == s_msgOperateDoor)
            return 0;
        if (Msg == s_msgRequestDoorInfo) {
            SDoorInfoRequest *pInfo = static_cast<SDoorInfoRequest *>(pData);
            pInfo->eDoorState = m_eDoorState;
            pInfo->bLocked = flags.m_bLocked;
            pInfo->bKeyHole = flags.m_bKeyHole;
            pInfo->szKeyName = m_szKeyCard.GetString();
            pInfo->rKeyCardReader = m_rKeyCardReader;
            pInfo->rKeyCardReader2 = m_rKeyCardReader2;
            v3copy(pInfo->vReferenceNormal, m_vRefNormal[m_nReferenceAxis]);
            v3copy(pInfo->vRootNormal, m_vRootNormal);
            pInfo->bLockPickable = m_eLockPickable != IMPOSSIBLE;
            return 0;
        }
        if (Msg == s_msgPreventOpen) {
            Close();
            return 0;
        }
        if (Msg == s_msgProjectileHit) {
            SHitInfo *pHitInfo = static_cast<SHitInfo *>(pData);
            V3 cp;
            V3 vKeyhole;
            v3copy(cp, pHitInfo->pColi->cp);
            GetBaseGeom().GetLocalPoint(cp);
            GetKeyholePos(vKeyhole);
            vsub(cp, vKeyhole);
            float l = vlen(cp);
            if (l < 20.0f && (m_eDoorState == DSCLOSED || m_eDoorState == DSCLOSING)) {
                switch (m_eShotResponse) {
                case NOTHING:
                    return 0;
                case UNLOCK:
                    if (!IsLocked()) {
                        flags.m_bOpenedByShot = true;
                        RequestOpen(ZGEOM::RefToPtr(pHitInfo->rWeaponOwner));
                    }
                    if (IsLocked())
                        Unlock();
                    break;
                case OPEN:
                    Unlock();
                    flags.m_bOpenedByShot = true;
                    RequestOpen(ZGEOM::RefToPtr(pHitInfo->rWeaponOwner));
                    break;
                }
            }
            return 0;
        }
        if (Msg == s_msgGetStatus) {
            *static_cast<EDoorState *>(pData) = m_eDoorState;
            return 0;
        }
        if (Msg == s_msgProtect) {
            if (pData)
                AddProtector(static_cast<SDoorProtect *>(pData)->rProtector);
            return 0;
        }
        if (Msg == s_msgUnProtect) {
            RemoveProtector(reinterpret_cast<REF>(pData));
            return 0;
        }
        if (Msg == s_msgLockDoor) {
            Lock();
            return 0;
        }
        if (Msg == s_msgUnlockDoor) {
            Unlock();
            return 0;
        }
        if (Msg == s_msgPickDoor) {
            SPickLockRequest *pRequest = static_cast<SPickLockRequest *>(pData);
            if (m_eLockPickable == IMPOSSIBLE || !IsLocked() || CanLockUnlock(ZGEOM::RefToPtr(pRequest->rPicker))) {
                pRequest->bResult = true;
                if (IsLocked() && CanLockUnlock(ZGEOM::RefToPtr(pRequest->rPicker)))
                    m_pAction->Show();
                return 0;
            }
            if (IsLocked() && (m_eDoorState == DSOPEN || m_eDoorState == DSOPENING)) {
                Unlock();
                m_pAction->Show();
            } else {
                if (!pRequest->bPickLock)
                    return 0;
                pRequest->bResult = false;
                if (!flags.m_bBeingLockpicked)
                    return 0;
                if (!RequestPickLock(ZGEOM::RefToPtr(pRequest->rPicker)))
                    return 0;
                m_pAction->Show();
                Unlock();
                RequestOpen(ZGEOM::RefToPtr(pRequest->rPicker));
                flags.m_bBeingLockpicked = false;
            }
            pRequest->bResult = true;
            return 0;
        }
        if (Msg == s_msgPicklockStart) {
            flags.m_bBeingLockpicked = true;
            return 0;
        }
        if (Msg == s_msgPicklockProgessReset) {
            m_fPickLockProgress = 0.0f;
            flags.m_bBeingLockpicked = false;
            return 0;
        }
        if (Msg == s_msgPeekHole) {
            PeekKeyHole(static_cast<SPeekKeyHoleRequest *>(pData));
            return 0;
        }
        if (Msg == s_msgRequestKeyholePos) {
            GetKeyholePos(static_cast<float *>(pData));
            return 0;
        }
        if (Msg == s_msgOnSoundStopped) {
            SSndMsg *pNotify = static_cast<SSndMsg *>(pData);
            if (pNotify->rSound == m_sndOpen) {
                if (m_eStartSoundState == SERIAL)
                    m_rSecondSound = PlaySound(m_sndOpenLoop);
                return 0;
            }
            if (pNotify->rSound == m_sndClose) {
                if (m_eStartSoundState == SERIAL)
                    m_rSecondSound = PlaySound(m_sndCloseLoop);
                return 0;
            }
            if (pNotify->rSound == m_sndOpened || pNotify->rSound == m_sndClosed) {
                if (m_eStopSoundState == SERIAL)
                    return 0;
                if (m_eStopSoundState != PARALLEL)
                    return 0;
                StopSound(m_rSecondSound);
            }
            return 0;
        }
        if (Msg == s_msgSetLockability) {
            m_eLockPickable = static_cast<ELockPickable>(reinterpret_cast<uintptr>(pData));
            return 0;
        }
        if (Msg == s_msgRegisterKeyCardReader) {
            if (!m_rKeyCardReader)
                m_rKeyCardReader = reinterpret_cast<REF>(pData);
            else if (!m_rKeyCardReader2)
                m_rKeyCardReader2 = reinterpret_cast<REF>(pData);
            return 0;
        }
        if (Msg == s_msgSetIgnoreBlockingProperty) {
            flags.m_bIgnoreBlockingObject = *static_cast<bool *>(pData);
            return 0;
        }
        if (Msg == s_msgSetLinkedDoor) {
            m_rLinkedDoor = reinterpret_cast<REF>(pData);
            return 0;
        }
        if (Msg == s_msgIsLinkedDoorBlocked) {
            SLinkedDoorBlockQuery *pQuery = static_cast<SLinkedDoorBlockQuery *>(pData);
            ZBaseGeom *pBlockingObject = BlockingObject(pQuery->iDir);
            if (pBlockingObject)
                pQuery->rBlocker = pBlockingObject->m_pExtraGeom->GetRef();
            else
                pQuery->rBlocker = 0;
            return 0;
        }
        if (Msg == s_msgGetLinkedDoorOpenPercentage) {
            *static_cast<float *>(pData) = m_fPercentOpen;
            return 0;
        }
        if (Msg == s_msgCanHMUnlockDoor) {
            *static_cast<bool *>(pData) = CanLockUnlock(GetHM3GameData()->GetHitman());
            return 0;
        }
        if (Msg == s_msgRegisterNearbyUser) {
            SDoorUserInfo *pInfo = static_cast<SDoorUserInfo *>(pData);
            RegisterNearbyUser(pInfo->user,
                pInfo->direction,
                pInfo->keepDoorOpen);
            return 0;
        }
        if (Msg == s_msgUnregisterNearbyUser) {
            UnregisterNearbyUser(static_cast<ZGEOM *>(pData));
            return 0;
        }
        if (Msg == s_msgGetUserInFrontOfMe) {
            SDoorUserInfo *pInfo = static_cast<SDoorUserInfo *>(pData);
            GetUserInFrontOfMe(pInfo->user, *pInfo);
            return 0;
        }
        if (Msg == s_msgForceFastClose) {
            ForceCloseDoorFast();
            return 0;
        }
        if (Msg == s_msgSetAutoClose) {
            flags.m_bAutoClose = *static_cast<bool *>(pData);
            return 0;
        }
        if (Msg == s_msgCanPenetrate) {
            // The projectile sends its own SHM3ProjectilePenetrate record and
            // reads the answer and the hit count back out of it. The door must
            // use that same type: on the host the base class rounds up to a
            // pointer boundary, so a separately declared copy of these members
            // puts nHitCount where this handler expects pWeapon.
            SHM3ProjectilePenetrate *pQuery = static_cast<SHM3ProjectilePenetrate *>(pData);
            if (!pQuery->pWeapon)
                return 0;
            int32 n = 0;
            if (IsGeomType<ZHM3ItemWeaponCustom>(pQuery->pWeapon)) {
                ZHM3ItemWeaponCustom *pCust = static_cast<ZHM3ItemWeaponCustom *>(pQuery->pWeapon);
                n = 1;
                if (!pCust->IsUpgradeInList(UT_AmmoMagnum))
                    n = pCust->IsUpgradeInList(UT_AmmoArmorPiercing) ? 2 : 0;
            } else {
                const char *pName = static_cast<ZItemWeapon *>(pQuery->pWeapon)->GetAmmoTemplate()->Name();
                if (pName && (!strcasecmp(pName, "Ammo_Magnum_01") || !strcasecmp(pName, "Ammo_Magnum_02")))
                    n = 1;
            }
            if (m_ePenetrableBy == PNOTHING) {
                pQuery->bPenetrate = false;
            } else if (m_ePenetrableBy == PALL) {
                // Consume one hit from the projectile's count before it reads
                // the record back.
                pQuery->nHitCount--;
                pQuery->bPenetrate = true;
            } else {
                switch (n) {
                case 0:
                    pQuery->bPenetrate = false;
                    break;
                case 1:
                    if (pQuery->nHitCount < 2) {
                        pQuery->bPenetrate = true;
                    } else {
                        pQuery->bPenetrate = false;
                    }
                    break;
                case 2:
                    if (pQuery->nHitCount < 3) {
                        pQuery->bPenetrate = true;
                    } else {
                        pQuery->bPenetrate = false;
                    }
                    break;
                default:
                    pQuery->bPenetrate = false;
                    break;
                }
            }
            return 0;
        }
        break;
    }
    return 0;
}

// 0x002d0d74: CDoorBase::RequestPickLock (252 bytes)
bool CDoorBase::RequestPickLock(ZGEOM *pOperator) {
    float fLockDifficulty;
    sSuitcaseItem suitcaseItem;
    m_fPickLockProgress += g_pSysInterface->FRand(0, 0);
    switch (m_eLockPickable) {
    case EASY:
        fLockDifficulty = static_cast<ZHitman3 *>(pOperator)->GetLockPickTimeMultiplier() * 0.3f;
        break;
    case HARD:
        fLockDifficulty = static_cast<ZHitman3 *>(pOperator)->GetLockPickTimeMultiplier() * 0.7f;
        break;
    }
    if (GetHM3GameData()->GetLevelLinking()->GetSuitcaseItem(eHM3Lockpick, suitcaseItem)) {
        if (suitcaseItem.lUpgradeMask & (1 << IU_IMPROVED_LOCKPICK)) {
            fLockDifficulty *= 0.75f;
        } else if (suitcaseItem.lUpgradeMask & (1 << IU_CRATT_SCHULTZ_LOCKPICK)) {
            fLockDifficulty *= 0.5f;
        }
    }
    if (fLockDifficulty <= m_fPickLockProgress) {
        return true;
    }
    return false;
}

// 0x002d0e70: CDoorBase::AddProtector (200 bytes)
void CDoorBase::AddProtector(REF rProtector) {
    if (!m_pProtectors) {
        m_pProtectors = new REFTAB(2, 0);
    }
    if (!m_pProtectors->Exists(rProtector)) {
        m_pProtectors->Add(rProtector);
        if (m_eDoorState == DSOPEN || m_eDoorState == DSOPENING) {
            Close();
        }
    }
}

// 0x002d0f38: CDoorBase::RemoveProtector (48 bytes)
void CDoorBase::RemoveProtector(REF rProtector) {
    if (m_pProtectors) {
        m_pProtectors->RemoveIfExists(rProtector);
    }
}

// 0x002d0f68: CDoorBase::IsItemInInventory (440 bytes)
bool CDoorBase::IsItemInInventory(ZGEOM *pOperator, const char *pItemName, bool bUseItemTemplate) {
    REFTAB *pInventory = 0;
    pOperator->SendCommand(s_msgGetInventoryListPtr, &pInventory, 0);
    if (!pInventory) {
        return false;
    }
    RefRun RRun;
    pInventory->RunInitNxtRef(&RRun);
    REF rRef = pInventory->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
        if (pGeom && IsGeomType<ZItem>(pGeom)) {
            if (bUseItemTemplate) {
                if (stristr(pItemName, static_cast<ZItem *>(pGeom)->GetItemTemplate()->Name())) {
                    return true;
                }
            } else {
                char cItemName[256];
                char cRealName[256];
                memset(cItemName, 0, sizeof(cItemName));
                memset(cRealName, 0, sizeof(cRealName));
                strcpy(cItemName, pGeom->Name());
                char sep[2] = "!";
                char *token = strtok(cItemName, sep);
                while (token) {
                    strcpy(cRealName, token);
                    token = strtok(0, sep);
                }
                if (stristr(pItemName, cRealName)) {
                    return true;
                }
            }
        }
        rRef = pInventory->RunNxtRef(&RRun);
    }
    return false;
}

// 0x002d1120: CDoorBase::SetPause (84 bytes)
void CDoorBase::SetPause(float fPauseTime) {
    m_fPauseEnd = g_pSysInterface->FrameTime + fPauseTime;
}

// 0x002d1174: CDoorBase::UnPause (8 bytes)
void CDoorBase::UnPause() {
    m_fPauseEnd = 0.0f;
}

// 0x002d117c: CDoorBase::Init (104 bytes)
void CDoorBase::Init() {
    ZOpeningBase::Init();
    CreateAnimations(m_eDoorType);
    if (m_eDoorState == DSOPEN) {
        m_lOpenedDirection = TOWARDS;
        SetPercentOpen(1.0f);
    }
}

// 0x002d11e4: CDoorBase::RegisterNearbyUser (584 bytes)
void CDoorBase::RegisterNearbyUser(ZGEOM *newActor, int direction, bool keepDoorOpen) {
    CheckForNearbyUserTimeouts();
    REF newActorRef = newActor->GetRef();
    if (!newActorRef)
        return;
    int firstFreeSlot = -1;
    for (int i = 0; i < 3; i++) {
        if (m_NearbyUser[i].actor == newActorRef) {
            m_NearbyUser[i].time = g_pSysInterface->FrameTime.secs;
            m_NearbyUser[i].keepDoorOpen = keepDoorOpen;
            return;
        }
        if (firstFreeSlot < 0 && !m_NearbyUser[i].actor)
            firstFreeSlot = i;
    }
    if (firstFreeSlot >= 0) {
        m_NearbyUser[firstFreeSlot].Set(g_pSysInterface->FrameTime.secs, newActorRef, direction, keepDoorOpen);
        return;
    }
    V3 doorPos;
    GetBaseGeom().GetWorldPosition(doorPos);
    float worstDistance = -1.0f;
    int worstIndex = -1;
    for (int i = 0; i < 3; i++) {
        ZGEOM *listActor = ZGEOM::RefToPtr(m_NearbyUser[i].actor);
        if (!listActor) {
            m_NearbyUser[i].Set(g_pSysInterface->FrameTime.secs, newActorRef, direction, keepDoorOpen);
            return;
        }
        V3 listActorPos;
        listActor->GetWorldPosition(listActorPos);
        float dist = vdist(doorPos, listActorPos);
        if (worstDistance < dist) {
            worstDistance = dist;
            worstIndex = i;
        }
    }
    V3 newActorPos;
    newActor->GetWorldPosition(newActorPos);
    float dist = vdist(doorPos, newActorPos);
    if (worstIndex < dist) {
        m_NearbyUser[worstIndex].Set(g_pSysInterface->FrameTime.secs, newActorRef, direction, keepDoorOpen);
    }
}

// 0x002d142c: CDoorBase::UnregisterNearbyUser (132 bytes)
void CDoorBase::UnregisterNearbyUser(ZGEOM *existingUser) {
    REF rUser = existingUser->GetRef();
    if (!rUser)
        return;
    for (int i = 0; i < 3; i++) {
        if (m_NearbyUser[i].actor == rUser) {
            m_NearbyUser[i].Reset();
            return;
        }
    }
}

// 0x002d14b0: CDoorBase::GetUserInFrontOfMe (348 bytes)
void CDoorBase::GetUserInFrontOfMe(ZGEOM *actor, SDoorUserInfo &info) {
    V3 doorPos;
    V3 thisActorPos;
    GetBaseGeom().GetWorldPosition(doorPos);
    float thisActorDist;
    actor->GetWorldPosition(thisActorPos);
    thisActorDist = vdist(doorPos, thisActorPos);
    float bestDistance = 1000000.0f;
    info.user = 0;
    for (int32 i = 0; i < 3; i++) {
        ZGEOM *listActor = ZGEOM::RefToPtr(m_NearbyUser[i].actor);
        if (!listActor || listActor == actor)
            continue;
        V3 listActorPos;
        listActor->GetWorldPosition(listActorPos);
        float dist = vdist(doorPos, listActorPos);
        if (dist <= thisActorDist && thisActorDist - dist < bestDistance) {
            bestDistance = thisActorDist - dist;
            info.user = listActor;
            v3copy(info.userPos, listActorPos);
            info.userToDoorDist = dist;
            info.direction = m_NearbyUser[i].direction;
        }
    }
}

// 0x002d160c: CDoorBase::KeepDoorOpen (76 bytes)
bool CDoorBase::KeepDoorOpen() {
    for (int i = 0; i < 3; i++) {
        if (m_NearbyUser[i].actor && m_NearbyUser[i].keepDoorOpen) {
            return true;
        }
    }
    return false;
}

// 0x002d1658: CDoorBase::CheckForNearbyUserTimeouts (136 bytes)
void CDoorBase::CheckForNearbyUserTimeouts() {
    float fNow = g_pSysInterface->FrameTime.secs;
    for (int i = 0; i < 3; i++) {
        if (m_NearbyUser[i].actor && fNow - m_NearbyUser[i].time >= 5120.0f)
            m_NearbyUser[i].Reset();
    }
}

// 0x002d16e0: CDoorBase::ForceCloseDoorFast (164 bytes)
void CDoorBase::ForceCloseDoorFast() {
    m_fPercentOpen = 0;
    if (&m_DoorParts) {
        RefRun run;
        (&m_DoorParts)->RunInitNxtRef(&run);
        REF *rPart = (&m_DoorParts)->RunNxtRefPtr(&run);
        while (rPart) {
            CDoorAnim *pAnim = reinterpret_cast<SDoorPart *>(rPart)->pAnimation;
            pAnim->Animate(m_fPercentOpen);
            rPart = (&m_DoorParts)->RunNxtRefPtr(&run);
        }
    }
    OnClosed();
    AdjustOpenness(m_fPercentOpen, m_fSoundInsulation);
}

// 0x002d1784: CDoor::Init (24 bytes)
void CDoor::Init() {
    CDoorBase::Init();
}

// 0x002d179c: CDoor::CreateAnimations (68 bytes)
void CDoor::CreateAnimations(EDoorType eType) {
    REF rPart = m_pBaseGeom->GetRef();
    CDoorBase::AddDoorPart(eType, rPart);
}

// 0x002d17e0: CDoor::Init2 (24 bytes)
void CDoor::Init2() {
    CDoorBase::Init2();
}

// 0x002d17f8: CDoor::PostInit2 (24 bytes)
void CDoor::PostInit2() {
    CDoorBase::PostInit2();
}

// 0x002d1810: CDoor::LoadObject (60 bytes)
void CDoor::LoadObject(IInputSerializerStream &stream) {
    RTP::cBase::LoadObject(stream);
    CDoorBase::LoadObject(stream);
}

// 0x002d184c: CDoor::SaveObject (60 bytes)
void CDoor::SaveObject(IOutputSerializerStream &stream) {
    RTP::cBase::SaveObject(stream);
    CDoorBase::SaveObject(stream);
}

// 0x002d1888: CDoor::End (24 bytes)
void CDoor::End() {
    CDoorBase::End();
}

// 0x002d18a0: CDoor::Command (36 bytes)
int32 CDoor::Command(ZMSG Msg, void *pData) {
    CDoorBase::Command(Msg, pData);
    return 0;
}

// 0x002d18c4: CDoor::FrameUpdate (24 bytes)
void CDoor::FrameUpdate() {
    CDoorBase::FrameUpdate();
}

// 0x002d18dc: CDoor::ExpandBounds (48 bytes)
void CDoor::ExpandBounds(float *mMat, float *vCen, float *vSize, ZBaseGeom *pBaseGeom) {
    CDoorBase::ExpandBounds(mMat, vCen, vSize, pBaseGeom);
    VerifyCollision(m_pBaseGeom->m_pBaseGeom);
}

// 0x002d190c: CMultiDoor::Init (24 bytes)
void CMultiDoor::Init() {
    CDoorBase::Init();
}

// 0x002d1924: CMultiDoor::CreateAnimations (116 bytes)
void CMultiDoor::CreateAnimations(EDoorType eType) {
    for (ZBaseGeom *pPart = static_cast<ZGROUP *>(m_pBaseGeom)->m_pGroupFirst; pPart; pPart = pPart->Next())
        AddDoorPart(eType, ZGeomBuffer::m_Instance->GeomPtrToRef(pPart));
}

// 0x002d1998: CMultiDoor::Init2 (24 bytes)
void CMultiDoor::Init2() {
    CDoorBase::Init2();
}

// 0x002d19b0: CMultiDoor::PostInit2 (24 bytes)
void CMultiDoor::PostInit2() {
    CDoorBase::PostInit2();
}

// 0x002d19c8: CMultiDoor::LoadObject (60 bytes)
void CMultiDoor::LoadObject(IInputSerializerStream &stream) {
    RTP::cBase::LoadObject(stream);
    CDoorBase::LoadObject(stream);
}

// 0x002d1a04: CMultiDoor::SaveObject (60 bytes)
void CMultiDoor::SaveObject(IOutputSerializerStream &stream) {
    RTP::cBase::SaveObject(stream);
    CDoorBase::SaveObject(stream);
}

// 0x002d1a40: CMultiDoor::End (24 bytes)
void CMultiDoor::End() {
    CDoorBase::End();
}

// 0x002d1a58: CMultiDoor::Command (36 bytes)
int32 CMultiDoor::Command(ZMSG Msg, void *pData) {
    CDoorBase::Command(Msg, pData);
    return 0;
}

// 0x002d1a7c: CMultiDoor::FrameUpdate (24 bytes)
void CMultiDoor::FrameUpdate() {
    CDoorBase::FrameUpdate();
}

// 0x002d1a94: CMultiDoor::ExpandBounds (80 bytes)
void CMultiDoor::ExpandBounds(float *mMat, float *vCen, float *vSize, ZBaseGeom *pBaseGeom) {
    CDoorBase::ExpandBounds(mMat, vCen, vSize, pBaseGeom);
    for (ZBaseGeom *pPart = static_cast<ZGROUP *>(m_pBaseGeom)->m_pGroupFirst; pPart; pPart = pPart->Next())
        VerifyCollision(pPart);
}

// 0x002d1ae4: CDoorAnim::CDoorAnim (68 bytes)
CDoorAnim::CDoorAnim(ZBaseGeom *pBaseThis, ZBaseGeom *pColiObject)
    : m_pColiObject(pColiObject), m_pBaseThis(pBaseThis) {
    pBaseThis->m_pExtraGeom->SetMoving(true);
}

// 0x002d1b28: CDoorAnim::CheckMovement (1024 bytes)
float CDoorAnim::CheckMovement(const float *m0, const float *p0, float *m1, float *p1) {
    M33 mPlayerPos;
    V3 vPlayerPos;
    V3 p2;
    ZMoveNotify MoveModify;
    if (vIsEqual(p0, p1) && vIsEqual(m0 + 6, m1 + 6) && vIsEqual(m0 + 3, m1 + 3)) {
        return 1.0f;
    }
    ZPlayer *pPlayer = g_pGameData->GetPlayer(0);
    if (!pPlayer) {
        return 1.0f;
    }
    pPlayer->GetCenterMatPos(mPlayerPos, vPlayerPos);
    ZBaseGeom *pParent = m_pBaseThis->m_pParent;
    v3copy(p2, p1);
    pParent->GetRootPoint(p2);
    if (vdist(p2, vPlayerPos) > m_pColiObject->m_fRadius + 500.0f) {
        return 1.0f;
    }
    MoveModify.m_bDeny = false;
    MoveModify.m_fWeight = 0;
    MoveModify.m_t = 1.0f;
    mcpy(MoveModify.m_m0, m0);
    v3copy(MoveModify.m_p0, p0);
    mcpy(MoveModify.m_m1, m1);
    v3copy(MoveModify.m_p1, p1);
    if (IsGeomType<ZGROUP>(m_pBaseThis)) {
        M33 rm;
        V3 rp;
        m_pBaseThis->GetMatPos(rm, rp);
        m_pBaseThis->SetMatPos(MoveModify.m_m0, MoveModify.m_p0);
        m_pColiObject->GetMatPos(MoveModify.m_m0, MoveModify.m_p0);
        m_pBaseThis->SetMatPos(MoveModify.m_m1, MoveModify.m_p1);
        m_pColiObject->GetMatPos(MoveModify.m_m1, MoveModify.m_p1);
        m_pBaseThis->SetMatPos(rm, rp);
    }
    MoveModify.m_pBaseGeom = m_pColiObject;
    v3copy(MoveModify.m_vSize, m_pColiObject->Size());
    vdist(MoveModify.m_p0, MoveModify.m_p1);
    V3 v0;
    vmmul(v0, m_pColiObject->Cen(), m0);
    v3add(v0, v0, MoveModify.m_p0);
    pPlayer->SendCommand(CDoorAnim::m_msgMoveModify, &MoveModify, m_pColiObject->GetGeom());
    if (MoveModify.m_bDeny) {
        vpul(p1, p0, p1, MoveModify.m_t);
        mpul(m1, m0, m1, MoveModify.m_t);
        return MoveModify.m_t;
    }
    return 1.0f;
}

// 0x002d1f28: CSwingDoorAnim::CSwingDoorAnim (180 bytes)
CSwingDoorAnim::CSwingDoorAnim(ZBaseGeom *pBaseThis, ZBaseGeom *pColiObject, const float *vReferenceNormal)
    : CDoorAnim(pBaseThis, pColiObject) {
    m_pBaseThis->GetMat(m_mStartMat);
    V3 vDist;
    V3 vUp;
    const float *vCen = pBaseThis->m_vCen;
    v3copy(vDist, vCen);
    vcross(vUp, vDist, vReferenceNormal);
    m_pBaseThis->GetRootVect(vUp);
    m_bReversed = vUp[1] < 0.0f;
}

// 0x002d1fdc: CSwingDoorAnim::CheckAnimate (172 bytes)
float CSwingDoorAnim::CheckAnimate(float t0, float t1) {
    M33 m0;
    M33 m1;
    GetMatForTime(m0, t0);
    GetMatForTime(m1, t1);
    float t = CheckMovement(m0, m_pBaseThis->m_vPos, m1, m_pBaseThis->m_vPos);
    if (t < 1.0f) {
        return t * (t1 - t0) + t0;
    }
    return t1;
}

// 0x002d2088: CSwingDoorAnim::GetMatForTime (188 bytes)
void CSwingDoorAnim::GetMatForTime(float *m0, float t) {
    if (m_bReversed) {
        t = -t;
    }
    float t0 = (fast_sin(t * 3.1415927410125732f - 1.5707963705062866f) + 1.0f) * 0.7853981852531433f;
    if (t < 0.0f) {
        t0 = -t0;
    }
    V3 vRot;
    zmath::vset(vRot, 0.0f, t0, 0.0f);
    mcpy(m0, m_mStartMat);
    mrot(m0, vRot);
}

// 0x002d2144: CSwingDoorAnim::Animate (68 bytes)
void CSwingDoorAnim::Animate(float t) {
    M33 m0;
    GetMatForTime(m0, t);
    m_pBaseThis->SetMat(m0);
    m_pBaseThis->SetControl(BASEGEOM_LightDirty, 0);
}

// 0x002d2188: CMatPosDoorAnim::GetAnimationTime (44 bytes)
float CMatPosDoorAnim::GetAnimationTime() const {
    return m_Animation.GetAnimEndTime() * 0.04f;
}

// 0x002d21b4: CMatPosDoorAnim::CheckAnimate (376 bytes)
float CMatPosDoorAnim::CheckAnimate(float t0, float t1) {
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    GetMatPosForTime(m0, p0, ZAbs(t0));
    GetMatPosForTime(m1, p1, ZAbs(t1));
    mmtmul(m0, m_mStart);
    vmtmul(p0, m_mStart);
    vsub(p0, m_vStart);
    mmtmul(m1, m_mStart);
    vmtmul(p1, m_mStart);
    vsub(p1, m_vStart);
    float t = CheckMovement(m0, p0, m1, p1);
    return t < 1.0f ? t * (t1 - t0) + t0 : t1;
}

// 0x002d232c: CMatPosDoorAnim::Animate (184 bytes)
void CMatPosDoorAnim::Animate(float t) {
    M33 m0;
    V3 p0;
    GetMatPosForTime(m0, p0, ZAbs(t));
    mmtmul(m0, m_mStart);
    vmtmul(p0, m_mStart);
    vsub(p0, m_vStart);
    m_pBaseThis->SetMatPos(m0, p0);
    m_pBaseThis->SetControl(BASEGEOM_LightDirty, 0);
}

// 0x002d23e4: CMatPosDoorAnim::GetMatPosForTime (176 bytes)
void CMatPosDoorAnim::GetMatPosForTime(float *m0, float *p0, float t) {
    float fEnd = m_Animation.GetAnimEndTime();
    t /= 25.0f;
    m_Animation.Run(TIMETYPE(fEnd * t - 0.0001220703125f), m0, p0, -1.0f);
}

// 0x002d2494: CMatPosDoorAnim::CMatPosDoorAnim (316 bytes)
CMatPosDoorAnim::CMatPosDoorAnim(ZBaseGeom *pBaseThis, ZBaseGeom *pColiObject)
    : CDoorAnim(pBaseThis, pColiObject) {
    char szDebugText[128];
    CHUNKFILE *pChunk = pBaseThis->m_pExtraGeom->GetChunkData(0x4b455953);
    if (pChunk) {
        m_Animation.Create(pChunk, 0.0f, false, 25.0f);
        M33 m0;
        V3 p0;
        m_pBaseThis->GetRootTM(m0, p0);
        m_pBaseThis->m_pParent->GetLocalMatPos(m0, p0);
        GetMatPosForTime(m_mStart, m_vStart, 0.0f);
        vsub(m_vStart, p0);
        mmtmul(m_mStart, m0);
        vmtmul(m_vStart, m_mStart);
    }
}

// 0x002d25d0: __static_initialization_and_destruction_0 (4184 bytes)

// 0x002d3628: __tcf_1 (28 bytes)

// 0x002d3644: global constructors keyed to CDoorAnim::m_msgMoveModify (28 bytes)

// 0x002d3660: global destructors keyed to CDoorAnim::m_msgMoveModify (28 bytes)

// 0x0045ced0: non-virtual thunk to CMultiDoor::GetBaseGeom() const (24 bytes)

// 0x0045cee8: non-virtual thunk to CMultiDoor::GetBaseEvent() const (24 bytes)

// 0x0045cf00: non-virtual thunk to ZWindowNormal::FindRootNormal() (24 bytes)

// 0x0045cf18: non-virtual thunk to CDoor::FindRootNormal() (24 bytes)

// 0x0045cf30: non-virtual thunk to CMultiDoor::FindRootNormal() (24 bytes)

// 0x0045cf48: non-virtual thunk to ZWindowNormal::Init() (24 bytes)

// 0x0045cf60: non-virtual thunk to ZWindowNormal::Init2() (24 bytes)

// 0x0045cf78: CDoorBase::Unlock (20 bytes)
void CDoorBase::Unlock() {
    flags.m_bLocked = false;
}

// 0x0045cf8c: CDoorBase::Lock (16 bytes)
void CDoorBase::Lock() {
    flags.m_bLocked = true;
}

// 0x0045cf9c: non-virtual thunk to CDoor::Init() (24 bytes)

// 0x0045cfb4: non-virtual thunk to CDoor::CreateAnimations(EDoorType) (24 bytes)

// 0x0045cfcc: non-virtual thunk to CDoor::Init2() (24 bytes)

// 0x0045cfe4: non-virtual thunk to CDoor::PostInit2() (24 bytes)

// 0x0045cffc: non-virtual thunk to CDoor::LoadObject(IInputSerializerStream&) (24 bytes)

// 0x0045d014: non-virtual thunk to CDoor::SaveObject(IOutputSerializerStream&) (24 bytes)

// 0x0045d02c: non-virtual thunk to CMultiDoor::Init() (24 bytes)

// 0x0045d044: non-virtual thunk to CMultiDoor::CreateAnimations(EDoorType) (24 bytes)

// 0x0045d05c: non-virtual thunk to CMultiDoor::Init2() (24 bytes)

// 0x0045d074: non-virtual thunk to CMultiDoor::PostInit2() (24 bytes)

// 0x0045d08c: non-virtual thunk to CMultiDoor::LoadObject(IInputSerializerStream&) (24 bytes)

// 0x0045d0a4: non-virtual thunk to CMultiDoor::SaveObject(IOutputSerializerStream&) (24 bytes)

// 0x0045d0bc: ZWindowNormal::~ZWindowNormal (80 bytes)
ZWindowNormal::~ZWindowNormal() {}

// 0x0045d10c: non-virtual thunk to ZWindowNormal::~ZWindowNormal() (24 bytes)

// 0x0045d124: ZWindowNormal::~ZWindowNormal (96 bytes)

// 0x0045d184: non-virtual thunk to ZWindowNormal::~ZWindowNormal() (24 bytes)

// 0x0045d19c: CDoor::~CDoor (80 bytes)
CDoor::~CDoor() {}

// 0x0045d1ec: non-virtual thunk to CDoor::~CDoor() (24 bytes)

// 0x0045d204: CDoor::~CDoor (96 bytes)

// 0x0045d264: non-virtual thunk to CDoor::~CDoor() (24 bytes)

// 0x0045d27c: CMultiDoor::~CMultiDoor (80 bytes)
CMultiDoor::~CMultiDoor() {}

// 0x0045d2cc: non-virtual thunk to CMultiDoor::~CMultiDoor() (24 bytes)

// 0x0045d2e4: CMultiDoor::~CMultiDoor (96 bytes)

// 0x0045d344: non-virtual thunk to CMultiDoor::~CMultiDoor() (24 bytes)

// 0x0045d35c: ZWindowNormal::GetProperties (12 bytes)
const ZPropertyInfo &ZWindowNormal::GetProperties() const {
    return Info;
}

// 0x0045d368: ZWindowNormal::GetBaseGeom (8 bytes)
ZGEOM &ZWindowNormal::GetBaseGeom() const {
    return *m_pBaseGeom;
}

// 0x0045d370: non-virtual thunk to ZWindowNormal::GetBaseGeom() const (24 bytes)

// 0x0045d388: CDoor::GetProperties (12 bytes)
const ZPropertyInfo &CDoor::GetProperties() const {
    return Info;
}

// 0x0045d394: CDoor::GetBaseGeom (8 bytes)
ZGEOM &CDoor::GetBaseGeom() const {
    return *m_pBaseGeom;
}

// 0x0045d39c: non-virtual thunk to CDoor::GetBaseGeom() const (24 bytes)

// 0x0045d3b4: CDoor::GetBaseEvent (8 bytes)
ZEventBase *CDoor::GetBaseEvent() const {
    return const_cast<ZEventBase *>(static_cast<const ZEventBase *>(this));
}

// 0x0045d3bc: non-virtual thunk to CDoor::GetBaseEvent() const (24 bytes)

// 0x0045d3d4: CMultiDoor::GetProperties (12 bytes)
const ZPropertyInfo &CMultiDoor::GetProperties() const {
    return Info;
}

// 0x0045d3e0: CSwingDoorAnim::GetAnimationTime (16 bytes)
float CSwingDoorAnim::GetAnimationTime() const {
    return 0.6f;
}

// 0x0045d3f0: ZFactoryProducer<CDoor>::Create (128 bytes)
template ZBaseConRout *ZFactoryProducer<CDoor>::Create(ZROUTCLASSINFO &);

// 0x0045d470: ZFactoryProducer<CMultiDoor>::Create (128 bytes)
template ZBaseConRout *ZFactoryProducer<CMultiDoor>::Create(ZROUTCLASSINFO &);

// 0x0045d4f0: ZFactoryProducer<ZWindowNormal>::Create (128 bytes)
template ZBaseConRout *ZFactoryProducer<ZWindowNormal>::Create(ZROUTCLASSINFO &);

