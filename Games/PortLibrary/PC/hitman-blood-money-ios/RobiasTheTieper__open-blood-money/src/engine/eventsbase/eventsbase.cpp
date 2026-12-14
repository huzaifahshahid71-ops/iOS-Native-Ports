#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/eventsbase.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/audio/soundengine/musiccontrollerbase.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/camera/basecamera.h"
#include "engine/zstdlib/zmath.h"

void KeyControlGeom(ZBaseGeom *pBaseGeom, const float fMoveSpeed);

uint32 Link_Eventbase;
float g_fCamColiLen = 1000.0f;
int g_lCamColiCheckDynamic = 0;
int g_lCamColiCheckStatic = 0;
int g_lCamColiEnable = 0;

ZROUTCLASSINFO ZGEOM_MusicLocationDef_ClassInfo("ZGEOM_MusicLocationDef", sizeof(ZMusicLocations), 0, "MusicLocationDef", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZMusicLocations> ZMusicLocations_Producer("ZGEOM_MusicLocationDef",
    ZGEOM_MusicLocationDef_ClassInfo);
ZFactoryProducer<ZMusicLocations> ZMusicLocations_Producer2("MusicLocationDef",
    ZGEOM_MusicLocationDef_ClassInfo);
ZROUTCLASSINFO ZROOM_AdoptVisibility_ClassInfo("ZROOM_AdoptVisibility", sizeof(ZAdoptVisibility), 0, "AdoptVisibility", "ZROOM", 1000, 0, 0);
ZFactoryProducer<ZAdoptVisibility> ZAdoptVisibility_Producer("ZROOM_AdoptVisibility",
    ZROOM_AdoptVisibility_ClassInfo);
ZFactoryProducer<ZAdoptVisibility> ZAdoptVisibility_Producer2("AdoptVisibility",
    ZROOM_AdoptVisibility_ClassInfo);
ZROUTCLASSINFO ZCAMERA_PreviewCamera_ClassInfo("ZCAMERA_PreviewCamera", sizeof(ZPreviewCamera), 0, "PreviewCamera", "ZCAMERA", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZPreviewCamera> ZPreviewCamera_Producer("ZCAMERA_PreviewCamera",
    ZCAMERA_PreviewCamera_ClassInfo);
ZFactoryProducer<ZPreviewCamera> ZPreviewCamera_Producer2("PreviewCamera",
    ZCAMERA_PreviewCamera_ClassInfo);

// 0x001dedc8: ZMusicLocations::ZMusicLocations (64 bytes)
ZMusicLocations::ZMusicLocations() : m_pAreas(0), m_bIsInside(false) {}

// 0x001dee08: ZMusicLocations::Init (8 bytes)
void ZMusicLocations::Init() {}

// 0x001dee10: ZMusicLocations::PostInit (520 bytes)
void ZMusicLocations::PostInit() {
    bool bRoomBasedOnly = true;
    uint32 lAreaSize = 0;
    RefRun RRun;
    if (&m_rtRooms) {
        (&m_rtRooms)->RunInitNxtRef(&RRun);
        REF rCurrent = (&m_rtRooms)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZROOM *pCurrent = static_cast<ZROOM *>(ZGEOM::RefToPtr(rCurrent));
            if (pCurrent) {
                if (!IsGeomType<ZROOM>(pCurrent)) {
                    bRoomBasedOnly = false;
                    lAreaSize++;
                } else {
                    pCurrent->m_lMusicId = m_lLocationId;
                }
            }
            rCurrent = (&m_rtRooms)->RunNxtRef(&RRun);
        }
    }
    if (bRoomBasedOnly || !g_pSysInterface->m_pSoundDll) {
        Remove();
    } else {
        m_pAreas = new REFTAB(lAreaSize, 0);
        if (&m_rtRooms) {
            RefRun RRun;
            (&m_rtRooms)->RunInitNxtRef(&RRun);
            REF rCurrent = (&m_rtRooms)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pCurrent = ZGEOM::RefToPtr(rCurrent);
                if (pCurrent && !IsGeomType<ZROOM>(pCurrent)) {
                    m_pAreas->Add(rCurrent);
                }
                rCurrent = (&m_rtRooms)->RunNxtRef(&RRun);
            }
        }
    }
}

