#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3ITEMS_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3ITEMS_H

#include "engine/serializerlib/ext_zmsg.h"
#include "engine/zstdlib/zstackarray.h"
#include "openblood/engine_types.h"
#include "engine/geomsextend/zitem.h"
#include "engine/zstdlib/reftab.h"
#include "engine/geomsbase/cbaseevent.h"
#include "hitman3/characters/hm3itemtype.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "engine/geomsextend/allocmany.h"

// The ZGROUP -> ZItem -> ZItemWeapon -> ZHM3ItemWeapon chain. Member widths
// and offsets come from analysis/recovered-types.h.
namespace Animation {
struct Header;
struct ActiveAnimation;
}
class ZHM3ClipParticleControl;
class ZLNKOBJ;

struct ZHM3ItemWeaponLayoutCheck;
class ZHM3ItemTemplateWeapon;

class ZHM3ItemWeaponCustom;

class ZHM3ItemWeapon : public ZItemWeapon {
    friend struct cProperties;
    friend struct ZHM3ItemWeaponLayoutCheck;
    friend struct ZHM3WeaponsControl;

public:
    ZHM3ItemWeapon(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3ItemWeapon();
    virtual EHM3ItemType GetHM3ItemType() const;
    virtual void ChamberActivateAnimation();
    virtual void UseItemActivateAnimation();
    virtual const char *GetAnimNameActorReload(int nNum) const;
    virtual const char *GetAnimNameActorChamber() const;
    virtual int32 GetClipBoneNr() const;
    virtual void InitializeMetaKeyEvents(Animation::Header *pAnim);
    virtual void UpdateMetaKeyEvents();
    virtual void UpdateReloadShellAnim();
    virtual void UpdateReloadShellAnimMetaKeys();
    virtual bool FireAnimCallback(Animation::ActiveAnimation *pZBoneAnim, float fCallBackStartFrame, float fFrame, REF rGeomRef);
    bool ReloadSoundCallback(Animation::ActiveAnimation *pZBoneAnim, float fCallBackStartFrame, float fFrame, REF rGeomRef);
    virtual bool IsDetectable();
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual int AnimCallBackToId(ActiveAnimCB cb);
    virtual ActiveAnimCB AnimCallBackFromId(int id);
    Animation::Header *GetAnimChamber() const { return m_pAnimChamber; }
    virtual bool WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const;
    virtual void ClassInit2();
    virtual void PostClassInit();
    virtual void ClassFrameUpdate();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void CopyData(const ZGEOM *Source);
    virtual void ReloadStart();
    virtual void ReloadEnd();
    virtual void ReloadStartActivateAnimation();
    virtual void FireRound();
    virtual void FireRoundActivateAnimation();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    ZHM3ItemWeapon *GetBloodyVersionOfWeapon();
    void PostClassInit2();
    void CreateFromTemplate();
    void OnActivateProjectile(ZGEOM *pProjectile);
    bool GetTarget(float *vTarget) const;
    void EmptyFire();
    bool IsUndetectable();
    SREF PlaySound(uint32 Entry, int32 Event);
    void PlayReloadSound(float fStartOffset);
    V3 &Target();
    void SetShellAnimFrameNr(float fFrameNr);
    void UpdateRecoil();
    void FireRecoil();
    void GetRecoil(float *v0);
    void SetIsDualWeapon(bool bOnOff) { m_bDualWeapon = bOnOff; }
    bool IsDualWeapon() const { return m_bDualWeapon; }
    ZHM3ItemTemplateWeapon *GetHM3WeaponTemplate() const;
    ZHM3ClipParticleControl *GetClipParticleControl() const;
    ZHM3ClipParticleControl *GetReloadClipParticleControl() const;

protected:
    float m_fRecoilValues[5];  // 0xdc
    float m_fRecoilDamping;   // 0xf0
    float m_fRecoilShotImpact;  // 0xf4
    float m_fRecoilMasterValue;  // 0xf8
    Animation::Header *m_pAnimReload;   // 0xfc
    Animation::Header *m_pAnimFire;   // 0x100
    Animation::Header *m_pAnimChamber;   // 0x104
    Animation::Header *m_pAnimUse;   // 0x108
    int32 m_iClipBoneNr;   // 0x10c
    int32 m_nCurFrame;   // 0x110
    V3 m_vClipPosOld;   // 0x114
    bool m_bDualWeapon;   // 0x120
    bool m_bBeingReloaded;   // 0x121
    bool m_bSixShooter;   // 0x122
    unsigned char unknown_123[1];

public:
    ZLNKOBJ *m_pGround;   // 0x124

protected:
    SREF m_rCurrentSound;   // 0x128
    Animation::ActiveAnimation *m_pBoneAnim;  // 0x12c
    ZStackArrayInsert<5, int, float> m_MetaKeyEvents; // 0x130
};

typedef char check_zhm3itemweapon_size[(sizeof(void *) != 4 || (sizeof(ZHM3ItemWeapon) == 0x15c)) ? 1 : -1];
typedef char check_zhm3itemweapon_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ItemWeapon) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ItemWeaponLayoutCheck {
    typedef char check_zhm3itemweapon_recoil_offset[((unsigned int)&(((ZHM3ItemWeapon *)0)->m_fRecoilValues) == 0xdc) ? 1 : -1];
    typedef char check_zhm3itemweapon_clipbone_offset[((unsigned int)&(((ZHM3ItemWeapon *)0)->m_iClipBoneNr) == 0x10c) ? 1 : -1];
    typedef char check_zhm3itemweapon_dualweapon_offset[((unsigned int)&(((ZHM3ItemWeapon *)0)->m_bDualWeapon) == 0x120) ? 1 : -1];
    typedef char check_zhm3itemweapon_metakey_offset[((unsigned int)&(((ZHM3ItemWeapon *)0)->m_MetaKeyEvents) == 0x130) ? 1 : -1];
};
#endif

// ZHM3ItemTemplateWeapon extends the engine weapon template with the HM3
// presentation and recoil data.
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;

#include "engine/zstdlib/zrtstring.h"
#include "openblood/crt.h"

typedef char check_zrtstring_size[(sizeof(void *) != 4 || (sizeof(ZRTString) == 4)) ? 1 : -1];

