#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/cutsequence.h"
#include "engine/eventsbase/cutsequence2.h"
#include "engine/geomsbase/zlist.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsextend/ziklnkobj.h"
#include "engine/enginedata/geombuffer.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/osd.h"
#include "engine/system/actions_new.h"
#include "engine/drawing/renderbase.h"
#include "engine/globals/globals.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsbase/zlight.h"
#include "engine/geomsbase/zenvironment.h"
#include "engine/geomsextend/zplayer.h"
#include "openblood/refcast.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/eventsbase/zmatposanim.h"
#include "engine/animation/animation.h"
#include "hitman3/characters/hm3items.h"
#include "engine/geomsbase/zcamera.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/framestart.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/frameend.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/zassert.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zstring.h"

template <> ZGEOM *ref_cast<ZGEOM>(REF ref);

inline bool IsBaseGeomActive(const ZBaseGeom *pBaseGeom) {
    enum { InactiveControlShift = 10 };
    return ((static_cast<int32>(pBaseGeom->m_lControl) >> InactiveControlShift) ^ 1) & 1;
}

ZROUTCLASSINFO ZLIST_CutSequence_ClassInfo("ZLIST_CutSequence", sizeof(CCutSequence), 0, "CutSequence", "ZLIST", 1, ZEventBase::ROUTCASE_Command, 0);
LINKREFTAB *CCutSequenceList::m_pQueue = 0;
ZFactoryProducer<CCutSequence> CCutSequence_Producer("ZLIST_CutSequence", ZLIST_CutSequence_ClassInfo);
ZFactoryProducer<CCutSequence> CCutSequence_Producer2("CutSequence", ZLIST_CutSequence_ClassInfo);
Action::ZHandle a_DropCutSequence("DropCutSequence");
static Action::ZHandle a_DropCutSequence2("DropCutSequence2");
Action::ZHandle a_OverrideMap("OverrideMap");

