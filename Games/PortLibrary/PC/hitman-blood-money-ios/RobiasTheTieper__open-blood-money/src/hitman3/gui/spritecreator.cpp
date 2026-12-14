#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/gui/spritecreator.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/drawing/old/ztexturebase.h"
#include "hitman3/hitman3/spriteidname.h"

TypeID ZSpriteCreator::m_Id = 0;
TypeID ZSpriteCreator::m_Mask = 0;
ZFactoryProducer<ZSpriteCreator> ZSpriteCreator_Producer(0x200453,
    ZGEOMCLASSINFO("ZSpriteCreator", sizeof(ZSpriteCreator), 0, 0x200453, 0, "ZSTDOBJ",
        ZGeomValidator<ZSpriteCreator>::SetTypeIDAndMask, &ZSpriteCreator::m_Id, &ZSpriteCreator::m_Mask));
ZGEOMCLASSINFO &ZSpriteCreator::m_OldClassInfo = ZSpriteCreator_Producer.m_Data;

// 0x003b831c: ZSpriteCreator::ZSpriteCreator (48 bytes)
ZSpriteCreator::ZSpriteCreator(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {}

// 0x003b834c: ZSpriteCreator::ClassInit (312 bytes)
void ZSpriteCreator::ClassInit() {
    g_pEngineData->GetSceneCom()->SetVal("rSpriteCreator", GetRef(), CCOM_TYPE_REF);

    for (int i = 0; i < 17; i++) {
        if (!m_aiTextureIds[i])
            continue;

        uint32 iDrawMode = 0;
        SPRITETYPE eSpriteType = SPRITETYPE_ARRAY_UV;

        for (int j = 0; j < 17; j++) {
            if (i == g_asSpriteIdName[j].eSpriteId) {
                iDrawMode = g_asSpriteIdName[j].iDrawMode;
                eSpriteType = g_asSpriteIdName[j].eSpriteType;
                break;
            }
        }

        m_aSpriteInfo[i].lObj = g_pRenderDll->m_pPrimControl->CreateSpriteArray(
            m_aiTextureIds[i], iDrawMode | 0x10, eSpriteType, true);

        ZTextureBase *pTexture = g_pRenderDll->GetTexture(m_aiTextureIds[i]);
        m_aSpriteInfo[i].lWidth = pTexture->GetSizeX();
        m_aSpriteInfo[i].lHeight = pTexture->GetSizeY();
    }
}

// 0x003b8484: __static_initialization_and_destruction_0 (340 bytes)

// 0x003b85d8: global constructors keyed to ZSpriteCreator::m_Id (28 bytes)

// 0x003b85f4: global destructors keyed to ZSpriteCreator::m_Id (28 bytes)

// 0x0046ad10: ZSpriteCreator::~ZSpriteCreator (36 bytes)
ZSpriteCreator::~ZSpriteCreator() {}

// 0x0046ad34: ZSpriteCreator::~ZSpriteCreator (52 bytes)

// 0x0046ad68: ZSpriteCreator::GetProperties (12 bytes)
const ZPropertyInfo &ZSpriteCreator::GetProperties() const {
    return Info;
}

// 0x0046ad74: ZSpriteCreator::GetObjectId (12 bytes)
TypeID ZSpriteCreator::GetObjectId() const {
    return m_Id;
}

// 0x0046ad80: ZSpriteCreator::GetObjectIdAndMask (28 bytes)
void ZSpriteCreator::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0046ad9c: ZSpriteCreator::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZSpriteCreator::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0046ada8: ZSpriteCreator::CopyData (8 bytes)
void ZSpriteCreator::CopyData(const ZGEOM *) {}

template void ZGeomValidator<ZSpriteCreator>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0046adc4: ZFactoryProducer<ZSpriteCreator>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZSpriteCreator>::Create(ZGEOMCLASSINFO &);

// 0x0046ae0c: znew_placement<ZSpriteCreator, char const*, ZBaseGeom*> (48 bytes)
template ZSpriteCreator *znew_placement<ZSpriteCreator, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);
