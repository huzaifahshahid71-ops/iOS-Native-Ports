#include "openblood/replaceable.h"
#include "hitman3/background/humanflow.h"
#include "hitman3/characters/zhitman3actions.h"
#include "hitman3/characters/hm3items.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/refcast.h"
#include "hitman3/characters/hm3weaponupgradecontrol.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/abs.h"
#include "engine/geomsextend/zlnkobj.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3weapons.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/rigidbody.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/eventsbase/coli.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/ztreftab.h"
#include "engine/zstdlib/ccom.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/zstdlib/zmath.h"
#include "engine/audio/soundengine/sound.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/ScriptInterfaces/audioevent.h"

enum {
    META_ShellHide = 11,
    META_ShellShow = 12,
    META_ShellEject = 13
};

template <> ZItemTemplate *geom_cast<ZItemTemplate>(ZGEOM *pObj);

int QSortCompareFunc(const void *elem1, const void *elem2);

// 0x003875d8: ZHM3ItemTool::GetHM3ItemName (68 bytes)
const char *ZHM3ItemTool::GetHM3ItemName(EHM3ItemType itemType) {
    for (int i = 0; i < eHM3NumItems; i++) {
        if (g_aHM3ItemTypeNameList[i].m_eType == itemType) {
            return g_aHM3ItemTypeNameList[itemType].m_szItemName;
        }
    }
    return 0;
}
static V3 m_vBombCenter = { 0.0f, 0.0f, 0.0f };

TypeID ZHM3ItemTemplate::m_Id = 0;
TypeID ZHM3ItemTemplate::m_Mask = 0;
ZFactoryProducer<ZHM3ItemTemplate> ZHM3ItemTemplate_Producer(0x100428,
    ZGEOMCLASSINFO("ZHM3ItemTemplate", sizeof(ZHM3ItemTemplate), 0, 0x100428, 0, "ZItemTemplate",
        ZGeomValidator<ZHM3ItemTemplate>::SetTypeIDAndMask, &ZHM3ItemTemplate::m_Id, &ZHM3ItemTemplate::m_Mask));
ZGEOMCLASSINFO &ZHM3ItemTemplate::m_OldClassInfo = ZHM3ItemTemplate_Producer.m_Data;
TypeID ZHM3ItemTemplateWeapon::m_Id = 0;
TypeID ZHM3ItemTemplateWeapon::m_Mask = 0;
ZFactoryProducer<ZHM3ItemTemplateWeapon> ZHM3ItemTemplateWeapon_Producer(0x100429,
    ZGEOMCLASSINFO("ZHM3ItemTemplateWeapon", sizeof(ZHM3ItemTemplateWeapon), 0, 0x100429, 0, "ZItemTemplateWeapon",
        ZGeomValidator<ZHM3ItemTemplateWeapon>::SetTypeIDAndMask, &ZHM3ItemTemplateWeapon::m_Id, &ZHM3ItemTemplateWeapon::m_Mask));
ZGEOMCLASSINFO &ZHM3ItemTemplateWeapon::m_OldClassInfo = ZHM3ItemTemplateWeapon_Producer.m_Data;
TypeID ZHM3Item::m_Id = 0;
TypeID ZHM3Item::m_Mask = 0;
ZFactoryProducer<ZHM3Item> ZHM3Item_Producer(0x10042a,
    ZGEOMCLASSINFO("ZHM3Item", sizeof(ZHM3Item), 0, 0x10042a, 0, "ZItem",
        ZGeomValidator<ZHM3Item>::SetTypeIDAndMask, &ZHM3Item::m_Id, &ZHM3Item::m_Mask));
ZGEOMCLASSINFO &ZHM3Item::m_OldClassInfo = ZHM3Item_Producer.m_Data;
TypeID ZHM3ItemWeapon::m_Id = 0;
TypeID ZHM3ItemWeapon::m_Mask = 0;
ZFactoryProducer<ZHM3ItemWeapon> ZHM3ItemWeapon_Producer(0x10042b,
    ZGEOMCLASSINFO("ZHM3ItemWeapon", sizeof(ZHM3ItemWeapon), 0, 0x10042b, 0, "ZItemWeapon",
        ZGeomValidator<ZHM3ItemWeapon>::SetTypeIDAndMask, &ZHM3ItemWeapon::m_Id, &ZHM3ItemWeapon::m_Mask));
ZGEOMCLASSINFO &ZHM3ItemWeapon::m_OldClassInfo = ZHM3ItemWeapon_Producer.m_Data;
TypeID ZHM3ItemWeaponCustomTemplate::m_Id = 0;
TypeID ZHM3ItemWeaponCustomTemplate::m_Mask = 0;
ZFactoryProducer<ZHM3ItemWeaponCustomTemplate> ZHM3ItemWeaponCustomTemplate_Producer(0x10042c,
    ZGEOMCLASSINFO("ZHM3ItemWeaponCustomTemplate", sizeof(ZHM3ItemWeaponCustomTemplate), 0, 0x10042c, 0, "ZHM3ItemTemplateWeapon",
        ZGeomValidator<ZHM3ItemWeaponCustomTemplate>::SetTypeIDAndMask, &ZHM3ItemWeaponCustomTemplate::m_Id, &ZHM3ItemWeaponCustomTemplate::m_Mask));
ZGEOMCLASSINFO &ZHM3ItemWeaponCustomTemplate::m_OldClassInfo = ZHM3ItemWeaponCustomTemplate_Producer.m_Data;
TypeID ZHM3ItemWeaponCustom::m_Id = 0;
TypeID ZHM3ItemWeaponCustom::m_Mask = 0;
ZFactoryProducer<ZHM3ItemWeaponCustom> ZHM3ItemWeaponCustom_Producer(0x10042d,
    ZGEOMCLASSINFO("ZHM3ItemWeaponCustom", sizeof(ZHM3ItemWeaponCustom), 0, 0x10042d, 0, "ZHM3ItemWeapon",
        ZGeomValidator<ZHM3ItemWeaponCustom>::SetTypeIDAndMask, &ZHM3ItemWeaponCustom::m_Id, &ZHM3ItemWeaponCustom::m_Mask));
ZGEOMCLASSINFO &ZHM3ItemWeaponCustom::m_OldClassInfo = ZHM3ItemWeaponCustom_Producer.m_Data;
TypeID ZHM3ItemTemplateAmmo::m_Id = 0;
TypeID ZHM3ItemTemplateAmmo::m_Mask = 0;
ZFactoryProducer<ZHM3ItemTemplateAmmo> ZHM3ItemTemplateAmmo_Producer(0x100433,
    ZGEOMCLASSINFO("ZHM3ItemTemplateAmmo", sizeof(ZHM3ItemTemplateAmmo), 0, 0x100433, 0, "ZItemTemplateAmmo",
        ZGeomValidator<ZHM3ItemTemplateAmmo>::SetTypeIDAndMask, &ZHM3ItemTemplateAmmo::m_Id, &ZHM3ItemTemplateAmmo::m_Mask));
ZGEOMCLASSINFO &ZHM3ItemTemplateAmmo::m_OldClassInfo = ZHM3ItemTemplateAmmo_Producer.m_Data;
TypeID ZHM3ItemAmmo::m_Id = 0;
TypeID ZHM3ItemAmmo::m_Mask = 0;
ZFactoryProducer<ZHM3ItemAmmo> ZHM3ItemAmmo_Producer(0x100434,
    ZGEOMCLASSINFO("ZHM3ItemAmmo", sizeof(ZHM3ItemAmmo), 0, 0x100434, 0, "ZItemAmmo",
        ZGeomValidator<ZHM3ItemAmmo>::SetTypeIDAndMask, &ZHM3ItemAmmo::m_Id, &ZHM3ItemAmmo::m_Mask));
ZGEOMCLASSINFO &ZHM3ItemAmmo::m_OldClassInfo = ZHM3ItemAmmo_Producer.m_Data;
TypeID ZHM3ItemTemplateAmmoCustom::m_Id = 0;
TypeID ZHM3ItemTemplateAmmoCustom::m_Mask = 0;
ZFactoryProducer<ZHM3ItemTemplateAmmoCustom> ZHM3ItemTemplateAmmoCustom_Producer(0x10042e,
    ZGEOMCLASSINFO("ZHM3ItemTemplateAmmoCustom", sizeof(ZHM3ItemTemplateAmmoCustom), 0, 0x10042e, 0, "ZHM3ItemTemplateAmmo",
        ZGeomValidator<ZHM3ItemTemplateAmmoCustom>::SetTypeIDAndMask, &ZHM3ItemTemplateAmmoCustom::m_Id, &ZHM3ItemTemplateAmmoCustom::m_Mask));
ZGEOMCLASSINFO &ZHM3ItemTemplateAmmoCustom::m_OldClassInfo = ZHM3ItemTemplateAmmoCustom_Producer.m_Data;
TypeID ZHM3ItemTemplateContainer::m_Id = 0;
TypeID ZHM3ItemTemplateContainer::m_Mask = 0;
ZFactoryProducer<ZHM3ItemTemplateContainer> ZHM3ItemTemplateContainer_Producer(0x100431,
    ZGEOMCLASSINFO("ZHM3ItemTemplateContainer", sizeof(ZHM3ItemTemplateContainer), 0, 0x100431, 0, "ZItemTemplateContainer",
        ZGeomValidator<ZHM3ItemTemplateContainer>::SetTypeIDAndMask, &ZHM3ItemTemplateContainer::m_Id, &ZHM3ItemTemplateContainer::m_Mask));
ZGEOMCLASSINFO &ZHM3ItemTemplateContainer::m_OldClassInfo = ZHM3ItemTemplateContainer_Producer.m_Data;
TypeID ZHM3ItemContainer::m_Id = 0;
TypeID ZHM3ItemContainer::m_Mask = 0;
ZFactoryProducer<ZHM3ItemContainer> ZHM3ItemContainer_Producer(0x100432,
    ZGEOMCLASSINFO("ZHM3ItemContainer", sizeof(ZHM3ItemContainer), 0, 0x100432, 0, "ZItemContainer",
        ZGeomValidator<ZHM3ItemContainer>::SetTypeIDAndMask, &ZHM3ItemContainer::m_Id, &ZHM3ItemContainer::m_Mask));
ZGEOMCLASSINFO &ZHM3ItemContainer::m_OldClassInfo = ZHM3ItemContainer_Producer.m_Data;
TypeID ZHM3ItemBomb::m_Id = 0;
TypeID ZHM3ItemBomb::m_Mask = 0;
ZFactoryProducer<ZHM3ItemBomb> ZHM3ItemBomb_Producer(0x100450,
    ZGEOMCLASSINFO("ZHM3ItemBomb", sizeof(ZHM3ItemBomb), 0, 0x100450, 0, "ZHM3ItemWeapon",
        ZGeomValidator<ZHM3ItemBomb>::SetTypeIDAndMask, &ZHM3ItemBomb::m_Id, &ZHM3ItemBomb::m_Mask));
ZGEOMCLASSINFO &ZHM3ItemBomb::m_OldClassInfo = ZHM3ItemBomb_Producer.m_Data;
TypeID ZHM3ItemTemplateBomb::m_Id = 0;
TypeID ZHM3ItemTemplateBomb::m_Mask = 0;
ZFactoryProducer<ZHM3ItemTemplateBomb> ZHM3ItemTemplateBomb_Producer(0x100451,
    ZGEOMCLASSINFO("ZHM3ItemTemplateBomb", sizeof(ZHM3ItemTemplateBomb), 0, 0x100451, 0, "ZHM3ItemTemplateWeapon",
        ZGeomValidator<ZHM3ItemTemplateBomb>::SetTypeIDAndMask, &ZHM3ItemTemplateBomb::m_Id, &ZHM3ItemTemplateBomb::m_Mask));
ZGEOMCLASSINFO &ZHM3ItemTemplateBomb::m_OldClassInfo = ZHM3ItemTemplateBomb_Producer.m_Data;
TypeID ZHM3ClipParticleControl::m_Id = 0;
TypeID ZHM3ClipParticleControl::m_Mask = 0;
ZFactoryProducer<ZHM3ClipParticleControl> ZHM3ClipParticleControl_Producer(0x10044e,
    ZGEOMCLASSINFO("ZHM3ClipParticleControl", sizeof(ZHM3ClipParticleControl), 0, 0x10044e, 0, "ZAllocMany",
        ZGeomValidator<ZHM3ClipParticleControl>::SetTypeIDAndMask, &ZHM3ClipParticleControl::m_Id, &ZHM3ClipParticleControl::m_Mask));