ZROUTCLASSINFO ZLIST_CutSequenceList_ClassInfo("ZLIST_CutSequenceList", sizeof(CCutSequenceList), 0, "CutSequenceList", "ZLIST", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CCutSequenceList> CCutSequenceList_Producer("ZLIST_CutSequenceList", ZLIST_CutSequenceList_ClassInfo);
ZFactoryProducer<CCutSequenceList> CCutSequenceList_Producer2("CutSequenceList", ZLIST_CutSequenceList_ClassInfo);

ZROUTCLASSINFO ZLIST_CutSequenceInfo_ClassInfo("ZLIST_CutSequenceInfo", sizeof(CCutSequenceInfo), 0, "CutSequenceInfo", "ZLIST", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CCutSequenceInfo> CCutSequenceInfo_Producer("ZLIST_CutSequenceInfo", ZLIST_CutSequenceInfo_ClassInfo);
ZFactoryProducer<CCutSequenceInfo> CCutSequenceInfo_Producer2("CutSequenceInfo", ZLIST_CutSequenceInfo_ClassInfo);

ZROUTCLASSINFO ZLIST_CutSequenceObject_ClassInfo("ZLIST_CutSequenceObject", sizeof(CCutSequenceObject), 0, "CutSequenceObject", "ZLIST", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CCutSequenceObject> CCutSequenceObject_Producer("ZLIST_CutSequenceObject", ZLIST_CutSequenceObject_ClassInfo);
ZFactoryProducer<CCutSequenceObject> CCutSequenceObject_Producer2("CutSequenceObject", ZLIST_CutSequenceObject_ClassInfo);

ZROUTCLASSINFO ZLIST_CutSequenceCommand_ClassInfo("ZLIST_CutSequenceCommand", sizeof(CCutSequenceCommand), 0, "CutSequenceCommand", "ZLIST", 1, 0, 0);
ZFactoryProducer<CCutSequenceCommand> CCutSequenceCommand_Producer("ZLIST_CutSequenceCommand", ZLIST_CutSequenceCommand_ClassInfo);
ZFactoryProducer<CCutSequenceCommand> CCutSequenceCommand_Producer2("CutSequenceCommand", ZLIST_CutSequenceCommand_ClassInfo);

ZROUTCLASSINFO ZLIST_CutSequenceObjects_ClassInfo("ZLIST_CutSequenceObjects", sizeof(CCutSequenceObjects), 0, "CutSequenceObjects", "ZLIST", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CCutSequenceObjects> CCutSequenceObjects_Producer("ZLIST_CutSequenceObjects", ZLIST_CutSequenceObjects_ClassInfo);
ZFactoryProducer<CCutSequenceObjects> CCutSequenceObjects_Producer2("CutSequenceObjects", ZLIST_CutSequenceObjects_ClassInfo);

ZROUTCLASSINFO ZLIST_CutSequenceShowHide_ClassInfo("ZLIST_CutSequenceShowHide", sizeof(CCutSequenceShowHide), 0, "CutSequenceShowHide", "ZLIST", 1, 0, 0);
ZFactoryProducer<CCutSequenceShowHide> CCutSequenceShowHide_Producer("ZLIST_CutSequenceShowHide", ZLIST_CutSequenceShowHide_ClassInfo);
ZFactoryProducer<CCutSequenceShowHide> CCutSequenceShowHide_Producer2("CutSequenceShowHide", ZLIST_CutSequenceShowHide_ClassInfo);

ZROUTCLASSINFO ZLIST_CutsequenceShowSubtitle_ClassInfo("ZLIST_CutsequenceShowSubtitle", sizeof(CCutsequenceShowSubtitle), 0, "CutsequenceShowSubtitle", "ZLIST", 1, 0, 0);
ZFactoryProducer<CCutsequenceShowSubtitle> CCutsequenceShowSubtitle_Producer("ZLIST_CutsequenceShowSubtitle", ZLIST_CutsequenceShowSubtitle_ClassInfo);
ZFactoryProducer<CCutsequenceShowSubtitle> CCutsequenceShowSubtitle_Producer2("CutsequenceShowSubtitle", ZLIST_CutsequenceShowSubtitle_ClassInfo);

ZROUTCLASSINFO ZGROUP_CutSequenceProxy_ClassInfo("ZGROUP_CutSequenceProxy", sizeof(CCutSequenceProxy), 0, "CutSequenceProxy", "ZGROUP", 1, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CCutSequenceProxy> CCutSequenceProxy_Producer("ZGROUP_CutSequenceProxy", ZGROUP_CutSequenceProxy_ClassInfo);
ZFactoryProducer<CCutSequenceProxy> CCutSequenceProxy_Producer2("CutSequenceProxy", ZGROUP_CutSequenceProxy_ClassInfo);

ZROUTCLASSINFO ZGEOM_CutSequenceMove_ClassInfo("ZGEOM_CutSequenceMove", sizeof(CCutSequenceMove), 0, "CutSequenceMove", "ZGEOM", 1, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CCutSequenceMove> CCutSequenceMove_Producer("ZGEOM_CutSequenceMove", ZGEOM_CutSequenceMove_ClassInfo);
ZFactoryProducer<CCutSequenceMove> CCutSequenceMove_Producer2("CutSequenceMove", ZGEOM_CutSequenceMove_ClassInfo);

ZROUTCLASSINFO ZGEOM_CutSeqDeleteObject_ClassInfo("ZGEOM_CutSeqDeleteObject", sizeof(ZCutSeqDeleteObj), 0, "CutSeqDeleteObject", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZCutSeqDeleteObj> ZCutSeqDeleteObj_Producer("ZGEOM_CutSeqDeleteObject", ZGEOM_CutSeqDeleteObject_ClassInfo);
ZFactoryProducer<ZCutSeqDeleteObj> ZCutSeqDeleteObj_Producer2("CutSeqDeleteObject", ZGEOM_CutSeqDeleteObject_ClassInfo);

ZROUTCLASSINFO ZLIST_ExternCutSequenceCommand_ClassInfo("ZLIST_ExternCutSequenceCommand", sizeof(CExternCutSequenceCommand), 0, "ExternCutSequenceCommand", "ZLIST", 1, 0, 0);
ZFactoryProducer<CExternCutSequenceCommand> CExternCutSequenceCommand_Producer("ZLIST_ExternCutSequenceCommand", ZLIST_ExternCutSequenceCommand_ClassInfo);
ZFactoryProducer<CExternCutSequenceCommand> CExternCutSequenceCommand_Producer2("ExternCutSequenceCommand", ZLIST_ExternCutSequenceCommand_ClassInfo);

ZROUTCLASSINFO ZGEOM_CutSeqBlood_ClassInfo("ZGEOM_CutSeqBlood", sizeof(ZCutSeqBlood), 0, "CutSeqBlood", "ZGEOM", 0, ZEventBase::ROUTCASE_Command | 0x200, 0);
ZFactoryProducer<ZCutSeqBlood> ZCutSeqBlood_Producer("ZGEOM_CutSeqBlood", ZGEOM_CutSeqBlood_ClassInfo);
ZFactoryProducer<ZCutSeqBlood> ZCutSeqBlood_Producer2("CutSeqBlood", ZGEOM_CutSeqBlood_ClassInfo);

ZROUTCLASSINFO ZGEOM_PushSceneOnKeyStart_ClassInfo("ZGEOM_PushSceneOnKeyStart", sizeof(ZCutPushSceneOnKeyStart), 0, "PushSceneOnKeyStart", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZCutPushSceneOnKeyStart> ZCutPushSceneOnKeyStart_Producer("ZGEOM_PushSceneOnKeyStart", ZGEOM_PushSceneOnKeyStart_ClassInfo);
ZFactoryProducer<ZCutPushSceneOnKeyStart> ZCutPushSceneOnKeyStart_Producer2("PushSceneOnKeyStart", ZGEOM_PushSceneOnKeyStart_ClassInfo);
Action::ZHandle a_KeyStart("KeyStart");

char SSequenceInfo::animname[64];

// 0x001d8b50: CCutSequence::CCutSequence (48 bytes)
CCutSequence::CCutSequence() {}

// 0x001d8b80: CCutSequence::CopyData (8 bytes)
void CCutSequence::CopyData(ZEventBase *pSource) {}

// 0x001d8b88: CCutSequence::Init (168 bytes)
void CCutSequence::Init() {
    m_msgRequestData = g_pEngineData->RegisterZMsg("CutSequenceRequestData", 0, 0, 0);
    m_msgPause = g_pEngineData->RegisterZMsg("Pause", 0, 0, 0);
    m_msgUnpause = g_pEngineData->RegisterZMsg("UnPause", 0, 0, 0);
}

// 0x001d8c30: CCutSequence::PostLoad (136 bytes)
bool CCutSequence::PostLoad(ISerializerStream &stream) {
    bool bLoaded = ZEventBase::PostLoad(stream);
    bool bSavedGame = stream.IsSavedGame();
    m_SequenceData.fStart = m_SequenceData_fStart;
    m_SequenceData.fEnd = m_SequenceData_fEnd;
    m_SequenceData.bResetStateAfterCut = m_SequenceData_bResetStateAfterCut;
    if (bSavedGame) {
        Reset();
    }
    return bLoaded;
}

// 0x001d8cb8: CCutSequence::Command (28 bytes)
int32 CCutSequence::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgRequestData) {
        *static_cast<TSequenceData **>(pData) = &m_SequenceData;
    }
    return 0;
}

static const char *CutSequenceActionMap = "CutSequence={DropCutSequence=|tap(gc,cross) tap(gc,start);DropCutSequence2=tap(kb,esc);OverrideMap=hold(kb,m);};";

// 0x001d8cd4: CCutSequenceList::CCutSequenceList (176 bytes)
CCutSequenceList::CCutSequenceList()
    : bStartCounter(false),
      m_rDestGroup(0),
      m_rActiveCamera(0),
      m_rActivater(0),
      m_Sequence(),
      m_bCreateParentGroups(false),
      m_bUseSWLight(false),
      m_bCollisionDisabled(false),
      m_bInSequence(false),
      m_bQuit(false),
      m_bCreatedParentGroup(false),
      m_Events(16, 0),
      m_fStartTime(0),
      m_fEndTime(0.0f),
      m_iNextEventFrame(0),
      m_iNextEvent(-1),
      m_rtDuplicateList(16, 4),
      m_rtPushStateList(16, 4),
      m_bMoveMatPosAnims(false) {}

// 0x001d8d84: CCutSequenceList::RegisterInstance (116 bytes)
void CCutSequenceList::RegisterInstance(uint32 lInstanceCount) {
    if (lInstanceCount == 0 || m_pQueue == 0)
        m_pQueue = new LINKREFTAB(4, 2);
    m_lTestStartNr = lInstanceCount;
}

// 0x001d8df8: CCutSequenceList::~CCutSequenceList (328 bytes)
CCutSequenceList::~CCutSequenceList() {
    if (m_pQueue) {
        m_pQueue->RemoveIfExists(m_pBaseGeom->GetRef());
        if (m_pQueue->Count() == 0) {
            delete m_pQueue;
        }
        m_pQueue = 0;
    }
    if (m_bInSequence && m_bFullScreen) {
        ZRender *pRender = g_pSysInterface->WindowFirst;
        if (pRender->m_lInCutSequence) {
            --pRender->m_lInCutSequence;
            pRender->m_bUseSWLight = false;
        }
    }
}

// 0x001d8f40: CCutSequenceList::~CCutSequenceList (344 bytes)

// 0x001d9098: CCutSequenceList::CopyData (8 bytes)
void CCutSequenceList::CopyData(ZEventBase *pSource) {}

// 0x001d90a0: CCutSequenceList::Init (820 bytes)
void CCutSequenceList::Init() {
    m_msgStart = g_pEngineData->RegisterZMsg("CutSequence_Start", 0, 0, 0);
    m_msgEnd = g_pEngineData->RegisterZMsg("CutSequence_End", 0, 0, 0);
    m_msgBegin = g_pEngineData->RegisterZMsg("CutSequence_Begin", 0, 0, 0);
    m_msgLastFrame = g_pEngineData->RegisterZMsg("CutSequence_LastFrame", 0, 0, 0);
    m_msgRequestData = g_pEngineData->RegisterZMsg("CutSequenceRequestData", 0, 0, 0);
    m_msgRequestInfo = g_pEngineData->RegisterZMsg("CutSequenceRequestInfo", 0, 0, 0);
    m_msgActivate = g_pEngineData->RegisterZMsg("Activate", 0, 0, 0);
    m_msgPause = g_pEngineData->RegisterZMsg("Pause", 0, 0, 0);
    m_msgUnpause = g_pEngineData->RegisterZMsg("UnPause", 0, 0, 0);
    m_msgSetDestPos = g_pEngineData->RegisterZMsg("CutSequence_SetDestPos", 0, 0, 0);
    m_msgEnableInfoDisplay = g_pEngineData->RegisterZMsg("MSG_ENABLEINFODISPLAY", 0, 0, 0);
    m_msgDeleteObject = g_pEngineData->RegisterZMsg("MSG_DELETEOBJECT", 0, 0, 0);
    m_msgAddCamera = g_pEngineData->RegisterZMsg("Camera_Add", 0, 0, 0);
    m_msgAddCamWithPrio = g_pEngineData->RegisterZMsg("Camera_AddWithPrio", 0, 0, 0);
    m_msgRemoveCamera = g_pEngineData->RegisterZMsg("Camera_Remove", 0, 0, 0);
    m_msgAddForceCamera = g_pEngineData->RegisterZMsg("MainCameraControl_AddForceCamera", 0, 0, 0);
    m_msgRemoveForceCamera = g_pEngineData->RegisterZMsg("MainCameraControl_RemoveForceCamera", 0, 0, 0);
    m_msgStartScene = g_pEngineData->RegisterZMsg("CutSequence_StartScene", 0, 0, 0);
    m_Sequence.Reset(static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->Count());
    LoadInit();
}

// 0x001d93d4: CCutSequenceList::LoadInit (148 bytes)
void CCutSequenceList::LoadInit() {
    m_bSetListener = false;
    for (ZCutSequenceListSequence *pSequence = m_Sequence.Begin(); pSequence != m_Sequence.End(); ++pSequence) {
        pSequence->Start = false;
        pSequence->Stop = false;
    }
#if defined(OPENBLOOD_TARGET_PS2)
    g_pEngineData->GetSceneCom()->SetVal("16_9_Queue", reinterpret_cast<int32>(m_pQueue), CCOM_TYPE_INT32);
#else
    g_pEngineData->GetSceneCom()->CSharedCom::AddValOfType("16_9_Queue", CCOM_FORMAT_int32, CCOM_TYPE_INT32, reinterpret_cast<const char *>(&m_pQueue), sizeof(m_pQueue));
#endif
    Action::instance->AddBindings(CutSequenceActionMap);
}

// 0x001d9468: CCutSequenceList::LoadInit2 (164 bytes)
void CCutSequenceList::LoadInit2() {
    REF cutSequenceObjects = CComRead(g_pEngineData->GetSceneCom(), "rCutSequenceObjects");
    m_pCutSequenceObjects = static_cast<ZLIST *>(ZGEOM::RefToPtr(cutSequenceObjects));
    REF hideObjects = CComRead(g_pEngineData->GetSceneCom(), "HiddenCutsequenceObjects");
    m_pHideObjects = static_cast<ZLIST *>(ZGEOM::RefToPtr(hideObjects));
}

// 0x001d950c: CCutSequenceList::Init2 (220 bytes)
void CCutSequenceList::Init2() {
    m_rSortCameraList = CComRead(g_pEngineData->GetSceneCom(), "rActiveCameraList");
    for (uint32 i = 0; i < m_Sequence.GetSize(); ++i) {
        ZLIST *pList = GetSequence(i);
        if (!pList)
            continue;
        TSequenceData *pSequenceData = GetSequenceData(pList);
        if (!pSequenceData)
            continue;
        if (m_fEndTime < pSequenceData->fEnd) {
            m_fEndTime = pSequenceData->fEnd;
        }
    }
    LoadInit2();
}

// 0x001d95e8: CCutSequenceList::AddEvent (80 bytes)
void CCutSequenceList::AddEvent(CCutSequenceEvent *pCutEvent) {
    m_Events.LINKSORTREFTAB::AddSort(reinterpret_cast<REF>(pCutEvent), float(pCutEvent->GetFrameNr()), 0);
}

// 0x001d9638: CCutSequenceList::End (8 bytes)
void CCutSequenceList::End() {}

// 0x001d9640: CCutSequenceList::FindDuplicateObject (132 bytes)
REF *CCutSequenceList::FindDuplicateObject(REF rObject) {
    if (&m_rtDuplicateList) {
        RefRun run;
        (&m_rtDuplicateList)->RunInitNxtRef(&run);
        SDuplicateObject *pDuplicate = reinterpret_cast<SDuplicateObject *>((&m_rtDuplicateList)->RunNxtRefPtr(&run));
        while (pDuplicate) {
            if (pDuplicate->rCutObject == rObject)
                return &pDuplicate->rGeom;
            pDuplicate = reinterpret_cast<SDuplicateObject *>((&m_rtDuplicateList)->RunNxtRefPtr(&run));
        }
    }
    return 0;
}

// 0x001d96c4: CCutSequenceList::GetIKLnkObj (204 bytes)
ZIKLNKOBJ *CCutSequenceList::GetIKLnkObj(ZGEOM *pGeom) {
    if (!pGeom || !IsGeomType<ZGROUP>(pGeom))
        return 0;
    ZBaseGeom *child = static_cast<ZGROUP *>(pGeom)->m_pGroupLast;
    while (ForNotGroupsCheck(child)) {
        ZGEOM *object = child->m_pExtraGeom;
        if (object) {
            if (IsGeomType<ZIKLNKOBJ>(object))
                return static_cast<ZIKLNKOBJ *>(object);
            object->GetObjectId();
        }
        child = child->GetPrev();
    }
    return 0;
}

// 0x001d9790: CCutSequenceList::GetObjectName (72 bytes)
const char *CCutSequenceList::GetObjectName(const ZBaseGeom *pObject) {
    const char *szName;
    if (pObject->m_Name) {
        szName = pObject->m_Name;
    } else {
        szName = "<NONAME>";
    }
    const char *pBang = strrchr(szName, '!');
    return pBang ? pBang + 1 : szName;
}

// 0x001d97d8: CCutSequenceList::SearchInHideList (208 bytes)
REF CCutSequenceList::SearchInHideList(const REF rCutGeom) {
    ZBaseGeom *pCutGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rCutGeom);
    const char *szCutName = GetObjectName(pCutGeom);
    if (m_pHideObjects && m_pHideObjects->m_pZList) {
        RefRun RRun;
        m_pHideObjects->m_pZList->RunInitNxtRef(&RRun);
        REF rHideGeom = m_pHideObjects->m_pZList->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZBaseGeom *pGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rHideGeom);
            if (pGeom) {
                const char *szRootName = GetObjectName(pGeom);
                if (strcasecmp(szRootName, szCutName) == 0)
                    return rHideGeom;
            }
            rHideGeom = m_pHideObjects->m_pZList->RunNxtRef(&RRun);
        }
    }
    return 0;
}

// 0x001d98a8: CCutSequenceList::GetRootGeom (320 bytes)
REF CCutSequenceList::GetRootGeom(const REF rCutGeom) {
    REF rRootGeom;
    ZBaseGeom *pCutBaseGeom = ZBaseGeom::RefToPtr(rCutGeom);
    if (m_pCutSequenceObjects) {
        if (m_pCutSequenceObjects->m_pZList) {
            RefRun RRun;
            m_pCutSequenceObjects->m_pZList->RunInitNxtRef(&RRun);
            rRootGeom = m_pCutSequenceObjects->m_pZList->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZBaseGeom *pRootBaseGeom = ZBaseGeom::RefToPtr(rRootGeom);
                if (pRootBaseGeom && stricmpend(pRootBaseGeom->Name(), pCutBaseGeom->Name()) == 0)
                    return rRootGeom;
                rRootGeom = m_pCutSequenceObjects->m_pZList->RunNxtRef(&RRun);
            }
        }
        rRootGeom = rCutGeom;
        GetBaseGeom()->SendCommand(m_pCutSequenceObjects, g_pEngineData->RegisterZMsg("CutSequence_RootGeom", 0, 0, 0), &rRootGeom);
        if (rRootGeom != rCutGeom)
            return rRootGeom;
    }
    return 0;
}

// 0x001d99e8: CCutSequenceList::GetObjectRef (2900 bytes)
REF CCutSequenceList::GetObjectRef(const char *name, REFTAB *RefTab, TSequenceInfo *pSequenceInfo) {
    REF *pRef;
    REF rSequenceObject;
    if (&m_rtDuplicateList) {
        RefRun RRun;
        (&m_rtDuplicateList)->RunInitNxtRef(&RRun);
        for (;;) {
            pRef = (&m_rtDuplicateList)->RunNxtRefPtr(&RRun);
            if (!pRef)
                break;
            ZBaseGeom *pDuplicate = ZBaseGeom::RefToPtr(*pRef);
            if (pDuplicate && !stricmpend(pDuplicate->Name(), name)) {
                pRef[2]++;
                return pRef[0];
            }
        }
    }
    if (&m_rtPushStateList) {
        RefRun RRun;
        (&m_rtPushStateList)->RunInitNxtRef(&RRun);
        for (;;) {
            pRef = (&m_rtPushStateList)->RunNxtRefPtr(&RRun);
            if (!pRef)
                break;
            ZBaseGeom *pState = ZBaseGeom::RefToPtr(*pRef);
            if (pState && !stricmpend(pState->Name(), name)) {
                pRef[2]++;
                return pRef[0];
            }
        }
    }
    RefRun RRun;
    char szDebugText[256];
    if (RefTab) {
        RefTab->RunInitNxtRef(&RRun);
        for (rSequenceObject = RefTab->RunNxtRef(&RRun); RRun._RunPtr; rSequenceObject = RefTab->RunNxtRef(&RRun)) {
            ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rSequenceObject);
            if (pBaseGeom && !stricmpend(pBaseGeom->Name(), name)) {
                if (!g_pSysInterface->m_bWantBlood && pBaseGeom->GetGeom()->FindEvent("CutSeqBlood"))
                    return 0;
                REF rHideGeom = SearchInHideList(rSequenceObject);
                ZBaseGeom *pHideGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rHideGeom);
                if (pHideGeom) {
                    pHideGeom->Hide(true);
                    m_HiddenObjects.Add(rHideGeom);
                    if (IsGeomType<ZGROUP>(pBaseGeom->GetGeom()) && IsGeomType<ZLNKOBJ>(static_cast<ZGROUP *>(pBaseGeom->GetGeom())->m_pGroupFirst->GetGeom()) && IsGeomType<ZGROUP>(pHideGeom->GetGeom()) && IsGeomType<ZLNKOBJ>(static_cast<ZGROUP *>(pHideGeom->GetGeom())->m_pGroupFirst->GetGeom()))
                        static_cast<ZLNKOBJ *>(static_cast<ZGROUP *>(pBaseGeom->GetGeom())->m_pGroupFirst->GetGeom())->SetVariantId(static_cast<ZLNKOBJ *>(static_cast<ZGROUP *>(pHideGeom->GetGeom())->m_pGroupFirst->GetGeom())->GetVariantId());
                }
                REF rReturnGeom;
                if (!m_bForceNoCopy && !pBaseGeom->Active()) {
                    ZGROUP *pDest = g_pEngineData->m_pRoot;
                    REF rRootGeom = GetRootGeom(rSequenceObject);
                    ZBaseGeom *pRootBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rRootGeom);
                    if (pRootBaseGeom) {
                        ZIKLNKOBJ *pClipIKLnkObj = GetIKLnkObj(pBaseGeom->GetGeom());
                        ZIKLNKOBJ *pRootIKLnkObj = GetIKLnkObj(pRootBaseGeom->GetGeom());
                        if (pClipIKLnkObj && pRootIKLnkObj) {
                            if (pSequenceInfo && pSequenceInfo->bDead)
                                pRootIKLnkObj->SendCommand(pRootIKLnkObj, g_pEngineData->RegisterZMsg("Msg_InstantDeath", 0, 0, 0), 0);
                            pRootIKLnkObj->PushState();
                            if (m_bMustFinish || (pSequenceInfo && !pSequenceInfo->bKeepPosAfterCut)) {
                                if (IsGeomType<ZPlayer>(pRootIKLnkObj)) {
                                    m_bCollisionDisabled = true;
                                    static_cast<ZPlayer *>(pRootIKLnkObj)->DisableCollision();
                                }
                            }
                            if (IsGeomType<ZPlayer>(pRootIKLnkObj)) {
                                if (static_cast<ZPlayer *>(pRootIKLnkObj)->IsAiming())
                                    static_cast<ZPlayer *>(pRootIKLnkObj)->RemoveAimTarget(0.0f, 0);
                            }
                            pRef = m_rtPushStateList.Add(rRootGeom);
                            pRef[0] = 0;
                            pRef[3] = 0;
                            if (pSequenceInfo) {
                                if (pSequenceInfo->bHideObjsInHand && IsGeomType<ZLNKWHANDS>(pRootIKLnkObj)) {
                                    if (static_cast<ZLNKWHANDS *>(pRootIKLnkObj)->GetRHandItem())
                                        static_cast<ZLNKWHANDS *>(pRootIKLnkObj)->GetRHandItem()->Hide(true);
                                    if (static_cast<ZLNKWHANDS *>(pRootIKLnkObj)->GetLHandItem())
                                        static_cast<ZLNKWHANDS *>(pRootIKLnkObj)->GetLHandItem()->Hide(true);
                                }
                                pRef[0] = pSequenceInfo->bKeepPosAfterCut;
                            }
                            pRef[1] = 1;
                            pRef[2] = rSequenceObject;
                            pRootBaseGeom->Hide(false);
                            return rRootGeom;
                        }
                        pRootBaseGeom->Hide(true);
                        pDest = static_cast<ZGROUP *>(pRootBaseGeom->Parent()->GetGeom());
                    }
                    if (m_bCreateParentGroups) {
                        pDest = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rDestGroup));
                        pDest->CreateParentsRecur(static_cast<ZGROUP *>(pBaseGeom->Parent()->GetGeom()), &pDest, true);
                        pDest->MakeActive();
                    }
                    ZGEOM *pZNewGeom = pBaseGeom->GetGeom()->Duplicate(pDest, 0, true);
                    pZNewGeom->MakeDynamic(true);
                    pZNewGeom->SetAutoRoomAssign(true);
                    SetObjectTM(pZNewGeom->GetRef(), pBaseGeom->GetRef());
                    if (!pZNewGeom)
                        return 0;
                    ZMatPosAnim *pMatPosAnimEvent = static_cast<ZMatPosAnim *>(pZNewGeom->FindEvent("MatPosAnim"));
                    if (pMatPosAnimEvent) {
                        if (pBaseGeom->Parent()->GetGeom()) {
                            V3 v;
                            M33 m;
                            pBaseGeom->Parent()->GetGeom()->GetRootTM(m, v);
                            if (m_rPositionObject) {
                                ZBaseGeom *pPositionGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(m_rPositionObject);
                                if (pPositionGeom) {
                                    M33 m2;
                                    pPositionGeom->GetRootTM(m2, v);
                                    mmmul(m, m2);
                                }
                            }
                            pMatPosAnimEvent->SetRotMat(m);
                            if (m_bMoveMatPosAnims)
                                pMatPosAnimEvent->SetOffset(v);
                            pMatPosAnimEvent->RunOffscreen(true);
                        }
                    }
                    pZNewGeom->DoInit();
                    if (IsGeomType<ZGROUP>(pZNewGeom)) {
                        for (ZBaseGeom *pBaseGeom = pZNewGeom->m_pBaseGeom; pBaseGeom; pZNewGeom->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom))) {
                            ZASSERT(!IsGeomType<ZGROUP>(pBaseGeom));
                            if (!pBaseGeom->Parent() || !(pBaseGeom->Parent()->Control() & (BASEGEOM_HasDynamicParent | BASEGEOM_Dynamic)))
                                pBaseGeom->MakeDynamic(true);
                            if (IsGeomType<ZLIGHT>(pBaseGeom))
                                pBaseGeom->LightNotifyPotentialDetachment(true);
                            pBaseGeom->SetControl(BASEGEOM_UpdateLight, 0);
                        }
                    } else {
                        ZASSERT(!IsGeomType<ZGROUP>(pZNewGeom));
                        if (!pZNewGeom->Parent() || !(pZNewGeom->Parent()->Control() & (BASEGEOM_HasDynamicParent | BASEGEOM_Dynamic)))
                            pZNewGeom->MakeDynamic(true);
                        if (IsGeomType<ZLIGHT>(pZNewGeom))
                            pZNewGeom->m_pBaseGeom->LightNotifyPotentialDetachment(true);
                        pZNewGeom->m_pBaseGeom->SetControl(BASEGEOM_UpdateLight, 0);
                    }
                    REF rNewGeom = pZNewGeom->GetRef();
                    pZNewGeom->MakeActive();
                    if (!ZGEOM::RefToPtr(rNewGeom))
                        continue;
                    pRef = m_rtDuplicateList.Add(rNewGeom);
                    pRef[0] = 0;
                    pRef[1] = 1;
                    pRef[2] = pBaseGeom->GetRef();
                    if (IsGeomType<ZENVIRONMENT>(pBaseGeom)) {
                        pRef[3] = pBaseGeom->IsActive();
                        pBaseGeom->MakeActive();
                    }
                    ZIKLNKOBJ *pIKLnkObj = GetIKLnkObj(pZNewGeom);
                    if (pIKLnkObj)
                        pIKLnkObj->SetCutSequence(true);
                    pZNewGeom->Hide(false);
                    rReturnGeom = rNewGeom;
                } else {
                    REF rRootGeom = GetRootGeom(rSequenceObject);
                    if (rRootGeom)
                        pBaseGeom = ZBaseGeom::RefToPtr(rRootGeom);
                    else
                        rRootGeom = pBaseGeom->GetRef();
                    pRef = m_rtPushStateList.Add(rRootGeom);
                    if (!pBaseGeom->Active()) {
                        pBaseGeom->MakeActive();
                        pRef[3] = 1;
                    } else {
                        pRef[3] = 0;
                    }
                    if (pSequenceInfo)
                        pRef[0] = pSequenceInfo->bKeepPosAfterCut;
                    else
                        pRef[0] = 0;
                    pRef[1] = 1;
                    pRef[2] = rSequenceObject;
                    ZIKLNKOBJ *pIKLnkObj = GetIKLnkObj(pBaseGeom->GetGeom());
                    if (pIKLnkObj)
                        pIKLnkObj->PushState();
                    else
                        pBaseGeom->GetGeom()->PushState();
                    rReturnGeom = rRootGeom;
                }
                ZGeomBuffer::m_Instance->GeomRefToBasePtr(rReturnGeom)->SendCommandRecursive(g_pEngineData->RegisterZMsg("RunOffScreen", 0, 0, 0), reinterpret_cast<void *>(1), 0);
                return rReturnGeom;
            }
        }
    }
    return 0;
}

