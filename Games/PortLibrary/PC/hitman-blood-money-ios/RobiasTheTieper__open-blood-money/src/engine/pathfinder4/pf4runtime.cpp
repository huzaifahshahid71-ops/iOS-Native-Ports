#include "engine/pathfinder4/pf4runtime.h"
#include "engine/system/sqrt.h"
#include "engine/system/abs.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_vector.h"
#include "openblood/crt.h"

int g_lDisplayPathLinesCommand = 0;
extern int g_lBoidsInfo;

// 0x0016c2bc: LinePointSide (128 bytes)
int LinePointSide(ZVector2f p0, ZVector2f p1, ZVector2f s, float eps) {
    ZVector2f dp = p1 - p0;
    ZVector2f n(dp.y, -dp.x);
    float f = (s - p0) * n;
    if (f < -eps)
        return -1;
    if (f > eps)
        return 1;
    return 0;
}

// 0x0016c33c: LinePointSide (116 bytes)
int LinePointSide(float *p0, float *p1, float *s, float eps) {
    V2 n = { p1[1] - p0[1], p0[0] - p1[0] };
    float f = (s[0] - p0[0]) * n[0] + (s[1] - p0[1]) * n[1];
    if (f < -eps)
        return -1;
    if (f > eps)
        return 1;
    return 0;
}

// 0x0016c3b0: LinePointSideXZ (108 bytes)
int LinePointSideXZ(float *p0, float *p1, float *s) {
    float dx = p1[0] - p0[0];
    float dz = p1[2] - p0[2];
    float sx = s[0] - p0[0];
    float sz = s[2] - p0[2];
    float side = sx * dz - sz * dx;
    if (side < -0.00001f)
        return -1;
    if (side > 0.00001f)
        return 1;
    return 0;
}

// 0x0016c41c: PF4RunTime::ZData::ComponentHeight (36 bytes)
float PF4RunTime::ZData::ComponentHeight(int iComponent, float x, float z) {
    return ComponentHeight(&m_pComponents[iComponent], x, z);
}

// 0x0016c440: PF4RunTime::ZData::ComponentHeight (180 bytes)
float PF4RunTime::ZData::ComponentHeight(ZComponent *pComp, float x, float z) {
    ZIndex offset = pComp->m_FirstHeightTree;
    ZIndex iNode = 0;
    ZIndex iSide;
    ZUIndex iSideCode;
    ZIndex iEquation;
    bool side;
    if (offset < 0)
        return 0.0f;
    do {
        iNode += offset;
        side = m_pHeightTrees[iNode].eqn[2] <= m_pHeightTrees[iNode].eqn[0] * x + m_pHeightTrees[iNode].eqn[1] * z;
        iSideCode = m_pHeightTrees[iNode].m_iSide[side];
        iSide = (ZIndex)iSideCode;
        iNode = iSide;
    } while (iSide >= 0);
    iEquation = ~iSideCode;
    if (iEquation < 0)
        return 0.0f;
    if (!m_pPlaneEquations)
        return 0.0f;
    return m_pPlaneEquations[iEquation].m_fA * x + m_pPlaneEquations[iEquation].m_fB * z + m_pPlaneEquations[iEquation].m_fC;
}

// 0x0016c4f4: PF4RunTime::ZData::MapInside (1016 bytes)
bool PF4RunTime::ZData::MapInside(const PF4::ZLocation &kSource, PF4::ZLocation &kNewTarget, bool bUseObstacle) {
    float d;
    float h;
    PF4::ZLocation kTarget;
    ZComponent *pkComponent;
    if (kSource.Graph() == -1)
        return false;
    pkComponent = &m_pComponents[kSource.Component()];
    kTarget = kSource;
    if (!kTarget.Inside()) {
        ZVector3f pos(kTarget.m_vPos[0], kTarget.m_vPos[1], kTarget.m_vPos[2]);
        int inside = 1;
        float best = std::numeric_limits<float>::max();
        for (int i = 0; i < pkComponent->m_Corners; i++) {
            int next = i + 1;
            if (next >= pkComponent->m_Corners)
                next = 0;
            int v0 = m_pCorners[pkComponent->m_FirstCorner + i].m_iVertex;
            int v1 = m_pCorners[pkComponent->m_FirstCorner + next].m_iVertex;
            ZVector2f p1 = m_pVertices[v0].m_kPos;
            ZVector2f p2 = m_pVertices[v1].m_kPos;
            float h1 = m_pVertices[v0].m_fHeight;
            float h2 = m_pVertices[v1].m_fHeight;
            ZVector2f dl = p2 - p1;
            ZVector2f dp = ZVector2f(pos) - p1;
            ZVector2f p;
            int s = dl.y * dp.x - dl.x * dp.y >= 0.0f;
            if (!s)
                inside = 0;
            if (m_pCorners[pkComponent->m_FirstCorner + i].m_iComponent != -1)
                continue;
            float u = dp * dl;
            float v = dl * dl;
            if (u < 0.0f) {
                ZVector3f kV(p1.x, h1, p1.y);
                d = (pos - kV).Length();
                h = h1;
                p = p1;
            } else if (u > v) {
                ZVector3f kV2(p2.x, h2, p2.y);
                d = (pos - kV2).Length();
                p = p2;
                h = h2;
            } else {
                float fRatio = u / v;
                p = p1 + fRatio * (p2 - p1);
                h = ComponentHeight(pkComponent, kSource.m_vPos[0], kSource.m_vPos[2]);
                ZVector3f kV3(p.x, h, p.y);
                d = (pos - kV3).Length();
            }
            if (d < best) {
                best = d;
                zmath::vset(kTarget.m_vPos, p.x, h, p.y);
            }
        }
        if (inside)
            kTarget = kSource;
        kTarget.m_vPos[1] = ComponentHeight(pkComponent, kTarget.m_vPos[0], kTarget.m_vPos[2]);
    }
    kNewTarget = kTarget;
    kNewTarget.SetInside();
    return kNewTarget.Inside();
}

// 0x0016c8ec: PF4RunTime::ZData::MapOntoComponent (140 bytes)
bool PF4RunTime::ZData::MapOntoComponent(const PF4::ZLocation &kSource, PF4::ZLocation &kTarget) {
    if (!m_pComponents)
        return false;
    bool inside = MapInside(kSource, kTarget, true);
    kTarget.m_vPos[1] = ComponentHeight(&m_pComponents[kTarget.Component()], kSource.m_vPos[0], kSource.m_vPos[2]);
    return inside;
}

// 0x0016c978: PF4RunTime::ZData::AssignGraph (104 bytes)
void PF4RunTime::ZData::AssignGraph(PF4::ZLocation &kLocation) {
    int graph = m_iGraphCount - 1;
    for (int i = 1; i < m_iGraphCount; i++) {
        if (kLocation.Component() < m_pGraphs[i].m_iFirstComponent) {
            graph = i - 1;
            break;
        }
    }
    kLocation.SetGraph(graph);
}

// 0x0016c9e0: PF4RunTime::ZGraph::GetClosestComponent (984 bytes)
int PF4RunTime::ZGraph::GetClosestComponent(ZData *data, const float *vpos, float &distance, float *vpoint) const {
    ZVector3f pos;
    ZVector3f point(vpoint[0] = vpos[0], vpoint[1] = vpos[1], vpoint[2] = vpos[2]);
    pos.x = vpos[0];
    pos.y = vpos[1];
    pos.z = vpos[2];
    int iComp;
    int c;
    float d;
    float h;
    int iBestComp;
    iComp = GetComponent(data, pos.x, pos.z);
    if (iComp != -1) {
        point.y = data->ComponentHeight(&data->m_pComponents[iComp], pos.x, pos.z);
        distance = (point - pos).Length();
        return iComp;
    }
    distance = std::numeric_limits<float>::max();
    iBestComp = -1;
    for (c = 0; c < m_iComponents; c++) {
        ZComponent *pkComponent = data->m_pComponents + m_iFirstComponent + c;
        for (int i = 0; i < pkComponent->m_Corners; i++) {
            if (data->m_pCorners[pkComponent->m_FirstCorner + i].m_iComponent >= 0)
                continue;
            int next = i + 1;
            if (next >= pkComponent->m_Corners)
                next = 0;
            int v0 = data->m_pCorners[pkComponent->m_FirstCorner + i].m_iVertex;
            int v1 = data->m_pCorners[pkComponent->m_FirstCorner + next].m_iVertex;
            ZVector2f p1 = data->m_pVertices[v0].m_kPos;
            ZVector2f p2 = data->m_pVertices[v1].m_kPos;
            float h1 = data->m_pVertices[v0].m_fHeight;
            float h2 = data->m_pVertices[v1].m_fHeight;
            ZVector2f dl = p2 - p1;
            ZVector2f dp = ZVector2f(pos) - p1;
            float u = dp * dl;
            float v = dl * dl;
            ZVector2f p;
            if (u < 0.0f) {
                V3 tmp = { dp.x, pos.y - h1, dp.y };
                h = h1;
                d = vlen(tmp);
                p = p1;
            } else if (u > v) {
                V3 tmp = { pos.x - p2.x, pos.y - h2, pos.z - p2.y };
                h = h2;
                d = vlen(tmp);
                p = p2;
            } else {
                float s = u / v;
                p = p1 + s * (p2 - p1);
                h = h1 + s * (h2 - h1);
                V3 tmp = { pos.x - p.x, pos.y - h, pos.z - p.y };
                d = vlen(tmp);
            }
            if (d < distance) {
                iBestComp = m_iFirstComponent + c;
                distance = d;
                point.x = p.x;
                point.y = h;
                point.z = p.y;
            }
        }
    }
    zmath::vset(vpoint, point.x, point.y, point.z);
    return iBestComp;
}

// 0x0016cdb8: PF4RunTime::ZGraph::GetComponent (104 bytes)
int PF4RunTime::ZGraph::GetComponent(ZData *data, float x, float y) const {
    if (m_iSplitTree == -1)
        return -1;
    int treeIndex = m_iSplitTree;
    for (;;) {
        int side = data->m_pSplitTrees[treeIndex].eqn[0] * x + data->m_pSplitTrees[treeIndex].eqn[1] * y >= data->m_pSplitTrees[treeIndex].eqn[2];
        int component = data->m_pSplitTrees[treeIndex].m_iSide[side];
        if (component < 0)
            return -2 - component;
        treeIndex = component;
    }
}

// 0x0016ce20: PF4RunTime::ZStaticObstacle::Intersect (672 bytes)
float PF4RunTime::ZStaticObstacle::Intersect(ZData *pData, ZVector2f kPos, ZVector2f kDir, float, float best,
    V3 *hitLine) {
    int v1;
    int v2;
    for (v1 = 0; v1 < m_Vertices; v1++) {
        v2 = (v1 + 1) % m_Vertices;
        int s1 = LinePointSide(kPos, kPos + kDir, pData->m_pVertices[m_FirstVertex + v1].m_kPos, 0.0f);
        int s2 = LinePointSide(kPos, kPos + kDir, pData->m_pVertices[m_FirstVertex + v2].m_kPos, 0.0f);
        if (s1 <= 0 && s2 > 0)
            break;
    }
    if (v1 >= m_Vertices)
        return best;
    ZVector2f s1 = pData->m_pVertices[m_FirstVertex + v1].m_kPos;
    ZVector2f s2 = pData->m_pVertices[m_FirstVertex + v2].m_kPos;
    ZVector2f ds = s2 - s1;
    ZVector2f sn(ds.y, -ds.x);
    float dist = -((kPos - s1) * sn) / (kDir * sn);
    if (dist > 0.0f && dist < best) {
        best = dist;
        hitLine[0][0] = s1.x;
        hitLine[0][1] = 0.0f;
        hitLine[0][2] = s1.y;
        hitLine[1][0] = s2.x;
        hitLine[1][1] = 0.0f;
        hitLine[1][2] = s2.y;
    }
    return best;
}

// 0x0016d0c0: PF4::ZDynamicObstacle::ZDynamicObstacle (44 bytes)
PF4::ZDynamicObstacle::ZDynamicObstacle() : m_HullSize(0), m_Type(0), m_Radius(0), m_iLinks(0) {}

// 0x0016d0ec: PF4::ZDynamicObstacle::ZDynamicObstacle (80 bytes)
PF4::ZDynamicObstacle::ZDynamicObstacle(const float (&vBoxSize)[3], int iObstacleType)
    : m_Type(iObstacleType), m_iLinks(0) {
    float vBox[2];
    vBox[0] = vBoxSize[0];
    vBox[1] = vBoxSize[2];
    CreateHullFromBox(vBox);
}

// 0x0016d13c: PF4::ZDynamicObstacle::CreateHullFromBox (136 bytes)
void PF4::ZDynamicObstacle::CreateHullFromBox(const float (&vBoxSize)[2]) {
    m_HullSize = 4;
    m_ConvexHull[0][0] = vBoxSize[1];
    m_ConvexHull[0][1] = vBoxSize[0];
    m_ConvexHull[1][0] = -vBoxSize[1];
    m_ConvexHull[1][1] = vBoxSize[0];
    m_ConvexHull[2][0] = -vBoxSize[1];
    m_ConvexHull[2][1] = -vBoxSize[0];
    m_ConvexHull[3][0] = vBoxSize[1];
    m_ConvexHull[3][1] = -vBoxSize[0];
    m_Radius = ZSqrt(vBoxSize[0] * vBoxSize[0] + vBoxSize[1] * vBoxSize[1]) * 1.5f;
}

// 0x0016d1c4: PF4::ZDynamicObstacle::IsInside (220 bytes)
bool PF4::ZDynamicObstacle::IsInside(float *kPos0) {
    V2 kPos1;
    V2 kPos1t;
    kPos1t[0] = kPos0[0] - m_Location.m_vPos[0];
    kPos1t[1] = kPos0[1] - m_Location.m_vPos[2];
    kPos1[0] = kPos1t[0] * m_Dir[0] + kPos1t[1] * m_Dir[1];
    kPos1[1] = kPos1t[0] * -m_Dir[1] + kPos1t[1] * m_Dir[0];
    int v1;
    for (v1 = 0; v1 < m_HullSize; v1++) {
        int v2 = v1 + 1;
        if (v2 >= m_HullSize)
            v2 = 0;
        int s1 = LinePointSide(m_ConvexHull[v1], m_ConvexHull[v2], kPos1, 0.0f);
        if (s1 > 0)
            break;
    }
    return v1 == m_HullSize;
}