ZGEOMCLASSINFO &ZHM3ClipParticleControl::m_OldClassInfo = ZHM3ClipParticleControl_Producer.m_Data;
ZMessageResolver ZHM3ItemBomb::m_msgProjectileHit("ProjectileHit");
ZMessageResolver ZHM3ItemBomb::m_msgHM3ExplodeBomb("HM3ExplodeBomb");
ZMessageResolver ZHM3ItemBomb::m_msgHM3ExplodeBombNoDelay("HM3ExplodeBombNoDelay");
ZMessageResolver ZHM3ItemBomb::m_msgExplodeBomb("ExplodeBomb");
ZMessageResolver ZHM3ItemBomb::m_msgNotifyShotActivate("MSG_NOTIFYZSHOTACTIVATEGEOM");
ZMessageResolver ZHM3ItemBomb::m_msgGetRoomShatterList("GetRoomShatterList");
ZMessageResolver ZHM3ItemBomb::m_msgGetRoomShotActivateList("GetRoomShotActivateList");
ZMessageResolver ZHM3ItemBomb::m_msgExplosionSplash("ExplosionSplash");
ZROUTCLASSINFO ZGEOM_ZHM3WeaponScope_ClassInfo("ZGEOM_ZHM3WeaponScope", sizeof(ZHM3WeaponScope), 0, "ZHM3WeaponScope", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZHM3WeaponScope> ZHM3WeaponScope_Producer("ZGEOM_ZHM3WeaponScope", ZGEOM_ZHM3WeaponScope_ClassInfo);
ZFactoryProducer<ZHM3WeaponScope> ZHM3WeaponScope_Producer2("ZHM3WeaponScope", ZGEOM_ZHM3WeaponScope_ClassInfo);
ZROUTCLASSINFO ZGEOM_ZHM3ScopeDescriptor_ClassInfo("ZGEOM_ZHM3ScopeDescriptor", sizeof(ZHM3ScopeDescriptor), 0, "ZHM3ScopeDescriptor", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZHM3ScopeDescriptor> ZHM3ScopeDescriptor_Producer("ZGEOM_ZHM3ScopeDescriptor", ZGEOM_ZHM3ScopeDescriptor_ClassInfo);
ZFactoryProducer<ZHM3ScopeDescriptor> ZHM3ScopeDescriptor_Producer2("ZHM3ScopeDescriptor", ZGEOM_ZHM3ScopeDescriptor_ClassInfo);

// 0x0038761c: ZHM3ItemTool::GetHM3Type (112 bytes)
EHM3ItemType ZHM3ItemTool::GetHM3Type(const char *szName) {
    for (int i = 0; i < eHM3NumItems; i++) {
        if (strcasecmp(szName, g_aHM3ItemTypeNameList[i].m_szItemName) == 0) {
            return g_aHM3ItemTypeNameList[i].m_eType;
        }
    }
    return eHM3NoType;
}

// 0x0038768c: ZHM3ItemTool::GetHM3Type (160 bytes)
EHM3ItemType ZHM3ItemTool::GetHM3Type(ZItem *pItem) {
    ZHM3ItemTemplate *pTemplate = GetHM3ItemTemplate(pItem);
    if (pTemplate) {
        return pTemplate->GetHM3ItemType();
    }
    ZHM3ItemTemplateWeapon *pWeaponTemplate = GetHM3ItemTemplateWeapon(pItem);
    if (pWeaponTemplate) {
        return pWeaponTemplate->GetHM3ItemType();
    }
    if (pItem && IsGeomType<ZHM3ItemContainer>(pItem)) {
        return static_cast<ZHM3ItemContainer *>(pItem)->GetHM3ItemType();
    }
    return eHM3NoType;
}

// 0x0038772c: ZHM3ItemTool::GetHM3ItemTemplate (164 bytes)
ZHM3ItemTemplate *ZHM3ItemTool::GetHM3ItemTemplate(ZItem *pItem) {
    ZHM3ItemTemplate *pTemplate;
    if (!pItem) {
        pTemplate = 0;
    } else if (IsGeomType<ZHM3Item>(pItem)) {
        ZItemTemplate *pItemTemplate = pItem->GetItemTemplate();
        pTemplate = IsGeomType<ZHM3ItemTemplate>(pItemTemplate)
            ? static_cast<ZHM3ItemTemplate *>(pItemTemplate)
            : 0;
    } else {
        pTemplate = 0;
    }
    return pTemplate;
}

// 0x003877d0: ZHM3ItemTool::GetHM3ItemTemplateWeapon (112 bytes)
ZHM3ItemTemplateWeapon *ZHM3ItemTool::GetHM3ItemTemplateWeapon(ZItem *pItem) {
    ZHM3ItemTemplateWeapon *pTemplate;
    if (!pItem) {
        pTemplate = 0;
    } else if (IsGeomType<ZHM3ItemWeapon>(pItem)) {
        pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(pItem->GetItemTemplate());
    } else {
        pTemplate = 0;
    }
    return pTemplate;
}

// 0x00387840: ZHM3ItemTool::GetHM3OSDSpriteID (96 bytes)
EOSD_SPRITE_ID ZHM3ItemTool::GetHM3OSDSpriteID(EHM3ItemType itemType) {
    switch (itemType) {
    case eHM3Gun_NailGun_01:
    case eHM3CC_BaseballBat_01:
    case eHM3CC_FiberWire_01:
    case eHM3CC_FireExtinguisher_01:
    case eHM3CC_Knife_Bowie_01:
    case eHM3CC_Knife_Kitchen_01:
    case eHM3CC_NailFile_01:
    case eHM3CC_Pens_01:
    case eHM3CC_PickAxe_01:
    case eHM3CC_StunGun_01:
    case eHM3CC_Sword_Cane_01:
    case eHM3CC_Sword_Marine_01:
    case eHM3CC_Syringe_Anastetic_01:
    case eHM3CC_Syringe_Laxative_01:
    case eHM3CC_Syringe_Poison_01:
    case eHM3CC_HedgeCutter_01:
    case eHM3CC_PitchFork_01:
    case eHM3Ammo_DartTranquilizer_01:
    case eHM3CCKnifeStiletto01:
    case eHM3CCShovel:
    case eHM3CC_BaseballBat_Used_01:
    case eHM3CC_FireExtinguisher_Used_01:
    case eHM3CC_Shovel_Used_01:
    case eHM3CC_HedgeCutter_Used_01:
    case eHM3CC_PickAxe_Used_01:
        return SI_CLOSECOMBAT;
    case eHM3CustomSG:
    case eHM3Rifle_Remington_01:
        return SI_W_SPAS_12_COSTUM;
    case eHM3CustomMG:
    case eHM3Rifle_Enfield_01:
    case eHM3Rifle_FN2000_01:
    case eHM3Rifle_M14_01:
    case eHM3Rifle_SG552_01:
        return SI_W_M4A1_COSTUM;
    case eHM3CustomSniper:
    case eHM3SniperRifle_Browning_01:
    case eHM3SniperRifle_Dragunov_01:
    case eHM3SniperRifle_SakoTRG_01:
        return SI_W_WA2000_COSTUM;
    case eHM3CustomSMG:
    case eHM3SMG_FamaeSAF_01:
    case eHM3SMG_MP5_01:
    case eHM3SMG_MP7_01:
    case eHM3SMG_RugerMP9_01:
    case eHM3SMG_SteyrTMP_01:
        return SI_W_MP5_COSTUM;
    case eHM3CustomHardballer:
    case eHM3CustomHardballerPickup:
    case eHM3Gun_Browning_01:
    case eHM3Gun_DesertEagle_01:
    case eHM3Gun_HKusp_01:
    case eHM3Gun_HKusp_Silenced_01:
    case eHM3Gun_Mauser_01:
    case eHM3Gun_PropMauser_01:
    case eHM3Gun_SixShooter_01:
    case eHM3Gun_StubNosed_01:
    case eHM3Gun_Taurus_01:
    case eHM3Gun_Albino_01:
    case eHM3GunSnubNosed01:
        return SI_W_PISTOL_COSTUM;
    default:
        return SI_ITEM;
    }
}

// 0x003878a0: ZHM3ItemTool::IsShootingWeapon (564 bytes)
bool ZHM3ItemTool::IsShootingWeapon(EHM3ItemType itemType) {
    zstring sItemName = ZHM3ItemTool::GetHM3ItemName(itemType);
    if (sItemName.compare("Gun_", 4) == 0
        || sItemName.compare("Custom_", 7) == 0
        || sItemName.compare("Rifle_", 6) == 0
        || sItemName.compare("Sniper", 6) == 0
        || sItemName.compare("SMG_", 4) == 0)
        return true;
    return false;
}

// 0x00387ad4: ZHM3ItemTool::SpriteSizeLarge (56 bytes)
bool ZHM3ItemTool::SpriteSizeLarge(EHM3ItemType itemType) {
    switch (itemType) {
    case eHM3Gun_DesertEagle_01:
    case eHM3Gun_Mauser_01:
    case eHM3Gun_NailGun_01:
    case eHM3SMG_FamaeSAF_01:
    case eHM3SMG_SteyrTMP_01:
        return true;
    }
    return false;
}

// 0x00387b0c: ZHM3ItemTool::IsCustomWeapon (16 bytes)
bool ZHM3ItemTool::IsCustomWeapon(EHM3ItemType itemType) {
    return itemType >= eHM3CustomHardballer && itemType <= eHM3CustomSG;
}

// 0x00387b1c: ZHM3ItemTool::GetItemCategory (104 bytes)
EHM3ItemCategory ZHM3ItemTool::GetItemCategory(EHM3ItemType itemType) {
    switch (itemType) {
    case eHM3CustomHardballer:
    case eHM3CustomHardballerPickup:
    case eHM3Gun_Browning_01:
    case eHM3Gun_DesertEagle_01:
    case eHM3Gun_HKusp_01:
    case eHM3Gun_HKusp_Silenced_01:
    case eHM3Gun_Mauser_01:
    case eHM3Gun_PropMauser_01:
    case eHM3Gun_NailGun_01:
    case eHM3Gun_SixShooter_01:
    case eHM3Gun_StubNosed_01:
    case eHM3Gun_Taurus_01:
    case eHM3Gun_Albino_01:
    case eHM3CC_StunGun_01:
        return GUN;
    case eHM3RemoteBomb:
        return BOMB;
    case eHM3CustomSMG:
    case eHM3SMG_FamaeSAF_01:
    case eHM3SMG_MP5_01:
    case eHM3SMG_MP7_01:
    case eHM3SMG_RugerMP9_01:
    case eHM3SMG_SteyrTMP_01:
        return SMG;
    case eHM3CC_FiberWire_01:
        return FIBER_WIRE;
    case eHM3CC_Syringe_Anastetic_01:
    case eHM3CC_Syringe_Laxative_01:
    case eHM3CC_Syringe_Poison_01:
    case eHM3CloseCombatChloroform:
    case eHM3CCSyringeHeartAttack:
        return SYRINGE;
    case eHM3CustomSniper:
    case eHM3CustomMG:
    case eHM3CustomSG:
    case eHM3Rifle_Airrifle_Tranquilizer_01:
    case eHM3Rifle_Enfield_01:
    case eHM3Rifle_FN2000_01:
    case eHM3Rifle_M14_01:
    case eHM3Rifle_Remington_01:
    case eHM3Rifle_SG552_01:
    case eHM3Sniper:
    case eHM3SniperRifle_Browning_01:
    case eHM3SniperRifle_Dragunov_01:
    case eHM3SniperRifle_SakoTRG_01:
    case eHM3CC_BaseballBat_01:
    case eHM3CC_FireExtinguisher_01:
    case eHM3CC_PickAxe_01:
    case eHM3CC_Sword_Cane_01:
    case eHM3CC_Sword_Marine_01:
    case eHM3CC_HedgeCutter_01:
    case eHM3CloseCombatSword:
    case eHM3CloseCombatGolfclub:
    case eHM3CCShovel:
    case eHM3CC_BaseballBat_Used_01:
    case eHM3CC_FireExtinguisher_Used_01:
    case eHM3CC_Shovel_Used_01:
    case eHM3CC_HedgeCutter_Used_01:
    case eHM3CC_PickAxe_Used_01:
        return NONCONCEALABLE;
    case eHM3CC_Knife_Bowie_01:
    case eHM3CC_Knife_Butterfly_01:
    case eHM3CC_Knife_Kitchen_01:
    case eHM3CC_Knife_Throwing_01:
    case eHM3CloseCombatKnife:
    case eHM3CCKnifeStiletto01:
    case eHM3CCKnifeMeatCleaver01:
    case eHM3ItemKnife:
    case eHM3CCScrewdriver01:
    case eHM3CC_Screwdriver_Used_01:
        return KNIFE;
    default:
        return NONE_SPECIFIED;
    }
}

// 0x00387b84: ZHM3ItemTool::MaxNumOfItem (60 bytes)
int32 ZHM3ItemTool::MaxNumOfItem(EHM3ItemCategory eITemCategori) {
    switch (eITemCategori) {
    case GUN:
        return 1;
    case SMG:
        return 1;
    case NONCONCEALABLE:
        return 1;
    case KNIFE:
        return 1;
    case BOMB:
        return 1;
    case SYRINGE:
        return 2;
    case FIBER_WIRE:
        return 1;
    }
    return 0;
}

// 0x00387bc0: ZHM3ItemTool::GetCenSize (504 bytes)
void ZHM3ItemTool::GetCenSize(ZGEOM *pGeom, float *v3Cen, float *v3Size) {
    ZBaseGeom *pBaseGeom;
    if (IsGeomType<ZItem>(pGeom)) {
        ZItem *pItem = static_cast<ZItem *>(pGeom);
        pBaseGeom = pItem->GetMain()->m_pBaseGeom;
    } else {
        pBaseGeom = pGeom->m_pBaseGeom;
    }
    V3 v3Max;
    V3 v3Min;
    const SPrims *pPrim = static_cast<const SPrims *>(g_pRenderDll->m_pPrimControl->GetPrimData(pBaseGeom->GetPrimHandle()));
    if (pPrim) {
        if (pPrim->lType == PRIMTYPE_OBJECT_HEADER) {
            const SPrimObjectHeader *pPrimObject = static_cast<const SPrimObjectHeader *>(pPrim);
            v3copy(v3Min, pPrimObject->vMin);
            v3copy(v3Max, pPrimObject->vMax);
        } else if (pPrim->lType < PRIMTYPE_SPRITES_ARRAY) {
            const SPrimDrawSetup *pPrimDrawSetup = static_cast<const SPrimDrawSetup *>(ResolvePrim(pBaseGeom->GetPrimHandle()));
            const SPrimHeaderStrip *pPrimHeaderStrip = static_cast<const SPrimHeaderStrip *>(g_pRenderDll->m_pPrimControl->GetPrimData(pPrimDrawSetup->lTempHeader));
            v3copy(v3Min, pPrimHeaderStrip->vMin);
            v3copy(v3Max, pPrimHeaderStrip->vMax);
        }
    }
    v3sub(v3Size, v3Max, v3Min);
    vscalar(v3Size, 0.5f);
    vadd(v3Cen, v3Min, v3Max);
    vscalar(v3Cen, 0.5f);
    pBaseGeom->GetRootPoint(v3Cen);
    pBaseGeom->GetRootVect(v3Size);
}

// 0x00387db8: ZHM3ItemTool::GetBBOffsetSize (492 bytes)
void ZHM3ItemTool::GetBBOffsetSize(ZGEOM *pGeom, float *vOffset, float *vSize) {
    ZBaseGeom *pBaseGeom;
    if (IsGeomType<ZItem>(pGeom)) {
        ZItem *pItem = static_cast<ZItem *>(pGeom);
        pBaseGeom = pItem->GetMain()->m_pBaseGeom;
    } else {
        pBaseGeom = pGeom->m_pBaseGeom;
    }
    V3 v3Max;
    V3 v3Min;
    const SPrims *pPrim = static_cast<const SPrims *>(g_pRenderDll->m_pPrimControl->GetPrimData(pBaseGeom->GetPrimHandle()));
    if (pPrim) {
        if (pPrim->lType == PRIMTYPE_OBJECT_HEADER) {
            const SPrimObjectHeader *pPrimObject = static_cast<const SPrimObjectHeader *>(pPrim);
            v3copy(v3Min, pPrimObject->vMin);
            v3copy(v3Max, pPrimObject->vMax);
        } else if (pPrim->lType < PRIMTYPE_SPRITES_ARRAY) {
            const SPrimDrawSetup *pPrimDrawSetup = static_cast<const SPrimDrawSetup *>(ResolvePrim(pBaseGeom->GetPrimHandle()));
            const SPrimHeaderStrip *pPrimHeaderStrip = static_cast<const SPrimHeaderStrip *>(g_pRenderDll->m_pPrimControl->GetPrimData(pPrimDrawSetup->lTempHeader));
            v3copy(v3Min, pPrimHeaderStrip->vMin);
            v3copy(v3Max, pPrimHeaderStrip->vMax);
        }
    }
    v3sub(vSize, v3Max, v3Min);
    vscalar(vSize, 0.5f);
    vabs(vSize);
    vadd(vOffset, v3Min, v3Max);
    vscalar(vOffset, 0.5f);
}

// 0x00387fa4: ZHM3ItemTemplateWeapon::PostLoad (32 bytes)
// The HM3 template adds presentation data but its serialized weapon state is
// restored by the engine weapon template.
bool ZHM3ItemTemplateWeapon::PostLoad(ISerializerStream &stream) {
    ZItemTemplateWeapon::PostLoad(stream);
    return true;
}

// 0x00387fc4: ZHM3Item::GetPropertyPoisonInfected (16 bytes)
void ZHM3Item::GetPropertyPoisonInfected(bool &p) {
    p = (m_ItemProperties & ePoisonInfected) != 0;
}

// 0x00387fd4: ZHM3Item::GetPropertyAnasteticInfected (20 bytes)
void ZHM3Item::GetPropertyAnasteticInfected(bool &p) {
    p = (m_ItemProperties & eAnasteticInfected) != 0;
}

// 0x00387fe8: ZHM3Item::GetPropertyAphrodiciacInfected (20 bytes)
void ZHM3Item::GetPropertyAphrodiciacInfected(bool &p) {
    p = (m_ItemProperties & eAphrodiciacInfected) != 0;
}

// 0x00387ffc: ZHM3Item::SetPropertyPoisonInfected (36 bytes)
void ZHM3Item::SetPropertyPoisonInfected(const bool &p) {
    if (p) {
        m_ItemProperties |= ePoisonInfected;
    } else {
        m_ItemProperties &= ~ePoisonInfected;
    }
}

// 0x00388020: ZHM3Item::SetPropertyAnasteticInfected (36 bytes)
void ZHM3Item::SetPropertyAnasteticInfected(const bool &p) {
    if (p) {
        m_ItemProperties |= eAnasteticInfected;
    } else {
        m_ItemProperties &= ~eAnasteticInfected;
    }
}

// 0x00388044: ZHM3Item::SetPropertyAphrodiciacInfected (36 bytes)
void ZHM3Item::SetPropertyAphrodiciacInfected(const bool &p) {
    if (p) {
        m_ItemProperties |= eAphrodiciacInfected;
    } else {
        m_ItemProperties &= ~eAphrodiciacInfected;
    }
}

// 0x00388068: ZHM3Item::ClearInfection (76 bytes)
void ZHM3Item::ClearInfection() {
    SetPropertyPoisonInfected(false);
    SetPropertyAnasteticInfected(false);
    SetPropertyAphrodiciacInfected(false);
}

// 0x003880b4: ZHM3Item::EnablePickup (36 bytes)
void ZHM3Item::EnablePickup(bool bEnable) {
    if (bEnable && m_bForceUnpickable) {
        bEnable = false;
    }
    ZItem::EnablePickup(bEnable);
}

// 0x003880d8: ZHM3ItemWeaponCustomTemplate::PostLoad (84 bytes)
bool ZHM3ItemWeaponCustomTemplate::PostLoad(ISerializerStream &stream) {
    ZHM3ItemTemplateWeapon::PostLoad(stream);
    m_CustomData.m_bHasMagazine = CanHaveMagazines();
    return true;
}

// 0x0038812c: ZHM3ItemTemplate::PostLoad (8 bytes)
bool ZHM3ItemTemplate::PostLoad(ISerializerStream &stream) {
    return true;
}

// 0x00388134: ZHM3ItemTemplate::FindInGroup (252 bytes)
ZItemTemplate *ZHM3ItemTemplate::FindInGroup(ZGROUP *pGroup, const char *pszName) {
    if (!pGroup) {
        return 0;
    }
    ZItemTemplate *pItemTemplate = geom_cast<ZItemTemplate>(pGroup->FindGeom(pszName, 0));
    if (!pItemTemplate) {
        for (ZBaseGeom *pGeom = pGroup->m_pGroupFirst; pGeom; pGeom = pGeom->Next()) {
            if (IsGeomType<ZGROUP>(pGeom)) {
                pItemTemplate = geom_cast<ZItemTemplate>(static_cast<ZGROUP *>(pGeom->m_pExtraGeom)->FindGeom(pszName, 0));
                if (pItemTemplate) {
                    break;
                }
            }
        }
    }
    return pItemTemplate;
}

// 0x00388230: ZHM3ItemTemplate::ZHM3ItemTemplate (96 bytes)
ZHM3ItemTemplate::ZHM3ItemTemplate(const char *pName, ZBaseGeom *pBaseGeom) : ZItemTemplate(pName, pBaseGeom) {
    m_szHM3NormalHoldAnim.m_StringObject = 0;
    m_szHM3RunHoldAnim.m_StringObject = 0;
    m_szActorHoldAnim.m_StringObject = 0;
    Initialize(pName, pBaseGeom);
}

// 0x00388290: ZHM3ItemTemplate::Initialize (632 bytes)
void ZHM3ItemTemplate::Initialize(const char *pName, ZBaseGeom *pBaseGeom) {
    m_eHM3ItemType = ZHM3ItemTool::GetHM3Type(pName);
    m_szHM3NormalHoldAnim = m_szHM3RunHoldAnim = m_szActorHoldAnim = 0;
    m_nActorHoldAnimIdx = -1;
    m_nHM3RunHoldAnimIdx = -1;
    m_nHM3NormalHoldAnimIdx = -1;
    GetHM3GameData()->GetItemTemplates().Add(GetRef());
    m_iNumBites = 1;
}

// 0x00388508: ZHM3ItemTemplate::~ZHM3ItemTemplate (288 bytes)
ZHM3ItemTemplate::~ZHM3ItemTemplate() {
}

// 0x0038874c: ZHM3ItemTemplate::CopyData (8 bytes)
void ZHM3ItemTemplate::CopyData(const ZGEOM *Source) {
}

// 0x00388754: ZHM3ItemTemplate::CreateItem (176 bytes)
ZItem *ZHM3ItemTemplate::CreateItem(ZGROUP *pDest, uint32 lItemResourceId, bool bForceVisibleState, bool bVisibleState) {
    uint32 lItemClassId = GetItemClassId();
    ZItem *pItem = static_cast<ZItem *>(pDest->CreateResourceGeom(Name(), lItemResourceId, lItemClassId, true));
    if (pItem) {
        pItem->SetItemTemplate(GetRef());
        pItem->DoInit();
    }
    return pItem;
}

// 0x00388804: ZHM3Item::ZHM3Item (56 bytes)
ZHM3Item::ZHM3Item(const char *pName, ZBaseGeom *pBaseGeom) : ZItem(pName, pBaseGeom) {
    m_eOverriddenType = eHM3NoType;
    m_ItemProperties = 0;
}

// 0x0038883c: ZHM3Item::Name (72 bytes)
const char *ZHM3Item::Name() {
    if (m_eOverriddenType) {
        return ZHM3ItemTool::GetHM3ItemName(m_eOverriddenType);
    }
    return ZGEOM::Name();
}

// 0x00388884: ZHM3Item::ClassInit (20 bytes)
void ZHM3Item::ClassInit() {
    ZGROUP::ClassInit();
}

// 0x00388898: ZHM3Item::ClassInit2 (20 bytes)
void ZHM3Item::ClassInit2() {
    ZItem::ClassInit2();
}

// 0x003888ac: ZHM3Item::PostClassInit (128 bytes)
void ZHM3Item::PostClassInit() {
    ZItem::PostClassInit();
    m_pGround = static_cast<ZLNKOBJ *>(FindGeom("Ground*", 0));
    if (m_pGround) {
        m_pAnimUse = m_pGround->GetAnimHeaderFromHandleName("/Movement/Use");
        if (!m_pAnimUse) {
            m_pGround->DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command);
        }
    }
}

// 0x0038892c: ZHM3Item::PostClassInit2 (20 bytes)
void ZHM3Item::PostClassInit2() {
    ZItem::PostClassInit2();
}

// 0x00388940: ZHM3Item::CreateFromTemplate (20 bytes)
void ZHM3Item::CreateFromTemplate() {
    ZItem::CreateFromTemplate();
}

// 0x00388954: ZHM3Item::CopyData (20 bytes)
void ZHM3Item::CopyData(const ZGEOM *Source) {
    ZItem::CopyData(Source);
}

// 0x00388968: ZHM3Item::RemoveBite (88 bytes)
uint32 ZHM3Item::RemoveBite() {
    uint8 iNumBites = 0;
    ZHM3ItemTemplate *pTemplate = static_cast<ZHM3ItemTemplate *>(GetItemTemplate());
    if (pTemplate) {
        iNumBites = pTemplate->m_iNumBites;
    }
    if (m_iNumBitesRemoved < iNumBites) {
        m_iNumBitesRemoved++;
    }
    return m_iNumBitesRemoved;
}

// 0x003889c0: ZHM3Item::GetNumBites (72 bytes)
uint32 ZHM3Item::GetNumBites() {
    uint8 iNumBites = 0;
    ZHM3ItemTemplate *pTemplate = static_cast<ZHM3ItemTemplate *>(GetItemTemplate());
    if (pTemplate) {
        iNumBites = pTemplate->m_iNumBites;
    }
    return iNumBites - m_iNumBitesRemoved;
}

// 0x00388a08: ZHM3Item::RestoreBites (96 bytes)
void ZHM3Item::RestoreBites(uint32 iNum) {
    uint8 iNumBites = 0;
    ZHM3ItemTemplate *pTemplate = static_cast<ZHM3ItemTemplate *>(GetItemTemplate());
    if (pTemplate) {
        iNumBites = pTemplate->m_iNumBites;
    }
    if (iNum == 0 || iNumBites < iNum) {
        m_iNumBitesRemoved = 0;
    } else {
        m_iNumBitesRemoved = iNum;
    }
}

// 0x00388a68: ZHM3Item::VerifyItemTemplate (124 bytes)
bool ZHM3Item::VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const {
    bool bValid = false;
    if (pItemTemplate) {
        if (IsGeomType<ZHM3ItemTemplate>(pItemTemplate)) {
            bValid = true;
        } else {
            bValid = ZItem::VerifyItemTemplate(pItemTemplate);
        }
    }
    return bValid;
}

// 0x00388ae4: ZHM3Item::GetHM3ItemType (136 bytes)
EHM3ItemType ZHM3Item::GetHM3ItemType() const {
    if (m_eOverriddenType) {
        return m_eOverriddenType;
    }
    ZItemTemplate *pTemplate = GetItemTemplate();
    if (IsGeomType<ZHM3ItemTemplate>(pTemplate)) {
        return static_cast<ZHM3ItemTemplate *>(pTemplate)->GetHM3ItemType();
    }
    return eHM3NoType;
}

// 0x00388b6c: ZHM3Item::UseItemActivateAnimation (64 bytes)
void ZHM3Item::UseItemActivateAnimation() {
    if (m_pGround && m_pAnimUse) {
        m_pGround->ActivateAnim(m_pAnimUse, ANIMCON_StopMatching);
    }
}

// 0x00388bac: ZHM3ItemTemplateContainer::ZHM3ItemTemplateContainer (96 bytes)
ZHM3ItemTemplateContainer::ZHM3ItemTemplateContainer(const char *pName, ZBaseGeom *pBaseGeom) : ZItemTemplateContainer(pName, pBaseGeom) {
    m_szHM3NormalHoldAnim.m_StringObject = 0;
    m_szHM3RunHoldAnim.m_StringObject = 0;
    m_szActorHoldAnim.m_StringObject = 0;
    Initialize(pName, pBaseGeom);
}

// 0x00388c0c: ZHM3ItemTemplateContainer::Initialize (624 bytes)
void ZHM3ItemTemplateContainer::Initialize(const char *pName, ZBaseGeom *pBaseGeom) {
    m_eHM3ItemType = ZHM3ItemTool::GetHM3Type(pName);
    m_szHM3NormalHoldAnim = m_szHM3RunHoldAnim = m_szActorHoldAnim = 0;
    m_nActorHoldAnimIdx = -1;
    m_nHM3RunHoldAnimIdx = -1;
    m_nHM3NormalHoldAnimIdx = -1;
    GetHM3GameData()->GetItemTemplates().Add(GetRef());
}

// 0x00388e7c: ZHM3ItemTemplateContainer::CopyData (8 bytes)
void ZHM3ItemTemplateContainer::CopyData(const ZGEOM *Source) {
}

// 0x00388e84: ZHM3ItemTemplateContainer::~ZHM3ItemTemplateContainer (288 bytes)
ZHM3ItemTemplateContainer::~ZHM3ItemTemplateContainer() {
}

// 0x003890c8: ZHM3ItemContainer::ZHM3ItemContainer (48 bytes)
ZHM3ItemContainer::ZHM3ItemContainer(const char *pName, ZBaseGeom *pBaseGeom) : ZItemContainer(pName, pBaseGeom) {}

// 0x003890f8: ZHM3ItemContainer::PostClassInit (68 bytes)
void ZHM3ItemContainer::PostClassInit() {
    ZItemContainer::PostClassInit();
    m_pGround = static_cast<ZLNKOBJ *>(FindGeom("Ground*", 0));
}

// 0x0038913c: ZHM3ItemContainer::VerifyItemTemplate (76 bytes)
bool ZHM3ItemContainer::VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const {
    return pItemTemplate && IsGeomType<ZHM3ItemTemplateContainer>(pItemTemplate);
}

// 0x00389188: ZHM3ItemContainer::InitItemContainerAction (80 bytes)
void ZHM3ItemContainer::InitItemContainerAction() {
    if (!GetHM3GameData()->GetHitman()->IsItemSuitcase(this, true)) {
        ZItemContainer::InitItemContainerAction();
    }
}

// 0x003891d8: ZHM3ItemContainer::GetHM3ItemType (124 bytes)
EHM3ItemType ZHM3ItemContainer::GetHM3ItemType() const {
    ZItemTemplate *pTemplate = GetItemTemplate();
    if (IsGeomType<ZHM3ItemTemplateContainer>(pTemplate)) {
        return static_cast<ZHM3ItemTemplateContainer *>(pTemplate)->GetHM3ItemType();
    }
    return eHM3NoType;
}

// 0x00389254: ZHM3ItemContainer::InsertItem (24 bytes)
void ZHM3ItemContainer::InsertItem(REF rItem, bool bIgnoreCanContain) {
    ZItemContainer::InsertItem(rItem, bIgnoreCanContain);
}

// 0x0038926c: ZHM3ItemContainer::RemoveItem (20 bytes)
void ZHM3ItemContainer::RemoveItem(REF rItem) {
    ZItemContainer::RemoveItem(rItem);
}

// 0x00389280: ZHM3ItemContainer::IsDetectable (100 bytes)
bool ZHM3ItemContainer::IsDetectable() const {
    if (GetHM3ItemType() == eHM3ContainerSuitcaseSniper01) {
        sSuitcaseItem suitcaseItem;
        if (GetHM3GameData()->GetLevelLinking()->GetAvailableItem(eHM3Suitcase, suitcaseItem)
            && (suitcaseItem.lUpgradeMask & (static_cast<uint64>(1) << UT_Silencer1))) {
            return false;
        }
    }
    return true;
}

// 0x003892e4: ZHM3ItemContainer::EnablePickup (36 bytes)
void ZHM3ItemContainer::EnablePickup(bool bEnable) {
    if (bEnable && m_bForceUnpickable) {
        bEnable = false;
    }
    ZItemContainer::EnablePickup(bEnable);
}

// 0x00389308: ZHM3ItemContainer::CanContainItem (308 bytes)
bool ZHM3ItemContainer::CanContainItem(ZItem *pItem) {
    if (!pItem)
        return false;
    if (!IsGeomType<ZItem>(pItem))
        return false;
    EHM3ItemType ItemType = ZHM3ItemTool::GetHM3Type(pItem);
    if (ItemType == eHM3ItemCoin || ItemType == eHM3PainKillers || ItemType == eHM3Adrenaline)
        return false;
    if (!GetHM3GameData()->GetHitman()->IsItemDropThrowable(pItem))
        return false;
    if (!GetHM3GameData()->GetHitman()->IsItemSuitcase(this, false) || GetHM3GameData()->GetHitman()->IsItemSuitcase(this, true))
        return ZItemContainer::CanContainItem(pItem);
    if (ItemType >= eHM3Rifle_Airrifle_Tranquilizer_01 && ItemType < eHM3CC_BaseballBat_01 || ItemType == eHM3CustomSniper || ItemType == eHM3CustomSMG || ItemType == eHM3CustomMG || ItemType == eHM3CustomSG)
        return false;
    return ZItemContainer::CanContainItem(pItem);
}

// 0x0038943c: ZHM3ItemTemplateWeapon::ZHM3ItemTemplateWeapon (124 bytes)
ZHM3ItemTemplateWeapon::ZHM3ItemTemplateWeapon(const char *pName, ZBaseGeom *pBaseGeom) : ZItemTemplateWeapon(pName, pBaseGeom) {
    m_pAnimNameActorReload.m_StringObject = 0;
    m_pAnimNameActorChamber.m_StringObject = 0;
    m_pAnimName1stPersonAim.m_StringObject = 0;
    m_pAnimName1stPersonRecoil.m_StringObject = 0;
    m_1stPersonAimId.iIndex = -1;
    m_1stPersonRecoilId.iIndex = -1;
    m_eHM3RecoilRandom = eNoRandom;
    m_fRecoilStrengthX = 0.0f;
    m_fRecoilStrengthY = 0.0f;
    m_eScope = eNoScope;
    m_eSilencerType = eNotSilent;
    m_pClipParticleControl = 0;
    m_eHM3ItemType = ZHM3ItemTool::GetHM3Type(pName);
}

// 0x003894b8: ZHM3ItemTemplateWeapon::ZHM3ItemTemplateWeapon (124 bytes)

// 0x00389534: ZHM3ItemTemplateWeapon::~ZHM3ItemTemplateWeapon (364 bytes)
ZHM3ItemTemplateWeapon::~ZHM3ItemTemplateWeapon() {
}

// 0x0038997c: ZHM3ItemTemplateWeapon::ClassInit (48 bytes)
void ZHM3ItemTemplateWeapon::ClassInit() {
    ZItemTemplateWeapon::ClassInit();
    m_fRecoilStrengthY = -m_fRecoilStrengthY;
}

// 0x003899ac: ZHM3ItemTemplateWeapon::ClassInit2 (120 bytes)
void ZHM3ItemTemplateWeapon::ClassInit2() {
    ZItemTemplateWeapon::ClassInit2();
    ZAnimTemplatesNames templateNames = ZAnimTemplatesNames();
    if (templateNames.Init()) {
        if (m_pAnimName1stPersonAim.GetStringData()[0]) {
            templateNames.FindAnimVariationHandle(m_1stPersonAimId, m_pAnimName1stPersonAim.GetString());
        }
        if (m_pAnimName1stPersonRecoil.GetStringData()[0]) {
            templateNames.FindAnimVariationHandle(m_1stPersonRecoilId, m_pAnimName1stPersonRecoil.GetString());
        }
    }
}

// 0x00389a24: ZHM3ItemTemplateWeapon::CopyData (124 bytes)
void ZHM3ItemTemplateWeapon::CopyData(const ZGEOM *Source) {
    ZItemTemplateWeapon::CopyData(Source);
    if (IsGeomType<ZHM3ItemTemplateWeapon>(Source)) {
        const ZHM3ItemTemplateWeapon *pSource = static_cast<const ZHM3ItemTemplateWeapon *>(Source);
        m_eHM3ItemType = pSource->m_eHM3ItemType;
        m_eHM3RecoilRandom = pSource->m_eHM3RecoilRandom;
        m_fRecoilStrengthX = pSource->m_fRecoilStrengthX;
        m_fRecoilStrengthY = pSource->m_fRecoilStrengthY;
    }
}

// 0x00389aa0: ZHM3ItemTemplateWeapon::CanPackIntoSuitcase (52 bytes)
bool ZHM3ItemTemplateWeapon::CanPackIntoSuitcase() const {
    bool bCanPack = true;
    switch (m_eHM3ItemType) {
    case eHM3CustomSniper:
    case eHM3Sniper:
    case eHM3SniperRifle_Browning_01:
    case eHM3SniperRifle_Dragunov_01:
    case eHM3SniperRifle_SakoTRG_01:
        break;
    default:
        bCanPack = false;
    }
    return bCanPack;
}

// 0x00389ad4: ZHM3ItemTemplateWeapon::HasSniperMode (12 bytes)
bool ZHM3ItemTemplateWeapon::HasSniperMode() const {
    return m_eScope != eNoScope;
}

// 0x00389ae0: ZHM3ItemTemplateWeapon::SetPrecisionDegrees (8 bytes)
void ZHM3ItemTemplateWeapon::SetPrecisionDegrees(float fPrecision) {
    m_fPrecisionDeg = fPrecision;
}

// 0x00389ae8: ZHM3ItemTemplateWeapon::GetWeaponStrength (192 bytes)
float ZHM3ItemTemplateWeapon::GetWeaponStrength() {
    ZItemTemplateAmmo *pAmmo = GetAmmoTemplate(0);
    if (!pAmmo) {
        return 1.0f;
    }
    int32 lProjectilesPerShot = pAmmo->GetProjectilesPerShot();
    float fDamage = pAmmo->GetNearDamage();
    return ZMIN(fDamage * lProjectilesPerShot / GetTimeBetweenShots(), 10.0f);
}

// 0x00389ba8: ZHM3ItemWeapon::ZHM3ItemWeapon (160 bytes)
ZHM3ItemWeapon::ZHM3ItemWeapon(const char *pName, ZBaseGeom *pBaseGeom) : ZItemWeapon(pName, pBaseGeom) {
    m_MetaKeyEvents.m_lNrEntries = 0;
    memset(m_fRecoilValues, 0, sizeof(m_fRecoilValues));
    m_fRecoilMasterValue = 0.0f;
    V3 &vClipPos = m_vClipPosOld;
    float fRecoilMaster = m_fRecoilMasterValue;
    m_fRecoilDamping = 0.8f;
    m_bWantSoundEvent = true;
    m_pAnimReload = 0;
    m_fRecoilShotImpact = 0.1f;
    m_pAnimFire = 0;
    vClipPos[2] = fRecoilMaster;
    vClipPos[1] = fRecoilMaster;
    m_pAnimChamber = 0;
    vClipPos[0] = fRecoilMaster;
    m_bDualWeapon = false;
    m_rCurrentSound = 0;
    m_bSixShooter = false;
    m_pGround = 0;
}

// 0x00389ce8: ZHM3ItemWeapon::~ZHM3ItemWeapon (36 bytes)
ZHM3ItemWeapon::~ZHM3ItemWeapon() {}

// 0x00389d0c: ZHM3ItemWeapon::~ZHM3ItemWeapon (36 bytes)

// 0x00389d30: ZHM3ItemWeapon::~ZHM3ItemWeapon (52 bytes)

// 0x00389d64: ZHM3ItemWeapon::CopyData (116 bytes)
void ZHM3ItemWeapon::CopyData(const ZGEOM *Source) {
    ZItemWeapon::CopyData(Source);
    if (IsGeomType<ZHM3ItemWeapon>(Source)) {
        const ZHM3ItemWeapon *pSource = static_cast<const ZHM3ItemWeapon *>(Source);
        m_fRecoilDamping = pSource->m_fRecoilDamping;
        m_fRecoilShotImpact = pSource->m_fRecoilShotImpact;
        m_fRecoilMasterValue = pSource->m_fRecoilMasterValue;
    }
}

// 0x00389dd8: ZHM3ItemWeapon::ClassInit2 (148 bytes)
void ZHM3ItemWeapon::ClassInit2() {
    ZItemWeapon::ClassInit2();
    ZItemTemplate *pTemplate = GetItemTemplate();
    if (pTemplate) {
        if (IsGeomType<ZHM3ItemTemplateWeapon>(pTemplate)) {
            if (static_cast<ZHM3ItemTemplateWeapon *>(pTemplate)->GetSilencerType() == ZHM3ItemTemplateWeapon::eSilentWithNoEvent) {
                m_bWantSoundEvent = false;
            }
        }
    }
    m_bBeingReloaded = false;
}

// 0x00389e6c: ZHM3ItemWeapon::PostClassInit (256 bytes)
void ZHM3ItemWeapon::PostClassInit() {
    ZItemWeapon::PostClassInit();
    m_pGround = static_cast<ZLNKOBJ *>(FindGeom("Ground*", 0));
    if (m_pGround) {
        m_pAnimReload = m_pGround->GetAnimHeaderFromHandleName("/Movement/Reload");
        m_pAnimFire = m_pGround->GetAnimHeaderFromHandleName("/Movement/Fire");
        m_pAnimChamber = m_pGround->GetAnimHeaderFromHandleName("/Movement/swap");
        m_pAnimUse = m_pGround->GetAnimHeaderFromHandleName("/Movement/Use");
        EHM3ItemType itemType = ZHM3ItemTool::GetHM3Type(this);
        if (itemType >= eHM3Gun_SixShooter_01 && itemType <= eHM3Gun_Taurus_01) {
            m_bSixShooter = true;
            m_iClipBoneNr = m_pGround->GetBoneNrFromName("w_bone_bullet_01");
        } else {
            m_iClipBoneNr = m_pGround->GetBoneNrFromName("w_bone_clip");
            m_bSixShooter = false;
        }
    }
}

// 0x00389f6c: ZHM3ItemWeapon::PostClassInit2 (84 bytes)
void ZHM3ItemWeapon::PostClassInit2() {
    ZItemWeapon::PostClassInit2();
    if (!g_pEngineData->m_LoadingGame) {
        m_bVisibleToNPCs = true;
    }
    if (ZHM3ItemTool::GetHM3Type(this) == eHM3CustomHardballerPickup) {
        m_bVisibleToNPCs = false;
    }
}

// 0x00389fc0: ZHM3ItemWeapon::CreateFromTemplate (20 bytes)
void ZHM3ItemWeapon::CreateFromTemplate() {
    ZItemWeapon::CreateFromTemplate();
}

// 0x00389fd4: ZHM3ItemWeapon::ClassCommand (120 bytes)
int32 ZHM3ItemWeapon::ClassCommand(ZMSG Msg, void *pData) {
    if (Msg == ZFiberWire::m_msgActivatePianoWire) {
        if (m_pGround) {
            m_pGround->Hide(true);
        }
        return 0;
    }
    if (Msg == ZFiberWire::m_msgDeactivatePianoWire) {
        if (m_pGround) {
            m_pGround->Hide(false);
        }
        return 0;
    }
    return ZItemWeapon::ClassCommand(Msg, pData);
}

// 0x0038a04c: ZHM3ItemWeapon::GetHM3ItemType (124 bytes)
EHM3ItemType ZHM3ItemWeapon::GetHM3ItemType() const {
    ZItemTemplate *pTemplate = GetItemTemplate();
    if (IsGeomType<ZHM3ItemTemplateWeapon>(pTemplate)) {
        return static_cast<ZHM3ItemTemplateWeapon *>(pTemplate)->GetHM3ItemType();
    }
    return eHM3NoType;
}

// 0x0038a0c8: ZHM3ItemWeapon::ClassFrameUpdate (88 bytes)
void ZHM3ItemWeapon::ClassFrameUpdate() {
    ZItemWeapon::ClassFrameUpdate();
    if (m_bBeingReloaded) {
        if (m_iClipBoneNr) {
            UpdateMetaKeyEvents();
        } else {
            UpdateReloadShellAnim();
        }
    }
}

// 0x0038a120: ZHM3ItemWeapon::SetShellAnimFrameNr (116 bytes)
void ZHM3ItemWeapon::SetShellAnimFrameNr(float fFrameNr) {
    if (m_pAnimReload) {
        m_pBoneAnim = 0;
        m_pBoneAnim = m_pGround->ActivateAnimSegment(m_pAnimReload, ANIMCON_Priority2 | ANIMCON_NoBlend | ANIMCON_StopMatching, fFrameNr, -1.0f, 1.0f);
        UpdateReloadShellAnim();
    }
}

// 0x0038a194: ZHM3ItemWeapon::UpdateReloadShellAnim (36 bytes)
void ZHM3ItemWeapon::UpdateReloadShellAnim() {
    UpdateReloadShellAnimMetaKeys();
}

// 0x0038a1b8: ZHM3ItemWeapon::UpdateReloadShellAnimMetaKeys (276 bytes)
void ZHM3ItemWeapon::UpdateReloadShellAnimMetaKeys() {
    if (m_pBoneAnim) {
        int iFrame = static_cast<int>(m_pBoneAnim->frame);
        if (m_nCurFrame != iFrame) {
            m_nCurFrame = iFrame;
            uint32 i = 0;
            Animation::ZMetaKey *pMetaKeys = Animation::manager->GetMetaKeyData(m_pAnimReload->m_MetaDataOffset);
            uint32 lNrOfMetaKeys = Animation::manager->GetMetaKeyDataLength(m_pAnimReload->m_MetaDataOffset);
            for (; i < lNrOfMetaKeys; i++) {
                Animation::ZMetaKey *pMetaKey = &pMetaKeys[i];
                if (pMetaKey->lFrame == static_cast<uint32>(iFrame)) {
                    int iShellBone = m_pGround->GetBoneNrFromName("w_bone_shell");
                    if (!iShellBone) {
                        return;
                    }
                    switch (pMetaKey->lValue) {
                    case META_ShellHide:
                        m_pGround->HideBone(iShellBone, true);
                        break;
                    case META_ShellShow:
                        m_pGround->HideBone(iShellBone, false);
                        break;
                    }
                }
            }
        }
    }
}

// 0x0038a2cc: ZHM3ItemWeapon::InitializeMetaKeyEvents (392 bytes)
void ZHM3ItemWeapon::InitializeMetaKeyEvents(Animation::Header *pAnim) {
    if (!m_pGround || !pAnim) {
        return;
    }
    Animation::ZMetaKey *pMetaData = Animation::manager->GetMetaKeyData(pAnim->m_MetaDataOffset);
    uint32 length = Animation::manager->GetMetaKeyDataLength(pAnim->m_MetaDataOffset);
    for (uint32 i = 0; i < length; i++) {
        if (pMetaData[i].lValue >= META_ShellHide && pMetaData[i].lValue <= META_ShellEject) {
            if (m_MetaKeyEvents.Count() != 0 && m_MetaKeyEvents.Count() >= 5) {
                return;
            }
            m_MetaKeyEvents.Add(pMetaData[i].lValue, static_cast<float>(pMetaData[i].lFrame));
        }
    }
}

// 0x0038a454: ZHM3ItemWeapon::UpdateMetaKeyEvents (1444 bytes)
void ZHM3ItemWeapon::UpdateMetaKeyEvents() {
    while (m_MetaKeyEvents.Count() != 0
        && m_MetaKeyEvents.GetSortValue(m_MetaKeyEvents.Count() - 1) <= m_pBoneAnim->frame) {
        switch (m_MetaKeyEvents.Pop()) {
        case META_ShellHide: {
            m_pGround->HideBone(m_iClipBoneNr, true);
            if (m_bSixShooter) {
                char cBuff[40];
                memset(cBuff, 0, sizeof(cBuff));
                for (int32 i = 2; i < 7; i++) {
                    memset(cBuff, 0, sizeof(cBuff));
                    g_pSysInterface->BeforeFormat()->SPrintF(cBuff, "w_bone_bullet_0%1d", i);
                    int32 nBone = m_pGround->GetBoneNrFromName(cBuff);
                    m_pGround->HideBone(nBone, true);
                }
            }
            break;
        }
        case META_ShellShow: {
            m_pGround->HideBone(m_iClipBoneNr, false);
            if (m_bSixShooter) {
                char cBuff[40];
                memset(cBuff, 0, sizeof(cBuff));
                for (int32 i = 2; i < 7; i++) {
                    memset(cBuff, 0, sizeof(cBuff));
                    g_pSysInterface->BeforeFormat()->SPrintF(cBuff, "w_bone_bullet_0%1d", i);
                    int32 nBone = m_pGround->GetBoneNrFromName(cBuff);
                    m_pGround->HideBone(nBone, false);
                }
            }
            break;
        }
        case META_ShellEject: {
            if (GetReloadClipParticleControl()) {
                int32 nCount = m_bSixShooter ? 6 : 1;
                V3 vMainSpeed;
                for (int32 nCounter = 0; nCounter < nCount; nCounter++) {
                    char cBuff[40];
                    M33 m0;
                    M33 m1;
                    M33 mWeapon;
                    V3 vWeapon;
                    V3 p0;
                    V3 p1;
                    V3 v0;
                    int32 nBoneNr;
                    if (!m_bSixShooter) {
                        nBoneNr = m_iClipBoneNr;
                    } else if (nCounter == 0) {
                        nBoneNr = m_iClipBoneNr;
                    } else {
                        memset(cBuff, 0, sizeof(cBuff));
                        g_pSysInterface->BeforeFormat()->SPrintF(cBuff, "w_bone_bullet_0%1d", nCounter + 1);
                        nBoneNr = m_pGround->GetBoneNrFromName(cBuff);
                    }
                    m_pGround->GetBoneModifier()->GetIKBoneMatPos(m0, p0, nBoneNr, m_pGround, 0);
                    m_pGround->GetMatPos(m1, p1);
                    mmmul(m0, m1);
                    vmmul(p0, m1);
                    vadd(p0, p0, p1);
                    GetMainItemRootTM(mWeapon, vWeapon);
                    mmmul(m0, mWeapon);
                    vmmul(p0, mWeapon);
                    vadd(p0, p0, vWeapon);
                    v3copy(v0, m_vClipPosOld);
                    vmmul(v0, mWeapon);
                    vadd(v0, v0, vWeapon);
                    v3sub(v0, v0, p0);
                    vnorm(v0);
                    if (m_bSixShooter && nCounter == 0) {
                        v3copy(vMainSpeed, v0);
                    }
                    if (!m_bSixShooter || nCounter == 0) {
                        GetReloadClipParticleControl()->SpawnClipAtMatPosSpeed(m0, p0, v0, this, m_bSixShooter);
                    } else {
                        GetReloadClipParticleControl()->SpawnClipAtMatPosSpeed(m0, p0, vMainSpeed, this, m_bSixShooter);
                    }
                }
            }
            m_pGround->HideBone(m_iClipBoneNr, true);
            break;
        }
        }
    }
    if (m_MetaKeyEvents.Count() >= 2) {
        M33 m0;
        M33 m1;
        V3 p1;
        m_pGround->GetBoneModifier()->GetIKBoneMatPos(m0, m_vClipPosOld, m_iClipBoneNr, m_pGround, 0);
        m_pGround->GetMatPos(m1, p1);
        vmmul(m_vClipPosOld, m1);
        vadd(m_vClipPosOld, m_vClipPosOld, p1);
    }
}

// 0x0038a9f8: ZHM3ItemWeapon::IsUndetectable (88 bytes)
bool ZHM3ItemWeapon::IsUndetectable() {
    switch (GetHM3ItemType()) {
    case eHM3CC_FiberWire_01:
    case eHM3CC_Syringe_Anastetic_01:
    case eHM3CC_Syringe_HeartAttack_01:
    case eHM3CC_Syringe_Laxative_01:
    case eHM3CC_Syringe_Poison_01:
    case eHM3CC_Syringe_Antidote_01:
        return true;
    default:
        return false;
    }
}

// 0x0038aa50: ZHM3ItemWeapon::GetTarget (28 bytes)
bool ZHM3ItemWeapon::GetTarget(float *vTarget) const {
    return ZItemWeapon::GetTarget(vTarget);
}

// 0x0038aa6c: ZHM3ItemWeapon::Target (12 bytes)
V3 &ZHM3ItemWeapon::Target() {
    return m_vTarget;
}

// 0x0038aa78: ZHM3ItemWeapon::GetBloodyVersionOfWeapon (552 bytes)
ZHM3ItemWeapon *ZHM3ItemWeapon::GetBloodyVersionOfWeapon() {
    EHM3ItemType eChangeToType = ZHM3ItemTool::GetHM3Type(this);
    switch (eChangeToType) {
    case eHM3CC_BaseballBat_01:
        eChangeToType = eHM3CC_BaseballBat_Used_01;
        break;
    case eHM3CC_FireExtinguisher_01:
        eChangeToType = eHM3CC_FireExtinguisher_Used_01;
        break;
    case eHM3CC_PickAxe_01:
        eChangeToType = eHM3CC_PickAxe_Used_01;
        break;
    case eHM3CC_HedgeCutter_01:
        eChangeToType = eHM3CC_HedgeCutter_Used_01;
        break;
    case eHM3CCHammer:
        eChangeToType = eHM3CC_Hammer_Used_01;
        break;
    case eHM3CCShovel:
        eChangeToType = eHM3CC_Shovel_Used_01;
        break;
    case eHM3CCScrewdriver01:
        eChangeToType = eHM3CC_Screwdriver_Used_01;
        break;
    default:
        return 0;
    }
    ZGROUP *pWeapons = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "WeaponsGroup")));
    const char *sChangeToName = ZHM3ItemTool::GetHM3ItemName(eChangeToType);
    ZItemTemplate *pChangeToTemplate = 0;
    ZBaseGeom *pBaseGeom = pWeapons->m_pBaseGeom;
    while (pBaseGeom) {
        if (IsGeomType<ZItemTemplate>(pBaseGeom) && stristr(BaseGeomName(pBaseGeom), sChangeToName)) {
            pChangeToTemplate = static_cast<ZItemTemplate *>(pBaseGeom->m_pExtraGeom);
            break;
        }
        pWeapons->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom));
    }
    if (!pChangeToTemplate)
        return 0;
    if (pChangeToTemplate->m_pGroupFirst && pChangeToTemplate->FindGeom("Ground*", 0)) {
        return static_cast<ZHM3ItemWeapon *>(pChangeToTemplate->CreateItem(g_pEngineData->m_pRoot, 'ITEM', false, false));
    }
    return 0;
}

