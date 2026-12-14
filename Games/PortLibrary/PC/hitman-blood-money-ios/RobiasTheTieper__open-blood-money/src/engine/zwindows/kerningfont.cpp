#include "engine/zwindows/kerningfont.h"
#include "engine/geomsextend/zfactoryproducer.h"

TypeID ZKerningFont::m_Id = 0;
TypeID ZKerningFont::m_Mask = 0;
ZFactoryProducer<ZKerningFont> ZKerningFont_Producer(0x20004c,
    ZGEOMCLASSINFO("ZKerningFont", sizeof(ZKerningFont), 0, 0x20004c, 0, "ZTTFONT",
        ZGeomValidator<ZKerningFont>::SetTypeIDAndMask, &ZKerningFont::m_Id, &ZKerningFont::m_Mask));
ZGEOMCLASSINFO &ZKerningFont::m_OldClassInfo = ZKerningFont_Producer.m_Data;

// 0x00211f94: ZKerningFont::ZKerningFont (48 bytes)
ZKerningFont::ZKerningFont(const char *Name, ZBaseGeom *pBaseGeom) : ZTTFONT(Name, pBaseGeom) {}

// 0x00211fc4: ZKerningFont::GetKerning (44 bytes)
int32 ZKerningFont::GetKerning(uint32 uLeftChar, uint32 uRightChar) {
    return ZTTFONT::GetKerning(uLeftChar, uRightChar) - m_iExtraKerning;
}

// 0x00211ff0: __static_initialization_and_destruction_0 (340 bytes)

// 0x00212144: global constructors keyed to ZKerningFont::m_Id (28 bytes)

// 0x00212160: global destructors keyed to ZKerningFont::m_Id (28 bytes)

// 0x0044d5c4: ZKerningFont::~ZKerningFont (36 bytes)
ZKerningFont::~ZKerningFont() {}

// 0x0044d5e8: ZKerningFont::~ZKerningFont (52 bytes)

// 0x0044d61c: ZKerningFont::GetProperties (12 bytes)
const ZPropertyInfo &ZKerningFont::GetProperties() const {
    return Info;
}

// 0x0044d628: ZKerningFont::GetObjectId (12 bytes)
TypeID ZKerningFont::GetObjectId() const {
    return m_Id;
}

// 0x0044d634: ZKerningFont::GetObjectIdAndMask (28 bytes)
void ZKerningFont::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044d650: ZKerningFont::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZKerningFont::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044d65c: ZGeomValidator<ZKerningFont>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZKerningFont>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044d670: ZFactoryProducer<ZKerningFont>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZKerningFont>::Create(ZGEOMCLASSINFO &);

// 0x0044d6b8: znew_placement<ZKerningFont, char const*, ZBaseGeom*> (48 bytes)
template ZKerningFont *znew_placement<ZKerningFont, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

