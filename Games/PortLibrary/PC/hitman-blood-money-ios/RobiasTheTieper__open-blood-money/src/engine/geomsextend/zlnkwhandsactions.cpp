#include "engine/geomsextend/zlnkwhandsactions.h"
#include "hitman3/characters/zhitman3movement.h"
#include "hitman3/characters/hm3items.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/system/debugbreak.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

template <> uint32 ISerializerStream::ZREFConverter<Animation::Header>::GetRef() const;
template <> void ISerializerStream::Exchange<Animation::Header *>(const char *, Animation::Header *&);
template <> void ISerializerStream::ZREFConverter<Animation::Header>::SetRef(uint32 ref) const;

// 0x001c410c: SaveLnkActionHand (212 bytes)
void SaveLnkActionHand(ISerializerStream &stream, const bool saving, ZLNKWHANDS *pActor, ZIKHAND **pHand) {
    enum HandId { NoHand = 0,
        RightHand = 1,
        LeftHand = 2 };
    int handId;
    if (*pHand == pActor->GetRHand())
        handId = RightHand;
    else if (*pHand == pActor->GetLHand())
        handId = LeftHand;
    else
        handId = NoHand;
    stream.Exchange("handID", handId);
    if (handId == RightHand)
        *pHand = pActor->GetRHand();
    else if (handId == LeftHand)
        *pHand = pActor->GetLHand();
}

// 0x001c41e0: SaveLnkActionActiveAnim (124 bytes)
void SaveLnkActionActiveAnim(ISerializerStream &stream, const bool saving, ZLNKWHANDS *pActor, ActiveAnimation **pBoneAnim) {
    int animId = *pBoneAnim - pActor->GetAnimationModel()->m_ActiveAnims;
    stream.Exchange("activeAnimIndex", animId);
    *pBoneAnim = &pActor->GetAnimationModel()->m_ActiveAnims[animId];
}

// 0x001c425c: GetMetaFrameNr (144 bytes)
int32 GetMetaFrameNr(Header *pAnim, uint32 nValue) {
    Animation::ZMetaKey *pKeys = Animation::manager->GetMetaKeyData(pAnim->m_MetaDataOffset);
    uint32 nKeys = Animation::manager->GetMetaKeyDataLength(pAnim->m_MetaDataOffset);
    for (uint32 i = 0; i < nKeys; i++) {
        if (pKeys[i].lValue == nValue)
            return pKeys[i].lFrame;
    }
    return -1;
}

// 0x001c42ec: ZActionGetItem::ZActionGetItem (56 bytes)

// 0x001c4324: ZActionGetItem::ZActionGetItem (56 bytes)
ZActionGetItem::ZActionGetItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimGetItem, Header *pAnimGetWeapon, bool bMirrorLHandAnims) : ZLnkAction(lActionId), m_pItem(0), m_pActor(pActor), m_pHand(pHand), m_bMirrorLHandAnims(bMirrorLHandAnims), m_pAnimGetItem(pAnimGetItem), m_pAnimGetWeapon(pAnimGetWeapon), m_SequenceID(-1) {
}

// 0x001c435c: ZActionGetItem::SetItem (8 bytes)
void ZActionGetItem::SetItem(ZItem *pItem) {
    m_pItem = pItem;
}

// 0x001c4364: ZActionGetItem::Execute (512 bytes)
bool ZActionGetItem::Execute() {
    ZItemTemplate *pItemTemplate = m_pItem->GetItemTemplate();
    Header *pAnim;
    if (IsGeomType<ZItemTemplateWeapon>(pItemTemplate))
        pAnim = m_pAnimGetWeapon;
    else
        pAnim = m_pAnimGetItem;
    ZItem *pItem = m_pHand->GetItem();
    if (pItem && pItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE) {
        m_pActor->AttachItemToHand(m_pHand, 0);
        pItem->SetState(IS_NORMAL, 0);
        m_pActor->PerformDrop(pItem, true, false);
    }
    if (pAnim) {
        int32 animMode = ANIMCON_StopMatching;
        if (m_pHand == m_pActor->GetLHand() && m_bMirrorLHandAnims)
            animMode = ANIMCON_StopMatching | ANIMCON_Mirror;
        float fAnimSpeed = m_pActor->GetDrawWeaponSpeed();
        ActiveAnimation *pActiveAnim = m_pActor->ActivateAnimSegment(pAnim, animMode, 0.0f, -1.0f, fAnimSpeed);
        if (pActiveAnim) {
            float fFrameNr = GetMetaFrameNr(pAnim, 12);
            if (fFrameNr == -1.0f)
                fFrameNr = 12.0f;
            pActiveAnim->AddCallBackAlways(fFrameNr, static_cast<Animation::ActiveAnimation::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
            m_SequenceID = pActiveAnim->sequenceId;
        } else {
            m_SequenceID = -1;
        }
        return true;
    }
    CallBack();
    return false;
}

// 0x001c4564: ZActionGetItem::CallBack (244 bytes)
bool ZActionGetItem::CallBack() {
    REF rItem = m_pItem->GetRef();
    m_pHand->Remove(m_pActor, 0.0f, 0);
    ZItem *pHandItem = m_pHand->GetItem();
    if (pHandItem) {
        m_pActor->AttachItemToHand(m_pHand, 0);
        pHandItem->SetState(IS_HIDE, 0);
    }
    m_pActor->AttachItemToHand(m_pHand, rItem);
    m_pItem->SetState(IS_SHOW, 0);
    m_pItem->SetState(IS_NORMAL, 0);
    return true;
}

// 0x001c4658: ZActionGetItem::LoadSave (236 bytes)
void ZActionGetItem::LoadSave(ISerializerStream &stream, bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pActor;
    stream.Exchange("pActor", pActor);
    m_pActor = static_cast<ZLNKWHANDS *>(pActor);
    SaveLnkActionHand(stream, saving, m_pActor, &m_pHand);
    ZGEOM *pItem = m_pItem;
    stream.Exchange("pItem", pItem);
    m_pItem = static_cast<ZItem *>(pItem);
    stream.Exchange("m_bMirrorLHandAnims", m_bMirrorLHandAnims);
    stream.Exchange("m_pAnimGetItem", m_pAnimGetItem);
    stream.Exchange("m_pAnimGetWeapon", m_pAnimGetWeapon);
    stream.Exchange("m_SequenceID", m_SequenceID);
}

// 0x001c4744: ZActionPutItem::ZActionPutItem (52 bytes)
ZActionPutItem::ZActionPutItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimPutItem, Header *pAnimPutWeapon, bool bMirrorLHandAnims) : ZLnkAction(lActionId), m_pActor(pActor), m_pHand(pHand), m_pAnimPutItem(pAnimPutItem), m_pAnimPutWeapon(pAnimPutWeapon), m_bMirrorLHandAnims(bMirrorLHandAnims), m_fHideItemFrame(0.0f), m_pBoneAnim(0) {
}