// 0x0038aca0: ZHM3ItemWeapon::EmptyFire (28 bytes)
void ZHM3ItemWeapon::EmptyFire() {
    PlaySound(ZItemTemplateWeapon::eDryFire, eAudioEvent_SHOT_SILENCED1);
}

// 0x0038acbc: ZHM3ItemWeapon::FireRound (336 bytes)
OBM_FN void ZHM3ItemWeapon::FireRound() {
    ZItemWeapon::FireRound();
    ZGEOM *pOwner = GetItemOwner();
    if (pOwner) {
        if (IsGeomType<ZHitman3>(pOwner)) {
            FireRecoil();
            static_cast<ZHitman3 *>(pOwner)->WeaponRoundFire(this);
        }
    }
    ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(GetItemTemplate());
    switch (pTemplate->GetSilencerType()) {
    case ZHM3ItemTemplateWeapon::eNotSilent:
        PlaySound(ZItemTemplateWeapon::eShot, eAudioEvent_SHOT);
        if ((rand() & 0xf) == 0) {
            PlaySound(ZHM3ItemTemplateWeapon::eShotClank, eAudioEvent_NONE);
        }
        break;
    case ZHM3ItemTemplateWeapon::eSilentLowVelocityAmmo:
        PlaySound(ZHM3ItemTemplateWeapon::eSilenced1, eAudioEvent_SHOT_LOWVELAMMO);
        break;
    case ZHM3ItemTemplateWeapon::eSilentUpTo20:
        PlaySound(ZHM3ItemTemplateWeapon::eSilenced1, eAudioEvent_SHOT_SILENCED1);
        break;
    case ZHM3ItemTemplateWeapon::eSilentOver20:
        PlaySound(ZHM3ItemTemplateWeapon::eSilenced2, eAudioEvent_SHOT_SILENCED2);
        break;
    case ZHM3ItemTemplateWeapon::eSilentWithNoEvent:
        PlaySound(ZHM3ItemTemplateWeapon::eSilenced1, eAudioEvent_NONE);
        break;
    }
}

