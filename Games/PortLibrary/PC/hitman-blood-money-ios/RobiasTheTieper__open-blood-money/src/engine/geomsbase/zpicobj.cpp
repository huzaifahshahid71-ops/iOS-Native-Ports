#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zpicobj.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/debugbreak.h"

TypeID ZPICOBJ::m_Id = 0;
TypeID ZPICOBJ::m_Mask = 0;
ZFactoryProducer<ZPICOBJ> ZPICOBJ_Producer(0x200011,
    ZGEOMCLASSINFO("ZPICOBJ", sizeof(ZPICOBJ), 0, 0x200011, 0, "ZSTDOBJ",
        ZGeomValidator<ZPICOBJ>::SetTypeIDAndMask, &ZPICOBJ::m_Id, &ZPICOBJ::m_Mask));
ZGEOMCLASSINFO &ZPICOBJ::m_OldClassInfo = ZPICOBJ_Producer.m_Data;

// 0x0018d07c: ZPICOBJ::ZPICOBJ (116 bytes)
ZPICOBJ::ZPICOBJ(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_fOverrideSize[0] = 0.0f;
    m_fOverrideSize[1] = 0.0f;
    m_bNibbleEnabled = false;
    m_lNrColors = 0xffffff;
    m_bKeepInRam = false;
    m_prtMemPic = 0;
    m_bCreateTexture = true;
    float *scale = m_vScale;
    zmath::vset(scale, 1.0f, 1.0f, 1.0f);
}

// 0x0018d0f0: ZPICOBJ::~ZPICOBJ (156 bytes)
ZPICOBJ::~ZPICOBJ() {
    if (m_prtMemPic) {
        RefRun RRun;
        m_prtMemPic->RunInitNxtRef(&RRun);
        for (REF rData = m_prtMemPic->RunNxtRef(&RRun); RRun._RunPtr; rData = m_prtMemPic->RunNxtRef(&RRun)) {
            if (rData)
                operator delete(reinterpret_cast<void *>(rData));
        }
        delete m_prtMemPic;
    }
}

// 0x0018d230: ZPICOBJ::SetDrawScale (32 bytes)
void ZPICOBJ::SetDrawScale(const float *s0) {
    float x = s0[0];
    float y = s0[1];
    float z = s0[2];
    float *vScale = m_vScale;
    vScale[0] = x;
    vScale[1] = y;
    vScale[2] = z;
}

// 0x0018d250: ZPICOBJ::InterpolateColor32 (220 bytes)
uint32 ZPICOBJ::InterpolateColor32(uint32 lColor1, uint32 lColor2, float fFactor) {
    int lAlpha1 = lColor1 >> 24;
    int lRed1 = (lColor1 >> 16) & 0xff;
    int lGreen1 = (lColor1 >> 8) & 0xff;
    int lBlue1 = lColor1 & 0xff;
    int lAlpha = static_cast<int>((static_cast<int>(lColor2 >> 24) - lAlpha1) * fFactor + lAlpha1);
    int lRed = static_cast<int>((static_cast<int>((lColor2 >> 16) & 0xff) - lRed1) * fFactor + lRed1);
    int lGreen = static_cast<int>((static_cast<int>((lColor2 >> 8) & 0xff) - lGreen1) * fFactor + lGreen1);
    int lBlue = static_cast<int>((static_cast<int>(lColor2 & 0xff) - lBlue1) * fFactor + lBlue1);
    return (lAlpha << 24) | (lRed << 16) | (lGreen << 8) | lBlue;
}

// 0x0018d32c: ZPICOBJ::ReadIndex4 (200 bytes)
void ZPICOBJ::ReadIndex4(unsigned char *pPic, int32 lx, int32 ly, int32 sx,
    unsigned char *pIndex1, unsigned char *pIndex2,
    unsigned char *pIndex3, unsigned char *pIndex4) {
    if (m_bNibbleEnabled) {
        sx >>= 1;
        pPic += ly * sx + (lx >> 1);
        if (lx & 1) {
            *pIndex1 = pPic[0] & 15;
            *pIndex2 = pPic[1] >> 4;
            *pIndex3 = pPic[sx] & 15;
            *pIndex4 = pPic[sx + 1] >> 4;
        } else {
            *pIndex1 = pPic[0] >> 4;
            *pIndex2 = pPic[0] & 15;
            *pIndex3 = pPic[sx] >> 4;
            *pIndex4 = pPic[sx] & 15;
        }
    } else {
        pPic += ly * sx + lx;
        *pIndex1 = pPic[0];
        *pIndex2 = pPic[1];
        *pIndex3 = pPic[sx];
        *pIndex4 = pPic[sx + 1];
    }
}

struct SSysMemPicHeader {
    int16 m_iWidth;
    int16 m_iHeight;
};