// 0x001da53c: CCutSequenceList::SetObjectTM (200 bytes)
void CCutSequenceList::SetObjectTM(REF rObject, REF rPosObject) {
    ZBaseGeom *pPosObject = ZBaseGeom::RefToPtr(rPosObject);
    M33 m;
    V3 p;
    if (m_rPositionObject == 0) {
        pPosObject->GetRootTM(m, p);
        SetObjectTM(rObject, m, p);
    } else {
        pPosObject->GetMat(m);
        pPosObject->GetPos(p);
        ZBaseGeom *pRootObject = ZBaseGeom::RefToPtr(m_rPositionObject);
        pRootObject->GetRootMatPos(m, p);
        SetObjectTM(rObject, m, p);
    }
}

// 0x001da604: CCutSequenceList::SetObjectTM (164 bytes)
void CCutSequenceList::SetObjectTM(REF rObject, float *m, float *p) {
    ZBaseGeom *object = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rObject);
    if (object) {
        ZIKLNKOBJ *linkedObject = GetIKLnkObj(object->m_pExtraGeom);
        if (linkedObject)
            linkedObject->MoveToMatPos(m, p);
        else
            object->SetRootTM(m, p);
    }
}

// 0x001da6a8: CCutSequenceList::GetSequence (144 bytes)
ZLIST *CCutSequenceList::GetSequence(int32 nr) {
    int32 index = 0;
    if (static_cast<ZLIST *>(m_pBaseGeom)->m_pZList) {
        RefRun run;
        static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->RunInitNxtRef(&run);
        REF sequence = static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->RunNxtRef(&run);
        while (run._RunPtr) {
            if (index++ == nr)
                return static_cast<ZLIST *>(ZGEOM::RefToPtr(sequence));
            sequence = static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->RunNxtRef(&run);
        }
    }
    return 0;
}