// 0x0038ae0c: ZHM3ItemWeapon::ReloadStart (124 bytes)
void ZHM3ItemWeapon::ReloadStart() {
    ZItemWeapon::ReloadStart();
    if (m_iClipBoneNr && !GetHM3GameData()->GetHitman()->m_bOneHandReloading) {
        InitializeMetaKeyEvents(m_pAnimReload);
    }
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    PlayReloadSound(0.0f);
    m_bBeingReloaded = true;
}

// 0x0038ae88: ZHM3ItemWeapon::ReloadEnd (64 bytes)
void ZHM3ItemWeapon::ReloadEnd() {
    ZItemWeapon::ReloadEnd();
    m_MetaKeyEvents.m_lNrEntries = 0;
    DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    m_bBeingReloaded = false;
}

// 0x0038aec8: ZHM3ItemWeapon::OnActivateProjectile (8 bytes)
void ZHM3ItemWeapon::OnActivateProjectile(ZGEOM *pProjectile) {}

// 0x0038aed0: ZHM3ItemWeapon::GetAnimNameActorReload (64 bytes)
const char *ZHM3ItemWeapon::GetAnimNameActorReload(int nNum) const {
    return static_cast<ZHM3ItemTemplateWeapon *>(GetItemTemplate())->GetAnimNameActorReload(nNum);
}

// 0x0038af10: ZHM3ItemWeapon::GetAnimNameActorChamber (56 bytes)
const char *ZHM3ItemWeapon::GetAnimNameActorChamber() const {
    return static_cast<ZHM3ItemTemplateWeapon *>(GetItemTemplate())->GetAnimNameActorChamber();
}

// 0x0038af48: ZHM3ItemWeapon::AnimCallBackToId (108 bytes)
int ZHM3ItemWeapon::AnimCallBackToId(ActiveAnimCB cb) {
    if (cb == static_cast<ActiveAnimCB>(&ZHM3ItemWeapon::ReloadSoundCallback)) {
        return 2;
    }
    if (cb == static_cast<ActiveAnimCB>(&ZHM3ItemWeapon::FireAnimCallback)) {
        return 5;
    }
    return ZGEOM::AnimCallBackToId(cb);
}

// 0x0038afb4: ZHM3ItemWeapon::AnimCallBackFromId (104 bytes)
ZGEOM::ActiveAnimCB ZHM3ItemWeapon::AnimCallBackFromId(int id) {
    switch (id) {
    case 2:
        return static_cast<ActiveAnimCB>(&ZHM3ItemWeapon::ReloadSoundCallback);
    case 5:
        return static_cast<ActiveAnimCB>(&ZHM3ItemWeapon::FireAnimCallback);
    }
    return ZGEOM::AnimCallBackFromId(id);
}

// 0x0038b01c: ZHM3ItemWeapon::ReloadSoundCallback (124 bytes)
bool ZHM3ItemWeapon::ReloadSoundCallback(Animation::ActiveAnimation *pZBoneAnim, float fCallBackStartFrame, float fFrame, REF rGeomRef) {
    ZSoundObject *pSource = g_pEngineData->SRefToPtr(m_rCurrentSound);
    if (!pSource) {
        m_rCurrentSound = PlaySound(ZHM3ItemTemplateWeapon::eReload, eAudioEvent_WEAPON_RELOAD);
        pSource = g_pEngineData->SRefToPtr(m_rCurrentSound);
        if (!pSource)
            return true;
        pSource->ChangeCon(SOUNDCON_EventTriggered, 0);
        return true;
    }
    pSource->ChangeCon(SOUNDCON_EventTriggered, 0);
    return true;
}

// 0x0038b098: ZHM3ItemWeapon::ReloadStartActivateAnimation (216 bytes)
void ZHM3ItemWeapon::ReloadStartActivateAnimation() {
    if (m_pAnimReload) {
        if (!GetHM3GameData()->GetHitman()->m_bOneHandReloading) {
            if (m_iClipBoneNr) {
                m_pBoneAnim = m_pGround->ActivateAnim(m_pAnimReload, ANIMCON_StopMatching);
                m_pBoneAnim->AddMetaKeyCallBack(0x1f4, static_cast<ActiveAnimCB>(&ZHM3ItemWeapon::ReloadSoundCallback), 0, 0, GetRef());
            } else {
                m_pGround->HideBone(m_pGround->GetBoneNrFromName("w_bone_shell"), true);
                SetShellAnimFrameNr(0.0f);
                m_nCurFrame = -1;
            }
        }
    }
}

// 0x0038b170: ZHM3ItemWeapon::FireRoundActivateAnimation (424 bytes)
void ZHM3ItemWeapon::FireRoundActivateAnimation() {
    if (m_pAnimFire) {
        m_pBoneAnim = m_pGround->ActivateAnim(m_pAnimFire, ANIMCON_StopMatching | ANIMCON_NoBlend);
        int iShellBone = m_pGround->GetBoneNrFromName("w_bone_shell");
        if (iShellBone) {
            m_pGround->HideBone(iShellBone, false);
            int iEjectFrame = -1;
            Animation::ZMetaKey *pMetaKeys = Animation::manager->GetMetaKeyData(m_pAnimFire->m_MetaDataOffset);
            uint32 lNrOfMetaKeys = Animation::manager->GetMetaKeyDataLength(m_pAnimFire->m_MetaDataOffset);
            Animation::ZMetaKey *pMetaKey;
            for (uint32 i = 0; i < lNrOfMetaKeys; i++) {
                pMetaKey = &pMetaKeys[i];
                if (pMetaKey->lValue == META_ShellEject) {
                    iEjectFrame = pMetaKey->lFrame;
                    break;
                }
            }
            if (iEjectFrame != -1) {
                V3 &vClipPos = m_vClipPosOld;
                float fZero = 0.0f;
                vClipPos[2] = fZero;
                vClipPos[1] = fZero;
                vClipPos[0] = fZero;
                m_pBoneAnim->AddCallBack(static_cast<float>(iEjectFrame - 1), static_cast<ActiveAnimCB>(&ZHM3ItemWeapon::FireAnimCallback), iShellBone, 0, GetRef());
                m_pBoneAnim->AddCallBack(static_cast<float>(iEjectFrame), static_cast<ActiveAnimCB>(&ZHM3ItemWeapon::FireAnimCallback), iShellBone, 0, GetRef());
            }
        }
    }
}

// 0x0038b318: ZHM3ItemWeapon::FireAnimCallback (764 bytes)
bool ZHM3ItemWeapon::FireAnimCallback(Animation::ActiveAnimation *pZBoneAnim, float fCallBackStartFrame, float fFrame, REF rGeomRef) {
    if (!rGeomRef) {
        return true;
    }
    M33 m0;
    M33 m1;
    M33 mWeapon;
    V3 vWeapon;
    V3 p0;
    V3 p1;
    V3 v0;
    if (vIsZero(m_vClipPosOld)) {
        m_pGround->GetBoneModifier()->GetIKBoneMatPos(m0, p0, rGeomRef, m_pGround, 0);
        m_pGround->GetMatPos(m1, p1);
        mmmul(m0, m1);
        vmmul(p0, m1);
        vadd(p0, p0, p1);
        v3copy(m_vClipPosOld, p0);
        return true;
    }
    if (GetClipParticleControl()) {
        m_pGround->GetBoneModifier()->GetIKBoneMatPos(m0, p0, rGeomRef, m_pGround, 0);
        m_pGround->GetMatPos(m1, p1);
        mmmul(m0, m1);
        vmmul(p0, m1);
        vadd(p0, p0, p1);
        GetMainItemRootTM(mWeapon, vWeapon);
        mmmul(m0, mWeapon);
        vmmul(p0, mWeapon);
        vadd(p0, p0, vWeapon);
        v3copy(v0, m_vClipPosOld);
        vmmul(v0, mWeapon);
        vadd(v0, v0, vWeapon);
        v3sub(v0, v0, p0);
        vnorm(v0);
        GetClipParticleControl()->SpawnClipAtMatPosSpeed(m0, p0, v0, this, false);
    }
    m_pGround->HideBone(rGeomRef, true);
    return true;
}

// 0x0038b614: ZHM3ItemWeapon::ChamberActivateAnimation (56 bytes)
void ZHM3ItemWeapon::ChamberActivateAnimation() {
    if (m_pAnimChamber) {
        m_pGround->ActivateAnim(m_pAnimChamber, ANIMCON_StopMatching);
    }
}

// 0x0038b64c: ZHM3ItemWeapon::UseItemActivateAnimation (64 bytes)
void ZHM3ItemWeapon::UseItemActivateAnimation() {
    if (m_pGround && m_pAnimUse) {
        m_pGround->ActivateAnim(m_pAnimUse, ANIMCON_StopMatching);
    }
}

// 0x0038b68c: ZHM3ItemWeapon::UpdateRecoil (80 bytes)
void ZHM3ItemWeapon::UpdateRecoil() {
    float lastValue = m_fRecoilValues[4];
    m_fRecoilMasterValue *= m_fRecoilDamping;
    for (int i = 0; i < 4; i++) {
        m_fRecoilValues[i] = m_fRecoilValues[i + 1];
    }
    lastValue *= 0.5f;
    m_fRecoilValues[4] = lastValue;
}

// 0x0038b6dc: ZHM3ItemWeapon::FireRecoil (40 bytes)
void ZHM3ItemWeapon::FireRecoil() {
    float fRecoil = ZMIN(m_fRecoilMasterValue + m_fRecoilShotImpact, 1.0f);
    m_fRecoilMasterValue = fRecoil;
    m_fRecoilValues[4] = fRecoil;
}

// 0x0038b704: ZHM3ItemWeapon::GetRecoil (392 bytes)
void ZHM3ItemWeapon::GetRecoil(float *v0) {
    float fZero = 0.0f;
    v0[1] = fZero;
    v0[0] = fZero;
    if (m_fRecoilValues[4] < 0.0001220703125f) {
        return;
    }
    float fRecoilX = GetHM3WeaponTemplate()->GetRecoilStrengthX();
    float fRecoilY = GetHM3WeaponTemplate()->GetRecoilStrengthY();
    float fRecoilScale = m_fRecoilValues[4];
    v0[0] = fRecoilScale * fRecoilX;
    v0[1] = fRecoilScale * fRecoilY;
    ZHM3ItemTemplateWeapon::EHM3RecoilRandom eRandom = GetHM3WeaponTemplate()->GetRecoilRandom();
    if (eRandom == ZHM3ItemTemplateWeapon::eXRandom || eRandom == ZHM3ItemTemplateWeapon::eXYRandom) {
        v0[0] = (g_pSysInterface->FRand(0, 0) - 0.5f) * 2.0f * ZAbs(v0[0]);
    }
    if (eRandom == ZHM3ItemTemplateWeapon::eYRandom || eRandom == ZHM3ItemTemplateWeapon::eXYRandom) {
        v0[1] = v0[1] * ((g_pSysInterface->FRand(0, 0) - 0.5f) * 2.0f * ZAbs(v0[1]));
    }
}

// 0x0038b88c: ZHM3ItemWeapon::PlayReloadSound (156 bytes)
void ZHM3ItemWeapon::PlayReloadSound(float fStartOffset) {
    if (m_rCurrentSound) {
        ZSoundObject *pOldSound = g_pEngineData->SRefToPtr(m_rCurrentSound);
        if (pOldSound) {
            delete pOldSound;
        }
        m_rCurrentSound = 0;
    }
    SREF rSound = PlaySound(ZHM3ItemTemplateWeapon::eReload, eAudioEvent_WEAPON_RELOAD);
    ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSound);
    if (pSound) {
        pSound->m_fStartOffset = fStartOffset;
    }
    m_rCurrentSound = rSound;
}

// 0x0038b928: ZHM3ItemWeapon::PlaySound (500 bytes)
SREF ZHM3ItemWeapon::PlaySound(uint32 Entry, int32 Event) {
    if (!g_pSysInterface->m_pSoundDll) {
        return 0;
    }
    Event = m_bWantSoundEvent ? Event : 0;
    ZItemTemplateWeapon *pTemplate = static_cast<ZItemTemplateWeapon *>(GetItemTemplate());
    uint32 lSound = pTemplate->GetSoundDef().GetSoundFromEnumIndex(Entry);
    ZGEOM *pOwner = GetItemOwner();
    ZGROUP *pDest;
    if (pOwner) {
        pDest = GetItemOwner()->Parent();
    } else {
        pDest = this;
    }
    M33 m0;
    V3 p0;
    GetMainItemRootTM(m0, p0);
    pDest->GetLocalMatPos(m0, p0);
    SREF rSound;
    if (pOwner && IsGeomType<ZPlayer>(pOwner)) {
        V3 vOrient;
        zmath::vset(vOrient, 0.0f, 0.0f, 1.0f);
        rSound = pDest->AddSound3d(vOrient, p0, lSound, Event, GetItemOwner()->GetRef(), 0);
        ZSoundObject *pSnd = g_pEngineData->SRefToPtr(rSound);
        if (pSnd) {
            V3 vPos;
            zmath::vset(vPos, 0.0f, 0.0f, 0.0f);
            v3copy(pSnd->m_vLocalPos, vPos);
            pSnd->ChangeCon(SOUNDCON_ListenerRelative, 0);
        }
    } else {
        rSound = pDest->AddSound3d(m0, p0, lSound, Event, GetItemOwner()->GetRef(), 0);
    }
    return rSound;
}

// 0x0038bb1c: ZHM3ItemWeapon::WantViewPrimHide (124 bytes)
bool ZHM3ItemWeapon::WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const {
    bool bHide = false;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (!pHitman)
        return bHide;
    if (pHitman->IsInScopeMode() && !pHitman->m_bFakeScopeMode) {
        if (pHitman->GetRHandItem() == this)
            return true;
    }
    return bHide;
}

// 0x0038bb98: ZHM3ItemWeapon::LoadObject (124 bytes)
void ZHM3ItemWeapon::LoadObject(IInputSerializerStream &stream) {
    ZGEOM::LoadObject(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        int iBoneAnimId;
        stream.Exchange("m_pBoneAnimId", iBoneAnimId);
        if (m_pGround) {
            m_pBoneAnim = m_pGround->GetActiveAnimation(iBoneAnimId);
        }
    }
}

// 0x0038bc14: ZHM3ItemWeapon::SaveObject (140 bytes)
void ZHM3ItemWeapon::SaveObject(IOutputSerializerStream &stream) {
    ZGEOM::SaveObject(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        int iBoneAnimId = m_pBoneAnim ? m_pBoneAnim->sequenceId : -1;
        stream.Exchange(stream.GetToken("m_pBoneAnimId"), iBoneAnimId);
    }
}

// 0x0038bca0: ZHM3ItemWeaponCustomTemplate::ZHM3ItemWeaponCustomTemplate (116 bytes)
ZHM3ItemWeaponCustomTemplate::ZHM3ItemWeaponCustomTemplate(const char *pName, ZBaseGeom *pBaseGeom) : ZHM3ItemTemplateWeapon(pName, pBaseGeom) {
    m_CustomHBAnimHandle.iIndex = -1;
    ApplyDefaultValues();
    m_pUpgrades = new REFTAB(4, 0);
    m_pLargeClipParticleControl = 0;
    m_pShellParticleControl = 0;
}

// 0x0038bd14: ZHM3ItemWeaponCustomTemplate::CopyData (128 bytes)
void ZHM3ItemWeaponCustomTemplate::CopyData(const ZGEOM *Source) {
    ZHM3ItemTemplateWeapon::CopyData(Source);
    if (IsGeomType<ZHM3ItemWeaponCustomTemplate>(Source)) {
        const ZHM3ItemWeaponCustomTemplate *pSource = static_cast<const ZHM3ItemWeaponCustomTemplate *>(Source);
        memcpy(&m_CustomData, &pSource->m_CustomData, sizeof(SCustomWeaponData));
    }
}

// 0x0038bd94: ZHM3ItemWeaponCustomTemplate::ClassInit (108 bytes)
void ZHM3ItemWeaponCustomTemplate::ClassInit() {
    ZHM3ItemTemplateWeapon::ClassInit();
    SetupDefaultValues();
    if (GetHM3ItemType() == eHM3CustomHardballer) {
        ZAnimTemplatesNames templateNames = ZAnimTemplatesNames();
        if (templateNames.Init()) {
            templateNames.FindAnimVariationHandle(m_CustomHBAnimHandle, "/FirstPerson/UB_1P_Recoil_CusHardB_Auto");
        }
    }
}

// 0x0038be00: ZHM3ItemWeaponCustomTemplate::GetClipParticleControl (356 bytes)
ZHM3ClipParticleControl *ZHM3ItemWeaponCustomTemplate::GetClipParticleControl(bool bReload) const {
    if (GetHM3ItemType() == eHM3CustomSG && IsUpgradeInList(UT_Magazine)) {
        if (bReload && m_pLargeClipParticleControl) {
            return m_pLargeClipParticleControl;
        }
        return m_pClipParticleControl;
    }
    if (GetHM3ItemType() == eHM3CustomSniper && IsUpgradeInList(UT_DoubleCapMag)) {
        if (m_pLargeClipParticleControl) {
            return m_pLargeClipParticleControl;
        }
        return m_pClipParticleControl;
    }
    if (GetHM3ItemType() == eHM3CustomSniper && IsUpgradeInList(UT_BoltAction)) {
        if (m_pShellParticleControl) {
            return m_pShellParticleControl;
        }
        return m_pClipParticleControl;
    }
    if (GetHM3ItemType() == eHM3CustomSMG && IsUpgradeInList(UT_ReloadBoost)) {
        if (m_pLargeClipParticleControl) {
            return m_pLargeClipParticleControl;
        }
        return m_pClipParticleControl;
    }
    if (GetHM3ItemType() == eHM3CustomMG && IsUpgradeInList(UT_ReloadBoost)) {
        if (m_pLargeClipParticleControl) {
            return m_pLargeClipParticleControl;
        }
        return m_pClipParticleControl;
    }
    if (GetHM3ItemType() == eHM3CustomMG && IsUpgradeInList(UT_BeltFeeding)) {
        if (m_pShellParticleControl) {
            return m_pShellParticleControl;
        }
        return m_pClipParticleControl;
    }
    return m_pClipParticleControl;
}

// 0x0038bf64: ZHM3ItemWeaponCustomTemplate::SetupDefaultValues (192 bytes)
void ZHM3ItemWeaponCustomTemplate::SetupDefaultValues() {
    m_DefaultValues.m_WeaponOperations = m_WeaponOperations;
    m_DefaultValues.m_fMuzzleVelocity = m_fMuzzleVelocity;
    m_DefaultValues.m_fPrecisionDeg = m_fPrecisionDeg;
    m_DefaultValues.m_fNearRange = m_fNearRange;
    m_DefaultValues.m_fFarRange = m_fFarRange;
    m_DefaultValues.m_fDamageMultiplier = m_fDamageMultiplier;
    m_DefaultValues.m_fImpact = m_fImpact;
    m_DefaultValues.m_fTimeBetweenShot = m_fTimeBetweenShot;
    m_DefaultValues.m_bCanFireProjectiles = m_bCanFireProjectiles;
    m_DefaultValues.m_bCanHaveMagazines = m_bCanHaveMagazines;
    m_DefaultValues.m_bSniperMode = m_bSniperMode;
    m_DefaultValues.m_eHM3RecoilRandom = m_eHM3RecoilRandom;
    m_DefaultValues.m_fRecoilStrengthX = m_fRecoilStrengthX;
    m_DefaultValues.m_fRecoilStrengthY = m_fRecoilStrengthY;
    m_DefaultValues.m_eScope = m_eScope;
    m_DefaultValues.m_eSilencerType = m_eSilencerType;
    if (GetHM3ItemType() == eHM3CustomSniper) {
        m_bSniperMode = true;
    }
}

