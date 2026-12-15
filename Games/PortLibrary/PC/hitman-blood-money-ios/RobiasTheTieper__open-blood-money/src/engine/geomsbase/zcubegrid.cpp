#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zcubegrid.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "openblood/crt.h"

TypeID ZCubeGrid::m_Id = 0;
TypeID ZCubeGrid::m_Mask = 0;
ZFactoryProducer<ZCubeGrid> ZCubeGrid_Producer(0x2000e7,
    ZGEOMCLASSINFO("ZCubeGrid", sizeof(ZCubeGrid), 0, 0x2000e7, 0, "ZSTDOBJ",
        ZGeomValidator<ZCubeGrid>::SetTypeIDAndMask, &ZCubeGrid::m_Id, &ZCubeGrid::m_Mask));
ZGEOMCLASSINFO &ZCubeGrid::m_OldClassInfo = ZCubeGrid_Producer.m_Data;

// 0x001793b0: ZCubeGrid::GetSubBoxes (12 bytes)
void ZCubeGrid::GetSubBoxes(ZRawData &data) {
    ZDebugBreak();
}

// 0x001793bc: ZCubeGrid::SetSubBoxes (960 bytes)
void ZCubeGrid::SetSubBoxes(const ZRawData &data) {
    if (data.m_Size) {
        ZSubBoxHeader *pSubBoxHeader;
        ZSubBoxHeader SubBoxHeader;
        V3 v0;
        V3 vMax;
        V3 vMin;
        pSubBoxHeader = static_cast<ZSubBoxHeader *>(data.m_Data);
        memcpy(&SubBoxHeader, pSubBoxHeader, sizeof(SubBoxHeader));
        if (SubBoxHeader.m_lVersion) {
            m_lNrSubBoxes = (data.m_Size - sizeof(ZSubBoxHeader)) / sizeof(ZSubBox);
            v3copy(m_vSize, SubBoxHeader.m_vSize);
            m_pSubBoxes = new ZSubBox[m_lNrSubBoxes];
            v3copy(m_vBaseCubeSize, SubBoxHeader.m_vBaseCubeSize);
            memcpy(m_pSubBoxes, pSubBoxHeader + 1, m_lNrSubBoxes * sizeof(ZSubBox));
        }
        bool bFirst = true;
        ZSubBox *pSubBoxes = m_pSubBoxes;
        for (uint32 a = 0; a != m_lNrSubBoxes; a++) {
            if (pSubBoxes->m_lEnabled & 0x80) {
                pSubBoxes++;
                continue;
            }
            float *pCorners = pSubBoxes->m_vCorners;
            for (uint32 b = 0; b != 8; b++, pCorners += 3) {
                vadd(v0, pSubBoxes->m_vCenter, pCorners);
                if (bFirst) {
                    bFirst = false;
                    v3copy(vMin, v0);
                    v3copy(vMax, v0);
                } else {
                    vmin(vMin, v0);
                    vmax(vMax, v0);
                }
            }
            pSubBoxes++;
        }
        vsub(m_vSize, vMax, vMin);
        vscalar(m_vSize, 0.5f);
        vsub(m_vCenter, vMax, m_vSize);
    }
    if (!m_pSubBoxes) {
        m_pSubBoxes = new ZSubBox[1];
        memset(m_pSubBoxes, 0, sizeof(ZSubBox));
        ZSubBox *pBox = m_pSubBoxes;
        V3 s0 = { 100.0f, 100.0f, 100.0f };
        v3copy(m_vSize, s0);
        m_lNrSubBoxes = 1;
        pBox->m_lSubBoxNr = 1;
        zmath::vset(pBox->m_vCorners + 0, s0[0], s0[1], s0[2]);
        zmath::vset(pBox->m_vCorners + 3, s0[0], -s0[1], s0[2]);
        zmath::vset(pBox->m_vCorners + 6, -s0[0], -s0[1], s0[2]);
        zmath::vset(pBox->m_vCorners + 9, -s0[0], s0[1], s0[2]);
        zmath::vset(pBox->m_vCorners + 12, s0[0], s0[1], -s0[2]);
        zmath::vset(pBox->m_vCorners + 15, s0[0], -s0[1], -s0[2]);
        zmath::vset(pBox->m_vCorners + 18, -s0[0], -s0[1], -s0[2]);
        zmath::vset(pBox->m_vCorners + 21, -s0[0], s0[1], -s0[2]);
        v3copy(m_vBaseCubeSize, s0);
    }
}

