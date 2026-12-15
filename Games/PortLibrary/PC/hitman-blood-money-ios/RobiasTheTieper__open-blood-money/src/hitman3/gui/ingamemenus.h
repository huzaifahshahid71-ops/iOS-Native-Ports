#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_INGAMEMENUS_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_INGAMEMENUS_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/zwindows/winevent.h"
#include "common/zstl/zstlstring.h"
#include "engine/camera/basecamera.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/colorset.h"
#include "hitman3/characters/zhitman3actioncontrol.h"

class ZAction;
class ZGEOM;
class ZGROUP;
class ZItem;
class ZItemContainer;
class ZLINEOBJ;
class ZWINPIC;
class ZCHAROBJ;

enum EHM3Action {
    eNone = 0,
    eCancel = 1,
    eOpenDoor = 2,
    eCloseDoor = 3,
    eLockDoor = 4,
    eUnLockDoor = 5,
    ePickLock = 6,
    eStrangle = 7,
    eHackSlash = 8,
    ePushPerson = 9,
    eReload = 10,
    eCombine = 11,
    eDrop = 12,
    eThrow = 13,
    eHolster = 14,
    eLookKeyhole = 15,
    ePickup = 16,
    eChangeClothes = 17,
    eTalk = 18,
    eHumanShield = 19,
    eHumanShieldRelease = 20,
    eDragBody = 21,
    ePutInSuitcase = 22,
    eConcealWeapon = 23,
    eHideWeapon = 24,
    eHideInCloset = 25,
    eDropBody = 26,
    eOpenLid = 27,
    eCloseLid = 28,
    eUseKeyCard = 29,
    eGrab = 30,
    eRelease = 31,
    eClimbHatch = 32,
    eStrangleInElevator = 33,
    ePutItemElevator = 34,
    ePlaceItem = 35,
    ePlaceBomb = 36,
    eRetrieveItem = 37,
    eJumpBalcony = 38,
    eActionKill = 39,
    eElevatorButton = 40,
    ePlace = 41,
    eRetrieve = 42,
    eUseSwitch = 43,
    eGeneric = 44,
    eHideBodyOnTable = 45,
    ePlaceItemToPos = 46,
    eHitmanUseWeaponStorage = 47,
    eBreakUtilBox = 48,
    eUseLightSwitch = 49,
    eUseFireAlarm = 50,
    eExitKeyhole = 51,
    eExitCloset = 52,
    eSurrendWeapon = 53,
    eStealTape = 54,
    eADisposeBodyToDumpster = 55,
    eADisposeBodyToCrate = 56,
    eADisposeBodyGarbageTruck = 57,
    eAThrowRail = 58,
    eAThrowChute = 59,
    eLast = 60
};

class ZActionMenuFade : public CWinEvent<ZWINDOW> {
public:
    ZActionMenuFade() {}
    virtual ~ZActionMenuFade() {}
    virtual void Init();
    virtual void FrameUpdate();
    virtual void SetVisibility(float fVis) = 0;
    void Enable();
    void Disable();
    virtual void SetModified(bool bModified);
    static int32 m_lFadeAllInstances;
    static int32 m_lNumFadingInstances;
    ZWINPIC *m_pMoreSymbol; // 0x30
    ZWINPIC *m_pFocusBar; // 0x34
    ZWINPIC *m_pButtonSymbol; // 0x38
    bool m_bMenuOpen; // 0x3c
    bool m_bInitsDone; // 0x3d
    bool m_bDisabled; // 0x3e
    unsigned char unknown_03f[0x1];
    zstring m_sScratchPad; // 0x40
    float m_fVisibility; // 0x4c
    float m_iCurrentAlpha; // 0x50
};

class ZActionMenuBase : public ZActionMenuFade {
public:
    struct sActionEntry {
        ZLINEOBJ *m_pText;
        ZLINEOBJ *m_pTextOutline;
        float m_fPrio;
        V3 m_v3Position;
        ZAction *pAction;
        ZGEOM *pActionObject;
        EHM3Action m_eActionType;
        ZItem *pExtra;
    };