// 0x0018d3f4: ZPICOBJ::GetSysMemPixInterpolated (840 bytes)
int32 ZPICOBJ::GetSysMemPixInterpolated(const float *p0, int32 lTextureNr, int32 *pColors) {
    SSysMemPicHeader *pHeader = reinterpret_cast<SSysMemPicHeader *>(m_prtMemPic->GetRefNr(lTextureNr + 1));
    float x = p0[0] * pHeader->m_iWidth;
    float y = p0[1] * pHeader->m_iHeight;
    int32 lx = static_cast<int32>(x);
    int32 ly = static_cast<int32>(y);
    int32 lColor;
    if (lx >= pHeader->m_iWidth)
        return 0;
    if (ly >= pHeader->m_iHeight)
        return 0;
    if (lx < 0)
        return 0;
    if (ly < 0)
        return 0;
    x = x - lx;
    y = y - ly;
    if (lx + 1 >= pHeader->m_iWidth)
        lx = pHeader->m_iWidth - 2;
    if (ly + 1 >= pHeader->m_iHeight)
        ly = pHeader->m_iHeight - 2;
    if (m_lNrColors >= 0x100) {
        if (pColors)
            ZDebugBreak();
        uint32 *pPic = reinterpret_cast<uint32 *>(pHeader + 1);
        pPic += ly * pHeader->m_iWidth + lx;
        uint32 lColor1 = pPic[0];
        uint32 lColor2 = pPic[1];
        uint32 lColor3 = pPic[pHeader->m_iWidth];
        uint32 lColor4 = pPic[pHeader->m_iWidth + 1];
        lColor1 = InterpolateColor32(lColor1, lColor2, x);
        lColor2 = InterpolateColor32(lColor3, lColor4, x);
        lColor = InterpolateColor32(lColor1, lColor2, y);
    } else {
        unsigned char *pPic = reinterpret_cast<unsigned char *>(pHeader + 1);
        uint32 *pPalette = reinterpret_cast<uint32 *>(m_prtMemPic->GetRefNr(0));
        unsigned char cIndex1;
        unsigned char cIndex2;
        unsigned char cIndex3;
        unsigned char cIndex4;
        ReadIndex4(pPic, lx, ly, pHeader->m_iWidth, &cIndex1, &cIndex2, &cIndex3, &cIndex4);
        int32 lColor1 = pPalette[cIndex1];
        int32 lColor2 = pPalette[cIndex2];
        int32 lColor3 = pPalette[cIndex3];
        int32 lColor4 = pPalette[cIndex4];
        lColor1 = InterpolateColor32(lColor1, lColor2, x);
        lColor2 = InterpolateColor32(lColor3, lColor4, x);
        lColor = InterpolateColor32(lColor1, lColor2, y);
        if (pColors) {
            pColors[0] = lColor;
            pPalette += 12;
            lColor1 = pPalette[cIndex1 >> 2];
            lColor2 = pPalette[cIndex2 >> 2];
            lColor3 = pPalette[cIndex3 >> 2];
            lColor4 = pPalette[cIndex4 >> 2];
            lColor1 = InterpolateColor32(lColor1, lColor2, x);
            lColor2 = InterpolateColor32(lColor3, lColor4, x);
            pColors[1] = InterpolateColor32(lColor1, lColor2, y);
        }
    }
    return lColor;
}

// 0x0018d73c: ZPICOBJ::ReadGlobalPixel (172 bytes)
int32 ZPICOBJ::ReadGlobalPixel(const float *p0, int32 *pColors) {
    V3 vLocal;
    vcopy(vLocal, p0);
    GetLocalPoint(vLocal);
    const float *vSize = m_pBaseGeom->m_vSize;
    vLocal[0] = (vLocal[0] + vSize[0]) / (vSize[0] + vSize[0]);
    vLocal[1] = (vLocal[1] + vSize[1]) / (vSize[1] + vSize[1]);
    return ReadPixel(vLocal, pColors);
}

// 0x0018d7e8: ZPICOBJ::ReadPixel (8 bytes)
int32 ZPICOBJ::ReadPixel(const float *p0, int32 *pColors) {
    return 0;
}

// 0x0018d7f0: __static_initialization_and_destruction_0 (340 bytes)

// 0x0018d944: global constructors keyed to ZPICOBJ::m_Id (28 bytes)

// 0x0018d960: global destructors keyed to ZPICOBJ::m_Id (28 bytes)

// 0x0044170c: ZPICOBJ::GetProperties (12 bytes)
const ZPropertyInfo &ZPICOBJ::GetProperties() const {
    return Info;
}

// 0x00441718: ZPICOBJ::GetObjectId (12 bytes)
TypeID ZPICOBJ::GetObjectId() const {
    return m_Id;
}

// 0x00441724: ZPICOBJ::GetObjectIdAndMask (28 bytes)
void ZPICOBJ::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00441740: ZPICOBJ::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZPICOBJ::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZPICOBJ>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00441760: ZFactoryProducer<ZPICOBJ>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZPICOBJ>::Create(ZGEOMCLASSINFO &);

template ZPICOBJ *znew_placement<ZPICOBJ, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

