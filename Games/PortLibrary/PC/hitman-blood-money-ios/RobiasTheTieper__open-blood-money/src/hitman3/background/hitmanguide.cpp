#include "hitman3/background/hitmanguide.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zlist.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/coli.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/globals/globals.h"
#include "engine/system/abs.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/characters/zhitman3movement.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/zstdlib/extpolymath.h"
#include "openblood/replaceable.h"

static const float BOUNDS_EXTREME = 1e38f;

static const float CLIMB_WALL_UPPER_MARGIN = 190.0f;

TypeID ZHM3HitmanMovementGuide::m_Id = 0;
TypeID ZHM3HitmanMovementGuide::m_Mask = 0;
ZFactoryProducer<ZHM3HitmanMovementGuide> ZHM3HitmanMovementGuide_Producer(0x200435,
    ZGEOMCLASSINFO("ZHM3HitmanMovementGuide", sizeof(ZHM3HitmanMovementGuide), 0, 0x200435, 0, "ZSTDOBJ",
        ZGeomValidator<ZHM3HitmanMovementGuide>::SetTypeIDAndMask, &ZHM3HitmanMovementGuide::m_Id, &ZHM3HitmanMovementGuide::m_Mask));
ZGEOMCLASSINFO &ZHM3HitmanMovementGuide::m_OldClassInfo = ZHM3HitmanMovementGuide_Producer.m_Data;

// 0x002d9fbc: ZHM3HitmanMovementGuide::PostLoad (40 bytes)
bool ZHM3HitmanMovementGuide::PostLoad(ISerializerStream &stream) {
    Hide(true);
    return true;
}

