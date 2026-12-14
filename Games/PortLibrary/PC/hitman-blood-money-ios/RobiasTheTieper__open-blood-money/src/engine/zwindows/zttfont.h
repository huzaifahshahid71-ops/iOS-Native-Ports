#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZTTFONT_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZTTFONT_H

#include "engine/zwindows/interface.h"

struct SGlyph {
    uint32 uChar;
    uint32 rTexture;
    int8 vUV1[2];
    int8 vUV2[2];
    uint8 vSize[2];
    int8 vStart[2];
    int8 vAdvance[2];
    int8 bIcon;
    int8 _pad;
};

struct SFontData {
    uint32 lFontSize;
    float fAspect;
    uint32 lNumChars;
    uint32 lMaxHeight;
    uint32 lNumKerningPairs;
    uint32 lNumTextures;
};

struct SFontHeader {
    int32 lNumFontRenders;
};

class ZTTFONT : public ZFONT {
public:
    ZTTFONT(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZTTFONT() {}
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    virtual uint32 GetNumTextures();
    virtual const SGlyph *GetCharInfo(uint32 uChar) const;
    virtual int32 GetMaxHeight();
    virtual bool ContainsChar(uint32 uChar) const;
    virtual int32 GetKerning(uint32 uLeftChar, uint32 uRightChar);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    void GetDataHandle(uint32 &iHandle);
    void SetDataHandle(const uint32 &iHandle);

private:
    uint32 m_iDataHandle;
    SFontData *m_pFontData;
    SGlyph *m_pGlyphData;
    void *m_pKerningTable;
};

typedef char check_zttfont_size[(sizeof(void *) != 4 || (sizeof(ZTTFONT) == 0x98)) ? 1 : -1];

#endif
