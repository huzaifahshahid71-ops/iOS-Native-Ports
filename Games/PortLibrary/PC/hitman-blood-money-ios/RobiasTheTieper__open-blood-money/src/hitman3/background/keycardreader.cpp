#include "engine/eventsbase/action.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/keycardreader.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/osd.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "hitman3/characters/zhitman3actioncontrol.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "openblood/eglobaltreetype.h"
#include "engine/zstdlib/zstring.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/dooropen.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/fysix/fysix_vector.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/system/_ps2/dot.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZROUTCLASSINFO ZGEOM_KeycardReader_ClassInfo("ZGEOM_KeycardReader", sizeof(CKeycardReader), 0,
    "KeycardReader", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CKeycardReader> CKeycardReader_Producer("ZGEOM_KeycardReader", ZGEOM_KeycardReader_ClassInfo);
ZFactoryProducer<CKeycardReader> CKeycardReader_Producer2("KeycardReader", ZGEOM_KeycardReader_ClassInfo);
ZMessageResolver CKeycardReader::m_msgUseKeycard("MSG_USEKEYCARD");
ZMessageResolver CKeycardReader::m_msgRegisterKeycardReader("MSG_REGISTERKEYCARDREADER");
ZMessageResolver CKeycardReader::m_msgRequestDoorInfo("RequestDoorInfo");
ZMessageResolver CKeycardReader::m_msgDetermineLnkObjLocation("MSG_DETERMINELNKOBJLOC");
ZMessageResolver CKeycardReader::m_msgDoorClosed("MSG_DOORCLOSED");
ZMessageResolver CKeycardReader::m_msgRequestElevatorInfo("RequestElevatorInfo");
ZMessageResolver CKeycardReader::m_msgElevatorStarted("ElevatorStarted");
ZMessageResolver CKeycardReader::m_msgElevatorStopped("ElevatorStopped");
ZMessageResolver CKeycardReader::m_msgInvalidKeyCardUsed("InvalidKCUsed");
ZMessageResolver CKeycardReader::m_msgValidKeyCardUsed("ValidKCUsed");
ZMessageResolver CKeycardReader::m_msgValidateKeycard("ValidateKC");
ZMessageResolver CKeycardReader::m_msgInvalidateKeycard("InvalidateKC");

// 0x002e514c: CKeycardReader::CKeycardReader (332 bytes)
CKeycardReader::CKeycardReader()
    : m_rValidKeyCardTemplates(4), m_rValidKeycardItems(4) {
    m_pAction = 0;
    m_rControlledObject = 0;
    m_msgObjectActivator = 0;
    m_sValidCardSound = 0;
    m_sInvalidCardSound = 0;
    m_bUseLnkAction = false;
    m_eObjectType = eDoor;
    m_bElevRequested = false;
    m_szKeyCardTemplates = "";
}

// 0x002e5298: CKeycardReader::~CKeycardReader (240 bytes)
CKeycardReader::~CKeycardReader() {}

// 0x002e5388: CKeycardReader::~CKeycardReader (256 bytes)

// 0x002e5488: CKeycardReader::CopyData (8 bytes)
void CKeycardReader::CopyData(ZEventBase *pSource) {}

// 0x002e5490: CKeycardReader::Init (8 bytes)
void CKeycardReader::Init() {}

// 0x002e5498: CKeycardReader::Init2 (8 bytes)
void CKeycardReader::Init2() {}