// 0x002d9fe4: ZHM3HitmanMovementGuide::ZHM3HitmanMovementGuide (160 bytes)
ZHM3HitmanMovementGuide::ZHM3HitmanMovementGuide(const char *pName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(pName, pBaseGeom) {
    mreset(m_mGuide);
    m_iMountDismountMask = 0;
    vreset(m_vGuideOrigo);
    vreset(m_vGuideSize);
    vreset(m_vGuideStartPosA);
    vreset(m_vGuideStartPosB);
    m_vGuideMin[0] = m_vGuideMin[1] = 0.0f;
    m_vGuideMax[0] = m_vGuideMax[1] = 0.0f;
    m_vGuideMoveMin[0] = m_vGuideMoveMin[1] = 0.0f;
    m_vGuideMoveMax[0] = m_vGuideMoveMax[1] = 0.0f;
}

// 0x002da084: ZHM3HitmanMovementGuide::~ZHM3HitmanMovementGuide (36 bytes)
ZHM3HitmanMovementGuide::~ZHM3HitmanMovementGuide() {}

// 0x002da0a8: ZHM3HitmanMovementGuide::~ZHM3HitmanMovementGuide (52 bytes)

// 0x002da0dc: ZHM3HitmanMovementGuide::ClassInit (140 bytes)
void ZHM3HitmanMovementGuide::ClassInit() {
    ZLIST *pGuideList = static_cast<ZLIST *>(g_pEngineData->m_pRoot->FindGeom("MovementGuideList", 0));
    if (!pGuideList) {
        pGuideList = static_cast<ZLIST *>(g_pEngineData->m_pRoot->CreateGeom("MovementGuideList", GEOMCLASS_List, true));
    }
    pGuideList->AddGeom(this);
}

// 0x002da168: ZHM3HitmanMovementGuide::ClassInit2 (40 bytes)
void ZHM3HitmanMovementGuide::ClassInit2() {
    Initialize();
    InitializeMountDismountPoints();
}

// 0x002da190: ZHM3HitmanMovementGuide::CopyData (44 bytes)
void ZHM3HitmanMovementGuide::CopyData(const ZGEOM *pSource) {
    const ZHM3HitmanMovementGuide *pSourceGuide = static_cast<const ZHM3HitmanMovementGuide *>(pSource);
    m_eGuideType = pSourceGuide->m_eGuideType;
    memcpy(m_Vertices, pSourceGuide->m_Vertices, sizeof(m_Vertices));
}

// 0x002da1bc: ZHM3HitmanMovementGuide::Initialize (500 bytes)
void ZHM3HitmanMovementGuide::Initialize() {
    V3 vWork;
    if (!PrimHandle()) {
        V3 vMin;
        V3 vMax;
        zmath::vset(vMin, BOUNDS_EXTREME, BOUNDS_EXTREME, BOUNDS_EXTREME);
        zmath::vset(vMax, -BOUNDS_EXTREME, -BOUNDS_EXTREME, -BOUNDS_EXTREME);
        for (int i = 0; i < 4; i++) {
            vmin(vMin, &m_Vertices[i]);
            vmax(vMax, &m_Vertices[i]);
        }
        vadd(vWork, vMax, vMin);
        vscalar(vWork, 0.5f);
        SetCen(vWork);
        vsub(vWork, vMax, vWork);
        SetSize(vWork);
        SetRadius(vlen(vWork) + 1.0f);
    }
    GetRootNormal(vWork);
    createmat(m_mGuide, vWork, 0);
    m_mGuide[3] = 0.0f;
    m_mGuide[5] = 0.0f;
    NormalizeMat(m_mGuide);
    switch (m_eGuideType) {
    case eWindow:
        InitializeHorizontalUpperPlane();
        InitializeClimbWindowGuide();
        break;
    case eClimbBox:
    case ePassObstacle:
    case eScaleWall:
        InitializeHorizontalUpperPlane();
        break;
    case eLadder:
    case eDrainPipe:
        InitializeVerticalPlane();
        InitializeCenterPosFromVerticalPlane();
        break;
    case eJumpBalcony:
        InitializeJumpBalconyGuide();
        break;
    default:
        InitializeVerticalPlane();
        break;
    }
}

// 0x002da3b0: ZHM3HitmanMovementGuide::InitializeVerticalPlane (668 bytes)
void ZHM3HitmanMovementGuide::InitializeVerticalPlane() {
    V3 pos[4];
    V3 vect[4];
    V3 vCenter;
    int32 iPos[4] = { 0, 1, 2, 3 };
    V3 vmin;
    V3 vmax;
    memcpy(pos, m_Vertices, sizeof(pos));
    GetRootPoint(pos[0]);
    GetRootPoint(pos[1]);
    GetRootPoint(pos[2]);
    GetRootPoint(pos[3]);
    vcopy(vCenter, m_pBaseGeom->Cen());
    GetRootPoint(vCenter);
    vsub(vect[0], pos[0], vCenter);
    vsub(vect[1], pos[1], vCenter);
    vsub(vect[2], pos[2], vCenter);
    vsub(vect[3], pos[3], vCenter);
    vmtmul(vect[0], m_mGuide);
    vmtmul(vect[1], m_mGuide);
    vmtmul(vect[2], m_mGuide);
    vmtmul(vect[3], m_mGuide);
    vmin[0] = vmax[0] = vect[3][0];
    vmin[1] = vmax[1] = vect[3][1];
    vmin[0] = vect[2][0] < vmin[0] ? vect[2][0] : vmin[0];
    vmin[1] = vect[2][1] < vmin[1] ? vect[2][1] : vmin[1];
    vmin[2] = vmax[2] = vect[3][2];
    vmin[2] = vect[2][2] < vmin[2] ? vect[2][2] : vmin[2];
    vmax[0] = vmax[0] < vect[2][0] ? vect[2][0] : vmax[0];
    vmax[1] = vmax[1] < vect[2][1] ? vect[2][1] : vmax[1];
    vmax[2] = vmax[2] < vect[2][2] ? vect[2][2] : vmax[2];
    vmin[0] = vect[1][0] < vmin[0] ? vect[1][0] : vmin[0];
    vmin[1] = vect[1][1] < vmin[1] ? vect[1][1] : vmin[1];
    vmin[2] = vect[1][2] < vmin[2] ? vect[1][2] : vmin[2];
    vmax[0] = vmax[0] < vect[1][0] ? vect[1][0] : vmax[0];
    vmax[1] = vmax[1] < vect[1][1] ? vect[1][1] : vmax[1];
    vmax[2] = vmax[2] < vect[1][2] ? vect[1][2] : vmax[2];
    vmin[1] = vect[0][1] < vmin[1] ? vect[0][1] : vmin[1];
    vmin[0] = vect[0][0] < vmin[0] ? vect[0][0] : vmin[0];
    vmin[2] = vect[0][2] < vmin[2] ? vect[0][2] : vmin[2];
    vmax[0] = vmax[0] < vect[0][0] ? vect[0][0] : vmax[0];
    vmax[1] = vmax[1] < vect[0][1] ? vect[0][1] : vmax[1];
    vmax[2] = vmax[2] < vect[0][2] ? vect[0][2] : vmax[2];
    vsub(m_vGuideSize, vmax, vmin);
    m_vGuideMax[0] = m_vGuideSize[0];
    m_vGuideMax[1] = m_vGuideSize[1];
    m_vGuideSize[2] = 0.0f;
    m_vGuideMin[0] = 0.0f;
    m_vGuideMin[1] = 0.0f;
    SetupGuideMoveLimits();
    vmmul(vmin, m_mGuide);
    vadd(m_vGuideOrigo, vCenter, vmin);
}

// 0x002da64c: ZHM3HitmanMovementGuide::SetupGuideMoveLimits (128 bytes)
void ZHM3HitmanMovementGuide::SetupGuideMoveLimits() {
    float minX = m_vGuideMin[0];
    float minY = m_vGuideMin[1];
    float maxX = m_vGuideMax[0];
    float maxY = m_vGuideMax[1];
    m_vGuideMoveMin[0] = minX;
    m_vGuideMoveMin[1] = minY;
    m_vGuideMoveMax[0] = maxX;
    m_vGuideMoveMax[1] = maxY;
    switch (m_eGuideType) {
    case eClimbWall:
    case eLedge:
    case eLadder:
    case eDrainPipe:
        m_vGuideMoveMin[0] = minX + 30.0f;
        m_vGuideMoveMin[1] = minY + 30.0f;
        m_vGuideMoveMax[0] = maxX - 30.0f;
        m_vGuideMoveMax[1] = maxY - 190.0f;
        break;
    default:
        break;
    }
}

// 0x002da6cc: ZHM3HitmanMovementGuide::InitializeHorizontalUpperPlane (160 bytes)
void ZHM3HitmanMovementGuide::InitializeHorizontalUpperPlane() {
    ZBaseGeom *pBaseGeom = m_pBaseGeom;
    const float *size = pBaseGeom->m_vSize;
    const float *center = pBaseGeom->m_vCen;
    float *origo = m_vGuideOrigo;
    m_vGuideSize[0] = size[0];
    m_vGuideSize[1] = size[1];
    m_vGuideSize[2] = size[2];
    float centerX = center[0];
    float centerY = center[1];
    float centerZ = center[2];
    zmath::vset(origo, centerX, centerY, centerZ);
    m_vGuideOrigo[1] += size[1];
    GetRootPoint(origo);
    M33 rootMat;
    mreset(rootMat);
    GetRootMat(rootMat);
    createmat(m_mGuide, rootMat, 0);
}

// 0x002da76c: ZHM3HitmanMovementGuide::InitializeClimbWindowGuide (448 bytes)
OBM_FN void ZHM3HitmanMovementGuide::InitializeClimbWindowGuide() {
    vcopy(m_vGuideOrigo, m_pBaseGeom->m_vCen);
    m_vGuideOrigo[1] += m_pBaseGeom->m_vSize[1];
    GetRootPoint(m_vGuideOrigo);
    V3 normal;
    zmath::vset(normal, 0.0f, 0.0f, -1.0f);
    GetRootVect(normal);
    createmat(m_mGuide, normal, 0);
    {
        const float *size = m_pBaseGeom->m_vSize;
        float x = -size[0];
        float y = -size[1];
        float z = -size[2];
        float *start = m_vGuideStartPosA;
        start[0] = x;
        start[1] = y;
        start[2] = z;
    }
    vadd(m_vGuideStartPosA, m_vGuideStartPosA, m_pBaseGeom->m_vCen);
    m_vGuideStartPosA[2] -= 20.0f;
    m_vGuideStartPosA[0] += 30.0f;
    GetRootPoint(m_vGuideStartPosA);
    {
        const float *size = m_pBaseGeom->m_vSize;
        float x = size[0];
        float y = -size[1];
        float z = size[2];
        float *start = m_vGuideStartPosB;
        start[0] = x;
        start[1] = y;
        start[2] = z;
    }
    vadd(m_vGuideStartPosB, m_vGuideStartPosB, m_pBaseGeom->m_vCen);
    m_vGuideStartPosB[2] += 20.0f;
    m_vGuideStartPosB[0] -= 30.0f;
    GetRootPoint(m_vGuideStartPosB);
}

// 0x002da92c: ZHM3HitmanMovementGuide::InitializeJumpBalconyGuide (340 bytes)
void ZHM3HitmanMovementGuide::InitializeJumpBalconyGuide() {
    vcopy(m_vGuideOrigo, m_pBaseGeom->m_vCen);
    m_vGuideOrigo[1] += m_pBaseGeom->m_vSize[1];
    GetRootPoint(m_vGuideOrigo);
    V3 normal;
    zmath::vset(normal, 0.0f, 0.0f, -1.0f);
    GetRootVect(normal);
    createmat(m_mGuide, normal, 0);
    {
        const float *size = m_pBaseGeom->m_vSize;
        float y = size[1];
        float z = -size[2];
        float *start = m_vGuideStartPosA;
        zmath::vset(start, 0.0f, y, z);
    }
    vadd(m_vGuideStartPosA, m_vGuideStartPosA, m_pBaseGeom->m_vCen);
    GetRootPoint(m_vGuideStartPosA);
    {
        const float *size = m_pBaseGeom->m_vSize;
        float y = size[1];
        float z = size[2];
        float *start = m_vGuideStartPosB;
        zmath::vset(start, 0.0f, y, z);
    }
    vadd(m_vGuideStartPosB, m_vGuideStartPosB, m_pBaseGeom->m_vCen);
    GetRootPoint(m_vGuideStartPosB);
}

// 0x002daa80: ZHM3HitmanMovementGuide::InitializeCenterPosFromVerticalPlane (128 bytes)
void ZHM3HitmanMovementGuide::InitializeCenterPosFromVerticalPlane() {
    m_vGuideStartPosA[2] = 0.0f;
    m_vGuideStartPosA[1] = m_vGuideMin[1];
    m_vGuideStartPosA[0] = (m_vGuideMax[0] - m_vGuideMin[1]) * 0.5f;
    GuideToWorldPos(m_vGuideStartPosA);
    m_vGuideStartPosB[0] = (m_vGuideMax[0] - m_vGuideMin[1]) * 0.5f;
    m_vGuideStartPosB[1] = m_vGuideMax[1];
    m_vGuideStartPosB[2] = 0.0f;
    GuideToWorldPos(m_vGuideStartPosB);
}

// 0x002dab00: ZHM3HitmanMovementGuide::InitializeMountDismountPoints (96 bytes)
void ZHM3HitmanMovementGuide::InitializeMountDismountPoints() {
    switch (m_eGuideType) {
    case eLedge:
        InitializeMountDismountPointsLedge();
        break;
    case eLadder:
        m_iMountDismountMask |= (1 << eDismountTop) | (1 << eDismountBottom) | (1 << eMountTop) | (1 << eMountBottom);
        break;
    case eDrainPipe:
        InitializeMountDismountPointsDrainPipe();
        break;
    default:
        break;
    }
}

// 0x002dab60: ZHM3HitmanMovementGuide::InitializeMountDismountPointsLedge (924 bytes)
void ZHM3HitmanMovementGuide::InitializeMountDismountPointsLedge() {
    V3 p0;
    V3 p1;
    V3 vOrg;
    V3 v0;
    vreset(vOrg);
    vOrg[0] = m_vGuideMax[0];
    vOrg[1] = 15.0f;
    vOrg[2] = 10.0f;
    v3copy(p0, vOrg);
    v3copy(p1, vOrg);
    p1[0] = vOrg[0] + 15.0f;
    GuideToWorldPos(p0);
    GuideToWorldPos(p1);
    vsub(v0, p1, p0);
    if (!CheckColi(p0, v0)) {
        v3copy(p0, p1);
        p1[1] -= 40.0f;
        vsub(v0, p1, p0);
        if (CheckColi(p0, v0))
            m_iMountDismountMask |= (1 << eDismountLeft);
        v3copy(p0, vOrg);
        p0[0] = vOrg[0] + 15.0f;
        v3copy(p1, vOrg);
        p1[0] = vOrg[0] + 15.0f;
        p1[2] = vOrg[2] - 35.0f;
        GuideToWorldPos(p0);
        GuideToWorldPos(p1);
        vsub(v0, p1, p0);
        if (CheckColi(p0, v0))
            m_iMountDismountMask |= (1 << eDismountLeftHalfway);
    }
    vreset(vOrg);
    vOrg[0] = m_vGuideMin[0];
    vOrg[1] = 15.0f;
    vOrg[2] = 10.0f;
    v3copy(p0, vOrg);
    v3copy(p1, vOrg);
    p1[0] = vOrg[0] - 15.0f;
    GuideToWorldPos(p0);
    GuideToWorldPos(p1);
    vsub(v0, p1, p0);
    if (CheckColi(p0, v0))
        return;
    v3copy(p0, p1);
    p1[1] -= 40.0f;
    vsub(v0, p1, p0);
    if (CheckColi(p0, v0))
        m_iMountDismountMask |= (1 << eDismountRight);
    v3copy(p0, vOrg);
    p0[0] = vOrg[0] - 15.0f;
    v3copy(p1, vOrg);
    p1[0] = vOrg[0] - 15.0f;
    p1[2] = vOrg[2] - 35.0f;
    GuideToWorldPos(p0);
    GuideToWorldPos(p1);
    vsub(v0, p1, p0);
    if (CheckColi(p0, v0))
        m_iMountDismountMask |= (1 << eDismountRightHalfway);
}

// 0x002daefc: ZHM3HitmanMovementGuide::InitializeMountDismountPointsDrainPipe (496 bytes)
void ZHM3HitmanMovementGuide::InitializeMountDismountPointsDrainPipe() {
    V3 position;
    V3 direction;
    position[0] = (m_vGuideMax[0] - m_vGuideMin[0]) * 0.5f;
    position[1] = m_vGuideMin[1] + 50.0f;
    position[2] = 25.0f;
    GuideToWorldPos(position);
    zmath::vset(direction, 0.0f, -100.0f, 0.0f);
    if (CheckColi(position, direction)) {
        m_iMountDismountMask |= (1 << eDismountBottom) | (1 << eMountBottom);
    }
    position[0] = (m_vGuideMax[0] - m_vGuideMin[0]) * 0.5f;
    position[1] = m_vGuideMax[1] - 50.0f;
    position[2] = 25.0f;
    GuideToWorldPos(position);
    zmath::vset(direction, 0.0f, 100.0f, 0.0f);
    if (!CheckColi(position, direction)) {
        vadd(position, position, direction);
        zmath::vset(direction, 0.0f, 0.0f, -50.0f);
        GuideToWorldVect(direction);
        if (!CheckColi(position, direction)) {
            vadd(position, position, direction);
            zmath::vset(direction, 0.0f, -50.0f, 0.0f);
            if (CheckColi(position, direction)) {
                m_iMountDismountMask |= (1 << eDismountTop) | (1 << eMountTop);
            }
        }
    }
}

// 0x002db0ec: ZHM3HitmanMovementGuide::CheckColi (160 bytes)
bool ZHM3HitmanMovementGuide::CheckColi(V3 &vFrom, V3 &v0) {
    COLI coli;
    v3copy(coli.lp, vFrom);
    v3copy(coli.ln, v0);
    coli.m_bBothSides = false;
    return g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, 0xff, GEOMCLASS_StdObj, true, false);
}

