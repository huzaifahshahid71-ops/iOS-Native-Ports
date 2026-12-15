#include "engine/globals/classinfo.h"
#include "common/basic/zfactory.h"
#include "engine/geomsbase/zgeom.h"

// 0x00128440: ZGEOMCLASSINFO::SetTypeIDAndMask (36 bytes)
void ZGEOMCLASSINFO::SetTypeIDAndMask(TypeID id, TypeID mask) { m_pSetTypeIDAndMask(id, mask); }

// 0x00128464: ZNonResourceClassInfo::ZNonResourceClassInfo (32 bytes)
ZNonResourceClassInfo::ZNonResourceClassInfo(const char *szClassInfoName, int32 ClassInfoType, uint32 lSize,
    const char *szParameters)
    : ZCLASSINFO(szClassInfoName, ClassInfoType), m_lSize(lSize) {
    Parent = 0;
    Prev = 0;
    Next = 0;
    m_bResourceLinked = false;
}

// 0x0043a6bc: ZFactory<ZGEOM>::Begin (160 bytes)
template ZFactory<ZGEOM>::Iterator ZFactory<ZGEOM>::Begin();

// 0x0043a75c: ZFactory<ZGEOM>::End (36 bytes)
template ZFactory<ZGEOM>::Iterator ZFactory<ZGEOM>::End();

// 0x0043a780: ZFactory<ZGEOM>::Next (136 bytes)
template void ZFactory<ZGEOM>::Next(ZFactory<ZGEOM>::ProducerData *&p, unsigned int &index);

