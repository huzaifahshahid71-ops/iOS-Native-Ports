#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_OSD_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_OSD_H

class ZInfoDisplay;
class ZWeaponDisplay;
class ZCHAROBJ;
class ZCheatMenu;
class ZPickupMenu;
class ZDropDisplay;
class ZActionMenu;
class ZContainerMenu;
class ZItem;
class CCutsequenceShowSubtitle;
class ZItemContainer;
class ZWINPIC;
class ZCAMERA;
class ZLINEOBJ;
#include "openblood/engine_types.h"
#include "hitman3/gui/interestlevel.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zstdobj.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/audio/sounddefowner.h"
#include "hitman3/gui/infodisplay.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "hitman3/gui/ingamemenus.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;
class ZDrawBuffer;
class ZCameraSpace;
class ISerializerStream;

#include "engine/drawing/zprimcontrolbase.h"

struct SSpriteInfo {
    int32 lObj;
    int32 lWidth;
    int32 lHeight;
};

typedef char check_sspriteinfo_size[(sizeof(SSpriteInfo) == 0xc) ? 1 : -1];

struct ZOSDViewData {
    V3 m_v3Offset;
    float m_fPixelSizeX;
    float m_fPixelSizeY;
    float m_fPixelIncrementX;
    float m_fPixelIncrementY;
    float m_fViewPortSizeX;
    float m_fViewPortSizeY;

    void CalcPos(float *v3DrawPos, const float *v3ScreenPos) const {
        zmath::vset(v3DrawPos, v3ScreenPos[0] * m_fPixelIncrementX, v3ScreenPos[1] * m_fPixelIncrementY, v3ScreenPos[2]);
        vadd(v3DrawPos, m_v3Offset);
    }

    void Init() {
        m_fPixelSizeX = 0.0f;
        m_fPixelSizeY = 0.0f;
        m_fPixelIncrementX = 0.0f;
        m_fPixelIncrementY = 0.0f;
        m_fViewPortSizeX = 0.0f;
        m_fViewPortSizeY = 0.0f;
        vreset(m_v3Offset);
    }
};

