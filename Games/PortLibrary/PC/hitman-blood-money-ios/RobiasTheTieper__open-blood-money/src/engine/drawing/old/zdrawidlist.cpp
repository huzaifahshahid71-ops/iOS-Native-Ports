#include "engine/drawing/old/zdrawidlist.h"
#include "engine/system/_ps2/prefetch.h"
#include "engine/system/_ps2/mmi.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/abs.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "openblood/crt.h"

static inline int32 FindEntry(const ZStackArray<64, ZGeomViewEntry *> *pEntries, ZGeomViewEntry *const &rEntry) {
    for (uint32 i = 0; i != pEntries->m_lNrEntries; i++) {
        if (pEntries->m_Array[i] == rEntry) {
            return i;
        }
    }
    return -1;
}

// 0x0026e9c4: ZOldDrawIdList::ZOldDrawIdList (100 bytes)
ZOldDrawIdList::ZOldDrawIdList() {
    m_lType = BASE;
    memset(m_DrawIdStatus, 0, sizeof(m_DrawIdStatus));
    memset(m_RemStatus, 0, sizeof(m_RemStatus));
    m_lLastUpdateFrame = 0;
    m_lDrawIdIndex = 0xffffffff;
    m_pViewEntry = 0;
}

// 0x0026ea8c: ZOldDrawIdList::~ZOldDrawIdList (16 bytes)
ZOldDrawIdList::~ZOldDrawIdList() {}

// 0x0026eaac: ZOldDrawIdList::Reset (68 bytes)
void ZOldDrawIdList::Reset() {
    memset(m_DrawIdStatus, 0, sizeof(m_DrawIdStatus));
    memset(m_RemStatus, 0, sizeof(m_RemStatus));
    m_lLastUpdateFrame = 0;
}

// 0x0026eaf0: ZOldDrawIdList::BeginVisible (88 bytes)
void ZOldDrawIdList::BeginVisible() {
    if (Valid()) {
        GetGeomViewEntry()->DrawEntry()->m_pBaseGeom->m_lControl |= BASEGEOM_NoDraw;
    }
}

// 0x0026eb48: ZOldDrawIdList::EndVisible (92 bytes)
void ZOldDrawIdList::EndVisible() {
    if (Valid()) {
        GetGeomViewEntry()->DrawEntry()->m_pBaseGeom->m_lControl &= ~BASEGEOM_NoDraw;
    }
}

// 0x0026eba4: ZOldDrawIdList::FrameUpdate (104 bytes)
void ZOldDrawIdList::FrameUpdate() {
    uint32 lFrameCount = g_pSysInterface->m_lFrameCount;
    if (m_lLastUpdateFrame != lFrameCount) {
        m_lLastUpdateFrame = lFrameCount;
        memcpy(m_RemStatus, m_DrawIdStatus, sizeof(m_RemStatus));
        memset(m_DrawIdStatus, 0, sizeof(m_DrawIdStatus));
    }
}

// 0x0026ec0c: ZOldDrawIdList::GetGeomViewEntry (32 bytes)
ZGeomViewEntry *ZOldDrawIdList::GetGeomViewEntry() const {
    ZOldViewEntry *pViewEntry = m_pViewEntry;
    if (!pViewEntry) {
        return 0;
    }
    return pViewEntry->m_lType == DT_GEOM ? static_cast<ZGeomViewEntry *>(pViewEntry) : 0;
}

// 0x0026ec2c: ZOldDrawIdList::FindNextDiff (408 bytes)
int64 ZOldDrawIdList::FindNextDiff() {
    uint128 *base1 = static_cast<uint128 *>(const_cast<void *>(m_pPtr1)) + m_quadnum;
    uint128 *base2 = static_cast<uint128 *>(const_cast<void *>(m_pPtr2)) + m_quadnum;
    uint128 quad1 = *base1;
    uint128 quad2 = *base2;
    uint64 lowstring;
    uint64 highstring;
    if (m_bitnum >= 64) {
        lowstring = 0xffffffffffffffffULL;
        highstring = ((uint64)1 << (m_bitnum - 64)) - 1;
    } else {
        lowstring = ((uint64)1 << m_bitnum) - 1;
        highstring = 0;
    }
    quad1 = ZPor(ZPcpyld(highstring, lowstring), quad1);
    quad2 = ZPor(ZPcpyld(highstring, lowstring), quad2);
    uint64 tst64 = 0xffffffffffffffffULL;
    while (m_quadnum < m_stopquad && tst64 == 0xffffffffffffffffULL) {
        ZPrefetchPointer(base1 + 4);
        ZPrefetchPointer(base2 + 4);
        uint128 equal = ZPceqh(quad1, quad2);
        tst64 = ZPpacb(equal, equal);
        if (tst64 == 0xffffffffffffffffULL) {
            base1++;
            base2++;
            m_quadnum++;
            quad1 = *base1;
            quad2 = *base2;
        }
    }
    if (m_quadnum == m_stopquad) {
        return -1;
    }
    uint128 res = ZPxor(quad1, quad2);
    m_bitnum = 0;
    uint64 dword = res;
    ZMovz(m_bitnum, 64, dword);
    uint64 lShift = 32;
    uint64 mask = 0xffffffffULL;
    uint64 lHigh = ZPcpyud(res);
    ZMovz(dword, lHigh, dword);
    do {
        if (!(dword & mask)) {
            m_bitnum += lShift;
            dword >>= lShift;
        }
        lShift >>= 1;
        mask >>= lShift;
    } while (lShift != 0);
    int64 lPosition = m_quadnum * 128 + m_bitnum;
    ZMovz(lPosition, -1, (lPosition - m_nbits) >> 63);
    m_bitnum++;
    m_quadnum += m_bitnum >> 7;
    m_bitnum &= 0x7f;
    return lPosition;
}