// 0x002db18c: ZHM3HitmanMovementGuide::GetRootNormal (184 bytes)
void ZHM3HitmanMovementGuide::GetRootNormal(float *n0) {
    const float *corner1 = &m_Vertices[3];
    const float *corner0 = &m_Vertices[0];
    const float *corner2 = &m_Vertices[6];
    V3 edge1;
    V3 edge2;
    vsub(edge1, corner1, corner0);
    vsub(edge2, corner2, corner0);
    vcross(n0, edge1, edge2);
    vnorm(n0);
    vneg(n0);
    GetRootVect(n0);
}

// 0x002db244: ZHM3HitmanMovementGuide::WorldToGuidePos (84 bytes)
void ZHM3HitmanMovementGuide::WorldToGuidePos(V3 &v0) {
    const float *origo = m_vGuideOrigo;
    vsub(v0, origo);
    vmtmul(v0, m_mGuide);
}

// 0x002db298: ZHM3HitmanMovementGuide::GuideToWorldPos (108 bytes)
void ZHM3HitmanMovementGuide::GuideToWorldPos(V3 &v0) {
    vmmul(v0, m_mGuide);
    const float *origo = m_vGuideOrigo;
    vadd(v0, origo);
}

// 0x002db304: ZHM3HitmanMovementGuide::GuideToWorldVect (32 bytes)
void ZHM3HitmanMovementGuide::GuideToWorldVect(V3 &v0) {
    vmmul(v0, m_mGuide);
}

