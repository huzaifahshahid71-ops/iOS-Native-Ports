#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZITEM_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZITEM_H

class ZItemState;

struct REFTAB;

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/enginedata/materialdescriptiondb.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/system/poolallocator.h"
#include "engine/system/poolallocreftab.h"

enum {
    ITEM_RESOURCE_ID = 0x4954454d // 'ITEM'
};

enum ITEMSTATE {
    IS_NORMAL = 1,
    IS_HIDE = 2,
    IS_SHOW = 4,
    IS_ACTIVATE = 8,
    IS_ACTIVATE2 = 16,
    IS_EXTRA1 = 32,
    IS_EXTRA2 = 64,
    IS_LASTITEM = 128,
    IS_FORCE32 = 2147483647
};

enum eDamageType {
    LETHAL = 0,
    TRANQUILIZING = 1
};

enum ITEMHANDS {
    IH_NONE = 0,
    IH_ONEHANDED = 1,
    IH_TWOHANDED = 2,
    IH_FORCE32 = 2147483647
};

enum ITEMSIZE {
    ITEMSIZE_SMALL = 0,
    ITEMSIZE_LARGE = 1,
    ITEMSIZE_FORCE32 = 2147483647
};

enum WEAPONTYPE {
    WT_PISTOL = 0,
    WT_REVOLVER = 1,
    WT_SUBMACHINEGUN = 2,
    WT_MACHINEGUN = 3,
    WT_RIFLE = 4,
    WT_PUMPGUN = 5,
    WT_SHOTGUN = 6,
    WT_ROCKETLAUNCHER = 7,
    WT_KNIFE = 8,
    WT_PIANO = 9,
    WT_OTHER = 10,
    WT_GRENADE = 11,
    WT_MOLOTOV = 12,
    WT_CLOSECOMBAT = 13,
    WT_FORCE32 = 2147483647
};

enum WEAPONOPERATION {
    WO_MANUAL = 1,
    WO_SEMIAUTO = 2,
    WO_FULLAUTO = 4,
    WO_FULLAUTO3 = 8,
    WO_FORCE32 = 2147483647
};

#include "engine/zstdlib/zbitfield.h"

typedef char check_zbitfield_weaponoperation_size[(sizeof(ZBitfield<WEAPONOPERATION>) == 4) ? 1 : -1];
typedef char check_zbitfield_weaponoperation_align[(__alignof__(ZBitfield<WEAPONOPERATION>) == 4) ? 1 : -1];

class ZGEOM;
class ZItemWeapon;
class ZPoolAllocRefTab;
class ZPoolAllocLinkSortRefTab;
class ZItemTemplateAmmo;
class ZAction;
class ZItem;
class ZItemContainer;

#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/audio/sounddefowner.h"
#include "engine/serializerlib/ext_zmsg.h"