// 0x0026edc4: ZOldDrawIdList::InitDiffFinder (60 bytes)
void ZOldDrawIdList::InitDiffFinder() {
    const void *pPtr1 = m_DrawIdStatus;
    uint64 nbits = 4096;
    const void *pPtr2 = m_RemStatus;
    ZPrefetch(pPtr1);
    ZPrefetch(pPtr2);
    m_pPtr1 = pPtr1;
    m_pPtr2 = pPtr2;
    m_nbits = nbits;
    m_quadnum = 0;
    m_bitnum = 0;
    m_stopquad = nbits >> 7;
}

// 0x0026ee00: ZOldDrawIdList::AddActivePrimitiveInstances (296 bytes)
void ZOldDrawIdList::AddActivePrimitiveInstances(ZSortEntryControler *pEnterControler, ZOldViewBase *pViewBase, ZGeomViewEntry *pGeomViewEntry) const {
    ZGEOM *pGeom = pGeomViewEntry->DrawEntry()->m_pBaseGeom->m_pExtraGeom;
    if (pGeom->WantViewPrimHideUnhideRequest()) {
        bool bFirstPersonCamera = (static_cast<ZCameraDrawEntry *>(pGeomViewEntry->m_pCameraViewEntry->m_pDrawEntry)->m_pCamera->CameraCon & CAMERA_FIRST_PERSON) != 0;
        for (ZPrimInstViewEntry *pPrim = pGeomViewEntry->m_pFirstPrim; pPrim; pPrim = pPrim->m_pNextGeomPrim) {
            const SPrimDrawSetup *pSetup = static_cast<const SPrimDrawSetup *>(static_cast<ZPrimInstDrawEntry *>(pPrim->m_pDrawEntry)->m_pPrimDrawEntry->m_pPrim);
            if (!pGeom->WantViewPrimHide(pSetup->lLODControl, bFirstPersonCamera)) {
                pViewBase->GetEnterEntry(pEnterControler, pPrim, m_lDrawIdIndex);
            }
        }
    } else {
        for (ZPrimInstViewEntry *pPrim = pGeomViewEntry->m_pFirstPrim; pPrim; pPrim = pPrim->m_pNextGeomPrim) {
            const SPrimDrawSetup *pSetup = static_cast<const SPrimDrawSetup *>(static_cast<ZPrimInstDrawEntry *>(pPrim->m_pDrawEntry)->m_pPrimDrawEntry->m_pPrim);
            if (!(pSetup->lDrawMode & PRIMDRAWMODE_SKIP_VIEW)) {
                pViewBase->GetEnterEntry(pEnterControler, pPrim, m_lDrawIdIndex);
            }
        }
    }
}

// 0x0026ef28: ZOldDrawIdList::GetIdStatus (84 bytes)
ZOldDrawIdList::GEOMSTATUS ZOldDrawIdList::GetIdStatus(uint16 lDrawEntryId) const {
    uint32 lIndex = lDrawEntryId >> 3;
    uint32 lMask = 1 << (lDrawEntryId & 7);
    uint32 lStatus = lMask & m_DrawIdStatus[lIndex];
    uint32 lRemStatus = lMask & m_RemStatus[lIndex];
    if (!lStatus && !lRemStatus) {
        return INVALID;
    }
    if (lStatus && !lRemStatus) {
        return ENTER;
    }
    if (!lStatus && lRemStatus) {
        return LEAVE;
    }
    if (lStatus && lRemStatus) {
        return NORMAL;
    }
    return INVALID;
}