// 0x0038c024: ZHM3ItemWeaponCustomTemplate::ApplyDefaultValues (296 bytes)
void ZHM3ItemWeaponCustomTemplate::ApplyDefaultValues() {
    m_CustomData.m_eSilencerType = eNotSilent;
    m_CustomData.m_eScopeType = eNoScope;
    m_CustomData.m_eWeaponOperation = WO_SEMIAUTO;
    m_CustomData.m_eAmmoType = eNormalAmmo;
    m_CustomData.m_bNightVision = false;
    m_CustomData.m_bLaserIndicator = false;
    m_CustomData.m_bRedDot = false;
    m_CustomData.m_bDoubleCapacityAmmo = false;
    m_CustomData.m_bHasMagazine = true;
    m_CustomData.m_bBiPod = false;
    m_CustomData.m_bLightWeightFrame = false;
    m_CustomData.m_bBarrelExtension = false;
    m_CustomData.m_bReloadBoost = false;
    m_CustomData.m_bTrippleAmmo = false;
    m_WeaponOperations = m_DefaultValues.m_WeaponOperations;
    m_fMuzzleVelocity = m_DefaultValues.m_fMuzzleVelocity;
    m_fPrecisionDeg = m_DefaultValues.m_fPrecisionDeg;
    m_fNearRange = m_DefaultValues.m_fNearRange;
    m_fFarRange = m_DefaultValues.m_fFarRange;
    m_fDamageMultiplier = m_DefaultValues.m_fDamageMultiplier;
    m_fImpact = m_DefaultValues.m_fImpact;
    m_fTimeBetweenShot = m_DefaultValues.m_fTimeBetweenShot;
    m_bCanFireProjectiles = m_DefaultValues.m_bCanFireProjectiles;
    m_bCanHaveMagazines = m_DefaultValues.m_bCanHaveMagazines;
    m_bSniperMode = m_DefaultValues.m_bSniperMode;
    m_eHM3RecoilRandom = m_DefaultValues.m_eHM3RecoilRandom;
    m_fRecoilStrengthX = m_DefaultValues.m_fRecoilStrengthX;
    m_fRecoilStrengthY = m_DefaultValues.m_fRecoilStrengthY;
    m_eScope = m_DefaultValues.m_eScope;
    m_eSilencerType = m_DefaultValues.m_eSilencerType;
    if (GetHM3ItemType() == eHM3CustomSniper) {
        m_CustomData.m_eScopeType = eLargeScope;
    }
}

// 0x0038c14c: ZHM3ItemWeaponCustomTemplate::AddUpgrade (92 bytes)
void ZHM3ItemWeaponCustomTemplate::AddUpgrade(EUpgradeType eUpgradeType) {
    if (!m_pUpgrades->Exists(eUpgradeType)) {
        m_pUpgrades->Add(eUpgradeType);
    }
}

// 0x0038c1a8: ZHM3ItemWeaponCustomTemplate::ClearUpgrades (152 bytes)
void ZHM3ItemWeaponCustomTemplate::ClearUpgrades() {
    m_pUpgrades->Clear();
    ApplyDefaultValues();
    ZItemTemplateAmmo *pAmmoTemplate = GetAmmoTemplate(0);
    if (pAmmoTemplate && IsGeomType<ZHM3ItemTemplateAmmoCustom>(pAmmoTemplate)) {
        static_cast<ZHM3ItemTemplateAmmoCustom *>(pAmmoTemplate)->ApplyDefaultValues();
    }
}

// 0x0038c240: ZHM3ItemWeaponCustomTemplate::ApplyUpgrades (172 bytes)
void ZHM3ItemWeaponCustomTemplate::ApplyUpgrades(ZHM3ItemWeaponCustom *pWeapon, bool bIncludeEffect) {
    if (GetHM3GameData()->GetWeaponUpgradeControl()) {
        EWeaponTypes eWeaponType = GetHM3GameData()->GetWeaponUpgradeControl()->GetWeaponType(Name());
        GetHM3GameData()->GetWeaponUpgradeControl()->ApplyUpgrades(eWeaponType, pWeapon, m_pUpgrades, bIncludeEffect);
    }
}

// 0x0038c2ec: ZHM3ItemWeaponCustomTemplate::IsUpgradeInList (116 bytes)
bool ZHM3ItemWeaponCustomTemplate::IsUpgradeInList(EUpgradeType eUpgradeType) const {
    if (m_pUpgrades) {
        RefRun run;
        m_pUpgrades->RunInitNxtRef(&run);
        REF rUpgrade = m_pUpgrades->RunNxtRef(&run);
        while (run._RunPtr) {
            if (rUpgrade == eUpgradeType) {
                return true;
            }
            rUpgrade = m_pUpgrades->RunNxtRef(&run);
        }
    }
    return false;
}

// 0x0038c360: ZHM3ItemWeaponCustomTemplate::GetAnimNameActorReload (332 bytes)
const char *ZHM3ItemWeaponCustomTemplate::GetAnimNameActorReload(int nNum) const {
    switch (GetHM3ItemType()) {
    case eHM3CustomHardballer:
        if (IsUpgradeInList(UT_DoubleCapMag)) {
            return "/Reload/Custom_Pistol_LargeClip";
        }
        break;
    case eHM3CustomSniper:
        if (IsUpgradeInList(UT_BoltAction)) {
            return "/Reload/Custom_SniperRifle_Bolt";
        }
        return "/Reload/Custom_SniperRifle";
    case eHM3CustomSMG:
        if (IsUpgradeInList(UT_ReloadBoost)) {
            if ((nNum & 1) == 1) {
                return "/Reload/Custom_SMG_Doubleclip";
            }
            return "/Reload/Custom_SMG";
        }
        break;
    case eHM3CustomMG:
        if (IsUpgradeInList(UT_BeltFeeding)) {
            return "/Reload/Custom_AssultRifle_100_Shot";
        }
        if (IsUpgradeInList(UT_ReloadBoost)) {
            if ((nNum & 1) == 1) {
                return "/Reload/Custom_AssaultRifle_Doubleclip";
            }
            return "/Reload/Custom_AssaultRifle";
        }
        break;
    case eHM3CustomSG:
        if (IsUpgradeInList(UT_Magazine)) {
            return "/Reload/Custom_Shotgun_Clip";
        }
        break;
    }
    return m_pAnimNameActorReload.GetString();
}

// 0x0038c4ac: ZHM3ItemWeaponCustomTemplate::GetTimeBetweenShots (20 bytes)
float ZHM3ItemWeaponCustomTemplate::GetTimeBetweenShots() const {
    return ZItemTemplateWeapon::GetTimeBetweenShots();
}

// 0x0038c4c0: ZHM3ItemWeaponCustomTemplate::GetMuzzleVelocity (20 bytes)
float ZHM3ItemWeaponCustomTemplate::GetMuzzleVelocity() const {
    return ZItemTemplateWeapon::GetMuzzleVelocity();
}

// 0x0038c4d4: ZHM3ItemWeaponCustomTemplate::GetNearRange (20 bytes)
float ZHM3ItemWeaponCustomTemplate::GetNearRange() const {
    return ZItemTemplateWeapon::GetNearRange();
}

// 0x0038c4e8: ZHM3ItemWeaponCustomTemplate::GetFarRange (20 bytes)
float ZHM3ItemWeaponCustomTemplate::GetFarRange() const {
    return ZItemTemplateWeapon::GetFarRange();
}

// 0x0038c4fc: ZHM3ItemWeaponCustomTemplate::GetPrecisionDegrees (20 bytes)
float ZHM3ItemWeaponCustomTemplate::GetPrecisionDegrees() const {
    return ZItemTemplateWeapon::GetPrecisionDegrees();
}

// 0x0038c510: ZHM3ItemWeaponCustomTemplate::GetDefaultProjectilesPerMagazine (52 bytes)
int32 ZHM3ItemWeaponCustomTemplate::GetDefaultProjectilesPerMagazine() const {
    if (m_CustomData.m_bHasMagazine) {
        return ZHM3ItemTemplateWeapon::GetDefaultProjectilesPerMagazine();
    }
    return 1;
}

// 0x0038c544: ZHM3ItemWeaponCustomTemplate::SetWeaponOperation (8 bytes)
void ZHM3ItemWeaponCustomTemplate::SetWeaponOperation(WEAPONOPERATION eOperation) {
    m_CustomData.m_eWeaponOperation = eOperation;
}

// 0x0038c54c: ZHM3ItemWeaponCustomTemplate::SetMuzzleVelocity (8 bytes)
void ZHM3ItemWeaponCustomTemplate::SetMuzzleVelocity(float fVelocity) {
    m_fMuzzleVelocity = fVelocity;
}

// 0x0038c554: ZHM3ItemWeaponCustomTemplate::SetNearRange (24 bytes)
void ZHM3ItemWeaponCustomTemplate::SetNearRange(float fRange) {
    m_fNearRange = fRange * 100.0f;
}

// 0x0038c56c: ZHM3ItemWeaponCustomTemplate::SetFarRange (24 bytes)
void ZHM3ItemWeaponCustomTemplate::SetFarRange(float fRange) {
    m_fFarRange = fRange * 100.0f;
}

// 0x0038c584: ZHM3ItemWeaponCustomTemplate::SetImpact (8 bytes)
void ZHM3ItemWeaponCustomTemplate::SetImpact(float fImpact) {
    m_fImpact = fImpact;
}

// 0x0038c58c: ZHM3ItemWeaponCustomTemplate::GetImpact (8 bytes)
float ZHM3ItemWeaponCustomTemplate::GetImpact() {
    return m_fImpact;
}

// 0x0038c594: ZHM3ItemWeaponCustomTemplate::SetTimeBetweenShots (8 bytes)
void ZHM3ItemWeaponCustomTemplate::SetTimeBetweenShots(float fTime) {
    m_fTimeBetweenShot = fTime;
}

// 0x0038c59c: ZHM3ItemWeaponCustomTemplate::HasSniperMode (48 bytes)
bool ZHM3ItemWeaponCustomTemplate::HasSniperMode() const {
    return m_CustomData.m_eScopeType != ZHM3ItemWeaponCustomTemplate::eNoScope || m_CustomData.m_bRedDot;
}

// 0x0038c5cc: ZHM3ItemWeaponCustomTemplate::LoadObject (484 bytes)
void ZHM3ItemWeaponCustomTemplate::LoadObject(IInputSerializerStream &stream) {
    ZGEOM::LoadObject(stream);
    if (stream.IsSavedGame()) {
        stream.ExchangeRaw("m_CustomData", &m_CustomData, sizeof(m_CustomData));
        stream.ExchangeRaw("m_DefaultValues", &m_DefaultValues, sizeof(m_DefaultValues));
        uint32 WOP = 0;
        stream.Exchange("m_WeaponOperations", WOP);
        m_WeaponOperations = WOP;
        stream.Exchange("m_eWeaponType", WOP);
        m_eWeaponType = static_cast<WEAPONTYPE>(WOP);
        stream.Exchange("m_fTimeBetweenShot", m_fTimeBetweenShot);
        stream.Exchange("m_fImpact", m_fImpact);
        stream.Exchange("m_fFarRange", m_fFarRange);
        stream.Exchange("m_fNearRange", m_fNearRange);
        stream.Exchange("m_fMuzzleVelocity", m_fMuzzleVelocity);
        stream.Exchange("m_fPrecisionDeg", m_fPrecisionDeg);
        stream.Exchange("m_fDamageMultiplier", m_fDamageMultiplier);
        stream.Exchange("m_bCanFireProjectiles", m_bCanFireProjectiles);
        stream.Exchange("m_bCanHaveMagazines", m_bCanHaveMagazines);
        stream.Exchange("m_bSniperMode", m_bSniperMode);
        stream.Exchange("m_fCartridgeSpeed", m_fCartridgeSpeed);
    }
}

// 0x0038c7b0: ZHM3ItemWeaponCustomTemplate::SaveObject (840 bytes)
void ZHM3ItemWeaponCustomTemplate::SaveObject(IOutputSerializerStream &stream) {
    ZGEOM::SaveObject(stream);
    if (stream.IsSavedGame()) {
        SCustomWeaponData &lCustomData = m_CustomData;
        stream.ExchangeRaw(stream.GetToken("m_CustomData"), &lCustomData, sizeof(lCustomData));
        SDefaultValues &lDefaultValues = m_DefaultValues;
        stream.ExchangeRaw(stream.GetToken("m_DefaultValues"), &lDefaultValues, sizeof(lDefaultValues));
        uint32 WOP = m_WeaponOperations.GetBitfield();
        stream.Exchange(stream.GetToken("m_WeaponOperations"), WOP);
        WOP = m_eWeaponType;
        stream.Exchange(stream.GetToken("m_eWeaponType"), WOP);
        float &lTimeBetweenShot = m_fTimeBetweenShot;
        stream.Exchange(stream.GetToken("m_fTimeBetweenShot"), lTimeBetweenShot);
        float &lImpact = m_fImpact;
        stream.Exchange(stream.GetToken("m_fImpact"), lImpact);
        float &lFarRange = m_fFarRange;
        stream.Exchange(stream.GetToken("m_fFarRange"), lFarRange);
        float &lNearRange = m_fNearRange;
        stream.Exchange(stream.GetToken("m_fNearRange"), lNearRange);
        float &lMuzzleVelocity = m_fMuzzleVelocity;
        stream.Exchange(stream.GetToken("m_fMuzzleVelocity"), lMuzzleVelocity);
        float &lPrecisionDeg = m_fPrecisionDeg;
        stream.Exchange(stream.GetToken("m_fPrecisionDeg"), lPrecisionDeg);
        float &lDamageMultiplier = m_fDamageMultiplier;
        stream.Exchange(stream.GetToken("m_fDamageMultiplier"), lDamageMultiplier);
        bool &lCanFireProjectiles = m_bCanFireProjectiles;
        stream.Exchange(stream.GetToken("m_bCanFireProjectiles"), lCanFireProjectiles);
        bool &lCanHaveMagazines = m_bCanHaveMagazines;
        stream.Exchange(stream.GetToken("m_bCanHaveMagazines"), lCanHaveMagazines);
        bool &lSniperMode = m_bSniperMode;
        stream.Exchange(stream.GetToken("m_bSniperMode"), lSniperMode);
        float &lCartridgeSpeed = m_fCartridgeSpeed;
        stream.Exchange(stream.GetToken("m_fCartridgeSpeed"), lCartridgeSpeed);
    }
}

// 0x0038caf8: ZHM3ItemWeaponCustomTemplate::Get1stPersonAimId (8 bytes)
ZAnimVariationHandle ZHM3ItemWeaponCustomTemplate::Get1stPersonAimId() {
    return m_1stPersonAimId;
}

// 0x0038cb00: ZHM3ItemWeaponCustomTemplate::Get1stPersonRecoilId (104 bytes)
ZAnimVariationHandle ZHM3ItemWeaponCustomTemplate::Get1stPersonRecoilId() {
    if (GetHM3ItemType() == eHM3CustomHardballer && IsUpgradeInList(UT_FullAuto) && m_CustomHBAnimHandle.iIndex >= 0) {
        return m_CustomHBAnimHandle;
    }
    return m_1stPersonRecoilId;
}

// 0x0038cb68: ZHM3ItemWeaponCustom::ZHM3ItemWeaponCustom (56 bytes)
ZHM3ItemWeaponCustom::ZHM3ItemWeaponCustom(const char *pName, ZBaseGeom *pBaseGeom) : ZHM3ItemWeapon(pName, pBaseGeom) {
    m_VisibleBones.m_lNrEntries = 0;
    m_nNumOfReloads = 0;
}

// 0x0038cba0: ZHM3ItemWeaponCustom::CopyData (52 bytes)
void ZHM3ItemWeaponCustom::CopyData(const ZGEOM *Source) {
    ZHM3ItemWeapon::CopyData(Source);
    bool bSourceIsCustomWeapon = IsGeomType<ZHM3ItemWeaponCustom>(Source);
}

// 0x0038cbd4: ZHM3ItemWeaponCustom::ClassInit2 (188 bytes)
void ZHM3ItemWeaponCustom::ClassInit2() {
    ZHM3ItemWeapon::ClassInit2();
    GetAnims();
    m_eWeaponOperation = static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->m_CustomData.m_eWeaponOperation;
    m_VisibleBones.m_lNrEntries = 0;
    if (GetHM3GameData()->GetWeaponUpgradeControl()) {
        EWeaponTypes eWeaponType = GetHM3GameData()->GetWeaponUpgradeControl()->GetWeaponType(GetItemTemplate()->Name());
        GetHM3GameData()->GetWeaponUpgradeControl()->ApplyDefaultUpgrades(eWeaponType, this);
    }
    UpdateWeaponPartDrawStatus();
}

// 0x0038cc90: ZHM3ItemWeaponCustom::PostClassInit (60 bytes)
void ZHM3ItemWeaponCustom::PostClassInit() {
    ZHM3ItemWeapon::PostClassInit();
    m_eWeaponOperation = static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->m_CustomData.m_eWeaponOperation;
}

// 0x0038cccc: ZHM3ItemWeaponCustom::PostClassInit2 (20 bytes)
void ZHM3ItemWeaponCustom::PostClassInit2() {
    ZHM3ItemWeapon::PostClassInit2();
}

// 0x0038cce0: ZHM3ItemWeaponCustom::CreateFromTemplate (20 bytes)
void ZHM3ItemWeaponCustom::CreateFromTemplate() {
    ZHM3ItemWeapon::CreateFromTemplate();
}

// 0x0038ccf4: ZHM3ItemWeaponCustom::UpdateWeaponPartDrawStatus (192 bytes)
void ZHM3ItemWeaponCustom::UpdateWeaponPartDrawStatus() {
    if (m_pGround) {
        const SBoneDefinition *pBones = m_pGround->GetBoneDefinitions();
        uint32 lNumBones = m_pGround->NumActiveBones();
        for (uint32 i = 1; i < lNumBones; i++) {
            const SBoneDefinition *pBone = &pBones[i];
            if (IsIdInVisibleBoneList(pBone->Id)) {
                HideBone(pBone->Id, false);
            } else {
                HideBone(pBone->Id, true);
            }
        }
    }
}

// 0x0038cdb4: ZHM3ItemWeaponCustom::HideBone (228 bytes)
void ZHM3ItemWeaponCustom::HideBone(uint32 iBoneId, bool bHide) {
    uint8 lBoneNr = m_pGround->GetBoneNrFromId(iBoneId);
    m_pGround->HideBone(lBoneNr, bHide);
    if (ZHM3ItemTool::GetHM3Type(this) == eHM3CustomHardballerPickup) {
        ZLNKOBJ *pGround = static_cast<ZLNKOBJ *>(FindGeom("Ground02", 0));
        if (!pGround || pGround == m_pGround) {
            pGround = static_cast<ZLNKOBJ *>(FindGeom("Ground01", 0));
        }
        if (pGround) {
            pGround->HideBone(lBoneNr, bHide);
        }
    }
}

// 0x0038ce98: ZHM3ItemWeaponCustom::AddUpgrade (52 bytes)
void ZHM3ItemWeaponCustom::AddUpgrade(EUpgradeType eUpgradeType) {
    static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->AddUpgrade(eUpgradeType);
}

// 0x0038cecc: ZHM3ItemWeaponCustom::ClearUpgrades (256 bytes)
void ZHM3ItemWeaponCustom::ClearUpgrades() {
    m_VisibleBones.m_lNrEntries = 0;
    if (GetHM3GameData()->GetWeaponUpgradeControl()) {
        EWeaponTypes eWeaponType = GetHM3GameData()->GetWeaponUpgradeControl()->GetWeaponType(GetItemTemplate()->Name());
        GetHM3GameData()->GetWeaponUpgradeControl()->ApplyDefaultUpgrades(eWeaponType, this);
    }
    static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->ClearUpgrades();
    SetWeaponOperation(static_cast<ZItemTemplateWeapon *>(GetItemTemplate())->SelectNextWeaponOperation(WO_MANUAL));
    SetProjectilesInMagazine(GetProjectilesPerMagazine());
    UpdateWeaponPartDrawStatus();
}

// 0x0038cfcc: ZHM3ItemWeaponCustom::ApplyUpgrades (184 bytes)
void ZHM3ItemWeaponCustom::ApplyUpgrades(bool bOnlyTemplate) {
    m_VisibleBones.m_lNrEntries = 0;
    if (GetHM3GameData()->GetWeaponUpgradeControl()) {
        EWeaponTypes eWeaponType = GetHM3GameData()->GetWeaponUpgradeControl()->GetWeaponType(GetItemTemplate()->Name());
        GetHM3GameData()->GetWeaponUpgradeControl()->ApplyDefaultUpgrades(eWeaponType, this);
    }
    static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->ApplyUpgrades(this, bOnlyTemplate);
    UpdateWeaponPartDrawStatus();
}

// 0x0038d084: ZHM3ItemWeaponCustom::AddVisibleBone (128 bytes)
void ZHM3ItemWeaponCustom::AddVisibleBone(uint32 iBoneNr) {
    bool bContains = m_VisibleBones.Find(iBoneNr) != -1;
    if (bContains) {
        return;
    }
    m_VisibleBones.Add(iBoneNr);
}

// 0x0038d104: ZHM3ItemWeaponCustom::AddVisibleBone (44 bytes)
void ZHM3ItemWeaponCustom::AddVisibleBone(const char *szBoneName) {
    AddVisibleBone(GetBoneIdFromBoneName(szBoneName));
}

// 0x0038d130: ZHM3ItemWeaponCustom::RemoveVisibleBone (108 bytes)
void ZHM3ItemWeaponCustom::RemoveVisibleBone(uint32 iBoneNr) {
    int32 index = m_VisibleBones.Find(iBoneNr);
    if (index != -1) {
        m_VisibleBones.RemoveAt(index);
    }
}

// 0x0038d19c: ZHM3ItemWeaponCustom::RemoveVisibleBone (44 bytes)
void ZHM3ItemWeaponCustom::RemoveVisibleBone(const char *szBoneName) {
    RemoveVisibleBone(GetBoneIdFromBoneName(szBoneName));
}

// 0x0038d1c8: ZHM3ItemWeaponCustom::GetBoneIdFromBoneName (176 bytes)
uint32 ZHM3ItemWeaponCustom::GetBoneIdFromBoneName(const char *szBoneName) {
    if (!m_pGround) {
        return 0;
    }
    const SBoneDefinition *pBoneDefinition = m_pGround->GetBoneDefinitions();
    uint32 iNrBones = m_pGround->NumActiveBones();
    for (uint32 a = 1; a < iNrBones; a++) {
        if (striwcmp(pBoneDefinition[a].Name, szBoneName) == 0) {
            return pBoneDefinition[a].Id;
        }
    }
    return 0;
}

