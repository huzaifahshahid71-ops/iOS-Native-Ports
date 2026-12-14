#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZWINDOW_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZWINDOW_H

#include "engine/zwindows/interface.h"

class ZWINDOW : public ZWINGROUP {
    friend struct cProperties;
public:
    ZWINDOW(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZWINDOW();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void Hide(bool bHide);
    virtual void ClassInit2();
    virtual void CopyData(const ZGEOM *Source);
    virtual ZWINDOWS *GetSystem();
    virtual bool WndMessage(ZWMEVENT *pMsg);
    virtual bool OnWindowOpen(REF rPrevWindow, bool bPush);
    virtual bool OnWindowClose(REF rNextWindow, bool bPop);
    virtual ZWINGROUP *GetDefaultFocus() const;
    virtual void SetDefaultFocus(ZWINGROUP *pDefFocus);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

protected:
    REF m_rDefaultFocus;
    REF m_rWindows;
};

typedef char check_zwindow_size[(sizeof(void *) != 4 || (sizeof(ZWINDOW) == 0x58)) ? 1 : -1];

#endif