// 0x002e54a0: CKeycardReader::LookForNearestDoor (872 bytes)
void CKeycardReader::LookForNearestDoor() {
    V3 v0;
    V3 vCen;
    M33 m0;
    V3 s0;
    ZBaseGeom *pDoorGeoms[64];
    ZBaseGeom *pBaseGeoms[32];
    uint32 pDoorGeomCounter;
    uint32 iNumGeoms;
    uint32 i;
    ZBaseGeom *pClosestDoor;
    m_pBaseGeom->GetRootTM(m0, v0);
    m_pBaseGeom->GetCen(vCen);
    m_pBaseGeom->GetRootPoint(vCen);
    m_pBaseGeom->GetSize(s0);
    float fMin = s0[0];
    int nMinDim = 0;
    if (s0[1] < fMin) {
        fMin = s0[1];
        nMinDim = 1;
    }
    if (s0[2] < fMin) {
        nMinDim = 2;
    }
    if (nMinDim == 0) {
        if (s0[1] < s0[2]) {
            s0[1] += 50.0f;
            s0[2] += 100.0f;
        } else {
            s0[1] += 100.0f;
            s0[2] += 50.0f;
        }
        s0[0] += 10.0f;
    } else if (nMinDim == 1) {
        if (s0[0] < s0[2]) {
            s0[0] += 50.0f;
            s0[2] += 100.0f;
        } else {
            s0[0] += 100.0f;
            s0[2] += 50.0f;
        }
        s0[1] += 10.0f;
    } else {
        if (s0[1] < s0[0]) {
            s0[1] += 50.0f;
            s0[0] += 100.0f;
        } else {
            s0[1] += 100.0f;
            s0[0] += 50.0f;
        }
        s0[2] += 10.0f;
    }
    iNumGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(pBaseGeoms, &pBaseGeoms[32], GT_Groups,
        m0, vCen, s0, COLIMASK_Background | COLIMASK_NoWalk | COLIMASK_Sight, true, true, true);
    pDoorGeomCounter = 0;
    for (i = 0; i < iNumGeoms; i++) {
        if (pBaseGeoms[i]->m_pExtraGeom->FindEvent("MultiDoor")) {
            pDoorGeoms[pDoorGeomCounter] = pBaseGeoms[i];
            pDoorGeomCounter += 1;
        }
    }
    iNumGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(pBaseGeoms, &pBaseGeoms[32], GT_StdObjs,
        m0, vCen, s0, COLIMASK_Background | COLIMASK_NoWalk | COLIMASK_Sight, true, true, true);
    for (i = 0; i < iNumGeoms; i++) {
        if (pBaseGeoms[i]->m_pExtraGeom->FindEvent("SingleDoor")) {
            pDoorGeoms[pDoorGeomCounter] = pBaseGeoms[i];
            pDoorGeomCounter += 1;
        }
    }
    pClosestDoor = GetNearestDoor(pDoorGeomCounter, pDoorGeoms);
    if (pClosestDoor) {
        m_rControlledObject = pClosestDoor->m_pExtraGeom->GetRef();
    } else {
        m_rControlledObject = 0;
    }
}

// 0x002e5808: CKeycardReader::GetNearestDoor (324 bytes)
ZBaseGeom *CKeycardReader::GetNearestDoor(uint32 iBufferSize, ZBaseGeom **pGeomBuffer) {
    if (iBufferSize == 0) {
        return 0;
    }
    if (iBufferSize == 1) {
        return pGeomBuffer[0];
    }
    V3 v0;
    ZBaseGeom *pClosestDoor = 0;
    m_pBaseGeom->GetCen(v0);
    m_pBaseGeom->GetRootPoint(v0);
    float fMin = 1.0e38f;
    for (uint32 i = 0; i < iBufferSize; i++) {
        V3 vCen;
        V3 vTmp;
        pGeomBuffer[i]->m_pExtraGeom->GetCen(vCen);
        pGeomBuffer[i]->m_pExtraGeom->GetRootPoint(vCen);
        vsub(vTmp, vCen, v0);
        if (fMin > vlen(vTmp)) {
            fMin = vlen(vTmp);
            pClosestDoor = pGeomBuffer[i];
        }
    }
    return pClosestDoor;
}

// 0x002e594c: CKeycardReader::PostLoad (112 bytes)
bool CKeycardReader::PostLoad(ISerializerStream &stream) {
    bool result = ZEventBase::PostLoad(stream);
    bool includesSavedGame = stream.IsSavedGame();
    if (includesSavedGame) {
        Reset();
    }
    return result;
}

