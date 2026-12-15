#include "engine/zwindows/interface.h"

// 0x0020b0b8: ZFONT::ZFONT (48 bytes)
ZFONT::ZFONT(const char *Name, ZBaseGeom *pBaseGeom) : ZWINOBJ(Name, pBaseGeom) {}

// 0x0044cce0: ZFONT::GetProperties (12 bytes)
const ZPropertyInfo &ZFONT::GetProperties() const {
    return Info;
}

// 0x0044ccec: ZFONT::GetObjectId (12 bytes)
TypeID ZFONT::GetObjectId() const {
    return m_Id;
}

// 0x0044ccf8: ZFONT::GetObjectIdAndMask (28 bytes)
void ZFONT::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044cd14: ZFONT::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZFONT::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