namespace RTP { struct ZPropertyInfo; }
class CCom;
class ZGEOMCLASSINFO;
class ZItemTemplate : public ZGROUP {
    friend struct cProperties;
    friend class ZKnifeThrower;
public:
    ZItemTemplate(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZItemTemplate();
    virtual ZItem *CreateItem(ZGROUP *pDest, uint32 lItemResourceId, bool bForceVisibleState, bool bVisibleState);
    virtual ZItem *CreateItemAndActuallyUseDestinationParameter(ZGROUP *pDest, uint32 lItemResourceId, bool bForceVisibleState, bool bVisibleState);
    virtual uint32 GetItemClassId() const;
    virtual void StateNotify(ZGEOM *pStateGeom, int32 lStateBits);
    virtual void SetStates(CCom *pCom);
    virtual bool ModifyState(CCom *pCom);
    virtual void SetStateGeometry(ZItem *pItem, ZGEOM *pStateGeom);
    virtual REFTAB *GetAvailableStates() const;
    virtual REFTAB *GetStates() const;
    virtual bool CheckStateExists(ITEMSTATE lState, const char *pStateName);
    virtual void FindStateGeoms(REFTAB *prtStateGeoms, ITEMSTATE lState, const char *pszGeomName);
    virtual void FindMainState(REFTAB *prtStateGeoms);
    virtual ITEMHANDS GetItemHands() const;
    virtual void SetItemHands(ITEMHANDS hands);
    virtual ITEMSIZE GetItemSize() const;
    virtual ZGEOM *GetMainPos();
    virtual ZGEOM *GetCenterPos();
    virtual ZGEOM *GetCameraPos();
    virtual uint32 GetMaterial();
    bool GetSendImpactEvent() const { return m_bSendImpactEvent; }
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void ClassInit();
    void CopyData(const ZGEOM *pZSourceGeom);

protected:
    struct StateEntry {
        ITEMSTATE state;
        REF geometry;
    };
    typedef char check_stateentry_size[(sizeof(void *) != 4 || (sizeof(StateEntry) == 8)) ? 1 : -1];
    ITEMHANDS m_eItemHands;   // 0x4c
    ITEMSIZE m_eItemSize;   // 0x50
    bool m_bIsVisibleToNPCs;  // 0x54
    unsigned char unknown_055[3];
    REF m_rInventoryPicture;  // 0x58
    REF m_rPointerPicture;   // 0x5c
    REF m_rPointerContextPicture;  // 0x60
    REFTAB *m_pStates;   // 0x64
    ZMSG m_msgSetItemState;   // 0x68
    ZMSG m_msgGetItemSettings;  // 0x6a
    AUDIOREF m_rMaterial;   // 0x6c
    bool m_bSendImpactEvent;  // 0x70
    unsigned char unknown_071[3];
};

typedef char check_zitemtemplate_size[(sizeof(void *) != 4 || (sizeof(ZItemTemplate) == 0x74)) ? 1 : -1];
typedef char check_zitemtemplate_align[(sizeof(void *) != 4 || (__alignof__(ZItemTemplate) == 4)) ? 1 : -1];

class ISerializerStream;

class ZItemTemplateWeapon : public ZItemTemplate {
    friend struct cProperties;
    friend struct ZItemTemplateWeaponLayoutCheck;
    friend class ZItemWeapon;

public:
    enum ESoundType {
        eDryFire = 0,
        eShot = 1,
        eFlyBy = 2
    };