// 0x002e59bc: CKeycardReader::PostInit2 (536 bytes)
void CKeycardReader::PostInit2() {
    if (!m_rControlledObject) {
        LookForNearestDoor();
    }
    if (!m_rControlledObject) {
        m_pBaseGeom->m_pBaseGeom->GetOwnerRoom();
        return;
    }
    if (!m_pAction) {
        ZEventBase *pEvent = m_pBaseGeom->FindEvent("Action");
        if (pEvent) {
            m_pAction = static_cast<ZAction *>(pEvent)->FindAction(0, 0, AT_USEKEYCARD, 0);
        }
        if (!m_pAction) {
            m_pAction = ZAction::AddAction(m_pBaseGeom, "AllLevels/Actions/UseKeycard", "AllLevels/Actions/UseKeycard",
                AT_USEKEYCARD, m_msgUseKeycard, 0, 200, 0);
        }
    }
    MapKeycardTemplateNamesToGeoms();
    MapKeycardInstancesToGeoms();
    if (m_rControlledObject) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(m_rControlledObject);
        pGeom->SendCommand(m_msgRegisterKeycardReader, reinterpret_cast<void *>(m_pBaseGeom->GetRef()), 0);
        if (m_pBaseGeom->FindEvent("ElevatorButton")) {
            m_eObjectType = eElevator;
        }
        if (m_pAction) {
            eControlledObjecttype eObjectType = m_eObjectType;
            if (eObjectType == eDoor) {
                SDoorInfoRequest pDoorData;
                m_pBaseGeom->SendCommand(m_rControlledObject, m_msgRequestDoorInfo, &pDoorData);
                if (pDoorData.eDoorState == DSCLOSED) {
                    m_pAction->Show();
                } else {
                    m_pAction->Hide();
                }
            } else if (eObjectType == eElevator) {
                sQueryElevatorState Query;
                Query.ElevatorState = ES_NOTINIT;
                m_pBaseGeom->SendCommand(m_rControlledObject, m_msgRequestElevatorInfo, &Query);
                if (!Query.bDoorsClosed && Query.bThisLevel == eObjectType && Query.ElevatorState == ES_STOPPED) {
                    m_pAction->Hide();
                } else {
                    m_pAction->Show();
                }
            } else {
                ZDebugBreak();
            }
        }
    }
    DeactivateFrameUpdate();
}

// 0x002e5bd4: CKeycardReader::FrameUpdate (116 bytes)
void CKeycardReader::FrameUpdate() {
    sQueryElevatorState Query;
    Query.ElevatorState = ES_NOTINIT;
    m_pBaseGeom->SendCommand(m_rControlledObject, m_msgRequestElevatorInfo, &Query);
    if (Query.bDoorsClosed && Query.bThisLevel && Query.ElevatorState == ES_STOPPED) {
        m_pAction->Show();
        DeactivateFrameUpdate();
    }
}

// 0x002e5c48: CKeycardReader::Command (664 bytes)
int32 CKeycardReader::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgUseKeycard) {
        bool bIsValid = false;
        REF rKeyCard = GetKeyCard(reinterpret_cast<REF>(pData), bIsValid);
        if (!rKeyCard) {
            if (GetHM3GameData()->GetOSD()) {
                const char *szLevel = GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName();
                if (szLevel && strcmp(GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), "M00")) {
                    GetHM3GameData()->GetOSD()->AddInfo(
                        g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Info", "NeedKeycard"), true);
                }
            }
        } else {
            if (!m_bUseLnkAction) {
                if (bIsValid) {
                    PerformValidOperations(reinterpret_cast<REF>(pData));
                } else {
                    PerformInValidOperations(reinterpret_cast<REF>(pData));
                }
            } else {
                if (reinterpret_cast<REF>(pData) == GetHM3GameData()->m_rHitman) {
                    GetHM3GameData()->GetHitman()->StartActionUseKeyCard(
                        static_cast<ZItem *>(ZGEOM::RefToPtr(rKeyCard)), m_pBaseGeom, bIsValid);
                }
            }
        }
        return 0;
    }
    if (Msg == m_msgDetermineLnkObjLocation) {
        DetermineLnkObjLocation(static_cast<sQueryLnkObjLocation *>(pData));
        return 0;
    }
    if (Msg == m_msgDoorClosed) {
        if (m_pAction) {
            m_pAction->Show();
        }
        return 0;
    }
    if (Msg == m_msgElevatorStarted) {
        if (m_bElevRequested) {
            m_pAction->Hide();
        } else {
            m_pAction->Show();
        }
        return 0;
    }
    if (Msg == m_msgElevatorStopped) {
        sQueryElevatorState Query;
        Query.ElevatorState = ES_NOTINIT;
        m_pBaseGeom->SendCommand(m_rControlledObject, m_msgRequestElevatorInfo, &Query);
        if ((Query.ElevatorState != ES_NOTINIT && m_bElevRequested) || (!Query.bDoorsClosed && Query.bThisLevel)) {
            m_pAction->Hide();
            ActivateFrameUpdate(false);
        } else {
            m_pAction->Show();
        }
        m_bElevRequested = false;
        return 0;
    }
    if (Msg == m_msgInvalidKeyCardUsed) {
        PerformInValidOperations(reinterpret_cast<REF>(pData));
        return 0;
    }
    if (Msg == m_msgValidKeyCardUsed) {
        PerformValidOperations(reinterpret_cast<REF>(pData));
        return 0;
    }
    if (Msg == m_msgValidateKeycard) {
        ValidateKeyKard(reinterpret_cast<REF>(pData));
        return 0;
    }
    if (Msg == m_msgInvalidateKeycard) {
        InvalidateKeykard(reinterpret_cast<REF>(pData));
        return 0;
    }
    return 0;
}

