#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_GFXHANDLER_HITMAN3_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_GFXHANDLER_HITMAN3_H

#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/wingfx.h"
#include "engine/zwindows/interface.h"

// SMouseColi is owned by the zwindows interface header.

class ZHM3Control {
public:
    virtual ZCONTROL *GetBaseControl() const = 0;
    virtual ZFRAME *GetSelectionFrame() const;
    virtual uint32 GetStateColor(uint32 dwState) const;
    ZWINOBJ *GetSubObject();
    void HM3CopyData(const ZHM3Control *pSource);
    void GetHM3MouseColi(SMouseColi *pColi, float *p0, float *m0);
    void HM3UpdateStateGraphics(uint32 dwState);
    void SetDimensions(uint32 lWidth, uint32 lHeight, int32 lXOffset);
    void CalcPosScale(ZCAMERA *pCamera, const float *m0, const float *p0, V3 &vPos, V3 &vScale, M33 &mMat);

protected:
    uint32 m_lWidth; // 0x4
    uint32 m_lHeight; // 0x8
    int32 m_lXOffset; // 0xc
};

class ZHM3Button : public ZBUTTON, public ZHM3Control {
public:
    ZHM3Button(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3Button();
    ZCONTROL *GetBaseControl() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void ClassInit();
    void ClassInit2();
    void CopyData(const ZGEOM *pSource);
    void UpdateStateGraphics(uint32 dwState);
    void GetMouseColi(SMouseColi *pColi, float *p0, float *m0);
};

typedef char check_zhm3control_size[(sizeof(void *) != 4 || (sizeof(ZHM3Control) == 0x10)) ? 1 : -1];
typedef char check_zhm3button_size[(sizeof(void *) != 4 || (sizeof(ZHM3Button) == 0xac)) ? 1 : -1];

class CGfxHandlerHitman3 : public ZWinGfxHandler {
public:
    CGfxHandlerHitman3(const char *szName, ZBaseGeom *pBaseGeom);
    virtual ~CGfxHandlerHitman3();
    virtual ZBUTTON *CreateTextButton(ZWINGROUP *pParent, const char *szTextId, uint32 lId, uint32 dwAlignment, uint32 lWidth, uint32 lHeight, int32 lXOffset);
    void CopyData(const ZGEOM *pSrc);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    REF GetSelectionBar() const { return m_rSelectionBar; }

protected:
    REF m_rSelectionBar; // 0x90
    REF m_rSelectButton; // 0x94
};

typedef char check_cgfxhandlerhitman3_size[(sizeof(void *) != 4 || (sizeof(CGfxHandlerHitman3) == 0x98)) ? 1 : -1];

#endif