// 0x0026ef7c: ZOldDrawIdList::Enter (76 bytes)
void ZOldDrawIdList::Enter(ZGeomViewEntry *pGeomViewEntry) {
    if (m_lDrawIdIndex != 0xf) {
        pGeomViewEntry->m_lGeomViewControl |= 4;
    }
    uint16 lDrawId = pGeomViewEntry->DrawEntry()->m_pBaseGeom->m_lDrawId;
    uint8 *pStatus = &m_DrawIdStatus[lDrawId >> 3];
    *pStatus |= 1 << (lDrawId & 7);
}

// 0x0026efc8: ZOldDrawIdList::Leave (64 bytes)
void ZOldDrawIdList::Leave(ZGeomViewEntry *pGeomViewEntry) {
    uint16 lDrawId = pGeomViewEntry->DrawEntry()->m_pBaseGeom->m_lDrawId;
    uint32 lByte = lDrawId >> 3;
    uint32 lBit = 1 << (lDrawId & 7);
    uint8 *pRemStatus = &m_RemStatus[lByte];
    *pRemStatus &= ~lBit;
    m_DrawIdStatus[lByte] &= ~lBit;
}

// 0x0026f008: ZOldDrawIdList::ForceReenter (60 bytes)
void ZOldDrawIdList::ForceReenter(uint16 lDrawEntryId) {
    uint32 lByte = lDrawEntryId >> 3;
    uint32 lBit = 1 << (lDrawEntryId & 7);
    uint8 *pRemStatus = &m_RemStatus[lByte];
    if (m_DrawIdStatus[lByte] & lBit) {
        *pRemStatus &= ~lBit;
    }
}

// 0x0026f044: ZOldDrawIdListMirror::FrameUpdate (20 bytes)
void ZOldDrawIdListMirror::FrameUpdate() {
    ZOldDrawIdList::FrameUpdate();
}

// 0x0026f058: ZOldDrawIdListMirror::ZOldDrawIdListMirror (112 bytes)
// 0x0026f0c8: ZOldDrawIdListMirror::ZOldDrawIdListMirror (112 bytes)
ZOldDrawIdListMirror::ZOldDrawIdListMirror() {
    m_bVisible = false;
    m_lType = MIRROR;
    m_bOnlyCurrentRoom = false;
    v4reset(m_MirrorPlane);
    mreset(m_MirrorCameraToRoot.m0[0]);
    vreset(m_MirrorCameraToRoot.p0);
}

// 0x0026f138: ZOldDrawIdListMirror::Valid (68 bytes)
bool ZOldDrawIdListMirror::Valid() const {
    ZGeomViewEntry *pGeomViewEntry = GetGeomViewEntry();
    if (pGeomViewEntry && pGeomViewEntry->DrawEntry()->m_pBaseGeom) {
        return true;
    }
    return false;
}

// 0x0026f17c: ZOldDrawIdListMirror::SetViewEntry (176 bytes)
void ZOldDrawIdListMirror::SetViewEntry(ZOldViewEntry *pViewEntry) {
    ZOldDrawIdList::SetViewEntry(pViewEntry);
    ZGeomViewEntry *pGeomViewEntry = GetGeomViewEntry();
    ZGeomDrawEntry *pGeomDrawEntry = pGeomViewEntry->DrawEntry();
    ZActivePrimInstance *pActivePrimInstances = pGeomDrawEntry->m_pActivePrimInstances;
    m_bOnlyCurrentRoom = false;
    for (uint32 a = 0; a != pGeomDrawEntry->m_lNrActivePrimInstances; a++) {
        const SPrimDrawSetup *pPrimDrawSetup = static_cast<const SPrimDrawSetup *>(pActivePrimInstances[a].m_pPrim);
        const SPrimHeaderStripMirror *pPrimHeaderStripMirror = static_cast<const SPrimHeaderStripMirror *>(g_pRenderDll->m_pPrimControl->GetPrimData(pPrimDrawSetup->lTempHeader));
        if (pPrimHeaderStripMirror->m_bOnlyCurrentRoom) {
            m_bOnlyCurrentRoom = true;
        }
    }
}