// 0x0016d2a0: PF4::ZDynamicObstacle::ClosestPoint (632 bytes)
float PF4::ZDynamicObstacle::ClosestPoint(const float *vPos, float *closestPoint) {
    if (m_HullSize == 0)
        return -1.0f;
    V2 kPos1;
    V2 kPos1t;
    kPos1t[0] = vPos[0] - m_Location.m_vPos[0];
    kPos1t[1] = vPos[1] - m_Location.m_vPos[2];
    kPos1[0] = kPos1t[0] * m_Dir[0] + kPos1t[1] * m_Dir[1];
    kPos1[1] = kPos1t[0] * -m_Dir[1] + kPos1t[1] * m_Dir[0];
    float best = 1000000.0f;
    for (int v1 = 0; v1 < m_HullSize; ++v1) {
        int v2 = v1 + 1;
        if (v2 >= m_HullSize)
            v2 = 0;
        float d = v2dist(m_ConvexHull[v1], kPos1);
        if (d < best) {
            best = d;
            v2copy(closestPoint, m_ConvexHull[v1]);
        }
        V2 dp;
        V2 ds;
        V2 n;
        v2sub(dp, m_ConvexHull[v2], m_ConvexHull[v1]);
        v2sub(ds, kPos1, m_ConvexHull[v1]);
        n[0] = -dp[1];
        n[1] = dp[0];
        float s = v2dot(ds, dp);
        float t = v2dot(n, n);
        if (s > 0.0f && s < t) {
            V2 cp;
            v2scalar(cp, n, -v2dot(ds, n) / t);
            d = v2len(cp);
            if (d < best) {
                best = d;
                v2add(closestPoint, kPos1, cp);
            }
        }
    }
    if (best < 1000000.0f) {
        v2copy(kPos1t, closestPoint);
        closestPoint[0] = m_Location.m_vPos[0] + kPos1t[0] * m_Dir[0] - kPos1t[1] * m_Dir[1];
        closestPoint[1] = m_Location.m_vPos[2] + kPos1t[0] * m_Dir[1] + kPos1t[1] * m_Dir[0];
    }
    return best;
}

// 0x0016d518: PF4::ZDynamicObstacle::FindShortestRouteToTarget (940 bytes)
void PF4::ZDynamicObstacle::FindShortestRouteToTarget(float *currentPos, float *endPoint, int iHitVertexLeft,
    int iHitVertexRight, float *bestPoint) {
    V2 kPos1t;
    V2 endP;
    kPos1t[0] = endPoint[0] - m_Location.m_vPos[0];
    kPos1t[1] = endPoint[1] - m_Location.m_vPos[2];
    endP[0] = kPos1t[0] * m_Dir[0] + kPos1t[1] * m_Dir[1];
    endP[1] = kPos1t[0] * -m_Dir[1] + kPos1t[1] * m_Dir[0];
    int v1;
    int v2 = iHitVertexLeft;
    int s1;
    V2 delta;
    delta[0] = m_Location.m_vPos[0] + m_ConvexHull[v2][0] * m_Dir[0] + m_ConvexHull[v2][1] * -m_Dir[1] - currentPos[0];
    delta[1] = m_Location.m_vPos[2] + m_ConvexHull[v2][0] * m_Dir[1] + m_ConvexHull[v2][1] * m_Dir[0] - currentPos[1];
    float LengthLeft = ZSqrt(delta[0] * delta[0] + delta[1] * delta[1]);
    float segmentLength;
    do {
        v1 = v2;
        v2 = (v1 - 1) % m_HullSize;
        if (v2 < 0)
            v2 = m_HullSize - 1;
        s1 = LinePointSide(m_ConvexHull[v1], m_ConvexHull[v2], endP, 0.0f);
        delta[0] = m_ConvexHull[v1][0] - m_ConvexHull[v2][0];
        delta[1] = m_ConvexHull[v1][1] - m_ConvexHull[v2][1];
        segmentLength = ZSqrt(delta[0] * delta[0] + delta[1] * delta[1]);
        LengthLeft += segmentLength;
    } while (s1 >= 0 && v2 != iHitVertexLeft);
    LengthLeft -= segmentLength;
    delta[0] = m_ConvexHull[v1][0] - endP[0];
    delta[1] = m_ConvexHull[v1][1] - endP[1];
    segmentLength = ZSqrt(delta[0] * delta[0] + delta[1] * delta[1]);
    LengthLeft += segmentLength;

    v2 = iHitVertexRight;
    delta[0] = m_Location.m_vPos[0] + m_ConvexHull[v2][0] * m_Dir[0] + m_ConvexHull[v2][1] * -m_Dir[1] - currentPos[0];
    delta[1] = m_Location.m_vPos[2] + m_ConvexHull[v2][0] * m_Dir[1] + m_ConvexHull[v2][1] * m_Dir[0] - currentPos[1];
    float LengthRight = ZSqrt(delta[0] * delta[0] + delta[1] * delta[1]);
    do {
        v1 = v2;
        v2 = (v1 + 1) % m_HullSize;
        s1 = LinePointSide(m_ConvexHull[v1], m_ConvexHull[v2], endP, 0.0f);
        V2 delta;
        delta[0] = m_ConvexHull[v1][0] - m_ConvexHull[v2][0];
        delta[1] = m_ConvexHull[v1][1] - m_ConvexHull[v2][1];
        segmentLength = ZSqrt(delta[0] * delta[0] + delta[1] * delta[1]);
        LengthRight += segmentLength;
    } while (s1 <= 0 && v2 != iHitVertexRight);
    LengthRight -= segmentLength;
    delta[0] = m_ConvexHull[v1][0] - endP[0];
    delta[1] = m_ConvexHull[v1][1] - endP[1];
    segmentLength = ZSqrt(delta[0] * delta[0] + delta[1] * delta[1]);
    LengthRight += segmentLength;

    int BestVertexID = LengthRight < LengthLeft ? iHitVertexRight : iHitVertexLeft;
    bestPoint[0] = m_Location.m_vPos[0] + m_ConvexHull[BestVertexID][0] * m_Dir[0] + m_ConvexHull[BestVertexID][1] * -m_Dir[1];
    bestPoint[1] = m_Location.m_vPos[2] + m_ConvexHull[BestVertexID][0] * m_Dir[1] + m_ConvexHull[BestVertexID][1] * m_Dir[0];
    float dx = bestPoint[0] - m_Location.m_vPos[0];
    float dy = bestPoint[1] - m_Location.m_vPos[2];
    float f = dx * dx + dy * dy;
    if (f > 0.0f) {
        f = 20.0f / ZSqrt(f);
        bestPoint[0] += dx * f;
        bestPoint[1] += dy * f;
    }
}

// 0x0016d8c4: PF4::ZDynamicObstacle::Intersect (1252 bytes)
float PF4::ZDynamicObstacle::Intersect(float *kPos0, const float *kEndPoint, float maxdistance, float best, V2 *hitLine,
    int &leftid, int &rightid) {
    V2 kDir0;
    int v1;
    int v2;
    V2 kPos1;
    V2 kPos1t;
    V2 kPos2;
    V2 kDir1;
    V2 kDirHat;
    float left;
    float right;
    leftid = -1;
    rightid = -1;
    left = -std::numeric_limits<float>::max();
    right = std::numeric_limits<float>::max();
    kDir0[0] = kEndPoint[0] - kPos0[0];
    kDir0[1] = kEndPoint[1] - kPos0[1];
    if (kDir0[0] == 0.0f && kDir0[1] == 0.0f)
        return -1.0f;
    ZVector2f a = ZVector2f(kDir0[0], kDir0[1]).Normalize();
    kDir0[0] = a.x;
    kDir0[1] = a.y;
    kPos1t[0] = kPos0[0] - m_Location.m_vPos[0];
    kPos1t[1] = kPos0[1] - m_Location.m_vPos[2];
    kPos1[0] = kPos1t[0] * m_Dir[0] + kPos1t[1] * m_Dir[1];
    kPos1[1] = kPos1t[0] * -m_Dir[1] + kPos1t[1] * m_Dir[0];
    kDir1[0] = kDir0[0] * m_Dir[0] + kDir0[1] * m_Dir[1];
    kDir1[1] = kDir0[0] * -m_Dir[1] + kDir0[1] * m_Dir[0];
    kPos2[0] = kPos1[0] + kDir1[0];
    kPos2[1] = kPos1[1] + kDir1[1];
    kDirHat[0] = -kDir1[1];
    kDirHat[1] = kDir1[0];
    for (v1 = 0; v1 < m_HullSize; v1++) {
        v2 = (v1 + 1) % m_HullSize;
        int s1 = LinePointSide(kPos1, kPos2, m_ConvexHull[v1], 0.0f);
        int s2 = LinePointSide(kPos1, kPos2, m_ConvexHull[v2], 0.0f);
        if (s1 <= 0 && s2 > 0)
            break;
    }
    if (v1 >= m_HullSize)
        return best;
    V2 ds = { m_ConvexHull[v2][0] - m_ConvexHull[v1][0], m_ConvexHull[v2][1] - m_ConvexHull[v1][1] };
    V2 sn = { ds[1], -ds[0] };
    V2 g = { kPos1[0] - m_ConvexHull[v1][0], kPos1[1] - m_ConvexHull[v1][1] };
    float dist = -(g[0] * sn[0] + g[1] * sn[1]) / (kDir1[0] * sn[0] + kDir1[1] * sn[1]);
    if (dist > 0.0f && dist < best) {
        int leftq = 0;
        int rightq = 3;
        for (int i = 0; i < m_HullSize; i++) {
            float x = kDir1[0] * (m_ConvexHull[i][0] - kPos1[0]) + kDir1[1] * (m_ConvexHull[i][1] - kPos1[1]);
            float y = kDirHat[0] * (m_ConvexHull[i][0] - kPos1[0]) + kDirHat[1] * (m_ConvexHull[i][1] - kPos1[1]);
            float f = 0.0f;
            int q = 0;
            if (x > 0.0f) {
                if (y > 0.0f) {
                    q = 2;
                    f = y / x;
                } else {
                    f = y / x;
                    q = 1;
                }
            } else if (y > 0.0f) {
                q = 3;
                if (x == 0.0f)
                    f = -std::numeric_limits<float>::max();
                else
                    f = y / x;
            } else {
                if (x == 0.0f)
                    f = std::numeric_limits<float>::max();
                else
                    f = y / x;
            }
            if ((left < f && q == leftq) || leftq < q) {
                left = f;
                leftq = q;
                leftid = i;
            }
            if ((f < right && q == rightq) || q < rightq) {
                right = f;
                rightq = q;
                rightid = i;
            }
        }
        best = dist;
        hitLine[1][0] = m_Location.m_vPos[0] + m_ConvexHull[leftid][0] * m_Dir[0] + m_ConvexHull[leftid][1] * -m_Dir[1];
        hitLine[1][1] = m_Location.m_vPos[2] + m_ConvexHull[leftid][0] * m_Dir[1] + m_ConvexHull[leftid][1] * m_Dir[0];
        hitLine[0][0] = m_Location.m_vPos[0] + m_ConvexHull[rightid][0] * m_Dir[0] + m_ConvexHull[rightid][1] * -m_Dir[1];
        hitLine[0][1] = m_Location.m_vPos[2] + m_ConvexHull[rightid][0] * m_Dir[1] + m_ConvexHull[rightid][1] * m_Dir[0];
    }
    return best;
}

// 0x0016dda8: PF4RunTime::ZBlockAlocator::Init (64 bytes)
void PF4RunTime::ZBlockAlocator::Init(short *stk, PF4::ZDataRef *refs) {
    m_Data = refs;
    m_Stack = stk;
    m_Count = m_MaxBlocks;
    for (int i = 0; i < m_MaxBlocks; i++)
        stk[i] = i;
}

// 0x0016dde8: PF4RunTime::ZBlockAlocator::Alloc (68 bytes)
PF4::ZDataRef *PF4RunTime::ZBlockAlocator::Alloc() {
    if (m_Count <= 0)
        return 0;
    m_Count--;
    return m_Data + m_Stack[m_Count] * m_BlockSize;
}

// 0x0016de2c: PF4RunTime::ZBlockAlocator::BelongsTo (52 bytes)
bool PF4RunTime::ZBlockAlocator::BelongsTo(PF4::ZDataRef *data) {
    return data >= m_Data && data < m_Data + m_BlockSize * m_MaxBlocks;
}

// 0x0016de60: PF4RunTime::ZBlockAlocator::Free (76 bytes)
void PF4RunTime::ZBlockAlocator::Free(PF4::ZDataRef *data) {
    int block = (data - m_Data) / m_BlockSize;
    m_Stack[m_Count] = block;
    m_Count++;
}

// 0x0016deac: PF4RunTime::ZData::ZData (524 bytes)
PF4RunTime::ZData::ZData() {
    m_pGraphs = 0;
    m_pNodes = 0;
    m_pVertices = 0;
    m_pLinks = 0;
    m_pComponents = 0;
    m_pSplitTrees = 0;
    m_pHeightTrees = 0;
    m_pPlaneEquations = 0;
    m_pExitDists = 0;
    m_pCorners = 0;
    m_pSubNodes = 0;
    m_pStaticObstacleIds = 0;
    m_pStaticObstacles = 0;
    m_iSplitTreeCount = 0;
    m_iHeightTreeCount = 0;
    m_iPlaneEquationCount = 0;
    m_iComponentCount = 0;
    m_iGraphCount = 0;
    m_iNodeCount = 0;
    m_iVertexCount = 0;
    m_iLinkCount = 0;
    m_iExitDistCount = 0;
    m_iCornerCount = 0;
    m_iSubNodeCount = 0;
    m_iStaticObstacleIdCount = 0;
    m_iStaticObstacleCount = 0;
    m_iMetaId = 0;
    m_pComponentVisited = 0;
    m_iComponentVisitedSize = 0;
    m_pNodeData = 0;
    m_pDynamicObstacles = 0;
    m_ObstacleCount = 0;
    int aPathBlocks[PATH_BLOCK_ALLOCATOR_COUNT] = { 20, 20, 10 };
    int aRefsPerBlock[PATH_BLOCK_ALLOCATOR_COUNT] = { 10, 30, 200 };
    int iStackEntries = 0;
    int iRefEntries = 0;
    int i;
    for (i = 0; i < PATH_BLOCK_ALLOCATOR_COUNT; i++) {
        m_Allocator[i].m_MaxBlocks = aPathBlocks[i];
        m_Allocator[i].m_BlockSize = aRefsPerBlock[i];
        iStackEntries += m_Allocator[i].m_MaxBlocks;
        iRefEntries += m_Allocator[i].m_MaxBlocks * m_Allocator[i].m_BlockSize;
    }
    m_BlockStack = new short[iStackEntries];
    m_DataRefs = new PF4::ZDataRef[iRefEntries];
    iStackEntries = 0;
    iRefEntries = 0;
    for (i = 0; i < PATH_BLOCK_ALLOCATOR_COUNT; i++) {
        m_Allocator[i].Init(m_BlockStack + iStackEntries, m_DataRefs + iRefEntries);
        iStackEntries += m_Allocator[i].m_MaxBlocks;
        iRefEntries += m_Allocator[i].m_MaxBlocks * m_Allocator[i].m_BlockSize;
    }
}

// 0x0016e0b8: PF4RunTime::ZData::~ZData (152 bytes)
PF4RunTime::ZData::~ZData() {
    delete[] m_pDynamicObstacles;
    delete[] m_pComponentVisited;
    delete[] m_pNodeData;
    delete[] m_BlockStack;
    delete[] m_DataRefs;
#if !defined(OPENBLOOD_TARGET_PS2)
    delete[] m_pComponents;
#endif
}

