#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZLNKWHANDSACTIONS_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZLNKWHANDSACTIONS_H

#include "openblood/engine_types.h"
#include "engine/geomsextend/ziklnkobjactions.h"

class ZItem;
class ZLNKWHANDS;
class ZIKHAND;
class ZItemTemplateWeapon;
class ZItemWeapon;
class ISerializerStream;
namespace Animation {
struct Header;
struct ActiveAnimation;
}
using Animation::ActiveAnimation;
using Animation::Header;

void SaveLnkActionHand(ISerializerStream &stream, const bool saving, ZLNKWHANDS *pActor, ZIKHAND **pHand);
void SaveLnkActionActiveAnim(ISerializerStream &stream, const bool saving, ZLNKWHANDS *pActor, ActiveAnimation **pBoneAnim);
int32 GetMetaFrameNr(Header *pAnim, uint32 nValue);

enum LnkItemActionId {
    LNKACTION_PickupItem = 3,
    LNKACTION_PickupItemAlt = 4,
    LNKACTION_PutItem = 5,
    LNKACTION_PutItemAlt = 6,
    LNKACTION_GetItem = 7,
    LNKACTION_GetItemAlt = 8,
    LNKACTION_DropItem = 9,
    LNKACTION_DropItemAlt = 10,
    LNKACTION_SwapItems = 11,
    LNKACTION_ReloadWeapon = 12,
    LNKACTION_ReloadItem = 13,
    LNKACTION_ChamberItem = 14,
    LNKACTION_ChamberItemAlt = 15
};

enum ReloadAnimId {
    RELOADANIM_Revolver = 1,
    RELOADANIM_Pistol = 2,
    RELOADANIM_SubMachineGun = 3,
    RELOADANIM_Rifle = 4,
    RELOADANIM_Shotgun = 5,
    RELOADANIM_Pumpgun = 6,
    RELOADANIM_RPG = 7
};

enum ReloadMetaValue {
    META_ReloadSingleStart = 1,
    META_ReloadSingleEnd = 2
};

class ZActionGetItem : public ZLnkAction {
public:
    virtual ~ZActionGetItem() {}
    ZActionGetItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimGetItem, Header *pAnimGetWeapon, bool bMirrorLHandAnims);
    virtual bool Execute();
    virtual bool CallBack();
    virtual bool SupportsLoadSave() const;
    void SetItem(ZItem *pItem);
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    const char *Name() const;
    void LoadSave(ISerializerStream &stream, bool saving);
protected:
    ZItem *m_pItem; // 0x8
    ZLNKWHANDS *m_pActor; // 0xc
    ZIKHAND *m_pHand; // 0x10
    bool m_bMirrorLHandAnims; // 0x14
    Header *m_pAnimGetItem; // 0x18
    Header *m_pAnimGetWeapon; // 0x1c
    int32 m_SequenceID; // 0x20
};

class ZActionPutItem : public ZLnkAction {
public:
    virtual ~ZActionPutItem() {}
    ZActionPutItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimPutItem, Header *pAnimPutWeapon, bool bMirrorLHandAnims);
    virtual bool Execute();
    virtual bool CallBack();
    virtual bool Update();
    virtual const char *Name() const;
    virtual bool SupportsLoadSave() const;
    void LoadSave(ISerializerStream &stream, bool saving);
protected:
    ZLNKWHANDS *m_pActor; // 0x8
    ZIKHAND *m_pHand; // 0xc
    Header *m_pAnimPutItem; // 0x10
    Header *m_pAnimPutWeapon; // 0x14
    bool m_bMirrorLHandAnims; // 0x18
    float m_fHideItemFrame; // 0x1c
    ActiveAnimation *m_pBoneAnim; // 0x20
};

class ZActionPickupItem : public ZLnkAction {
public:
    virtual ~ZActionPickupItem() {}
    ZActionPickupItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimPickupItem);
    virtual bool Execute();
    virtual bool CallBack();
    virtual const char *Name() const;
    virtual bool SupportsLoadSave() const;
    void SetItem(ZItem *pItem);
    void LoadSave(ISerializerStream &stream, bool saving);
protected:
    ZItem *m_pItem; // 0x8
    ZLNKWHANDS *m_pActor; // 0xc
    ZIKHAND *m_pHand; // 0x10
    Header *m_pAnimPickupItem; // 0x14
};

class ZActionDropItem : public ZLnkAction {
public:
    virtual ~ZActionDropItem() {}
    ZActionDropItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimDropItem);
    virtual bool Execute();
    virtual bool CallBack();
    virtual const char *Name() const;
    virtual bool SupportsLoadSave() const;
    void LoadSave(ISerializerStream &stream, bool saving);
protected:
    ZLNKWHANDS *m_pActor; // 0x8
    ZIKHAND *m_pHand; // 0xc
    Header *m_pAnimDropItem; // 0x10
};

