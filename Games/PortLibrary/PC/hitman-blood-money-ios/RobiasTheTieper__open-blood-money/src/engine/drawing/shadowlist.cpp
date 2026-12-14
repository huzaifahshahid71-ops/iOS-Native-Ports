#include "engine/system/_ps2/dot.h"
#include "engine/drawing/shadowlist.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/system/abs.h"
#include "engine/drawing/old/zolddrawarray.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/geomsbase/zenvironment.h"
#include "engine/geomsextend/ziklnkobj.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zmath.h"

// 0x001384fc: PlaneBoxOverlap (192 bytes)
bool PlaneBoxOverlap(float *normal, float d, float *maxbox) {
    V3 vmin;
    V3 vmax;
    int q;
    for (q = 0; q < 3; q++) {
        if (normal[q] > 0.0f) {
            vmin[q] = -maxbox[q];
            vmax[q] = maxbox[q];
        } else {
            vmin[q] = maxbox[q];
            vmax[q] = -maxbox[q];
        }
    }
    if (ZDot(normal, vmin) + d > 0.0f) {
        return false;
    }
    return ZDot(normal, vmax) + d >= 0.0f;
}

// Separating-axis triangle/box overlap. Each AXISTEST projects the triangle
// vertices onto one cross-product axis of a triangle edge with a box axis and
// compares the projection interval against the box extent along that axis.
#define AXISTEST_X01(a, b, fa, fb) \
    p0 = a * v0[1] - b * v0[2]; \
    p2 = a * v2[1] - b * v2[2]; \
    if (p0 < p2) { \
        min = p0; \
        max = p2; \
    } else { \
        min = p2; \
        max = p0; \
    } \
    rad = fa * pSize[1] + fb * pSize[2]; \
    if (min > rad || max < -rad) { \
        return false; \
    }

#define AXISTEST_X2(a, b, fa, fb) \
    p0 = a * v0[1] - b * v0[2]; \
    p1 = a * v1[1] - b * v1[2]; \
    if (p0 < p1) { \
        min = p0; \
        max = p1; \
    } else { \
        min = p1; \
        max = p0; \
    } \
    rad = fa * pSize[1] + fb * pSize[2]; \
    if (min > rad || max < -rad) { \
        return false; \
    }

#define AXISTEST_Y02(a, b, fa, fb) \
    p0 = -a * v0[0] + b * v0[2]; \
    p2 = -a * v2[0] + b * v2[2]; \
    if (p0 < p2) { \
        min = p0; \
        max = p2; \
    } else { \
        min = p2; \
        max = p0; \
    } \
    rad = fa * pSize[0] + fb * pSize[2]; \
    if (min > rad || max < -rad) { \
        return false; \
    }

#define AXISTEST_Y1(a, b, fa, fb) \
    p0 = -a * v0[0] + b * v0[2]; \
    p1 = -a * v1[0] + b * v1[2]; \
    if (p0 < p1) { \
        min = p0; \
        max = p1; \
    } else { \
        min = p1; \
        max = p0; \
    } \
    rad = fa * pSize[0] + fb * pSize[2]; \
    if (min > rad || max < -rad) { \
        return false; \
    }

#define AXISTEST_Z12(a, b, fa, fb) \
    p1 = a * v1[0] - b * v1[1]; \
    p2 = a * v2[0] - b * v2[1]; \
    if (p2 < p1) { \
        min = p2; \
        max = p1; \
    } else { \
        min = p1; \
        max = p2; \
    } \
    rad = fa * pSize[0] + fb * pSize[1]; \
    if (min > rad || max < -rad) { \
        return false; \
    }

#define AXISTEST_Z0(a, b, fa, fb) \
    p0 = a * v0[0] - b * v0[1]; \
    p1 = a * v1[0] - b * v1[1]; \
    if (p0 < p1) { \
        min = p0; \
        max = p1; \
    } else { \
        min = p1; \
        max = p0; \
    } \
    rad = fa * pSize[0] + fb * pSize[1]; \
    if (min > rad || max < -rad) { \
        return false; \
    }