// 0x002e5ee0: CKeycardReader::ValidateKeyKard (268 bytes)
void CKeycardReader::ValidateKeyKard(REF rKeycard) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rKeycard);
    ZItem *pItem = 0;
    ZItemTemplate *pItemTemplate;
    if (IsGeomType<ZItem>(pGeom)) {
        pItemTemplate = static_cast<ZItem *>(pGeom)->GetItemTemplate();
        pItem = static_cast<ZItem *>(pGeom);
    } else {
        pItemTemplate = static_cast<ZItemTemplate *>(pGeom);
    }
    REF rItemTemplate = pItemTemplate->GetRef();
    if (!m_rValidKeyCardTemplates.Exists(rItemTemplate)) {
        m_rValidKeyCardTemplates.Add(rItemTemplate);
    }
    if (pItem) {
        if (!m_rValidKeycardItems.Exists(rKeycard)) {
            m_rValidKeycardItems.Add(rKeycard);
        }
    }
}

// 0x002e5fec: CKeycardReader::InvalidateKeykard (292 bytes)
void CKeycardReader::InvalidateKeykard(REF rKeycard) {
    if (!m_rValidKeyCardTemplates.Count() && !m_rValidKeycardItems.Count()) {
        return;
    }
    ZGEOM *pGeom = ZGEOM::RefToPtr(rKeycard);
    ZItem *pItem = 0;
    ZItemTemplate *pItemTemplate;
    if (IsGeomType<ZItem>(pGeom)) {
        pItemTemplate = static_cast<ZItem *>(pGeom)->GetItemTemplate();
        pItem = static_cast<ZItem *>(pGeom);
    } else {
        pItemTemplate = static_cast<ZItemTemplate *>(pGeom);
    }
    REF rItemTemplate = pItemTemplate->GetRef();
    if (m_rValidKeyCardTemplates.Exists(rItemTemplate)) {
        m_rValidKeyCardTemplates.Remove(rItemTemplate);
    }
    if (pItem) {
        if (m_rValidKeycardItems.Exists(rKeycard)) {
            m_rValidKeycardItems.Remove(rKeycard);
        }
    }
}

// 0x002e6110: CKeycardReader::PerformValidOperations (312 bytes)
void CKeycardReader::PerformValidOperations(REF rOperator) {
    if (m_eObjectType == eElevator) {
        sQueryElevatorState Query;
        Query.ElevatorState = ES_NOTINIT;
        m_pBaseGeom->SendCommand(m_rControlledObject, m_msgRequestElevatorInfo, &Query);
        if (Query.ElevatorState != ES_NOTINIT && Query.ElevatorState != ES_MOVING_UP && Query.ElevatorState != ES_MOVING_DOWN) {
            m_pAction->Hide();
            ActivateFrameUpdate(false);
            m_bElevRequested = true;
        }
    } else {
        m_pAction->Hide();
    }
    if (m_msgObjectActivator == ZMSG_RequestDoorOpen) {
        zmsg_dooropen _xmit_data;
        ZGEOM *pGeom = ZGEOM::RefToPtr(m_rControlledObject);
        _xmit_data.roperator = rOperator;
        pGeom->SendCommand(ZMSG_RequestDoorOpen, &_xmit_data, 0);
    } else {
        m_pBaseGeom->SendCommand(m_rControlledObject, m_msgObjectActivator, reinterpret_cast<void *>(rOperator));
    }
    if (g_pSysInterface->m_pSoundDll) {
        GetHM3GameData()->GetAudioOSDInterface().StopCurrentSound();
        g_pSysInterface->m_pSoundDll->AddSound2d(m_sValidCardSound);
    }
}