class ZActionSwapItems : public ZLnkAction {
public:
    virtual ~ZActionSwapItems() {}
    ZActionSwapItems(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pRHand, ZIKHAND *pLHand, Header *pAnimSwapItems);
    virtual bool Execute();
    virtual bool CallBack();
    virtual const char *Name() const;
    virtual bool SupportsLoadSave() const;
    void LoadSave(ISerializerStream &stream, bool saving);
protected:
    ZLNKWHANDS *m_pActor; // 0x8
    ZIKHAND *m_pRHand; // 0xc
    ZIKHAND *m_pLHand; // 0x10
    Header *m_pAnimSwapItems; // 0x14
};

class ZActionReloadItem : public ZLnkAction {
public:
    virtual ~ZActionReloadItem() {}
    ZActionReloadItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimReloadRevolver, Header *pAnimReloadPistol, Header *pAnimReloadSubMachineGun, Header *pAnimReloadRifle, Header *pAnimReloadShotgun, Header *pAnimReloadPumpgun, Header *pAnimReloadRPG);
    ZActionReloadItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimReload, bool bMirrorAnim);
    virtual bool Execute();
    virtual bool Update();
    virtual void Terminate();
    virtual const char *Name() const;
    virtual bool SupportsLoadSave() const;
    virtual Header *GetReloadAnim(ZItemTemplateWeapon *pWeaponTemplate);
    virtual uint32 GetReloadAnimId(Header *pReloadAnim);
    virtual Header *GetReloadAnimFromId(uint32 lAnimId);
    virtual float GetStartTime() const;
    virtual ZIKHAND *GetHand() const;
    virtual ZLNKWHANDS *GetActor();
    void LoadSave(ISerializerStream &stream, bool saving);
private:
    void SetSingleLoadStartEnd();
    void ReloadWeapon(ZItemWeapon *pWeapon, int32 lNumBullets);
    bool WeaponReloaded(ZItemWeapon *pWeapon) const;
protected:
    ZLNKWHANDS *m_pActor; // 0x8
    ZIKHAND *m_pHand; // 0xc
    Header *m_pAnimReloadRevolver; // 0x10
    Header *m_pAnimReloadPistol; // 0x14
    Header *m_pAnimReloadSubMachineGun; // 0x18
    Header *m_pAnimReloadRifle; // 0x1c
    Header *m_pAnimReloadPumpgun; // 0x20
    Header *m_pAnimReloadShotgun; // 0x24
    Header *m_pAnimReloadRPG; // 0x28
    Header *m_pCurrentReloadAnim; // 0x2c
    float m_fReloadStartTime; // 0x30
    float m_fCycleTime; // 0x34
    float m_fSingleLoadTimeStart; // 0x38
    float m_fSingleLoadTimeEnd; // 0x3c
    bool m_bMirrorAnim; // 0x40
    bool m_bFinishInNextCycle; // 0x41
    bool m_bFinishCycle; // 0x42
    unsigned char unknown_043[0x1];
};

class ZActionChamberItem : public ZLnkAction {
public:
    virtual ~ZActionChamberItem();
    ZActionChamberItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimChamberGun, Header *pAnimChamberRifle, Header *pAnimChamberShotgun, Header *pAnimChamberPumpgun, Header *pAnimChamberRPG, Header *pAnimChamberGrenade);
    virtual bool Execute();
    virtual bool Update();
    virtual const char *Name() const;
    virtual bool SupportsLoadSave() const;
    void LoadSave(ISerializerStream &stream, bool saving);
    void ChamberWeapon(ZItemWeapon *pWeapon);
    Header *GetChamberAnim(ZItemTemplateWeapon *pWeaponTemplate);
protected:
    ZLNKWHANDS *m_pActor; // 0x8
    ZIKHAND *m_pHand; // 0xc
    Header *m_pAnimChamberGun; // 0x10
    Header *m_pAnimChamberRifle; // 0x14
    Header *m_pAnimChamberPumpgun; // 0x18
    Header *m_pAnimChamberShotgun; // 0x1c
    Header *m_pAnimChamberRPG; // 0x20
    Header *m_pAnimChamberGrenade; // 0x24
    Header *m_pCurrentChamberAnim; // 0x28
    float m_fChamberStartTime; // 0x2c
};

typedef char check_zactiongetitem_size[(sizeof(void *) != 4 || (sizeof(ZActionGetItem) == 0x24)) ? 1 : -1];
typedef char check_zactionputitem_size[(sizeof(void *) != 4 || (sizeof(ZActionPutItem) == 0x24)) ? 1 : -1];
typedef char check_zactionpickupitem_size[(sizeof(void *) != 4 || (sizeof(ZActionPickupItem) == 0x18)) ? 1 : -1];
typedef char check_zactiondropitem_size[(sizeof(void *) != 4 || (sizeof(ZActionDropItem) == 0x14)) ? 1 : -1];
typedef char check_zactionswapitems_size[(sizeof(void *) != 4 || (sizeof(ZActionSwapItems) == 0x18)) ? 1 : -1];
typedef char check_zactionreloaditem_size[(sizeof(void *) != 4 || (sizeof(ZActionReloadItem) == 0x44)) ? 1 : -1];
typedef char check_zactionchamberitem_size[(sizeof(void *) != 4 || (sizeof(ZActionChamberItem) == 0x30)) ? 1 : -1];

#endif