// 0x001c4778: ZActionPutItem::ZActionPutItem (52 bytes)

// 0x001c47ac: ZActionPutItem::Execute (360 bytes)
bool ZActionPutItem::Execute() {
    ZItem *pItem = m_pHand->GetItem();
    ZItemTemplate *pItemTemplate = pItem->GetItemTemplate();
    Header *pAnim;
    if (IsGeomType<ZItemTemplateWeapon>(pItemTemplate))
        pAnim = m_pAnimPutWeapon;
    else
        pAnim = m_pAnimPutItem;
    if (pAnim) {
        int32 animMode = ANIMCON_StopMatching;
        if (m_pHand == m_pActor->GetLHand() && m_bMirrorLHandAnims)
            animMode = ANIMCON_StopMatching | ANIMCON_Mirror;
        m_pBoneAnim = m_pActor->ActivateAnim(pAnim, animMode);
        if (m_pBoneAnim) {
            m_fHideItemFrame = GetMetaFrameNr(pAnim, 11);
            if (m_fHideItemFrame == -1.0f)
                m_fHideItemFrame = 0.0f;
            if (m_fHideItemFrame > 12.5f)
                m_fHideItemFrame = 0.0f;
            m_pBoneAnim->AddCallBackAlways(12.5f, static_cast<Animation::ActiveAnimation::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        } else {
            return CallBack();
        }
    } else {
        return CallBack();
    }
    return true;
}

// 0x001c4914: ZActionPutItem::Update (116 bytes)
bool ZActionPutItem::Update() {
#if !defined(OPENBLOOD_TARGET_PS2)
    // A restored action can carry the hide frame without its active animation,
    // and the hand can lose the item before the hide frame is reached. Neither
    // happens on the PS2 ordering, but both fault natively.
    if (!m_pBoneAnim) {
        return true;
    }
#endif
    if (m_fHideItemFrame != 0.0f && m_pBoneAnim->frame >= m_fHideItemFrame) {
        m_fHideItemFrame = 0.0f;
#if !defined(OPENBLOOD_TARGET_PS2)
        if (!m_pHand->GetItem()) {
            return true;
        }
#endif
        m_pHand->GetItem()->SetState(IS_HIDE, 0);
    }
    return true;
}

// 0x001c4988: ZActionPutItem::CallBack (156 bytes)
bool ZActionPutItem::CallBack() {
    ZItem *pItem = m_pHand->GetItem();
    pItem->GetRef();
    if (pItem) {
        m_pHand->Remove(m_pActor, 0.0f, 0);
        m_pActor->AttachItemToHand(m_pHand, 0);
        pItem->SetState(IS_HIDE, 0);
    }
    return false;
}

// 0x001c4a24: ZActionPutItem::LoadSave (220 bytes)
void ZActionPutItem::LoadSave(ISerializerStream &stream, bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pActor;
    stream.Exchange("pActor", pActor);
    m_pActor = static_cast<ZLNKWHANDS *>(pActor);
    SaveLnkActionHand(stream, saving, m_pActor, &m_pHand);
    stream.Exchange("m_pAnimPutItem", m_pAnimPutItem);
    stream.Exchange("m_pAnimPutWeapon", m_pAnimPutWeapon);
    stream.Exchange("m_bMirrorLHandAnims", m_bMirrorLHandAnims);
    stream.Exchange("m_fHideItemFrame", m_fHideItemFrame);
    SaveLnkActionActiveAnim(stream, saving, m_pActor, &m_pBoneAnim);
}

// 0x001c4b00: ZActionPickupItem::ZActionPickupItem (36 bytes)
ZActionPickupItem::ZActionPickupItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimPickupItem) : ZLnkAction(lActionId), m_pItem(0), m_pActor(pActor), m_pHand(pHand), m_pAnimPickupItem(pAnimPickupItem) {
}