enum _EOSD_SPRITE_ID {
    SI_W_M4A1_COSTUM = 0,
    SI_W_MP5_COSTUM = 1,
    SI_W_PISTOL_COSTUM = 2,
    SI_W_WA2000_COSTUM = 3,
    SI_W_SPAS_12_COSTUM = 4,
    SI_HEALTH_BAR = 5,
    SI_TENSE_BAR = 6,
    SI_TENSE_INDICATOR = 7,
    SI_COMPASS = 8,
    SI_CLOSECOMBAT = 9,
    SI_ITEM = 10,
    SI_SECOVERLAY1 = 11,
    SI_SECOVERLAY2 = 12,
    SI_SECOVERLAY3 = 13,
    SI_CROSSHAIRS = 14,
    SI_XBOXL_FRIENDREQUEST = 15,
    SI_XBOXL_GAMEINVITE = 16,
    SI_NUM_OF_SPRITES = 17,
    SI_NOSPRITE = 18
};

typedef int32 EOSD_SPRITE_ID;

enum EHM3ItemCategory {
    GUN = 0,
    SMG = 1,
    NONCONCEALABLE = 2,
    KNIFE = 3,
    BOMB = 4,
    SYRINGE = 5,
    FIBER_WIRE = 6,
    NUM_OF_CATEGORIES = 7,
    NONE_SPECIFIED = 8
};

class ZHM3ItemTemplate;

struct ZHM3ItemTool {
    static void GetCenSize(ZGEOM *pGeom, float *v3Cen, float *v3Size);
    static void GetBBOffsetSize(ZGEOM *pGeom, float *vOffset, float *vSize);
    static ZHM3ItemTemplate *GetHM3ItemTemplate(ZItem *pItem);
    static ZHM3ItemTemplateWeapon *GetHM3ItemTemplateWeapon(ZItem *pItem);
    static const char *GetHM3ItemName(EHM3ItemType itemType);
    static EHM3ItemType GetHM3Type(const char *szName);
    static EHM3ItemType GetHM3Type(ZItem *pItem);
    static EOSD_SPRITE_ID GetHM3OSDSpriteID(EHM3ItemType itemType);
    static bool IsShootingWeapon(EHM3ItemType itemType);
    static bool IsCustomWeapon(EHM3ItemType itemType);
    static bool SpriteSizeLarge(EHM3ItemType itemType);
    static EHM3ItemCategory GetItemCategory(EHM3ItemType itemType);
    static int32 MaxNumOfItem(EHM3ItemCategory eITemCategori);
};

class ZHM3ItemTemplateWeapon : public ZItemTemplateWeapon {
    friend struct cProperties;
    friend struct ZHM3ItemTemplateWeaponLayoutCheck;
    friend class ZHM3ItemWeaponCustom;
    friend class ZHitman3;

public:
    enum EHM3RecoilRandom {
        eNoRandom = 0,
        eXRandom = 1,
        eYRandom = 2,
        eXYRandom = 3
    };

    enum EHM3WeaponScope {
        eNoScope = 0,
        eNormal = 1,
        eHiTech = 2
    };

    enum ESilencerType {
        eNotSilent = 0,
        eSilentLowVelocityAmmo = 1,
        eSilentUpTo20 = 2,
        eSilentOver20 = 3,
        eSilentWithNoEvent = 4
    };

    enum ESoundType {
        eReload = 3,
        eDraw = 4,
        eHolster = 5,
        ePickUp = 6,
        eDrop = 7,
        eShotClank = 8,
        eSilenced1 = 9,
        eSilenced2 = 10,
        eAmmo1 = 11,
        eAmmo2 = 12,
        eAmmo3 = 13,
        eZoomIn = 14,
        eZoomOut = 15
    };

    ZHM3ItemTemplateWeapon(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3ItemTemplateWeapon();
    virtual EHM3ItemType GetHM3ItemType() const;
    virtual EHM3RecoilRandom GetRecoilRandom() const;
    virtual float GetRecoilStrengthX() const;
    virtual float GetRecoilStrengthY() const;
    virtual bool GetLaserIndicator() const;
    virtual bool GetRedDot() const;
    virtual bool CanPackIntoSuitcase() const;
    virtual EHM3WeaponScope GetScope() const;
    virtual ESilencerType GetSilencerType() const;
    virtual float GetWeaponStrength();
    virtual ZAnimVariationHandle Get1stPersonAimId();
    virtual ZAnimVariationHandle Get1stPersonRecoilId();
    virtual const char *GetAnimNameActorReload(int nNumOfReloads) const;
    virtual const char *GetAnimNameActorChamber() const;
    virtual ZHM3ClipParticleControl *GetClipParticleControl(bool bReload) const;
    virtual void ClassInit2();
    virtual void CopyData(const ZGEOM *Source);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    uint32 GetItemClassId() const;
    bool HasSniperMode() const;
    float GetDamageMultiplier() const { return m_fDamageMultiplier; }
    void SetPrecisionDegrees(float fPrecision);
    void GetClipParticle(REF &rRef);
    void SetClipParticle(const REF &rRef);
    void GetFireShellParticle(REF &rRef);
    void SetFireShellParticle(const REF &rRef);
    bool PostLoad(ISerializerStream &stream);
    void ClassInit();

protected:
    ZAnimVariationHandle m_1stPersonAimId;   // 0x15c
    ZAnimVariationHandle m_1stPersonRecoilId;  // 0x15e
    EHM3ItemType m_eHM3ItemType;    // 0x160
    ZHM3ClipParticleControl *m_pClipParticleControl; // 0x164
    ZHM3ClipParticleControl *m_pFireShellParticleControl; // 0x168
    EHM3RecoilRandom m_eHM3RecoilRandom;   // 0x16c
    float m_fRecoilStrengthX;    // 0x170
    float m_fRecoilStrengthY;    // 0x174
    EHM3WeaponScope m_eScope;    // 0x178
    ZRTString m_pAnimNameActorReload;   // 0x17c
    ZRTString m_pAnimNameActorChamber;   // 0x180
    ZRTString m_pAnimName1stPersonAim;   // 0x184
    ZRTString m_pAnimName1stPersonRecoil;   // 0x188
    float RecognitionDistance;    // 0x18c
    float m_PelvisUpDown;     // 0x190
    float m_PelvisFrontBack;    // 0x194
    float m_PelvisLeftRight;    // 0x198
    ESilencerType m_eSilencerType;    // 0x19c
};

inline ZHM3ItemTemplateWeapon *ZHM3ItemWeapon::GetHM3WeaponTemplate() const {
    return static_cast<ZHM3ItemTemplateWeapon *>(GetItemTemplate());
}

inline ZHM3ClipParticleControl *ZHM3ItemWeapon::GetClipParticleControl() const {
    return GetHM3WeaponTemplate()->GetClipParticleControl(false);
}

inline ZHM3ClipParticleControl *ZHM3ItemWeapon::GetReloadClipParticleControl() const {
    return GetHM3WeaponTemplate()->GetClipParticleControl(true);
}

typedef char check_zhm3itemtemplateweapon_size[(sizeof(void *) != 4 || (sizeof(ZHM3ItemTemplateWeapon) == 0x1a0)) ? 1 : -1];
typedef char check_zhm3itemtemplateweapon_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ItemTemplateWeapon) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ItemTemplateWeaponLayoutCheck {
    typedef char check_zhm3itemtemplateweapon_aim_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_1stPersonAimId) == 0x15c) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_recoilid_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_1stPersonRecoilId) == 0x15e) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_itemtype_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_eHM3ItemType) == 0x160) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_clipparticle_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_pClipParticleControl) == 0x164) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_fireshell_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_pFireShellParticleControl) == 0x168) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_recoilrandom_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_eHM3RecoilRandom) == 0x16c) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_recoilx_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_fRecoilStrengthX) == 0x170) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_recoily_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_fRecoilStrengthY) == 0x174) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_scope_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_eScope) == 0x178) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_animnames_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_pAnimNameActorReload) == 0x17c) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_recognitiondistance_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->RecognitionDistance) == 0x18c) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_pelvisupdown_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_PelvisUpDown) == 0x190) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_pelvisfrontback_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_PelvisFrontBack) == 0x194) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_pelvisleftright_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_PelvisLeftRight) == 0x198) ? 1 : -1];
    typedef char check_zhm3itemtemplateweapon_silencer_offset[((unsigned int)&(((ZHM3ItemTemplateWeapon *)0)->m_eSilencerType) == 0x19c) ? 1 : -1];
};
#endif