// 0x002db324: ZHM3HitmanMovementGuide::IsXZGuide (16 bytes)
bool ZHM3HitmanMovementGuide::IsXZGuide() {
    return m_eGuideType == eClimbBox || m_eGuideType == ePassObstacle;
}

// 0x002db334: ZHM3HitmanMovementGuide::IsLocalGuidePosValid (144 bytes)
bool ZHM3HitmanMovementGuide::IsLocalGuidePosValid(V3 &p0, float fDeltaVal) {
    if (p0[0] + fDeltaVal < GuideMin()[0])
        return false;
    if (p0[0] - fDeltaVal > GuideMax()[0])
        return false;
    if (m_eGuideType == eClimbWall) {
        if (p0[1] - fDeltaVal > GuideMax()[1] - CLIMB_WALL_UPPER_MARGIN)
            return false;
        if (p0[1] + fDeltaVal < GuideMin()[1])
            return false;
    } else {
        if (p0[1] - fDeltaVal > GuideMax()[1])
            return false;
        if (p0[1] + fDeltaVal < GuideMin()[1])
            return false;
    }
    return true;
}

// 0x002db3c4: ZHM3HitmanMovementGuide::GetNearestMountPos (564 bytes)
void ZHM3HitmanMovementGuide::GetNearestMountPos(V3 &p0, bool bAddAttachDist) {
    V3 vBounds;
    switch (m_eGuideType) {
    case eLedge:
        WorldToGuidePos(p0);
        p0[0] = ZMAX(ZMIN(m_vGuideMax[0], p0[0]), m_vGuideMin[0]);
        p0[1] = 0.0f;
        break;
    case eClimbWall:
        WorldToGuidePos(p0);
        p0[0] = ZMAX(ZMIN(m_vGuideMax[0], p0[0]), m_vGuideMin[0]);
        p0[1] = ZMAX(ZMIN(m_vGuideMax[1], p0[1]), m_vGuideMin[1]);
        break;
    case eClimbBox:
    case ePassObstacle:
        GetLocalPoint(p0);
        NearestPointToGeom(this, p0);
        GetRootPoint(p0);
        return;
    case eWindow:
    case eScaleWall: {
        GetLocalPoint(p0);
        vsub(p0, m_pBaseGeom->Cen());
        vcopy(vBounds, m_pBaseGeom->Size());
        if (ZAbs(p0[0]) > vBounds[0])
            p0[0] = p0[0] < 0.0f ? -vBounds[0] : vBounds[0];
        if (ZAbs(p0[2]) > vBounds[2])
            p0[2] = p0[2] < 0.0f ? -vBounds[2] : vBounds[2];
        p0[1] = vBounds[1];
        vadd(p0, m_pBaseGeom->Cen());
        GetRootPoint(p0);
        return;
    }
    case eLadder:
    case eDrainPipe:
        WorldToGuidePos(p0);
        p0[0] = (m_vGuideMax[0] - m_vGuideMin[0]) * 0.5f;
        p0[1] = ZMAX(ZMIN(m_vGuideMax[1], p0[1]), m_vGuideMin[1]);
        break;
    default:
        return;
    }
    p0[2] = bAddAttachDist ? GetAttachDist() : 0.0f;
    GuideToWorldPos(p0);
}

