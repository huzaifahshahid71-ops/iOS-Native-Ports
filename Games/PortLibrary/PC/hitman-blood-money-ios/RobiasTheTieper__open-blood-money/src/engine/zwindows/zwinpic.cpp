#include "engine/zwindows/zwinpic.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/serializerlib/serializerstream.h"

typedef float V4[4];

TypeID ZWINPIC::m_Id = 0;
TypeID ZWINPIC::m_Mask = 0;
ZFactoryProducer<ZWINPIC> ZWINPIC_Producer(0x200046,
    ZGEOMCLASSINFO("ZWINPIC", sizeof(ZWINPIC), 0, 0x200046, 0, "ZWINOBJ",
        ZGeomValidator<ZWINPIC>::SetTypeIDAndMask, &ZWINPIC::m_Id, &ZWINPIC::m_Mask));
ZGEOMCLASSINFO &ZWINPIC::m_OldClassInfo = ZWINPIC_Producer.m_Data;

// 0x00212a88: ZWINPIC::GetPicResourcePrim (12 bytes)
void ZWINPIC::GetPicResourcePrim(uint32 &p) {
    ZDebugBreak();
}

#if !defined(OPENBLOOD_TARGET_PS2)
static SSpriteArray *WidenSpriteArrays(const SSpriteArrayFileRecord *pRecords, uint32 lCount) {
    SSpriteArray *pArrays = new SSpriteArray[lCount];
    for (uint32 i = 0; i < lCount; i++) {
        pArrays[i].lNumSprites = pRecords[i].lNumSprites;
        pArrays[i].lDrawMask = pRecords[i].lDrawMask;
        pArrays[i].pSpritesUV = reinterpret_cast<SSpriteArrayElementUV *>(static_cast<uintptr>(pRecords[i].lFirstSprite));
    }
    return pArrays;
}
#endif

// 0x00212a94: ZWINPIC::SetPicResourcePrim (160 bytes)
void ZWINPIC::SetPicResourcePrim(const uint32 &lPrimData) {
    if (!lPrimData) {
        return;
    }
    endian_uint32 *pData = static_cast<endian_uint32 *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(lPrimData)));
    m_iNumSprites = *reinterpret_cast<const endian_uint16 *>(pData);
    pData++;
    m_pSprites = reinterpret_cast<SSpriteArrayElementUV *>(pData);
    m_bStaticSprites = true;
    pData = reinterpret_cast<endian_uint32 *>(reinterpret_cast<char *>(pData) + m_iNumSprites * sizeof(SSpriteArrayElementUV));
    m_iNumSpriteArrays = *reinterpret_cast<const endian_uint16 *>(pData);
    pData++;
    m_pPrims = pData;
    pData += m_iNumSpriteArrays;
#if defined(OPENBLOOD_TARGET_PS2)
    m_pSpriteArrays = reinterpret_cast<SSpriteArray *>(pData);
#else
    m_pSpriteArrays = WidenSpriteArrays(reinterpret_cast<const SSpriteArrayFileRecord *>(pData), m_iNumSpriteArrays);
#endif
    ConvertIndicesToPtrs();
}

// 0x00212b34: ZWINPIC::PostLoad (76 bytes)
bool ZWINPIC::PostLoad(ISerializerStream &stream) {
    RecalcMaxMin();
    SetDrawing();
    m_bModified = true;
    return true;
}

// 0x00212b80: ZWINPIC::ZWINPIC (80 bytes)
ZWINPIC::ZWINPIC(const char *Name, ZBaseGeom *pBaseGeom) : ZWINOBJ(Name, pBaseGeom) {
    float fZero = 0.0f;
    m_iOriginalSizeX = 0;
    m_iOriginalSizeY = 0;
    m_dwModifications = 0;
    m_v4UVModified[3] = fZero;
    m_v4UVModified[2] = fZero;
    m_v4UVModified[1] = fZero;
    m_v4UVModified[0] = fZero;
}

// 0x00212bd0: ZWINPIC::ConvertIndicesToPtrs (80 bytes)
void ZWINPIC::ConvertIndicesToPtrs() {
    for (uint32 i = 0; i < m_iNumSpriteArrays; i++) {
        m_pSpriteArrays[i].pSpritesUV = m_pSprites + reinterpret_cast<uintptr>(m_pSpriteArrays[i].pSpritesUV);
    }
}