// 0x0038d278: ZHM3ItemWeaponCustom::IsIdInVisibleBoneList (44 bytes)
bool ZHM3ItemWeaponCustom::IsIdInVisibleBoneList(uint32 iId) {
    return m_VisibleBones.Find(iId) != -1;
}

// 0x0038d2a4: ZHM3ItemWeaponCustom::GetTarget (28 bytes)
bool ZHM3ItemWeaponCustom::GetTarget(float *vTarget) const {
    return ZHM3ItemWeapon::GetTarget(vTarget);
}

// 0x0038d2c0: ZHM3ItemWeaponCustom::GetWeaponOperation (40 bytes)
WEAPONOPERATION ZHM3ItemWeaponCustom::GetWeaponOperation() const {
    return static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->m_CustomData.m_eWeaponOperation;
}

// 0x0038d2e8: ZHM3ItemWeaponCustom::SetWeaponOperation (72 bytes)
void ZHM3ItemWeaponCustom::SetWeaponOperation(WEAPONOPERATION eOperation) {
    static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->SetWeaponOperation(eOperation);
    m_eWeaponOperation = eOperation;
}

// 0x0038d330: ZHM3ItemWeaponCustom::SetProjectilesPerMagazine (52 bytes)
void ZHM3ItemWeaponCustom::SetProjectilesPerMagazine(int32 iNumber) {
    static_cast<ZHM3ItemTemplateAmmoCustom *>(GetAmmoTemplate())->SetProjectilesPerMagazine(iNumber);
}

// 0x0038d364: ZHM3ItemWeaponCustom::SetNearDamage (52 bytes)
void ZHM3ItemWeaponCustom::SetNearDamage(float fDamage) {
    static_cast<ZHM3ItemTemplateAmmoCustom *>(GetAmmoTemplate())->SetNearDamage(fDamage);
}

// 0x0038d398: ZHM3ItemWeaponCustom::SetFarDamage (52 bytes)
void ZHM3ItemWeaponCustom::SetFarDamage(float fDamage) {
    static_cast<ZHM3ItemTemplateAmmoCustom *>(GetAmmoTemplate())->SetFarDamage(fDamage);
}

// 0x0038d3cc: ZHM3ItemWeaponCustom::SetRecoilStrengthX (48 bytes)
void ZHM3ItemWeaponCustom::SetRecoilStrengthX(float fStrength) {
    static_cast<ZHM3ItemTemplateWeapon *>(GetItemTemplate())->m_fRecoilStrengthX = fStrength;
}

// 0x0038d3fc: ZHM3ItemWeaponCustom::SetRecoilStrengthY (48 bytes)
void ZHM3ItemWeaponCustom::SetRecoilStrengthY(float fStrength) {
    static_cast<ZHM3ItemTemplateWeapon *>(GetItemTemplate())->m_fRecoilStrengthY = fStrength;
}

// 0x0038d42c: ZHM3ItemWeaponCustom::GetRecoilStrengthX (52 bytes)
float ZHM3ItemWeaponCustom::GetRecoilStrengthX() const {
    return static_cast<ZHM3ItemTemplateWeapon *>(GetItemTemplate())->GetRecoilStrengthY();
}

// 0x0038d460: ZHM3ItemWeaponCustom::GetRecoilStrengthY (52 bytes)
float ZHM3ItemWeaponCustom::GetRecoilStrengthY() const {
    return static_cast<ZHM3ItemTemplateWeapon *>(GetItemTemplate())->GetRecoilStrengthY();
}

// 0x0038d494: ZHM3ItemWeaponCustom::SetMuzzleVelocity (80 bytes)
void ZHM3ItemWeaponCustom::SetMuzzleVelocity(float fVelocity) {
    static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->SetMuzzleVelocity(fVelocity * 100.0f);
}

// 0x0038d4e4: ZHM3ItemWeaponCustom::SetPrecisionDegrees (52 bytes)
void ZHM3ItemWeaponCustom::SetPrecisionDegrees(float fPrecision) {
    static_cast<ZHM3ItemTemplateWeapon *>(GetItemTemplate())->SetPrecisionDegrees(fPrecision);
}

// 0x0038d518: ZHM3ItemWeaponCustom::SetSilencerType (48 bytes)
void ZHM3ItemWeaponCustom::SetSilencerType(ZHM3ItemTemplateWeapon::ESilencerType eType) {
    static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->m_CustomData.m_eSilencerType = eType;
}

// 0x0038d548: ZHM3ItemWeaponCustom::SetScopeType (48 bytes)
void ZHM3ItemWeaponCustom::SetScopeType(ZHM3ItemWeaponCustomTemplate::EScopeType eType) {
    static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->m_CustomData.m_eScopeType = eType;
}

// 0x0038d578: ZHM3ItemWeaponCustom::SetHasBiPod (92 bytes)
void ZHM3ItemWeaponCustom::SetHasBiPod(bool bOnOff) {
    static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->GetCustomData()->m_bBiPod = bOnOff;
}

// 0x0038d5d4: ZHM3ItemWeaponCustom::SetHasLightWeightFrame (92 bytes)
void ZHM3ItemWeaponCustom::SetHasLightWeightFrame(bool bOnOff) {
    static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->GetCustomData()->m_bLightWeightFrame = bOnOff;
}

// 0x0038d630: ZHM3ItemWeaponCustom::SetCanPenetrate (52 bytes)
void ZHM3ItemWeaponCustom::SetCanPenetrate(bool bOnOff) {
    static_cast<ZHM3ItemTemplateAmmoCustom *>(GetAmmoTemplate())->SetCanPenetrate(bOnOff);
}

// 0x0038d664: ZHM3ItemWeaponCustom::GetPrecisionDegrees (52 bytes)
float ZHM3ItemWeaponCustom::GetPrecisionDegrees() {
    return static_cast<ZItemTemplateWeapon *>(GetItemTemplate())->GetPrecisionDegrees();
}

// 0x0038d698: ZHM3ItemWeaponCustom::GetNearDamage (52 bytes)
float ZHM3ItemWeaponCustom::GetNearDamage() const {
    return GetAmmoTemplate()->GetNearDamage();
}

// 0x0038d6cc: ZHM3ItemWeaponCustom::GetFarDamage (52 bytes)
float ZHM3ItemWeaponCustom::GetFarDamage() const {
    return GetAmmoTemplate()->GetFarDamage();
}

// 0x0038d700: ZHM3ItemWeaponCustom::IsUpgradeInList (56 bytes)
bool ZHM3ItemWeaponCustom::IsUpgradeInList(EUpgradeType eUpgradeType) const {
    return static_cast<ZHM3ItemWeaponCustomTemplate *>(GetItemTemplate())->IsUpgradeInList(eUpgradeType);
}

// 0x0038d738: ZHM3ItemWeaponCustom::ReloadStartActivateAnimation (712 bytes)
void ZHM3ItemWeaponCustom::ReloadStartActivateAnimation() {
    switch (GetHM3ItemType()) {
    case eHM3CustomHardballer: {
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        if (IsUpgradeInList(UT_DoubleCapMag)) {
            m_iClipBoneNr = m_pGround->GetBoneNrFromName("W_Bone_Clip_Large");
            if (pHitman->GetLHandWeapon() == this && pHitman->IsDualWeapon(this)) {
                m_pAnimReload = m_pGround->GetAnimHeaderFromHandleName("/Movement/Reload_LargeClip_Left");
            } else {
                m_pAnimReload = m_pGround->GetAnimHeaderFromHandleName("/Movement/Reload_Large_Clip");
            }
        } else if (pHitman->GetLHandWeapon() == this && pHitman->IsDualWeapon(this)) {
            m_pAnimReload = m_pGround->GetAnimHeaderFromHandleName("/Movement/Reload_Left");
        }
        break;
    }
    case eHM3CustomSniper:
        if (IsUpgradeInList(UT_BoltAction)) {
            m_iClipBoneNr = m_pGround->GetBoneNrFromName("W_Bone_Shell");
            m_pAnimReload = m_pGround->GetAnimHeaderFromHandleName("/Movement/Reload_Bolt");
        } else {
            if (IsUpgradeInList(UT_DoubleCapMag)) {
                m_iClipBoneNr = m_pGround->GetBoneNrFromName("W_Bone_Clip_02");
            } else {
                m_iClipBoneNr = m_pGround->GetBoneNrFromName("W_Bone_Clip_01");
            }
            m_pAnimReload = m_pGround->GetAnimHeaderFromHandleName("/Movement/Reload");
        }
        break;
    case eHM3CustomSMG:
        if (IsUpgradeInList(UT_ReloadBoost)) {
            m_iClipBoneNr = m_pGround->GetBoneNrFromName("W_Bone_Clip_Dobble");
            if ((m_nNumOfReloads & 1) == 0) {
                m_pAnimReload = m_pGround->GetAnimHeaderFromHandleName("/Movement/Reload");
            } else {
                m_pAnimReload = m_pGround->GetAnimHeaderFromHandleName("/Movement/Reload_DoubleCLip");
            }
        }
        break;
    case eHM3CustomMG:
        if (IsUpgradeInList(UT_ReloadBoost)) {
            m_iClipBoneNr = m_pGround->GetBoneNrFromName("W_Bone_Clip_Double");
            if ((m_nNumOfReloads & 1) == 0) {
                m_pAnimReload = m_pGround->GetAnimHeaderFromHandleName("/Movement/Reload");
            } else {
                m_pAnimReload = m_pGround->GetAnimHeaderFromHandleName("/Movement/Reload_DoubleClip");
            }
        } else if (IsUpgradeInList(UT_BeltFeeding)) {
            m_pAnimReload = m_pGround->GetAnimHeaderFromHandleName("/Movement/Reload_100Shot");
            m_iClipBoneNr = m_pGround->GetBoneNrFromName("W_Bone_Clip_100Rounds");
        }
        break;
    case eHM3CustomSG:
        if (IsUpgradeInList(UT_Magazine)) {
            m_iClipBoneNr = m_pGround->GetBoneNrFromName("w_bone_clip_large");
            m_pAnimReload = m_pGround->GetAnimHeaderFromHandleName("/Movement/Reload_Clip");
        }
        break;
    }
    ZHM3ItemWeapon::ReloadStartActivateAnimation();
}

// 0x0038da00: ZHM3ItemWeaponCustom::GetNumOfBulletsPerReloadCycle (84 bytes)
int32 ZHM3ItemWeaponCustom::GetNumOfBulletsPerReloadCycle() {
    if (GetHM3ItemType() == eHM3CustomSG && IsUpgradeInList(UT_ReloadBoost)) {
        return 2;
    }
    return 1;
}

// 0x0038da54: ZHM3ItemWeaponCustom::GetAnims (100 bytes)
void ZHM3ItemWeaponCustom::GetAnims() {
    if (m_pGround) {
        m_pAnimReloadBoltAction = m_pGround->GetAnimHeaderFromHandleName("Reload_Bolt");
        m_pAnimReloadDoubleCapMag = m_pGround->GetAnimHeaderFromHandleName("Reload_DoubleClip");
        m_pAnimReloadBeltFeeding = m_pGround->GetAnimHeaderFromHandleName("Reload_100shot");
    }
}

// 0x0038dab8: ZHM3ItemTemplateAmmo::ZHM3ItemTemplateAmmo (72 bytes)
ZHM3ItemTemplateAmmo::ZHM3ItemTemplateAmmo(const char *pName, ZBaseGeom *pBaseGeom) : ZItemTemplateAmmo(pName, pBaseGeom) {
    m_eHM3ItemType = ZHM3ItemTool::GetHM3Type(pName);
}

// 0x0038db48: ZHM3ItemAmmo::ZHM3ItemAmmo (48 bytes)
ZHM3ItemAmmo::ZHM3ItemAmmo(const char *pName, ZBaseGeom *pBaseGeom) : ZItemAmmo(pName, pBaseGeom) {}

// 0x0038db78: ZHM3ItemAmmo::ClassInit2 (20 bytes)
void ZHM3ItemAmmo::ClassInit2() {
    ZItemAmmo::ClassInit2();
}

// 0x0038db8c: ZHM3ItemAmmo::PostClassInit (164 bytes)
void ZHM3ItemAmmo::PostClassInit() {
    ZItem::PostClassInit();
    if (!GetMain() && GetItemTemplate()) {
        ZGEOM *pAmmo = GetItemTemplate()->FindGeom("Ammo*", 0);
        if (pAmmo) {
            SetMain(pAmmo->GetRef());
        }
    }
}

// 0x0038dc30: ZHM3ItemAmmo::PostClassInit2 (20 bytes)
void ZHM3ItemAmmo::PostClassInit2() {
    ZItem::PostClassInit2();
}

// 0x0038dc44: ZHM3ItemAmmo::CreateFromTemplate (20 bytes)
void ZHM3ItemAmmo::CreateFromTemplate() {
    ZItemAmmo::CreateFromTemplate();
}

// 0x0038dc58: ZHM3ItemAmmo::VerifyItemTemplate (172 bytes)
bool ZHM3ItemAmmo::VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const {
    bool bValid = false;
    if (pItemTemplate) {
        if (IsGeomType<ZHM3ItemTemplateAmmo>(pItemTemplate)) {
            bValid = true;
        } else if (IsGeomType<ZHM3ItemTemplateAmmoCustom>(pItemTemplate)) {
            bValid = true;
        } else {
            bValid = ZItem::VerifyItemTemplate(pItemTemplate);
        }
    }
    return bValid;
}

// 0x0038dd04: ZHM3ItemAmmo::GetHM3ItemType (124 bytes)
EHM3ItemType ZHM3ItemAmmo::GetHM3ItemType() const {
    ZItemTemplate *pTemplate = GetItemTemplate();
    if (IsGeomType<ZHM3ItemTemplateAmmo>(pTemplate)) {
        return static_cast<ZHM3ItemTemplateAmmo *>(pTemplate)->GetHM3ItemType();
    }
    return eHM3NoType;
}

// 0x0038dd80: ZHM3ItemTemplateAmmoCustom::ZHM3ItemTemplateAmmoCustom (48 bytes)
ZHM3ItemTemplateAmmoCustom::ZHM3ItemTemplateAmmoCustom(const char *pName, ZBaseGeom *pBaseGeom) : ZHM3ItemTemplateAmmo(pName, pBaseGeom) {}

// 0x0038ddb0: ZHM3ItemTemplateAmmoCustom::ClassInit (40 bytes)
void ZHM3ItemTemplateAmmoCustom::ClassInit() {
    ZItemTemplateAmmo::ClassInit();
    SetupDefaultValues();
}

// 0x0038ddd8: ZHM3ItemTemplateAmmoCustom::SetupDefaultValues (40 bytes)
void ZHM3ItemTemplateAmmoCustom::SetupDefaultValues() {
    m_DefaultValues.m_lProjectilesPerMagazine = m_lProjectilesPerMagazine;
    m_DefaultValues.m_lProjectilesPerShot = m_lProjectilesPerShot;
    m_DefaultValues.m_fNearDamage = m_fNearDamage;
    m_DefaultValues.m_fFarDamage = m_fFarDamage;
    m_bCanPenetrate = false;
}

// 0x0038de00: ZHM3ItemTemplateAmmoCustom::ApplyDefaultValues (44 bytes)
void ZHM3ItemTemplateAmmoCustom::ApplyDefaultValues() {
    m_lProjectilesPerMagazine = m_DefaultValues.m_lProjectilesPerMagazine;
    m_lProjectilesPerShot = m_DefaultValues.m_lProjectilesPerShot;
    m_fNearDamage = m_DefaultValues.m_fNearDamage;
    m_fFarDamage = m_DefaultValues.m_fFarDamage;
    m_bCanPenetrate = m_DefaultValues.m_bCanPenetrate;
}

// 0x0038de2c: ZHM3ItemTemplateAmmoCustom::SetProjectilesPerMagazine (8 bytes)
void ZHM3ItemTemplateAmmoCustom::SetProjectilesPerMagazine(int32 iNumber) {
    m_lProjectilesPerMagazine = iNumber;
}

// 0x0038de34: ZHM3ItemTemplateAmmoCustom::SetNearDamage (8 bytes)
void ZHM3ItemTemplateAmmoCustom::SetNearDamage(float fDamage) {
    m_fNearDamage = fDamage;
}

// 0x0038de3c: ZHM3ItemTemplateAmmoCustom::SetFarDamage (8 bytes)
void ZHM3ItemTemplateAmmoCustom::SetFarDamage(float fDamage) {
    m_fFarDamage = fDamage;
}

// 0x0038de44: ZHM3ItemTemplateAmmoCustom::SetCanPenetrate (12 bytes)
void ZHM3ItemTemplateAmmoCustom::SetCanPenetrate(bool bOnOff) {
    m_bCanPenetrate = bOnOff;
}

// 0x0038de50: ZHM3ItemTemplateAmmoCustom::GetCanPenetrate (8 bytes)
bool ZHM3ItemTemplateAmmoCustom::GetCanPenetrate() const {
    return m_bCanPenetrate;
}

// 0x0038de58: ZHM3ItemTemplateAmmoCustom::LoadObject (244 bytes)
void ZHM3ItemTemplateAmmoCustom::LoadObject(IInputSerializerStream &stream) {
    ZGEOM::LoadObject(stream);
    if (stream.IsSavedGame()) {
        stream.ExchangeRaw("m_DefaultValues", &m_DefaultValues, sizeof(m_DefaultValues));
        stream.Exchange("m_lProjectilesPerMagazine", m_lProjectilesPerMagazine);
        stream.Exchange("m_lProjectilesPerShot", m_lProjectilesPerShot);
        stream.Exchange("m_fNearDamage", m_fNearDamage);
        stream.Exchange("m_fFarDamage", m_fFarDamage);
        stream.Exchange("m_bCanPenetrate", m_bCanPenetrate);
    }
}

// 0x0038df4c: ZHM3ItemTemplateAmmoCustom::SaveObject (396 bytes)
void ZHM3ItemTemplateAmmoCustom::SaveObject(IOutputSerializerStream &stream) {
    ZGEOM::SaveObject(stream);
    if (stream.IsSavedGame()) {
        stream.ExchangeRaw("m_DefaultValues", &m_DefaultValues, sizeof(m_DefaultValues));
        int32 &lMagazine = m_lProjectilesPerMagazine;
        stream.Exchange(stream.GetToken("m_lProjectilesPerMagazine"), lMagazine);
        int32 &lPerShot = m_lProjectilesPerShot;
        stream.Exchange(stream.GetToken("m_lProjectilesPerShot"), lPerShot);
        float &lNearDamage = m_fNearDamage;
        stream.Exchange(stream.GetToken("m_fNearDamage"), lNearDamage);
        float &lFarDamage = m_fFarDamage;
        stream.Exchange(stream.GetToken("m_fFarDamage"), lFarDamage);
        bool &lCanPenetrate = m_bCanPenetrate;
        stream.Exchange(stream.GetToken("m_bCanPenetrate"), lCanPenetrate);
    }
}

// 0x0038e0d8: ZHM3ItemTemplateBomb::ZHM3ItemTemplateBomb (52 bytes)
ZHM3ItemTemplateBomb::ZHM3ItemTemplateBomb(const char *pName, ZBaseGeom *pBaseGeom) : ZHM3ItemTemplateWeapon(pName, pBaseGeom) {
    m_pEffectGroup = 0;
}

// 0x0038e10c: ZHM3ItemTemplateBomb::GetEffect (44 bytes)
void ZHM3ItemTemplateBomb::GetEffect(REF &rRef) {
    rRef = m_pEffectGroup->GetRef();
}

// 0x0038e138: ZHM3ItemTemplateBomb::SetEffect (44 bytes)
void ZHM3ItemTemplateBomb::SetEffect(const REF &rRef) {
    m_pEffectGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rRef));
}

// 0x0038e164: ZHM3ItemBomb::ZHM3ItemBomb (80 bytes)
ZHM3ItemBomb::ZHM3ItemBomb(const char *pName, ZBaseGeom *pBaseGeom) : ZHM3ItemWeapon(pName, pBaseGeom), m_ttTimeToExplode(0), m_ttTopViewCamStartTime(0) {
    m_bExploded = false;
    m_bExploding = false;
    m_bTimerActivated = false;
    m_nTopEvCamId = 0;
}

// 0x0038e1b4: ZHM3ItemBomb::~ZHM3ItemBomb (60 bytes)
ZHM3ItemBomb::~ZHM3ItemBomb() {}

// 0x0038e1f0: ZHM3ItemBomb::~ZHM3ItemBomb (64 bytes)

// 0x0038e230: ZHM3ItemBomb::ClassInit (76 bytes)
void ZHM3ItemBomb::ClassInit() {
    ZHM3ItemWeapon::ClassInit();
    EnableClassCall(ZEventBase::ROUTCASE_Command);
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
}

// 0x0038e27c: ZHM3ItemBomb::SetState (116 bytes)
bool ZHM3ItemBomb::SetState(ITEMSTATE lState, CCom *UserCom) {
    if (lState == IS_HIDE) {
        m_pBaseGeom->Hide(true);
        m_lCurrentState = lState;
    } else {
        m_pBaseGeom->Hide(false);
    }
    return ZItemWeapon::SetState(lState, UserCom);
}

// 0x0038e2f0: ZHM3ItemBomb::ClassFrameUpdate (656 bytes)
void ZHM3ItemBomb::ClassFrameUpdate() {
    if (m_bTimerActivated && !m_bExploding && !m_bExploded && m_ttTimeToExplode < g_pSysInterface->FrameTime) {
        ZGEOM *pOwner = GetItemOwner();
        if (pOwner) {
            if (IsGeomType<ZHM3ItemContainer>(pOwner)) {
                pOwner->Hide(true);
                static_cast<ZItem *>(pOwner)->EnablePickup(false);
                ZCheckVisible::m_pCheckVisible->RemoveSeeableItem(static_cast<ZItem *>(pOwner));
                static_cast<ZHM3ItemContainer *>(pOwner)->RemoveItem(GetRef());
            } else if (IsGeomType<ZHM3Actor>(pOwner)) {
                ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pOwner);
                if (pActor->GetLHandItem() != this && pActor->GetRHandItem() != this) {
                    SetItemOwner(0, 0, true, true);
                    M33 m0;
                    V3 v0;
                    pActor->GetRootTM(m0, v0);
                    SetRootTM(m0, v0);
                }
            }
        }
        SendCommand(g_pEngineData->RegisterZMsg("RemoveTriggerLine", 0, 0, 0), 0, 0);
        Explode();
        if (m_pPlaceBombActionGeom) {
            m_pPlaceBombActionGeom->SendCommand(static_cast<ZMSG>(m_msgHM3ExplodeBomb), 0, 0);
        }
    }
    if (m_bExploding) {
        UpdateExplosion();
    }
    if (m_nTopEvCamId) {
        if (g_pSysInterface->FrameTime > m_ttTopViewCamStartTime + 4) {
            GetHM3GameData()->GetEventCamera()->PopEvent(m_nTopEvCamId);
            m_nTopEvCamId = 0;
        }
    }
}