#define FINDMINMAX(x0, x1, x2, min, max) \
    min = max = x0; \
    if (x1 < min) { \
        min = x1; \
    } \
    if (x1 > max) { \
        max = x1; \
    } \
    if (x2 < min) { \
        min = x2; \
    } \
    if (x2 > max) { \
        max = x2; \
    }

// 0x001385bc: TriangleAABBOverlap (1148 bytes)
bool TriangleAABBOverlap(float *pSize, float *v0, float *v1, float *v2) {
    float min;
    float max;
    float d;
    float p0;
    float p1;
    float p2;
    float rad;
    V3 normal;
    V3 e0;
    V3 e1;
    V3 e2;
    float fex;
    float fey;
    float fez;

    vsub(e0, v1, v0);
    vsub(e1, v2, v1);
    vsub(e2, v0, v2);

    fex = ZAbs(e0[0]);
    fey = ZAbs(e0[1]);
    fez = ZAbs(e0[2]);
    AXISTEST_X01(e0[2], e0[1], fez, fey);
    AXISTEST_Y02(e0[2], e0[0], fez, fex);
    AXISTEST_Z12(e0[1], e0[0], fey, fex);

    fex = ZAbs(e1[0]);
    fey = ZAbs(e1[1]);
    fez = ZAbs(e1[2]);
    AXISTEST_X01(e1[2], e1[1], fez, fey);
    AXISTEST_Y02(e1[2], e1[0], fez, fex);
    AXISTEST_Z0(e1[1], e1[0], fey, fex);

    fex = ZAbs(e2[0]);
    fey = ZAbs(e2[1]);
    fez = ZAbs(e2[2]);
    AXISTEST_X2(e2[2], e2[1], fez, fey);
    AXISTEST_Y1(e2[2], e2[0], fez, fex);
    AXISTEST_Z12(e2[1], e2[0], fey, fex);

    FINDMINMAX(v0[0], v1[0], v2[0], min, max);
    if (min > pSize[0] || max < -pSize[0]) {
        return false;
    }
    FINDMINMAX(v0[1], v1[1], v2[1], min, max);
    if (min > pSize[1] || max < -pSize[1]) {
        return false;
    }
    FINDMINMAX(v0[2], v1[2], v2[2], min, max);
    if (min > pSize[2] || max < -pSize[2]) {
        return false;
    }

    vcross(normal, e0, e1);
    d = -ZDot(normal, v0);
    return PlaneBoxOverlap(normal, d, pSize) != 0;
}

static const uint32 SHADOW_LIST_RECEIVERS_OFFSET = 0x1000;
static const uint32 SHADOW_LIST_CASTERS_OFFSET = 0x1200;

// 0x00138a38: ZShadowListBuild::Init (44 bytes)
void ZShadowListBuild::Init(void *pxCompiled, int lBufferSize) {
    uint8 *pBuffer = static_cast<uint8 *>(pxCompiled);
    m_lNumSets = 0;
    m_paCasters = reinterpret_cast<const ZBaseGeom **>(pBuffer + SHADOW_LIST_CASTERS_OFFSET);
    m_pxStore = pBuffer + sizeof(int);
    m_paReceivers = reinterpret_cast<const ZBaseGeom **>(pBuffer + SHADOW_LIST_RECEIVERS_OFFSET);
    m_pxEnd = pBuffer + lBufferSize;
    m_pxCompiled = pBuffer;
}

// 0x00138a64: ZShadowListBuild::NewSetBegin (72 bytes)
bool ZShadowListBuild::NewSetBegin(const ZBaseGeom *pLight) {
    if (m_pxStore + sizeof(SetHeader) > m_pxEnd) {
        return false;
    }
    SetHeader *pHeader = reinterpret_cast<SetHeader *>(m_pxStore);
    m_pSetHeader = pHeader;
    pHeader->pLight = pLight;
    pHeader->pNext = 0;
    m_pxStore += sizeof(SetHeader);
    m_pSetHeader->lNumCasters = 0;
    m_lNumSets++;
    return true;
}