// 0x002db5f8: ZHM3HitmanMovementGuide::GetAttachDist (116 bytes)
float ZHM3HitmanMovementGuide::GetAttachDist() {
    switch (m_eGuideType) {
    case eClimbWall:
        return 31.0f;
    case eLedge:
        return 15.0f;
    case eLadder:
        return 30.0f;
    case eDrainPipe:
        return 15.0f;
    default:
        return 0.0f;
    }
}

// 0x002db66c: ZHM3MovementGuideList::ZHM3MovementGuideList (8 bytes)
ZHM3MovementGuideList::ZHM3MovementGuideList() {
    m_GuideList.m_lNrEntries = 0;
}

// 0x002db674: ZHM3MovementGuideList::Init2 (72 bytes)
void ZHM3MovementGuideList::Init2() {
    m_pGuideZList = static_cast<ZLIST *>(g_pEngineData->m_pRoot->FindGeom("MovementGuideList", 0));
}

// 0x002db6bc: ZHM3MovementGuideList::Update (1200 bytes)
void ZHM3MovementGuideList::Update() {
    V3 vHitman;
    static const float fMaxDist = 215.0f;
    ZHitman3 *pHitman;
    REF rRef;
    RefRun RRun;
    m_GuideList.Clear();
    vreset(vHitman);
    pHitman = GetHM3GameData()->GetHitman();
    pHitman->GetRootPoint(vHitman);
    if (!m_pGuideZList)
        return;
    if (!m_pGuideZList->m_pZList)
        return;
    m_pGuideZList->m_pZList->RunInitNxtRef(&RRun);
    for (rRef = m_pGuideZList->m_pZList->RunNxtRef(&RRun); RRun._RunPtr; rRef = m_pGuideZList->m_pZList->RunNxtRef(&RRun)) {
        ZHM3HitmanMovementGuide *pGuide = static_cast<ZHM3HitmanMovementGuide *>(ZGEOM::RefToPtr(rRef));
        SGuideData data;
        V3 v0;
        V3 p0;
        data.m_pGuide = pGuide;
        v3copy(data.m_vClosestPoint, vHitman);
        pGuide->GetLocalPoint(data.m_vClosestPoint);
        NearestPointToGeom(pGuide, data.m_vClosestPoint);
        pGuide->GetRootPoint(data.m_vClosestPoint);
        vsub(data.m_vGuideHitman, data.m_vClosestPoint, vHitman);
        v3copy(v0, data.m_vGuideHitman);
        if (pGuide->IsXZGuide())
            v0[1] = 0.0f;
        data.m_fDistance = vlen(v0);
        if (215.0f < data.m_fDistance)
            continue;
        switch (pGuide->m_eGuideType) {
        case ZHM3HitmanMovementGuide::eClimbWall:
            break;
        case ZHM3HitmanMovementGuide::eClimbBox:
        case ZHM3HitmanMovementGuide::ePassObstacle:
            if (data.m_vClosestPoint[1] < vHitman[1] + 25.0f)
                continue;
            break;
        case ZHM3HitmanMovementGuide::eLedge:
            if (pHitman->GetActiveMovementType() != HM3MC_WALLHUG) {
                v3copy(p0, vHitman);
                pGuide->WorldToGuidePos(p0);
                if (p0[2] < 0.0f)
                    continue;
            }
            break;
        case ZHM3HitmanMovementGuide::eLadder:
            p0[0] = pGuide->m_vGuideMin[0];
            p0[1] = pGuide->m_vGuideMax[1];
            p0[2] = 0.0f;
            pGuide->GuideToWorldPos(p0);
            if (p0[1] - 5.0f < vHitman[1])
                break;
            v3copy(p0, vHitman);
            pGuide->WorldToGuidePos(p0);
            if (p0[2] < -30.0f)
                continue;
            break;
        case ZHM3HitmanMovementGuide::eDrainPipe:
            p0[0] = pGuide->m_vGuideMin[0];
            p0[1] = pGuide->m_vGuideMax[1];
            p0[2] = 0.0f;
            pGuide->GuideToWorldPos(p0);
            if (p0[1] - 30.0f < vHitman[1])
                break;
            v3copy(p0, vHitman);
            pGuide->WorldToGuidePos(p0);
            if (p0[2] < -30.0f)
                continue;
            break;
        default:
            break;
        }
        v3copy(p0, data.m_vClosestPoint);
        data.m_fAngle = ZAbs(GetHM3GameData()->GetHitman()->GetAngleToPos(p0));
        if (m_GuideList.Count() >= 8) {
            if (data.m_fDistance < m_GuideList.GetSortValue(0))
                m_GuideList.Remove(0);
            else
                continue;
        }
        m_GuideList.Add(data, data.m_fDistance);
    }
}