    ZItemTemplateWeapon(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZItemTemplateWeapon();
    virtual ZItem *CreateItemAndActuallyUseDestinationParameter(ZGROUP *pDest, uint32 lItemResourceId);
    virtual void DestroyItem(ZItem *pItem);
    virtual float GetRecoil() const;
    virtual bool CanHaveMagazines() const;
    virtual bool CanFireProjectiles() const;
    virtual void SetCanFireProjectiles(bool bOnOff);
    virtual bool HasSniperMode() const;
    virtual WEAPONTYPE GetWeaponType() const;
    virtual uint32 GetWeaponOperations() const;
    virtual float GetTimeBetweenShots() const;
    virtual ZItemTemplateAmmo *GetAmmoTemplate(int32 Num) const;
    virtual float GetMuzzleVelocity() const;
    virtual float GetNearRange() const;
    virtual float GetFarRange() const;
    virtual float GetPrecisionDegrees() const;
    virtual int32 GetDefaultProjectilesPerMagazine() const;
    virtual float GetCartridgeSpeed();
    virtual WEAPONOPERATION SelectNextWeaponOperation(WEAPONOPERATION wo) const;
    virtual float CalcDamage(const ZItemWeapon *pWeapon, float range) const;
    virtual float CalcImpact(const ZItemWeapon *pWeapon, float range) const;
    virtual REFTAB *GetWeaponParts();
    virtual ZGEOM *GetMuzzleFire() const;
    virtual ZGEOM *GetMuzzleSmoke() const;
    virtual ZGEOM *GetMuzzleLight() const;
    virtual ZGEOM *GetCartridge() const;
    virtual ZGEOM *GetMuzzleEffect() const;
    virtual void CopyData(const ZGEOM *Source);
    virtual bool ModifyState(CCom *pCom);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    void SetStates(CCom *pCom);
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool PostLoad(ISerializerStream &stream);
    ZItem *CreateItem(ZGROUP *pDest, uint32 lItemResourceId, bool bForceVisibleState, bool bVisibleState);
    void ClassInit();
    uint32 GetItemClassId() const;
    ZSDOwner &GetSoundDef() { return m_SoundDef; }
    ZGEOM *GetProjectileAlign() const { return m_pProjectileAlign; }
    ZGEOM *GetCartridgeAlign() const { return m_pCartridgeAlign; }
    ZGEOM *GetMuzzleFlashAlign() const { return m_pMuzzleFlashAlign; }
    ZGEOM *GetMuzzleSmokeAlign() const { return m_pMuzzleSmokeAlign; }

protected:
    ZSDOwner m_SoundDef;   // 0x74
    ZMSG m_msgSetSniperQuality;  // 0x84
    ZMSG m_msgSetSniperOrgGeometryMat; // 0x86
    ZMSG m_msgSetSniperOrgGeometryPos; // 0x88
    ZMSG m_msgSetSniperOverlay;  // 0x8a
    REF m_rMuzzleSmoke;   // 0x8c
    REF m_rMuzzleFire;   // 0x90
    REF m_rMuzzleLight;   // 0x94
    REF m_rMuzzleSmokeAlign;  // 0x98
    REF m_rMuzzleFireAlign;   // 0x9c
    ZBitfield<WEAPONOPERATION> m_WeaponOperations; // 0x0a0
    WEAPONTYPE m_eWeaponType;  // 0x0a4
    REFTAB m_AmmoTemplate;   // 0x0a8
    float m_fMuzzleVelocity;  // 0x0c4
    float m_fPrecisionDeg;   // 0x0c8
    float m_fNearRange;   // 0x0cc
    float m_fFarRange;   // 0x0d0
    float m_fDamageMultiplier;  // 0x0d4
    float m_fImpact;   // 0x0d8
    float m_fTimeBetweenShot;  // 0x0dc
    bool m_bCanFireProjectiles;  // 0x0e0
    bool m_bCanHaveMagazines;  // 0x0e1
    bool m_bSniperMode;   // 0x0e2
    unsigned char unknown_0e3[1];
    REFTAB m_WeaponParts;   // 0x0e4
    REF m_rWeaponFlash;   // 0x100
    uint32 m_lNumInstances;   // 0x104
    float m_fCartridgeSpeed;  // 0x108
    M33 m_mFireRelative;   // 0x10c
    V3 m_vFireRelative;   // 0x130
    float m_fFireLength;   // 0x13c
    float m_fFireAngle;   // 0x140
    ZItemWeapon **m_pWeaponInstances; // 0x144
    uint32 m_lInstanceIndex;  // 0x148
    ZGEOM *m_pProjectileAlign;  // 0x14c
    ZGEOM *m_pCartridgeAlign;  // 0x150
    ZGEOM *m_pMuzzleFlashAlign;  // 0x154
    ZGEOM *m_pMuzzleSmokeAlign;  // 0x158
};

typedef char check_zitemtemplateweapon_size[(sizeof(void *) != 4 || (sizeof(ZItemTemplateWeapon) == 0x15c)) ? 1 : -1];
typedef char check_zitemtemplateweapon_align[(sizeof(void *) != 4 || (__alignof__(ZItemTemplateWeapon) == 4)) ? 1 : -1];

// The sniper flag sits between the other two recovered weapon capabilities.
// The check struct is a friend because the members are protected.
#if defined(OPENBLOOD_TARGET_PS2)
struct ZItemTemplateWeaponLayoutCheck {
    typedef char check_zitemtemplateweapon_fireprojectiles_offset[((unsigned int)&(((ZItemTemplateWeapon *)0)->m_bCanFireProjectiles) == 0xe0) ? 1 : -1];
    typedef char check_zitemtemplateweapon_magazines_offset[((unsigned int)&(((ZItemTemplateWeapon *)0)->m_bCanHaveMagazines) == 0xe1) ? 1 : -1];
    typedef char check_zitemtemplateweapon_snipermode_offset[((unsigned int)&(((ZItemTemplateWeapon *)0)->m_bSniperMode) == 0xe2) ? 1 : -1];
    typedef char check_zitemtemplateweapon_timebetweenshot_offset[((unsigned int)&(((ZItemTemplateWeapon *)0)->m_fTimeBetweenShot) == 0xdc) ? 1 : -1];
    typedef char check_zitemtemplateweapon_weapontype_offset[((unsigned int)&(((ZItemTemplateWeapon *)0)->m_eWeaponType) == 0xa4) ? 1 : -1];
    typedef char check_zitemtemplateweapon_weaponoperations_offset[((unsigned int)&(((ZItemTemplateWeapon *)0)->m_WeaponOperations) == 0xa0) ? 1 : -1];
    typedef char check_zitemtemplateweapon_muzzlevelocity_offset[((unsigned int)&(((ZItemTemplateWeapon *)0)->m_fMuzzleVelocity) == 0xc4) ? 1 : -1];
    typedef char check_zitemtemplateweapon_nearrange_offset[((unsigned int)&(((ZItemTemplateWeapon *)0)->m_fNearRange) == 0xcc) ? 1 : -1];
};
#endif

class ZItem : public ZGROUP {
    friend struct cProperties;
    friend struct ZItemLayoutCheck;
    friend class ZCheckVisible;
    friend class ZItemState;

public:
    ZItem(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZItem();
    void SetVisibleToNPCs(bool bValue);
    virtual void CreateFromTemplate();
    virtual void GetItemRootTM(float *m0, float *p0);
    virtual void GetMainItemRootTM(float *m0, float *p0);
    virtual ITEMSTATE GetState() const;
    virtual bool SetState(ITEMSTATE lState, CCom *UserCom);
    virtual void Place(const float *m0, const float *p0);
    virtual REF SetMain(REF rMain);
    virtual ZGEOM *GetMain();
    virtual void GetMainMatPos(float *m0, float *p0, uint32 iBoneId);
    virtual REF SetItemTemplate(REF rItemTemplate);
    virtual ZItemTemplate *GetItemTemplate() const;
    virtual bool VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const;
    virtual REF SetItemOwner(REF rItemOwner, ZGROUP *pNewParent, bool bNotifyInventory, bool bMayBeAddedToVisionSystem);
    virtual ZGEOM *GetItemOwner();
    virtual ZAction *GetAction(uint32 iType);
    virtual void InitPickup();
    virtual void EnablePickup(bool bEnable);
    virtual void OnMoved();
    virtual void OnMoving();
    virtual void Delete();
    virtual ZBaseGeom *Clear(uint32 iGeomClassId);
    virtual ZGEOM *GetMarkedGeom(const char *pGeomName);
    virtual void AddActivate(ZItemState *pItemState, V1 fActivateTime);
    virtual void AddDeactivate(REF rGeom, V1 fDeactivateTime);
    virtual void UpdateActivate();
    virtual void UpdateDeactivate();
    virtual void PostSave(ISerializerStream &stream);
    virtual bool PostLoad(ISerializerStream &stream);
    virtual void CalcCenSize();
    virtual void ClassFrameUpdate();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
#if defined(OPENBLOOD_TARGET_PS2)
    static char s_ItemMemoryBuffer[0x6000 * sizeof(uintptr)];
#else
    // Native records are wider than the PS2's (64-bit pointers in every table
    // header, block and element, and a lazily created free stack costs 632 bytes
    // where the PS2's costs 144). A save state can restore several hundred
    // runtime items, so this pool holds sixteen times the PS2's bytes.
    static char s_ItemMemoryBuffer[0x6000 * sizeof(uintptr) * 2];
#endif
    static ZPoolAllocator s_ItemMemoryAllocator;
    static void NukeIt();
    void PostClassInit2();
    void ClassInit2();
    void CopyData(const ZGEOM *pZSourceGeom);
    void CorrectOwnerDrawMatrix(float *m0, float *p0, ZBaseGeom *pOwnerBaseGeom, uint32 lBoneId);
    void PostClassInit();
    int32 ClassCommand(ZMSG Msg, void *pData);

protected:
    uint32 m_lCurrentState;   // 0x4c ITEMSTATE
    REF m_rItemTemplate;   // 0x50
    bool m_bVisibleToNPCs;   // 0x54
    unsigned char unknown_055[3];
    REF m_rItemOwner;   // 0x58
    REF m_rMain;    // 0x5c
    ZPoolAllocRefTab *m_pStateRemove; // 0x60
    ZPoolAllocRefTab *m_pStateReuse; // 0x64
    ZPoolAllocLinkSortRefTab *m_pDeactivateStates; // 0x68
    ZPoolAllocLinkSortRefTab *m_pActivateStates;   // 0x6c
    ZMSG m_msgSetItemState;   // 0x70
    ZMSG m_msgGetAvailableStates;  // 0x72
    ZMSG m_msgSetItem;   // 0x74
    unsigned char unknown_076[2];
    uint32 m_iVisionID;   // 0x78 SeeableID; the accessors below read and write one byte
    uint8 GetVisionID() const { return m_iVisionID; }
    void SetVisionID(uint8 id) { m_iVisionID = id; }
    float m_fLastUpdatedPosition;  // 0x7c
    unsigned char m_bInMotion;  // 0x80
    bool m_NewItem;    // 0x81
    bool TakeNewItem() {
        m_rItemOwner = 0;
        return m_NewItem;
    }
    unsigned char unknown_082[2];

public:
    static ZMessageResolver m_msgRemoveItemFromInventory;
    static ZMessageResolver m_msgAddItemToInventory;
};

class ZItemWeapon : public ZItem {
    friend struct cProperties;
    friend struct ZItemWeaponLayoutCheck;
    friend class ZHM3ItemWeapon;

public:
    ZItemWeapon(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZItemWeapon();
    virtual void DestroyItem();
    virtual void SetAmmoTemplate(ZItemTemplateAmmo *pAmmoTemplate);
    virtual ZItemTemplateAmmo *GetAmmoTemplate() const;
    virtual void SetTarget(const float *vTarget);
    virtual bool GetTarget(float *vTarget) const;
    virtual V3 &Target();
    virtual WEAPONOPERATION GetWeaponOperation() const;
    virtual void SetWeaponOperation(WEAPONOPERATION wo);
    virtual WEAPONOPERATION SelectNextWeaponOperation();
    virtual void GetFirePosition(float *m0, float *p0);
    virtual ZGEOM *GetMuzzleExitPos();
    virtual void GetRootMuzzleExitPos(V3 &vPos);
    virtual ZItemTemplateWeapon *GetWeaponTemplate() const;
    virtual bool GetBulletInChamber() const;
    virtual void SetBulletInChamber(const bool bBulletInChamber);
    virtual int32 GetProjectilesInMagazine() const;
    virtual void SetProjectilesInMagazine(const int32 lProjectilesInMagazine);
    virtual int32 GetProjectilesPerMagazine() const;
    virtual bool WeaponReady() const;
    virtual void SetUseBulletsFromMagazine(bool bOnOff);
    virtual int32 GetNumOfBulletsPerReloadCycle();
    virtual void ReloadStart();
    virtual void ReloadEnd();
    virtual void ReloadStartActivateAnimation();
    virtual void ChamberStart();
    virtual void ChamberEnd();
    virtual void FireStart();
    virtual void FireEnd();
    virtual void FireRound();
    virtual void EmptyFire();
    virtual void FireRoundActivateAnimation();
    virtual void OnActivateProjectile(ZGEOM *pProjectile);
    virtual ZGEOM *CopyGeom(ZGEOM *pSrcGeom, ZGEOM *pAlignGeom, ZGROUP *pDstGroup, bool bMakeActive);
    virtual void ClassInit2();
    virtual void ClassFrameUpdate();
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    virtual bool SetState(ITEMSTATE lState, CCom *pUserCom);
    virtual bool VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void CreateFromTemplate();
    void PostClassInit2();
    void PostClassInit();
    int32 ClassCommand(ZMSG Msg, void *pData);
    void SetWantSoundEvent(bool bWant) { m_bWantSoundEvent = bWant; }
    static ZMSG m_msgActivate;
    static ZMSG m_msgWeaponFired;

protected:
    V3 m_vTarget;    // 0x84

private:
    REF m_rAmmoTemplate;   // 0x90
    int32 m_lProjectilesInMagazine;  // 0x94
    bool m_bBulletInChamber;  // 0x98
    unsigned char unknown_099[3];
    int32 m_lBurstCount;   // 0x9c
    bool m_bRequestFireRelease;  // 0xa0
    bool m_bReloading;   // 0xa1
    bool m_bChambering;   // 0xa2
    bool m_bTriggerHeld;   // 0xa3
    float m_fTimeLastShot;   // 0xa4

protected:
    WEAPONOPERATION m_eWeaponOperation; // 0xa8

private:
    REFTAB *m_prtWeaponParts;  // 0xac
    REF m_rParticleController;  // 0xb0
    uint32 m_lMuzzleFireIndex;  // 0xb4
    uint32 m_lMuzzleSmokeIndex;  // 0xb8
    uint32 m_lCartridgeIndex;  // 0xbc
    REF m_rMuzzleLight;   // 0xc0
    V3 m_vMuzzleLightAlign;   // 0xc4
    REF m_rSlide;    // 0xd0
    REF m_rClip;    // 0xd4
    bool m_bUseBulletsFromMagazine;  // 0xd8
    bool m_bWantSoundEvent;   // 0xd9
    unsigned char unknown_0da[2];

    static uint32 m_lLastFrameFired;
    static uint32 m_lNumShotsFiredThisFrame;
};

typedef char check_zitem_size[(sizeof(void *) != 4 || (sizeof(ZItem) == 0x84)) ? 1 : -1];
typedef char check_zitem_align[(sizeof(void *) != 4 || (__alignof__(ZItem) == 4)) ? 1 : -1];
typedef char check_zitemweapon_size[(sizeof(void *) != 4 || (sizeof(ZItemWeapon) == 0xdc)) ? 1 : -1];
typedef char check_zitemweapon_align[(sizeof(void *) != 4 || (__alignof__(ZItemWeapon) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZItemLayoutCheck {
    typedef char check_zitem_itemtemplate_offset[((unsigned int)&(((ZItem *)0)->m_rItemTemplate) == 0x50) ? 1 : -1];
    typedef char check_zitem_visionid_offset[((unsigned int)&(((ZItem *)0)->m_iVisionID) == 0x78) ? 1 : -1];
    typedef char check_zitem_inmotion_offset[((unsigned int)&(((ZItem *)0)->m_bInMotion) == 0x80) ? 1 : -1];
};
#endif

#if defined(OPENBLOOD_TARGET_PS2)
struct ZItemWeaponLayoutCheck {
    typedef char check_zitemweapon_target_offset[((unsigned int)&(((ZItemWeapon *)0)->m_vTarget) == 0x84) ? 1 : -1];
    typedef char check_zitemweapon_operation_offset[((unsigned int)&(((ZItemWeapon *)0)->m_eWeaponOperation) == 0xa8) ? 1 : -1];
    typedef char check_zitemweapon_clip_offset[((unsigned int)&(((ZItemWeapon *)0)->m_rClip) == 0xd4) ? 1 : -1];
};
#endif

class ZWeaponTest : public CBaseEvent<ZGROUP> {
    friend struct cProperties;
public:
    ZWeaponTest() {}
    virtual ~ZWeaponTest();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void FrameUpdate();
    virtual void End();
    static ZPropertyInfo Info;
    void SetWeaponState(ITEMSTATE State);
    void FillMagazine();
    void CreateWeapons();

private:
    REF m_rWeaponsGroup;    // 0x30
    ZItemTemplateWeapon *m_pWeaponTemplates[100]; // 0x34
    uint32 m_lWeaponTemplateCount;   // 0x1c4
    ZItemWeapon *m_pWeaponInstancesList[100]; // 0x1c8
    uint32 m_lSelection;    // 0x358
};

typedef char check_zweapontest_size[(sizeof(void *) != 4 || (sizeof(ZWeaponTest) == 0x35c)) ? 1 : -1];

class ZItemAmmo : public ZItem {
    friend struct cProperties;
public:
    ZItemAmmo(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZItemAmmo();
    virtual int32 GetNrProjectiles() const;
    virtual void SetNrProjectiles(int32 lNrProjectiles);
    virtual void AddNrProjectiles(int32 lNrProjectiles);
    virtual void SubNrProjectiles(int32 lNrProjectiles);
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    virtual bool VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;

protected:
    int32 m_lNrProjectiles;   // 0x84
};

typedef char check_zitemammo_size[(sizeof(void *) != 4 || (sizeof(ZItemAmmo) == 0x88)) ? 1 : -1];
typedef char check_zitemammo_align[(sizeof(void *) != 4 || (__alignof__(ZItemAmmo) == 4)) ? 1 : -1];

struct SPlacePose {
    REF rPoseGeom;    // 0x0
    REF rPlacedItem;   // 0x4
};

class ZItemContainer : public ZItem {
    friend struct cProperties;
public:
    ZItemContainer(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZItemContainer();
    virtual void InitItemContainerAction();
    virtual void InsertItem(REF rItem, bool bIgnoreCanContainItem);
    virtual void RemoveItem(REF rItem);
    bool IsContainerFull();
    void EnablePlaceRetrieve(bool bEnable);
    virtual const REFTAB *GetContainedItems() const;
    virtual bool CanContainItem(ZItem *pItem);
    virtual void PostClassInit();
    virtual void ClassFrameUpdate();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void CopyData(const ZGEOM *pSourceGeom);
    virtual bool VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void PostClassInit2();
    void ClassInit2();
    void CreateItemPoses();
    void CreateFromTemplate();
    ZGEOM *OccupyPos(ZItem *pItem);
    void FreePos(ZItem *pItem);

private:
    ZAction *m_pActionPlaceItem;  // 0x84
    ZMSG m_msgRemoveItemFromInventory; // 0x88
    unsigned char unknown_08a[2];
protected:
    REFTAB *m_prtContainedItems;  // 0x8c
private:
    REFTAB m_rDelayedInsertItem;  // 0x90
    REFTAB m_rPlacePoses;   // 0xac
};

typedef char check_zitemcontainer_size[(sizeof(void *) != 4 || (sizeof(ZItemContainer) == 0xc8)) ? 1 : -1];
typedef char check_zitemcontainer_align[(sizeof(void *) != 4 || (__alignof__(ZItemContainer) == 4)) ? 1 : -1];

class ZItemTemplateContainer : public ZItemTemplate {
    friend struct cProperties;
    friend class ZItemContainer;

public:
    ZItemTemplateContainer(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZItemTemplateContainer();
    virtual bool CanContainItem(const ZItem *pItem) const;
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *pSourceGeom);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    uint32 GetItemClassId() const;

protected:
    REFTAB m_ValidItems;   // 0x74
    int32 m_iMaxNumOfItems;   // 0x90
    bool m_bHideItem;   // 0x94
    unsigned char unknown_095[3];
};

typedef char check_zitemtemplatecontainer_size[(sizeof(void *) != 4 || (sizeof(ZItemTemplateContainer) == 0x98)) ? 1 : -1];
typedef char check_zitemtemplatecontainer_align[(sizeof(void *) != 4 || (__alignof__(ZItemTemplateContainer) == 4)) ? 1 : -1];

class ZItemTemplateAmmo : public ZItemTemplate {
    friend struct cProperties;
public:
    ZItemTemplateAmmo(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZItemTemplateAmmo();
    virtual int32 GetDefaultProjectilesPerMagazine() const;
    virtual int32 GetProjectilesPerShot() const;
    virtual float GetNearDamage() const;
    virtual float GetFarDamage() const;
    virtual TEnumID GetMaterialEnumId() const;
    virtual bool GetSplashDamage() const;
    virtual bool GetCanPenetrate() const;
    virtual ZGEOM *GetProjectile() const;
    virtual ZGEOM *GetCartridge() const;
    virtual ZGEOM *GetProjectileInstance();
    virtual eDamageType GetDamageType() const;
    virtual void LoadSave(ISerializerStream &stream, const bool isSaving);
    virtual void ClassInit();
    virtual void PostClassInit();
    virtual void CopyData(const ZGEOM *Source);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void ClassInit2();
    void SetStates(CCom *pCom);
    uint32 GetItemClassId() const;
    bool GetUseImpactSound() const { return m_bUseImpactSound; }

protected:
    int32 m_lProjectilesPerMagazine; // 0x74
    int32 m_lProjectilesPerShot;  // 0x78
    float m_fNearDamage;   // 0x7c
    float m_fFarDamage;   // 0x80
    bool m_bSplashDamage;   // 0x84
    bool m_bUseImpactSound;   // 0x85
    unsigned char unknown_086[2];
    TEnumID m_MaterialEnumId;  // 0x88
    REF m_rProjectile;   // 0x8c
    REF m_rCartridge;   // 0x90
    eDamageType m_eDamageType;  // 0x94
    REF *m_pProjectileList;   // 0x98
    uint32 m_lProjectileListSize;  // 0x9c
    uint32 m_lProjectileCurrent;  // 0xa0
};

typedef char check_zitemtemplateammo_size[(sizeof(void *) != 4 || (sizeof(ZItemTemplateAmmo) == 0xa4)) ? 1 : -1];
typedef char check_zitemtemplateammo_align[(sizeof(void *) != 4 || (__alignof__(ZItemTemplateAmmo) == 4)) ? 1 : -1];

enum ITEMDEST {
    ID_ITEM = 0,
    ID_PARENT = 1,
    ID_OWNER = 2,
    ID_ROOT = 3,
    ID_FORCE32 = 2147483647
};

class ZItemState : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZItemState();
    virtual ~ZItemState() {}
    virtual bool PostLoad(ISerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init();
    virtual int32 Command(ZMSG Msg, void *pData);
    virtual void End();
    virtual void SetItemGeometry(ZItemTemplate *pItemTemplate, ZItem *pItem);
    virtual void GetItemSettings(CCom *pCom);
    virtual ZGEOM *GetUseGeom(ZItem *pItem);
    virtual bool IsMain();
    virtual void EnableCamera(ZCAMERA *pZCamera);
    static ZPropertyInfo Info;

protected:
    ZMSG m_msgItemStateCreate;  // 0x30
    ZMSG m_msgSetItemState;   // 0x32
    ZMSG m_msgGetItemSettings;  // 0x34
    unsigned char unknown_036[2];
    ZBitfield<ITEMSTATE> m_lStateBits; // 0x38
    bool m_bIsMain;    // 0x3c
    unsigned char unknown_03d[3];
    ITEMDEST m_lDestination;  // 0x40
    float m_fActivateDelay;   // 0x44
    float m_fDeactivateTime;  // 0x48
    bool m_bReuseStateGeom;   // 0x4c
    bool m_bAutoRemove;   // 0x4d
    unsigned char unknown_04e[2];
    ZRTString m_sAnimName;   // 0x50
    REF m_rUseGeom;    // 0x54
    bool m_bOnlyVisible;   // 0x58
    unsigned char unknown_059[3];
};

typedef char check_zitemstate_size[(sizeof(void *) != 4 || (sizeof(ZItemState) == 0x5c)) ? 1 : -1];

class ZItemStateProjectile : public ZItemState {
public:
    ZItemStateProjectile() {}
    virtual ~ZItemStateProjectile() {}
    virtual const ZPropertyInfo &GetProperties() const;
    virtual ZGEOM *GetUseGeom(ZItem *pItem);
    static ZPropertyInfo Info;
};

typedef char check_zitemstateprojectile_size[(sizeof(void *) != 4 || (sizeof(ZItemStateProjectile) == 0x5c)) ? 1 : -1];

extern const char *FireShot2Control;
extern int g_lBlockFire;

#endif