enum EProperty {
    eNoProperties = 0,
    ePoisonInfected = 1,
    eAnasteticInfected = 2,
    eLaxitiveInfected = 4,
    eAphrodiciacInfected = 8,
    NumProperties = 4
};

struct ZHM3ItemTemplateLayoutCheck;

class ZHM3ItemTemplate : public ZItemTemplate {
    friend struct cProperties;
    friend struct ZHM3ItemTemplateLayoutCheck;
    friend class ZHM3Item;

public:
    ZHM3ItemTemplate(const char *pName, ZBaseGeom *pBaseGeom);
    void Initialize(const char *pName, ZBaseGeom *pBaseGeom);
    static ZItemTemplate *FindInGroup(ZGROUP *pGroup, const char *pszName);
    virtual ~ZHM3ItemTemplate();
    virtual EHM3ItemType GetHM3ItemType() const;
    virtual ZItem *CreateItem(ZGROUP *pDest, uint32 lItemResourceId, bool bForceVisibleState, bool bVisibleState);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    uint32 GetItemClassId() const;
    bool PostLoad(ISerializerStream &stream);
    void CopyData(const ZGEOM *Source);
    uint8 GetNumBites() const { return m_iNumBites; }
    bool IsDrinkable() const { return m_bDrinkable; }
    bool IsEdible() const { return m_bEdible; }

    int GetActorHoldAnimIndex() const { return m_nActorHoldAnimIdx; }
    const char *GetActorHoldAnim() const { return m_szActorHoldAnim; }
    void SetActorHoldAnimIdx(int idx) { m_nActorHoldAnimIdx = idx; }
    int GetHM3NormalHoldAnimIdx() const { return m_nHM3NormalHoldAnimIdx; }
    int GetHM3RunHoldAnimIdx() const { return m_nHM3RunHoldAnimIdx; }
    const char *GetHM3NormalHoldAnim() const { return m_szHM3NormalHoldAnim; }
    const char *GetHM3RunHoldAnim() const { return m_szHM3RunHoldAnim; }
    void SetHM3NormalHoldAnimIdx(int idx) { m_nHM3NormalHoldAnimIdx = idx; }
    void SetHM3RunHoldAnimIdx(int idx) { m_nHM3RunHoldAnimIdx = idx; }

protected:
    EHM3ItemType m_eHM3ItemType;  // 0x74
    ZRTString m_szHM3NormalHoldAnim; // 0x78
    ZRTString m_szHM3RunHoldAnim;  // 0x7c
    ZRTString m_szActorHoldAnim;  // 0x80
    int m_nHM3NormalHoldAnimIdx;  // 0x84
    int m_nHM3RunHoldAnimIdx;  // 0x88
    int m_nActorHoldAnimIdx;  // 0x8c
    uint8 m_iNumBites;   // 0x90
    bool m_bDrinkable;   // 0x91
    bool m_bEdible;    // 0x92
    unsigned char unknown_093[1];
};

typedef char check_zhm3itemtemplate_size[(sizeof(void *) != 4 || (sizeof(ZHM3ItemTemplate) == 0x94)) ? 1 : -1];
typedef char check_zhm3itemtemplate_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ItemTemplate) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ItemTemplateLayoutCheck {
    typedef char check_zhm3itemtemplate_itemtype_offset[((unsigned int)&(((ZHM3ItemTemplate *)0)->m_eHM3ItemType) == 0x74) ? 1 : -1];
    typedef char check_zhm3itemtemplate_numbites_offset[((unsigned int)&(((ZHM3ItemTemplate *)0)->m_iNumBites) == 0x90) ? 1 : -1];
};
#endif

struct ZHM3ItemLayoutCheck;