    ZActionMenuBase() { m_ActionEntrys.m_lNrEntries = 0; }
    virtual void UpdateEntryList();
    virtual void SetVisibility(float fVis);
    virtual void FrameUpdate();
    virtual void CheckSetRemainingActions() = 0;
    virtual bool IgnoreAction(ZAction *pAction) = 0;
    bool IgnoreObject(ZGEOM *pObject);
    void PostInit();
    virtual void PostInit2();
    sActionEntry GetFocused(bool bFast);
    EEventPriority GetEventPriority() const;
    void CopyData(ZEventBase *pSource);
    void Init();
    void End();
    bool Open();
    bool FocusDown();
    bool FocusUp();
    void Close();
    void ClearLastRetrieved();
    virtual void SetModified(bool bModified);
    void UpdateAllEntryPos();
    ZLINEOBJ *GetLineObject(bool bShadow);
    void ConvertInputRefs();
    void Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0);
    ZStackArrayInsert<42, sActionEntry, float> m_ActionEntrys; // 0x54
    bool m_bChanged; // 0x790
    unsigned char unknown_791[0x1];
    ZMSG m_msgAction_GetActionList; // 0x792
    bool m_bSkipFrame; // 0x794
    bool m_bInitDraw; // 0x795
    unsigned char unknown_796[0x2];
    ZColorSet *m_pGreyishColorset; // 0x798
    REF m_rActiveLineObjectsGroup; // 0x79c
    ZGROUP *m_pActiveLineObjectsGroup; // 0x7a0
    REF m_rMoreSymbol; // 0x7a4
    REF m_rFocusBar; // 0x7a8
    REF m_rButtonSymbol; // 0x7ac
    REF m_rBigButtonSymbol_PcOnly; // 0x7b0
    REF m_rButtonSymbolChar_PcOnly; // 0x7b4
    REF m_rButtonSymbolChar_PcOnlyOutline; // 0x7b8
    float m_fXPos; // 0x7bc
    float m_fYPos; // 0x7c0
    float m_fAddActionMenuOffsetFromSymbol; // 0x7c4
    uint32 m_lCurrentFocused; // 0x7c8
    int32 m_lFocusYOffset; // 0x7cc
    sActionEntry m_LastRetrievedEntry; // 0x7d0
    bool m_bActionMenuThis; // 0x7f8
    unsigned char unknown_7f9[0x3];
};

class ZPickupMenu : public ZActionMenuBase {
public:
    ZPickupMenu() {}
    virtual ~ZPickupMenu();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
    void UpdateEntryList();
    void CheckSetRemainingActions();
    bool IgnoreAction(ZAction *pAction);
    ZAction *PickupFast();
    zstring DecideActionText(ZAction *pAction, ZGEOM *pObject);
};

namespace RTP { struct ZPropertyInfo; }
class ZActionMenu : public ZActionMenuBase {
public:
    ZActionMenu() {}
    virtual ~ZActionMenu();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
    void UpdateEntryList();
    sActionEntry ActionFast();
    virtual void ForceUpdateEntryList();
    void MakePlaceActionAsDefaultAction();
    void MakeRetrieveActionAsDefaultAction();
    void CheckSetRemainingActions();
    bool IgnoreAction(ZAction *pAction);
    bool IsDisplayedContainerMenuInTheEntryList();
    ZItem *GetPlaceableItem(ZItemContainer *pItemContainer);
    ZItem *GetRetrievableItem(ZItemContainer *pItemContainer);
    bool IsItemPickupable(REF rItem);
    bool IsItemContainerHasPlaceItamAction(ZItemContainer *pItem);
    bool IsItemContainerHasRetrieveItamAction(ZItemContainer *pItem);
    bool IsPlaceActionAvailable();
    bool IsRetrieveActionAvailable();
    int32 NumOfRetrievableItems(ZItemContainer *pItemContainer);
    int32 NumOfPlaceableItems(ZItemContainer *pItemContainer);
    bool SetPlaceRetrieveOneItemText(sActionEntry &actionentry);
    void SetDisplayedContainerAction(ZAction *pAction) { m_pDisplayedContainerAction = pAction; }
    void SetForceCloseContainerMenu(bool bForceClose) { m_bForceCloseContainerMenu = bForceClose; }
    bool IsForceCloseContainerMenu() const { return m_bForceCloseContainerMenu; }
private:
    ZAction *m_pDisplayedContainerAction; // 0x7fc
    bool m_bForceCloseContainerMenu; // 0x800
    unsigned char unknown_801[0x3];
};