// 0x002dbb6c: ZHM3MovementGuideList::GetNearbyGuide (568 bytes)
ZHM3HitmanMovementGuide *ZHM3MovementGuideList::GetNearbyGuide(V3 &vPosition, ZHM3HitmanMovementGuide::EHM3GuideType eType, float fMaxDistance, float fMaxAngle, V3 &p0, ZHM3HitmanMovementGuide *pNotCurrentGuide) {
    ZHM3HitmanMovementGuide *pClosestGuide = 0;
    memset(&pClosestGuide, 0, sizeof(pClosestGuide));
    float fClosestDistance = BOUNDS_EXTREME;
    for (ZStackArrayGuideList::iterator it = m_GuideList.begin(); it != m_GuideList.end(); it++) {
        SGuideData data = *it;
        ZHM3HitmanMovementGuide *pGuide = data.m_pGuide;
        if (pNotCurrentGuide && pNotCurrentGuide == pGuide)
            continue;
        if (eType != ZHM3HitmanMovementGuide::eAnyGuide && eType != pGuide->m_eGuideType)
            continue;
        float fDistanceToGuide;
        switch (pGuide->m_eGuideType) {
        case ZHM3HitmanMovementGuide::eClimbWall:
        case ZHM3HitmanMovementGuide::eLedge:
        case ZHM3HitmanMovementGuide::eDrainPipe: {
            V3 p1;
            v3copy(p1, vPosition);
            pGuide->GetLocalPoint(p1);
            NearestPointToGeom(pGuide, p1);
            pGuide->GetRootPoint(p1);
            V3 v0;
            vsub(v0, p1, vPosition);
            fDistanceToGuide = vlen(v0);
            break;
        }
        default:
            fDistanceToGuide = data.m_fDistance;
            break;
        }
        if (fMaxDistance < fDistanceToGuide)
            continue;
        if (pClosestGuide && fClosestDistance < fDistanceToGuide)
            continue;
        pClosestGuide = pGuide;
        fClosestDistance = fDistanceToGuide;
        v3copy(p0, data.m_vClosestPoint);
    }
    return pClosestGuide;
}