// 0x001da738: CCutSequenceList::GetSequenceData (56 bytes)
TSequenceData *CCutSequenceList::GetSequenceData(ZLIST *pSequence) {
    TSequenceData *pData = 0;
    m_pBaseGeom->SendCommand(pSequence, m_msgRequestData, &pData);
    return pData;
}

// 0x001da770: CCutSequenceList::GetSequenceInfo (64 bytes)
TSequenceInfo *CCutSequenceList::GetSequenceInfo(ZLIST *pSequence, const char *szName) {
    SSequenceInfoRequest request = { szName, 0 };
    m_pBaseGeom->SendCommand(pSequence, m_msgRequestInfo, &request);
    return request.pInfo;
}

// 0x001da7b0: CCutSequenceList::CorrectLight (344 bytes)
void CCutSequenceList::CorrectLight(ZBaseGeom *pBaseGeom) {
    if (!pBaseGeom)
        return;
    if (IsGeomType<ZLIGHT>(pBaseGeom)) {
        if (!g_pRenderDll->m_pPrimControl->IsPrimUnique(pBaseGeom->GetPrimHandle())) {
            pBaseGeom->SetPrim(g_pRenderDll->m_pPrimControl->CopyPrim(pBaseGeom->GetPrimHandle(), 0));
        }
    }
    if (!IsGeomType<ZGROUP>(pBaseGeom))
        return;
    for (ZBaseGeom *pBaseGeom1 = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom)->m_pGroupFirst; pBaseGeom1; pBaseGeom1 = pBaseGeom1->Next()) {
        CorrectLight(pBaseGeom1);
    }
}

// 0x001da908: CCutSequenceList::ActivateSecondaryAnimations (672 bytes)
void CCutSequenceList::ActivateSecondaryAnimations(ZLIST *pList, float fTimeElapsed) {
    REFTAB *RefTab = pList->m_pZList;
    if (!RefTab)
        return;
    RefRun RRun;
    RefTab->RunInitNxtRef(&RRun);
    REF Ref = RefTab->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(Ref);
        if (pBaseGeom && !strstr(pBaseGeom->Name(), "Position")) {
            TSequenceInfo *pSequenceInfo = GetSequenceInfo(pList, pBaseGeom->Name());
            REF rObject = GetObjectRef(pBaseGeom->Name(), RefTab, pSequenceInfo);
            if (rObject) {
                pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rObject);
                if (pSequenceInfo) {
                    ZIKLNKOBJ *pIKLnkObj = GetIKLnkObj(pBaseGeom->m_pExtraGeom);
                    if (pSequenceInfo->bAnimation && pIKLnkObj && pSequenceInfo->fAnimEnd < fTimeElapsed) {
                        if (pSequenceInfo->iAnimNr + 1 < pSequenceInfo->rPositions.Count()) {
                            pSequenceInfo->iAnimNr++;
                            int nr = pSequenceInfo->iAnimNr;
                            char *anim = pSequenceInfo->GetAnimation(nr);
                            if (anim) {
                                if (pSequenceInfo->bPosition) {
                                    REF rPosition;
                                    if (pSequenceInfo->rPositions.Count() != 0)
                                        rPosition = pSequenceInfo->rPositions[nr];
                                    else
                                        rPosition = pSequenceInfo->rPosition;
                                    SetObjectTM(rObject, rPosition);
                                }
                                Animation::Header *pAnimHeader = pIKLnkObj->GetAnim(anim);
                                pSequenceInfo->fAnimEnd += static_cast<float>(pAnimHeader->m_Frames - 1);
                                pIKLnkObj->ActivateAnim(pIKLnkObj->GetAnimHeaderFromVariation(pIKLnkObj->GetAnimVariationHandle(anim)), 0x11);
                                pIKLnkObj->UpdateGeometry(true);
                            }
                        }
                    }
                }
            }
        }
        Ref = RefTab->RunNxtRef(&RRun);
    }
}

// 0x001daba8: CCutSequenceList::ActivateSequenceObjects (1140 bytes)
void CCutSequenceList::ActivateSequenceObjects(ZLIST *pList) {
    (g_pSysInterface->FrameTime - m_fStartTime) * 25;
    REFTAB *RefTab = pList->m_pZList;
    if (!RefTab)
        return;
    RefRun RRun;
    char szDebugText[256];
    RefTab->RunInitNxtRef(&RRun);
    REF Ref = RefTab->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(Ref);
        if (pBaseGeom && !strstr(pBaseGeom->Name(), "Position")) {
            const char *szBaseName = GetObjectName(pBaseGeom);
            TSequenceInfo *pSequenceInfo = GetSequenceInfo(pList, szBaseName);
            REF rObject = GetObjectRef(szBaseName, RefTab, pSequenceInfo);
            if (rObject) {
                pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rObject);
                CorrectLight(pBaseGeom);
                if (pSequenceInfo) {
                    ZIKLNKOBJ *pIKLnkObj = GetIKLnkObj(pBaseGeom->m_pExtraGeom);
                    if (pSequenceInfo->bPosition)
                        SetObjectTM(rObject, pSequenceInfo->rPosition);
                    if (pSequenceInfo->rItem && pIKLnkObj && IsGeomType<ZLNKWHANDS>(pIKLnkObj)) {
                        ZItem *pItem = static_cast<ZHM3ItemTemplate *>(ZGEOM::RefToPtr(pSequenceInfo->rItem))
                                           ->CreateItem(static_cast<ZGROUP *>(pBaseGeom->Parent()->GetGeom()), 'ITEM', false, false);
                        static_cast<ZLNKWHANDS *>(pIKLnkObj)->ForceRHandItem(pItem, false);
                    }
                    if (pSequenceInfo->bAnimation && pIKLnkObj) {
                        Animation::Header *pFirstAnimHeader = pIKLnkObj->GetAnimHeaderFromVariation(pIKLnkObj->GetAnimVariationHandle(pSequenceInfo->GetAnimation(0)));
                        if (pSequenceInfo->bFrames) {
                            pIKLnkObj->ActivateAnimSegment(pFirstAnimHeader, 0x11, pSequenceInfo->fFrameStart, pSequenceInfo->fFrameEnd, 1.0f);
                            pSequenceInfo->fAnimEnd = pSequenceInfo->fFrameEnd;
                        } else {
                            pIKLnkObj->ActivateAnim(pFirstAnimHeader, ANIMCON_StopMatching);
                            Animation::Header *pAnimHeader = pIKLnkObj->GetAnim(pSequenceInfo->GetAnimation(0));
                            if (pAnimHeader)
                                pSequenceInfo->fAnimEnd = static_cast<float>(pAnimHeader->m_Frames - 1);
                        }
                        pIKLnkObj->UpdateGeometry(true);
                    }
                    if (pSequenceInfo->bFrames) {
                        zmsg_framestart frameStart;
                        frameStart.fstarttime = static_cast<int32>(pSequenceInfo->fFrameStart);
                        pBaseGeom->SendCommand(MSG_FrameStart, &frameStart, 0);
                        zmsg_frameend frameEnd;
                        frameEnd.fendtime = static_cast<int32>(pSequenceInfo->fFrameEnd);
                        pBaseGeom->SendCommand(MSG_FrameEnd, &frameEnd, 0);
                        pBaseGeom->SendCommand(m_msgActivate, 0, 0);
                    }
                }
                if (IsGeomType<ZGROUP>(pBaseGeom) && stristr(pBaseGeom->Name(), "CameraContainer")) {
                    for (ZBaseGeom *pBaseGeom1 = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom)->m_pGroupFirst; pBaseGeom1; pBaseGeom1 = pBaseGeom1->Next()) {
                        if (IsGeomType<ZCAMERA>(pBaseGeom1)) {
                            ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom1);
                            break;
                        }
                    }
                }
            }
        }
        Ref = RefTab->RunNxtRef(&RRun);
    }
}

// 0x001db01c: CCutSequenceList::DeactivateSequenceObjects (420 bytes)
void CCutSequenceList::DeactivateSequenceObjects(ZLIST *pSequence, bool bResetState) {
    float fTimeElapsed = (g_pSysInterface->FrameTime - m_fStartTime) * 25.0f;
    REFTAB *RefTab = pSequence->m_pZList;
    if (!RefTab)
        return;
    RefRun RRun;
    RefTab->RunInitNxtRef(&RRun);
    REF Ref = RefTab->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        REF *pRef = m_rtPushStateList.Find(Ref);
        if (pRef && --pRef[2] == 0) {
            if (bResetState)
                PopObject(pRef);
            m_rtPushStateList.Remove(pRef[0]);
        } else {
            pRef = FindDuplicateObject(Ref);
            if (pRef && --pRef[2] == 0) {
                ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(pRef[0]);
                if (pBaseGeom)
                    RemoveDuplicatedObject(pBaseGeom, bResetState);
                m_rtDuplicateList.Remove(pRef[0]);
            }
        }
        Ref = RefTab->RunNxtRef(&RRun);
    }
}

// 0x001db1c0: CCutSequenceList::DeactivateCamera (8 bytes)
void CCutSequenceList::DeactivateCamera() {}

