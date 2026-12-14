#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MAINMENU_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MAINMENU_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/reftab.h"

class ZGEOMCLASSINFO;
class ZGROUP;
class ZCAMERA;
class IView;
class ZEventBase;

class CMainMenu : public CBaseEvent<ZGROUP> {
    friend struct cProperties;
public:
    CMainMenu();
    virtual ~CMainMenu();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init2();
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    static ZPropertyInfo Info;

private:
    int32 GetCurrentLevelNum();
    void OnProfileLoaded();
    void SetCurrentLevel(int iLevel, bool bAnimate);

    ZCAMERA *m_pAnimCamera; // 0x30
    ZCAMERA *m_pOverlayCamera; // 0x34
    ZCAMERA *m_pLogoCamera; // 0x38
    IView *m_pView1; // 0x3c
    IView *m_pView2; // 0x40
    IView *m_pView3; // 0x44
    REFTAB m_rtCameras; // 0x48
    REF m_rScopeCamera; // 0x64
    REF m_rScopeGroup; // 0x68
    REFTAB m_rtTargets; // 0x6c
    REFTAB m_rtOverlays; // 0x88
    REF m_rLogoCamera; // 0xa4
    REF m_rLogoGroup; // 0xa8
};

typedef char check_cmainmenu_size[(sizeof(void *) != 4 || (sizeof(CMainMenu) == 0xac)) ? 1 : -1];

class ZSTDOBJPRIO : public ZSTDOBJ {
    friend struct cProperties;
public:
    ZSTDOBJPRIO(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZSTDOBJPRIO();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual uint8 GetSortPriority();
    void CopyData(const ZGEOM *pSource);
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;

private:
    uint8 m_iDrawPriority; // 0xf
};

typedef char check_zstdobjprio_size[(sizeof(void *) != 4 || (sizeof(ZSTDOBJPRIO) == 0x10)) ? 1 : -1];

#endif