// 0x0026f22c: ZOldDrawIdListMirror::AddActivePrimitiveInstances (252 bytes)
void ZOldDrawIdListMirror::AddActivePrimitiveInstances(ZSortEntryControler *pEnterControler, ZOldViewBase *pViewBase, ZGeomViewEntry *pGeomViewEntry) const {
    ZGEOM *pGeom = pGeomViewEntry->DrawEntry()->m_pBaseGeom->m_pExtraGeom;
    if (pGeom->WantViewPrimHideUnhideRequest()) {
        for (ZPrimInstViewEntry *pPrim = pGeomViewEntry->m_pFirstPrim; pPrim; pPrim = pPrim->m_pNextGeomPrim) {
            const SPrimDrawSetup *pSetup = static_cast<const SPrimDrawSetup *>(static_cast<ZPrimInstDrawEntry *>(pPrim->m_pDrawEntry)->m_pPrimDrawEntry->m_pPrim);
            if (!pGeom->WantViewPrimHideMirrors(pSetup->lLODControl)) {
                pViewBase->GetEnterEntry(pEnterControler, pPrim, m_lDrawIdIndex);
            }
        }
    } else {
        for (ZPrimInstViewEntry *pPrim = pGeomViewEntry->m_pFirstPrim; pPrim; pPrim = pPrim->m_pNextGeomPrim) {
            const SPrimDrawSetup *pSetup = static_cast<const SPrimDrawSetup *>(static_cast<ZPrimInstDrawEntry *>(pPrim->m_pDrawEntry)->m_pPrimDrawEntry->m_pPrim);
            if (!(pSetup->lDrawMode & PRIMDRAWMODE_SKIP_MIRROR_VIEW)) {
                pViewBase->GetEnterEntry(pEnterControler, pPrim, m_lDrawIdIndex);
            }
        }
    }
}

// 0x0026f328: ZOldDrawIdListMirror::GetMirrorPlane (40 bytes)
void ZOldDrawIdListMirror::GetMirrorPlane(float *vMirrorPlane) const {
    const float *pPlane = m_MirrorPlane;
    float fA = pPlane[0];
    float fB = pPlane[1];
    float fC = pPlane[2];
    float fD = pPlane[3];
    vMirrorPlane[0] = fA;
    vMirrorPlane[1] = fB;
    vMirrorPlane[2] = fC;
    vMirrorPlane[3] = fD;
}

// 0x0026f350: ZOldDrawIdListMirror::GetMirrorBound (224 bytes)
void ZOldDrawIdListMirror::GetMirrorBound(float *m0, float *p0, float *s0) {
    GetGeomViewEntry()->DrawEntry()->m_pBaseGeom->GetRootTM(m0, p0);
    V3 v0;
    GetGeomViewEntry()->DrawEntry()->m_pBaseGeom->GetCen(v0);
    vmmul(v0, m0);
    float x = p0[0] + v0[0];
    float y = p0[1] + v0[1];
    float z = p0[2] + v0[2];
    p0[0] = x;
    p0[1] = y;
    p0[2] = z;
    GetGeomViewEntry()->DrawEntry()->m_pBaseGeom->GetSize(s0);
}

// 0x0026f430: ZOldDrawIdListMirror::OneSided (108 bytes)
bool ZOldDrawIdListMirror::OneSided() {
    ZBaseGeom *pBaseGeom = GetGeomViewEntry()->DrawEntry()->m_pBaseGeom;
    const SPrimDrawSetup *pPrim = static_cast<const SPrimDrawSetup *>(g_pRenderDll->m_pPrimControl->GetPrimData(pBaseGeom->GetPrimHandle()));
    if (pPrim) {
        if (pPrim->lDrawMode & PRIMDRAWMODE_ONE_SIDED) {
            return true;
        }
    }
    return false;
}