class ZHM3Item : public ZItem {
    friend struct cProperties;
    friend struct ZHM3ItemLayoutCheck;
    friend class ZHM3LevelControlM02;
    friend class ZHM3LevelControlM04;

public:
    ZHM3Item(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3Item();
    virtual EHM3ItemType GetHM3ItemType() const;
    virtual void OverrideItemType(EHM3ItemType eType);
    virtual void UseItemActivateAnimation();
    virtual void PostClassInit();
    virtual bool VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void ClassInit();
    void ClassInit2();
    void CreateFromTemplate();
    void CopyData(const ZGEOM *Source);
    void EnablePickup(bool bEnable);
    void PostClassInit2();
    void GetPropertyPoisonInfected(bool &p);
    void GetPropertyAnasteticInfected(bool &p);
    void GetPropertyAphrodiciacInfected(bool &p);
    void SetPropertyPoisonInfected(const bool &p);
    void SetPropertyAnasteticInfected(const bool &p);
    void SetPropertyAphrodiciacInfected(const bool &p);
    void ClearInfection();
    ZHM3ItemTemplate *GetHM3ItemTemplate() const { return static_cast<ZHM3ItemTemplate *>(GetItemTemplate()); }
    uint32 GetItemProperties() const { return m_ItemProperties; }
    void AddProperty(EProperty eProperty) { m_ItemProperties |= eProperty; }
    void RemoveProperty(EProperty eProperty) { m_ItemProperties &= ~eProperty; }
    const char *Name();
    uint32 RemoveBite();
    uint32 GetNumBites();
    void RestoreBites(uint32 iNum);
    void SetForceUnpickableByHM(bool bValue) { m_bForceUnpickable = bValue; }
    bool GetForceUnpickableByHM() { return m_bForceUnpickable; }

public:
    ZLNKOBJ *m_pGround;   // 0x84

private:
    Animation::Header *m_pAnimUse;   // 0x88
    EHM3ItemType m_eOverriddenType;  // 0x8c
    uint32 m_ItemProperties;  // 0x90
    uint32 m_iNumBitesRemoved;  // 0x94
    bool m_bForceUnpickable;  // 0x98
    unsigned char unknown_099[3];
};

typedef char check_zhm3item_size[(sizeof(void *) != 4 || (sizeof(ZHM3Item) == 0x9c)) ? 1 : -1];
typedef char check_zhm3item_align[(sizeof(void *) != 4 || (__alignof__(ZHM3Item) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ItemLayoutCheck {
    typedef char check_zhm3item_ground_offset[((unsigned int)&(((ZHM3Item *)0)->m_pGround) == 0x84) ? 1 : -1];
    typedef char check_zhm3item_properties_offset[((unsigned int)&(((ZHM3Item *)0)->m_ItemProperties) == 0x90) ? 1 : -1];
    typedef char check_zhm3item_forceunpickable_offset[((unsigned int)&(((ZHM3Item *)0)->m_bForceUnpickable) == 0x98) ? 1 : -1];
};
#endif

struct ZHM3ItemTemplateContainerLayoutCheck;

class ZHM3ItemTemplateContainer : public ZItemTemplateContainer {
    friend struct cProperties;
    friend struct ZHM3ItemTemplateContainerLayoutCheck;

public:
    ZHM3ItemTemplateContainer(const char *pName, ZBaseGeom *pBaseGeom);
    void Initialize(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3ItemTemplateContainer();
    virtual EHM3ItemType GetHM3ItemType() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    uint32 GetItemClassId() const;
    void CopyData(const ZGEOM *Source);

    int GetActorHoldAnimIndex() const { return m_nActorHoldAnimIdx; }
    const char *GetActorHoldAnim() const { return m_szActorHoldAnim; }
    void SetActorHoldAnimIdx(int idx) { m_nActorHoldAnimIdx = idx; }
    int GetHM3NormalHoldAnimIdx() const { return m_nHM3NormalHoldAnimIdx; }
    int GetHM3RunHoldAnimIdx() const { return m_nHM3RunHoldAnimIdx; }
    const char *GetHM3NormalHoldAnim() const { return m_szHM3NormalHoldAnim; }
    const char *GetHM3RunHoldAnim() const { return m_szHM3RunHoldAnim; }
    void SetHM3NormalHoldAnimIdx(int idx) { m_nHM3NormalHoldAnimIdx = idx; }
    void SetHM3RunHoldAnimIdx(int idx) { m_nHM3RunHoldAnimIdx = idx; }

protected:
    EHM3ItemType m_eHM3ItemType;  // 0x98
    ZRTString m_szHM3NormalHoldAnim; // 0x9c
    ZRTString m_szHM3RunHoldAnim;  // 0xa0
    ZRTString m_szActorHoldAnim;  // 0xa4
    int m_nHM3NormalHoldAnimIdx;  // 0xa8
    int m_nHM3RunHoldAnimIdx;  // 0xac
    int m_nActorHoldAnimIdx;  // 0xb0
};

typedef char check_zhm3itemtemplatecontainer_size[(sizeof(void *) != 4 || (sizeof(ZHM3ItemTemplateContainer) == 0xb4)) ? 1 : -1];
typedef char check_zhm3itemtemplatecontainer_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ItemTemplateContainer) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ItemTemplateContainerLayoutCheck {
    typedef char check_zhm3itemtemplatecontainer_itemtype_offset[((unsigned int)&(((ZHM3ItemTemplateContainer *)0)->m_eHM3ItemType) == 0x98) ? 1 : -1];
    typedef char check_zhm3itemtemplatecontainer_actorholdidx_offset[((unsigned int)&(((ZHM3ItemTemplateContainer *)0)->m_nActorHoldAnimIdx) == 0xb0) ? 1 : -1];
};
#endif

struct ZHM3ItemContainerLayoutCheck;

class ZHM3ItemContainer : public ZItemContainer {
    friend struct cProperties;
    friend struct ZHM3ItemContainerLayoutCheck;

public:
    ZHM3ItemContainer(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3ItemContainer();
    virtual EHM3ItemType GetHM3ItemType() const;
    virtual bool IsDetectable() const;
    virtual void PostClassInit();
    virtual bool VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const;
    virtual void InitItemContainerAction();
    virtual bool CanContainItem(ZItem *pItem);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void InsertItem(REF rItem, bool bIgnoreCanContain);
    void RemoveItem(REF rItem);
    void EnablePickup(bool bEnable);
    void SetForceUnpickableByHM(bool bValue) { m_bForceUnpickable = bValue; }
    bool GetForceUnpickableByHM() { return m_bForceUnpickable; }

public:
    ZLNKOBJ *m_pGround;   // 0xc8

private:
    bool m_bForceUnpickable;  // 0xcc
    unsigned char unknown_0cd[3];
};

typedef char check_zhm3itemcontainer_size[(sizeof(void *) != 4 || (sizeof(ZHM3ItemContainer) == 0xd0)) ? 1 : -1];
typedef char check_zhm3itemcontainer_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ItemContainer) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ItemContainerLayoutCheck {
    typedef char check_zhm3itemcontainer_ground_offset[((unsigned int)&(((ZHM3ItemContainer *)0)->m_pGround) == 0xc8) ? 1 : -1];
    typedef char check_zhm3itemcontainer_forceunpickable_offset[((unsigned int)&(((ZHM3ItemContainer *)0)->m_bForceUnpickable) == 0xcc) ? 1 : -1];
};
#endif

struct ZHM3ItemTemplateAmmoLayoutCheck;

class ZHM3ItemTemplateAmmo : public ZItemTemplateAmmo {
    friend struct ZHM3ItemTemplateAmmoLayoutCheck;

public:
    ZHM3ItemTemplateAmmo(const char *pName, ZBaseGeom *pBaseGeom);
    virtual EHM3ItemType GetHM3ItemType() const;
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
    EHM3ItemType m_eHM3ItemType;  // 0xa4
};

typedef char check_zhm3itemtemplateammo_size[(sizeof(void *) != 4 || (sizeof(ZHM3ItemTemplateAmmo) == 0xa8)) ? 1 : -1];
typedef char check_zhm3itemtemplateammo_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ItemTemplateAmmo) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ItemTemplateAmmoLayoutCheck {
    typedef char check_zhm3itemtemplateammo_itemtype_offset[((unsigned int)&(((ZHM3ItemTemplateAmmo *)0)->m_eHM3ItemType) == 0xa4) ? 1 : -1];
};
#endif

class ZHM3ItemAmmo : public ZItemAmmo {
public:
    ZHM3ItemAmmo(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3ItemAmmo();
    virtual EHM3ItemType GetHM3ItemType() const;
    virtual void PostClassInit();
    virtual bool VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void ClassInit2();
    void CreateFromTemplate();
    void PostClassInit2();
};

typedef char check_zhm3itemammo_size[(sizeof(void *) != 4 || (sizeof(ZHM3ItemAmmo) == 0x88)) ? 1 : -1];
typedef char check_zhm3itemammo_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ItemAmmo) == 4)) ? 1 : -1];