#if !defined(OPENBLOOD_TARGET_PS2)
static PF4RunTime::ZComponent *WidenComponents(const PF4RunTime::SComponentFileRecord *pRecords, int iCount) {
    if (!pRecords) {
        return 0;
    }
    PF4RunTime::ZComponent *pComponents = new PF4RunTime::ZComponent[iCount];
    for (int i = 0; i != iCount; i++) {
        const PF4RunTime::SComponentFileRecord *pRecord = &pRecords[i];
        PF4RunTime::ZComponent *pComponent = &pComponents[i];
        pComponent->m_Corners = pRecord->m_Corners;
        pComponent->m_SubNodes = pRecord->m_SubNodes;
        pComponent->m_ObstacleIds = pRecord->m_ObstacleIds;
        pComponent->PADDING = pRecord->PADDING;
        pComponent->m_MetaNodes = 0;
        pComponent->m_Graph = pRecord->m_Graph;
        pComponent->m_FirstCorner = pRecord->m_FirstCorner;
        pComponent->m_FirstSubNode = pRecord->m_FirstSubNode;
        pComponent->m_FirstObstacleId = pRecord->m_FirstObstacleId;
        pComponent->m_FirstHeightTree = pRecord->m_FirstHeightTree;
    }
    return pComponents;
}
#endif

enum {
    COMPONENT_VISITED_WORD_BITS = sizeof(uint32) * 8,
    COMPONENT_VISITED_WORD_MASK = COMPONENT_VISITED_WORD_BITS - 1,
    COMPONENT_VISITED_WORD_SHIFT = 5
};

struct SPathDataBlockHeader {
    ZIndex iSplitTreeCount;
    ZIndex iHeightTreeCount;
    ZIndex iPlaneEquationCount;
    ZIndex iComponentCount;
    ZIndex iGraphCount;
    ZIndex iNodeCount;
    ZIndex iVertexCount;
    ZIndex iLinkCount;
    ZUIndex iExitDistCount;
    ZIndex iCornerCount;
    ZIndex iSubNodeCount;
    ZIndex iStaticObstacleIdCount;
    ZIndex iStaticObstacleCount;
    ZIndex iReserved;
};

typedef char check_path_data_block_header_size[sizeof(SPathDataBlockHeader) == 0x1c ? 1 : -1];

// 0x0016e1ec: PF4RunTime::ZData::LoadDataBlock (500 bytes)
void *PF4RunTime::ZData::LoadDataBlock(void *data) {
    SPathDataBlockHeader *pHeader = static_cast<SPathDataBlockHeader *>(data);
    m_iSplitTreeCount = pHeader->iSplitTreeCount;
    m_iHeightTreeCount = pHeader->iHeightTreeCount;
    m_iPlaneEquationCount = pHeader->iPlaneEquationCount;
    m_iComponentCount = pHeader->iComponentCount;
    m_iGraphCount = pHeader->iGraphCount;
    m_iNodeCount = pHeader->iNodeCount;
    m_iVertexCount = pHeader->iVertexCount;
    m_iLinkCount = pHeader->iLinkCount;
    m_iExitDistCount = pHeader->iExitDistCount;
    m_iCornerCount = pHeader->iCornerCount;
    m_iSubNodeCount = pHeader->iSubNodeCount;
    m_iStaticObstacleIdCount = pHeader->iStaticObstacleIdCount;
    m_iStaticObstacleCount = pHeader->iStaticObstacleCount;
    ZIndex iReserved;
    data = &pHeader->iReserved;
    GetIndex(data, iReserved);
    m_pSplitTrees = static_cast<ZSplitTree *>(GetArray(data, m_iSplitTreeCount * sizeof(ZSplitTree)));
    m_pHeightTrees = static_cast<ZSplitTree *>(GetArray(data, m_iHeightTreeCount * sizeof(ZSplitTree)));
    m_pPlaneEquations = static_cast<ZPlaneEquation *>(GetArray(data, m_iPlaneEquationCount * sizeof(ZPlaneEquation)));
#if defined(OPENBLOOD_TARGET_PS2)
    m_pComponents = static_cast<ZComponent *>(GetArray(data, m_iComponentCount * sizeof(ZComponent)));
#else
    m_pComponents = WidenComponents(static_cast<const SComponentFileRecord *>(GetArray(data, m_iComponentCount * sizeof(SComponentFileRecord))), m_iComponentCount);
#endif
    m_pGraphs = static_cast<ZGraph *>(GetArray(data, m_iGraphCount * sizeof(ZGraph)));
    m_pNodes = static_cast<ZNode *>(GetArray(data, m_iNodeCount * sizeof(ZNode)));
    m_pVertices = static_cast<ZVertex *>(GetArray(data, m_iVertexCount * sizeof(ZVertex)));
    m_pLinks = static_cast<ZLink *>(GetArray(data, m_iLinkCount * sizeof(ZLink)));
    m_pExitDists = static_cast<ZIndex *>(GetArray(data, m_iExitDistCount * sizeof(ZIndex)));
    m_pCorners = static_cast<ZCorner *>(GetArray(data, m_iCornerCount * sizeof(ZCorner)));
    m_pSubNodes = static_cast<ZSubNode *>(GetArray(data, m_iSubNodeCount * sizeof(ZSubNode)));
    m_pStaticObstacleIds = static_cast<ZIndex *>(GetArray(data, m_iStaticObstacleIdCount * sizeof(ZIndex)));
    m_pStaticObstacles =
        static_cast<ZStaticObstacle *>(GetArray(data, m_iStaticObstacleCount * sizeof(ZStaticObstacle)));
    if (m_iNodeCount) {
        m_pNodeData = new ZNodeData[m_iNodeCount];
        m_kOpenList.SetNodeData(m_pNodeData, m_iNodeCount);
    }
    if (m_iComponentCount) {
        m_ObstacleCount = 0;
        m_pDynamicObstacles = new PF4::ZLink *[m_iComponentCount];
        memset(m_pDynamicObstacles, 0, m_iComponentCount * sizeof(PF4::ZLink *));
        m_iComponentVisitedSize = (m_iComponentCount + COMPONENT_VISITED_WORD_MASK) / COMPONENT_VISITED_WORD_BITS;
        m_pComponentVisited = new unsigned int[m_iComponentVisitedSize];
    }
    return data;
}

// 0x0016e3e0: PF4RunTime::ZData::GetClosestGraphAndComponent (864 bytes)
bool PF4RunTime::ZData::GetClosestGraphAndComponent(const float *pos, float *newpos, ZIndex &iGraph, ZIndex &iComponent, bool onlyInside) {
    int g;
    int c;
    iGraph = -1;
    iComponent = -1;
    int iBestGraph = -1;
    int iBestComponent = -1;
    newpos[0] = pos[0];
    newpos[1] = pos[1];
    newpos[2] = pos[2];
    float fBestDistance = 100000.0f;
    V3 kBestPos;
    for (g = 0; g < m_iGraphCount; g++) {
        if (!m_pGraphs[g].m_BBox.InsideXZ(pos[0], pos[2]))
            continue;
        c = m_pGraphs[g].GetComponent(this, pos[0], pos[2]);
        if (c == -1)
            continue;
        float y = ComponentHeight(&m_pComponents[c], pos[0], pos[2]);
        float distance = ZAbs(pos[1] - y);
        if (distance < fBestDistance) {
            fBestDistance = distance;
            iBestComponent = c;
            iBestGraph = g;
            kBestPos[0] = pos[0];
            kBestPos[1] = y;
            kBestPos[2] = pos[2];
        }
    }
    if (fBestDistance < 200.0f) {
        iGraph = iBestGraph;
        iComponent = iBestComponent;
        return true;
    }
    if (!onlyInside) {
        for (g = 0; g < m_iGraphCount; g++) {
            if (!m_pGraphs[g].m_BBox.Inside(pos, 400.0f))
                continue;
            float dist;
            V3 npos;
            c = m_pGraphs[g].GetClosestComponent(this, pos, dist, npos);
            if (c != -1 && (iBestGraph == -1 || dist < fBestDistance)) {
                iBestComponent = c;
                fBestDistance = dist;
                iBestGraph = g;
                v3copy(kBestPos, npos);
            }
        }
        if (iBestGraph != -1 && fBestDistance < 500.0f) {
            iGraph = iBestGraph;
            newpos[0] = kBestPos[0];
            iComponent = iBestComponent;
            newpos[1] = kBestPos[1];
            newpos[2] = kBestPos[2];
        }
    }
    return false;
}

// 0x0016e740: PF4RunTime::ZData::GetGraphAndComponent (324 bytes)
bool PF4RunTime::ZData::GetGraphAndComponent(const float *pos, ZIndex &iGraph, ZIndex &iComponent) {
    iGraph = -1;
    iComponent = -1;
    for (int graph = 0; graph < m_iGraphCount; graph++) {
        if (!m_pGraphs[graph].m_BBox.Inside(pos))
            continue;
        int component = m_pGraphs[graph].GetComponent(this, pos[0], pos[2]);
        if (component != -1) {
            iComponent = component;
            iGraph = graph;
            break;
        }
    }
    return iGraph != -1;
}

// 0x0016e884: PF4RunTime::ZData::AddObstacle (324 bytes)
void PF4RunTime::ZData::AddObstacle(PF4::ZDynamicObstacle *pObstacle, const PF4::ZLocation &kLocation) {
    PF4::ZLocation &obstacleLocation = pObstacle->m_Location;
    if (obstacleLocation.Component() != -1 || kLocation.Component() == -1 || pObstacle->m_iLinks)
        return;
    PF4::ZLocation kLoc;
    MapOntoComponent(kLocation, kLoc);
    obstacleLocation = kLoc;
    int comps[16];
    int res = FindComponents(kLoc, comps, 16, pObstacle->m_Radius);
    for (int c = 0; c < res; c++) {
        pObstacle->m_Component[pObstacle->m_iLinks] = comps[c];
        PF4::ZLink *link = &pObstacle->m_Linking[pObstacle->m_iLinks];
        link->m_This = pObstacle;
        link->m_Next = m_pDynamicObstacles[comps[c]];
        link->m_Prev = 0;
        if (link->m_Next)
            link->m_Next->m_Prev = link;
        m_pDynamicObstacles[comps[c]] = link;
        pObstacle->m_iLinks++;
    }
    m_ObstacleCount++;
}

// 0x0016e9c8: PF4RunTime::ZData::AddObstacle (108 bytes)
void PF4RunTime::ZData::AddObstacle(PF4::ZDynamicObstacle *pObstacle, const float (&vPos)[3]) {
    PF4::ZLocation kLocation;
    MapLocation(vPos, kLocation);
    AddObstacle(pObstacle, kLocation);
}

// 0x0016ea34: PF4RunTime::ZData::RemoveObstacle (184 bytes)
void PF4RunTime::ZData::RemoveObstacle(PF4::ZDynamicObstacle *pObstacle) {
    if (pObstacle->m_Location.Component() == -1)
        return;
    int iLinks = pObstacle->m_iLinks;
    for (int i = 0; i < iLinks; i++) {
        PF4::ZLink *link = &pObstacle->m_Linking[i];
        int iComp = pObstacle->m_Component[i];
        if (link->m_Next)
            link->m_Next->m_Prev = link->m_Prev;
        if (link->m_Prev)
            link->m_Prev->m_Next = link->m_Next;
        if (m_pDynamicObstacles[iComp] == link)
            m_pDynamicObstacles[iComp] = link->m_Next;
    }
    pObstacle->m_iLinks = 0;
    pObstacle->m_Location.Reset();
    m_ObstacleCount--;
}

// 0x0016eaec: PF4RunTime::ZData::MoveObstacle (92 bytes)
void PF4RunTime::ZData::MoveObstacle(PF4::ZDynamicObstacle *pObstacle, const PF4::ZLocation &kPos) {
    RemoveObstacle(pObstacle);
    AddObstacle(pObstacle, kPos);
}

// 0x0016eb48: PF4RunTime::ZData::MoveObstacle (108 bytes)
void PF4RunTime::ZData::MoveObstacle(PF4::ZDynamicObstacle *pObstacle, const float (&vPos)[3]) {
    PF4::ZLocation kLocation;
    MapLocation(vPos, kLocation);
    MoveObstacle(pObstacle, kLocation);
}

// 0x0016ebb4: PF4RunTime::ZData::FindObstacles (204 bytes)
int PF4RunTime::ZData::FindObstacles(const PF4::ZLocation &kLocation, PF4::ZDynamicObstacle **obstacles, int max) {
    if (kLocation.Component() == -1)
        return 0;
    PF4::ZLink *pDynamic = m_pDynamicObstacles ? m_pDynamicObstacles[kLocation.Component()] : 0;
    int hits = 0;
    V2 p = { kLocation.Position()[0], kLocation.Position()[2] };
    while (pDynamic) {
        if (hits >= max)
            break;
        PF4::ZDynamicObstacle *pObstacle = pDynamic->m_This;
        if (pObstacle->IsInside(p)) {
            obstacles[hits++] = pObstacle;
        }
        pDynamic = pDynamic->m_Next;
    }
    return hits;
}

// 0x0016ec80: PF4RunTime::ZData::FindWalls (1376 bytes)
int PF4RunTime::ZData::FindWalls(const PF4::ZLocation &kSource, float fMaxDistance, float *wall) {
    int count = 0;
    if (kSource.Component() == -1)
        return 0;
    float rsqr = fMaxDistance * fMaxDistance;
    memset(m_pComponentVisited, 0, m_iComponentVisitedSize * sizeof(unsigned int));
    wall[2] = fMaxDistance;
    int aStack[100];
    int *aStackPtr = aStack;
    *aStackPtr++ = kSource.Component();
    while (aStackPtr != aStack) {
        int iComp = *--aStackPtr;
        m_pComponentVisited[iComp >> COMPONENT_VISITED_WORD_SHIFT] |= 1 << (iComp & COMPONENT_VISITED_WORD_MASK);
        PF4::ZLink *pDynamic = m_pDynamicObstacles[iComp];
        while (pDynamic) {
            PF4::ZDynamicObstacle *pObstacle = pDynamic->m_This;
            V2 p;
            p[0] = kSource.m_vPos[0];
            p[1] = kSource.m_vPos[2];
            V2 cp;
            float d = pObstacle->ClosestPoint(p, cp);
            if (d < wall[2]) {
                wall[0] = cp[0];
                wall[1] = cp[1];
                wall[2] = d;
                count++;
            }
            pDynamic = pDynamic->m_Next;
        }
        for (int c = 0; c < m_pComponents[iComp].m_Corners; c++) {
            int iCorner = m_pComponents[iComp].m_FirstCorner + c;
            int iNeighbour = m_pCorners[iCorner].m_iComponent;
            if (iNeighbour != -1) {
                if (iNeighbour < 0)
                    iNeighbour = -2 - iNeighbour;
                if (m_pComponentVisited[iNeighbour >> COMPONENT_VISITED_WORD_SHIFT] & (1 << (iNeighbour & COMPONENT_VISITED_WORD_MASK)))
                    continue;
            }
            int v1 = m_pCorners[iCorner].m_iVertex;
            int v2 = m_pCorners[m_pComponents[iComp].m_FirstCorner + (c + 1) % m_pComponents[iComp].m_Corners].m_iVertex;
            ZVector3f p1(m_pVertices[v1].m_kPos[0], m_pVertices[v1].m_fHeight, m_pVertices[v1].m_kPos[1]);
            ZVector3f p2(m_pVertices[v2].m_kPos[0], m_pVertices[v2].m_fHeight, m_pVertices[v2].m_kPos[1]);
            ZVector3f dp = p2 - p1;
            ZVector3f s(kSource.m_vPos[0], kSource.m_vPos[1], kSource.m_vPos[2]);
            if (iNeighbour != -1) {
                if (rsqr < (p1 - s).LengthSquared() && rsqr < (p2 - s).LengthSquared()) {
                    float f = dp.LengthSquared();
                    if (f <= 0.0f)
                        continue;
                    float t = (dp * (s - p1)) / f;
                    if (t <= 0.0f || t >= 1.0f)
                        continue;
                    ZVector3f hp = p1 + dp * t;
                    float dist = (hp - s).LengthSquared();
                    if (rsqr < dist)
                        continue;
                }
                if (aStackPtr - aStack < 100)
                    *aStackPtr++ = iNeighbour;
            } else {
                float f = dp.LengthSquared();
                if (f <= 0.0f)
                    continue;
                float t = (dp * (s - p1)) / f;
                float dist;
                ZVector3f hp;
                if (t <= 0.0f)
                    hp = p1;
                else if (t >= 1.0f)
                    hp = p2;
                else
                    hp = p1 + dp * t;
                dist = (hp - s).LengthSquared();
                dist = ZSqrt(dist);
                if (wall[2] < dist)
                    continue;
                zmath::vset(wall, hp.x, hp.z, dist);
                count++;
            }
        }
    }
    return count;
}