// 0x0026f49c: ZOldDrawIdListMirror::UpdateCamera (2052 bytes)
void ZOldDrawIdListMirror::UpdateCamera(ZCameraSpace *pCameraSpace, ZCameraViewEntry *pCameraViewEntry) {
    M33 m0;
    V3 p0;
    V3 v0;
    V3 s0;
    uint32 lShortestAxis = 6;
    V2 vCorner;
    M33 m1;
    V3 p1;
    V3 PlanePos;
    V3 aBoundCorners[4];
    V3 *pBoundCorner;
    uint32 a;
    enum {
        CORNER_COMPONENTS = sizeof(V3) / sizeof(float),
        TRIANGLE_CORNERS = 3,
        TRIANGLE_FLOATS = TRIANGLE_CORNERS * CORNER_COMPONENTS,
        MAX_CLIPPED_TRIANGLES = 1024
    };
    float Triangle[TRIANGLE_FLOATS];
    float ClippedTriangles[MAX_CLIPPED_TRIANGLES * TRIANGLE_FLOATS];
    float *pClippedTrianglesEnd;
    uint32 lNrCorners;
    float *pCorners;

    GetMirrorBound(m0, p0, s0);
    if (s0[1] < s0[0]) {
        if (s0[2] < s0[1]) {
            lShortestAxis = 0;
        } else {
            lShortestAxis = 3;
        }
    } else if (s0[2] < s0[0]) {
        lShortestAxis = 0;
    }
    if (lShortestAxis) {
        v3copy(v0, m0);
        v3copy(m0, &m0[lShortestAxis]);
        v3copy(&m0[lShortestAxis], v0);
    }
    if (lShortestAxis == 6) {
        vCorner[0] = s0[2];
        vCorner[1] = s0[1];
    } else if (lShortestAxis == 3) {
        vCorner[0] = s0[0];
        vCorner[1] = s0[2];
    } else {
        v2copy(vCorner, s0);
    }
    vcross(m0, &m0[6], &m0[3]);
    pCameraViewEntry->Camera()->GetRootTM(m1, p1);
    vsub(p1, p0);
    if (0.0f < ZDot(p1, m0)) {
        if (OneSided()) {
            memset(m_Planes, 0, sizeof(m_Planes));
            m_bVisible = false;
            return;
        }
        vneg(m0);
        vneg(&m0[6]);
    }
    vaddscalar(PlanePos, p0, m0, -0.01f);
    v3copy(m_MirrorPlane, m0);
    m_MirrorPlane[3] = -ZDot(m_MirrorPlane, PlanePos);
    v3copy(pCameraSpace->m_vCameraStartPoint, PlanePos);
    vmtmul(m_MirrorCameraToRoot.p0, p1, m0);
    mmtmul(m_MirrorCameraToRoot.m0[0], m1, m0);
    vneg(m0);
    vmmul(m_MirrorCameraToRoot.p0, m0);
    mmmul(m_MirrorCameraToRoot.m0[0], m0);
    vadd(m_MirrorCameraToRoot.p0, p0);
    zmath::vset(aBoundCorners[0], vCorner[0], vCorner[1]);
    zmath::vset(aBoundCorners[1], vCorner[0], -vCorner[1]);
    zmath::vset(aBoundCorners[2], -vCorner[0], -vCorner[1]);
    zmath::vset(aBoundCorners[3], -vCorner[0], vCorner[1]);
    pBoundCorner = aBoundCorners;
    for (a = 0; a != 4; a++) {
        vmmul(*pBoundCorner, m0);
        vadd(*pBoundCorner, PlanePos);
        vsub(*pBoundCorner, m_MirrorCameraToRoot.p0);
        vmtmul(*pBoundCorner, m_MirrorCameraToRoot.m0[0]);
        ++pBoundCorner;
    }
    pClippedTrianglesEnd = ClippedTriangles;
    v3copy(Triangle, aBoundCorners[0]);
    v3copy(Triangle + CORNER_COMPONENTS, aBoundCorners[1]);
    v3copy(Triangle + 2 * CORNER_COMPONENTS, aBoundCorners[2]);
    pClippedTrianglesEnd = ClipAndGetTriangles(pClippedTrianglesEnd, pCameraSpace->GetClipPlanes(), pCameraSpace->GetNrClipPlanes(), Triangle);
    v3copy(Triangle, aBoundCorners[2]);
    v3copy(Triangle + CORNER_COMPONENTS, aBoundCorners[3]);
    v3copy(Triangle + 2 * CORNER_COMPONENTS, aBoundCorners[0]);
    pClippedTrianglesEnd = ClipAndGetTriangles(pClippedTrianglesEnd, pCameraSpace->GetClipPlanes(), pCameraSpace->GetNrClipPlanes(), Triangle);
    uint32 lNrTriangles = (pClippedTrianglesEnd - ClippedTriangles) / TRIANGLE_FLOATS;
    if (!lNrTriangles) {
        memset(m_Planes, 0, sizeof(m_Planes));
        m_bVisible = false;
        return;
    }
    m_bVisible = true;
    lNrCorners = lNrTriangles * TRIANGLE_CORNERS;
    V3 vUp = { -1.0f, 0.0f, 0.0f };
    V3 vLeft = { 0.0f, -1.0f, 0.0f };
    V3 vHorz;
    V3 vVert;
    V4 aMirrorPlanes[MIRROR_SIDE_PLANES];
    float fArealCameraSpace;
    float fArealMirrorSpace;
    pCorners = ClippedTriangles;
    for (a = 0; a != lNrCorners; a++) {
        vcross(vVert, pCorners, vUp);
        vnorm(vVert);
        vcross(vHorz, pCorners, vLeft);
        vnorm(vHorz);
        if (!a) {
            v3copy(m_Planes[MIRROR_LOWER_PLANE], vVert);
            vneg(m_Planes[MIRROR_UPPER_PLANE], vVert);
            v3copy(m_Planes[MIRROR_RIGHT_PLANE], vHorz);
            vneg(m_Planes[MIRROR_LEFT_PLANE], vHorz);
        } else {
            if (vVert[2] < m_Planes[MIRROR_LOWER_PLANE][2]) {
                v3copy(m_Planes[MIRROR_LOWER_PLANE], vVert);
            }
            if (-vVert[2] < m_Planes[MIRROR_UPPER_PLANE][2]) {
                vneg(m_Planes[MIRROR_UPPER_PLANE], vVert);
            }
            if (vHorz[2] < m_Planes[MIRROR_RIGHT_PLANE][2]) {
                v3copy(m_Planes[MIRROR_RIGHT_PLANE], vHorz);
            }
            if (-vHorz[2] < m_Planes[MIRROR_LEFT_PLANE][2]) {
                vneg(m_Planes[MIRROR_LEFT_PLANE], vHorz);
            }
        }
        pCorners += 3;
    }
    m_Planes[MIRROR_LOWER_PLANE][3] = 0.0f;
    m_Planes[MIRROR_UPPER_PLANE][3] = 0.0f;
    m_Planes[MIRROR_RIGHT_PLANE][3] = 0.0f;
    m_Planes[MIRROR_LEFT_PLANE][3] = 0.0f;
    vsub(v0, aBoundCorners[0], aBoundCorners[1]);
    vcross(aMirrorPlanes[MIRROR_LOWER_PLANE], v0, aBoundCorners[0]);
    vnorm(aMirrorPlanes[MIRROR_LOWER_PLANE]);
    vsub(v0, aBoundCorners[2], aBoundCorners[3]);
    vcross(aMirrorPlanes[MIRROR_UPPER_PLANE], v0, aBoundCorners[2]);
    vnorm(aMirrorPlanes[MIRROR_UPPER_PLANE]);
    vsub(v0, aBoundCorners[1], aBoundCorners[2]);
    vcross(aMirrorPlanes[MIRROR_RIGHT_PLANE], v0, aBoundCorners[1]);
    vnorm(aMirrorPlanes[MIRROR_RIGHT_PLANE]);
    vsub(v0, aBoundCorners[3], aBoundCorners[0]);
    vcross(aMirrorPlanes[MIRROR_LEFT_PLANE], v0, aBoundCorners[3]);
    vnorm(aMirrorPlanes[MIRROR_LEFT_PLANE]);
    aMirrorPlanes[MIRROR_LOWER_PLANE][3] = 0.0f;
    aMirrorPlanes[MIRROR_UPPER_PLANE][3] = 0.0f;
    aMirrorPlanes[MIRROR_RIGHT_PLANE][3] = 0.0f;
    aMirrorPlanes[MIRROR_LEFT_PLANE][3] = 0.0f;
    fArealCameraSpace = CalcPlanesAreal(m_Planes[0]);
    fArealMirrorSpace = CalcPlanesAreal(aMirrorPlanes[0]);
    if (fArealMirrorSpace < fArealCameraSpace) {
        memcpy(m_Planes, aMirrorPlanes, sizeof(m_Planes));
    }
}

