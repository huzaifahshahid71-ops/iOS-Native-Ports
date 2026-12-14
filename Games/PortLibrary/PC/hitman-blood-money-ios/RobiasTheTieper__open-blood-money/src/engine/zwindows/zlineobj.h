#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZLINEOBJ_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZLINEOBJ_H

#include "engine/zwindows/zextcharobj.h"
#include "common/zstl/zstlstring.h"

int32 GetCharWidth(const char *&pChar, ZFONT *pFont);
int32 GetStringWidth(const char *pszString, int32 iNumChars, ZFONT *pFont);
bool FormatText(zstring &sFormattedText, const char *pszInputText, int &iNumOfLines, ZFONT *pFont, int iWidth);

class ZLINEOBJ : public ZExtCharObj {
    friend struct cProperties;
    friend class ZGUIBase;
    friend class IGUIElement;
public:
    ZLINEOBJ(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZLINEOBJ();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    virtual bool SetText(const char *pszText);
    virtual void Clear();
    virtual bool Wrap();
    virtual int32 GetCharWidth(const char *&pChar);
    virtual int32 GetStringWidth(const char *pszString, int32 iNumChars);
    virtual void SetWidth(int32 iWidth);
    virtual float GetWidth() const;
    int8 GetLineHeight();
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

protected:
    char *m_szText;
    int32 m_iWidth;
    int8 m_iNumberOfLines;
};

typedef char check_zlineobj_size[(sizeof(void *) != 4 || (sizeof(ZLINEOBJ) == 0xa8)) ? 1 : -1];

#endif