// 0x001c4b48: ZActionPickupItem::SetItem (8 bytes)
void ZActionPickupItem::SetItem(ZItem *pItem) {
    m_pItem = pItem;
}

// 0x001c4b50: ZActionPickupItem::Execute (472 bytes)
bool ZActionPickupItem::Execute() {
    M33 m0;
    V3 v0;
    V3 p0;
    m_pItem->GetMainMatPos(m0, p0, 25);
    m_pItem->GetRootMatPos(m0, p0);
    m_pActor->GetLocalMatPos(m0, p0);
    m_pHand->SetTarget(m_pActor, m0, p0, 0.84f, static_cast<ZIKCALLBACK>(&ZIKLNKOBJ::CallBackLnkActionTarget));
    m_pActor->GetIKBonePos(m_pActor->PelvisBoneIndex(), v0);
    vsub(v0, v0, p0);
    if (v0[1] < -15.0f) {
        m_pActor->ActivateAnimSegment(m_pAnimPickupItem, ANIMCON_StopMatching, 135.0f, 180.0f, 1.0f);
    } else if (v0[1] < 5.0f) {
        m_pActor->ActivateAnimSegment(m_pAnimPickupItem, ANIMCON_StopMatching, 90.0f, 135.0f, 1.0f);
    } else if (v0[1] < 30.0f) {
        m_pActor->ActivateAnimSegment(m_pAnimPickupItem, ANIMCON_StopMatching, 45.0f, 90.0f, 1.0f);
    } else {
        m_pActor->ActivateAnimSegment(m_pAnimPickupItem, ANIMCON_StopMatching, 0.0f, 45.0f, 1.0f);
    }
    return true;
}

// 0x001c4d28: ZActionPickupItem::CallBack (328 bytes)
bool ZActionPickupItem::CallBack() {
    if (m_pItem->GetItemOwner()) {
        return false;
    }
    m_pItem->FreeEvent("QRigidBody");
    m_pHand->Remove(m_pActor, 0.3f, 0);
    m_pItem->OnMoving();
    if (IsGeomType<ZItemAmmo>(m_pItem)) {
        m_pItem->SetState(IS_HIDE, 0);
        m_pItem->SetItemOwner(m_pActor->GetRef(), 0, true, true);
    } else {
        m_pActor->AttachItemToHand(m_pHand, m_pItem->GetRef());
        m_pItem->SetState(IS_NORMAL, 0);
    }
    return false;
}

// 0x001c4e70: ZActionPickupItem::LoadSave (172 bytes)
void ZActionPickupItem::LoadSave(ISerializerStream &stream, bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pActor;
    stream.Exchange("pActor", pActor);
    m_pActor = static_cast<ZLNKWHANDS *>(pActor);
    SaveLnkActionHand(stream, saving, m_pActor, &m_pHand);
    ZGEOM *pItem = m_pItem;
    stream.Exchange("pItem", pItem);
    m_pItem = static_cast<ZItem *>(pItem);
    stream.Exchange("m_pAnimPickupItem", m_pAnimPickupItem);
}

// 0x001c4f1c: ZActionDropItem::ZActionDropItem (32 bytes)
ZActionDropItem::ZActionDropItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimDropItem) : ZLnkAction(lActionId), m_pActor(pActor), m_pHand(pHand), m_pAnimDropItem(pAnimDropItem) {
}