// 0x001df018: ZMusicLocations::FrameUpdate (168 bytes)
void ZMusicLocations::FrameUpdate() {
    if (m_pAreas->Count()) {
        if (m_pAreas) {
            RefRun run;
            m_pAreas->RunInitNxtRef(&run);
            REF rArea = m_pAreas->RunNxtRef(&run);
            while (run._RunPtr) {
                if (CheckInside(ZGEOM::RefToPtr(rArea))) {
                    return;
                }
                rArea = m_pAreas->RunNxtRef(&run);
            }
        }
    }
}

// 0x001df0c0: ZMusicLocations::CheckInside (248 bytes)
bool ZMusicLocations::CheckInside(ZGEOM *pGeom) {
    if (IsInside(pGeom)) {
        if (!m_bIsInside) {
            m_bIsInside = true;
            if (static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->GetMusicController()) {
                static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->GetMusicController()->SetLocation(m_lLocationId, true);
            }
        }
    } else if (m_bIsInside) {
        m_bIsInside = false;
        if (static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->GetMusicController()) {
            static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->GetMusicController()->SetLocation(m_lLocationId, false);
        }
        return false;
    }
    return true;
}

// 0x001df1b8: ZMusicLocations::IsInside (144 bytes)
bool ZMusicLocations::IsInside(ZGEOM *pGeom) {
    ZGEOM *pListener = static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->GetListener();
    if (pListener && pGeom) {
        V3 vPos;
        pListener->GetCen(vPos);
        pListener->GetRootPoint(vPos);
        pGeom->GetLocalPoint(vPos);
        return pGeom->CheckPointInside(vPos, -10.0f);
    }
    return false;
}

static inline void InitExtendedImpact(SExtendedImpactInfo &impact) {
    impact.fPercent = 1.0f;
    impact.m_HitCache.lIdHi = 0;
    impact.m_HitCache.lIdLo = 0;
    impact.m_iColiMaterialDescId = 0;
}

// 0x001df248: ZAdoptVisibility::Init (492 bytes)
void ZAdoptVisibility::Init() {
    M33 m0;
    V3 p0;
    m_pBaseGeom->GetRootTM(m0, p0);
    // GetRootTM stores the transposed root matrix, so the root matrix diagonal
    // (m_mMat[0], [4], [8]) lands at m0[2], m0[4] and m0[6].
    if (m0[6] == 1.0f && m0[4] == 1.0f && m0[2] == 1.0f && vIsZero(p0)) {
        if (&m_rtRooms) {
            RefRun RRun;
            (&m_rtRooms)->RunInitNxtRef(&RRun);
            REF rGroup = (&m_rtRooms)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(rGroup);
                if (pGeom && IsGeomType<ZGROUP>(pGeom)) {
                    const ZBaseGeom *pBaseGeom = pGeom->m_pBaseGeom;
                    while (pBaseGeom) {
                        if (pBaseGeom == pGeom->Parent()->m_pBaseGeom) {
                            break;
                        }
                        if (IsGeomType<ZROOM>(pBaseGeom)) {
                            static_cast<ZROOM *>(pBaseGeom->m_pExtraGeom)->SetAttachedDrawBaseGeom(m_pBaseGeom->m_pBaseGeom);
                        }
                        static_cast<ZGROUP *>(pGeom)->RecurGetNextGroup(&pBaseGeom);
                    }
                }
                rGroup = (&m_rtRooms)->RunNxtRef(&RRun);
            }
        }
        Remove();
    }
}

// 0x001df434: ZPreviewCamera::ZPreviewCamera (48 bytes)
ZPreviewCamera::ZPreviewCamera() {
}