// 0x0026fca0: ZOldDrawIdListMirror::CalcPlanesAreal (540 bytes)
float ZOldDrawIdListMirror::CalcPlanesAreal(float *pPlanes) const {
    V3 v0;
    V3 v1;
    V3 v2;
    V3 v3;
    V3 v4;
    V3 vZero;
    float fHeight;
    float fAreal;
    const V4 *pSidePlanes = reinterpret_cast<const V4 *>(pPlanes);
    vcross(v0, pSidePlanes[MIRROR_RIGHT_PLANE], pSidePlanes[MIRROR_LOWER_PLANE]);
    if (v0[2] == 0.0f) {
        return 0.0f;
    }
    vscalar(v0, 1.0f / v0[2]);
    vcross(v1, pSidePlanes[MIRROR_UPPER_PLANE], pSidePlanes[MIRROR_RIGHT_PLANE]);
    vscalar(v1, 1.0f / v1[2]);
    vcross(v2, pSidePlanes[MIRROR_LEFT_PLANE], pSidePlanes[MIRROR_UPPER_PLANE]);
    vscalar(v2, 1.0f / v2[2]);
    vcross(v3, pSidePlanes[MIRROR_LOWER_PLANE], pSidePlanes[MIRROR_LEFT_PLANE]);
    vscalar(v3, 1.0f / v3[2]);
    vreset(vZero);
    vsub(v4, v0, v1);
    fHeight = vnorm(v4);
    fAreal = PointLineDist(vZero, v4, v2) * fHeight * 0.5f;
    vsub(v4, v2, v3);
    fHeight = vnorm(v4);
    return fAreal + PointLineDist(vZero, v4, v0) * fHeight * 0.5f;
}