// 0x0016f1e0: PF4RunTime::ZData::FindCornersInGraph (900 bytes)
void PF4RunTime::ZData::FindCornersInGraph(const int iGraph, int &iCapacity, float *pResults) {
    if (iGraph == -1)
        return;
    ZGraph *pGraph = &m_pGraphs[iGraph];
    int v0;
    int v1;
    V3 p0;
    V3 p1;
    V3 p2;
    int iGraphVertices = pGraph->m_iVertices - pGraph->m_iExits;
    v0 = iGraphVertices - 1;
    ZVertex vertex0 = m_pVertices[pGraph->m_iFirstVertex + v0];
    zmath::vset(p0, vertex0.m_kPos.x, vertex0.m_fHeight, vertex0.m_kPos.y);
    ZVertex vertex1 = m_pVertices[pGraph->m_iFirstVertex];
    zmath::vset(p1, vertex1.m_kPos.x, vertex1.m_fHeight, vertex1.m_kPos.y);
    V3 d01;
    V3 d12;
    float lengthD01;
    float lengthD12;
    vsub(d01, p1, p0);
    d01[1] = 0.0f;
    lengthD01 = vnorm(d01);
    int nResults = 0;
    if (iCapacity <= 0)
        nResults = 0;
    for (v1 = nResults; v1 < iGraphVertices; v1++) {
        if (nResults >= iCapacity)
            break;
        int v2 = (v1 + 1) % iGraphVertices;
        ZVertex vertex2 = m_pVertices[pGraph->m_iFirstVertex + v2];
        zmath::vset(p2, vertex2.m_kPos.x, vertex2.m_fHeight, vertex2.m_kPos.y);
        vsub(d12, p2, p1);
        d12[1] = 0.0f;
        lengthD12 = vnorm(d12);
        if (lengthD01 > 60.0f || lengthD12 > 60.0f) {
            float dot = ZDot(d01, d12);
            if (dot < 0.15f && dot > -0.15f) {
                V3 vc;
                vcross(vc, d01, d12);
                vsetlen(vc, 100.0f);
                if (vc[1] < 0.0f) {
                    V3 n1;
                    V3 n2;
                    vcross(n1, d01, vc);
                    vnorm(n1);
                    vcross(n2, d12, vc);
                    vnorm(n2);
                    v3copy(pResults, p1);
                    pResults += 3;
                    v3copy(pResults, n1);
                    pResults += 3;
                    v3copy(pResults, n2);
                    pResults += 3;
                    nResults++;
                }
            }
        }
        v3copy(p0, p1);
        v3copy(p1, p2);
        v3copy(d01, d12);
        lengthD01 = lengthD12;
    }
    iCapacity = nResults;
}

// 0x0016f564: PF4RunTime::ZData::FindWallIntersection (2516 bytes)
float PF4RunTime::ZData::FindWallIntersection(const PF4::ZLocation &kLoc, const float *endPoint, float fMaxDistance,
    V3 *hitLine, float *EvadePoint, bool &bHitWall,
    PF4::ZLocation *endLocation, bool bReportDoorsAsWalls,
    bool ignoreObstacles) {
    ZVector2f kPos(kLoc.m_vPos[0], kLoc.m_vPos[2]);
    ZVector2f kEndPoint(endPoint[0], endPoint[1]);
    ZVector2f kDir = kEndPoint - kPos;
    bHitWall = false;
    if (ZAbs(kDir.x) < 0.0001220703125f && ZAbs(kDir.y) < 0.0001220703125f)
        return -1.0f;
    kDir = kDir.Normalize();
    kPos -= 0.1f * kDir;
    int iComponent = kLoc.Component();
    if (iComponent == -1)
        return -1.0f;
    int maxattempts = 512;
    for (;;) {
        ZComponent *pComp = &m_pComponents[iComponent];
        int v1;
        int v2;
        if (--maxattempts == -1)
            return -1.0f;
        float best = std::numeric_limits<float>::max();
        if (!ignoreObstacles) {
            PF4::ZLink *pDynamic;
            for (int iObstacle = 0; iObstacle < pComp->m_ObstacleIds; iObstacle++) {
                best = m_pStaticObstacles[m_pStaticObstacleIds[pComp->m_FirstObstacleId + iObstacle]].Intersect(
                    this, kPos, kDir, fMaxDistance, best, hitLine);
            }
            pDynamic = m_pDynamicObstacles ? m_pDynamicObstacles[iComponent] : 0;
            while (pDynamic) {
                PF4::ZDynamicObstacle *pObstacle = pDynamic->m_This;
                V2 hitLine2[2];
                int iHitVertexLeft;
                int iHitVertexRight;
                best = pObstacle->Intersect(kPos.ptr(), endPoint, fMaxDistance, best, hitLine2, iHitVertexRight,
                    iHitVertexLeft);
                if (iHitVertexLeft != -1) {
                    V2 bestVertex;
                    pObstacle->FindShortestRouteToTarget(kPos.ptr(), kEndPoint.ptr(), iHitVertexRight,
                        iHitVertexLeft, bestVertex);
                    EvadePoint[0] = bestVertex[0];
                    EvadePoint[1] = 0.0f;
                    EvadePoint[2] = bestVertex[1];
                    hitLine[0][0] = hitLine2[0][0];
                    hitLine[0][1] = 0.0f;
                    hitLine[0][2] = hitLine2[0][1];
                    hitLine[1][0] = hitLine2[1][0];
                    hitLine[1][1] = 0.0f;
                    hitLine[1][2] = hitLine2[1][1];
                }
                pDynamic = pDynamic->m_Next;
            }
        }
        if (best < std::numeric_limits<float>::max()) {
            if (endLocation) {
                V3 endPos;
                endPos[0] = kPos.x + kDir.x * best;
                endPos[2] = kPos.y + kDir.y * best;
                endPos[1] = ComponentHeight(pComp, endPos[0], endPos[2]);
                *endLocation = PF4::ZLocation(endPos, pComp->m_Graph, iComponent, true);
            }
            return best;
        }
        for (v1 = 0; v1 < pComp->m_Corners; v1++) {
            v2 = (v1 + 1) % pComp->m_Corners;
            int s1 = LinePointSide(kPos, kPos + kDir,
                m_pVertices[m_pCorners[pComp->m_FirstCorner + v1].m_iVertex].m_kPos, 0.0f);
            int s2 = LinePointSide(kPos, kPos + kDir,
                m_pVertices[m_pCorners[pComp->m_FirstCorner + v2].m_iVertex].m_kPos, 0.0f);
            if (s1 <= 0 && s2 > 0)
                break;
        }
        if (v1 >= pComp->m_Corners)
            return -1.0f;
        ZVector2f s1 = m_pVertices[m_pCorners[pComp->m_FirstCorner + v1].m_iVertex].m_kPos;
        ZVector2f s2 = m_pVertices[m_pCorners[pComp->m_FirstCorner + v2].m_iVertex].m_kPos;
        ZVector2f ds = s2 - s1;
        ZVector2f sn(ds.y, -ds.x);
        if (kDir * sn == 0.0f)
            return -1.0f;
        float dist = -((kPos - s1) * sn) / (kDir * sn);
        if (dist < 0.0f || dist >= fMaxDistance) {
            if (endLocation) {
                V3 endPos;
                endPos[0] = kPos.x + kDir.x * fMaxDistance;
                endPos[2] = kPos.y + kDir.y * fMaxDistance;
                endPos[1] = ComponentHeight(pComp, endPos[0], endPos[2]);
                *endLocation = PF4::ZLocation(endPos, pComp->m_Graph, iComponent, true);
            }
            return -1.0f;
        }
        if (m_pCorners[pComp->m_FirstCorner + v1].m_iComponent != -1 && (m_pCorners[pComp->m_FirstCorner + v1].m_iComponent >= 0 || !bReportDoorsAsWalls)) {
            int neighbourComponent = m_pCorners[pComp->m_FirstCorner + v1].m_iComponent;
            if (neighbourComponent < 0)
                neighbourComponent = -(neighbourComponent + 2);
            iComponent = neighbourComponent;
            continue;
        }
        ZVector2f itc = kPos + dist * kDir;
        ZVector2f v1in2d = m_pVertices[m_pCorners[pComp->m_FirstCorner + v1].m_iVertex].m_kPos;
        ZVector2f v2in2d = m_pVertices[m_pCorners[pComp->m_FirstCorner + v2].m_iVertex].m_kPos;
        hitLine[0][0] = v1in2d.x;
        hitLine[0][1] = 0.0f;
        hitLine[0][2] = v1in2d.y;
        hitLine[1][0] = v2in2d.x;
        hitLine[1][1] = 0.0f;
        hitLine[1][2] = v2in2d.y;
        bHitWall = true;
        float evadedist[2];
        int target = 0;
        ZVector2f p1(v1in2d.x, v1in2d.y);
        ZVector2f p2(v2in2d.x, v2in2d.y);
        evadedist[0] = (p1 - kEndPoint).Length();
        evadedist[1] = (p2 - kEndPoint).Length();
        evadedist[0] += (p1 - kPos).Length();
        evadedist[1] += (p2 - kPos).Length();
        if (evadedist[1] < evadedist[0])
            target = 1;
        ZVector3f evade(hitLine[target][0], hitLine[target][1], hitLine[target][2]);
        vcopy(EvadePoint, &evade.x);
        if (endLocation) {
            V3 endPos;
            endPos[0] = kPos.x + kDir.x * dist;
            endPos[2] = kPos.y + kDir.y * dist;
            endPos[1] = ComponentHeight(pComp, endPos[0], endPos[2]);
            *endLocation = PF4::ZLocation(endPos, pComp->m_Graph, iComponent, true);
        }
        return dist;
    }
}

// 0x0016ff38: PF4RunTime::ZData::CloseLinks (660 bytes)
int PF4RunTime::ZData::CloseLinks(float *bboxMin, float *bboxMax, unsigned int newKeyMask) {
    ZLink *pLink = m_pLinks;
    int count = m_iLinkCount;
    int hits = 0;
    ZBBox bbox;
    V3 pos;
    int iDestNode;
    newKeyMask = ~newKeyMask;
    bbox.expand(ZVector3f(bboxMin));
    bbox.expand(ZVector3f(bboxMax));
    for (; count; count--, pLink++) {
        iDestNode = m_pGraphs[pLink->m_Graph].m_iFirstNode + pLink->m_iNode;
        pos[0] = m_pNodes[iDestNode].m_kPos.x;
        pos[1] = m_pNodes[iDestNode].m_fHeight;
        pos[2] = m_pNodes[iDestNode].m_kPos.y;
        if (bbox.Inside(pos)) {
            pLink->m_iKeyMask &= newKeyMask;
            hits++;
        }
    }
    return hits;
}

// 0x001701cc: PF4RunTime::ZData::OpenLinks (656 bytes)
int PF4RunTime::ZData::OpenLinks(float *bboxMin, float *bboxMax, unsigned int newKeyMask) {
    ZLink *pLink = m_pLinks;
    int count = m_iLinkCount;
    int hits = 0;
    V3 pos;
    ZBBox bbox;
    int iDestNode;
    bbox.expand(ZVector3f(bboxMin));
    bbox.expand(ZVector3f(bboxMax));
    for (; count; count--, pLink++) {
        iDestNode = m_pGraphs[pLink->m_Graph].m_iFirstNode + pLink->m_iNode;
        pos[0] = m_pNodes[iDestNode].m_kPos.x;
        pos[1] = m_pNodes[iDestNode].m_fHeight;
        pos[2] = m_pNodes[iDestNode].m_kPos.y;
        if (bbox.Inside(pos)) {
            pLink->m_iKeyMask |= newKeyMask;
            hits++;
        }
    }
    return hits;
}

// 0x0017045c: PF4RunTime::ZData::PositionInside (32 bytes)
bool PF4RunTime::ZData::PositionInside(const float *vPos) {
    ZIndex iGraph;
    ZIndex iComponent;
    return GetGraphAndComponent(vPos, iGraph, iComponent);
}

// 0x0017047c: PF4RunTime::ZData::FindPathLength (168 bytes)
float PF4RunTime::ZData::FindPathLength(PF4::ZPathRequest *request) {
    PF4::ZPath path;
    float length = 0;
    PF4::ZPath *requestedPath = request->m_Path;
    path.SetBuffer(0);
    request->m_Path = &path;
    FindPath(request);
    request->m_Path = requestedPath;
    if (path.GetSize() > 0)
        length = path.GetCost();
    if (path.GetBuffer())
        FreePath(&path);
    return length;
}

// 0x00170524: PF4RunTime::ZData::FreePath (168 bytes)
void PF4RunTime::ZData::FreePath(PF4::ZPath *path) {
    if (!path->GetBuffer())
        return;
    for (int i = 0; i < PATH_BLOCK_ALLOCATOR_COUNT; i++) {
        if (m_Allocator[i].BelongsTo(path->GetBuffer())) {
            m_Allocator[i].Free(path->GetBuffer());
            path->SetBuffer(0);
            path->Clear();
            return;
        }
    }
}