struct ZHM3ItemTemplateAmmoCustomLayoutCheck;

class ZHM3ItemTemplateAmmoCustom : public ZHM3ItemTemplateAmmo {
    friend struct cProperties;
    friend struct ZHM3ItemTemplateAmmoCustomLayoutCheck;

public:
    ZHM3ItemTemplateAmmoCustom(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3ItemTemplateAmmoCustom();
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual void ClassInit();
    struct SDefaultValues {
        int32 m_lProjectilesPerMagazine;
        int32 m_lProjectilesPerShot;
        float m_fNearDamage;
        float m_fFarDamage;
        bool m_bCanPenetrate;
    };

    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool GetCanPenetrate() const;
    void SetProjectilesPerMagazine(int32 iNumber);
    void SetNearDamage(float fDamage);
    void SetFarDamage(float fDamage);
    void SetCanPenetrate(bool bOnOff);
    void SetupDefaultValues();
    void ApplyDefaultValues();

private:
    SDefaultValues m_DefaultValues;  // 0xa8
    bool m_bCanPenetrate;   // 0xbc
    unsigned char unknown_0bd[3];
};

typedef char check_zhm3itemtemplateammocustom_size[(sizeof(void *) != 4 || (sizeof(ZHM3ItemTemplateAmmoCustom) == 0xc0)) ? 1 : -1];
typedef char check_zhm3itemtemplateammocustom_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ItemTemplateAmmoCustom) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ItemTemplateAmmoCustomLayoutCheck {
    typedef char check_zhm3itemtemplateammocustom_defaults_offset[((unsigned int)&(((ZHM3ItemTemplateAmmoCustom *)0)->m_DefaultValues) == 0xa8) ? 1 : -1];
    typedef char check_zhm3itemtemplateammocustom_canpenetrate_offset[((unsigned int)&(((ZHM3ItemTemplateAmmoCustom *)0)->m_bCanPenetrate) == 0xbc) ? 1 : -1];
};
#endif

struct ZHM3ItemWeaponCustomTemplateLayoutCheck;

class ZHM3ItemWeaponCustomTemplate : public ZHM3ItemTemplateWeapon {
    friend struct cProperties;
    friend struct ZHM3ItemWeaponCustomTemplateLayoutCheck;
    friend class ZHM3WeaponUpgrade;
    friend class ZHM3ItemWeaponCustom;

public:
    enum EScopeType {
        eNoScope = 0,
        eStandardScope = 1,
        eIncreasedZoomScope = 2,
        eLargeScope = 3,
        eNigtvisionScope = 4
    };

    enum EAmmoType {
        eNormalAmmo = 0,
        eLowVelAmmo = 1,
        eHighVelAmmo = 2,
        eAmmoPiercingAmmo = 3,
        e45CalAmmo = 4,
        eMagnumAmmo = 5
    };

    struct SCustomWeaponData {
        ZHM3ItemTemplateWeapon::ESilencerType m_eSilencerType;
        EScopeType m_eScopeType;
        WEAPONOPERATION m_eWeaponOperation;
        EAmmoType m_eAmmoType;
        bool m_bNightVision : 1;
        bool m_bLaserIndicator : 1;
        bool m_bRedDot : 1;
        bool m_bFlashLight : 1;
        bool m_bDoubleCapacityAmmo : 1;
        bool m_bHasMagazine : 1;
        bool m_bBiPod : 1;
        bool m_bLightWeightFrame : 1;
        bool m_bBarrelExtension : 1;
        bool m_bReloadBoost : 1;
        bool m_bTrippleAmmo : 1;
    };

