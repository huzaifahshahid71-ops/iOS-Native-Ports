#include "engine/zwindows/zttfont.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

TypeID ZTTFONT::m_Id = 0;
TypeID ZTTFONT::m_Mask = 0;
ZFactoryProducer<ZTTFONT> ZTTFONT_Producer(0x20003a,
    ZGEOMCLASSINFO("ZTTFONT", sizeof(ZTTFONT), 0, 0x20003a, 0, "ZFONT",
        ZGeomValidator<ZTTFONT>::SetTypeIDAndMask, &ZTTFONT::m_Id, &ZTTFONT::m_Mask));
ZGEOMCLASSINFO &ZTTFONT::m_OldClassInfo = ZTTFONT_Producer.m_Data;

int SimpleUInt32Compare(const void *elem1, const void *elem2);

// 0x00211b64: ZTTFONT::ZTTFONT (48 bytes)
ZTTFONT::ZTTFONT(const char *Name, ZBaseGeom *pBaseGeom) : ZFONT(Name, pBaseGeom) {}

// 0x00211b94: ZTTFONT::ZTTFONT (48 bytes)

// 0x00211bc4: ZTTFONT::GetDataHandle (12 bytes)
void ZTTFONT::GetDataHandle(uint32 &iHandle) {
    iHandle = m_iDataHandle;
}

// 0x00211bd0: ZTTFONT::SetDataHandle (244 bytes)
void ZTTFONT::SetDataHandle(const uint32 &iHandle) {
    m_iDataHandle = iHandle;
    const void *pData = g_pRenderDll->m_pPrimControl->GetPrimData(iHandle);
    endian_uint32 *pOffsets = reinterpret_cast<endian_uint32 *>(
        const_cast<char *>(static_cast<const char *>(pData)) + sizeof(SFontHeader));
    m_pFontData = 0;
    if (static_cast<const SFontHeader *>(pData)->lNumFontRenders >= 2) {
        float fWantedAspect = g_pSysInterface->m_lResolution[0] == 512 ? 512.0f / 640.0f : 640.0f / 640.0f;
        for (int32 i = 0; i < static_cast<const SFontHeader *>(pData)->lNumFontRenders; i++) {
            SFontData *pRender = reinterpret_cast<SFontData *>(
                const_cast<char *>(static_cast<const char *>(pData)) + pOffsets[i]);
            if (pRender->fAspect == fWantedAspect) {
                m_pFontData = pRender;
                break;
            }
        }
    }
    if (!m_pFontData) {
        m_pFontData = reinterpret_cast<SFontData *>(
            const_cast<char *>(static_cast<const char *>(pData)) + pOffsets[0]);
    }
    m_pGlyphData = reinterpret_cast<SGlyph *>(reinterpret_cast<char *>(m_pFontData) + sizeof(SFontData));
    m_pKerningTable = m_pGlyphData + m_pFontData->lNumChars;
}

// 0x00211cc4: ZTTFONT::GetCharInfo (128 bytes)
OBM_FN const SGlyph *ZTTFONT::GetCharInfo(uint32 uChar) const {
    char szDebugText[128];
    const SGlyph *pGlyph = static_cast<const SGlyph *>(bsearch(&uChar, m_pGlyphData, m_pFontData->lNumChars, sizeof(SGlyph), SimpleUInt32Compare));
    if (!pGlyph) {
        uChar = ' ';
        pGlyph = static_cast<const SGlyph *>(bsearch(&uChar, m_pGlyphData, m_pFontData->lNumChars, sizeof(SGlyph), SimpleUInt32Compare));
        if (!pGlyph) {
            pGlyph = m_pGlyphData;
        }
    }
    return pGlyph;
}

// 0x00211d44: ZTTFONT::GetKerning (88 bytes)
int32 ZTTFONT::GetKerning(uint32 uLeftChar, uint32 uRightChar) {
    uint32 uPair = ((uLeftChar << 16) | (uLeftChar >> 16)) ^ uRightChar;
    const int32 *pKerning = static_cast<const int32 *>(bsearch(&uPair, m_pKerningTable, m_pFontData->lNumKerningPairs, 8, SimpleUInt32Compare));
    if (pKerning) {
        return pKerning[1];
    }
    return 0;
}

// 0x00211d9c: ZTTFONT::GetMaxHeight (12 bytes)
int32 ZTTFONT::GetMaxHeight() {
    return m_pFontData->lMaxHeight;
}

// 0x00211da8: ZTTFONT::ContainsChar (40 bytes)
bool ZTTFONT::ContainsChar(uint32 uChar) const {
    return GetCharInfo(uChar) != 0;
}

// 0x00211dd0: ZTTFONT::ClassInit (56 bytes)
void ZTTFONT::ClassInit() {
    ZWINOBJ::ClassInit();
    Hide(true);
}

// 0x00211e08: __static_initialization_and_destruction_0 (340 bytes)

// 0x00211f5c: global constructors keyed to ZTTFONT::m_Id (28 bytes)

// 0x00211f78: global destructors keyed to ZTTFONT::m_Id (28 bytes)

// 0x0044d494: ZTTFONT::~ZTTFONT (36 bytes)

// 0x0044d4b8: ZTTFONT::~ZTTFONT (52 bytes)

// 0x0044d4ec: ZTTFONT::GetProperties (12 bytes)
const ZPropertyInfo &ZTTFONT::GetProperties() const {
    return Info;
}

// 0x0044d4f8: ZTTFONT::GetObjectId (12 bytes)
TypeID ZTTFONT::GetObjectId() const {
    return m_Id;
}

// 0x0044d504: ZTTFONT::GetObjectIdAndMask (28 bytes)
void ZTTFONT::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044d520: ZTTFONT::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZTTFONT::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044d52c: ZTTFONT::GetNumTextures (12 bytes)
uint32 ZTTFONT::GetNumTextures() {
    return m_pFontData->lNumTextures;
}

// 0x0044d538: ZGeomValidator<ZTTFONT>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZTTFONT>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044d54c: ZFactoryProducer<ZTTFONT>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZTTFONT>::Create(ZGEOMCLASSINFO &);

// 0x0044d594: znew_placement<ZTTFONT, char const*, ZBaseGeom*> (48 bytes)
template ZTTFONT *znew_placement<ZTTFONT, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