// 0x0038e580: ZHM3ItemBomb::ClassCommand (764 bytes)
int32 ZHM3ItemBomb::ClassCommand(ZMSG Msg, void *pData) {
    if (Msg == m_msgHM3ExplodeBomb) {
        if (!m_bExploded && !m_bTimerActivated) {
            m_bTimerActivated = true;
            m_ttTimeToExplode = g_pSysInterface->FrameTime + static_cast<ZHM3ItemTemplateBomb *>(GetItemTemplate())->m_fExplodeTimer;
            EnablePickup(false);
            ZGEOM *pLnkOwner = GetItemOwner();
            if (pLnkOwner && IsGeomType<ZHM3ItemContainer>(pLnkOwner)) {
                pLnkOwner = static_cast<ZHM3ItemContainer *>(pLnkOwner)->GetItemOwner();
            }
            if (pLnkOwner && IsGeomType<ZLNKOBJ>(pLnkOwner)) {
                m_nTopEvCamId = GetHM3GameData()->GetEventCamera()->PushEvent(pLnkOwner, eEventCameraType_TopView, 0, 0, 0, EventCamera::eDefault);
                m_ttTopViewCamStartTime = g_pSysInterface->FrameTime;
            } else {
                GetHM3GameData()->GetEventCamera()->PushEvent(GetItemOwner() ? GetItemOwner() : this, eEventCameraType_BombTrigger, 0, 0, 0, EventCamera::eDefault);
            }
        }
    } else if ((Msg == m_msgHM3ExplodeBombNoDelay || Msg == m_msgProjectileHit) && !m_bExploded) {
        if (Msg == m_msgProjectileHit) {
            GetHM3GameData()->GetHitman()->RemoveBombFromArmedArray(this);
        }
        m_bExploded = true;
        SendCommand(g_pEngineData->RegisterZMsg("RemoveTriggerLine", 0, 0, 0), 0, 0);
        Explode();
        if (m_pPlaceBombActionGeom) {
            m_pPlaceBombActionGeom->SendCommand(static_cast<ZMSG>(m_msgHM3ExplodeBomb), 0, 0);
        }
    }
    return ZHM3ItemWeapon::ClassCommand(Msg, pData);
}

// 0x0038e87c: ZHM3ItemBomb::Explode (1584 bytes)
OBM_FN void ZHM3ItemBomb::Explode() {
    float fMaxRange;
    M33 m0;
    V3 p0;
    V3 s0;
    ZBaseGeom *pTargets[30];
    int32 iNumberOfTargets;
    int32 j;
    EnablePickup(false);
    Hide(true);
    if (m_bVisibleToNPCs) {
        ZCheckVisible::m_pCheckVisible->RemoveSeeableItem(this);
    }
    m_bExploding = true;
    m_bExploded = true;
    m_bTimerActivated = false;
    fMaxRange = static_cast<ZHM3ItemTemplateBomb *>(GetItemTemplate())->m_fMaxRange;
    m_iTargetCheck = 0;
    GetMainItemRootTM(m0, p0);
    mreset(m0);
    p0[1] += fMaxRange / 5.0f;
    zmath::vset(s0, fMaxRange, fMaxRange / 2.0f + fMaxRange / 5.0f, fMaxRange);
    iNumberOfTargets = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(pTargets, pTargets + 30,
        GT_StdObjs, m0, p0, s0, COLIMASK_Background, false, true, true);
    m_iNumberOfTargets = 0;
    for (j = 0; j < iNumberOfTargets; j++) {
        if (pTargets[j] && (IsGeomType<ZIKLNKOBJ>(pTargets[j]) || pTargets[j]->m_pExtraGeom->FindEvent("ExplosionController"))) {
            m_pTargets[m_iNumberOfTargets++] = pTargets[j];
        }
    }
    REF rCrowd = CComRead(g_pEngineData->GetSceneCom(), "rCrowd");
    if (rCrowd) {
        static_cast<ZHFlow *>(ZGEOM::RefToPtr(rCrowd))->ExplodeBomb(p0, 500.0f);
    }
    v3copy(m_vBombCenter, Parent()->m_pBaseGeom->m_vCen);
    GetRootPoint(m_vBombCenter);
    qsort(m_pTargets, m_iNumberOfTargets, sizeof(m_pTargets[0]), QSortCompareFunc);
    g_pEngineData->RegisterZMsg("MSG_NOTIFYDUPLICATEGEOM", 0, 0, 0);
    ZROOM *InnerRoomList[32];
    uint32 lNrInnerRooms;
    uint32 i;
    lNrInnerRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(InnerRoomList,
        &InnerRoomList[32], m0, p0, s0, false);
    if (g_pSysInterface->m_pSoundDll && lNrInnerRooms) {
        M33 mTemp;
        V3 vTemp;
        mcpy(mTemp, m0);
        v3copy(vTemp, p0);
        InnerRoomList[0]->GetLocalMatPos(mTemp, vTemp);
        InnerRoomList[0]->AddSound3d(mTemp, vTemp, 0, eAudioEvent_EXPLOSION, 0, 0);
    }
    for (i = 0; i < lNrInnerRooms; i++) {
        REFTAB *pReftab = 0;
        SendCommand(InnerRoomList[i], m_msgGetRoomShatterList, &pReftab);
        if (pReftab) {
            RefRun RRun;
            pReftab->RunInitNxtRef(&RRun);
            REF rRef = pReftab->RunNxtRef(&RRun);
            for (; RRun._RunPtr; rRef = pReftab->RunNxtRef(&RRun)) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
                if (pGeom) {
                    if (m_iNumberOfTargets >= 30) {
                        break;
                    }
                    V3 p1;
                    v3copy(p1, pGeom->m_pBaseGeom->m_vCen);
                    pGeom->GetRootPoint(p1);
                    if (vdist(p0, p1) > fMaxRange) {
                        continue;
                    }
                    m_pTargets[m_iNumberOfTargets++] = pGeom->m_pBaseGeom;
                }
            }
        }
        SendCommand(InnerRoomList[i], m_msgGetRoomShotActivateList, &pReftab);
        if (pReftab) {
            RefRun RRun;
            pReftab->RunInitNxtRef(&RRun);
            REF rRef = pReftab->RunNxtRef(&RRun);
            for (; RRun._RunPtr; rRef = pReftab->RunNxtRef(&RRun)) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
                if (pGeom && pGeom->Active()) {
                    if (m_iNumberOfTargets >= 30) {
                        break;
                    }
                    V3 p1;
                    v3copy(p1, pGeom->m_pBaseGeom->m_vCen);
                    pGeom->GetRootPoint(p1);
                    if (vdist(p0, p1) > fMaxRange) {
                        continue;
                    }
                    m_pTargets[m_iNumberOfTargets++] = pGeom->m_pBaseGeom;
                }
            }
        }
    }
    if (static_cast<ZHM3ItemTemplateBomb *>(GetItemTemplate())->m_pEffectGroup) {
        ActivateEffect();
    }
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->BombExploded(this);
    }
}

// 0x0038eeac: QSortCompareFunc (316 bytes)
int QSortCompareFunc(const void *elem1, const void *elem2) {
    ZBaseGeom *pFirst = *static_cast<ZBaseGeom *const *>(elem1);
    ZBaseGeom *pSecond = *static_cast<ZBaseGeom *const *>(elem2);
    V3 vBombCenter;
    vcopy(vBombCenter, m_vBombCenter);
    V3 vFirst;
    vcopy(vFirst, pFirst->m_vCen);
    pFirst->GetRootPoint(vFirst);
    V3 vSecond;
    vcopy(vSecond, pSecond->m_vCen);
    pSecond->GetRootPoint(vSecond);
    vsub(vFirst, vFirst, vBombCenter);
    vsub(vSecond, vSecond, vBombCenter);
    float fFirstDistance = vlen(vFirst);
    float fSecondDistance = vlen(vSecond);
    if (fFirstDistance < fSecondDistance) {
        return -1;
    }
    if (fSecondDistance < fFirstDistance) {
        return 1;
    }
    return 0;
}

// 0x0038efe8: ZHM3ItemBomb::UpdateExplosion (1396 bytes)
void ZHM3ItemBomb::UpdateExplosion() {
    M33 mBomb;
    V3 vBomb;
    ZROOM *InnerRoomListBomb[4];
    uint32 lNrInnerRooms;
    uint32 i;
    GetMainItemRootTM(mBomb, vBomb);
    lNrInnerRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(&InnerRoomListBomb[0],
        &InnerRoomListBomb[4], mBomb, vBomb, m_pBaseGeom->Size(), false);
    for (i = 0; i < 3; i++) {
        if (m_iTargetCheck >= m_iNumberOfTargets) {
            m_iNumberOfTargets = 0;
            m_bExploding = false;
            return;
        }
        {
            bool bTargetHit = false;
            COLI coli;
            ZGEOM *pGeom = m_pTargets[m_iTargetCheck]->m_pExtraGeom;
            if (pGeom) {
                ZROOM *pTargetCurrentRoom = pGeom->m_pBaseGeom->GetOwnerRoom();
                for (uint32 j = 0; j < lNrInnerRooms; j++) {
                    if (pTargetCurrentRoom == InnerRoomListBomb[j]) {
                        bTargetHit = true;
                        break;
                    }
                }
                V3 p0;
                v3copy(coli.lp, m_pBaseGeom->Cen());
                vmmul(coli.lp, mBomb);
                vadd(coli.lp, coli.lp, vBomb);
                if (IsGeomType<ZIKLNKOBJ>(m_pTargets[m_iTargetCheck])) {
                    ZIKLNKOBJ *pActor = static_cast<ZIKLNKOBJ *>(m_pTargets[m_iTargetCheck]->m_pExtraGeom);
                    pActor->GetIKBonePos(pActor->PelvisBoneIndex(), p0);
                    pActor->GetRootPoint(p0);
                } else {
                    v3copy(p0, m_pTargets[m_iTargetCheck]->m_vCen);
                    m_pTargets[m_iTargetCheck]->GetRootPoint(p0);
                }
                vsub(coli.ln, p0, coli.lp);
                if (!bTargetHit) {
                    vsetlen(coli.ln, vlen(coli.ln) + 10.0f);
                    uint32 iColiBits = m_pBaseGeom->m_lControl & COLIMASK_Background;
                    m_pBaseGeom->SetControl(0, iColiBits);
                    bool bHit = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background, GEOMCLASS_StdObj, false, true);
                    m_pBaseGeom->SetControl(iColiBits, 0);
                    if (bHit) {
                        ZGEOM *pShotGeom = ZGEOM::RefToPtr(coli.ColiRef);
                        if (coli.ColiRef == m_pTargets[m_iTargetCheck]->m_pExtraGeom->GetRef()) {
                            bTargetHit = true;
                        }
                    }
                } else {
                    coli.ColiRef = pGeom->GetRef();
                    vadd(coli.cp, coli.lp, coli.ln);
                }
                if (bTargetHit) {
                    if (IsGeomType<ZIKLNKOBJ>(m_pTargets[m_iTargetCheck])
                        || m_pTargets[m_iTargetCheck]->m_pExtraGeom->FindEvent("ExplosionController")) {
                        if (IsGeomType<ZHitman3>(m_pTargets[m_iTargetCheck])) {
                            if (stristr(m_pBaseGeom->Name(), "Item_WW_ovaloffice_bomb")) {
                                return;
                            }
                        }
                        ApplyDamage(&coli);
                    } else if (m_pTargets[m_iTargetCheck]->m_pExtraGeom->FindEvent("ShotActivate")) {
                        SSplashDamageInfo sSDI;
                        v3copy(sSDI.vDir, coli.ln);
                        sSDI.fDamage = 100.0f;
                        pGeom->SendCommand(static_cast<ZMSG>(m_msgExplosionSplash), &sSDI, 0);
                    } else {
                        SendDamageShatter(pGeom, vBomb);
                    }
                }
            }
            m_iTargetCheck++;
        }
    }
}

// 0x0038f55c: ZHM3ItemBomb::ApplyDamage (264 bytes)
void ZHM3ItemBomb::ApplyDamage(COLI *pColi) {
    float fMaxDamageRange = static_cast<ZHM3ItemTemplateBomb *>(GetItemTemplate())->m_fMaxDamageRange;
    float fMaxRange = static_cast<ZHM3ItemTemplateBomb *>(GetItemTemplate())->m_fMaxRange;
    float fMaxDamage = static_cast<ZHM3ItemTemplateBomb *>(GetItemTemplate())->m_fMaxDamage;
    V3 vDelta;
    vsub(vDelta, pColi->lp, pColi->cp);
    float fLength = vlen(vDelta);
    float fDamage;
    if (fLength < fMaxDamageRange) {
        fDamage = fMaxDamage;
    } else if (fLength < fMaxRange) {
        fDamage = fMaxDamage * (1.0f - (fLength - fMaxDamageRange) / (fMaxRange - fMaxDamageRange));
    } else {
        return;
    }
    ProjectileHitEvent(fDamage, pColi);
}

// 0x0038f664: ZHM3ItemBomb::ProjectileHitEvent (536 bytes)
void ZHM3ItemBomb::ProjectileHitEvent(float fDamage, COLI *pColi) {
    ZHM3Damage Damage;
    Damage.m_eDamageType = EXPLOSIVE;
    Damage.m_fBaseDamage = fDamage;
    Damage.HitInfo.pColi = pColi;
    Damage.HitInfo.rWeapon = GetRef();
    Damage.HitInfo.rWeaponOwner = GetRef();
    ZGEOM *pGeom = ZGEOM::RefToPtr(pColi->ColiRef);
    if (pGeom && IsGeomType<ZIKLNKOBJ>(pGeom)) {
        ZIKLNKOBJ *pActor = static_cast<ZIKLNKOBJ *>(pGeom);
        V3 bonePosition;
        int32 boneChoice = static_cast<int32>(g_pSysInterface->FRand(0, 0) * 5.0f);
        switch (boneChoice) {
        case 0:
            pActor->GetIKBonePos(pActor->HeadBoneIndex(), bonePosition);
            break;
        case 1:
            pActor->GetIKBonePos(pActor->GetBoneNrFromId(Animation::RForeTwist0), bonePosition);
            break;
        case 2:
            pActor->GetIKBonePos(pActor->GetBoneNrFromId(Animation::LForeTwist1), bonePosition);
            break;
        case 3:
            pActor->GetIKBonePos(pActor->GetBoneNrFromId(Animation::LToe), bonePosition);
            break;
        case 4:
            pActor->GetIKBonePos(pActor->GetBoneNrFromId(Animation::RToe), bonePosition);
            break;
        }
        pActor->GetRootPoint(bonePosition);
        vcopy(Damage.HitInfo.pColi->cp, bonePosition);
    }
    SendCommand(pColi->ColiRef, m_msgProjectileHit, &Damage);
}

// 0x0038f87c: ZHM3ItemBomb::ActivateEffect (172 bytes)
void ZHM3ItemBomb::ActivateEffect() {
    M33 mExplosion;
    V3 vExplosion;
    m_pBaseGeom->GetOwnerRoom();
    GetMainItemRootTM(mExplosion, vExplosion);
    mreset(mExplosion);
    ZHM3ItemTemplateBomb *pTemplate = static_cast<ZHM3ItemTemplateBomb *>(GetItemTemplate());
    ZGEOM *pDuplicate = pTemplate->m_pEffectGroup->DuplicateInit(g_pEngineData->m_pRoot, mExplosion, vExplosion, 0, false);
    pDuplicate->MakeDynamic(true);
    pDuplicate->SetAutoRoomAssign(true);
}

// 0x0038f928: ZHM3ItemBomb::SendDamageShatter (96 bytes)
void ZHM3ItemBomb::SendDamageShatter(ZGEOM *pGeom, const V3 &POI) {
    SExplosion explo;
    const float fStrength = 1.0f;
    v3copy(explo.poi, POI);
    explo.strength = fStrength;
    pGeom->SendCommand(m_msgExplodeBomb, &explo, 0);
}

// 0x0038f988: ZHM3ClipParticleControl::ZHM3ClipParticleControl (52 bytes)
ZHM3ClipParticleControl::ZHM3ClipParticleControl(const char *pName, ZBaseGeom *pBaseGeom) : ZAllocMany(pName, pBaseGeom) {
    m_iClipNr = 0;
}

// 0x0038f9bc: ZHM3ClipParticleControl::SpawnClipAtMatPosSpeed (844 bytes)
void ZHM3ClipParticleControl::SpawnClipAtMatPosSpeed(M33 &m0, V3 &p0, V3 &v0, ZHM3ItemWeapon *pWeapon, bool bSixShooter) {
    if (!IsGeomType<ZHM3ItemWeapon>(pWeapon)) {
        return;
    }
    if (!pWeapon->GetItemOwner()) {
        return;
    }
    if (IsGeomType<ZActor>(pWeapon->GetItemOwner())) {
        ZGEOM *pOwner = pWeapon->GetItemOwner();
        if (!(pOwner->m_pBaseGeom->m_lControl & BASEGEOM_InDrawList)) {
            return;
        }
        V3 vHitman;
        V3 vOwner;
        vreset(vHitman);
        vreset(vOwner);
        GetHM3GameData()->GetHitman()->GetRootPoint(vHitman);
        pOwner->GetRootPoint(vOwner);
        if (vdist2(vHitman, vOwner) > 4000000.0f) {
            return;
        }
    }
    ZAllocMany *pNew = AllocOne(g_pEngineData->m_pRoot, true);
    if (!pNew) {
        return;
    }
    for (ZBaseGeom *pBaseGeom = pNew->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
        M33 m1;
        V3 p1;
        mreset(m1);
        vreset(p1);
        pBaseGeom->SetMatPos(m1, p1);
    }
    pNew->SetRootTM(m0, p0);
    pNew->MakeActive();
    pNew->MakeDynamic(true);
    pNew->SetAutoRoomAssign(true);
    CRigidBody *pRigidBody = static_cast<CRigidBody *>(pNew->FindEvent("QRigidBody"));
    if (!pRigidBody) {
        pRigidBody = static_cast<CRigidBody *>(pNew->AddEvent("ZGEOM_QRigidBody"));
    }
    ZMSG msgSetVelocity = g_pEngineData->RegisterZMsg("SetVelocity", 0, 0, 0);
    SRigidBodyVelocity Velocity;
    Velocity.m_fTime = 0.1f;
    mcpy(Velocity.m_mMat, m0);
    mcpy(Velocity.m_mOldMat, m0);
    v3copy(Velocity.m_vPos, p0);
    v3copy(Velocity.m_vOldPos, p0);
    if (bSixShooter) {
        vaddscalar(Velocity.m_vOldPos, v0, 1.3f);
    } else {
        vaddscalar(Velocity.m_vOldPos, v0, 5.0f);
    }
    pNew->SendCommandRecursive(m_msgActivate, 0, 0);
    pNew->SendCommandRecursive(msgSetVelocity, &Velocity, 0);
    pRigidBody->m_bDoNotAddSoundEvent = true;
}

// 0x0038fd08: ZHM3WeaponScope::ZHM3WeaponScope (64 bytes)
ZHM3WeaponScope::ZHM3WeaponScope() {
    m_pScopeOverlay = 0;
    m_pUpgradeScopeOverlay1 = 0;
    m_pUpgradeScopeOverlay2 = 0;
    m_pRedDotSightOverlay = 0;
}

// 0x0038fd48: ZHM3ScopeDescriptor::ZHM3ScopeDescriptor (48 bytes)
ZHM3ScopeDescriptor::ZHM3ScopeDescriptor() {
}

// 0x0038fd78: ZHM3ScopeDescriptor::GetViewport (36 bytes)
void ZHM3ScopeDescriptor::GetViewport(float *pViewport) {
    pViewport[0] = m_fViewport1X;
    pViewport[1] = m_fViewport1Y;
    pViewport[2] = m_fViewport2X;
    pViewport[3] = m_fViewport2Y;
}

// 0x0038fd9c: __static_initialization_and_destruction_0 (5128 bytes)

// 0x003911a4: __tcf_0 (28 bytes)

// 0x003911c0: global constructors keyed to ZHM3ItemTool::GetHM3ItemName(EHM3ItemType) (28 bytes)

// 0x003911dc: global destructors keyed to ZHM3ItemTool::GetHM3ItemName(EHM3ItemType) (28 bytes)

// 0x00465ad8: geom_cast<ZItemTemplate> (88 bytes)
template <> ZItemTemplate *geom_cast<ZItemTemplate>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZItemTemplate>(pObj)) {
        return static_cast<ZItemTemplate *>(pObj);
    }
    return 0;
}

// 0x00465b30: ZHM3Item::~ZHM3Item (36 bytes)
ZHM3Item::~ZHM3Item() {}

// 0x00465b54: ZHM3Item::~ZHM3Item (52 bytes)

// 0x00465b88: ZHM3ItemContainer::~ZHM3ItemContainer (36 bytes)
ZHM3ItemContainer::~ZHM3ItemContainer() {}

// 0x00465bac: ZHM3ItemContainer::~ZHM3ItemContainer (52 bytes)

// 0x00465be0: ZHM3ItemWeaponCustomTemplate::~ZHM3ItemWeaponCustomTemplate (36 bytes)
ZHM3ItemWeaponCustomTemplate::~ZHM3ItemWeaponCustomTemplate() {}

// 0x00465c04: ZHM3ItemWeaponCustomTemplate::~ZHM3ItemWeaponCustomTemplate (52 bytes)

// 0x00465c38: ZHM3ItemWeaponCustom::~ZHM3ItemWeaponCustom (36 bytes)
ZHM3ItemWeaponCustom::~ZHM3ItemWeaponCustom() {}