    ZHM3ItemWeaponCustomTemplate(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3ItemWeaponCustomTemplate();
    virtual SCustomWeaponData *GetCustomData();
    virtual void SetMuzzleVelocity(float fVelocity);
    virtual bool PostLoad(ISerializerStream &stream);
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *Source);
    virtual ZAnimVariationHandle Get1stPersonRecoilId();
    virtual const char *GetAnimNameActorReload(int nNum) const;
    virtual ZHM3ClipParticleControl *GetClipParticleControl(bool bReload) const;
    struct SDefaultValues {
        ZBitfield<WEAPONOPERATION> m_WeaponOperations;
        float m_fMuzzleVelocity;
        float m_fPrecisionDeg;
        float m_fNearRange;
        float m_fFarRange;
        float m_fDamageMultiplier;
        float m_fImpact;
        float m_fTimeBetweenShot;
        bool m_bCanFireProjectiles;
        bool m_bCanHaveMagazines;
        bool m_bSniperMode;
        unsigned char unknown_023[1];
        EHM3RecoilRandom m_eHM3RecoilRandom;
        float m_fRecoilStrengthX;
        float m_fRecoilStrengthY;
        EHM3WeaponScope m_eScope;
        ESilencerType m_eSilencerType;
    };

    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    uint32 GetItemClassId() const;
    ESilencerType GetSilencerType() const;
    bool GetLaserIndicator() const;
    bool GetRedDot() const;
    bool HasSniperMode() const;
    float GetTimeBetweenShots() const;
    float GetMuzzleVelocity() const;
    float GetNearRange() const;
    float GetFarRange() const;
    float GetPrecisionDegrees() const;
    void SetNearRange(float fRange);
    void SetFarRange(float fRange);
    void SetWeaponOperation(WEAPONOPERATION eOperation);
    void SetImpact(float fImpact);
    float GetImpact();
    float GetDamageMultiplier() const { return m_fDamageMultiplier; }
    void SetDamageMultiplier(float fMultiplier) { m_fDamageMultiplier = fMultiplier; }
    EScopeType GetScopeType() const { return m_CustomData.m_eScopeType; }
    void SetTimeBetweenShots(float fTime);
    ZAnimVariationHandle Get1stPersonAimId();
    int32 GetDefaultProjectilesPerMagazine() const;
    void AddUpgrade(EUpgradeType eUpgradeType);
    bool IsUpgradeInList(EUpgradeType eUpgradeType) const;
    void ClearUpgrades();
    void ApplyUpgrades(ZHM3ItemWeaponCustom *pWeapon, bool bIncludeEffect);
    void ApplyDefaultValues();
    void SetupDefaultValues();
    void GetLargeClipParticle(REF &rRef);
    void SetLargeClipParticle(const REF &rRef);
    void GetShellParticle(REF &rRef);
    void SetShellParticle(const REF &rRef);

private:
    REFTAB *m_pUpgrades;    // 0x1a0
    ZHM3ClipParticleControl *m_pLargeClipParticleControl; // 0x1a4
    ZHM3ClipParticleControl *m_pShellParticleControl; // 0x1a8
    SCustomWeaponData m_CustomData;   // 0x1ac
    SDefaultValues m_DefaultValues;   // 0x1c0
    ZAnimVariationHandle m_CustomHBAnimHandle; // 0x1f8
    unsigned char unknown_1fa[2];
};

typedef char check_scustomweapondata_size[(sizeof(ZHM3ItemWeaponCustomTemplate::SCustomWeaponData) == 0x14) ? 1 : -1];
typedef char check_scustomweapondata_align[(__alignof__(ZHM3ItemWeaponCustomTemplate::SCustomWeaponData) == 4) ? 1 : -1];

typedef char check_zhm3itemweaponcustomtemplate_size[(sizeof(void *) != 4 || (sizeof(ZHM3ItemWeaponCustomTemplate) == 0x1fc)) ? 1 : -1];
typedef char check_zhm3itemweaponcustomtemplate_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ItemWeaponCustomTemplate) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ItemWeaponCustomTemplateLayoutCheck {
    typedef char check_zhm3itemweaponcustomtemplate_upgrades_offset[((unsigned int)&(((ZHM3ItemWeaponCustomTemplate *)0)->m_pUpgrades) == 0x1a0) ? 1 : -1];
    typedef char check_zhm3itemweaponcustomtemplate_customdata_offset[((unsigned int)&(((ZHM3ItemWeaponCustomTemplate *)0)->m_CustomData) == 0x1ac) ? 1 : -1];
    typedef char check_zhm3itemweaponcustomtemplate_defaults_offset[((unsigned int)&(((ZHM3ItemWeaponCustomTemplate *)0)->m_DefaultValues) == 0x1c0) ? 1 : -1];
    typedef char check_zhm3itemweaponcustomtemplate_hbanim_offset[((unsigned int)&(((ZHM3ItemWeaponCustomTemplate *)0)->m_CustomHBAnimHandle) == 0x1f8) ? 1 : -1];
};
#endif

// The custom weapon's visible bones: entry count followed by the array.

typedef ZStackArray<20, unsigned int> ZStackArrayVisibleBones;

typedef char check_zstackarrayvisiblebones_size[(sizeof(ZStackArrayVisibleBones) == 0x54) ? 1 : -1];
typedef char check_zstackarrayvisiblebones_align[(__alignof__(ZStackArrayVisibleBones) == 4) ? 1 : -1];

struct ZHM3ItemWeaponCustomLayoutCheck;