class ZOSD : public ZSTDOBJ {
    friend struct cProperties;
    friend class CCutsequenceShowSubtitle;
    friend class ZHM3DialogControl;
public:
    enum CHTYPE {
        CHTYPE_NONE = 0,
        CHTYPE_ACCURATE_WHITE = 1,
        CHTYPE_LESSACCURATE_WHITE = 2,
        CHTYPE_ACCURATE_RED = 3,
        CHTYPE_LESSACCURATE_RED = 4
    };
    ZOSD(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZOSD();
    virtual void LoadSave(ISerializerStream &stream, const bool isSaving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual bool WantDrawBufferControl();
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void PostClassInit();
    virtual void ClassFrameUpdate();
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;
    ZWeaponDisplay *GetWeaponDisplay();
    ZInfoDisplay *GetInfoDisplay();
    bool IsM00AndConsole() const { return m_bIsM00AndConsole; }
    bool ShowPickupMenu(bool bShow);
    bool ShowActionMenu(bool bShow);
    void ShowCrosshair(bool bShow);
    void SetCrosshair(CHTYPE eType, uint32 lColor);
    void ShowWeaponDisplay(bool bShow);
    void SetSecOverlay(float XMin, float YMin, float XMax, float YMax);
    void DrawOSD(bool bDraw, bool bM13OnlyHealth, bool bClearM13OnlyHealth);
    void ClearSubtitle();
    void SetSubtitle(const char *szText, float fTime);
    void RecalcSprite(SSpriteArrayElementRaw &spriteElement, float fWidth, float fYFactor, float fOriginalHeight);
    void SetTensionf(float t);
    void SetVisibilityValue(float t) {
        if (m_fVisibilityValueGoal < t)
            m_fVisibilityValueGoal = t;
    }
    void SetDisguiseValue(float t) {
        if (m_fDisguiseValueGoal < t)
            m_fDisguiseValueGoal = t;
    }
    void ClampTension(bool b) { m_bClampTension = b; }
    void SetTension(eInterestlevel l);
    void IncreaseTension(eInterestlevel l, float t);
    void ReleaseTension(eInterestlevel l);
    void CompassInvertHack();
    void Enable();
    void Disable(char iExcept);
    ZEventBase *FindAndCheckEvent(REF rRef, const char *pName);
    void LoadInit3();
    void AddInfo(const char *szText, bool bShowExclamationMark);
    void AddWarning(const char *szText, bool bShowExclamationMark);
    void AddTickoffMark();
    void AddHint(const char *szText, bool bAddToQueue, bool bForceBriefing, OSD_ELEMENT eOsdElement, bool bShowExclamationMark, const char *pLocaleKey);
    void UpdateWeaponBullets(int32 lNumBullets, int32 lNumSpareBullets);
    void ClearWeapon();
    void ActionPutItem(ZItem *pItem);
    void ActionDropItem(ZItem *pItem);
    void ActionPickupItem(ZItem *pItem);
    void ActionGetItem(EHM3ItemType itemType);
    void ShowMap(bool bShow);
    void SetForceHideCrosshair(bool bForceHide) { m_bForceHideCrosshair = bForceHide; }
    void SetHitpoints(int32 lPercent);
    void PIPTriedToStartUp(eEventCameraType eType);
    bool ShowContainerMenu(bool bShow, bool bPlaceActions, ZItemContainer *pContainer);
    ZActionMenu *GetActionMenu() const { return m_pActionMenu; }
    ZPickupMenu *GetPickupMenu() const { return m_pPickupMenu; }
    ZContainerMenu *GetContainerMenu() const { return m_pContainerMenu; }
    ZAction *PickupFast() { return m_pPickupMenu->PickupFast(); }
    ZActionMenuBase::sActionEntry PickupGetFocused() { return m_pPickupMenu->GetFocused(false); }
    void PickupDown() { m_pPickupMenu->FocusDown(); }
    void PickupUp() { m_pPickupMenu->FocusUp(); }
    void ActionMenuDown() { m_pActionMenu->FocusDown(); }
    void ActionMenuUp() { m_pActionMenu->FocusUp(); }
    ZActionMenuBase::sActionEntry ActionGetFocused() { return m_pActionMenu->GetFocused(false); }
    ZActionMenuBase::sActionEntry ActionFast() { return m_pActionMenu->ActionFast(); }
    void SetDisplayedContainerAction(ZAction *pAction) { m_pActionMenu->SetDisplayedContainerAction(pAction); }
    bool GetForceCloseContainerMenu() { return m_pActionMenu->IsForceCloseContainerMenu(); }
    void SetForceCloseContainerMenu(bool bValue) { m_pActionMenu->SetForceCloseContainerMenu(bValue); }
    void ForceUpdateEntryList() { m_pActionMenu->ForceUpdateEntryList(); }
    void ContainerMenuDown() { m_pContainerMenu->FocusDown(); }
    void ContainerMenuUp() { m_pContainerMenu->FocusUp(); }
    ZContainerMenu::sContainerEntry ContainerGetFocused() { return m_pContainerMenu->GetFocused(); }
    void LoadInit();
    void LoadInit2();
    void InitElementPositions();
    void UpdateDisguiseBar();
    void UpdateVisibilityBar();
    void UpdateTension();
    void DrawDisguiseBar(ZDrawBuffer *pDrawBuffer);
    void UpdateCompass();
    void UpdateCrosshair();
    void CreateSprites();
    void CreateSprite(int32 iSpriteIndex, SSpriteArray &spriteArray, SSpriteArrayElementRaw &spriteElement,
        float fWidth, float fHeight, char iNumSprites);
    void DrawCompass(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    void UpdateSecOverlay(ZDrawBuffer *pDrawBuffer);
    void ForceBriefing();
    void EnableOSDElement(OSD_ELEMENT eOsdElement);
    uint32 GetSpriteTextureId(EOSD_SPRITE_ID id) const { return m_aiTextureIds[id]; }
private:
    bool m_bFirstDraw; // 0x0f
    bool m_bModified; // 0x10
    bool m_bDrawOSD; // 0x11
    bool m_bDrawSubtitles; // 0x12
    bool m_bDrawCrosshairs; // 0x13
    bool m_bDrawIngameMenu; // 0x14
    bool m_bDrawInventoryMenu; // 0x15
    bool m_bDrawPickupMenu; // 0x16
    bool m_bDrawCheatsMenu; // 0x17
    bool m_bDrawBottomOSD; // 0x18
    bool m_bDrawWeaponDisplay; // 0x19
    bool m_bTenseFadingIn; // 0x1a
    bool m_bTenseFadingOut; // 0x1b
    bool m_bDrawActionMenu; // 0x1c
    bool m_bDrawContainerMenu; // 0x1d
    bool m_bForceHideCrosshair; // 0x1e
    bool m_bM13OnlyHealth; // 0x1f
    float m_fConsoleBorderSafe; // 0x20
    float m_fDepth; // 0x24
    float m_fResX; // 0x28
    float m_fResY; // 0x2c
    bool m_bInitsDone; // 0x30
    bool m_bIsM00AndConsole; // 0x31
    unsigned char unknown_032[0x2];
    ZCAMERA *m_pCamera; // 0x34
    ZCAMERA *m_pMainCamera; // 0x38
    V3 m_pSubtitlesPos; // 0x3c
    REF m_rSubtitles; // 0x48
    REF m_rSubtitlesOutline; // 0x4c
    ZLINEOBJ *m_pSubtitles; // 0x50
    ZLINEOBJ *m_pSubtitlesOutline; // 0x54
    float m_fSubtitlesVisibility; // 0x58
    float m_fSubtitlesTimed; // 0x5c
    float m_fSubtitlesShowtime; // 0x60
    bool m_bSubtitlesFadingIn; // 0x64
    bool m_bUseTiming; // 0x65 set while a subtitle with a positive duration is displayed
    bool m_bForcedBriefingIsOver; // 0x66
    unsigned char unknown_067[0x1];
    V3 m_pCrosshairPos; // 0x68
    REF m_rCrosshairs; // 0x74
    ZWINPIC *m_pCrosshairs; // 0x78
    V3 m_pWeaponPos; // 0x7c
    V3 m_pWeaponSymbolPos; // 0x88
    REF m_rWeaponDisplay; // 0x94
    ZWeaponDisplay *m_pWeaponDisplay; // 0x98
    bool m_bItemPickedUp; // 0x9c
    unsigned char unknown_09d[0x3];
    EOSD_SPRITE_ID m_currentWeaponSID; // 0xa0
    V3 m_pInfoPos; // 0xa4
    REF m_rInfoDisplay; // 0xb0
    ZInfoDisplay *m_pInfoDisplay; // 0xb4
    float m_fCurrentHitpointsFactor; // 0xb8
    REF m_rHealthFrame; // 0xbc
    ZWINPIC *m_pHealthFrame; // 0xc0
    REF m_rCompassMarker; // 0xc4
    REF m_rNorth; // 0xc8
    REF m_rSouth; // 0xcc
    REF m_rEast; // 0xd0
    REF m_rWest; // 0xd4
    REF m_rNorthOutline; // 0xd8
    REF m_rSouthOutline; // 0xdc
    REF m_rEastOutline; // 0xe0
    REF m_rWestOutline; // 0xe4
    ZCHAROBJ *m_aCorners[4]; // 0xe8
    ZCHAROBJ *m_aCornersOutline[4]; // 0xf8
    V3 m_aCornerPos[4]; // 0x108
    float m_fInitialCornerPosX; // 0x138
    ZWINPIC *m_pCompassMarker; // 0x13c
    V3 m_pCompassPos1; // 0x140
    V3 m_pCompassMarkerPos; // 0x14c
    float m_fUCompassScale; // 0x158
    bool m_bClampTension; // 0x15c
    unsigned char unknown_15d[0x3];
    float m_fCurrentTense; // 0x160
    float m_fTenseGoal; // 0x164
    bool m_bDecayTension; // 0x168
    unsigned char unknown_169[0x3];
    int m_aActorTensionLevels[6]; // 0x16c
    float m_fDisguiseValueGoal; // 0x184
    float m_fCurrentDisguiseValue; // 0x188
    float m_fVisibilityValueGoal; // 0x18c
    float m_fCurrentVisibilityValue; // 0x190
    REF m_rMap; // 0x194
    V3 m_pCheatsPos; // 0x198
    REF m_rCheatsMenu; // 0x1a4
    ZCheatMenu *m_pCheatsMenu; // 0x1a8
    V3 m_pPickupMenuPos; // 0x1ac
    REF m_rPickupMenu; // 0x1b8
    ZPickupMenu *m_pPickupMenu; // 0x1bc
    V3 m_pDropDisplayPos; // 0x1c0
    REF m_rDropDisplay; // 0x1cc
    ZDropDisplay *m_pDropDisplay; // 0x1d0
    V3 m_pActionMenuPos; // 0x1d4
    REF m_rActionMenu; // 0x1e0
    ZActionMenu *m_pActionMenu; // 0x1e4
    V3 m_pContainerMenuPos; // 0x1e8
    REF m_rContainerMenu; // 0x1f4
    ZContainerMenu *m_pContainerMenu; // 0x1f8
    ZSDOwner m_SoundDef; // 0x1fc
    SSpriteInfo m_aSpriteInfo[17]; // 0x20c
    const SSpriteInfo *m_paSpriteInfo; // 0x2d8
    SSpriteArray m_SpriteArrayWeapons; // 0x2dc
    SSpriteArrayElementUV m_SpriteElementUVWeapons; // 0x2e8
    SSpriteArray m_SpriteArrayHealth; // 0x310
    SSpriteArrayElementRaw m_SpriteElementHealth; // 0x31c
    V3 m_pHealthBarPos; // 0x390
    V3 m_pHealthTenseBGPos; // 0x39c
    SSpriteArray m_SpriteArrayDisguise; // 0x3a8
    SSpriteArrayElementRaw m_SpriteElementDisguise; // 0x3b4
    V3 m_pTenseBarPos; // 0x428
    float m_fLastTenseDecreaseTime; // 0x434
    SSpriteArray m_SpriteArrayCompass; // 0x438
    SSpriteArrayElementRaw m_SpriteElementCompass; // 0x444
    SSpriteArray m_SpriteArraySecOverlay1; // 0x4b8
    SSpriteArrayElementRaw m_SpriteElementSecOverlay1; // 0x4c4
    SSpriteArray m_SpriteArraySecOverlay2; // 0x538
    SSpriteArrayElementRaw m_SpriteElementSecOverlay2; // 0x544
    SSpriteArray m_SpriteArraySecOverlay3; // 0x5b8
    SSpriteArrayElementRaw m_SpriteElementSecOverlay3; // 0x5c4
    SSpriteArray m_SpriteArrayCrosshairs; // 0x638
    SSpriteArrayElementRaw m_SpriteElementCrosshairs; // 0x644
    uint32 m_aiTextureIds[128]; // 0x6b8
    ZOSDViewData m_OSDViewData; // 0x8b8
    float m_SecOverlayPos[4]; // 0x8dc
    OSD_ELEMENT m_eActiveOSDElement; // 0x8ec
    float m_fLastOSDElemShow; // 0x8f0
    bool m_bShowOSDElement; // 0x8f4
    bool m_bDummyHintAdded; // 0x8f5
    unsigned char unknown_8f6[0x2];
};

typedef char check_zosd_size[(sizeof(void *) != 4 || (sizeof(ZOSD) == 0x8f8)) ? 1 : -1];

extern int g_lShowOsd;
extern int g_lCrossHairs;

#endif
