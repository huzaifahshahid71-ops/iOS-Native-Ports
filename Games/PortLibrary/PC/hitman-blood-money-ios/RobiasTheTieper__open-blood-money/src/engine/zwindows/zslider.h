#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZSLIDER_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZSLIDER_H

#include "engine/zwindows/zcontrol.h"
#include "engine/zstdlib/reftab.h"

class ZSlider : public ZCONTROL {
    friend struct cProperties;
public:
    ZSlider(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZSlider();
    virtual void ClassInit();
    virtual void SetState(uint32 dwState);
    virtual bool OnMouseMove(float *vPos);
    virtual bool OnKeyPress(uint32 lKey);
    virtual bool OnStateChanged(REF rControl, uint32 dwNewState);
    virtual void SetRange(int32 dwMin, int32 dwMax);
    virtual void SetSteps(int32 dwSteps);
    virtual int32 GetValue();
    virtual bool SetValue(int32 dwValue, bool bNotify);
    virtual void UpdateSlidePos(float fPos);
    virtual void Update(bool bNotify);
    virtual void SetExtraText(const char *szText);
    virtual void AddExtraText(ZGEOM *pGeom);
    virtual void ClearExtraText();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void GetWidth(int32 &width);
    void SetWidth(const int32 &width);
    void CopyData(const ZGEOM *Source);
    void NotifyChange();
    void SetSliderSize(float fSliderSize);
protected:
    int32 m_dwMin;                                // 0x94
    int32 m_dwMax;                                // 0x98
    int32 m_dwSteps;                              // 0x9c
    int32 m_dwButtonWidth;                        // 0xa0
    float m_fStepSize;                            // 0xa4
    float m_fSlidePos;                            // 0xa8
    float m_fSlideSize;                           // 0xac
    REF m_rButton;                                // 0xb0
    REF m_rBackGround;                            // 0xb4
    REFTAB m_rtExtraText;                         // 0xb8
    float m_fMousePos;                            // 0xd4
    bool m_bTracking;                             // 0xd8
private:
    float m_fDefaultSize;                         // 0xdc
};

typedef char check_zslider_size[(sizeof(void *) != 4 || (sizeof(ZSlider) == 0xe0)) ? 1 : -1];

#endif