// 0x001db1c8: CCutSequenceList::PopObject (696 bytes)
void CCutSequenceList::PopObject(REF *pRef) {
    ZGeomBuffer *pGeomBuffer = ZGeomBuffer::m_Instance;
    ZBaseGeom *pBaseGeom = pGeomBuffer->GeomRefToBasePtr(pRef[0]);
    if (!pBaseGeom)
        return;
    ZIKLNKOBJ *pIKLnkObj = GetIKLnkObj(pBaseGeom->m_pExtraGeom);
    if (pIKLnkObj) {
        if (IsGeomType<ZPlayer>(pIKLnkObj) && m_bCollisionDisabled) {
            m_bCollisionDisabled = false;
            static_cast<ZPlayer *>(pIKLnkObj)->EnableCollision();
        }
        if (pRef[1]) {
            M33 m;
            V3 p;
            pIKLnkObj->GetRootTM(m, p);
            pIKLnkObj->PopState();
            pIKLnkObj->SetCutSequence(false);
            pIKLnkObj->MoveToMatPos(m, p);
        } else {
            pIKLnkObj->PopState();
        }
        if (IsGeomType<ZLNKWHANDS>(pIKLnkObj)) {
            ZLNKWHANDS *pActor = static_cast<ZLNKWHANDS *>(pIKLnkObj);
            if (pActor->GetRHandItem())
                pActor->GetRHandItem()->Hide(false);
            if (pActor->GetLHandItem())
                pActor->GetLHandItem()->Hide(false);
        }
        pIKLnkObj->SendCommand(m_msgEnd, reinterpret_cast<void *>(m_pBaseGeom->GetRef()), 0);
    } else {
        if (IsGeomType<ZCAMERA>(pBaseGeom) && m_rActiveCamera == ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom)) {
            DeactivateCamera();
        }
        pBaseGeom->m_pExtraGeom->PopState();
        pBaseGeom->SendCommand(m_msgEnd, reinterpret_cast<void *>(m_pBaseGeom->GetRef()), 0);
    }
    if (pRef[4])
        pBaseGeom->MakeInactive();
}

// Two instructions differ: the reference sets up the Hide argument before the
// branch on the name compare. The name fetch only matches with an early-return
// name helper; ZBaseGeom::Name() in the header compiles to a different shape.
inline const char *NameOf(const ZBaseGeom *g) {
    if (g->m_Name)
        return g->m_Name;
    return "<NONAME>";
}
// 0x001db480: CCutSequenceList::RemoveDuplicatedObject (848 bytes)
void CCutSequenceList::RemoveDuplicatedObject(ZBaseGeom *pBaseGeom, bool bResetState) {
    if (IsGeomType<ZENVIRONMENT>(pBaseGeom)) {
        REF *pRef = 0;
        REF rObject = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
        if (&m_rtDuplicateList) {
            RefRun RRun;
            (&m_rtDuplicateList)->RunInitNxtRef(&RRun);
            REF *pRef1 = (&m_rtDuplicateList)->RunNxtRefPtr(&RRun);
            while (pRef1) {
                if (*pRef1 == rObject) {
                    pRef = pRef1;
                    break;
                }
                pRef1 = (&m_rtDuplicateList)->RunNxtRefPtr(&RRun);
            }
        }
        if (pRef && pRef[4] == 0) {
            ZBaseGeom *pCutGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(pRef[3]);
            if (pCutGeom)
                pCutGeom->MakeInactive();
        }
    }
    if (bResetState) {
        if (m_pCutSequenceObjects && m_pCutSequenceObjects->m_pZList) {
            RefRun RRun;
            m_pCutSequenceObjects->m_pZList->RunInitNxtRef(&RRun);
            REF Ref = m_pCutSequenceObjects->m_pZList->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZBaseGeom *pRootBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(Ref);
                if (pRootBaseGeom && strcasecmp(NameOf(pBaseGeom), NameOf(pRootBaseGeom)) == 0) {
                    pRootBaseGeom->Hide(false);
                    ZGEOM *pExtraGeom = pRootBaseGeom->m_pExtraGeom;
                    ZIKLNKOBJ *pRoot = GetIKLnkObj(pExtraGeom);
                    ZIKLNKOBJ *pCut = GetIKLnkObj(pBaseGeom->m_pExtraGeom);
                    if (pRoot && pCut) {
                        M33 m;
                        V3 p;
                        pCut->Parent()->GetRootTM(m, p);
                        pRoot->MoveToMatPos(m, p);
                        pRoot->CopyPoseFrom(pCut);
                        pRoot->Hide(false);
                    }
                }
                Ref = m_pCutSequenceObjects->m_pZList->RunNxtRef(&RRun);
            }
        }
        if (IsGeomType<ZCAMERA>(pBaseGeom) && ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom) == m_rActiveCamera) {
            DeactivateCamera();
        }
        bool bDelete = true;
        pBaseGeom->SendCommand(m_msgDeleteObject, &bDelete, 0);
        if (bDelete)
            delete pBaseGeom;
    }
}

// 0x001db7d0: CCutSequenceList::CleanUp (584 bytes)
void CCutSequenceList::CleanUp() {
    if (GetHM3GameData()->GetEventCamera()) {
        GetHM3GameData()->GetEventCamera()->ShowEventCamera();
    }
    bStartCounter = false;
    DeactivateCamera();
    if (&m_rtPushStateList) {
        RefRun run;
        (&m_rtPushStateList)->RunInitNxtRef(&run);
        REF *state = (&m_rtPushStateList)->RunNxtRefPtr(&run);
        while (state) {
            PopObject(state);
            state = (&m_rtPushStateList)->RunNxtRefPtr(&run);
        }
        m_rtPushStateList.Clear();
    }
    if (&m_HiddenObjects) {
        RefRun run;
        (&m_HiddenObjects)->RunInitNxtRef(&run);
        REF hidden = (&m_HiddenObjects)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZBaseGeom *object = ZGeomBuffer::m_Instance->GeomRefToBasePtr(hidden);
            if (object)
                object->Hide(false);
            hidden = (&m_HiddenObjects)->RunNxtRef(&run);
        }
    }
    if (&m_rtDuplicateList) {
        RefRun run;
        (&m_rtDuplicateList)->RunInitNxtRef(&run);
        REF duplicate = (&m_rtDuplicateList)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZBaseGeom *object = ZGeomBuffer::m_Instance->GeomRefToBasePtr(duplicate);
            if (object)
                RemoveDuplicatedObject(object, true);
            duplicate = (&m_rtDuplicateList)->RunNxtRef(&run);
        }
    }
    m_rtDuplicateList.Clear();
    m_rtPushStateList.Clear();
    for (ZCutSequenceListSequence *sequence = m_Sequence.Begin(); sequence != m_Sequence.End(); ++sequence) {
        sequence->Start = false;
        sequence->Stop = false;
    }
    m_bInSequence = false;
    if (m_rActivater) {
        ZGEOM *owner = m_pBaseGeom;
        owner->SendCommand(m_rActivater, m_msgEnd, reinterpret_cast<void *>(owner->GetRef()));
        m_rActivater = 0;
    }
    if (m_bCreateParentGroups && m_bCreatedParentGroup) {
        ZGROUP *group = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rDestGroup));
        if (!group->m_NrAttachGeom) {
            group->Delete();
            m_rDestGroup = 0;
            m_bCreatedParentGroup = false;
        }
    }
    m_pBaseGeom->SendCommand(m_pBaseGeom, m_msgEnd, 0);
}

// 0x001dba18: CCutSequenceList::FrameUpdate (1260 bytes)
void CCutSequenceList::FrameUpdate() {
    if (m_bFullScreen && bStartCounter) {
        const TIMETYPE &tElapsed = (g_pSysInterface->FrameTime - m_fStartTime) * 25;
        int32 iHours = tElapsed.secs / (1500 * 60);
        int32 iMinutes = tElapsed.secs / 1500 % 60;
        int32 iSeconds = tElapsed.secs / 25 % 60;
        int32 iFrames = tElapsed.secs % 25;
    }
    if (!m_bInSequence)
        return;
    float fTimeElapsed = (g_pSysInterface->FrameTime - m_fStartTime) * 25.0f;
    int32 i;
    for (i = 0; i < m_Sequence.GetSize(); i++) {
        ZLIST *pSequence = GetSequence(i);
        if (!pSequence)
            continue;
        TSequenceData *pSequenceData = GetSequenceData(pSequence);
        if (!pSequenceData)
            continue;
        if (m_Sequence[i].Start && !m_Sequence[i].Stop) {
            ActivateSecondaryAnimations(pSequence, fTimeElapsed);
        }
        if (!m_Sequence[i].Start && pSequenceData->fStart <= fTimeElapsed) {
            ActivateSequenceObjects(pSequence);
            m_Sequence[i].Start = true;
        }
    }
    for (i = 0; i < m_Sequence.GetSize(); i++) {
        ZLIST *pSequence = GetSequence(i);
        if (!pSequence)
            continue;
        TSequenceData *pSequenceData = GetSequenceData(pSequence);
        if (!pSequenceData)
            continue;
        if (!m_Sequence[i].Stop && pSequenceData->fEnd < fTimeElapsed) {
            DeactivateSequenceObjects(pSequence, pSequenceData->bResetStateAfterCut);
            m_Sequence[i].Stop = true;
        }
    }
    while (static_cast<float>(m_iNextEventFrame) < fTimeElapsed) {
        if (m_pNextEvent) {
            CCutSequenceEvent *pCutEvent = reinterpret_cast<CCutSequenceEvent *>(*m_pNextEvent);
            pCutEvent->Run(&m_rtDuplicateList, &m_rtPushStateList);
            m_iNextEventFrame = m_fEndTime + 1000000.0f;
            m_pNextEvent = m_Events.GetNextRefPtr(m_pNextEvent);
            if (m_pNextEvent) {
                pCutEvent = reinterpret_cast<CCutSequenceEvent *>(*m_pNextEvent);
                if (pCutEvent)
                    m_iNextEventFrame = pCutEvent->GetFrameNr();
            }
        } else {
            RefRun RRun;
            m_Events.RunInitNxtRef(&RRun);
            m_pNextEvent = m_Events.RunNxtRefPtr(&RRun);
            m_iNextEventFrame = m_fEndTime + 100000.0f;
            if (m_pNextEvent) {
                CCutSequenceEvent *pCutEvent = reinterpret_cast<CCutSequenceEvent *>(*m_pNextEvent);
                if (pCutEvent) {
                    m_iNextEventFrame = pCutEvent->GetFrameNr();
                } else {
                    m_iNextEventFrame = m_fEndTime + 1000.0f;
                }
            }
        }
    }
    if (m_bQuit)
        CleanUp();
    bool bEnd = false;
    if (m_fEndTime <= fTimeElapsed + 1.0f)
        bEnd = true;
    if (!m_bMustFinish) {
        bool bTerminateCutSequence = a_DropCutSequence.Digital() || a_DropCutSequence2.Digital();
        switch (m_iInputState) {
        case 0:
            if (bTerminateCutSequence)
                m_iInputState = 1;
            break;
        case 1:
            if (!bTerminateCutSequence) {
                GetBaseGeom()->SendCommand(m_rActivater, g_pEngineData->RegisterZMsg("CutSequence_Cancel", 0, 0, 0),
                    reinterpret_cast<void *>(GetBaseGeom()->GetRef()));
                m_iInputState = 0;
                bEnd = true;
            }
            break;
        }
    }
    if (bEnd) {
        GetBaseGeom()->SendCommand(m_rActivater, m_msgLastFrame, reinterpret_cast<void *>(GetBaseGeom()->GetRef()));
        GetBaseGeom()->SendCommand(m_msgLastFrame, reinterpret_cast<void *>(GetBaseGeom()->GetRef()), 0);
        m_bQuit = true;
    }
}