class ZDropDisplay : public ZActionMenuFade {
public:
    ZDropDisplay() {}
    virtual ~ZDropDisplay();
    virtual void Init();
    virtual void Init2();
    void ConvertInputRefs();
    virtual void FrameUpdate();
    virtual void SetVisibility(float fVis);
    virtual void SetModified(bool bModified);
    void Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    EEventPriority GetEventPriority() const;
    void CopyData(ZEventBase *pSource);
    REF m_rText;
    REF m_rTextOutline;
    REF m_rFocusBar;
    REF m_rButtonSymbol;
    REF m_rBigButtonSymbol_PcOnly;
    REF m_rButtonSymbolChar_PcOnly;
    REF m_rButtonSymbolChar_PcOnlyOutline;
    float m_fXPos;
    float m_fYPos;
    bool m_bDisplayingDrop;
    unsigned char unknown_079[3];
    ZCHAROBJ *m_pText;
    ZCHAROBJ *m_pTextOutline;
    V3 m_pFocusBarPos;
    V3 m_pTextPos;
    V3 m_pButtonPos;
    float m_fAddActionMenuOffsetFromSymbol;
    ZItem *m_pOldRHandItem;
    ZItem *m_pOldLHandItem;
    bool m_bDragging;
    unsigned char unknown_0b5[3];
};

class ZContainerMenu : public CWinEvent<ZWINDOW> {
public:
    struct sContainerEntry {
        ZLINEOBJ *m_pText;
        ZLINEOBJ *m_pTextOutline;
        V3 m_v3Position;
        ZHM3ActionControl::EHM3Action m_eActionType;
        ZItemContainer *pItemContainer;
        ZItem *pItem;
    };

    ZContainerMenu();
    virtual ~ZContainerMenu();
    virtual void PostInit2();
    virtual void FrameUpdate();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    EEventPriority GetEventPriority() const;
    void CopyData(ZEventBase *pSource);
    void Init();
    void End();
    void Open(bool bPlaceItemAcions, ZItemContainer *pItemContainer);
    bool FocusDown();
    bool FocusUp();
    void Close();
    ZLINEOBJ *GetLineObject(bool bShadow);
    void ConvertInputRefs();
    void UpdateAllEntryPos();
    sContainerEntry GetFocused();
    void AddEntry(REF rItem);
    void Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0);
    void CreatePlaceEntries();
    void CreateRetrieveEntries();
    ZStackArrayInsert<42, sContainerEntry, float> m_ContainerEntrys; // 0x30
    bool m_bDisabled; // 0x61c
    bool m_bChanged; // 0x61d
    ZMSG m_msgAction_GetActionList; // 0x61e
    bool m_bMenuOpen; // 0x620
    bool m_bSkipFrame; // 0x621
    bool m_bInitDraw; // 0x622
    unsigned char unknown_623[0x1];
    uint32 m_lCurrentFocused; // 0x624
    ZWINPIC *m_pFocusBar; // 0x628
    bool m_bPlaceItemActions; // 0x62c
    unsigned char unknown_62d[0x3];
    ZItemContainer *m_pItemContainer; // 0x630
    zstring m_sScratchPad; // 0x634
    ZGROUP *m_pActiveLineObjectsGroup; // 0x640
    ZColorSet *m_pGreyishColorset; // 0x644
    float m_fXPos; // 0x648
    float m_fYPos; // 0x64c
    REF m_rFocusBar; // 0x650
    REF m_rActiveLineObjectsGroup; // 0x654
};

typedef char check_zdropdisplay_size[(sizeof(void *) != 4 || (sizeof(ZDropDisplay) == 0xb8)) ? 1 : -1];

#endif
