#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_EDITCONTROL_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_EDITCONTROL_H

#include "engine/zwindows/zcontrol.h"
#include "engine/system/sysinterface.h"

class ZEditControl : public ZCONTROL {
public:
    ZEditControl(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZEditControl();
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void ClassFrameUpdate();
    virtual bool OnKeyDown(uint32 lKey);
    virtual bool OnKeyRepeat(uint32 lKey);
    virtual bool OnFocusReceived(REF rPrevFocus);
    virtual bool OnFocusLost(REF rNextFocus);
    virtual void AddChar(uint32 lKey);
    virtual const char *GetText() const;
    virtual void SetText(char *pacText);
    virtual void SetCaretPos(int32 lCaretPos);
    virtual ZWINOBJ *CreateCaret(int32 lHeight);
    virtual void Clear();
    virtual bool KeyPress(uint32 lKey);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void CopyData(const ZGEOM *pSrc);
private:
    MYSTR m_sContents;                            // 0x94
    ZCHAROBJ *m_pScreenText;                      // 0x114
    ZCHAROBJ *m_pTextCaret;                       // 0x118
    ZFONT *m_pFont;                               // 0x11c
    int32 m_lTextColor;                           // 0x120
    int32 m_lCaretColor;                          // 0x124
    float m_dNextCaretFlip;                       // 0x128
    ZWINOBJ *m_pCaret;                            // 0x12c
    int32 m_lCaretPos;                            // 0x130
    int32 m_lWidth;                               // 0x134
};

typedef char check_zeditcontrol_size[(sizeof(void *) != 4 || (sizeof(ZEditControl) == 0x138)) ? 1 : -1];

#endif