enum { GEOMCLASS_Group = 0x100001 };

// 0x001dbf04: CCutSequenceList::Command (1268 bytes)
int32 CCutSequenceList::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgStart || Msg == m_msgStartScene) {
        ZHM3CameraEventCameraClass *pEventCamera = GetHM3GameData()->GetEventCamera();
        if (pEventCamera)
            pEventCamera->HideEventCamera();
        m_bSetListener = true;
        GetBaseGeom()->SendCommand(CComRead(g_pEngineData->GetSceneCom(), "LevelControl"),
            g_pEngineData->RegisterZMsg("ToggleMap", 0, 0, 0),
            reinterpret_cast<void *>(-1));
        ZPlayer *pPlayer = g_pGameData->GetPlayer(0);
        if (pPlayer && IsGeomType<ZPlayer>(pPlayer))
            pPlayer->DragBody(0);
        char szDebugText[128];
        m_rActivater = static_cast<ZGEOM *>(pData)->GetRef();
        if (m_bInSequence)
            return 0;
        bStartCounter = true;
        m_HiddenObjects.Clear();
        CGlobalCom *pGlobalCom = g_pEngineData->GetGlobalCom();
        if (pGlobalCom)
            pGlobalCom->SetVal("strCutsequenceAutostarted", "1");
        bool bExternalCutscene = false;
        if (GetHM3GameData()->GetHitman())
            bExternalCutscene = GetHM3GameData()->GetHitman()->m_bDeathSequenceActive;
        if (static_cast<int32>(CComRead(g_pEngineData->GetSceneCom(), "HitmanDisabled")) || bExternalCutscene || (m_bFullScreen && g_pSysInterface->WindowFirst->m_lInCutSequence)) {
            REF rThis = GetBaseGeom()->GetRef();
            if (!m_pQueue->Find(rThis)) {
                REF *pRef = m_pQueue->Add(rThis);
                pRef[0] = m_rActivater;
                pRef[1] = m_msgStart;
            }
            return 0;
        }
        m_fStartTime = g_pSysInterface->FrameTime - 0.0f;
        ZLIST *pSequence = GetSequence(0);
        if (pSequence) {
            TSequenceData *pData = GetSequenceData(pSequence);
            if (pData)
                m_fStartTime -= pData->fStart / 25.0f;
        }
        m_pNextEvent = 0;
        m_iNextEventFrame = 0;
        m_bInSequence = true;
        m_bQuit = false;
        m_iInputState = 0;
        if (m_bCreateParentGroups || m_rPositionObject) {
            ZGROUP *pDest = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rDestGroup));
            if (!pDest) {
                pDest = static_cast<ZGROUP *>(g_pEngineData->m_pRoot->FindGeom("CutSeqDestGroup", 0));
                if (!pDest) {
                    pDest = static_cast<ZGROUP *>(
                        g_pEngineData->m_pRoot->CreateAndInitGeom("CutSeqDestGroup", GEOMCLASS_Group, true));
                    if (m_rPositionObject) {
                        m_bCreateParentGroups = true;
                        ZBaseGeom *pPositionGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(m_rPositionObject);
                        M33 m;
                        V3 p;
                        pPositionGeom->GetRootTM(m, p);
                        pDest->SetRootTM(m, p);
                    }
                    m_bCreatedParentGroup = true;
                }
            }
            m_rDestGroup = pDest->GetRef();
        }
        CCom *pCom = g_pEngineData->GetSceneCom();
        int32 lArrayLen = pCom->GetDataLen("rRunningCutScenes") / sizeof(int32);
        REF *aRefs = static_cast<REF *>(__builtin_alloca((lArrayLen + 1) * sizeof(REF)));
        if (lArrayLen)
            pCom->GetVal("rRunningCutScenes", reinterpret_cast<int32 *>(aRefs));
        aRefs[lArrayLen] = GetBaseGeom()->GetRef();
        pCom->SetVal("rRunningCutScenes", reinterpret_cast<const int32 *>(aRefs), lArrayLen + 1);
        return 0;
    }
    if (Msg == m_msgSetDestPos) {
        m_rPositionObject = reinterpret_cast<REF>(pData);
        return 0;
    }
    if (Msg == m_msgPause)
        return 0;
    if (Msg == m_msgUnpause)
        return 0;
    if (Msg != m_msgEnd)
        return 0;
    if (!m_bInSequence)
        return 0;
    CleanUp();
    return 0;
}

// 0x001dc3f8: CCutSequenceInfo::CopyData (8 bytes)
void CCutSequenceInfo::CopyData(ZEventBase *pSource) {}

// 0x001dc400: CCutSequenceInfo::Init (52 bytes)
void CCutSequenceInfo::Init() {
    char szDebugText[128];
    if (!m_CutSequenceInfo.szName[0]) {
        Remove();
    }
}

// 0x001dc434: CCutSequenceInfo::InitValues (420 bytes)
void CCutSequenceInfo::InitValues() {
    m_msgRequestInfo = g_pEngineData->RegisterZMsg("CutSequenceRequestInfo", 0, 0, 0);
    m_CutSequenceInfo.rPosition = m_rPosition;
    m_CutSequenceInfo.szName = m_pObject.GetString();
    m_CutSequenceInfo.rPositions = m_rtPositions;
    m_CutSequenceInfo.szAnimation = m_pAnimations.GetString();
    m_CutSequenceInfo.fFrameStart = m_fFrameStart;
    m_CutSequenceInfo.fFrameEnd = m_fFrameEnd;
    m_CutSequenceInfo.rItem = m_rItem;
    m_CutSequenceInfo.bDead = m_bDead;
    m_CutSequenceInfo.bKeepPosAfterCut = m_bKeepPosAfterCut;
    m_CutSequenceInfo.bHideObjsInHand = m_bHideObjsInHands;
    m_CutSequenceInfo.iAnimNr = 0;
    m_CutSequenceInfo.fAnimEnd = 0;
    if (m_CutSequenceInfo.rPositions.Count()) {
        m_CutSequenceInfo.rPosition = m_CutSequenceInfo.rPositions[0];
    }
    if (!ZGEOM::RefToPtr(m_CutSequenceInfo.rPosition))
        m_CutSequenceInfo.bPosition = false;
    else
        m_CutSequenceInfo.bPosition = true;
    if (!m_CutSequenceInfo.GetAnimation(0))
        m_CutSequenceInfo.bAnimation = false;
    else
        m_CutSequenceInfo.bAnimation = true;
    if (m_CutSequenceInfo.fFrameEnd != m_CutSequenceInfo.fFrameStart)
        m_CutSequenceInfo.bFrames = true;
    else
        m_CutSequenceInfo.bFrames = false;
}

// 0x001dc5d8: CCutSequenceInfo::PostLoad (60 bytes)
bool CCutSequenceInfo::PostLoad(ISerializerStream &stream) {
    bool loaded = ZEventBase::PostLoad(stream);
    InitValues();
    return loaded;
}

// 0x001dc614: CCutSequenceInfo::Command (84 bytes)
int32 CCutSequenceInfo::Command(ZMSG Msg, void *pData) {
    SSequenceInfoRequest *request = static_cast<SSequenceInfoRequest *>(pData);
    if (Msg == m_msgRequestInfo && stricmpend(m_CutSequenceInfo.szName, request->szName) == 0) {
        request->pInfo = &m_CutSequenceInfo;
    }
    return 0;
}

// 0x001dc668: CCutSequenceObject::Command (136 bytes)
int32 CCutSequenceObject::Command(ZMSG Msg, void *pData) {
    if (Msg == g_pEngineData->RegisterZMsg("CutSequence_RootGeom", 0, 0, 0)) {
        REF *pRef = static_cast<REF *>(pData);
        if (*pRef == m_rCutGeom) {
            *pRef = m_rRootGeom;
        }
    }
    return 0;
}

// 0x001dc6f0: CCutSequenceEvent::Init2 (180 bytes)
void CCutSequenceEvent::Init2() {
    char szDebugText[128];
    CCutSequenceList *pList = static_cast<CCutSequenceList *>(m_pBaseGeom->FindEvent("CutSequenceList"));
    if (!pList) {
        Remove();
        return;
    }
    if (m_iFrameNr >= 0) {
        pList->AddEvent(this);
    }
    REF cutSequenceObjects = CComRead(g_pEngineData->GetSceneCom(), "rCutSequenceObjects");
    m_pCutSequenceObjects = static_cast<ZLIST *>(ZGEOM::RefToPtr(cutSequenceObjects));
}

// 0x001dc7a4: CCutSequenceEvent::Init (8 bytes)
void CCutSequenceEvent::Init() {}

// 0x001dc7ac: CCutSequenceEvent::GetRootObject (916 bytes)
ZBaseGeom *CCutSequenceEvent::GetRootObject(REFTAB *pDuplicateTab, REF rClipObject) {
    ZBaseGeom *pRootObject = 0;
    REF *pRef;
    RefRun RRun;
    if (pDuplicateTab) {
        pDuplicateTab->RunInitNxtRef(&RRun);
        pRef = pDuplicateTab->RunNxtRefPtr(&RRun);
        while (pRef) {
            if (rClipObject == reinterpret_cast<SDuplicateObject *>(pRef)->rCutObject) {
                pRootObject = ZGeomBuffer::m_Instance->GeomRefToBasePtr(reinterpret_cast<SDuplicateObject *>(pRef)->rGeom);
                if (pRootObject)
                    break;
            }
            pRef = pDuplicateTab->RunNxtRefPtr(&RRun);
        }
    }
    ZBaseGeom *pGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rClipObject);
    if (!pRootObject && pGeom) {
        ZBaseGeom *pis = pGeom->Parent();
        if (pDuplicateTab) {
            RefRun RRun;
            pDuplicateTab->RunInitNxtRef(&RRun);
            pRef = pDuplicateTab->RunNxtRefPtr(&RRun);
            while (pRef) {
                if (ZGeomBuffer::m_Instance->GeomPtrToRef(pis) == reinterpret_cast<SDuplicateObject *>(pRef)->rCutObject) {
                    pRootObject = static_cast<ZGROUP *>(ZGEOM::RefToPtr(reinterpret_cast<SDuplicateObject *>(pRef)->rGeom))->m_pGroupFirst;
                    if (pRootObject)
                        break;
                }
                pRef = pDuplicateTab->RunNxtRefPtr(&RRun);
            }
        }
    }
    if (!pRootObject)
        pRootObject = pGeom;
    if (m_pCutSequenceObjects && pRootObject && !pRootObject->Active() && m_pCutSequenceObjects->m_pZList) {
        RefRun RRun;
        m_pCutSequenceObjects->m_pZList->RunInitNxtRef(&RRun);
        REF rRef = m_pCutSequenceObjects->m_pZList->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZBaseGeom *pObject = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rRef);
            if (pObject && strcasecmp(pRootObject->m_pExtraGeom->Name(), pObject->m_pExtraGeom->Name()) == 0) {
                pRootObject = pObject;
                break;
            }
            if (IsGeomType<ZLNKOBJ>(pRootObject) && strcasecmp(pRootObject->ParentGroup()->Name(), pObject->m_pExtraGeom->Name()) == 0) {
                pRootObject = pObject;
                break;
            }
            rRef = m_pCutSequenceObjects->m_pZList->RunNxtRef(&RRun);
        }
    }
    if (pRootObject && IsGeomType<ZGROUP>(pRootObject)) {
        for (ZBaseGeom *pLnk = static_cast<ZGROUP *>(pRootObject->m_pExtraGeom)->m_pGroupLast; ForNotGroupsCheck(pLnk); pLnk = pLnk->GetPrev()) {
            if (IsGeomType<ZIKLNKOBJ>(pLnk))
                return pLnk;
        }
    }
    return pRootObject;
}