// 0x001705cc: PF4RunTime::ZData::FindPath (1416 bytes)
bool PF4RunTime::ZData::FindPath(PF4::ZPathRequest *request) {
    ZPathLink aLinks[200];
    int iLength = 0;
    FreePath(request->m_Path);
    request->m_Path->Clear();
    PF4::ZLocation endLocation = *request->m_Dest;
    PF4::ZDataRef pathIdx[200];
    PF4::ZPath tmpPath(pathIdx, 200);
    if (request->m_StoppingDistance != 0.0f) {
        V3 endPos;
        if (!FindPath(*request->m_Source, endLocation, tmpPath, aLinks, iLength, request->m_GoOutside,
                request->m_ActorKeymask)) {
            tmpPath.SetBuffer(0);
            return false;
        }
        if (request->m_StoppingDistance > 0.0f)
            tmpPath.CutAtDistance(request->m_StoppingDistance);
        else
            tmpPath.CutAtDistance(tmpPath.GetCost() + request->m_StoppingDistance);
        tmpPath.GetEndPosition(endPos);
        MapLocation(endPos, endLocation);
    }
    if (!request->m_IgnoreReservation && request->m_Reservation) {
        ZResult hits[20];
        int resId = request->m_Reservation->m_Type;
        int cnt = FindNodes(endLocation, hits, 10, 70.0f, resId);
        if (cnt > 0 && (cnt != 1 || hits[0].pNode != request->m_Reservation)) {
            int cnt = FindNodes(endLocation, hits, 20, 250.0f, resId);
            V3 tp;
            bool foundOne = false;
            int v;
            for (v = 0; v < 6; v++) {
                V3 hitLine[2];
                V3 evadePoint;
                V2 p;
                float dx = fast_cos(v * 1.0471975f);
                float dz = fast_sin(v * 1.0471975f);
                p[0] = endLocation.m_vPos[0] + dx * 400.0f;
                p[1] = endLocation.m_vPos[2] + dz * 400.0f;
                bool hitWall;
                float dist = FindWallIntersection(endLocation, p, 400.0f, hitLine, evadePoint, hitWall, 0, false, false);
                int d;
                for (d = 1; d < 5; d++) {
                    if (hitWall && dist < d * 50.0f)
                        break;
                    tp[0] = endLocation.m_vPos[0] + dx * d * 50.0f;
                    tp[2] = endLocation.m_vPos[2] + dz * d * 50.0f;
                    int c;
                    for (c = 0; c < cnt; c++) {
                        if (hits[c].pNode != request->m_Reservation && vdist2d(hits[c].pNode->GetPosition(), tp) < 70.0f) {
                            if (g_lBoidsInfo >= 3) {
                                V3 endPos;
                                V3 p1;
                                V3 p2;
                                v3copy(endPos, endLocation.m_vPos);
                                v3copy(p1, tp);
                                p1[1] = endPos[1];
                                v3copy(p2, hits[c].pNode->GetPosition());
                                p2[1] = endPos[1];
                            }
                            break;
                        }
                    }
                    if (c == cnt) {
                        foundOne = true;
                        if (g_lBoidsInfo >= 3) {
                            V3 endPos;
                            V3 p1;
                            v3copy(endPos, endLocation.m_vPos);
                            v3copy(p1, tp);
                            p1[1] = endPos[1];
                        }
                        break;
                    }
                }
                if (foundOne)
                    break;
            }
            if (foundOne) {
                tp[1] = endLocation.m_vPos[1];
                MapLocation(tp, endLocation);
            } else {
                request->m_Path->Clear();
                return false;
            }
        }
    }
    if (tmpPath.GetSize() > 0) {
        V3 pathEndPos;
        V3 requestEndPos;
        tmpPath.GetEndPosition(pathEndPos);
        v3copy(requestEndPos, endLocation.m_vPos);
        if (!vIsEqual(pathEndPos, requestEndPos))
            tmpPath.Clear();
    }
    if (tmpPath.GetSize() <= 0) {
        if (!FindPath(*request->m_Source, endLocation, tmpPath, aLinks, iLength, request->m_GoOutside,
                request->m_ActorKeymask)) {
            tmpPath.SetBuffer(0);
            return false;
        }
    }
    if (AllocateBufferPath(tmpPath, request->m_Path) && request->m_Reservation) {
        RemoveNode(request->m_Reservation);
        AddNode(request->m_Reservation, endLocation);
    }
    tmpPath.SetBuffer(0);
    return true;
}

// 0x00170b54: PF4RunTime::ZData::AllocateBufferPath (260 bytes)
bool PF4RunTime::ZData::AllocateBufferPath(const PF4::ZPath &tmpPath, PF4::ZPath *resultPath) {
    int size = tmpPath.GetSize();
    PF4::ZDataRef *buf = 0;
    int a;
    for (a = 0; a < PATH_BLOCK_ALLOCATOR_COUNT; a++) {
        if (m_Allocator[a].m_BlockSize >= size)
            buf = m_Allocator[a].Alloc();
        if (buf)
            break;
    }
    if (buf) {
        *resultPath = tmpPath;
        memcpy(buf, tmpPath.GetBuffer(), size * sizeof(PF4::ZDataRef));
        resultPath->SetBuffer(buf);
    } else {
        return false;
    }
    return true;
}

// 0x00170c58: PF4RunTime::ZData::FindPath (928 bytes)
bool PF4RunTime::ZData::FindPath(const PF4::ZLocation &kSource, const PF4::ZLocation &kDest, PF4::ZPath &kPath,
    ZPathLink *aLinks, int &iLength, bool bGoOutside, unsigned int iActorKeymask) {
    PF4::ZLocation kStart;
    PF4::ZLocation kEnd;
    static bool showpaths = false;
    iLength = 0;
    if (kSource.Graph() == -1 || kDest.Graph() == -1)
        return false;
    kPath.Clear();
    kPath.SetPathfinderData(this);
    bool bStartInside = kSource.Inside();
    bool bEndInside = kDest.Inside();
    MapInside(kSource, kStart, false);
    MapInside(kDest, kEnd, true);
    if (kStart.Component() == -1 || kEnd.Component() == -1)
        return false;
    AssignGraph(kStart);
    AssignGraph(kEnd);
    if (kStart.Graph() >= m_iGraphCount)
        AssignGraph(kStart);
    if (kStart.Graph() == -1)
        return false;
    if (kEnd.Graph() == -1)
        return false;
    if (!bStartInside) {
        PF4::ZDataRef iStartRef = kPath.AddVertex(kSource.Position());
        aLinks[iLength].m_Action = PF4::PWA_DEFAULT;
        vcopy(aLinks[iLength].m_Pos, kSource.Position());
        iLength++;
    }
    int iSize = FindComponentPathAStar(kStart, kEnd, kPath, &aLinks[iLength], iActorKeymask);
    iLength += iSize;
    if (iSize < 2) {
        iLength = 0;
        return false;
    }
    if (bGoOutside && !bEndInside) {
        PF4::ZDataRef iStartRef = kPath.AddVertex(kDest.Position());
        aLinks[iLength].m_Action = PF4::PWA_DEFAULT;
        aLinks[iLength].m_Pos[0] = kDest.m_vPos[0];
        aLinks[iLength].m_Pos[1] = kDest.m_vPos[1];
        aLinks[iLength++].m_Pos[2] = kDest.m_vPos[2];
    }
    if (g_lDisplayPathLinesCommand) {
        showpaths = true;
        V3 p1;
        V3 p2;
        M33 m0;
        vcopy(p1, aLinks[0].m_Pos);
        V3 vSize;
        vset(vSize, 10.0f, 200.0f, 10.0f);
        mreset(m0);
        for (int i = 0; i < iLength - 1; i++) {
            vcopy(p1, aLinks[i].m_Pos);
            vcopy(p2, aLinks[i + 1].m_Pos);
            p1[1] += 190.0f;
            p2[1] += 190.0f;
        }
        vSize[2] = 5.0f;
        vSize[0] = 5.0f;
    } else if (showpaths) {
        showpaths = false;
    }
    return true;
}

// 0x00170ff8: PF4RunTime::ZData::CloseExit (372 bytes)
int PF4RunTime::ZData::CloseExit(float *pos) {
    int cnt = 0;
    for (int i = 0; i < m_iLinkCount; i++) {
        if (m_pLinks[i].m_Type != eExit)
            continue;
        int iDestNode = m_pGraphs[m_pLinks[i].m_Graph].m_iFirstNode + m_pLinks[i].m_iNode;
        ZNode *node = &m_pNodes[iDestNode];
        float dx = node->m_kPos[0] - pos[0];
        float dy = node->m_kPos[1] - pos[2];
        float dz = node->m_fHeight - pos[1];
        V3 p = { node->m_kPos[0], node->m_fHeight, node->m_kPos[1] };
        V3 s = { 30.0f, 30.0f, 30.0f };
        M33 m;
        mreset(m);
        float sd = dx * dx + dy * dy + dz * dz;
        if (sd < 62500.0f) {
            cnt++;
            m_pLinks[i].m_iKeyMask = 0;
        }
    }
    return cnt;
}

enum {
    MAX_PATH_GRAPH_EXITS = 100,
    MAX_PATH_TRANSITIONS = 200,
    MAX_PATH_GATES = 2000
};

enum EPathTransitionType {
    PATH_TRANSITION_CROSS_GRAPH_EXIT = -1,
    PATH_TRANSITION_TRACE_EXIT = -2,
    PATH_TRANSITION_ACTION_LINK = -3,
    PATH_TRANSITION_NODE = -4,
    PATH_TRANSITION_START_TO_EXIT = -5
};

enum {
    PATH_GATE_RIGHT_OR_TYPE = 1,
    PATH_GATE_LEFT_OR_TARGET = 2,
    PATH_GATE_WORDS = 3,
    PATH_STEP_COMPONENT_OR_TYPE = 0,
    PATH_STEP_TARGET = 1,
    PATH_STEP_WORDS = 2,
    EXIT_ROUTE_WORDS = 2,
    EXIT_ROUTE_PARENT_WORD = 1,
    EXIT_ROUTE_FIRST_ACTION = -2
};