// 0x00138aac: ZShadowListBuild::NewSetEnd (52 bytes)
void ZShadowListBuild::NewSetEnd() {
    if (m_pSetHeader->lNumCasters == 0) {
        m_pxStore -= sizeof(SetHeader);
        m_lNumSets--;
    } else {
        m_pSetHeader->pNext = reinterpret_cast<SetHeader *>(m_pxStore);
    }
}

// 0x00138ae0: ZShadowListBuild::NewCasterBegin (72 bytes)
bool ZShadowListBuild::NewCasterBegin(const ZBaseGeom *pCaster) {
    if (m_pxStore + sizeof(CasterHeader) > m_pxEnd) {
        return false;
    }
    CasterHeader *pHeader = reinterpret_cast<CasterHeader *>(m_pxStore);
    m_pxStore += sizeof(CasterHeader);
    m_pRecStore = reinterpret_cast<const ZBaseGeom **>(m_pxStore);
    m_pSetHeader->lNumCasters++;
    pHeader->pCaster = pCaster;
    m_pCasterHeader = pHeader;
    pHeader->lNumReceivers = 0;
    return true;
}

// 0x00138b28: ZShadowListBuild::RegisterReceiver (68 bytes)
void ZShadowListBuild::RegisterReceiver(const ZBaseGeom *pReceiver) {
    if (m_pxStore < m_pxEnd) {
        m_pxStore += sizeof(const ZBaseGeom *);
        m_pRecStore[m_pCasterHeader->lNumReceivers++] = pReceiver;
    }
}

// 0x00138b6c: ZShadowListBuild::Compile (16 bytes)
void ZShadowListBuild::Compile() {
    *reinterpret_cast<int *>(m_pxCompiled) = m_lNumSets;
}

// 0x00138b7c: ZShadowListBuild::ProcessEnvironment (1164 bytes)
void ZShadowListBuild::ProcessEnvironment() {
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it;
    for (it = m_pDrawBase->m_ActiveBoneGeoms.begin(); it != m_pDrawBase->m_ActiveBoneGeoms.end(); it++) {
        ZGeomDrawEntry *pGeomDrawEntry = *it;
        ZBaseGeom *pCasterGeom = pGeomDrawEntry->m_pBaseGeom;
        if (!IsGeomType<ZIKLNKOBJ>(pCasterGeom)) {
            continue;
        }
        if (!ValidateCaster(pCasterGeom)) {
            continue;
        }
        if (!(pCasterGeom->m_lControl & BASEGEOM_InDrawList)) {
            continue;
        }
        V3 vCasterCen;
        pCasterGeom->GetCen(vCasterCen);
        pCasterGeom->GetRootPoint(vCasterCen);
        V3 vCasterSize;
        pCasterGeom->GetSize(vCasterSize);
        char szDebugText[128];
        ZBaseGeom *pDynamicParent = pCasterGeom->GetDynamicParent();
        if (!pDynamicParent) {
            continue;
        }
        ZBaseGeomRoomList *pRoomList = pDynamicParent->GetRoomListPtr();
        if (!pRoomList) {
            continue;
        }
        ZROOM *pRoom = 0;
        if (pRoomList->m_cNrRooms > 0) {
            pRoom = pRoomList->GetRoom(0);
        }
        if (!pRoom) {
            continue;
        }
        ZBaseGeom *pEnviLight = pRoom->m_pEnvironment;
        if (!pEnviLight) {
            continue;
        }
        int lNumRooms = pRoomList->m_cNrRooms;
        pEnviLight = static_cast<ZENVIRONMENT *>(pEnviLight->m_pExtraGeom)->GetCharacterShadow()->m_pBaseGeom;
        bool bReady = false;
        if (lNumRooms > 0) {
            if (pEnviLight->m_lControl & BASEGEOM_CastShadow) {
                if (NewSetBegin(pEnviLight)) {
                    if (NewCasterBegin(pCasterGeom)) {
                        bReady = true;
                    } else {
                        NewSetEnd();
                    }
                }
            }
        }
        if (!bReady) {
            continue;
        }
        for (int iRoom = 0; iRoom < lNumRooms; iRoom++) {
            pRoom = pDynamicParent->GetRoomListPtr()->GetRoom(iRoom);
            M33 m;
            ZBaseGeom *apBaseGeoms[1000];
            V3 vDir;
            V3 vSize;
            V3 vCen;
            V3 vOffset;
            pEnviLight->GetMat(m);
            v3copy(vSize, vCasterSize);
            v3copy(vDir, pEnviLight->m_mMat);
            vSize[2] = vCasterSize[2] / ZAbs(vDir[1]) * 1.6f;
            vscalar(vOffset, vDir, vSize[2] - 50.0f);
            vadd(vCen, vCasterCen, vOffset);
            pRoom->GetLocalMatPos(m, vCen);
            uint32 lNumHits = ZCollisionBase::s_pCollisionBase->GetGeomsInBoxLocal(apBaseGeoms, &apBaseGeoms[1000], pRoom, GT_StdObjs, m, vCen, vSize, -1, true, false, true);
            for (uint32 iHit = 0; iHit < lNumHits; iHit++) {
                ZBaseGeom *pReceiver = apBaseGeoms[iHit];
                const uint32 lReceiverMask = BASEGEOM_ReceiveShadow | BASEGEOM_InDrawList;
                if ((pReceiver->m_lControl & lReceiverMask) != lReceiverMask) {
                    continue;
                }
                if (!ValidateReceiver(pReceiver)) {
                    continue;
                }
                RegisterReceiver(pReceiver);
            }
        }
        if (m_pCasterHeader->lNumReceivers == 0) {
            m_pxStore -= sizeof(CasterHeader);
            m_pSetHeader->lNumCasters--;
        }
        NewSetEnd();
    }
}