class ZHM3ItemWeaponCustom : public ZHM3ItemWeapon {
    friend struct cProperties;
    friend struct ZHM3ItemWeaponCustomLayoutCheck;
    friend class ZHM3WeaponUpgrade;
    friend class ZHitman3;
    friend struct ZHM3WeaponsControl;

public:
    ZHM3ItemWeaponCustom(const char *pName, ZBaseGeom *pBaseGeom);
    void SetProjectilesPerMagazine(int32 iNumber);
    void SetNearDamage(float fDamage);
    void SetFarDamage(float fDamage);
    float GetNearDamage() const;
    float GetFarDamage() const;
    void SetCanPenetrate(bool bOnOff);
    void AddUpgrade(EUpgradeType eUpgradeType);
    bool IsUpgradeInList(EUpgradeType eUpgradeType) const;
    void SetSilencerType(ZHM3ItemTemplateWeapon::ESilencerType eType);
    void SetScopeType(ZHM3ItemWeaponCustomTemplate::EScopeType eType);
    void SetHasBiPod(bool bOnOff);
    void SetHasLightWeightFrame(bool bOnOff);
    void ClearUpgrades();
    void ApplyUpgrades(bool bOnlyTemplate);
    void UpdateWeaponPartDrawStatus();
    float GetPrecisionDegrees();
    void SetPrecisionDegrees(float fPrecision);
    void SetRecoilStrengthX(float fStrength);
    void SetRecoilStrengthY(float fStrength);
    float GetRecoilStrengthX() const;
    float GetRecoilStrengthY() const;
    virtual ~ZHM3ItemWeaponCustom();
    virtual void GetAnims();
    virtual void SetMuzzleVelocity(float fVelocity);
    virtual void ClassInit2();
    virtual void PostClassInit();
    virtual void CopyData(const ZGEOM *Source);
    virtual WEAPONOPERATION GetWeaponOperation() const;
    virtual void SetWeaponOperation(WEAPONOPERATION eOperation);
    virtual int32 GetNumOfBulletsPerReloadCycle();
    virtual void ReloadStartActivateAnimation();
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
    bool WantDrawBufferControl();
    bool GetTarget(float *vTarget) const;
    uint32 GetBoneIdFromBoneName(const char *szBoneName);
    void AddVisibleBone(uint32 iBoneNr);
    void AddVisibleBone(const char *szBoneName);
    void HideBone(uint32 iBoneId, bool bHide);
    void RemoveVisibleBone(uint32 iBoneNr);
    bool IsIdInVisibleBoneList(uint32 iId);
    void RemoveVisibleBone(const char *szBoneName);

private:
    ZStackArrayVisibleBones m_VisibleBones;  // 0x15c
    Animation::Header *m_pAnimReloadBoltAction;  // 0x1b0
    Animation::Header *m_pAnimReloadDoubleCapMag;  // 0x1b4
    Animation::Header *m_pAnimReloadBeltFeeding;  // 0x1b8

protected:
    int32 m_nNumOfReloads;    // 0x1bc
};

typedef char check_zhm3itemweaponcustom_size[(sizeof(void *) != 4 || (sizeof(ZHM3ItemWeaponCustom) == 0x1c0)) ? 1 : -1];
typedef char check_zhm3itemweaponcustom_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ItemWeaponCustom) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ItemWeaponCustomLayoutCheck {
    typedef char check_zhm3itemweaponcustom_visiblebones_offset[((unsigned int)&(((ZHM3ItemWeaponCustom *)0)->m_VisibleBones) == 0x15c) ? 1 : -1];
    typedef char check_zhm3itemweaponcustom_reloadboltaction_offset[((unsigned int)&(((ZHM3ItemWeaponCustom *)0)->m_pAnimReloadBoltAction) == 0x1b0) ? 1 : -1];
    typedef char check_zhm3itemweaponcustom_reloaddoublecapmag_offset[((unsigned int)&(((ZHM3ItemWeaponCustom *)0)->m_pAnimReloadDoubleCapMag) == 0x1b4) ? 1 : -1];
    typedef char check_zhm3itemweaponcustom_reloadbeltfeeding_offset[((unsigned int)&(((ZHM3ItemWeaponCustom *)0)->m_pAnimReloadBeltFeeding) == 0x1b8) ? 1 : -1];
    typedef char check_zhm3itemweaponcustom_numreloads_offset[((unsigned int)&(((ZHM3ItemWeaponCustom *)0)->m_nNumOfReloads) == 0x1bc) ? 1 : -1];
};
#endif

struct ZHM3ItemTemplateBombLayoutCheck;

class ZHM3ItemTemplateBomb : public ZHM3ItemTemplateWeapon {
    friend struct cProperties;
    friend struct ZHM3ItemTemplateBombLayoutCheck;
    friend class ZHM3ItemBomb;

public:
    ZHM3ItemTemplateBomb(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3ItemTemplateBomb();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    uint32 GetItemClassId() const;
    void GetEffect(REF &rRef);
    void SetEffect(const REF &rRef);

private:
    float m_fMaxDamage;   // 0x1a0
    float m_fMaxDamageRange;  // 0x1a4
    float m_fMaxRange;   // 0x1a8
    float m_fExplodeTimer;   // 0x1ac
    ZGROUP *m_pEffectGroup;   // 0x1b0
};

typedef char check_zhm3itemtemplatebomb_size[(sizeof(void *) != 4 || (sizeof(ZHM3ItemTemplateBomb) == 0x1b4)) ? 1 : -1];
typedef char check_zhm3itemtemplatebomb_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ItemTemplateBomb) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ItemTemplateBombLayoutCheck {
    typedef char check_zhm3itemtemplatebomb_maxdamage_offset[((unsigned int)&(((ZHM3ItemTemplateBomb *)0)->m_fMaxDamage) == 0x1a0) ? 1 : -1];
    typedef char check_zhm3itemtemplatebomb_effectgroup_offset[((unsigned int)&(((ZHM3ItemTemplateBomb *)0)->m_pEffectGroup) == 0x1b0) ? 1 : -1];
};
#endif