// 0x001dcb40: CCutSequenceEvent::GetRootObject (792 bytes)
ZBaseGeom *CCutSequenceEvent::GetRootObject(REFTAB *pDuplicateTab, REFTAB *pPushStateList, const char *szName) {
    ZBaseGeom *pRootObject = 0;
    if (pDuplicateTab) {
        RefRun RRun;
        pDuplicateTab->RunInitNxtRef(&RRun);
        REF rRef = pDuplicateTab->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZBaseGeom *pGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rRef);
            if (pGeom && strcasecmp(szName, pGeom->m_pExtraGeom->Name()) == 0)
                pRootObject = pGeom;
            rRef = pDuplicateTab->RunNxtRef(&RRun);
        }
    }
    if (!pRootObject) {
        if (pPushStateList) {
            RefRun RRun;
            pPushStateList->RunInitNxtRef(&RRun);
            REF rRef = pPushStateList->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZBaseGeom *pGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rRef);
                if (pGeom && strcasecmp(szName, pGeom->m_pExtraGeom->Name()) == 0 && IsBaseGeomActive(pGeom))
                    pRootObject = pGeom;
                rRef = pPushStateList->RunNxtRef(&RRun);
            }
        }
        if (!pRootObject) {
            if (m_pCutSequenceObjects && m_pCutSequenceObjects->m_pZList) {
                RefRun RRun;
                m_pCutSequenceObjects->m_pZList->RunInitNxtRef(&RRun);
                REF rRef = m_pCutSequenceObjects->m_pZList->RunNxtRef(&RRun);
                while (RRun._RunPtr) {
                    ZBaseGeom *pGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(rRef);
                    if (pGeom && strcasecmp(szName, pGeom->m_pExtraGeom->Name()) == 0 && IsBaseGeomActive(pGeom))
                        pRootObject = pGeom;
                    rRef = m_pCutSequenceObjects->m_pZList->RunNxtRef(&RRun);
                }
            }
        }
    }
    if (pRootObject && IsGeomType<ZGROUP>(pRootObject)) {
        for (ZBaseGeom *pLnk = static_cast<ZGROUP *>(pRootObject->m_pExtraGeom)->m_pGroupLast; ForNotGroupsCheck(pLnk); pLnk = pLnk->GetPrev()) {
            if (IsGeomType<ZIKLNKOBJ>(pLnk))
                return pLnk;
        }
    }
    return pRootObject;
}

// 0x001dce58: CCutSequenceCommand::Init (20 bytes)
void CCutSequenceCommand::Init() {
    CCutSequenceEvent::Init();
}

// 0x001dce6c: CCutSequenceCommand::PostLoad (28 bytes)
// The command adds nothing after loading; the event base restores its own
// serialized state. The explicit qualification matches the direct jal to
// ZEventBase::PostLoad at 0x0017481c rather than a virtual dispatch.
bool CCutSequenceCommand::PostLoad(ISerializerStream &stream) {
    return ZEventBase::PostLoad(stream);
}

// 0x001dce88: CCutSequenceCommand::Run (320 bytes)
void CCutSequenceCommand::Run(REFTAB *pDuplicateTab, REFTAB *pPushStateTab) {
    ZBaseGeom *receiver = 0;
    if (m_rReceiver) {
        receiver = GetRootObject(pDuplicateTab, m_rReceiver);
    } else if (m_sReceiver.Compare("")) {
        receiver = GetRootObject(pDuplicateTab, pPushStateTab, m_sReceiver);
    } else if (m_sZDefineReceiver.Compare("")) {
        REF receiverRef = CComRead(g_pEngineData->GetSceneCom(), m_sZDefineReceiver);
        ZGEOM *object = ZGEOM::RefToPtr(receiverRef);
        if (object)
            receiver = object->m_pBaseGeom;
    }
    if (receiver) {
        ZGEOM *receiverGeom = receiver->m_pExtraGeom;
        m_pBaseGeom->SendCommand(receiverGeom, m_msgMessage, reinterpret_cast<void *>(m_lParameter));
    }
}

// 0x001dcfc8: CCutSequenceObjects::Init (36 bytes)
void CCutSequenceObjects::Init() {
    LoadInit();
}

// 0x001dcfec: CCutSequenceObjects::LoadInit (92 bytes)
void CCutSequenceObjects::LoadInit() {
    CCom *scene = g_pEngineData->GetSceneCom();
    scene->SetVal("rCutSequenceObjects", static_cast<int32>(m_pBaseGeom->GetRef()));
}

// 0x001dd048: CCutSequenceShowHide::Init (20 bytes)
void CCutSequenceShowHide::Init() {
    CCutSequenceEvent::Init();
}

// 0x001dd05c: CCutSequenceShowHide::Run (132 bytes)
void CCutSequenceShowHide::Run(REFTAB *pDuplicateTab, REFTAB *pPushStateTab) {
    ZBaseGeom *pGeom = 0;
    if (m_rObject) {
        pGeom = GetRootObject(pDuplicateTab, m_rObject);
    } else if (m_sObject.GetString()) {
        pGeom = GetRootObject(pDuplicateTab, pPushStateTab, m_sObject.GetString());
    }
    if (pGeom) {
        pGeom->Hide(m_bHide);
    }
}

// 0x001dd0e0: CCutsequenceShowSubtitle::Run (104 bytes)
void CCutsequenceShowSubtitle::Run(REFTAB *pDuplicateTab, REFTAB *pPushStateTab) {
    float fTime = m_iDuration * 0.04f;
    bool bActive = m_iDuration > 0;
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD) {
        pOSD->m_bUseTiming = bActive;
        pOSD->SetSubtitle(m_sLocalePath.GetString(), fTime);
    }
}

// 0x001dd148: CCutSequenceProxy::Init (8 bytes)
void CCutSequenceProxy::Init() {}

// 0x001dd150: CCutSequenceProxy::PostLoad (144 bytes)
bool CCutSequenceProxy::PostLoad(ISerializerStream &stream) {
    bool bLoaded = ZEventBase::PostLoad(stream);
    m_msgStart = g_pEngineData->RegisterZMsg("CutSequence_Start", 0, 0, 0);
    m_msgSetDestPos = g_pEngineData->RegisterZMsg("CutSequence_SetDestPos", 0, 0, 0);
    return bLoaded;
}

// 0x001dd1e0: CCutSequenceProxy::Command (124 bytes)
int32 CCutSequenceProxy::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgStart) {
        REF ref = m_pBaseGeom->GetRef();
        m_pBaseGeom->SendCommand(m_rCutSequence, m_msgSetDestPos, reinterpret_cast<void *>(ref));
        m_pBaseGeom->SendCommand(m_rCutSequence, m_msgStart, pData);
    }
    return 0;
}

// 0x001dd25c: CCutSequenceMove::CCutSequenceMove (52 bytes)
CCutSequenceMove::CCutSequenceMove() : m_rCutSequencePlayer(0) {}

// 0x001dd290: CCutSequenceMove::PostInit (348 bytes)
void CCutSequenceMove::PostInit() {
    char szDebugText[128];
    m_msgStartScene = g_pEngineData->RegisterZMsg("CutSequence_StartScene", 0, 0, 0);
    m_msgEnd = g_pEngineData->RegisterZMsg("CutSequence_End", 0, 0, 0);
    ZGEOM *pCutSequence = ref_cast<ZGEOM>(m_rCutSequenceZip);
    const ZBaseGeom *pBaseGeom = pCutSequence->m_pBaseGeom;
    while (pBaseGeom) {
        if (pBaseGeom->m_pExtraGeom->FindEvent("CutSequencePlayer")) {
            m_rCutSequencePlayer = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
        } else if (pBaseGeom->m_pExtraGeom->FindEvent("CutSequenceList")) {
            static_cast<CCutSequenceList *>(pBaseGeom->m_pExtraGeom->FindEvent("CutSequenceList"))->SetMoveMatPosAnims(true);
        }
        pCutSequence->RecurGetNext(&pBaseGeom);
    }
    if (!m_rCutSequencePlayer) {
        Remove();
    }
}

// 0x001dd3ec: CCutSequenceMove::Command (164 bytes)
int32 CCutSequenceMove::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgStartScene) {
        ZBaseGeom *zip = ZGeomBuffer::m_Instance->GeomRefToBasePtr(m_rCutSequenceZip);
        if (zip) {
            M33 matrix;
            V3 position;
            ZGEOM *owner = m_pBaseGeom;
            owner->GetRootTM(matrix, position);
            zip->SetRootTM(matrix, position);
            m_pBaseGeom->SendCommand(m_rCutSequencePlayer, m_msgStartScene, pData);
        }
    }
    return 0;
}

// 0x001dd490: ZCutSeqDeleteObj::PostLoad (96 bytes)
bool ZCutSeqDeleteObj::PostLoad(ISerializerStream &stream) {
    bool bLoaded = ZEventBase::PostLoad(stream);
    m_msgDeleteObject = g_pEngineData->RegisterZMsg("MSG_DELETEOBJECT", 0, 0, 0);
    return bLoaded;
}

// 0x001dd4f0: ZCutSeqDeleteObj::Command (32 bytes)
int32 ZCutSeqDeleteObj::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgDeleteObject) {
        *static_cast<bool *>(pData) = m_bDelete;
    }
    return 0;
}

// 0x001dd510: CExternCutSequenceCommand::Init (20 bytes)
void CExternCutSequenceCommand::Init() {
    CCutSequenceCommand::Init();
}

// 0x001dd524: CExternCutSequenceCommand::Init2 (196 bytes)
void CExternCutSequenceCommand::Init2() {
    char szDebugText[128];
    ZGEOM *pGeom = ZGEOM::RefToPtr(m_rCutsequenceList);
    if (!pGeom) {
        Remove();
        return;
    }
    ZEventBase *pEvent = pGeom->FindEvent("CutSequenceList");
    if (!pEvent) {
        Remove();
        return;
    }
    if (m_iFrameNr >= 0) {
        static_cast<CCutSequenceList *>(pEvent)->AddEvent(this);
    }
    m_pCutSequenceObjects = static_cast<ZLIST *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rCutSequenceObjects")));
}

static const char *PushSceneOnKeyStart = "PushScene={KeyStart=tap(gc,start);};";