// 0x001c4f5c: ZActionDropItem::Execute (156 bytes)
bool ZActionDropItem::Execute() {
    m_pHand->GetItem();
    if (!m_pAnimDropItem)
        return CallBack();
    m_pActor->ActivateAnim(m_pAnimDropItem, ANIMCON_StopMatching)->AddCallBackAlways(10.0f, static_cast<Animation::ActiveAnimation::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    return true;
}

// 0x001c4ff8: ZActionDropItem::CallBack (172 bytes)
bool ZActionDropItem::CallBack() {
    ZItem *pItem = m_pHand->GetItem();
    m_pHand->Remove(m_pActor, 0.0f, 0);
    m_pActor->AttachItemToHand(m_pHand, 0);
    pItem->SetState(IS_NORMAL, 0);
    m_pActor->PerformDrop(pItem, true, false);
    return false;
}

// 0x001c50a4: ZActionDropItem::LoadSave (140 bytes)
void ZActionDropItem::LoadSave(ISerializerStream &stream, bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pActor;
    stream.Exchange("pActor", pActor);
    m_pActor = static_cast<ZLNKWHANDS *>(pActor);
    SaveLnkActionHand(stream, saving, m_pActor, &m_pHand);
    stream.Exchange("m_pAnimDropItem", m_pAnimDropItem);
}

// 0x001c5130: ZActionSwapItems::ZActionSwapItems (36 bytes)
ZActionSwapItems::ZActionSwapItems(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pRHand, ZIKHAND *pLHand, Header *pAnimSwapItems) : ZLnkAction(lActionId), m_pActor(pActor), m_pRHand(pRHand), m_pLHand(pLHand), m_pAnimSwapItems(pAnimSwapItems) {
}

// 0x001c5178: ZActionSwapItems::Execute (116 bytes)
bool ZActionSwapItems::Execute() {
    if (!m_pAnimSwapItems)
        return CallBack();
    m_pActor->ActivateAnim(m_pAnimSwapItems, ANIMCON_StopMatching)->AddCallBackAlways(12.5f, static_cast<Animation::ActiveAnimation::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    return true;
}

// 0x001c51ec: ZActionSwapItems::CallBack (288 bytes)
bool ZActionSwapItems::CallBack() {
    m_pRHand->Remove(m_pActor, 0.0f, 0);
    m_pLHand->Remove(m_pActor, 0.0f, 0);
    ZItem *pRHandItem = m_pRHand->GetItem();
    m_pActor->AttachRHandItem(0);
    ZItem *pLHandItem = m_pLHand->GetItem();
    m_pActor->AttachLHandItem(0);
    if (pRHandItem) {
        m_pActor->AttachLHandItem(pRHandItem->GetRef());
    }
    if (pLHandItem) {
        m_pActor->AttachRHandItem(pLHandItem->GetRef());
    }
    return false;
}

// 0x001c530c: ZActionSwapItems::LoadSave (160 bytes)
void ZActionSwapItems::LoadSave(ISerializerStream &stream, bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pActor;
    stream.Exchange("pActor", pActor);
    m_pActor = static_cast<ZLNKWHANDS *>(pActor);
    SaveLnkActionHand(stream, saving, m_pActor, &m_pRHand);
    SaveLnkActionHand(stream, saving, m_pActor, &m_pLHand);
    stream.Exchange("m_pAnimSwapItems", m_pAnimSwapItems);
}

// 0x001c53ac: ZActionReloadItem::ZActionReloadItem (80 bytes)
ZActionReloadItem::ZActionReloadItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimReloadRevolver, Header *pAnimReloadPistol, Header *pAnimReloadSubMachineGun, Header *pAnimReloadRifle, Header *pAnimReloadShotgun, Header *pAnimReloadPumpgun, Header *pAnimReloadRPG) : ZLnkAction(lActionId), m_pActor(pActor), m_pHand(pHand), m_pAnimReloadRevolver(pAnimReloadRevolver), m_pAnimReloadPistol(pAnimReloadPistol), m_pAnimReloadSubMachineGun(pAnimReloadSubMachineGun), m_pAnimReloadRifle(pAnimReloadRifle), m_pAnimReloadPumpgun(pAnimReloadPumpgun), m_pAnimReloadShotgun(pAnimReloadShotgun), m_pAnimReloadRPG(pAnimReloadRPG), m_pCurrentReloadAnim(0), m_bMirrorAnim(false) {
}

// 0x001c53fc: ZActionReloadItem::ZActionReloadItem (68 bytes)
ZActionReloadItem::ZActionReloadItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimReload, bool bMirrorAnim) : ZLnkAction(lActionId), m_pActor(pActor), m_pHand(pHand), m_pAnimReloadRevolver(0), m_pAnimReloadPistol(0), m_pAnimReloadSubMachineGun(0), m_pAnimReloadRifle(0), m_pAnimReloadPumpgun(0), m_pAnimReloadShotgun(0), m_pAnimReloadRPG(0), m_pCurrentReloadAnim(pAnimReload), m_bMirrorAnim(bMirrorAnim) {
}

// 0x001c5440: ZActionReloadItem::GetReloadAnimId (100 bytes)
uint32 ZActionReloadItem::GetReloadAnimId(Header *pReloadAnim) {
    if (pReloadAnim == m_pAnimReloadRevolver)
        return RELOADANIM_Revolver;
    if (pReloadAnim == m_pAnimReloadPistol)
        return RELOADANIM_Pistol;
    if (pReloadAnim == m_pAnimReloadSubMachineGun)
        return RELOADANIM_SubMachineGun;
    if (pReloadAnim == m_pAnimReloadRifle)
        return RELOADANIM_Rifle;
    if (pReloadAnim == m_pAnimReloadShotgun)
        return RELOADANIM_Shotgun;
    if (pReloadAnim == m_pAnimReloadPumpgun)
        return RELOADANIM_Pumpgun;
    if (pReloadAnim == m_pAnimReloadRPG)
        return RELOADANIM_RPG;
    ZDebugBreak();
    return 0;
}

// 0x001c54a4: ZActionReloadItem::GetReloadAnimFromId (108 bytes)
Header *ZActionReloadItem::GetReloadAnimFromId(uint32 lAnimId) {
    switch (lAnimId) {
    case RELOADANIM_Revolver:
        return m_pAnimReloadRevolver;
    case RELOADANIM_Pistol:
        return m_pAnimReloadPistol;
    case RELOADANIM_SubMachineGun:
        return m_pAnimReloadSubMachineGun;
    case RELOADANIM_Rifle:
        return m_pAnimReloadRifle;
    case RELOADANIM_Shotgun:
        return m_pAnimReloadShotgun;
    case RELOADANIM_Pumpgun:
        return m_pAnimReloadPumpgun;
    case RELOADANIM_RPG:
        return m_pAnimReloadRPG;
    }
    ZDebugBreak();
    return 0;
}