template <>
void ISerializerStream::Exchange<V4>(const char *name, V4 &data);

// 0x00212c20: ZWINPIC::LoadSaveGeometry (236 bytes)
void ZWINPIC::LoadSaveGeometry(ISerializerStream &stream, const bool saving) {
    if (m_dwModifications & 1) {
        m_dwModifications ^= 1;
        Mirror(false);
    }
    if (m_dwModifications & 2) {
        stream.Exchange("m_v4UVModified", m_v4UVModified);
        SetUV(m_v4UVModified[0], m_v4UVModified[1], m_v4UVModified[2], m_v4UVModified[3]);
    }
    if (!saving) {
        uint32 lColor = m_dwFaceColor;
        m_dwFaceColor ^= 1;
        SetColor(lColor);
        SetDrawMode(m_dwDrawMode, m_dwAmount);
        m_bModified = true;
    }
}

// 0x00212d0c: ZWINPIC::SetUV (96 bytes)
void ZWINPIC::SetUV(float fUMin, float fUMax, float fVMin, float fVMax) {
    m_dwModifications |= 2;
    m_v4UVModified[0] = fUMin;
    m_v4UVModified[1] = fVMin;
    m_v4UVModified[2] = fUMax;
    m_v4UVModified[3] = fVMax;
    for (uint32 i = 0; i < m_iNumSprites; i++) {
        m_pSprites[i].u[0] = fUMin;
        m_pSprites[i].u[1] = fUMax;
        m_pSprites[i].v[0] = fVMin;
        m_pSprites[i].v[1] = fVMax;
    }
}

// 0x00212d6c: ZWINPIC::Mirror (132 bytes)
void ZWINPIC::Mirror(bool bInX) {
    m_dwModifications ^= 1;
    float fVal;
    for (uint32 i = 0; i < m_iNumSprites; i++) {
        if (!bInX) {
            fVal = m_pSprites[i].u[0];
            m_pSprites[i].u[0] = m_pSprites[i].u[1];
            m_pSprites[i].u[1] = fVal;
        } else {
            fVal = m_pSprites[i].v[0];
            m_pSprites[i].v[0] = m_pSprites[i].v[1];
            m_pSprites[i].v[1] = fVal;
        }
    }
}

// 0x00212df0: __static_initialization_and_destruction_0 (340 bytes)

// 0x00212f44: global constructors keyed to ZWINPIC::m_Id (28 bytes)

// 0x00212f60: global destructors keyed to ZWINPIC::m_Id (28 bytes)

template <>
void ISerializerStream::ExchangeArray<float>(ZToken token, float *address, uint32 amount);

// 0x0044d7f8: ISerializerStream::Exchange<float [4]> (76 bytes)
template <>
void ISerializerStream::Exchange<V4>(const char *name, V4 &data) {
    ZToken token;
    token = GetToken(name);
    ExchangeArray(token, data, 4);
}

// 0x0044d844: ZWINPIC::~ZWINPIC (36 bytes)
ZWINPIC::~ZWINPIC() {}

// 0x0044d868: ZWINPIC::~ZWINPIC (52 bytes)

// 0x0044d89c: ZWINPIC::GetProperties (12 bytes)
const ZPropertyInfo &ZWINPIC::GetProperties() const {
    return Info;
}

// 0x0044d8a8: ZWINPIC::GetObjectId (12 bytes)
TypeID ZWINPIC::GetObjectId() const {
    return m_Id;
}

// 0x0044d8b4: ZWINPIC::GetObjectIdAndMask (28 bytes)
void ZWINPIC::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044d8d0: ZWINPIC::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZWINPIC::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044d8dc: ZGeomValidator<ZWINPIC>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZWINPIC>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044d8f0: ZFactoryProducer<ZWINPIC>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZWINPIC>::Create(ZGEOMCLASSINFO &);

// 0x0044d938: znew_placement<ZWINPIC, char const*, ZBaseGeom*> (48 bytes)
template ZWINPIC *znew_placement<ZWINPIC, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