// 0x0017977c: ZCubeGrid::ZCubeGrid (100 bytes)
ZCubeGrid::ZCubeGrid(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_pSubBoxes = 0;
    m_lNrSubBoxes = 0;
    float *vSize = m_vSize;
    zmath::vset(vSize, 100.0f, 100.0f, 100.0f);
    float *vCenter = m_vCenter;
    vsetzero(vCenter);
}

// 0x001797e0: ZCubeGrid::ZCubeGrid (100 bytes)

// 0x00179844: ZCubeGrid::~ZCubeGrid (72 bytes)
ZCubeGrid::~ZCubeGrid() {
    if (m_pSubBoxes)
        delete m_pSubBoxes;
}

// 0x0017988c: ZCubeGrid::~ZCubeGrid (72 bytes)

// 0x001798d4: ZCubeGrid::~ZCubeGrid (76 bytes)

// 0x00179920: ZCubeGrid::CalcCenSize (88 bytes)
void ZCubeGrid::CalcCenSize() {
    SetCen(m_vCenter);
    SetSize(m_vSize);
    SetRadius(vlen(m_pBaseGeom->m_vSize) + 1.0f);
}

// 0x00179978: ZCubeGrid::CopyData (56 bytes)
void ZCubeGrid::CopyData(const ZGEOM *Source) {
    ZGEOM::CopyData(Source);
    Display(true);
}

// 0x001799b0: ZCubeGrid::IsLocalPointInside (128 bytes)
bool ZCubeGrid::IsLocalPointInside(const float *vPoint) const {
    for (uint32 i = 0; i < m_lNrSubBoxes; i++) {
        if (CheckPointInsideSubBox(vPoint, &m_pSubBoxes[i]))
            return true;
    }
    return false;
}

// 0x00179a30: ZCubeGrid::GetThetrasFromSubBox (172 bytes)
void ZCubeGrid::GetThetrasFromSubBox(float *pThetras, const ZSubBox *pSubBox) const {
    const float *pCorners = pSubBox->m_vCorners;
    const uint32 ThetraCorners[20] = {
        0, 3, 9, 12,
        3, 6, 9, 18,
        3, 12, 15, 18,
        9, 18, 21, 12,
        3, 9, 12, 18
    };
    for (uint32 a = 0; a != 20; ++a) {
        vadd(pThetras, pCorners + ThetraCorners[a], pSubBox->m_vCenter);
        pThetras += 3;
    }
}

// 0x00179adc: ZCubeGrid::CheckPointInsideThetra (384 bytes)
bool ZCubeGrid::CheckPointInsideThetra(const float *vPoint, const float *pThetra) const {
    const uint32 TriangleCorners[12] = {
        0, 3, 6,
        9, 3, 0,
        9, 6, 3,
        9, 0, 6
    };
    for (uint32 a = 0; a != 4; a++) {
        V3 v0, v1, v2, n0;
        v3copy(v2, pThetra + TriangleCorners[a * 3]);
        vsub(v0, pThetra + TriangleCorners[a * 3 + 1], v2);
        vsub(v1, pThetra + TriangleCorners[a * 3 + 2], v2);
        vcross(n0, v1, v0);
        vsub(v0, vPoint, v2);
        if (ZDot(v0, n0) > 0.0f)
            return false;
    }
    return true;
}

// 0x00179c5c: ZCubeGrid::CheckPointInsideSubBox (128 bytes)
bool ZCubeGrid::CheckPointInsideSubBox(const float *vPoint, const ZSubBox *pSubBox) const {
    float aThetras[60];
    GetThetrasFromSubBox(aThetras, pSubBox);
    const float *vThetra = aThetras;
    for (int i = 0; i != 5; i++) {
        if (CheckPointInsideThetra(vPoint, vThetra))
            return true;
        vThetra += 12;
    }
    return false;
}

// 0x00179cdc: __static_initialization_and_destruction_0 (340 bytes)

// 0x00179e30: global constructors keyed to ZCubeGrid::m_Id (28 bytes)

// 0x00179e4c: global destructors keyed to ZCubeGrid::m_Id (28 bytes)

// 0x004401f0: ZCubeGrid::GetProperties (12 bytes)
const ZPropertyInfo &ZCubeGrid::GetProperties() const {
    return Info;
}

// 0x004401fc: ZCubeGrid::GetObjectId (12 bytes)
TypeID ZCubeGrid::GetObjectId() const {
    return m_Id;
}

// 0x00440208: ZCubeGrid::GetObjectIdAndMask (28 bytes)
void ZCubeGrid::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00440224: ZCubeGrid::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZCubeGrid::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZCubeGrid>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440244: ZFactoryProducer<ZCubeGrid>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZCubeGrid>::Create(ZGEOMCLASSINFO &);

template ZCubeGrid *znew_placement<ZCubeGrid, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