// 0x0017116c: PF4RunTime::ZData::FindComponentPathAStar (4040 bytes)
int PF4RunTime::ZData::FindComponentPathAStar(const PF4::ZLocation &kStart, const PF4::ZLocation &kEnd,
    PF4::ZPath &kPath, ZPathLink *aNewLinks, unsigned int iActorKeymask) {
    int c;
    ZVector2f kStartPos(kStart.m_vPos[0], kStart.m_vPos[2]);
    ZVector2f kEndPos(kEnd.m_vPos[0], kEnd.m_vPos[2]);
    bool bOpenLinks = kStart.Graph() == kEnd.Graph();
    int aChosenSubNode[MAX_PATH_GRAPH_EXITS];
    int iNode;
    float fBestPathCost;
    int iBestDestination;

    if (kStart.Component() == kEnd.Component()) {
        aNewLinks[0].m_Pos[0] = kStart.m_vPos[0];
        aNewLinks[0].m_Pos[1] = kStart.m_vPos[1];
        aNewLinks[0].m_Pos[2] = kStart.m_vPos[2];
        aNewLinks[0].m_Action = PF4::PWA_DEFAULT;
        aNewLinks[1].m_Pos[0] = kEnd.m_vPos[0];
        aNewLinks[1].m_Pos[1] = kEnd.m_vPos[1];
        aNewLinks[1].m_Pos[2] = kEnd.m_vPos[2];
        aNewLinks[1].m_Action = PF4::PWA_DEFAULT;
        kPath.AddVertex(kStart.Position());
        kPath.AddVertex(kEnd.Position());
        return 2;
    }
    if (bOpenLinks) {
        ZComponent *comp = &m_pComponents[kStart.Component()];
        for (c = 0; c < comp->m_SubNodes; c++) {
            ZSubNode *sn = &m_pSubNodes[comp->m_FirstSubNode + c];
            int iNode = sn->m_Node;
            int iComp = sn->m_Component;
            float fGoal = (kEndPos - m_pNodes[iNode].m_kPos).Length();
            float fCost = (m_pNodes[iNode].m_kPos - kStartPos).Length();
            int g1;
            int g2;
            if (iComp != -1) {
                g1 = kStart.Component();
                g2 = comp->m_FirstSubNode + c;
            } else {
                g1 = PATH_TRANSITION_NODE;
                g2 = iNode;
            }
            m_kOpenList.DecreaseKey(-1, iNode, iComp, g1, g2, fCost + fGoal, fCost);
        }
    } else {
        ZComponent *pComponent = &m_pComponents[kStart.Component()];
        ZGraph *pGraph = &m_pGraphs[kStart.Graph()];
        for (c = 0; c < pGraph->m_iExits; c++) {
            float best;
            aChosenSubNode[c] = -1;
            best = std::numeric_limits<float>::max();
            for (int iSub = 0; iSub < pComponent->m_SubNodes; iSub++) {
                int iNode = m_pSubNodes[pComponent->m_FirstSubNode + iSub].m_Node;
                int iRoute = ((iNode - pGraph->m_iFirstNode) * pGraph->m_iExits + c) * EXIT_ROUTE_WORDS + pGraph->m_iFirstExitDist;
                float dist = m_pExitDists[iRoute];
                float cost = dist + (kStartPos - m_pNodes[iNode].m_kPos).Length();
                if (cost < best) {
                    best = cost;
                    aChosenSubNode[c] = pComponent->m_FirstSubNode + iSub;
                }
            }
            if (best < std::numeric_limits<float>::max()) {
                int iExitNode = pGraph->m_iFirstNode + c;
                float fGoal = (kEndPos - m_pNodes[iExitNode].m_kPos).Length();
                m_kOpenList.DecreaseKey(-1, iExitNode, -1, PATH_TRANSITION_START_TO_EXIT, c, best + fGoal, best);
            }
        }
    }
    int aGates[MAX_PATH_GATES * PATH_GATE_WORDS];
    int iGates;
    int *pLastGate;
    int aLocalPath[MAX_PATH_TRANSITIONS][PATH_STEP_WORDS];
    int iLocalPath;
    int iCurrentNode;
    int iLocalLength;

    fBestPathCost = 100000.0f;
    iBestDestination = -1;
    for (;;) {
        iNode = m_kOpenList.ExtractMin();
        if (iNode == -1)
            break;
        float fKey = m_kOpenList.GetKey(iNode);
        float fNodeCost = m_kOpenList.GetCost(iNode);
        int iLinkIndex = m_kOpenList.GetLinkIndex(iNode);
        m_kOpenList.SetVisited(iNode, true);
        if (fBestPathCost <= fKey)
            break;
        if (iLinkIndex == kEnd.Component()) {
            fNodeCost += (m_pNodes[iNode].m_kPos - kEndPos).Length();
            if (fNodeCost < fBestPathCost)
                iBestDestination = iNode;
            break;
        }
        int iGraph = m_pNodes[iNode].m_iGraph;
        bool bUseMeta = iGraph != kEnd.Graph();
        if (bUseMeta) {
            for (int c = 0; c < m_pGraphs[iGraph].m_iExits; c++) {
                int iDestNode = m_pGraphs[iGraph].m_iFirstNode + c;
                if (m_kOpenList.GetVisited(iDestNode))
                    continue;
                int iLocalNode = iNode - m_pGraphs[iGraph].m_iFirstNode;
                int iRoute = (iLocalNode * m_pGraphs[iGraph].m_iExits + c) * EXIT_ROUTE_WORDS + m_pGraphs[iGraph].m_iFirstExitDist;
                if (m_pExitDists[iRoute] == -1)
                    continue;
                float cost = fNodeCost + m_pExitDists[iRoute];
                float goal = cost + (kEndPos - m_pNodes[iDestNode].m_kPos).Length();
                m_kOpenList.DecreaseKey(iNode, iDestNode, -1, PATH_TRANSITION_TRACE_EXIT, iDestNode, goal, cost);
            }
        }
        if (iLinkIndex == -1) {
            ZLink *pLink = &m_pLinks[m_pNodes[iNode].m_iFirstLink];
            ZLink *pLastLink = &m_pLinks[m_pNodes[iNode].m_iLastLink];
            for (; pLink != pLastLink; pLink++) {
                int iDestNode = m_pGraphs[pLink->m_Graph].m_iFirstNode + pLink->m_iNode;
                if (m_kOpenList.GetVisited(iDestNode))
                    continue;
                int iDestComp = m_pNodes[iDestNode].m_iComponent;
                float cost = fNodeCost + pLink->m_fCost;
                float goal = (kEndPos - m_pNodes[iDestNode].m_kPos).Length();
                int iLink = pLink - m_pLinks;
                if ((pLink->m_iKeyMask & iActorKeymask) == 0)
                    continue;
                switch (pLink->m_Type) {
                case eExit:
                    m_kOpenList.DecreaseKey(iNode, iDestNode, iDestComp, PATH_TRANSITION_CROSS_GRAPH_EXIT, iNode, cost + goal, cost);
                    break;
                case eAction:
                    m_kOpenList.DecreaseKey(iNode, iDestNode, iDestComp, PATH_TRANSITION_ACTION_LINK, iLink, cost + goal, cost);
                    break;
                default:
                    return 0;
                }
            }
        } else if (!bUseMeta && m_pComponents[iLinkIndex].m_SubNodes) {
            ZComponent *pComp = &m_pComponents[iLinkIndex];
            int sn;
            ZSubNode *snp = &m_pSubNodes[pComp->m_FirstSubNode];
            for (sn = 0; sn < pComp->m_SubNodes; sn++, snp++) {
                int iDestNode = snp->m_Node;
                if (iDestNode == iNode)
                    continue;
                if (m_kOpenList.GetVisited(iDestNode))
                    continue;
                int iDestComp = snp->m_Component;
                int g1;
                int g2;
                if (iDestComp == -1) {
                    g1 = PATH_TRANSITION_NODE;
                    g2 = iDestNode;
                } else {
                    g1 = iLinkIndex;
                    g2 = pComp->m_FirstSubNode + sn;
                }
                float fCost = fNodeCost + (m_pNodes[iNode].m_kPos - m_pNodes[iDestNode].m_kPos).Length();
                float goal = fCost + (kEndPos - m_pNodes[iDestNode].m_kPos).Length();
                m_kOpenList.DecreaseKey(iNode, iDestNode, iDestComp, g1, g2, goal, fCost);
            }
        }
    }
    iNode = iBestDestination;
    iGates = 0;
    pLastGate = &aGates[(MAX_PATH_GATES - 1) * PATH_GATE_WORDS];
    iLocalPath = 0;
    while (iNode != -1) {
        if (iLocalPath >= MAX_PATH_TRANSITIONS)
            break;
        int iOpenNode = m_pNodeData[iNode].iOpenNode;
        aLocalPath[iLocalPath][PATH_STEP_COMPONENT_OR_TYPE] = m_kOpenList.m_aList[iOpenNode].iGate[0];
        aLocalPath[iLocalPath][PATH_STEP_TARGET] = m_kOpenList.m_aList[iOpenNode].iGate[1];
        iLocalPath++;
        iNode = m_kOpenList.m_aList[iOpenNode].iParent;
    }
    m_kOpenList.ResetUsedNodeData();
    int iHalf = iLocalPath / 2;
    for (c = 0; c < iHalf; c++) {
        int savedPart = aLocalPath[c][PATH_STEP_COMPONENT_OR_TYPE];
        aLocalPath[c][PATH_STEP_COMPONENT_OR_TYPE] = aLocalPath[iLocalPath - 1 - c][PATH_STEP_COMPONENT_OR_TYPE];
        aLocalPath[iLocalPath - 1 - c][PATH_STEP_COMPONENT_OR_TYPE] = savedPart;
        savedPart = aLocalPath[c][PATH_STEP_TARGET];
        aLocalPath[c][PATH_STEP_TARGET] = aLocalPath[iLocalPath - 1 - c][PATH_STEP_TARGET];
        aLocalPath[iLocalPath - 1 - c][PATH_STEP_TARGET] = savedPart;
    }
    iCurrentNode = -1;
    for (c = 0; c < iLocalPath; c++) {
        int iSelector = aLocalPath[c][PATH_STEP_COMPONENT_OR_TYPE];
        int iTarget = aLocalPath[c][PATH_STEP_TARGET];
        switch (iSelector) {
        case PATH_TRANSITION_CROSS_GRAPH_EXIT: {
            int iComp = m_pNodes[iTarget].m_iComponent;
            int lnk;
            for (lnk = m_pNodes[iTarget].m_iFirstLink; lnk < m_pNodes[iTarget].m_iLastLink; lnk++) {
                if (m_pLinks[lnk].m_Type == eExit)
                    break;
            }
            int next = m_pLinks[lnk].m_iAction + 1 < m_pComponents[iComp].m_Corners ? m_pLinks[lnk].m_iAction + 1 : 0;
            int lg1 = m_pCorners[m_pComponents[iComp].m_FirstCorner + m_pLinks[lnk].m_iAction].m_iVertex;
            int lg2 = m_pCorners[m_pComponents[iComp].m_FirstCorner + next].m_iVertex;
            aGates[iGates * PATH_GATE_WORDS + PATH_GATE_RIGHT_OR_TYPE] = lg1;
            aGates[iGates * PATH_GATE_WORDS + PATH_GATE_LEFT_OR_TARGET] = lg2;
            iGates++;
            iCurrentNode = m_pGraphs[m_pLinks[lnk].m_Graph].m_iFirstNode + m_pLinks[lnk].m_iNode;
            break;
        }
        case PATH_TRANSITION_TRACE_EXIT: {
            int iGraph = m_pNodes[iTarget].m_iGraph;
            int iNode = iTarget - m_pGraphs[iGraph].m_iFirstNode;
            int size = TraceExit(iGraph, iNode, iCurrentNode, &aGates[iGates * PATH_GATE_WORDS], pLastGate);
            if (size == -1)
                return -1;
            iGates += size;
            aGates[iGates * PATH_GATE_WORDS + PATH_GATE_RIGHT_OR_TYPE] = PATH_TRANSITION_NODE;
            aGates[iGates * PATH_GATE_WORDS + PATH_GATE_LEFT_OR_TARGET] = iTarget;
            iGates++;
            iCurrentNode = iTarget;
            break;
        }
        case PATH_TRANSITION_ACTION_LINK:
            aGates[iGates * PATH_GATE_WORDS + PATH_GATE_RIGHT_OR_TYPE] = iSelector;
            aGates[iGates * PATH_GATE_WORDS + PATH_GATE_LEFT_OR_TARGET] = iTarget;
            iGates++;
            iCurrentNode = m_pGraphs[m_pLinks[iTarget].m_Graph].m_iFirstNode + m_pLinks[iTarget].m_iNode;
            break;
        case PATH_TRANSITION_NODE:
            if (c + 1 < iLocalPath && aLocalPath[c + 1][PATH_STEP_COMPONENT_OR_TYPE] < 0) {
                aGates[iGates * PATH_GATE_WORDS + PATH_GATE_RIGHT_OR_TYPE] = iSelector;
                aGates[iGates * PATH_GATE_WORDS + PATH_GATE_LEFT_OR_TARGET] = iTarget;
                iGates++;
            }
            iCurrentNode = iTarget;
            break;
        case PATH_TRANSITION_START_TO_EXIT: {
            int iSubNode = aChosenSubNode[iTarget];
            int iNode = m_pSubNodes[iSubNode].m_Node;
            int iLocalNode = iNode - m_pGraphs[kStart.Graph()].m_iFirstNode;
            int iRoute = (iLocalNode * m_pGraphs[kStart.Graph()].m_iExits + iTarget) * EXIT_ROUTE_WORDS + m_pGraphs[kStart.Graph()].m_iFirstExitDist;
            int parent = m_pExitDists[iRoute + EXIT_ROUTE_PARENT_WORD];
            iCurrentNode = iNode;
            int iNextComp = parent == -1 ? -1 : m_pSubNodes[parent].m_SourceComponent;
            int iComp = m_pSubNodes[iSubNode].m_SourceComponent;
            int iDiv0 = m_pSubNodes[iSubNode].m_Divider;
            if (iComp != iNextComp) {
                if (iDiv0 != -1) {
                    int iDiv1 = iDiv0 + 1 < m_pComponents[iComp].m_Corners ? iDiv0 + 1 : 0;
                    aGates[iGates * PATH_GATE_WORDS + PATH_GATE_RIGHT_OR_TYPE] = m_pCorners[m_pComponents[iComp].m_FirstCorner + iDiv0].m_iVertex;
                    aGates[iGates * PATH_GATE_WORDS + PATH_GATE_LEFT_OR_TARGET] = m_pCorners[m_pComponents[iComp].m_FirstCorner + iDiv1].m_iVertex;
                    iGates++;
                } else {
                    aGates[iGates * PATH_GATE_WORDS + PATH_GATE_RIGHT_OR_TYPE] = PATH_TRANSITION_NODE;
                    aGates[iGates * PATH_GATE_WORDS + PATH_GATE_LEFT_OR_TARGET] = iNode;
                    iGates++;
                }
            }
            {
                int size = TraceExit(kStart.Graph(), iTarget, iCurrentNode, &aGates[iGates * PATH_GATE_WORDS], pLastGate);
                if (size == -1)
                    return -1;
                iGates += size;
            }
            if (c + 1 < iLocalPath && aLocalPath[c + 1][PATH_STEP_COMPONENT_OR_TYPE] == PATH_TRANSITION_ACTION_LINK) {
                aGates[iGates * PATH_GATE_WORDS + PATH_GATE_RIGHT_OR_TYPE] = PATH_TRANSITION_NODE;
                aGates[iGates * PATH_GATE_WORDS + PATH_GATE_LEFT_OR_TARGET] = m_pGraphs[kStart.Graph()].m_iFirstNode + iTarget;
                iGates++;
            }
            break;
        }
        default: {
            ZSubNode *snp = &m_pSubNodes[iTarget];
            ZComponent *pComp = &m_pComponents[iSelector];
            int iDestNode = snp->m_Node;
            int iDestComp = snp->m_Component;
            int iDiv = snp->m_Divider;
            if (iDestComp == -1 || iDiv == -1) {
                int iNodeType = PATH_TRANSITION_NODE;
                if (c + 1 < iLocalPath && aLocalPath[c + 1][PATH_STEP_COMPONENT_OR_TYPE] < 0) {
                    aGates[iGates * PATH_GATE_WORDS + PATH_GATE_RIGHT_OR_TYPE] = iNodeType;
                    aGates[iGates * PATH_GATE_WORDS + PATH_GATE_LEFT_OR_TARGET] = iDestNode;
                    iGates++;
                }
            } else {
                int iRightVertex;
                int iLeftVertex;
                int iDivNext = iDiv + 1 < pComp->m_Corners ? iDiv + 1 : 0;
                iRightVertex = m_pCorners[pComp->m_FirstCorner + iDiv].m_iVertex;
                iLeftVertex = m_pCorners[pComp->m_FirstCorner + iDivNext].m_iVertex;
                aGates[iGates * PATH_GATE_WORDS + PATH_GATE_RIGHT_OR_TYPE] = iRightVertex;
                aGates[iGates * PATH_GATE_WORDS + PATH_GATE_LEFT_OR_TARGET] = iLeftVertex;
                iGates++;
            }
            break;
        }
        }
    }
    if (iLocalPath == 0)
        return 0;
    aNewLinks[0].m_Pos[0] = kStart.m_vPos[0];
    aNewLinks[0].m_Pos[1] = kStart.m_vPos[1];
    aNewLinks[0].m_Pos[2] = kStart.m_vPos[2];
    aNewLinks[0].m_Action = PF4::PWA_DEFAULT;
    iLocalLength = StraightenGates(kStart.m_vPos, kEnd.m_vPos, aGates, iGates, aNewLinks + 1, kPath);
    return iLocalLength + 1;
}

// 0x00172134: PF4RunTime::ZData::TraceExit (336 bytes)
int PF4RunTime::ZData::TraceExit(int iGraph, int iLocalExit, int iNode, int *pGates, int *pLastGate) {
    int iGates = 0;
    int iExit = m_pGraphs[iGraph].m_iFirstNode + iLocalExit;
    while (iNode != iExit) {
        if (pGates >= pLastGate)
            return -1;
        int iLocalNode = iNode - m_pGraphs[iGraph].m_iFirstNode;
        int i = iLocalNode * m_pGraphs[iGraph].m_iExits + iLocalExit;
        int parent = m_pExitDists[m_pGraphs[iGraph].m_iFirstExitDist + i * EXIT_ROUTE_WORDS + EXIT_ROUTE_PARENT_WORD];
        if (parent < -1) {
            int iLink = EXIT_ROUTE_FIRST_ACTION - parent;
            iGates++;
            pGates[PATH_GATE_RIGHT_OR_TYPE] = PATH_TRANSITION_ACTION_LINK;
            pGates[PATH_GATE_LEFT_OR_TARGET] = iLink;
            pGates += PATH_GATE_WORDS;
            iNode = m_pLinks[iLink].m_iNode + m_pGraphs[iGraph].m_iFirstNode;
            continue;
        }
        if (parent < 0)
            break;
        iNode = m_pSubNodes[parent].m_Node;
        if (iNode == iExit)
            break;
        if (m_pSubNodes[parent].m_Component != -1) {
            int iComp = m_pSubNodes[parent].m_SourceComponent;
            int iDiv0 = m_pSubNodes[parent].m_Divider;
            int iDiv1 = iDiv0 + 1;
            iGates++;
            if (iDiv1 >= m_pComponents[iComp].m_Corners)
                iDiv1 = 0;
            pGates[PATH_GATE_RIGHT_OR_TYPE] = m_pCorners[m_pComponents[iComp].m_FirstCorner + iDiv0].m_iVertex;
            pGates[PATH_GATE_LEFT_OR_TARGET] = m_pCorners[m_pComponents[iComp].m_FirstCorner + iDiv1].m_iVertex;
            pGates += PATH_GATE_WORDS;
        } else {
            iGates++;
            pGates[PATH_GATE_RIGHT_OR_TYPE] = PATH_TRANSITION_NODE;
            pGates[PATH_GATE_LEFT_OR_TARGET] = iNode;
            pGates += PATH_GATE_WORDS;
        }
    }
    return iGates;
}