// 0x002dbda4: __static_initialization_and_destruction_0 (340 bytes)

// 0x002dbef8: global constructors keyed to ZHM3HitmanMovementGuide::m_Id (28 bytes)

// 0x002dbf14: global destructors keyed to ZHM3HitmanMovementGuide::m_Id (28 bytes)

// 0x0045dec8: ZHM3HitmanMovementGuide::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3HitmanMovementGuide::GetProperties() const {
    return Info;
}

// 0x0045ded4: ZHM3HitmanMovementGuide::GetObjectId (12 bytes)
TypeID ZHM3HitmanMovementGuide::GetObjectId() const {
    return m_Id;
}

// 0x0045dee0: ZHM3HitmanMovementGuide::GetObjectIdAndMask (28 bytes)
void ZHM3HitmanMovementGuide::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045defc: ZHM3HitmanMovementGuide::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3HitmanMovementGuide::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045df08: ZGeomValidator<ZHM3HitmanMovementGuide>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3HitmanMovementGuide>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045df1c: ZFactoryProducer<ZHM3HitmanMovementGuide>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3HitmanMovementGuide>::Create(ZGEOMCLASSINFO &);

// 0x0045df64: znew_placement<ZHM3HitmanMovementGuide, char const*, ZBaseGeom*> (48 bytes)
