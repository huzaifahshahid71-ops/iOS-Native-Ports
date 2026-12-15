#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/m13poscontroller.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/pathfinder4/pf4interface.h"
#include "engine/fysix/fysix_vector.h"

ZROUTCLASSINFO ZGEOM_M13PosController_ClassInfo("ZGEOM_M13PosController", sizeof(ZM13PosController), 0,
    "M13PosController", "ZGEOM", 0, 0, 0);
ZFactoryProducer<ZM13PosController> ZM13PosController_Producer(
    "ZGEOM_M13PosController", ZGEOM_M13PosController_ClassInfo);
ZFactoryProducer<ZM13PosController> ZM13PosController_Producer2("M13PosController", ZGEOM_M13PosController_ClassInfo);

// 0x002f9938: ZM13PosController::ZM13PosController (88 bytes)
ZM13PosController::ZM13PosController() {
    m_iNrOfActors = 0;
    for (int i = 0; i < 10; i++) {
        m_aActors[i] = 0;
    }
}

// 0x002f9990: ZM13PosController::GetIndex (60 bytes)
int ZM13PosController::GetIndex(ZGEOM *pActor) {
    for (int i = 0; i < m_iNrOfActors; i++) {
        if (m_aActors[i] == pActor) {
            return i;
        }
    }
    return -1;
}

// 0x002f99cc: ZM13PosController::AddActor (92 bytes)
void ZM13PosController::AddActor(ZGEOM *pActor) {
    if (GetIndex(pActor) == -1 && m_iNrOfActors < 10) {
        m_aActors[m_iNrOfActors++] = pActor;
    }
}

// 0x002f9a28: ZM13PosController::RemoveActor (100 bytes)
void ZM13PosController::RemoveActor(ZGEOM *pActor) {
    int index = GetIndex(pActor);
    if (index != -1) {
        m_aActors[index] = 0;
        m_iNrOfActors--;
        if (m_iNrOfActors > 0 && index != m_iNrOfActors) {
            m_aActors[index] = m_aActors[m_iNrOfActors];
            m_aActors[m_iNrOfActors] = 0;
        }
    }
}

// 0x002f9a8c: ZM13PosController::AdjustPosToPathfinder (404 bytes)
void ZM13PosController::AdjustPosToPathfinder(float *pos) {
    V3 m_vTargetPos;
    vset(m_vTargetPos, 0.0f, 0.0f, 0.0f);
    m_pBaseGeom->GetRootPoint(m_vTargetPos);
    float maxDist = vdist(pos, m_vTargetPos);
    PF4::ZLocation location;
    g_pEngineData->m_pPathfinder4Data->MapLocation(m_vTargetPos, location);
    PF4::ZInterface *pf = g_pEngineData->m_pPathfinder4Data;
    V2 target;
    target[0] = pos[0];
    target[1] = pos[2];
    V3 hitline[2];
    V3 dummy;
    bool bHitWall;
    V3 dir;
    float dist = pf->FindWallIntersection(location, target, maxDist, hitline, dummy, bHitWall, 0, false, false);
    if (dist > 100.0f || !bHitWall) {
        if (bHitWall) {
            vsub(dir, pos, m_vTargetPos);
            vsetlen(dir, dist * 0.9f);
            vadd(pos, m_vTargetPos, dir);
        }
    }
}

// 0x002f9c20: ZM13PosController::GetPosition (260 bytes)
void ZM13PosController::GetPosition(ZGEOM *pActor, float *pos) {
    float fZero = 0.0f;
    pos[0] = pos[1] = pos[2] = fZero;
    int indx = GetIndex(pActor);
    if (indx != -1) {
        V3 rotAxis;
        float fAngle = static_cast<float>(indx) / static_cast<float>(m_iNrOfActors);
        pos[0] = fZero;
        pos[2] = -300.0f;
        pos[1] = fZero;
        rotAxis[0] = fZero;
        rotAxis[2] = fZero;
        rotAxis[1] = (fAngle + fAngle) * 3.1415927f;
        vrot(pos, rotAxis);
    }
    V3 temp;
    temp[0] = temp[1] = temp[2] = fZero;
    m_pBaseGeom->GetRootPoint(temp);
    vadd(pos, temp, pos);
    AdjustPosToPathfinder(pos);
}

// 0x002f9d24: __static_initialization_and_destruction_0 (612 bytes)

// 0x002f9f88: global constructors keyed to ZGEOM_M13PosController_ClassInfo (28 bytes)

// 0x002f9fa4: global destructors keyed to ZGEOM_M13PosController_ClassInfo (28 bytes)

// 0x0045fc78: ZM13PosController::~ZM13PosController (36 bytes)
ZM13PosController::~ZM13PosController() {}

// 0x0045fcdc: ZM13PosController::GetProperties (12 bytes)
const ZPropertyInfo &ZM13PosController::GetProperties() const {
    return Info;
}

// 0x0045fce8: ZFactoryProducer<ZM13PosController>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZM13PosController>::Create(ZROUTCLASSINFO &);