// 0x00172284: PF4RunTime::ZData::StraightenGates (2288 bytes)
int PF4RunTime::ZData::StraightenGates(const float *vStart, const float *vEnd, int *pGates, int iGates,
    ZPathLink *aNewLinks, PF4::ZPath &kPath) {
    int iNewSize = 0;
    int iGate;
    ZVector3f kStart(vStart[0], vStart[1], vStart[2]);
    ZVector3f kEnd(vEnd[0], vEnd[1], vEnd[2]);
    V3 kCurrentPos;
    V3 kBoundLeft;
    V3 kBoundRight;
    PF4::ZDataRef iBoundLeft;
    PF4::ZDataRef iBoundRight;
    if (iGates <= 0) {
        aNewLinks[0].m_Pos[0] = vEnd[0];
        aNewLinks[0].m_Pos[1] = vEnd[1];
        aNewLinks[0].m_Pos[2] = vEnd[2];
        aNewLinks[0].m_Action = 0;
        iNewSize = 1;
    }
    PF4::ZDataRef iStartRef = kPath.AddVertex(kStart.v);
    iBoundLeft = iStartRef;
    iBoundRight = iStartRef;
    vcopy(kCurrentPos, kStart.v);
    vcopy(kBoundLeft, kStart.v);
    vcopy(kBoundRight, kStart.v);
    int iTurnRight = 0;
    int iTurnLeft = 0;
    for (iGate = 0; iGate < iGates + 1; iGate++) {
        V3 kGateLeft;
        V3 kGateRight;
        PF4::ZDataRef iGateLeft;
        PF4::ZDataRef iGateRight;
        if (iGate == iGates) {
            iGateLeft.SetVertex(-2, kEnd.x, kEnd.z);
            iGateRight.SetVertex(-2, kEnd.x, kEnd.z);
            vcopy(kGateLeft, kEnd.v);
            vcopy(kGateRight, kEnd.v);
        } else {
            int g1 = pGates[iGate * PATH_GATE_WORDS + PATH_GATE_RIGHT_OR_TYPE];
            int g2 = pGates[iGate * PATH_GATE_WORDS + PATH_GATE_LEFT_OR_TARGET];
            if (g1 == PATH_TRANSITION_ACTION_LINK || g1 == PATH_TRANSITION_TRACE_EXIT) {
                int iNode = m_pGraphs[m_pLinks[g2].m_Graph].m_iFirstNode + m_pLinks[g2].m_iNode;
                V3 nodepos = { m_pNodes[iNode].m_kPos.x, m_pNodes[iNode].m_fHeight, m_pNodes[iNode].m_kPos.y };
                aNewLinks[iNewSize].m_Action = 0;
                aNewLinks[iNewSize].m_Pos[0] = kBoundRight[0];
                aNewLinks[iNewSize].m_Pos[1] = kBoundRight[1];
                aNewLinks[iNewSize].m_Pos[2] = kBoundRight[2];
                kPath.AddRef(iBoundRight);
                iNewSize++;
                aNewLinks[iNewSize].m_Action = m_pLinks[g2].m_iAction;
                aNewLinks[iNewSize].m_Pos[0] = nodepos[0];
                aNewLinks[iNewSize].m_Pos[1] = nodepos[1];
                aNewLinks[iNewSize].m_Pos[2] = nodepos[2];
                PF4::ZDataRef dr;
                dr.SetLink(g2, nodepos[0], nodepos[2]);
                kPath.AddRef(dr);
                iNewSize++;
                iBoundLeft.SetNode(iNode, nodepos[0], nodepos[2]);
                iBoundRight.SetNode(iNode, nodepos[0], nodepos[2]);
                v3copy(kCurrentPos, nodepos);
                v3copy(kBoundLeft, nodepos);
                v3copy(kBoundRight, nodepos);
                iTurnLeft = iGate + 2;
                iTurnRight = iGate + 2;
                continue;
            }
            if (g1 == PATH_TRANSITION_NODE) {
                if (iGate + 1 >= iGates || pGates[iGate * PATH_GATE_WORDS + PATH_GATE_WORDS + PATH_GATE_RIGHT_OR_TYPE] >= 0)
                    continue;
                V3 nodepos = { m_pNodes[g2].m_kPos.x, m_pNodes[g2].m_fHeight, m_pNodes[g2].m_kPos.y };
                v3copy(kGateLeft, nodepos);
                v3copy(kGateRight, nodepos);
                iGateLeft.SetNode(g2, nodepos[0], nodepos[2]);
                iGateRight.SetNode(g2, nodepos[0], nodepos[2]);
            } else {
                V3 nodepos1;
                V3 nodepos2;
                zmath::vset(nodepos1, m_pVertices[g1].m_kPos.x, m_pVertices[g1].m_fHeight, m_pVertices[g1].m_kPos.y);
                zmath::vset(nodepos2, m_pVertices[g2].m_kPos.x, m_pVertices[g2].m_fHeight, m_pVertices[g2].m_kPos.y);
                float dx = nodepos2[0] - nodepos1[0];
                float dy = nodepos2[2] - nodepos1[2];
                float finv;
                float r = ZSqrt(dx * dx + dy * dy);
                finv = 1.0f / r;
                r -= 5.0f;
                if (r > 0.0f) {
                    r = r < 100.0f ? r : 100.0f;
                    dx *= finv;
                    dy *= finv;
                    nodepos1[0] += dx * r * 0.4f;
                    nodepos1[2] += dy * r * 0.4f;
                    nodepos2[0] -= dx * r * 0.9f;
                    nodepos2[2] -= dy * r * 0.9f;
                }
                v3copy(kGateLeft, nodepos2);
                v3copy(kGateRight, nodepos1);
                iGateLeft.SetVertex(g2, nodepos2[0], nodepos2[2]);
                iGateRight.SetVertex(g1, nodepos1[0], nodepos1[2]);
            }
        }
        if ((kBoundRight[0] != kCurrentPos[0] || kBoundRight[2] != kCurrentPos[2]) && LinePointSideXZ(kCurrentPos, kBoundRight, kGateLeft) < 0) {
            aNewLinks[iNewSize].m_Action = 0;
            aNewLinks[iNewSize].m_Pos[0] = kBoundRight[0];
            aNewLinks[iNewSize].m_Pos[1] = kBoundRight[1];
            aNewLinks[iNewSize].m_Pos[2] = kBoundRight[2];
            kPath.AddRef(iBoundRight);
            iNewSize++;
            v3copy(kCurrentPos, kBoundRight);
            v3copy(kBoundLeft, kBoundRight);
            iBoundLeft = iBoundRight;
            iGate = iTurnRight - 1;
        } else if ((kBoundLeft[0] != kCurrentPos[0] || kBoundLeft[2] != kCurrentPos[2]) && LinePointSideXZ(kCurrentPos, kBoundLeft, kGateRight) > 0) {
            aNewLinks[iNewSize].m_Action = 0;
            aNewLinks[iNewSize].m_Pos[0] = kBoundLeft[0];
            aNewLinks[iNewSize].m_Pos[1] = kBoundLeft[1];
            aNewLinks[iNewSize].m_Pos[2] = kBoundLeft[2];
            kPath.AddRef(iBoundLeft);
            iNewSize++;
            v3copy(kCurrentPos, kBoundLeft);
            v3copy(kBoundRight, kBoundLeft);
            iBoundRight = iBoundLeft;
            iGate = iTurnLeft - 1;
        } else {
            if ((kBoundRight[0] == kCurrentPos[0] && kBoundRight[2] == kCurrentPos[2]) || LinePointSideXZ(kCurrentPos, kBoundRight, kGateRight) > 0) {
                v3copy(kBoundRight, kGateRight);
                iBoundRight = iGateRight;
            }
            if ((kBoundLeft[0] == kCurrentPos[0] && kBoundLeft[2] == kCurrentPos[2]) || LinePointSideXZ(kCurrentPos, kBoundLeft, kGateLeft) < 0) {
                v3copy(kBoundLeft, kGateLeft);
                iBoundLeft = iGateLeft;
            }
            if (vdist2(kBoundRight, kGateRight) < 0.01f)
                iTurnRight = iGate + 1;
            if (vdist2(kBoundLeft, kGateLeft) < 0.01f)
                iTurnLeft = iGate + 1;
        }
    }
    kPath.AddVertex(kEnd.v);
    aNewLinks[iNewSize].m_Action = 0;
    vcopy(aNewLinks[iNewSize].m_Pos, kEnd.v);
    iNewSize++;
    return iNewSize;
}

// 0x00172b74: PF4RunTime::ZData::MapNodeIdx (468 bytes)
void PF4RunTime::ZData::MapNodeIdx(PF4::ZDataRef idx, float *vPos, float *vNormal, PF4::EPathWayActions &eAction,
    REF &rData) {
    switch (idx.Type()) {
    case PF4::eLink: {
        int iGraph = m_pLinks[idx.Id()].m_Graph;
        int iNode = m_pGraphs[iGraph].m_iFirstNode + m_pLinks[idx.Id()].m_iNode;
        eAction = static_cast<PF4::EPathWayActions>(m_pLinks[idx.Id()].m_iAction);
        rData = m_pLinks[idx.Id()].m_rDoorController;
        V3 vP = { m_pNodes[iNode].m_kPos[0], m_pNodes[iNode].m_fHeight, m_pNodes[iNode].m_kPos[1] };
        vcopy(vPos, vP);
        break;
    }
    case PF4::eNode: {
        eAction = PF4::PWA_DEFAULT;
        ZNode *pNode = &m_pNodes[idx.Id()];
        rData = 0;
        V3 vP = { pNode->m_kPos[0], pNode->m_fHeight, pNode->m_kPos[1] };
        vcopy(vPos, vP);
        break;
    }
    case PF4::eVertex: {
        eAction = PF4::PWA_DEFAULT;
        ZVertex *pVertex = &m_pVertices[idx.Id()];
        V3 vP = { pVertex->m_kPos[0], pVertex->m_fHeight, pVertex->m_kPos[1] };
        V3 vN = { pVertex->m_kNormal[0], 0.0f, pVertex->m_kNormal[1] };
        vcopy(vPos, vP);
        vcopy(vNormal, vN);
        rData = 0;
        break;
    }
    }
}

// 0x00172d48: PF4RunTime::ZData::MapValidLocation (152 bytes)
bool PF4RunTime::ZData::MapValidLocation(const float *kPos, PF4::ZLocation &kLocation) {
    ZIndex graph;
    ZIndex component;
    float closest[3];
    vset(closest, 0.0f, 0.0f, 0.0f);
    if (GetClosestGraphAndComponent(kPos, closest, graph, component, true)) {
        vcopy(kLocation.m_vPos, kPos);
        kLocation.SetComponent(component);
        kLocation.SetGraph(graph);
        kLocation.SetInside();
        return true;
    }
    return false;
}

// 0x00172de0: PF4RunTime::ZData::MapLocation (144 bytes)
bool PF4RunTime::ZData::MapLocation(const float *kPos, PF4::ZLocation &kLocation) {
    ZIndex graph;
    ZIndex component;
    float closest[3];
    vset(closest, 0.0f, 0.0f, 0.0f);
    bool inside = GetClosestGraphAndComponent(kPos, closest, graph, component, false);
    vcopy(kLocation.m_vPos, kPos);
    kLocation.SetGraph(graph);
    int locationComponent = component;
    if (inside)
        kLocation.SetInside(true);
    else
        kLocation.SetInside(false);
    kLocation.SetComponent(locationComponent);
    return inside;
}

// 0x00172e70: PF4RunTime::ZData::AddNode (200 bytes)
void PF4RunTime::ZData::AddNode(PF4::ZMetaNode *pNode, const PF4::ZLocation &kLocation) {
    if (pNode->GetLocation().Component() != -1)
        return;
    if (kLocation.Component() == -1)
        return;
    PF4::ZLocation kLoc;
    MapOntoComponent(kLocation, kLoc);
    pNode->m_Next = m_pComponents[kLoc.Component()].m_MetaNodes;
    pNode->m_Prev = 0;
    pNode->GetLocation() = kLoc;
    if (pNode->m_Next)
        pNode->m_Next->m_Prev = pNode;
    m_pComponents[kLoc.Component()].m_MetaNodes = pNode;
}

// 0x00172f38: PF4RunTime::ZData::RemoveNode (108 bytes)
void PF4RunTime::ZData::RemoveNode(PF4::ZMetaNode *pNode) {
    if (pNode->GetLocation().Component() == -1)
        return;
    if (pNode->m_Next)
        pNode->m_Next->m_Prev = pNode->m_Prev;
    if (pNode->m_Prev)
        pNode->m_Prev->m_Next = pNode->m_Next;
    int iComp = pNode->GetLocation().Component();
    if (m_pComponents[iComp].m_MetaNodes == pNode)
        m_pComponents[iComp].m_MetaNodes = pNode->m_Next;
    pNode->m_Next = 0;
    pNode->m_Prev = 0;
    pNode->GetLocation().Reset();
}

// 0x00172fa4: PF4RunTime::ZData::TeleportNode (352 bytes)
bool PF4RunTime::ZData::TeleportNode(PF4::ZMetaNode *pNode, const float *vPos) {
    PF4::ZLocation loc;
    if (pNode->GetLocation().Component() == -1) {
        MapLocation(vPos, loc);
        if (loc.Graph() == -1)
            return false;
        MapOntoComponent(loc, loc);
        AddNode(pNode, loc);
        return loc.Inside();
    }
    float dist = vdist2d(pNode->GetPosition(), vPos);
    if (dist < 100.0f && ZAbs(pNode->m_Location.m_vPos[1] - vPos[1]) < 100.0f) {
        MoveNodeConstrained(pNode, vPos);
        return true;
    }
    if (MapValidLocation(vPos, loc)) {
        RemoveNode(pNode);
        MapOntoComponent(loc, loc);
        AddNode(pNode, loc);
    }
    return loc.Inside();
}

// 0x00173104: PF4RunTime::ZData::PushOutOfObstacles (592 bytes)
void PF4RunTime::ZData::PushOutOfObstacles(PF4::ZMetaNode *pNode, int iObstacleTypeMask, float *kPosition) {
    ZVector2f kPos(kPosition[0], kPosition[2]);
    if (!m_pDynamicObstacles)
        return;
    if (pNode->GetLocation().Component() < 0)
        return;
    for (PF4::ZLink *pObstacle = m_pDynamicObstacles[pNode->GetLocation().Component()]; pObstacle;
        pObstacle = pObstacle->m_Next) {
        if (!(pObstacle->m_This->m_Type & iObstacleTypeMask))
            continue;
        if (!pObstacle->m_This->IsInside(kPos.ptr()))
            continue;
        V3 obstaclePos;
        v3copy(obstaclePos, pObstacle->m_This->m_Location.Position());
        ZVector2f center(obstaclePos[0], obstaclePos[2]);
        ZVector2f nodePos(kPos);
        V2 hitLine[2];
        float maxDistance = pObstacle->m_This->m_Radius;
        ZVector2f direction = nodePos - center;
        if (direction.x != 0.0f || direction.y != 0.0f)
            direction = direction.Normalize();
        else
            direction = ZVector2f(1.0f, 0.0f);
        ZVector2f outside = center + maxDistance * direction;
        int iHitVertexL;
        int iHitVertexR;
        float distance = pObstacle->m_This->Intersect(outside.ptr(), center.ptr(), maxDistance, maxDistance, hitLine,
            iHitVertexL, iHitVertexR);
        if (distance > 0.0f && distance < maxDistance) {
            ZVector2f intersection = outside - distance * 0.99f * direction;
            kPosition[0] = intersection.x;
            kPosition[2] = intersection.y;
        }
    }
}

