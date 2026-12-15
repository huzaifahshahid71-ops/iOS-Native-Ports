#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZSCROLLAREA_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZSCROLLAREA_H

#include "openblood/engine_types.h"
#include "engine/zwindows/zcontrol.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

struct ZCAMERA;
class ZGEOMCLASSINFO;
class ZScrollArea : public ZCONTROL {
public:
    ZScrollArea(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZScrollArea();
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void Hide(bool bHide);
    virtual void CalcRealCenSize(float *vCen, float *vSize) const;
    virtual void AttachGeom(ZBaseGeom *pGeom, bool bJustCreated);
    virtual bool OnScrollbarChange(REF rScrollbar, float fValue);
    virtual void PositionUpdate(bool bNotify);
    virtual void CreateCamera();
    virtual void EnableCamera();
    virtual void DisableCamera();
    virtual void DestroyCamera();
    virtual void SetupCamera(ZCAMERA *pCamera);
    virtual void ShowHideScrollbar();
    virtual void ScrollToAbs(float fPosition, bool bNotify);
    virtual void SetHeight(int32 lHeight);
    virtual void SetWidth(int32 lWidth);
    virtual void SetDimensions(float *vDim);
    virtual void SetScrollbar(ZScrollbar *pScrollbar);
    virtual int32 GetContentHeight();
    virtual void SetCameraPri(uint32 lPri);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    virtual void ClassFrameUpdate();
private:
    ZScrollbar *m_pScrollbar; // 0x94
    ZCAMERA *m_pCamera; // 0x98
    uint32 m_lCameraPri; // 0x9c
    V2 m_v2Size; // 0xa0
    float m_fVisibleTop; // 0xa8
    bool m_bCameraEnabled; // 0xac
    unsigned char unknown_0ad[3];
};

typedef char check_zscrollarea_size[(sizeof(void *) != 4 || (sizeof(ZScrollArea) == 0xb0)) ? 1 : -1];

#endif
