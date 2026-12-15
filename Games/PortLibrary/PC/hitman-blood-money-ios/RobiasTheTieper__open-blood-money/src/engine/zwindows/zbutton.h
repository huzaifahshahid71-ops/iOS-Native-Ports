#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZBUTTON_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZBUTTON_H

#include "engine/zwindows/zcontrol.h"

// Button kinds selected by the ZBUTTON "ButtonType" property.
enum _ButtonTypes {
    ZBT_NORMAL = 0,
    ZBT_CHECKBUTTON = 1
};

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

enum EInitialState {
    INST_NORMAL = 0,
    INST_PUSHED = 1
};

class ZBUTTON : public ZCONTROL {
    friend struct cProperties;
    friend struct ZBUTTONLayoutCheck;
public:
    ZBUTTON(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *Source);
    virtual void MouseLeave();
    virtual void MouseEnter(bool bJustPushed);
    virtual void Push(bool bFirst);
    virtual void Release();
    virtual void Click();
    virtual bool OnKeyUp(uint32 lKey);
    virtual void CheckButton(bool bCheckClear);
    virtual void SetButtonType(_ButtonTypes dwButtonType);
    virtual bool IsChecked();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool OnMouseMove(float *vPos);
    void GetInitialState(EInitialState &initial_state);
    void SetInitialState(const EInitialState &initial_state);

protected:
    _ButtonTypes m_dwButtonType;  // 0x94
    uint32 m_dwButtonState;       // 0x98
};

#if defined(OPENBLOOD_TARGET_PS2)
struct ZBUTTONLayoutCheck {
    typedef char check_controlstate_offset[(((char *)&((ZBUTTON *)0)->m_dwControlState - (char *)0) == 0x60) ? 1 : -1];
    typedef char check_buttontype_offset[(((char *)&((ZBUTTON *)0)->m_dwButtonType - (char *)0) == 0x94) ? 1 : -1];
    typedef char check_buttonstate_offset[(((char *)&((ZBUTTON *)0)->m_dwButtonState - (char *)0) == 0x98) ? 1 : -1];
};
#endif

typedef char check_zbutton_size[(sizeof(void *) != 4 || (sizeof(ZBUTTON) == 0x9c)) ? 1 : -1];
typedef char check_zbutton_align[(sizeof(void *) != 4 || (__alignof__(ZBUTTON) == 4)) ? 1 : -1];

#endif