// 0x002e6248: CKeycardReader::PerformInValidOperations (172 bytes)
void CKeycardReader::PerformInValidOperations(REF rOperator) {
    if (GetHM3GameData()->GetOSD()) {
        GetHM3GameData()->GetOSD()->AddInfo(
            g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Info", "InvalidKeycard"), true);
    }
    if (g_pSysInterface->m_pSoundDll) {
        GetHM3GameData()->GetAudioOSDInterface().StopCurrentSound();
        g_pSysInterface->m_pSoundDll->AddSound2d(m_sInvalidCardSound);
    }
}

// 0x002e62f4: CKeycardReader::DetermineLnkObjLocation (464 bytes)
void CKeycardReader::DetermineLnkObjLocation(sQueryLnkObjLocation *pQuery) {
    ZGEOM *pActor = ZGEOM::RefToPtr(pQuery->rLnkObj);
    ZGEOM *pDoor;
    M33 m0;
    M33 m1;
    M33 m2;
    V3 v0;
    V3 v1;
    V3 v2;
    SDoorInfoRequest sReq;
    V3 vDoorNormal;
    if (!pActor || !m_rControlledObject) {
        pQuery->bSameside = false;
        return;
    }
    pDoor = ZGEOM::RefToPtr(m_rControlledObject);
    pDoor->GetRootTM(m0, v0);
    m_pBaseGeom->GetRootTM(m1, v1);
    pActor->GetRootTM(m2, v2);
    vsub(v1, v1, v0);
    vsub(v2, v2, v0);
    m_pBaseGeom->SendCommand(m_rControlledObject, m_msgRequestDoorInfo, &sReq);
    vmmul(vDoorNormal, sReq.vReferenceNormal, m0);
    v1[1] = v2[1] = vDoorNormal[1];
    vnorm(v1);
    vnorm(v2);
    vnorm(vDoorNormal);
    float fDoorActor = ZDot(vDoorNormal, v1);
    float fDoorReader = ZDot(vDoorNormal, v2);
    if ((fDoorActor > 0.0f && fDoorReader > 0.0f) || (fDoorActor < 0.0f && fDoorReader < 0.0f)) {
        pQuery->bSameside = true;
    } else {
        pQuery->bSameside = false;
    }
}

// 0x002e64c4: CKeycardReader::GetKeyCard (316 bytes)
REF CKeycardReader::GetKeyCard(REF rOperator, bool &bIsValid) {
    bIsValid = false;
    REF rFoundKeyCard = 0;
    ZGEOM *pOperator = ZGEOM::RefToPtr(rOperator);
    if (IsGeomType<ZPlayer>(pOperator)) {
        REFTAB *pInventory = static_cast<ZHitman3 *>(pOperator)->GetInventory();
        if (pInventory) {
            RefRun RRun;
            pInventory->RunInitNxtRef(&RRun);
            REF rItem = pInventory->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZHM3Item *pItem = static_cast<ZHM3Item *>(ZGEOM::RefToPtr(rItem));
                if (pItem && stristr(pItem->GetItemTemplate()->Name(), "KeyCard")) {
                    rFoundKeyCard = rItem;
                    if (IsKeyCardValid(pItem)) {
                        bIsValid = true;
                        return rFoundKeyCard;
                    }
                }
                rItem = pInventory->RunNxtRef(&RRun);
            }
        }
    }
    return rFoundKeyCard;
}

// 0x002e6600: CKeycardReader::IsKeyCardValid (300 bytes)
bool CKeycardReader::IsKeyCardValid(ZHM3Item *pItem) {
    REF rKeyCardItem;
    REF rKeyCardTemplate;
    RefRun RRun;
    if (&m_rValidKeycardItems) {
        (&m_rValidKeycardItems)->RunInitNxtRef(&RRun);
        rKeyCardItem = (&m_rValidKeycardItems)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            if (pItem->GetRef() == rKeyCardItem) {
                return true;
            }
            rKeyCardItem = (&m_rValidKeycardItems)->RunNxtRef(&RRun);
        }
    }
    if (&m_rValidKeyCardTemplates) {
        RefRun RRun;
        (&m_rValidKeyCardTemplates)->RunInitNxtRef(&RRun);
        rKeyCardTemplate = (&m_rValidKeyCardTemplates)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            if (pItem->GetItemTemplate()->GetRef() == rKeyCardTemplate) {
                return true;
            }
            rKeyCardTemplate = (&m_rValidKeyCardTemplates)->RunNxtRef(&RRun);
        }
    }
    return false;
}