// 0x001c5510: ZActionReloadItem::GetReloadAnim (184 bytes)
Header *ZActionReloadItem::GetReloadAnim(ZItemTemplateWeapon *pWeaponTemplate) {
    m_fSingleLoadTimeStart = 0.0f;
    Header *pAnim;
    switch (pWeaponTemplate->GetWeaponType()) {
    case WT_PISTOL:
        pAnim = m_pAnimReloadPistol;
        break;
    case WT_SUBMACHINEGUN:
        pAnim = m_pAnimReloadSubMachineGun;
        break;
    case WT_MACHINEGUN:
    case WT_RIFLE:
        pAnim = m_pAnimReloadRifle;
        if (!pAnim)
            pAnim = m_pAnimReloadRevolver;
        break;
    case WT_PUMPGUN:
        m_fSingleLoadTimeStart = 11.0f * 0.04f;
        m_fSingleLoadTimeEnd = 17.0f * 0.04f;
        pAnim = m_pAnimReloadPumpgun;
        if (!pAnim)
            pAnim = m_pAnimReloadRevolver;
        break;
    case WT_SHOTGUN:
        pAnim = m_pAnimReloadShotgun;
        if (!pAnim)
            pAnim = m_pAnimReloadRevolver;
        break;
    case WT_ROCKETLAUNCHER:
        pAnim = m_pAnimReloadRPG;
        if (!pAnim)
            pAnim = m_pAnimReloadRevolver;
        break;
    case WT_GRENADE:
    case WT_MOLOTOV:
        pAnim = 0;
        break;
    default:
        pAnim = m_pAnimReloadRevolver;
        break;
    }
    return pAnim;
}

// 0x001c55c8: ZActionReloadItem::ReloadWeapon (292 bytes)
void ZActionReloadItem::ReloadWeapon(ZItemWeapon *pWeapon, int32 lNumBullets) {
    int32 ammo = m_pActor->GetAmmoFor(pWeapon);
    int32 capacity = pWeapon->GetProjectilesPerMagazine();
    int32 projectiles = pWeapon->GetProjectilesInMagazine();
    int32 total = ammo + projectiles;
    if (total > capacity) {
        total = capacity;
    }
    int32 reloadCount = total - projectiles;
    if (lNumBullets)
        reloadCount = ZMIN(reloadCount, lNumBullets);
    m_pActor->SetAmmoFor(pWeapon, ammo - reloadCount);
    pWeapon->SetProjectilesInMagazine(reloadCount + projectiles);
    pWeapon->SetBulletInChamber(true);
    if (m_fSingleLoadTimeStart == 0.0f && m_fSingleLoadTimeEnd == 0.0f)
        pWeapon->SetState(IS_NORMAL, 0);
}

// 0x001c56ec: ZActionReloadItem::WeaponReloaded (148 bytes)
bool ZActionReloadItem::WeaponReloaded(ZItemWeapon *pWeapon) const {
    if (m_bFinishCycle)
        return true;
    int32 ammo = m_pActor->GetAmmoFor(pWeapon);
    int32 capacity = pWeapon->GetProjectilesPerMagazine();
    int32 loaded = pWeapon->GetProjectilesInMagazine();
    if (!ammo || capacity == loaded)
        return true;
    return false;
}

// 0x001c5780: ZActionReloadItem::SetSingleLoadStartEnd (256 bytes)
void ZActionReloadItem::SetSingleLoadStartEnd() {
    m_fSingleLoadTimeStart = 0.0f;
    m_fSingleLoadTimeEnd = 0.0f;
    if (m_pCurrentReloadAnim) {
        int32 startFrame = Animation::manager->GetFrameFromMetaValue(m_pCurrentReloadAnim->m_MetaDataOffset, META_ReloadSingleStart, 0);
        int32 endFrame = Animation::manager->GetFrameFromMetaValue(m_pCurrentReloadAnim->m_MetaDataOffset, META_ReloadSingleEnd, 0);
        if (startFrame != -1 && endFrame != -1) {
            float fFrameScale = 25.0f / m_pCurrentReloadAnim->m_RealFPS;
            startFrame = static_cast<int32>(startFrame * fFrameScale);
            endFrame = static_cast<int32>(endFrame * fFrameScale);
            m_fSingleLoadTimeEnd = endFrame * 0.04f;
            m_fSingleLoadTimeStart = startFrame * 0.04f;
        }
    }
}

// 0x001c5880: ZActionReloadItem::Execute (340 bytes)
bool ZActionReloadItem::Execute() {
    static const float fReloadDelay = 0.0f;
    if (!m_pHand)
        return false;
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(m_pHand->GetItem());
    if (!pWeapon || !m_pActor)
        return false;
    pWeapon->SetState(IS_NORMAL, 0);
    m_fReloadStartTime = g_pSysInterface->FrameTime + fReloadDelay;
    m_fCycleTime = fReloadDelay;
    if (!m_pCurrentReloadAnim) {
        m_pCurrentReloadAnim = GetReloadAnim(pWeapon->GetWeaponTemplate());
    } else {
        m_fSingleLoadTimeStart = fReloadDelay;
    }
    m_pActor->SendCommand(g_pEngineData->RegisterZMsg("Reload", 0, 0, 0), 0, 0);
    m_bFinishInNextCycle = false;
    m_bFinishCycle = false;
    SetSingleLoadStartEnd();
    return WeaponReloaded(pWeapon) == false;
}

