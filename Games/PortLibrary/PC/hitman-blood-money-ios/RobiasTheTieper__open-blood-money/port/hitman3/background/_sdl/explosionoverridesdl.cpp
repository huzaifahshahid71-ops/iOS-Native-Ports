#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/explosioncontroller.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsextend/zitem.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/zhitman3actions.h"
#include "engine/system/sysinterface.h"
#include "engine/animation/animation.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/zstdlib/ccom.h"
#include "hitman3/background/humanflow.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/geomsextend/ziklnkobj.h"
#include "openblood/crt.h"
#include "engine/ScriptInterfaces/audioevent.h"
#include "engine/mods/_sdl/modhooks.h"

// The game's sort of the blast's targets by distance (explosioncontroller.cpp).
int QSortCompareFunc2(const void *elem1, const void *elem2);

// Port copy of 0x00301bfc: CExplosionController::Explode (1268 bytes) (src/hitman3/background/explosioncontroller.cpp)
void CExplosionController::Explode()
{
    M33 m0;
    V3 p0;
    V3 s0;
    ZBaseGeom *pTargets[30];
    int32 iNumberOfTargets;
    int32 j;
    REF rCrowd;
    float fMaxRange;
    if (GetHM3GameData()->GetLevelControl()) {
        GetHM3GameData()->GetLevelControl()->OnObjectExplode(m_pBaseGeom);
    }
    ActivateFrameUpdate(false);
    if (ZGEOM::RefToPtr(m_rExplodedGeom)) {
        ZGEOM::RefToPtr(m_rExplodedGeom)->MakeActive();
    }
    m_bExploding = true;
    fMaxRange = m_fMaxRange;
    m_iTargetCheck = 0;
    m_pBaseGeom->GetRootTM(m0, p0);
    mreset(m0);
    p0[1] += fMaxRange / 5.0f;
    zmath::vset(s0, fMaxRange, fMaxRange / 2.0f + fMaxRange / 5.0f, fMaxRange);
    iNumberOfTargets = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(pTargets, pTargets + 30,
        GT_StdObjs, m0, p0, s0, COLIMASK_Background, false, true, true);
    m_iNumberOfTargets = 0;
    for (j = 0; j < iNumberOfTargets; j++) {
        if (pTargets[j] && (IsGeomType<ZIKLNKOBJ>(pTargets[j]) || pTargets[j]->m_pExtraGeom->FindEvent("ExplosionController"))) {
            m_pTargets[m_iNumberOfTargets++] = pTargets[j];
        }
    }
    rCrowd = CComRead(g_pEngineData->GetSceneCom(), "rCrowd");
    if (rCrowd) {
        static_cast<ZHFlow *>(ZGEOM::RefToPtr(rCrowd))->ExplodeBomb(p0, 500.0f);
    }
    vcopy(m_vExplosionCenter, m_pBaseGeom->m_pBaseGeom->m_vCen);
    m_pBaseGeom->GetRootPoint(m_vExplosionCenter);
    // Port: the mods hear of the explosion (explosion).
    PortModOnExplosion(m_vExplosionCenter, fMaxRange, m_pBaseGeom->GetRef());
    qsort(m_pTargets, m_iNumberOfTargets, sizeof(m_pTargets[0]), QSortCompareFunc2);
    g_pEngineData->RegisterZMsg("MSG_NOTIFYDUPLICATEGEOM", 0, 0, 0);
    ZROOM *InnerRoomList[32];
    uint32 lNrInnerRooms;
    uint32 i;
    lNrInnerRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(InnerRoomList,
        &InnerRoomList[32], m0, p0, s0, false);
    if (g_pSysInterface->m_pSoundDll && lNrInnerRooms) {
        M33 mTemp;
        V3 vTemp;
        mcpy(mTemp, m0);
        vcopy(vTemp, p0);
        InnerRoomList[0]->GetLocalMatPos(mTemp, vTemp);
        InnerRoomList[0]->AddSound3d(mTemp, vTemp, 0, eAudioEvent_EXPLOSION, 0, 0);
    }
    for (i = 0; i < lNrInnerRooms; i++) {
        REFTAB *pReftab = 0;
        m_pBaseGeom->SendCommand(InnerRoomList[i],
            g_pEngineData->RegisterZMsg("GetRoomShatterList", 0, 0, 0), &pReftab);
        if (pReftab) {
            RefRun RRun;
            pReftab->RunInitNxtRef(&RRun);
            REF rRef = pReftab->RunNxtRef(&RRun);
            for (; RRun._RunPtr; rRef = pReftab->RunNxtRef(&RRun)) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
                if (pGeom) {
                    if (m_iNumberOfTargets >= 30) {
                        break;
                    }
                    V3 p1;
                    vcopy(p1, pGeom->m_pBaseGeom->m_vCen);
                    pGeom->GetRootPoint(p1);
                    if (vdist(p0, p1) > fMaxRange) {
                        continue;
                    }
                    m_pTargets[m_iNumberOfTargets++] = pGeom->m_pBaseGeom;
                }
            }
        }
    }
    ActivateEffect();
}
