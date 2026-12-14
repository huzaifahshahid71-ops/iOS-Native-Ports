#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_KERNINGFONT_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_KERNINGFONT_H

#include "engine/zwindows/zttfont.h"

class ZKerningFont : public ZTTFONT {
    friend struct cProperties;
public:
    ZKerningFont(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZKerningFont();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual int32 GetKerning(uint32 uLeftChar, uint32 uRightChar);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

private:
    int32 m_iExtraKerning;
};

typedef char check_zkerningfont_size[(sizeof(void *) != 4 || (sizeof(ZKerningFont) == 0x9c)) ? 1 : -1];

#endif