// 0x001c59d4: ZActionReloadItem::Update (936 bytes)
bool ZActionReloadItem::Update() {
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(m_pHand->GetItem());
    if (!pWeapon)
        return false;
    if (!m_pCurrentReloadAnim) {
        pWeapon->SetState(IS_EXTRA1, 0);
        ReloadWeapon(pWeapon, 0);
        return false;
    }
    V1 fTime = g_pSysInterface->FrameTime;
    if (fTime < m_fReloadStartTime)
        return true;
    pWeapon->SetState(IS_EXTRA1, 0);
    int32 lNrFrames = m_pCurrentReloadAnim->m_Frames - 1;
    if (m_pCurrentReloadAnim->m_RealFPS != 25)
        lNrFrames = static_cast<int32>(lNrFrames * (25.0f / m_pCurrentReloadAnim->m_RealFPS));
    V1 fTimePrc = 0.0f;
    if (lNrFrames != 0) {
        if (m_fSingleLoadTimeStart != 0.0f) {
            if (fTime - m_fReloadStartTime < m_fSingleLoadTimeStart) {
                fTimePrc = (fTime - m_fReloadStartTime) / (static_cast<float>(lNrFrames) * 0.04f);
            } else {
                m_fCycleTime += g_pSysInterface->DeltaFrameTime;
                if (!WeaponReloaded(pWeapon)) {
                    V1 fCycleLen = m_fSingleLoadTimeEnd - m_fSingleLoadTimeStart;
                    if (fCycleLen < m_fCycleTime) {
                        ReloadWeapon(pWeapon, pWeapon->GetNumOfBulletsPerReloadCycle());
                        if (!WeaponReloaded(pWeapon)) {
                            if (m_bFinishInNextCycle)
                                m_bFinishCycle = true;
                            static_cast<ZHM3ItemWeapon *>(pWeapon)->SetShellAnimFrameNr(m_fSingleLoadTimeStart * 25.0f);
                            static_cast<ZHM3ItemWeapon *>(pWeapon)->PlayReloadSound(m_fSingleLoadTimeStart);
                            fTimePrc = m_fSingleLoadTimeStart / (static_cast<float>(lNrFrames) * 0.04f);
                        } else {
                            fTimePrc = (m_fCycleTime + m_fSingleLoadTimeStart) / (static_cast<float>(lNrFrames) * 0.04f);
                        }
                        m_fCycleTime = 0.0f;
                    } else {
                        fTimePrc = (m_fCycleTime + m_fSingleLoadTimeStart) / (static_cast<float>(lNrFrames) * 0.04f);
                    }
                } else {
                    fTimePrc = (m_fCycleTime + m_fSingleLoadTimeEnd) / (static_cast<float>(lNrFrames) * 0.04f);
                    if (fTimePrc > 1.0f) {
                        pWeapon->SetState(IS_NORMAL, 0);
                        return false;
                    }
                }
            }
        } else {
            fTimePrc = (fTime - m_fReloadStartTime) / (static_cast<float>(lNrFrames) * 0.04f);
            if (fTimePrc > 1.0f) {
                ReloadWeapon(pWeapon, 0);
                return false;
            }
        }
    }
    if (m_pActor->ShowReloadAnim(pWeapon)) {
        uint32 animCon = ANIMCON_CustomBlend | ANIMCON_Priority2;
        if (m_bMirrorAnim)
            animCon = ANIMCON_Mirror | ANIMCON_CustomBlend | ANIMCON_Priority2;
        m_pActor->SetBoneFrameBlend(m_pCurrentReloadAnim, fTimePrc, 0.08f, false, animCon);
    }
    m_pActor->SetAimInPosition(false);
    return true;
}

// 0x001c5d7c: ZActionReloadItem::Terminate (156 bytes)
void ZActionReloadItem::Terminate() {
    m_pActor->SendCommand(g_pEngineData->RegisterZMsg("ReloadDone", 0, 0, 0), 0, 0);
    ZItem *pItem = m_pHand->GetItem();
    if (pItem) {
        pItem->SetState(IS_NORMAL, 0);
    }
}

// 0x001c5e18: ZActionReloadItem::LoadSave (420 bytes)
void ZActionReloadItem::LoadSave(ISerializerStream &stream, bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pGeom = m_pActor;
    stream.Exchange("pGeom", pGeom);
    m_pActor = static_cast<ZLNKWHANDS *>(pGeom);
    SaveLnkActionHand(stream, saving, m_pActor, &m_pHand);
    stream.Exchange("m_pAnimReloadRevolver", m_pAnimReloadRevolver);
    stream.Exchange("m_pAnimReloadPistol", m_pAnimReloadPistol);
    stream.Exchange("m_pAnimReloadSubMachineGun", m_pAnimReloadSubMachineGun);
    stream.Exchange("m_pAnimReloadRifle", m_pAnimReloadRifle);
    stream.Exchange("m_pAnimReloadPumpgun", m_pAnimReloadPumpgun);
    stream.Exchange("m_pAnimReloadShotgun", m_pAnimReloadShotgun);
    stream.Exchange("m_pAnimReloadRPG", m_pAnimReloadRPG);
    stream.Exchange("m_pCurrentReloadAnim", m_pCurrentReloadAnim);
    stream.Exchange("m_fReloadStartTime", m_fReloadStartTime);
    stream.Exchange("m_fCycleTime", m_fCycleTime);
    stream.Exchange("m_fSingleLoadTimeStart", m_fSingleLoadTimeStart);
    stream.Exchange("m_fSingleLoadTimeEnd", m_fSingleLoadTimeEnd);
    stream.Exchange("m_bMirrorAnim", m_bMirrorAnim);
    stream.Exchange("m_bFinishInNextCycle", m_bFinishInNextCycle);
    stream.Exchange("m_bFinishCycle", m_bFinishCycle);
}