// 0x0026febc: ZOldDrawIdListMirror::UpdateCameraSpace (348 bytes)
bool ZOldDrawIdListMirror::UpdateCameraSpace(ZCameraSpace *pCameraSpace) const {
    ZClipPlane p0;
    ZClipPlane *pClipPlanes = pCameraSpace->m_aClipPlanes;
    mcpy(pCameraSpace->m_CameraToRoot.m0[0], m_MirrorCameraToRoot.m0[0]);
    v3copy(pCameraSpace->m_CameraToRoot.p0, m_MirrorCameraToRoot.p0);
    p0[3] = ZDot(m_MirrorCameraToRoot.p0, m_MirrorPlane) + m_MirrorPlane[3];
    vmtmul(p0, m_MirrorPlane, m_MirrorCameraToRoot.m0[0]);
    v4copy(pClipPlanes[CAMERA_CLIP_NEAR], p0);
    memcpy(pClipPlanes + CAMERA_FIRST_SIDE_PLANE, m_Planes, sizeof(m_Planes));
    if (!m_bVisible) {
        return false;
    }
    if (!m_pViewEntry) {
        return true;
    }
    ZGeomViewEntry *pGeomViewEntry = GetGeomViewEntry();
    ZGeomDrawEntry *pGeomDrawEntry = pGeomViewEntry->DrawEntry();
    ZActivePrimInstance *pActivePrimInstances = pGeomDrawEntry->m_pActivePrimInstances;
    for (uint32 a = 0; a != pGeomDrawEntry->m_lNrActivePrimInstances; a++) {
        const SPrimDrawSetup *pPrimDrawSetup = static_cast<const SPrimDrawSetup *>(pActivePrimInstances[a].m_pPrim);
        if (pPrimDrawSetup->lLODControl & pGeomViewEntry->m_lLODLevelNew) {
            return true;
        }
    }
    return false;
}

// 0x00270018: ZOldDrawIdListMirror::ClipAndGetTriangles (1012 bytes)
float *ZOldDrawIdListMirror::ClipAndGetTriangles(float *pClippedTriangles, const float *pPlanes, int iNumOfPlanes, float *pTriangle) {
    uint32 iFlags = 0;
    int iNumHidden = 0;
    while (iNumOfPlanes > 0) {
        for (int i = 0; i < 3; i++) {
            float fSign = ZDot(pPlanes, pTriangle + i * 3) + pPlanes[3];
            if (0.0f < fSign) {
                iNumHidden++;
                iFlags |= 1 << i;
            }
        }
        pPlanes += 4;
        iNumOfPlanes--;
        if (iNumHidden) {
            break;
        }
    }
    if (iNumHidden == 3) {
        return pClippedTriangles;
    }
    if (iNumHidden == 0 && iNumOfPlanes <= 0) {
        v3copy(pClippedTriangles, pTriangle);
        v3copy(pClippedTriangles + 3, pTriangle + 3);
        v3copy(pClippedTriangles + 6, pTriangle + 6);
        pClippedTriangles += 9;
    } else {
        pPlanes -= 4;
        float *p1 = pTriangle;
        float *p2 = pTriangle + 3;
        float *p3 = pTriangle + 6;
        bool bTest1 = ((iFlags >> 1) & 1) ^ 1;
        bool bTest2 = ((iFlags >> 2) & 1) ^ 1;
        if (iNumHidden == 1) {
            bTest1 = !bTest1;
            bTest2 = !bTest2;
        }
        if (bTest1) {
            p1 = p2;
            p2 = p3;
            p3 = pTriangle;
        } else if (bTest2) {
            p1 = p3;
            p3 = p2;
            p2 = pTriangle;
        }
        float fNom;
        V3 v1;
        V3 v2;
        float fT1;
        float fT2;
        float Triangle[9];
        fNom = -(ZDot(pPlanes, p1) + pPlanes[3]);
        vsub(v1, p2, p1);
        float fDot1 = ZDot(pPlanes, v1);
        vsub(v2, p3, p1);
        float fDot2 = ZDot(pPlanes, v2);
        if (ZAbs(fDot1) < 0.0001220703125f) {
            return pClippedTriangles;
        }
        if (ZAbs(fDot2) < 0.0001220703125f) {
            return pClippedTriangles;
        }
        fT1 = fNom / fDot1;
        fT2 = fNom / fDot2;
        pPlanes += 4;
        if (iNumHidden == 2) {
            v3copy(Triangle, p1);
            vaddscalar(Triangle + 3, p1, v1, fT1);
            vaddscalar(Triangle + 6, p1, v2, fT2);
            pClippedTriangles = ClipAndGetTriangles(pClippedTriangles, pPlanes, iNumOfPlanes, Triangle);
        } else {
            float Triangle1[9];
            vaddscalar(Triangle, p1, v2, fT2);
            vaddscalar(Triangle + 3, p1, v1, fT1);
            v3copy(Triangle + 6, p3);
            v3copy(Triangle1, Triangle + 3);
            v3copy(Triangle1 + 3, p2);
            v3copy(Triangle1 + 6, p3);
            pClippedTriangles = ClipAndGetTriangles(pClippedTriangles, pPlanes, iNumOfPlanes, Triangle);
            pClippedTriangles = ClipAndGetTriangles(pClippedTriangles, pPlanes, iNumOfPlanes, Triangle1);
        }
    }
    return pClippedTriangles;
}
// 0x0027040c: ZOldDrawIdListMirrorGroup::ZOldDrawIdListMirrorGroup (64 bytes)
ZOldDrawIdListMirrorGroup::ZOldDrawIdListMirrorGroup() {
    m_lMirrorGroup = 0;
    m_lType = MIRRORGROUP;
    m_ViewEntries.m_lNrEntries = 0;
}