// 0x00173354: PF4RunTime::ZData::MoveNodeConstrained (1424 bytes)
void PF4RunTime::ZData::MoveNodeConstrained(PF4::ZMetaNode *pNode, const float *vPos) {
    if (pNode->m_Location.Graph() == -1)
        return;
    if (m_iGraphCount == 0)
        return;
    ZVector3f asdx;
    v3copy(asdx.v, pNode->m_Location.m_vPos);
    V3 maxDistance;
    vsub(maxDistance, pNode->m_Location.m_vPos, vPos);
    maxDistance[1] = 0.0f;
    float maxDist = vlen(maxDistance);
    int componentList[100];
    int numberOfComponents = FindComponents(pNode->m_Location, componentList, 100, maxDist);
    int iBestComp = -1;
    float distance = std::numeric_limits<float>::max();
    ZVector3f point;
    int c;
    float d;
    float h;
    ZVector3f pos(pNode->m_Location.m_vPos[0], pNode->m_Location.m_vPos[1], pNode->m_Location.m_vPos[2]);
    ZVector2f EndPosition;
    EndPosition.x = vPos[0];
    EndPosition.y = vPos[2];
    for (int nc = 0; nc < numberOfComponents; nc++) {
        c = componentList[nc];
        ZComponent *pkComponent = &m_pComponents[c];
        int insideCount = 0;
        for (int i = 0; i < pkComponent->m_Corners; i++) {
            int next = i + 1;
            if (next >= pkComponent->m_Corners)
                next = 0;
            int v0 = m_pCorners[pkComponent->m_FirstCorner + i].m_iVertex;
            int v1 = m_pCorners[pkComponent->m_FirstCorner + next].m_iVertex;
            ZVector2f p1 = m_pVertices[v0].m_kPos;
            ZVector2f p2 = m_pVertices[v1].m_kPos;
            h = 0.0f;
            if (LinePointSide(p1, p2, EndPosition, 0.0f) >= 0)
                insideCount++;
            float h1 = m_pVertices[v0].m_fHeight;
            float h2 = m_pVertices[v1].m_fHeight;
            ZVector2f dl = p2 - p1;
            ZVector2f dp = EndPosition - p1;
            ZVector2f p;
            float u = dp * dl;
            float v = dl * dl;
            if (u < 0.0f) {
                ZVector3f p1_3(p1.x, h1, p1.y);
                d = (EndPosition - ZVector2f(p1_3)).Length();
                h = h1;
                p = p1;
            } else if (v < u) {
                ZVector3f p2_3(p2.x, h2, p2.y);
                d = (EndPosition - ZVector2f(p2_3)).Length();
                h = h2;
                p = p2;
            } else {
                float s = v != 0.0f ? u / v : 0.0f;
                p = p1 + s * (p2 - p1);
                h = h1 + s * (h2 - h1);
                ZVector3f p3(p.x, h, p.y);
                d = (EndPosition - ZVector2f(p3)).Length();
            }
            if (d < distance) {
                distance = d;
                point.x = p.x;
                point.y = h;
                point.z = p.y;
                iBestComp = c;
            }
        }
        if (insideCount == pkComponent->m_Corners) {
            iBestComp = c;
            v3copy(point.v, vPos);
            break;
        }
    }
    if (iBestComp == -1)
        return;
    if (distance == 0.0f)
        v3copy(point.v, vPos);
    ZVector3f asd;
    v3copy(asd.v, pNode->m_Location.m_vPos);
    if (iBestComp != pNode->m_Location.Component()) {
        if (pNode->m_Next)
            pNode->m_Next->m_Prev = pNode->m_Prev;
        if (pNode->m_Prev)
            pNode->m_Prev->m_Next = pNode->m_Next;
        if (m_pComponents[pNode->m_Location.Component()].m_MetaNodes == pNode)
            m_pComponents[pNode->m_Location.Component()].m_MetaNodes = pNode->m_Next;
        pNode->m_Next = m_pComponents[iBestComp].m_MetaNodes;
        pNode->m_Prev = 0;
        if (pNode->m_Next)
            pNode->m_Next->m_Prev = pNode;
        m_pComponents[iBestComp].m_MetaNodes = pNode;
    }
    point.y = ComponentHeight(&m_pComponents[iBestComp], point.x, point.z);
    pNode->m_Location.Set(point.v, m_pComponents[iBestComp].m_Graph, iBestComp, true);
}

// 0x001738e4: PF4RunTime::ZData::FindNodes (1080 bytes)
int PF4RunTime::ZData::FindNodes(const PF4::ZLocation &kSource, ZResult *pList, int iMaxEntities, float fMaxDistance, int type) {
    if (kSource.Component() == -1)
        return 0;
    float maxDistanceSquared = fMaxDistance * fMaxDistance;
    int count = 0;
    int components[300];
    int *nextComponent = components;
    memset(m_pComponentVisited, 0, m_iComponentVisitedSize * sizeof(unsigned int));
    *nextComponent++ = kSource.Component();
    while (nextComponent != components) {
        int component = *--nextComponent;
        m_pComponentVisited[component >> COMPONENT_VISITED_WORD_SHIFT] |= 1 << (component & COMPONENT_VISITED_WORD_MASK);
        PF4::ZMetaNode *node = m_pComponents[component].m_MetaNodes;
        for (; node; node = node->m_Next) {
            if (type != -1 && node->m_Type != type)
                continue;
            pList->fDistance = vdist2d(kSource.Position(), node->GetPosition());
            if (pList->fDistance < fMaxDistance) {
                pList->pNode = node;
                count++;
                pList++;
                if (count >= iMaxEntities)
                    return count;
            }
        }
        for (int corner = 0; corner < m_pComponents[component].m_Corners; corner++) {
            int cornerIndex = m_pComponents[component].m_FirstCorner + corner;
            int neighbor = m_pCorners[cornerIndex].m_iComponent;
            if (neighbor == -1)
                continue;
            if (neighbor < 0)
                neighbor = -2 - neighbor;
            if (m_pComponentVisited[neighbor >> COMPONENT_VISITED_WORD_SHIFT] & (1 << (neighbor & COMPONENT_VISITED_WORD_MASK)))
                continue;
            int firstVertexIndex = m_pCorners[cornerIndex].m_iVertex;
            int nextCorner = (corner + 1) % m_pComponents[component].m_Corners;
            int secondVertexIndex = m_pCorners[m_pComponents[component].m_FirstCorner + nextCorner].m_iVertex;
            ZVertex *firstVertex = &m_pVertices[firstVertexIndex];
            ZVertex *secondVertex = &m_pVertices[secondVertexIndex];
            float startX = firstVertex->m_kPos.x;
            float startY = firstVertex->m_fHeight;
            float startZ = firstVertex->m_kPos.y;
            ZVector3f start;
            start.x = startX;
            start.y = startY;
            start.z = startZ;
            float endX = secondVertex->m_kPos.x;
            float endY = secondVertex->m_fHeight;
            float endZ = secondVertex->m_kPos.y;
            ZVector3f end;
            end.x = endX;
            end.y = endY;
            end.z = endZ;
            ZVector3f direction;
            vcopy(direction.v, (end - start).v);
            ZVector3f source;
            float sourceX = kSource.m_vPos[0];
            float sourceY = kSource.m_vPos[1];
            float sourceZ = kSource.m_vPos[2];
            source.x = sourceX;
            source.y = sourceY;
            source.z = sourceZ;
            if ((start - source).LengthSquared() > maxDistanceSquared && (end - source).LengthSquared() > maxDistanceSquared) {
                float edgeLengthSquared = direction.LengthSquared();
                if (edgeLengthSquared <= 0)
                    continue;
                float fraction = (direction * (source - start)) / edgeLengthSquared;
                if (fraction <= 0 || fraction >= 1)
                    continue;
                if (((start + direction * fraction) - source).LengthSquared() > maxDistanceSquared)
                    continue;
            }
            if (nextComponent - components < 299)
                *nextComponent++ = neighbor;
        }
    }
    return count;
}

// 0x00173d1c: PF4RunTime::ZData::FindComponents (944 bytes)
int PF4RunTime::ZData::FindComponents(const PF4::ZLocation &kSource, int *pList, int iMax, float fMaxDistance) {
    if (kSource.Component() == -1)
        return 0;
    int aStack[100];
    float rsqr = fMaxDistance * fMaxDistance;
    int *aStackPtr = aStack;
    memset(m_pComponentVisited, 0, m_iComponentVisitedSize * sizeof(unsigned int));
    *aStackPtr++ = kSource.Component();
    int iFound = 0;
    while (aStackPtr != aStack) {
        int iComp = *--aStackPtr;
        *pList++ = iComp;
        iFound++;
        if (iFound >= iMax)
            return iFound;
        m_pComponentVisited[iComp >> COMPONENT_VISITED_WORD_SHIFT] |= 1 << (iComp & COMPONENT_VISITED_WORD_MASK);
        for (int c = 0; c < m_pComponents[iComp].m_Corners; c++) {
            int iCorner = m_pComponents[iComp].m_FirstCorner + c;
            int iNeighbour = m_pCorners[iCorner].m_iComponent;
            if (iNeighbour == -1)
                continue;
            if (iNeighbour < 0)
                iNeighbour = -2 - iNeighbour;
            if (m_pComponentVisited[iNeighbour >> COMPONENT_VISITED_WORD_SHIFT] & (1 << (iNeighbour & COMPONENT_VISITED_WORD_MASK)))
                continue;
            int v1 = m_pCorners[iCorner].m_iVertex;
            int v2 = m_pCorners[m_pComponents[iComp].m_FirstCorner + (c + 1) % m_pComponents[iComp].m_Corners].m_iVertex;
            ZVector2f p1 = m_pVertices[v1].m_kPos;
            ZVector2f p2 = m_pVertices[v2].m_kPos;
            ZVector2f dp = p2 - p1;
            ZVector2f s(kSource.m_vPos[0], kSource.m_vPos[2]);
            if ((p1 - s).LengthSquared() > rsqr && (p2 - s).LengthSquared() > rsqr) {
                float t = (dp * (s - p1)) / dp.LengthSquared();
                if (t <= 0.0f || t >= 1.0f)
                    continue;
                if (((p1 + dp * t) - s).LengthSquared() > rsqr)
                    continue;
            }
            if (aStackPtr - aStack < 100)
                *aStackPtr++ = iNeighbour;
        }
    }
    return iFound;
}

// 0x001740cc: PF4RunTime::ZData::GetMetaId (16 bytes)
int PF4RunTime::ZData::GetMetaId() {
    return ++m_iMetaId;
}

// 0x001740dc: PF4RunTime::ZData::RemapDoorRefs (100 bytes)
void PF4RunTime::ZData::RemapDoorRefs(unsigned int *pRemaps, unsigned int lNrPackedGeoms) {
    for (int i = 0; i < m_iLinkCount; i++) {
#if !defined(OPENBLOOD_TARGET_PS2)
        if (!m_pLinks[i].m_rDoorController)
            continue;
#endif
        if (m_pLinks[i].m_rDoorController < lNrPackedGeoms)
            m_pLinks[i].m_rDoorController = pRemaps[m_pLinks[i].m_rDoorController - 1];
    }
}

// 0x00174140: PF4::ZPath::GetRef (48 bytes)
PF4::ZDataRef PF4::ZPath::GetRef(int lVert) const {
    ZDataRef *pRef = m_PathIdx + lVert;
    return *pRef;
}

// 0x0043f4e0: PF4RunTime::ZOpenNodeList::ResetUsedNodeData (156 bytes)
void PF4RunTime::ZOpenNodeList::ResetUsedNodeData() {
    int i;
    for (i = 0; i < m_iOpenNodeCount; i++)
        m_pNodeData[m_aList[i].iNode].iOpenNode = -1;
    for (i = 0; i < m_iClosedNodeCount; i++)
        m_pNodeData[m_aList[MAX_OPEN_NODES - 1 - i].iNode].iOpenNode = -1;
    m_iOpenNodeCount = 0;
    m_iClosedNodeCount = 0;
}

// 0x0043f57c: PF4RunTime::ZOpenNodeList::SetNodeData (176 bytes)
void PF4RunTime::ZOpenNodeList::SetNodeData(ZNodeData *pNodeData, int iNodeCount) {
    m_pNodeData = pNodeData;
    m_iNodeCount = iNodeCount;
    memset(pNodeData, 0, iNodeCount * sizeof(ZNodeData));
    for (int i = 0; i < m_iNodeCount; i++)
        m_pNodeData[i].iOpenNode = -1;
    memset(m_aList, 0, sizeof(m_aList));
    for (int c = 0; c < MAX_OPEN_NODES; c++) {
        m_aList[c].iParent = -1;
        m_aList[c].iNode = -1;
    }
    m_iOpenNodeCount = 0;
    m_iClosedNodeCount = 0;
}

// 0x0043f62c: PF4RunTime::ZOpenNodeList::DecreaseKey (424 bytes)
void PF4RunTime::ZOpenNodeList::DecreaseKey(int iParent, int iNode, int iLinkIndex, ZIndex iGate1, ZIndex iGate2,
    float key, float cost) {
    if (m_pNodeData[iNode].iOpenNode == -1) {
        m_aList[m_iOpenNodeCount].iNode = iNode;
        m_aList[m_iOpenNodeCount].bVisited = false;
        m_pNodeData[iNode].iOpenNode = m_iOpenNodeCount;
        m_iOpenNodeCount++;
    } else if (m_aList[m_pNodeData[iNode].iOpenNode].fKey <= key) {
        return;
    }
    int iOpenNode = m_pNodeData[iNode].iOpenNode;
    m_aList[iOpenNode].fKey = key;
    m_aList[iOpenNode].fCost = cost;
    m_aList[iOpenNode].iParent = iParent;
    m_aList[iOpenNode].iLinkIndex = iLinkIndex;
    m_aList[iOpenNode].iGate[0] = iGate1;
    m_aList[iOpenNode].iGate[1] = iGate2;
    while (iOpenNode != 0) {
        int iOpenNodeParent = (iOpenNode - 1) >> 1;
        if (m_aList[iOpenNodeParent].fKey < m_aList[iOpenNode].fKey)
            break;
        Swap(iOpenNodeParent, iOpenNode);
        iOpenNode = iOpenNodeParent;
    }
}

// 0x0043f7d4: PF4RunTime::ZOpenNodeList::ExtractMin (540 bytes)
int PF4RunTime::ZOpenNodeList::ExtractMin() {
    if (m_iOpenNodeCount == 0)
        return -1;
    int iNode = m_aList[0].iNode;
    m_iClosedNodeCount++;
    m_iOpenNodeCount--;
    m_aList[MAX_OPEN_NODES - m_iClosedNodeCount] = m_aList[0];
    m_pNodeData[m_aList[0].iNode].iOpenNode = MAX_OPEN_NODES - m_iClosedNodeCount;
    if (m_iOpenNodeCount != 0) {
        m_aList[0] = m_aList[m_iOpenNodeCount];
        m_pNodeData[m_aList[0].iNode].iOpenNode = 0;
    }
    int id = 0;
    for (;;) {
        int left = id * 2 + 1;
        int right = id * 2 + 2;
        if (left >= m_iOpenNodeCount)
            break;
        int minn = left;
        if (right < m_iOpenNodeCount && m_aList[right].fKey < m_aList[minn].fKey)
            minn = right;
        if (m_aList[id].fKey <= m_aList[minn].fKey)
            break;
        m_pNodeData[m_aList[minn].iNode].iOpenNode = id;
        m_pNodeData[m_aList[id].iNode].iOpenNode = minn;
        ZOpenNode tmp = m_aList[minn];
        m_aList[minn] = m_aList[id];
        m_aList[id] = tmp;
        id = minn;
    }
    return iNode;
}

// 0x0043f9f0: PF4RunTime::ZData::GraphCount (8 bytes)
int PF4RunTime::ZData::GraphCount() {
    return m_iGraphCount;
}

// 0x0043f9f8: PF4RunTime::ZData::HasObstacles (12 bytes)
bool PF4RunTime::ZData::HasObstacles() {
    return m_ObstacleCount > 0;
}