// 0x001c5fbc: ZActionChamberItem::ZActionChamberItem (68 bytes)
ZActionChamberItem::ZActionChamberItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimChamberGun, Header *pAnimChamberRifle, Header *pAnimChamberShotgun, Header *pAnimChamberPumpgun, Header *pAnimChamberRPG, Header *pAnimChamberGrenade) : ZLnkAction(lActionId), m_pActor(pActor), m_pHand(pHand), m_pAnimChamberGun(pAnimChamberGun), m_pAnimChamberRifle(pAnimChamberRifle), m_pAnimChamberPumpgun(pAnimChamberPumpgun), m_pAnimChamberShotgun(pAnimChamberShotgun), m_pAnimChamberRPG(pAnimChamberRPG), m_pAnimChamberGrenade(pAnimChamberGrenade), m_pCurrentChamberAnim(0) {
}

// 0x001c6000: ZActionChamberItem::GetChamberAnim (128 bytes)
Header *ZActionChamberItem::GetChamberAnim(ZItemTemplateWeapon *pWeaponTemplate) {
    switch (pWeaponTemplate->GetWeaponType()) {
    case WT_PISTOL:
    case WT_REVOLVER:
    case WT_SUBMACHINEGUN:
        return m_pAnimChamberGun;
    case WT_MACHINEGUN:
    case WT_RIFLE:
        return m_pAnimChamberRifle;
    case WT_PUMPGUN:
        return m_pAnimChamberPumpgun;
    case WT_SHOTGUN:
        return m_pAnimChamberShotgun;
    case WT_ROCKETLAUNCHER:
        return m_pAnimChamberRPG;
    case WT_GRENADE:
        return m_pAnimChamberGrenade;
    default:
        return m_pAnimChamberGun;
    }
}

// 0x001c6080: ZActionChamberItem::ChamberWeapon (156 bytes)
void ZActionChamberItem::ChamberWeapon(ZItemWeapon *pWeapon) {
    pWeapon->SetBulletInChamber(true);
    pWeapon->SetState(IS_NORMAL, 0);
    m_pActor->SendCommand(g_pEngineData->RegisterZMsg("ChamberDone", 0, 0, 0), 0, 0);
}

// 0x001c611c: ZActionChamberItem::Execute (152 bytes)
bool ZActionChamberItem::Execute() {
    static const float fChamberDelay = 0.3f;
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(m_pHand->GetItem());
    TIMETYPE tChamberStartTime = g_pSysInterface->FrameTime + TIMETYPE(fChamberDelay);
    m_fChamberStartTime = tChamberStartTime;
    m_pCurrentChamberAnim = GetChamberAnim(pWeapon->GetWeaponTemplate());
    return true;
}

// 0x001c61b4: ZActionChamberItem::Update (404 bytes)
bool ZActionChamberItem::Update() {
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(m_pHand->GetItem());
    if (!pWeapon)
        return false;
    if (!m_pCurrentChamberAnim) {
        pWeapon->SetState(IS_EXTRA2, 0);
        ChamberWeapon(pWeapon);
        return false;
    }
    V1 fTime = g_pSysInterface->FrameTime;
    if (fTime < m_fChamberStartTime)
        return true;
    pWeapon->SetState(IS_EXTRA2, 0);
    int32 lNrFrames = m_pCurrentChamberAnim->m_Frames - 1;
    V1 fTimePrc = 0.0f;
    if (lNrFrames != 0) {
        fTimePrc = (fTime - m_fChamberStartTime) / (static_cast<float>(lNrFrames) * 0.04f);
        if (fTimePrc > 1.0f) {
            ChamberWeapon(pWeapon);
            return false;
        }
    }
    if (m_pActor->ShowChamberAnim(pWeapon)) {
        m_pActor->SetBoneFrameBlend(m_pCurrentChamberAnim, fTimePrc, m_pCurrentChamberAnim->m_BlendFrames * 0.04f, false, ANIMCON_Priority2);
    }
    m_pActor->SetAimInPosition(false);
    return true;
}

// 0x001c6348: ZActionChamberItem::LoadSave (280 bytes)
void ZActionChamberItem::LoadSave(ISerializerStream &stream, bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pGeom = m_pActor;
    stream.Exchange("pActor", pGeom);
    m_pActor = static_cast<ZLNKWHANDS *>(pGeom);
    SaveLnkActionHand(stream, saving, m_pActor, &m_pHand);
    stream.Exchange("m_pAnimChamberGun", m_pAnimChamberGun);
    stream.Exchange("m_pAnimChamberRifle", m_pAnimChamberRifle);
    stream.Exchange("m_pAnimChamberPumpgun", m_pAnimChamberPumpgun);
    stream.Exchange("m_pAnimChamberShotgun", m_pAnimChamberShotgun);
    stream.Exchange("m_pAnimChamberRPG", m_pAnimChamberRPG);
    stream.Exchange("m_pAnimChamberGrenade", m_pAnimChamberGrenade);
    stream.Exchange("m_pCurrentChamberAnim", m_pCurrentChamberAnim);
    stream.Exchange("m_fChamberStartTime", m_fChamberStartTime);
}

// 0x00444d2c: ISerializerStream::Exchange<Animation::Header*> (96 bytes)
template <> void ISerializerStream::Exchange<Animation::Header *>(const char *name, Animation::Header *&data) {
    ZToken token = GetToken(name);
    ZREFConverter<Animation::Header> converter(data);
    ExchangeREF(token, converter);
}

// 0x00444d8c: ZActionGetItem::~ZActionGetItem (16 bytes)