class ZHM3ItemBomb : public ZHM3ItemWeapon {
    friend struct cProperties;
public:
    ZHM3ItemBomb(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3ItemBomb();
    virtual void ClassInit();
    virtual void ClassFrameUpdate();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual bool SetState(ITEMSTATE lState, CCom *UserCom);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgHM3ExplodeBomb;
    static ZMessageResolver m_msgHM3ExplodeBombNoDelay;
    static ZMessageResolver m_msgGetRoomShatterList;
    static ZMessageResolver m_msgGetRoomShotActivateList;
    static ZMessageResolver m_msgExplosionSplash;
    static ZMessageResolver m_msgExplodeBomb;
    static ZMessageResolver m_msgNotifyShotActivate;
    static ZMessageResolver m_msgProjectileHit;
    void SendDamageShatter(ZGEOM *pGeom, const V3 &POI);
    void ActivateEffect();
    void SetPlaceBombActionGeom(ZGEOM *pGeom) { m_pPlaceBombActionGeom = pGeom; }
    ZGEOM *GetPlaceBombActionGeom() const { return m_pPlaceBombActionGeom; }

protected:
    void ApplyDamage(COLI *pColi);
    void ProjectileHitEvent(float fDamage, COLI *pColi);
    void Explode();
    void UpdateExplosion();

private:
    bool m_bExploded;   // 0x15c
    bool m_bExploding;   // 0x15d
    bool m_bTimerActivated;   // 0x15e
    unsigned char unknown_15f[1];
    uint32 m_iNumberOfTargets;  // 0x160
    ZBaseGeom *m_pTargets[30];  // 0x164
    uint32 m_iTargetCheck;   // 0x1dc
    TIMETYPE m_ttTimeToExplode;  // 0x1e0
    uint32 m_iNumberOfLines;  // 0x1e4
    REFTAB32 m_Lines;   // 0x1e8
    ZGEOM *m_pPlaceBombActionGeom;  // 0x294
    uint32 m_nTopEvCamId;   // 0x298
    TIMETYPE m_ttTopViewCamStartTime; // 0x29c
};

typedef char check_zhm3itembomb_size[(sizeof(void *) != 4 || (sizeof(ZHM3ItemBomb) == 0x2a0)) ? 1 : -1];
typedef char check_zhm3itembomb_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ItemBomb) == 4)) ? 1 : -1];

struct ZHM3ClipParticleControlLayoutCheck;

class ZHM3ClipParticleControl : public ZAllocMany {
    friend struct cProperties;
    friend struct ZHM3ClipParticleControlLayoutCheck;

public:
    ZHM3ClipParticleControl(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3ClipParticleControl();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void SpawnClipAtMatPosSpeed(M33 &m0, V3 &p0, V3 &v0, ZHM3ItemWeapon *pWeapon, bool bSixShooter);

private:
    uint32 m_iClipNr;   // 0x68
};

typedef char check_zhm3clipparticlecontrol_size[(sizeof(void *) != 4 || (sizeof(ZHM3ClipParticleControl) == 0x6c)) ? 1 : -1];
typedef char check_zhm3clipparticlecontrol_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ClipParticleControl) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ClipParticleControlLayoutCheck {
    typedef char check_zhm3clipparticlecontrol_clipnr_offset[((unsigned int)&(((ZHM3ClipParticleControl *)0)->m_iClipNr) == 0x68) ? 1 : -1];
};
#endif

struct ZHM3WeaponScopeLayoutCheck;

class ZHM3WeaponScope : public CBaseEvent<ZGEOM> {
    friend struct ZHM3WeaponScopeLayoutCheck;

public:
    ZHM3WeaponScope();
    virtual const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void GetScopeOverlay(REF &rRef);
    void SetScopeOverlay(const REF &rRef);
    void GetUpgradeScopeOverlay1(REF &rRef);
    void SetUpgradeScopeOverlay1(const REF &rRef);
    void GetUpgradeScopeOverlay2(REF &rRef);
    void SetUpgradeScopeOverlay2(const REF &rRef);
    void GetRedDotSightScopeOverlay(REF &rRef);
    void SetRedDotSightScopeOverlay(const REF &rRef);
    ZGROUP *GetScopeOverlayGeom() const { return m_pScopeOverlay; }
    ZGROUP *GetUpgradeScopeOverlay1Geom() const { return m_pUpgradeScopeOverlay1; }
    ZGROUP *GetUpgradeScopeOverlay2Geom() const { return m_pUpgradeScopeOverlay2; }
    ZGROUP *GetRedDotSightOverlayGeom() const { return m_pRedDotSightOverlay; }

private:
    ZGROUP *m_pScopeOverlay;  // 0x30
    ZGROUP *m_pUpgradeScopeOverlay1; // 0x34
    ZGROUP *m_pUpgradeScopeOverlay2; // 0x38
    ZGROUP *m_pRedDotSightOverlay;  // 0x3c
};

typedef char check_zhm3weaponscope_size[(sizeof(void *) != 4 || (sizeof(ZHM3WeaponScope) == 0x40)) ? 1 : -1];
typedef char check_zhm3weaponscope_align[(sizeof(void *) != 4 || (__alignof__(ZHM3WeaponScope) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3WeaponScopeLayoutCheck {
    typedef char check_zhm3weaponscope_overlay_offset[((unsigned int)&(((ZHM3WeaponScope *)0)->m_pScopeOverlay) == 0x30) ? 1 : -1];
    typedef char check_zhm3weaponscope_reddot_offset[((unsigned int)&(((ZHM3WeaponScope *)0)->m_pRedDotSightOverlay) == 0x3c) ? 1 : -1];
};
#endif

struct ZHM3ScopeDescriptorLayoutCheck;

class ZHM3ScopeDescriptor : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend struct ZHM3ScopeDescriptorLayoutCheck;

public:
    ZHM3ScopeDescriptor();
    virtual const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void GetViewport(float *pViewport);
    bool UseCenterCamera() const { return m_bUseCenterCamera; }
    int32 GetZoomLevel() const { return m_nZoomLevel; }

private:
    float m_fViewport1X;   // 0x30
    float m_fViewport1Y;   // 0x34
    float m_fViewport2X;   // 0x38
    float m_fViewport2Y;   // 0x3c
    bool m_bUseCenterCamera;  // 0x40
    unsigned char unknown_041[3];
    int m_nZoomLevel;   // 0x44
};

typedef char check_zhm3scopedescriptor_size[(sizeof(void *) != 4 || (sizeof(ZHM3ScopeDescriptor) == 0x48)) ? 1 : -1];
typedef char check_zhm3scopedescriptor_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ScopeDescriptor) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ScopeDescriptorLayoutCheck {
    typedef char check_zhm3scopedescriptor_viewport_offset[((unsigned int)&(((ZHM3ScopeDescriptor *)0)->m_fViewport1X) == 0x30) ? 1 : -1];
    typedef char check_zhm3scopedescriptor_zoomlevel_offset[((unsigned int)&(((ZHM3ScopeDescriptor *)0)->m_nZoomLevel) == 0x44) ? 1 : -1];
};
#endif

#endif