// 0x0027044c: ZOldDrawIdListMirrorGroup::GetMirrorBound (564 bytes)
void ZOldDrawIdListMirrorGroup::GetMirrorBound(float *m0, float *p0, float *s0) {
    M33 m1;
    V3 p1;
    V3 s1;
    V3 v0;
    V3 Max = { -1.0e38f, -1.0e38f, -1.0e38f };
    V3 Min = { 1.0e38f, 1.0e38f, 1.0e38f };
    for (uint32 index = 0; index != m_ViewEntries.m_lNrEntries; ++index) {
        ZGeomViewEntry *pViewEntry = m_ViewEntries.m_Array[index];
        V3 Max1;
        V3 Min1;
        pViewEntry->DrawEntry()->m_pBaseGeom->GetRootTM(m1, p1);
        pViewEntry->DrawEntry()->m_pBaseGeom->GetCen(v0);
        vmmul(v0, m1);
        vadd(p1, v0);
        pViewEntry->DrawEntry()->m_pBaseGeom->GetSize(s1);
        TransformBox(m1, s1);
        vadd(Max1, p1, s1);
        vsub(Min1, p1, s1);
        vmax(Max, Max1);
        vmin(Min, Min1);
    }
    float x = Max[0] + Min[0];
    float y = Max[1] + Min[1];
    float z = Max[2] + Min[2];
    p0[0] = x;
    p0[1] = y;
    p0[2] = z;
    vscalar(p0, 0.5f);
    vsub(s0, Max, p0);
    mreset(m0);
}

// 0x00270680: ZOldDrawIdListMirrorGroup::BeginVisible (68 bytes)
void ZOldDrawIdListMirrorGroup::BeginVisible() {
    for (uint32 i = 0; i != m_ViewEntries.m_lNrEntries; i++) {
        m_ViewEntries.m_Array[i]->DrawEntry()->m_pBaseGeom->m_lControl |= BASEGEOM_NoDraw;
    }
}

// 0x002706c4: ZOldDrawIdListMirrorGroup::EndVisible (72 bytes)
void ZOldDrawIdListMirrorGroup::EndVisible() {
    for (uint32 i = 0; i != m_ViewEntries.m_lNrEntries; i++) {
        m_ViewEntries.m_Array[i]->DrawEntry()->m_pBaseGeom->m_lControl &= ~BASEGEOM_NoDraw;
    }
}

// 0x0027070c: ZOldDrawIdListMirrorGroup::SetViewEntry (8 bytes)
void ZOldDrawIdListMirrorGroup::SetViewEntry(ZOldViewEntry *pViewEntry) {}

// 0x00270714: ZOldDrawIdListMirrorGroup::AddViewEntry (68 bytes)
bool ZOldDrawIdListMirrorGroup::AddViewEntry(ZGeomViewEntry *pViewEntry) {
    ZStackArray<64, ZGeomViewEntry *> *pEntries = &m_ViewEntries;
    uint32 lNrEntries = pEntries->m_lNrEntries;
    if (lNrEntries == 64) {
        return false;
    }
    uint32 lNewNrEntries = lNrEntries + 1;
    if (lNewNrEntries > 64) {
        ZDebugBreak();
    }
    pEntries->m_lNrEntries = lNewNrEntries;
    pEntries->m_Array[lNrEntries] = pViewEntry;
    return true;
}

// 0x00270758: ZOldDrawIdListMirrorGroup::RemoveViewEntry (120 bytes)
void ZOldDrawIdListMirrorGroup::RemoveViewEntry(ZGeomViewEntry *pViewEntry) {
    int32 lIndex = FindEntry(&m_ViewEntries, pViewEntry);
    if (lIndex != -1) {
        m_ViewEntries.RemoveAt(lIndex);
    }
}

// 0x002707d0: ZOldDrawIdListMirrorGroup::Valid (12 bytes)
bool ZOldDrawIdListMirrorGroup::Valid() const {
    return m_ViewEntries.m_lNrEntries != 0;
}

// 0x002707dc: ZOldDrawIdListMirrorGroup::FrameUpdate (20 bytes)
void ZOldDrawIdListMirrorGroup::FrameUpdate() {
    ZOldDrawIdList::FrameUpdate();
}

// 0x004533a0: ZOldDrawIdListMirrorGroup::OneSided (8 bytes)
bool ZOldDrawIdListMirrorGroup::OneSided() { return true; }