// 0x00444d9c: ZActionGetItem::~ZActionGetItem (44 bytes)

// 0x00444e04: ZActionPickupItem::~ZActionPickupItem (16 bytes)

// 0x00444e14: ZActionPickupItem::~ZActionPickupItem (44 bytes)

// 0x00444e40: ZActionDropItem::~ZActionDropItem (16 bytes)

// 0x00444e50: ZActionDropItem::~ZActionDropItem (44 bytes)

// 0x00444e7c: ZActionSwapItems::~ZActionSwapItems (16 bytes)

// 0x00444e8c: ZActionSwapItems::~ZActionSwapItems (44 bytes)

// 0x00444ef4: ZActionChamberItem::~ZActionChamberItem (16 bytes)
ZActionChamberItem::~ZActionChamberItem() {}

// 0x00444f04: ZActionChamberItem::~ZActionChamberItem (44 bytes)

// 0x00444f30: ZActionGetItem::AnimEnd (20 bytes)
bool ZActionGetItem::AnimEnd(ActiveAnimation *pBoneAnim) {
    return pBoneAnim->sequenceId == m_SequenceID;
}

// 0x00444f44: ZActionGetItem::Name (12 bytes)
const char *ZActionGetItem::Name() const {
    return "ZActionGetItem";
}

// 0x00444f50: ZActionGetItem::SupportsLoadSave (136 bytes)
bool ZActionGetItem::SupportsLoadSave() const {
    return (GetActionId() == LNKACTION_GetItem || GetActionId() == LNKACTION_GetItemAlt) && !strcmp(Name(), "ZActionGetItem");
}

// 0x00444fd8: ZActionPutItem::Name (12 bytes)
const char *ZActionPutItem::Name() const {
    return "ZActionPutItem";
}

// 0x00444fe4: ZActionPutItem::SupportsLoadSave (136 bytes)
bool ZActionPutItem::SupportsLoadSave() const {
    return (GetActionId() == LNKACTION_PutItem || GetActionId() == LNKACTION_PutItemAlt) && !strcmp(Name(), "ZActionPutItem");
}

// 0x0044506c: ZActionPickupItem::Name (12 bytes)
const char *ZActionPickupItem::Name() const {
    return "ZActionPickupItem";
}

// 0x00445078: ZActionPickupItem::SupportsLoadSave (136 bytes)
bool ZActionPickupItem::SupportsLoadSave() const {
    return (GetActionId() == LNKACTION_PickupItem || GetActionId() == LNKACTION_PickupItemAlt) && !strcmp(Name(), "ZActionPickupItem");
}

// 0x00445100: ZActionDropItem::Name (12 bytes)
const char *ZActionDropItem::Name() const {
    return "ZActionDropItem";
}

// 0x0044510c: ZActionDropItem::SupportsLoadSave (136 bytes)
bool ZActionDropItem::SupportsLoadSave() const {
    return (GetActionId() == LNKACTION_DropItem || GetActionId() == LNKACTION_DropItemAlt) && !strcmp(Name(), "ZActionDropItem");
}

// 0x00445194: ZActionSwapItems::Name (12 bytes)
const char *ZActionSwapItems::Name() const {
    return "ZActionSwapItem";
}

// 0x004451a0: ZActionSwapItems::SupportsLoadSave (108 bytes)
bool ZActionSwapItems::SupportsLoadSave() const {
    return GetActionId() == LNKACTION_SwapItems && !strcmp(Name(), "ZActionSwapItem");
}

// 0x0044520c: ZActionReloadItem::Name (12 bytes)
const char *ZActionReloadItem::Name() const {
    return "ZActionReloadItem";
}

// 0x00445218: ZActionReloadItem::GetStartTime (8 bytes)
float ZActionReloadItem::GetStartTime() const {
    return m_fReloadStartTime;
}

// 0x00445220: ZActionReloadItem::GetHand (8 bytes)
ZIKHAND *ZActionReloadItem::GetHand() const {
    return m_pHand;
}

// 0x00445228: ZActionReloadItem::GetActor (8 bytes)
ZLNKWHANDS *ZActionReloadItem::GetActor() {
    return m_pActor;
}

// 0x00445230: ZActionReloadItem::SupportsLoadSave (108 bytes)
bool ZActionReloadItem::SupportsLoadSave() const {
    return GetActionId() == LNKACTION_ReloadItem && !strcmp(Name(), "ZActionReloadItem");
}

// 0x0044529c: ZActionChamberItem::Name (12 bytes)
const char *ZActionChamberItem::Name() const {
    return "ZActionChamberItem";
}

// 0x004452a8: ZActionChamberItem::SupportsLoadSave (136 bytes)
bool ZActionChamberItem::SupportsLoadSave() const {
    return (GetActionId() == LNKACTION_ChamberItem || GetActionId() == LNKACTION_ChamberItemAlt) && !strcmp(Name(), "ZActionChamberItem");
}

// 0x00445330: ISerializerStream::ZREFConverter<Animation::Header>::GetRef (28 bytes)
template <> uint32 ISerializerStream::ZREFConverter<Animation::Header>::GetRef() const {
    return m_Object->GetRef();
}

// 0x0044534c: ISerializerStream::ZREFConverter<Animation::Header>::SetRef (48 bytes)
template <> void ISerializerStream::ZREFConverter<Animation::Header>::SetRef(uint32 ref) const {
    m_Object = Animation::Header::RefToPtr(ref);
}