// 0x002e672c: CKeycardReader::MapKeycardTemplateNamesToGeoms (212 bytes)
void CKeycardReader::MapKeycardTemplateNamesToGeoms() {
    char *sString = new char[strlen(m_szKeyCardTemplates) + 1];
    memset(sString, 0, strlen(m_szKeyCardTemplates) + 1);
    strcpy(sString, m_szKeyCardTemplates);
    char sep[2] = "|";
    char *token = strtok(sString, sep);
    while (token != 0) {
        REF rItemTemplate = GetItemTemplateFromName(token);
        if (rItemTemplate) {
            m_rValidKeyCardTemplates.Add(rItemTemplate);
        }
        token = strtok(0, sep);
    }
    delete[] sString;
}

// 0x002e6800: CKeycardReader::GetItemTemplateFromName (248 bytes)
REF CKeycardReader::GetItemTemplateFromName(char *szName) {
    REFTAB &rItemTemplates = GetHM3GameData()->GetItemTemplates();
    REF rTemplate = 0;
    RefRun RRun;
    if (&rItemTemplates) {
        (&rItemTemplates)->RunInitNxtRef(&RRun);
        rTemplate = (&rItemTemplates)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rTemplate);
            if (pGeom && IsGeomType<ZItemTemplate>(pGeom) && stristr(pGeom->Name(), szName)) {
                return rTemplate;
            }
            rTemplate = (&rItemTemplates)->RunNxtRef(&RRun);
        }
    }
    return 0;
}

// 0x002e68f8: CKeycardReader::MapKeycardInstancesToGeoms (256 bytes)
void CKeycardReader::MapKeycardInstancesToGeoms() {
    const ZBaseGeom *pBaseGeom = g_pEngineData->m_pRoot->m_pBaseGeom;
    while (pBaseGeom) {
        if (IsGeomType<ZItem>(pBaseGeom)) {
            REF rItem = ParseItem(static_cast<ZItem *>(pBaseGeom->m_pExtraGeom));
            if (rItem && !m_rValidKeycardItems.Exists(rItem)) {
                m_rValidKeycardItems.Add(rItem);
            }
        }
        g_pEngineData->m_pRoot->RecurGetNextGroup(&pBaseGeom);
    }
}

// 0x002e69f8: CKeycardReader::ParseItem (384 bytes)
REF CKeycardReader::ParseItem(ZItem *pItem) {
    char cItemName[256];
    char cRealName[256];
    memset(cItemName, 0, sizeof(cItemName));
    memset(cRealName, 0, sizeof(cRealName));
    strcpy(cItemName, pItem->Name());
    char sep[2] = "!";
    char *token = strtok(cItemName, sep);
    while (token) {
        strcpy(cRealName, token);
        token = strtok(0, sep);
    }
    strcpy(sep, "|");
    REF retRef = 0;
    char *sString = new char[strlen(m_szKeyCard) + 1];
    memset(sString, 0, strlen(m_szKeyCard) + 1);
    strcpy(sString, m_szKeyCard);
    token = strtok(sString, sep);
    while (token) {
        if (stristr(token, cRealName)) {
            retRef = pItem->GetRef();
            break;
        }
        token = strtok(0, sep);
    }
    delete[] sString;
    return retRef;
}

// 0x002e6b78: __static_initialization_and_destruction_0 (1576 bytes)

// 0x002e71a0: __tcf_1 (28 bytes)

// 0x002e71bc: global constructors keyed to ZGEOM_KeycardReader_ClassInfo (28 bytes)

// 0x002e71d8: global destructors keyed to ZGEOM_KeycardReader_ClassInfo (28 bytes)

// 0x0045e9c0: CKeycardReader::GetProperties (12 bytes)
const ZPropertyInfo &CKeycardReader::GetProperties() const {
    return Info;
}

// 0x0045e9cc: ZFactoryProducer<CKeycardReader>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CKeycardReader>::Create(ZROUTCLASSINFO &);