// 0x00139008: ZShadowListUser::Init (16 bytes)
void ZShadowListUser::Init(void *pxData) {
    m_pxData = static_cast<uint8 *>(pxData);
    m_pxWork = m_pxData + sizeof(int);
}

// 0x00139018: ZShadowListUser::GetNumSets (12 bytes)
int ZShadowListUser::GetNumSets() {
    return *reinterpret_cast<int *>(m_pxData);
}

// 0x00139024: ZShadowListUser::GetSetHeader (16 bytes)
SetHeader *ZShadowListUser::GetSetHeader() {
    SetHeader *pHeader = reinterpret_cast<SetHeader *>(m_pxWork);
    m_pxWork += sizeof(SetHeader);
    return pHeader;
}

// 0x00139034: ZShadowListUser::GetCasterHeader (16 bytes)
CasterHeader *ZShadowListUser::GetCasterHeader() {
    CasterHeader *pHeader = reinterpret_cast<CasterHeader *>(m_pxWork);
    m_pxWork += sizeof(CasterHeader);
    return pHeader;
}

// 0x00139044: ZShadowListUser::GetReceiverBase (20 bytes)
const ZBaseGeom **ZShadowListUser::GetReceiverBase(int nReceivers) {
    const ZBaseGeom **pReceivers = reinterpret_cast<const ZBaseGeom **>(m_pxWork);
    m_pxWork += nReceivers * sizeof(const ZBaseGeom *);
    return pReceivers;
}

// 0x0043b774: ZShadowListBuild::ValidateCaster (56 bytes)
bool ZShadowListBuild::ValidateCaster(const ZBaseGeom *pCaster) const {
    return IDraw::Instance().ValidateCaster(pCaster);
}

// 0x0043b7ac: ZShadowListBuild::ValidateReceiver (56 bytes)
bool ZShadowListBuild::ValidateReceiver(const ZBaseGeom *pReceiver) const {
    return IDraw::Instance().ValidateReceiver(pReceiver);
}

