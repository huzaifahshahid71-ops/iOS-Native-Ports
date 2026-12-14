#include "common/zstl/zstlstring.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/exchange_templates.h"
#include "engine/globals/globals.h"
#include "engine/shared/vehicles/basemover.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/shared/vehicles/pathfinderif.h"
#include "engine/shared/vehicles/zvehicle.h"

const float BaseMover::WARN_BOX_LEN_FAC = 0.75f;

template <> void ISerializerStream::Exchange<V3>(const char *name, V3 &data);

// 0x00264cc0: BaseMover::BaseMover (128 bytes)
BaseMover::BaseMover()
    : m_fWarnLookAheadTime(6.0f) {}

// 0x00264d40: BaseMover::~BaseMover (44 bytes)
BaseMover::~BaseMover() {}

// 0x00264d6c: BaseMover::~BaseMover (44 bytes)

// 0x00264d98: BaseMover::~BaseMover (56 bytes)

// 0x00264dd0: BaseMover::Init (20 bytes)
void BaseMover::Init() {
    InitWarningSystem();
}

// 0x00264de4: BaseMover::LoadSave (180 bytes)
void BaseMover::LoadSave(ISerializerStream &stream, const bool bSaving) {
    zstring s;
    stream.Exchange("m_vWarningBoxSize", m_vWarningBoxSize);
    PF4::ZInterface *pPF = g_pEngineData->m_pPathfinder4Data;
    pPF->RemoveObstacle(&m_DynObstacles[0]);
    m_DynObstacles[0].m_Dir[0] = m_pVehicle->RootMat()[0];
    m_DynObstacles[0].m_Dir[1] = m_pVehicle->RootMat()[2];
    pPF->AddObstacle(&m_DynObstacles[0], m_pVehicle->RootPos());
}

// 0x00264e98: BaseMover::FrameUpdate (20 bytes)
void BaseMover::FrameUpdate() {
    UpdateWarningSystem();
}

// 0x00264eac: BaseMover::IsHumanMover (8 bytes)
// Only HumanMover overrides this query; the base mover is never human-driven.
bool BaseMover::IsHumanMover() const {
    return false;
}

// 0x00264eb4: BaseMover::InitWarningSystem (564 bytes)
void BaseMover::InitWarningSystem() {
    PF4::ZInterface *pPF = g_pEngineData->m_pPathfinder4Data;
    vcopy(m_vWarningBoxSize, m_pVehicle->BoneDefinitions()[1].Size);
    m_vWarningBoxSize[0] *= 1.03f;
    m_vWarningBoxSize[2] *= 1.03f;
    m_DynObstacles.Add(PF4::ZDynamicObstacle(m_vWarningBoxSize, 1));
    m_DynObstacles[0].m_Dir[0] = m_pVehicle->RootMat()[0];
    m_DynObstacles[0].m_Dir[1] = m_pVehicle->RootMat()[2];
    pPF->AddObstacle(&m_DynObstacles[0], m_pVehicle->RootPos());
    vcopy(m_vWarningBoxSize, m_pVehicle->BoneDefinitions()[1].Size);
    m_vWarningBoxSize[0] *= 1.5f;
    m_vWarningBoxSize[2] *= 1.5f;
    for (int32 i = 1; i != MAX_OBSTACLE_COUNT; i++)
        m_DynObstacles.Add(PF4::ZDynamicObstacle(m_vWarningBoxSize, 2));
}

// 0x002650e8: BaseMover::UpdateWarningSystem (704 bytes)
void BaseMover::UpdateWarningSystem() {
    PF4::ZInterface *pPF = g_pEngineData->m_pPathfinder4Data;
    uint32 iObstCount = ActiveObstacleCount();
    if (iObstCount == 0) {
        if (m_DynObstacles[0].IsLinked())
            pPF->RemoveObstacle(&m_DynObstacles[0]);
    } else {
        V3 vPos;
        m_DynObstacles[0].m_Dir[0] = m_pVehicle->RootMat()[0];
        m_DynObstacles[0].m_Dir[1] = m_pVehicle->RootMat()[2];
        vset(vPos, 0.0f, 0.0f, 0.0f);
        m_pVehicle->GetCen(vPos);
        m_pVehicle->GetRootPoint(vPos);
        if (m_DynObstacles[0].IsLinked() && Spd() > 0.0f)
            pPF->MoveObstacle(&m_DynObstacles[0], vPos);
        else if (!m_DynObstacles[0].IsLinked())
            pPF->AddObstacle(&m_DynObstacles[0], vPos);
    }
    for (uint32 i = 1; i != MAX_OBSTACLE_COUNT; i++) {
        if (i < iObstCount) {
            V3 vDir;
            V3 vPos;
            float fDistAhead = static_cast<float>(i) * ObstacleSpacing();
            PathFinder()->GetPathPos(vPos, fDistAhead);
            PathFinder()->GetPathDir(vDir, fDistAhead);
            m_DynObstacles[i].m_Dir[0] = vDir[0];
            m_DynObstacles[i].m_Dir[1] = vDir[2];
            if (m_DynObstacles[i].IsLinked() && Spd() > 0.0f)
                pPF->MoveObstacle(&m_DynObstacles[i], vPos);
            else if (!m_DynObstacles[i].IsLinked())
                pPF->AddObstacle(&m_DynObstacles[i], vPos);
        } else if (m_DynObstacles[i].IsLinked()) {
            pPF->RemoveObstacle(&m_DynObstacles[i]);
        }
    }
}

// 0x002653a8: BaseMover::ActiveObstacleCount (216 bytes)
const unsigned int BaseMover::ActiveObstacleCount() const {
    unsigned int iCount = 0;
    if (!Vehicle()->Active())
        return 0;
    float fDist = WarnLookAheadDist();
    float fCount = fDist / ObstacleSpacing();
    if (fDist < 0.0001220703125f)
        iCount = 0;
    else if (fCount < 1.0f)
        iCount = 1;
    else
        iCount = static_cast<int32>(fCount + 0.5f);
    iCount++;
    return iCount <= MAX_OBSTACLE_COUNT ? iCount : MAX_OBSTACLE_COUNT;
}

// 0x00452ea8: BaseMover::SetSpline (8 bytes)
void BaseMover::SetSpline(ZSHAPE *pSpline) {}

// 0x00452eb0: BaseMover::SteerAngle (8 bytes)
float BaseMover::SteerAngle() const {
    return 0.0f;
}

// 0x00452eb8: BaseMover::PathFinder (8 bytes)
// Only PathMover owns a path finder; a plain base mover exposes none.
PathFinderIF *BaseMover::PathFinder() const {
    return 0;
}

// 0x00452ec0: BaseMover::PathFinder (8 bytes)
void BaseMover::PathFinder(PathFinderIF *) {}