// 0x001dd5e8: ZCutPushSceneOnKeyStart::PostLoad (76 bytes)
bool ZCutPushSceneOnKeyStart::PostLoad(ISerializerStream &Stream) {
    bool bLoaded = ZEventBase::PostLoad(Stream);
    Action::instance->AddBindings(PushSceneOnKeyStart);
    return bLoaded;
}

// 0x001dd634: ZCutPushSceneOnKeyStart::FrameUpdate (84 bytes)
void ZCutPushSceneOnKeyStart::FrameUpdate() {
    if (a_KeyStart.Digital()) {
        g_pEngineData->LoadScene(m_szSceneName.GetString());
    }
}

// 0x001dd688: __static_initialization_and_destruction_0 (5896 bytes)

// 0x001ded90: global constructors keyed to ZLIST_CutSequence_ClassInfo (28 bytes)

// 0x001dedac: global destructors keyed to ZLIST_CutSequence_ClassInfo (28 bytes)

// 0x00446480: ZSimpleArray<ZCutSequenceListSequence>::Reset (196 bytes)
template <class T> void ZSimpleArray<T>::Reset(uint32 size) {
    for (uint32 i = m_Size - 1; i != 0xffffffffu; --i) {
        reinterpret_cast<T *>(m_Array)[i].~T();
    }
    if (m_Size != size) {
        delete[] m_Array;
        m_Array = size != 0 ? reinterpret_cast<char *>(new T[size]) : 0;
        m_Size = size;
    }
    for (uint32 i = size - 1; i != 0xffffffffu; --i) {
        new (reinterpret_cast<T *>(m_Array) + i) T;
    }
}

template void ZSimpleArray<ZCutSequenceListSequence>::Reset(uint32);

// 0x00446544: CCutSequence::~CCutSequence (36 bytes)
CCutSequence::~CCutSequence() {}

// 0x00446568: CCutSequence::~CCutSequence (64 bytes)

// 0x004465a8: CCutSequenceInfo::~CCutSequenceInfo (240 bytes)
CCutSequenceInfo::~CCutSequenceInfo() {}

// 0x00446698: CCutSequenceInfo::~CCutSequenceInfo (256 bytes)

// 0x00446798: CCutSequenceObjects::~CCutSequenceObjects (36 bytes)
CCutSequenceObjects::~CCutSequenceObjects() {}

// 0x004467bc: CCutSequenceObjects::~CCutSequenceObjects (64 bytes)

// 0x004467fc: CCutSequenceObject::~CCutSequenceObject (36 bytes)
CCutSequenceObject::~CCutSequenceObject() {}

// 0x00446820: CCutSequenceObject::~CCutSequenceObject (64 bytes)

// 0x00446860: CCutSequenceCommand::~CCutSequenceCommand (224 bytes)
// 0x00446940: CCutSequenceCommand::~CCutSequenceCommand (240 bytes)

// 0x00446a30: CCutSequenceShowHide::~CCutSequenceShowHide (148 bytes)
CCutSequenceShowHide::~CCutSequenceShowHide() {}

// 0x00446ac4: CCutSequenceShowHide::~CCutSequenceShowHide (164 bytes)

// 0x00446b68: CCutsequenceShowSubtitle::~CCutsequenceShowSubtitle (148 bytes)
CCutsequenceShowSubtitle::~CCutsequenceShowSubtitle() {}

// 0x00446bfc: CCutsequenceShowSubtitle::~CCutsequenceShowSubtitle (164 bytes)

// 0x00446ca0: CCutSequenceProxy::~CCutSequenceProxy (36 bytes)
CCutSequenceProxy::~CCutSequenceProxy() {}

// 0x00446cc4: CCutSequenceProxy::~CCutSequenceProxy (64 bytes)

// 0x00446d04: CCutSequenceMove::~CCutSequenceMove (36 bytes)
CCutSequenceMove::~CCutSequenceMove() {}

// 0x00446d28: CCutSequenceMove::~CCutSequenceMove (64 bytes)

// 0x00446d68: ZCutSeqDeleteObj::~ZCutSeqDeleteObj (36 bytes)
ZCutSeqDeleteObj::~ZCutSeqDeleteObj() {}

// 0x00446d8c: ZCutSeqDeleteObj::~ZCutSeqDeleteObj (64 bytes)

// 0x00446dcc: CExternCutSequenceCommand::~CExternCutSequenceCommand (80 bytes)

// 0x00446e1c: CExternCutSequenceCommand::~CExternCutSequenceCommand (96 bytes)

// 0x00446e7c: ZCutPushSceneOnKeyStart::~ZCutPushSceneOnKeyStart (148 bytes)
ZCutPushSceneOnKeyStart::~ZCutPushSceneOnKeyStart() {}

// 0x00446f10: ZCutPushSceneOnKeyStart::~ZCutPushSceneOnKeyStart (164 bytes)

// 0x00446fb4: SSequenceInfo::GetAnimation (204 bytes)

// 0x00447080: CCutSequence::GetProperties (12 bytes)
const ZPropertyInfo &CCutSequence::GetProperties() const {
    return Info;
}

// 0x0044708c: CCutSequence::GetEventPriority (8 bytes)
EEventPriority CCutSequence::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x00447094: CCutSequenceList::GetProperties (12 bytes)
const ZPropertyInfo &CCutSequenceList::GetProperties() const {
    return Info;
}

// 0x004470a0: CCutSequenceInfo::GetProperties (12 bytes)
const ZPropertyInfo &CCutSequenceInfo::GetProperties() const {
    return Info;
}

// 0x004470ac: CCutSequenceObjects::GetProperties (12 bytes)
const ZPropertyInfo &CCutSequenceObjects::GetProperties() const {
    return Info;
}

// 0x004470b8: CCutSequenceObject::GetProperties (12 bytes)
const ZPropertyInfo &CCutSequenceObject::GetProperties() const {
    return Info;
}

// 0x004470c4: CCutSequenceEvent::GetEventPriority (8 bytes)
EEventPriority CCutSequenceEvent::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x004470cc: CCutSequenceEvent::GetFrameNr (8 bytes)
int32 CCutSequenceEvent::GetFrameNr() const {
    return m_iFrameNr;
}

// 0x004470d4: CCutSequenceEvent::SetFrameNr (8 bytes)
void CCutSequenceEvent::SetFrameNr(int32 lFrameNr) { m_iFrameNr = lFrameNr; }

// 0x004470dc: CCutSequenceCommand::GetProperties (12 bytes)
const ZPropertyInfo &CCutSequenceCommand::GetProperties() const {
    return Info;
}

// 0x004470e8: CCutSequenceShowHide::GetProperties (12 bytes)
const ZPropertyInfo &CCutSequenceShowHide::GetProperties() const {
    return Info;
}

// 0x004470f4: CCutsequenceShowSubtitle::GetProperties (12 bytes)
const ZPropertyInfo &CCutsequenceShowSubtitle::GetProperties() const {
    return Info;
}

// 0x00447100: CCutSequenceProxy::GetProperties (12 bytes)
const ZPropertyInfo &CCutSequenceProxy::GetProperties() const {
    return Info;
}

// 0x0044710c: CCutSequenceProxy::GetEventPriority (8 bytes)
EEventPriority CCutSequenceProxy::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x00447114: CCutSequenceMove::GetProperties (12 bytes)
const ZPropertyInfo &CCutSequenceMove::GetProperties() const {
    return Info;
}

// 0x00447120: CCutSequenceMove::GetEventPriority (8 bytes)
EEventPriority CCutSequenceMove::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x00447128: ZCutSeqDeleteObj::GetProperties (12 bytes)
const ZPropertyInfo &ZCutSeqDeleteObj::GetProperties() const {
    return Info;
}

// 0x00447134: CExternCutSequenceCommand::GetProperties (12 bytes)
const ZPropertyInfo &CExternCutSequenceCommand::GetProperties() const {
    return Info;
}

// 0x00447140: ZCutPushSceneOnKeyStart::GetProperties (12 bytes)
const ZPropertyInfo &ZCutPushSceneOnKeyStart::GetProperties() const {
    return Info;
}

// 0x0044714c: ZFactoryProducer<CCutSequence>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CCutSequence>::Create(ZROUTCLASSINFO &);

// 0x004471a8: ZFactoryProducer<CCutSequenceList>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CCutSequenceList>::Create(ZROUTCLASSINFO &);

// 0x00447204: ZFactoryProducer<CCutSequenceInfo>::Create (128 bytes)
template ZBaseConRout *ZFactoryProducer<CCutSequenceInfo>::Create(ZROUTCLASSINFO &);

// 0x00447284: ZFactoryProducer<CCutSequenceObject>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<CCutSequenceObject>::Create(ZROUTCLASSINFO &);

// 0x004472e8: ZFactoryProducer<CCutSequenceCommand>::Create (108 bytes)
template ZBaseConRout *ZFactoryProducer<CCutSequenceCommand>::Create(ZROUTCLASSINFO &);

// 0x00447354: ZFactoryProducer<CCutSequenceObjects>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<CCutSequenceObjects>::Create(ZROUTCLASSINFO &);

// 0x004473b8: ZFactoryProducer<CCutSequenceShowHide>::Create (104 bytes)
template ZBaseConRout *ZFactoryProducer<CCutSequenceShowHide>::Create(ZROUTCLASSINFO &);

// 0x00447420: ZFactoryProducer<CCutsequenceShowSubtitle>::Create (104 bytes)
template ZBaseConRout *ZFactoryProducer<CCutsequenceShowSubtitle>::Create(ZROUTCLASSINFO &);

// 0x00447488: ZFactoryProducer<CCutSequenceProxy>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<CCutSequenceProxy>::Create(ZROUTCLASSINFO &);

// 0x004474ec: ZFactoryProducer<CCutSequenceMove>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CCutSequenceMove>::Create(ZROUTCLASSINFO &);

// 0x00447548: ZFactoryProducer<ZCutSeqDeleteObj>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZCutSeqDeleteObj>::Create(ZROUTCLASSINFO &);

// 0x004475ac: ZFactoryProducer<CExternCutSequenceCommand>::Create (108 bytes)
template ZBaseConRout *ZFactoryProducer<CExternCutSequenceCommand>::Create(ZROUTCLASSINFO &);

// 0x00447618: ZFactoryProducer<ZCutSeqBlood>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZCutSeqBlood>::Create(ZROUTCLASSINFO &);

// 0x0044767c: ZFactoryProducer<ZCutPushSceneOnKeyStart>::Create (104 bytes)
template ZBaseConRout *ZFactoryProducer<ZCutPushSceneOnKeyStart>::Create(ZROUTCLASSINFO &);

// 0x004476e4: ZCutSeqBlood::~ZCutSeqBlood (36 bytes)
ZCutSeqBlood::~ZCutSeqBlood() {}

// 0x00447708: ZCutSeqBlood::~ZCutSeqBlood (64 bytes)

// 0x00447748: ZCutSeqBlood::GetProperties (12 bytes)
const ZPropertyInfo &ZCutSeqBlood::GetProperties() const {
    return Info;
}

#if !defined(OPENBLOOD_TARGET_PS2)
const ZPropertyInfo &CCutSequenceEvent::GetProperties() const {
    return ZEventBase::GetProperties();
}
#endif