// 0x00465c5c: ZHM3ItemWeaponCustom::~ZHM3ItemWeaponCustom (52 bytes)

// 0x00465c90: ZHM3ItemAmmo::~ZHM3ItemAmmo (36 bytes)
ZHM3ItemAmmo::~ZHM3ItemAmmo() {}

// 0x00465cb4: ZHM3ItemAmmo::~ZHM3ItemAmmo (52 bytes)

// 0x00465ce8: ZHM3ItemTemplateAmmoCustom::~ZHM3ItemTemplateAmmoCustom (36 bytes)
ZHM3ItemTemplateAmmoCustom::~ZHM3ItemTemplateAmmoCustom() {}

// 0x00465d0c: ZHM3ItemTemplateAmmoCustom::~ZHM3ItemTemplateAmmoCustom (52 bytes)

// 0x00465d40: ZHM3ItemTemplateBomb::~ZHM3ItemTemplateBomb (36 bytes)
ZHM3ItemTemplateBomb::~ZHM3ItemTemplateBomb() {}

// 0x00465d64: ZHM3ItemTemplateBomb::~ZHM3ItemTemplateBomb (52 bytes)

// 0x00465d98: ZHM3ClipParticleControl::~ZHM3ClipParticleControl (36 bytes)
ZHM3ClipParticleControl::~ZHM3ClipParticleControl() {}

// 0x00465df0: ZHM3WeaponScope::~ZHM3WeaponScope (36 bytes)

// 0x00465e14: ZHM3WeaponScope::~ZHM3WeaponScope (64 bytes)

// 0x00465e54: ZHM3ScopeDescriptor::~ZHM3ScopeDescriptor (36 bytes)

// 0x00465e78: ZHM3ScopeDescriptor::~ZHM3ScopeDescriptor (64 bytes)

// 0x00465eb8: ZHM3ItemTemplate::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ItemTemplate::GetProperties() const {
    return Info;
}

// 0x00465ec4: ZHM3ItemTemplate::GetObjectId (12 bytes)
TypeID ZHM3ItemTemplate::GetObjectId() const {
    return m_Id;
}

// 0x00465ed0: ZHM3ItemTemplate::GetObjectIdAndMask (28 bytes)
void ZHM3ItemTemplate::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00465eec: ZHM3ItemTemplate::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ItemTemplate::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00465ef8: ZHM3ItemTemplate::GetItemClassId (12 bytes)
uint32 ZHM3ItemTemplate::GetItemClassId() const {
    return 0x10042a;
}

// 0x00465f04: ZHM3ItemTemplate::GetHM3ItemType (8 bytes)
EHM3ItemType ZHM3ItemTemplate::GetHM3ItemType() const {
    return m_eHM3ItemType;
}

// 0x00465f0c: ZHM3Item::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3Item::GetProperties() const {
    return Info;
}

// 0x00465f18: ZHM3Item::GetObjectId (12 bytes)
TypeID ZHM3Item::GetObjectId() const {
    return m_Id;
}

// 0x00465f24: ZHM3Item::GetObjectIdAndMask (28 bytes)
void ZHM3Item::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00465f40: ZHM3Item::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3Item::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00465f4c: ZHM3Item::OverrideItemType (8 bytes)
void ZHM3Item::OverrideItemType(EHM3ItemType eType) {
    m_eOverriddenType = eType;
}

// 0x00465f54: ZHM3ItemTemplateContainer::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ItemTemplateContainer::GetProperties() const {
    return Info;
}

// 0x00465f60: ZHM3ItemTemplateContainer::GetObjectId (12 bytes)
TypeID ZHM3ItemTemplateContainer::GetObjectId() const {
    return m_Id;
}

// 0x00465f6c: ZHM3ItemTemplateContainer::GetObjectIdAndMask (28 bytes)
void ZHM3ItemTemplateContainer::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00465f88: ZHM3ItemTemplateContainer::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ItemTemplateContainer::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00465f94: ZHM3ItemTemplateContainer::GetItemClassId (12 bytes)
uint32 ZHM3ItemTemplateContainer::GetItemClassId() const {
    return 0x100432;
}

// 0x00465fa0: ZHM3ItemTemplateContainer::GetHM3ItemType (8 bytes)
EHM3ItemType ZHM3ItemTemplateContainer::GetHM3ItemType() const {
    return m_eHM3ItemType;
}

// 0x00465fa8: ZHM3ItemContainer::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ItemContainer::GetProperties() const {
    return Info;
}

// 0x00465fb4: ZHM3ItemContainer::GetObjectId (12 bytes)
TypeID ZHM3ItemContainer::GetObjectId() const {
    return m_Id;
}

// 0x00465fc0: ZHM3ItemContainer::GetObjectIdAndMask (28 bytes)
void ZHM3ItemContainer::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00465fdc: ZHM3ItemContainer::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ItemContainer::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00465fe8: ZHM3ItemTemplateWeapon::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ItemTemplateWeapon::GetProperties() const {
    return Info;
}

// 0x00465ff4: ZHM3ItemTemplateWeapon::GetObjectId (12 bytes)
TypeID ZHM3ItemTemplateWeapon::GetObjectId() const {
    return m_Id;
}

// 0x00466000: ZHM3ItemTemplateWeapon::GetObjectIdAndMask (28 bytes)
void ZHM3ItemTemplateWeapon::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0046601c: ZHM3ItemTemplateWeapon::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ItemTemplateWeapon::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00466028: ZHM3ItemTemplateWeapon::GetItemClassId (12 bytes)
uint32 ZHM3ItemTemplateWeapon::GetItemClassId() const {
    return 0x10042b;
}

// 0x00466034: ZHM3ItemTemplateWeapon::GetHM3ItemType (8 bytes)
EHM3ItemType ZHM3ItemTemplateWeapon::GetHM3ItemType() const {
    return m_eHM3ItemType;
}

// 0x0046603c: ZHM3ItemTemplateWeapon::GetRecoilRandom (8 bytes)
ZHM3ItemTemplateWeapon::EHM3RecoilRandom ZHM3ItemTemplateWeapon::GetRecoilRandom() const {
    return m_eHM3RecoilRandom;
}

// 0x00466044: ZHM3ItemTemplateWeapon::GetRecoilStrengthX (8 bytes)
float ZHM3ItemTemplateWeapon::GetRecoilStrengthX() const {
    return m_fRecoilStrengthX;
}

// 0x0046604c: ZHM3ItemTemplateWeapon::GetRecoilStrengthY (8 bytes)
float ZHM3ItemTemplateWeapon::GetRecoilStrengthY() const {
    return m_fRecoilStrengthY;
}

// 0x00466054: ZHM3ItemTemplateWeapon::GetLaserIndicator (8 bytes)
bool ZHM3ItemTemplateWeapon::GetLaserIndicator() const {
    return false;
}

// 0x0046605c: ZHM3ItemTemplateWeapon::GetRedDot (8 bytes)
bool ZHM3ItemTemplateWeapon::GetRedDot() const {
    return false;
}

// 0x00466064: ZHM3ItemTemplateWeapon::GetScope (8 bytes)
ZHM3ItemTemplateWeapon::EHM3WeaponScope ZHM3ItemTemplateWeapon::GetScope() const {
    return m_eScope;
}

// 0x0046606c: ZHM3ItemTemplateWeapon::GetSilencerType (8 bytes)
ZHM3ItemTemplateWeapon::ESilencerType ZHM3ItemTemplateWeapon::GetSilencerType() const {
    return m_eSilencerType;
}

// 0x00466074: ZHM3ItemTemplateWeapon::Get1stPersonAimId (8 bytes)
ZAnimVariationHandle ZHM3ItemTemplateWeapon::Get1stPersonAimId() {
    return m_1stPersonAimId;
}

// 0x0046607c: ZHM3ItemTemplateWeapon::Get1stPersonRecoilId (8 bytes)
ZAnimVariationHandle ZHM3ItemTemplateWeapon::Get1stPersonRecoilId() {
    return m_1stPersonRecoilId;
}

// 0x00466084: ZHM3ItemTemplateWeapon::GetAnimNameActorReload (16 bytes)
const char *ZHM3ItemTemplateWeapon::GetAnimNameActorReload(int nNumOfReloads) const {
    return m_pAnimNameActorReload;
}

// 0x00466094: ZHM3ItemTemplateWeapon::GetAnimNameActorChamber (16 bytes)
const char *ZHM3ItemTemplateWeapon::GetAnimNameActorChamber() const {
    return m_pAnimNameActorChamber;
}

// 0x004660a4: ZHM3ItemTemplateWeapon::GetClipParticleControl (28 bytes)
ZHM3ClipParticleControl *ZHM3ItemTemplateWeapon::GetClipParticleControl(bool bReload) const {
    if (bReload)
        return m_pClipParticleControl;
    return m_pFireShellParticleControl;
}

// 0x004660c0: ZHM3ItemWeapon::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ItemWeapon::GetProperties() const {
    return Info;
}

// 0x004660cc: ZHM3ItemWeapon::GetObjectId (12 bytes)
TypeID ZHM3ItemWeapon::GetObjectId() const {
    return m_Id;
}

// 0x004660d8: ZHM3ItemWeapon::GetObjectIdAndMask (28 bytes)
void ZHM3ItemWeapon::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004660f4: ZHM3ItemWeapon::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ItemWeapon::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00466100: ZHM3ItemWeapon::GetClipBoneNr (8 bytes)
int32 ZHM3ItemWeapon::GetClipBoneNr() const {
    return m_iClipBoneNr;
}

// 0x00466108: ZHM3ItemWeapon::IsDetectable (8 bytes)
bool ZHM3ItemWeapon::IsDetectable() { return true; }

// 0x00466110: ZHM3ItemWeaponCustomTemplate::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ItemWeaponCustomTemplate::GetProperties() const {
    return Info;
}

// 0x0046611c: ZHM3ItemWeaponCustomTemplate::GetObjectId (12 bytes)
TypeID ZHM3ItemWeaponCustomTemplate::GetObjectId() const {
    return m_Id;
}

// 0x00466128: ZHM3ItemWeaponCustomTemplate::GetObjectIdAndMask (28 bytes)
void ZHM3ItemWeaponCustomTemplate::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00466144: ZHM3ItemWeaponCustomTemplate::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ItemWeaponCustomTemplate::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00466150: ZHM3ItemWeaponCustomTemplate::GetItemClassId (12 bytes)
uint32 ZHM3ItemWeaponCustomTemplate::GetItemClassId() const {
    return 0x10042d;
}

// 0x0046615c: ZHM3ItemWeaponCustomTemplate::GetCustomData (12 bytes)
ZHM3ItemWeaponCustomTemplate::SCustomWeaponData *ZHM3ItemWeaponCustomTemplate::GetCustomData() {
    return &m_CustomData;
}

// 0x00466168: ZHM3ItemWeaponCustomTemplate::GetSilencerType (8 bytes)
ZHM3ItemTemplateWeapon::ESilencerType ZHM3ItemWeaponCustomTemplate::GetSilencerType() const {
    return m_CustomData.m_eSilencerType;
}

// 0x00466170: ZHM3ItemWeaponCustomTemplate::GetLaserIndicator (20 bytes)
bool ZHM3ItemWeaponCustomTemplate::GetLaserIndicator() const {
    return m_CustomData.m_bLaserIndicator;
}

// 0x00466184: ZHM3ItemWeaponCustomTemplate::GetRedDot (20 bytes)
bool ZHM3ItemWeaponCustomTemplate::GetRedDot() const {
    return m_CustomData.m_bRedDot;
}

// 0x00466198: ZHM3ItemWeaponCustom::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ItemWeaponCustom::GetProperties() const {
    return Info;
}

// 0x004661a4: ZHM3ItemWeaponCustom::GetObjectId (12 bytes)
TypeID ZHM3ItemWeaponCustom::GetObjectId() const {
    return m_Id;
}

// 0x004661b0: ZHM3ItemWeaponCustom::GetObjectIdAndMask (28 bytes)
void ZHM3ItemWeaponCustom::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004661cc: ZHM3ItemWeaponCustom::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ItemWeaponCustom::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004661d8: ZHM3ItemWeaponCustom::WantDrawBufferControl (8 bytes)
bool ZHM3ItemWeaponCustom::WantDrawBufferControl() { return true; }

// 0x00466238: ZHM3ItemTemplateAmmo::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ItemTemplateAmmo::GetProperties() const {
    return Info;
}

// 0x00466244: ZHM3ItemTemplateAmmo::GetObjectId (12 bytes)
TypeID ZHM3ItemTemplateAmmo::GetObjectId() const {
    return m_Id;
}

// 0x00466250: ZHM3ItemTemplateAmmo::GetObjectIdAndMask (28 bytes)
void ZHM3ItemTemplateAmmo::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0046626c: ZHM3ItemTemplateAmmo::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ItemTemplateAmmo::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00466278: ZHM3ItemTemplateAmmo::GetItemClassId (12 bytes)
uint32 ZHM3ItemTemplateAmmo::GetItemClassId() const {
    return 0x100434;
}

// 0x00466284: ZHM3ItemTemplateAmmo::GetHM3ItemType (8 bytes)
EHM3ItemType ZHM3ItemTemplateAmmo::GetHM3ItemType() const {
    return m_eHM3ItemType;
}

// 0x0046628c: ZHM3ItemAmmo::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ItemAmmo::GetProperties() const {
    return Info;
}

// 0x00466298: ZHM3ItemAmmo::GetObjectId (12 bytes)
TypeID ZHM3ItemAmmo::GetObjectId() const {
    return m_Id;
}

// 0x004662a4: ZHM3ItemAmmo::GetObjectIdAndMask (28 bytes)
void ZHM3ItemAmmo::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004662c0: ZHM3ItemAmmo::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ItemAmmo::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004662cc: ZHM3ItemTemplateAmmoCustom::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ItemTemplateAmmoCustom::GetProperties() const {
    return Info;
}

// 0x004662d8: ZHM3ItemTemplateAmmoCustom::GetObjectId (12 bytes)
TypeID ZHM3ItemTemplateAmmoCustom::GetObjectId() const {
    return m_Id;
}

// 0x004662e4: ZHM3ItemTemplateAmmoCustom::GetObjectIdAndMask (28 bytes)
void ZHM3ItemTemplateAmmoCustom::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00466300: ZHM3ItemTemplateAmmoCustom::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ItemTemplateAmmoCustom::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0046630c: ZHM3ItemTemplateBomb::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ItemTemplateBomb::GetProperties() const {
    return Info;
}

// 0x00466318: ZHM3ItemTemplateBomb::GetObjectId (12 bytes)
TypeID ZHM3ItemTemplateBomb::GetObjectId() const {
    return m_Id;
}

// 0x00466324: ZHM3ItemTemplateBomb::GetObjectIdAndMask (28 bytes)
void ZHM3ItemTemplateBomb::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00466340: ZHM3ItemTemplateBomb::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ItemTemplateBomb::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0046634c: ZHM3ItemTemplateBomb::GetItemClassId (12 bytes)
uint32 ZHM3ItemTemplateBomb::GetItemClassId() const {
    return 0x100450;
}

// 0x00466358: ZHM3ItemBomb::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ItemBomb::GetProperties() const {
    return Info;
}

// 0x00466364: ZHM3ItemBomb::GetObjectId (12 bytes)
TypeID ZHM3ItemBomb::GetObjectId() const {
    return m_Id;
}

// 0x00466370: ZHM3ItemBomb::GetObjectIdAndMask (28 bytes)
void ZHM3ItemBomb::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0046638c: ZHM3ItemBomb::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ItemBomb::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00466398: ZHM3ClipParticleControl::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ClipParticleControl::GetProperties() const {
    return Info;
}

// 0x004663a4: ZHM3ClipParticleControl::GetObjectId (12 bytes)
TypeID ZHM3ClipParticleControl::GetObjectId() const {
    return m_Id;
}

// 0x004663b0: ZHM3ClipParticleControl::GetObjectIdAndMask (28 bytes)
void ZHM3ClipParticleControl::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004663cc: ZHM3ClipParticleControl::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ClipParticleControl::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004663d8: ZHM3WeaponScope::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3WeaponScope::GetProperties() const {
    return Info;
}

// 0x004663e4: ZHM3ScopeDescriptor::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ScopeDescriptor::GetProperties() const {
    return Info;
}

// 0x004663f0: ZStackArray<20, unsigned int>::Find (60 bytes)
template int32 ZStackArray<20, unsigned int>::Find(const unsigned int &) const;

// 0x0046642c: ZGeomValidator<ZHM3ItemTemplate>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ItemTemplate>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00466440: ZGeomValidator<ZHM3ItemTemplateWeapon>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ItemTemplateWeapon>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00466454: ZGeomValidator<ZHM3Item>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3Item>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00466468: ZGeomValidator<ZHM3ItemWeapon>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ItemWeapon>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0046647c: ZGeomValidator<ZHM3ItemWeaponCustomTemplate>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ItemWeaponCustomTemplate>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00466490: ZGeomValidator<ZHM3ItemWeaponCustom>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ItemWeaponCustom>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004664a4: ZGeomValidator<ZHM3ItemTemplateAmmo>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ItemTemplateAmmo>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004664b8: ZGeomValidator<ZHM3ItemAmmo>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ItemAmmo>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004664cc: ZGeomValidator<ZHM3ItemTemplateAmmoCustom>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ItemTemplateAmmoCustom>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004664e0: ZGeomValidator<ZHM3ItemTemplateContainer>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ItemTemplateContainer>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004664f4: ZGeomValidator<ZHM3ItemContainer>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ItemContainer>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00466508: ZGeomValidator<ZHM3ItemBomb>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ItemBomb>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0046651c: ZGeomValidator<ZHM3ItemTemplateBomb>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ItemTemplateBomb>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00466530: ZGeomValidator<ZHM3ClipParticleControl>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ClipParticleControl>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00466544: ZFactoryProducer<ZHM3ItemTemplate>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ItemTemplate>::Create(ZGEOMCLASSINFO &);

// 0x0046658c: ZFactoryProducer<ZHM3ItemTemplateWeapon>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ItemTemplateWeapon>::Create(ZGEOMCLASSINFO &);

// 0x004665d4: ZFactoryProducer<ZHM3Item>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3Item>::Create(ZGEOMCLASSINFO &);

// 0x0046661c: ZFactoryProducer<ZHM3ItemWeapon>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ItemWeapon>::Create(ZGEOMCLASSINFO &);

// 0x00466664: ZFactoryProducer<ZHM3ItemWeaponCustomTemplate>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ItemWeaponCustomTemplate>::Create(ZGEOMCLASSINFO &);

// 0x004666ac: ZFactoryProducer<ZHM3ItemWeaponCustom>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ItemWeaponCustom>::Create(ZGEOMCLASSINFO &);

// 0x004666f4: ZFactoryProducer<ZHM3ItemTemplateAmmo>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ItemTemplateAmmo>::Create(ZGEOMCLASSINFO &);

// 0x0046673c: ZFactoryProducer<ZHM3ItemAmmo>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ItemAmmo>::Create(ZGEOMCLASSINFO &);

// 0x00466784: ZFactoryProducer<ZHM3ItemTemplateAmmoCustom>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ItemTemplateAmmoCustom>::Create(ZGEOMCLASSINFO &);

// 0x004667cc: ZFactoryProducer<ZHM3ItemTemplateContainer>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ItemTemplateContainer>::Create(ZGEOMCLASSINFO &);

// 0x00466814: ZFactoryProducer<ZHM3ItemContainer>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ItemContainer>::Create(ZGEOMCLASSINFO &);

// 0x0046685c: ZFactoryProducer<ZHM3ItemBomb>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ItemBomb>::Create(ZGEOMCLASSINFO &);

// 0x004668a4: ZFactoryProducer<ZHM3ItemTemplateBomb>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ItemTemplateBomb>::Create(ZGEOMCLASSINFO &);

// 0x004668ec: ZFactoryProducer<ZHM3ClipParticleControl>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ClipParticleControl>::Create(ZGEOMCLASSINFO &);

// 0x00466934: ZFactoryProducer<ZHM3WeaponScope>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3WeaponScope>::Create(ZROUTCLASSINFO &);

// 0x00466990: ZFactoryProducer<ZHM3ScopeDescriptor>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3ScopeDescriptor>::Create(ZROUTCLASSINFO &);

// 0x004669ec: znew_placement<ZHM3ItemTemplate, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ItemTemplate *znew_placement<ZHM3ItemTemplate, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466a1c: znew_placement<ZHM3ItemTemplateWeapon, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ItemTemplateWeapon *znew_placement<ZHM3ItemTemplateWeapon, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466a4c: znew_placement<ZHM3Item, char const*, ZBaseGeom*> (48 bytes)
template ZHM3Item *znew_placement<ZHM3Item, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466a7c: znew_placement<ZHM3ItemWeapon, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ItemWeapon *znew_placement<ZHM3ItemWeapon, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466aac: znew_placement<ZHM3ItemWeaponCustomTemplate, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ItemWeaponCustomTemplate *znew_placement<ZHM3ItemWeaponCustomTemplate, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466adc: znew_placement<ZHM3ItemWeaponCustom, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ItemWeaponCustom *znew_placement<ZHM3ItemWeaponCustom, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466b0c: znew_placement<ZHM3ItemTemplateAmmo, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ItemTemplateAmmo *znew_placement<ZHM3ItemTemplateAmmo, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466b3c: znew_placement<ZHM3ItemAmmo, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ItemAmmo *znew_placement<ZHM3ItemAmmo, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466b6c: znew_placement<ZHM3ItemTemplateAmmoCustom, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ItemTemplateAmmoCustom *znew_placement<ZHM3ItemTemplateAmmoCustom, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466b9c: znew_placement<ZHM3ItemTemplateContainer, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ItemTemplateContainer *znew_placement<ZHM3ItemTemplateContainer, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466bcc: znew_placement<ZHM3ItemContainer, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ItemContainer *znew_placement<ZHM3ItemContainer, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466bfc: znew_placement<ZHM3ItemBomb, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ItemBomb *znew_placement<ZHM3ItemBomb, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466c2c: znew_placement<ZHM3ItemTemplateBomb, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ItemTemplateBomb *znew_placement<ZHM3ItemTemplateBomb, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466c5c: znew_placement<ZHM3ClipParticleControl, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ClipParticleControl *znew_placement<ZHM3ClipParticleControl, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