// 0x001df464: ZPreviewCamera::~ZPreviewCamera (36 bytes)
ZPreviewCamera::~ZPreviewCamera() {}

// 0x001df488: ZPreviewCamera::~ZPreviewCamera (64 bytes)

// 0x001df4c8: ZPreviewCamera::Init (8 bytes)
void ZPreviewCamera::Init() {}

// 0x001df4d0: ZPreviewCamera::FrameUpdate (608 bytes)
void ZPreviewCamera::FrameUpdate() {
    V3 vDir;
    V3 v;
    M33 m;
    if (g_pEngineData->m_bPause) {
        GetBaseGeom()->ClassFrameUpdate();
    }
    KeyControlGeom(GetBaseGeom()->m_pBaseGeom, 100.0f);
    GetBaseGeom()->GetRootTM(m, v);
    v3copy(vDir, m);
    createmat(m, vDir, 0);
    GetBaseGeom()->SetRootTM(m, v);
    if (g_lCamColiEnable) {
        SExtendedImpactInfo Impact;
        InitExtendedImpact(Impact);
        V3 vStart = { 0.0f, -1.0f, 0.0f };
        V3 vColiDir = { 0.0f, 0.0f, g_fCamColiLen };
        GetBaseGeom()->GetRootPoint(vStart);
        GetBaseGeom()->GetRootVect(vColiDir);
        g_pSysInterface->TimeStampCounter(0, 0);
        ZCollisionBase::s_pCollisionBase->CalcLineColi(&Impact, GT_StdObjs, vStart, vColiDir, false, -1,
            g_lCamColiCheckStatic != 0, g_lCamColiCheckDynamic != 0);
        g_pSysInterface->TimeStampCounter(0, 0);
        Impact.fPercent = 1.0f;
        g_pSysInterface->TimeStampCounter(0, 0);
        ZCollisionBase::s_pCollisionBase->CalcLineColi(&Impact, GT_StdObjs, vStart, vColiDir, false, -1,
            g_lCamColiCheckStatic != 0, g_lCamColiCheckDynamic != 0);
        g_pSysInterface->TimeStampCounter(0, 0);
    }
}

// 0x00447754: ZMusicLocations::~ZMusicLocations (72 bytes)
ZMusicLocations::~ZMusicLocations() {}

// 0x0044779c: ZMusicLocations::~ZMusicLocations (88 bytes)

// 0x004477f4: ZAdoptVisibility::~ZAdoptVisibility (72 bytes)
ZAdoptVisibility::~ZAdoptVisibility() {}

// 0x0044783c: ZAdoptVisibility::~ZAdoptVisibility (88 bytes)

// 0x00447894: ZMusicLocations::GetProperties (12 bytes)
const ZPropertyInfo &ZMusicLocations::GetProperties() const {
    return Info;
}

// 0x004478a0: ZAdoptVisibility::GetProperties (12 bytes)
const ZPropertyInfo &ZAdoptVisibility::GetProperties() const {
    return Info;
}

// 0x004478ac: ZAdoptVisibility::GetEventPriority (8 bytes)
EEventPriority ZAdoptVisibility::GetEventPriority() const {
    return PRIORITY_SuperHigh;
}

// 0x004478b4: ZAdoptVisibility::CopyData (8 bytes)
void ZAdoptVisibility::CopyData(ZEventBase *pSource) {}

// 0x00447920: ZPreviewCamera::GetProperties (12 bytes)
const ZPropertyInfo &ZPreviewCamera::GetProperties() const {
    return Info;
}

// 0x0044792c: ZFactoryProducer<ZMusicLocations>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZMusicLocations>::Create(ZROUTCLASSINFO &);

// 0x00447988: ZFactoryProducer<ZAdoptVisibility>::Create (112 bytes)
template ZBaseConRout *ZFactoryProducer<ZAdoptVisibility>::Create(ZROUTCLASSINFO &);

// 0x004479f8: ZFactoryProducer<ZPreviewCamera>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZPreviewCamera>::Create(ZROUTCLASSINFO &);

