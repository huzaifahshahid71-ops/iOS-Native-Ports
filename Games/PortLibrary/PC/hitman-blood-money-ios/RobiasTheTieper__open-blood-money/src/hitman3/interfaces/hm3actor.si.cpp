#include "hitman3/interfaces/hm3actor.si.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/geomsextend/zlnkwhandsactions.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/ingamemap.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/pathfinder4/pf4interface.h"
#include "engine/pathfinder4/tracker.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/animation/animation.h"
#include "engine/geomsbase/zroom.h"
#include "hitman3/background/lightswitch.h"
#include "hitman3/background/inventory.h"
#include "hitman3/background/FriskBox.h"
#include "hitman3/characters/zhitman3actions.h"
#include "engine/ScriptInterfaces/zscevent.h"
#include "engine/zstdlib/zmath.h"

static inline ZHM3Actor *RefToHM3Actor(REF ref) {
    return static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(ref));
}

static inline ZOSD *GetOSD() {
    return GetHM3GameData()->GetOSD();
}

static inline void SetScriptUBAnimLoop(ZHM3Actor *pActor, bool bLoop) {
    pActor->ZActor::flags.bits.m_bScriptUBAnimLoop = bLoop;
}

static inline ZHM3Item *RefToHM3Item(REF ref) {
    return static_cast<ZHM3Item *>(ZGEOM::RefToPtr(ref));
}

// 0x00407e20: GetZHM3Actor (100 bytes)
ZHM3Actor *GetZHM3Actor(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (!pActor)
        return 0;
    return (IsGeomType<ZHM3Actor>(pActor)) ? pActor : 0;
}

// 0x00407e84: Zhm3Actor__Setblinking (48 bytes)
void Zhm3Actor__Setblinking(REF Ref, unsigned char enable) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->m_bBlinkingDisabled = !enable;
}

// 0x00407eb4: Zhm3Actor__Initmapicon (52 bytes)
void Zhm3Actor__Initmapicon(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->InitMapIcon(false);
}

// 0x00407ee8: Zhm3Actor__Forceshowmapicon (52 bytes)
void Zhm3Actor__Forceshowmapicon(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->InitMapIcon(true);
}

// 0x00407f1c: Zhm3Actor__Die (44 bytes)
void Zhm3Actor__Die(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->hitmanTrackingFlags.bits.m_bPreFrameUpdateDie = true;
}

// 0x00407f48: Zhm3Actor__Initializehitpoints (64 bytes)
void Zhm3Actor__Initializehitpoints(REF Ref, int hp) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->InitializeHitpoints(hp);
}

// 0x00407f88: Zhm3Actor__Sethitpoints (64 bytes)
void Zhm3Actor__Sethitpoints(REF Ref, float hp) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->SetHitpoints(hp);
}

// 0x00407fc8: Zhm3Actor__Setcharactertype (44 bytes)
void Zhm3Actor__Setcharactertype(REF Ref, eCharacterType eType) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->m_eCharacterType = eType;
}

// 0x00407ff4: Zhm3Actor__Getcharactertype (44 bytes)
eCharacterType Zhm3Actor__Getcharactertype(REF Ref, REF rActor) {
    ZHM3Actor *pActor = RefToHM3Actor(rActor);
    if (pActor)
        return pActor->m_eCharacterType;
    return eCharacterType_Enemy;
}

// 0x00408020: Zhm3Actor__Changemapiconandcharactertype (188 bytes)
void Zhm3Actor__Changemapiconandcharactertype(REF Ref, eCharacterType eType, unsigned char bForceDead) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        pActor->m_eCharacterType = eType;
        if (GetHM3GameData()->GetIngameMap()) {
            SIconInstance *pIcon = GetHM3GameData()->GetIngameMap()->GetIcon(Ref);
            if (pIcon) {
                if (pActor->IsDead() || bForceDead)
                    pIcon->iIconIndex = pActor->GetDeadIcon();
                else
                    pIcon->iIconIndex = pActor->GetNormalIcon();
            }
        }
    }
}

// 0x004080dc: Zhm3Actor__Removefrommap (132 bytes)
void Zhm3Actor__Removefrommap(REF Ref) {
    char szDebugText[128];
    if (GetHM3GameData()->GetIngameMap()) {
        SIconInstance *pIcon = GetHM3GameData()->GetIngameMap()->GetIcon(Ref);
        if (pIcon)
            GetHM3GameData()->GetIngameMap()->RemoveIcon(pIcon);
        else
            GetZHM3Actor(Ref);
    }
}

// 0x00408160: Zhm3Actor__Gethitpoints (56 bytes)
float Zhm3Actor__Gethitpoints(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    float hitpoints = 0.0f;
    if (pActor)
        hitpoints = pActor->GetHitpoints();
    return hitpoints;
}

// 0x00408198: Zhm3Actor__Takedamage (68 bytes)
float Zhm3Actor__Takedamage(REF Ref, float hp) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    float damage = 0.0f;
    if (pActor)
        damage = pActor->TakeDamage(hp);
    return damage;
}

// 0x004081dc: Zhm3Actor__Setleavebloodtrail (72 bytes)
void Zhm3Actor__Setleavebloodtrail(REF Ref, unsigned char b) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->flags.bits.m_bLeaveBloodTrail = b;
}

// 0x00408224: Zhm3Actor__Setvisionrangesandfovs (132 bytes)
void Zhm3Actor__Setvisionrangesandfovs(REF Ref, float relaxedrange, float relaxedfov, float alertrange, float alertfov) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        pActor->m_fAlertVisionRange = alertrange;
        pActor->m_fAlertFOV = alertfov;
        pActor->m_fRelaxedVisionRange = relaxedrange;
        pActor->m_fRelaxedFOV = relaxedfov;
        pActor->SetVisionRangeAndFOV(relaxedrange, relaxedfov);
    }
}

// 0x004082a8: Zhm3Actor__Setvisionrangeandfov (84 bytes)
void Zhm3Actor__Setvisionrangeandfov(REF Ref, float range, float fov) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->SetVisionRangeAndFOV(range, fov);
}

// 0x004082fc: Zhm3Actor__Setmood (88 bytes)
void Zhm3Actor__Setmood(REF Ref, eMood mood, float weight) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->SetMood(mood, weight);
}

// 0x00408354: Zhm3Actor__Gettension (40 bytes)
float Zhm3Actor__Gettension(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return pActor->m_fTension;
    return 0.0f;
}

// 0x0040837c: Zhm3Actor__Settension (96 bytes)
void Zhm3Actor__Settension(REF Ref, eInterestlevel l) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        pActor->SetTension(l);
        ZOSD *pOSD = GetOSD();
        if (pOSD)
            pOSD->SetTension(l);
    }
}

// 0x004083dc: Zhm3Actor__Increasetension (136 bytes)
void Zhm3Actor__Increasetension(REF Ref, eInterestlevel l, float t) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        pActor->m_fTension += t;
        if (pActor->m_fTension > 100.0f)
            pActor->m_fTension = 100.0f;
        ZOSD *pOSD = GetOSD();
        if (pOSD)
            pOSD->IncreaseTension(l, t);
    }
}

// 0x00408464: Zhm3Actor__Releasetension (88 bytes)
void Zhm3Actor__Releasetension(REF Ref, eInterestlevel l) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        pActor->m_bDecayTension = true;
        ZOSD *pOSD = GetOSD();
        if (pOSD)
            pOSD->ReleaseTension(l);
    }
}

// 0x004084bc: Zhm3Actor__Getmaxneed (64 bytes)
eNeed Zhm3Actor__Getmaxneed(REF Ref, float min) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return pActor->GetMaxNeed(min);
    return eNeed_NONE;
}

// 0x004084fc: Zhm3Actor__Setneed (84 bytes)
void Zhm3Actor__Setneed(REF Ref, eNeed need, float t) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->SetNeed(need, t);
}

// 0x00408550: Zhm3Actor__Setneedtime (84 bytes)
void Zhm3Actor__Setneedtime(REF Ref, eNeed need, float t) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->SetNeedTime(need, t);
}

// 0x004085a4: Zhm3Actor__Getneed (68 bytes)
float Zhm3Actor__Getneed(REF Ref, eNeed need) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return pActor->GetNeed(need);
    return 0.0f;
}

// 0x004085e8: Zhm3Actor__Lockubanim (68 bytes)
void Zhm3Actor__Lockubanim(REF Ref, unsigned char bLock) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->flags.bits.m_bLockUbAnim = bLock;
}

// 0x0040862c: Zhm3Actor__Enableubholdanims (40 bytes)
void Zhm3Actor__Enableubholdanims(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->m_bUBHoldAnimsEnabled = true;
}

// 0x00408654: Zhm3Actor__Disableubholdanims (36 bytes)
void Zhm3Actor__Disableubholdanims(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->m_bUBHoldAnimsEnabled = false;
}

// 0x00408678: Zhm3Actor__Enableubholdanim (44 bytes)
unsigned char Zhm3Actor__Enableubholdanim(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return pActor->m_bUBHoldAnimsEnabled;
    return 0;
}

// 0x004086a4: Zhm3Actor__Isubanimlocked (48 bytes)
unsigned char Zhm3Actor__Isubanimlocked(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return pActor->flags.bits.m_bLockUbAnim ? 1 : 0;
    return 0;
}

// 0x004086d4: Zhm3Actor__Setscriptubanim (116 bytes)
int Zhm3Actor__Setscriptubanim(REF Ref, anim ubAnimvhIndex) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZAnimVariationHandle hAnim;
        hAnim.iIndex = ubAnimvhIndex;
        Animation::Header *pAnim = pActor->GetAnimHeaderFromVariation(hAnim);
        if (pAnim) {
            pActor->SetScriptUBAnim(pAnim, true);
            return 1;
        }
    }
    return 0;
}

// 0x00408748: Zhm3Actor__Resetscriptubanim (76 bytes)
void Zhm3Actor__Resetscriptubanim(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        pActor->flags.bits.m_bLockUbAnim = false;
        pActor->SetScriptUBAnim(0, false);
    }
}

// 0x00408794: Zhm3Actor__Playscriptubanim (148 bytes)
int Zhm3Actor__Playscriptubanim(REF Ref, anim ubAnimvhIndex, unsigned char bMirror) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZAnimVariationHandle hAnim;
        hAnim.iIndex = ubAnimvhIndex;
        Animation::Header *pAnim = pActor->GetAnimHeaderFromVariation(hAnim);
        if (pAnim) {
            int result = pActor->SetScriptUBAnimToPlay(pAnim, 1.0f, bMirror != 0);
            SetScriptUBAnimLoop(pActor, false);
            return result;
        }
    }
    return 0;
}

// 0x00408828: Zhm3Actor__Playscriptubanimloop (156 bytes)
int Zhm3Actor__Playscriptubanimloop(REF Ref, anim ubAnimvhIndex, unsigned char bMirror) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZAnimVariationHandle hAnim;
        hAnim.iIndex = ubAnimvhIndex;
        Animation::Header *pAnim = pActor->GetAnimHeaderFromVariation(hAnim);
        if (pAnim) {
            int result = pActor->SetScriptUBAnimToPlay(pAnim, 1.0f, bMirror != 0);
            SetScriptUBAnimLoop(pActor, true);
            return result;
        }
    }
    return 0;
}

// 0x004088c4: Zhm3Actor__Stopscriptubanimplay (48 bytes)
int Zhm3Actor__Stopscriptubanimplay(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return pActor->StopScriptUBAnimPlay();
    return 0;
}

// 0x004088f4: Zhm3Actor__Hasrunningubanim (52 bytes)
unsigned char Zhm3Actor__Hasrunningubanim(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return pActor->HasRunningUBAnim();
    return false;
}

// 0x00408928: Zhm3Actor__Setweapontemplate (132 bytes)
void Zhm3Actor__Setweapontemplate(REF Ref, REF rWeapon) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor && pActor->GetWeaponTemplate() != rWeapon) {
        pActor->SetWeaponTemplate(rWeapon);
        pActor->ResetWeapon();
        pActor->CreateWeapon();
    }
}

// 0x004089ac: Zhm3Actor__Getweapontemplate (60 bytes)
REF Zhm3Actor__Getweapontemplate(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return pActor->GetWeaponTemplate();
    return 0;
}

// 0x004089e8: Zhm3Actor__Setweapon (64 bytes)
void Zhm3Actor__Setweapon(REF Ref, REF rWeapon) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->SetWeapon(rWeapon);
}

// 0x00408a28: Zhm3Actor__Resetweapon (48 bytes)
void Zhm3Actor__Resetweapon(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->ResetWeapon();
}

// 0x00408a58: Zhm3Actor__Getweapon (60 bytes)
REF Zhm3Actor__Getweapon(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return pActor->GetWeapon();
    return 0;
}

// 0x00408a94: Zhm3Actor__Setammoinweapon (136 bytes)
void Zhm3Actor__Setammoinweapon(REF Ref, int nShots) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(pActor->GetWeapon()));
        if (pWeapon && nShots <= pWeapon->GetProjectilesPerMagazine())
            pWeapon->SetProjectilesInMagazine(nShots);
    }
}

// 0x00408b1c: Zhm3Actor__Pullweapon (156 bytes)
void Zhm3Actor__Pullweapon(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        if (pActor->CurrentLnkActionId()) {
            if (pActor->CurrentLnkActionId() == LNKACTION_GetItemAlt)
                return;
            pActor->RemoveCurrentLnkAction();
        }
        REF rWeapon = pActor->CreateWeapon();
        if (rWeapon)
            pActor->ActivateItem(rWeapon, LNKACTION_GetItemAlt);
    }
}

// 0x00408bb8: Zhm3Actor__Ownsownweapon (168 bytes)
unsigned char Zhm3Actor__Ownsownweapon(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZItem *pWeapon = static_cast<ZItem *>(ZGEOM::RefToPtr(pActor->GetWeapon()));
        if (pWeapon && IsGeomType<ZItem>(pWeapon))
            return pWeapon->GetItemOwner() == pActor;
    }
    return 0;
}

// 0x00408c60: Zhm3Actor__Isweapondrawn (52 bytes)
unsigned char Zhm3Actor__Isweapondrawn(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return pActor->IsWeaponDrawn();
    return 0;
}

// 0x00408c94: Zhm3Actor__Currentweaponcanbeholstered (56 bytes)
unsigned char Zhm3Actor__Currentweaponcanbeholstered(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    unsigned char canHolster = 0;
    if (pActor)
        canHolster = pActor->CanHolsterWeapon();
    return canHolster;
}

// 0x00408ccc: Zhm3Actor__Holsterweapon (140 bytes)
unsigned char Zhm3Actor__Holsterweapon(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (!pActor)
        return false;
    if (pActor->CurrentLnkActionId()) {
        if (pActor->CurrentLnkActionId() == LNKACTION_PutItemAlt)
            return true;
        pActor->RemoveCurrentLnkAction();
    }
    return pActor->HolsterWeapon();
}

// 0x00408d58: Zhm3Actor__Isholdingitem (120 bytes)
unsigned char Zhm3Actor__Isholdingitem(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        unsigned char bHolding = false;
        if (pActor->GetRHandItem() || pActor->GetLHandItem())
            bHolding = true;
        return bHolding;
    }
    return false;
}

// 0x00408dd0: Zhm3Actor__Hasfreehand (120 bytes)
unsigned char Zhm3Actor__Hasfreehand(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        unsigned char bFree = false;
        if (!pActor->GetRHandItem() || !pActor->GetLHandItem())
            bFree = true;
        return bFree;
    }
    return false;
}

// 0x00408e48: Zhm3Actor__Islinkactionrunning (64 bytes)
unsigned char Zhm3Actor__Islinkactionrunning(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return pActor->CurrentLnkActionId() != 0;
    return false;
}

// 0x00408e88: Zhm3Actor__Putiteminrightpocket (152 bytes)
void Zhm3Actor__Putiteminrightpocket(REF Ref, REF rItem) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor && rItem) {
        if (pActor->CurrentLnkActionId()) {
            if (pActor->CurrentLnkActionId() == LNKACTION_PutItemAlt)
                return;
            pActor->RemoveCurrentLnkAction();
        }
        pActor->ConcealItem(rItem, true);
    }
}

// 0x00408f20: Zhm3Actor__Putiteminleftpocket (152 bytes)
void Zhm3Actor__Putiteminleftpocket(REF Ref, REF rItem) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor && rItem) {
        if (pActor->CurrentLnkActionId()) {
            if (pActor->CurrentLnkActionId() == LNKACTION_PutItem)
                return;
            pActor->RemoveCurrentLnkAction();
        }
        pActor->ConcealItem(rItem, false);
    }
}

// 0x00408fb8: Zhm3Actor__Pullitemfromrightpocket (176 bytes)
unsigned char Zhm3Actor__Pullitemfromrightpocket(REF Ref, REF rItem) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        if (pActor->CurrentLnkActionId()) {
            if (pActor->CurrentLnkActionId() == LNKACTION_GetItemAlt)
                return 1;
            pActor->RemoveCurrentLnkAction();
        }
        if (!rItem)
            return 0;
        return pActor->ActivateItem(rItem, LNKACTION_GetItemAlt);
    }
    return 1;
}

// 0x00409068: Zhm3Actor__Pullitemfromleftpocket (176 bytes)
unsigned char Zhm3Actor__Pullitemfromleftpocket(REF Ref, REF rItem) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        if (pActor->CurrentLnkActionId()) {
            if (pActor->CurrentLnkActionId() == LNKACTION_GetItem)
                return 1;
            pActor->RemoveCurrentLnkAction();
        }
        if (!rItem)
            return 0;
        return pActor->ActivateItem(rItem, LNKACTION_GetItem);
    }
    return 1;
}

// 0x00409118: Zhm3Actor__Setisholdingshootableiteml (72 bytes)
void Zhm3Actor__Setisholdingshootableiteml(REF Ref, unsigned char b) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->flags2.bits.m_bIsHoldingShootableItemL = b;
}

// 0x00409160: Zhm3Actor__Setisholdingshootableitemr (72 bytes)
void Zhm3Actor__Setisholdingshootableitemr(REF Ref, unsigned char b) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->flags2.bits.m_bIsHoldingShootableItemR = b;
}

// 0x004091a8: Zhm3Actor__Makeitemvisible (224 bytes)
void Zhm3Actor__Makeitemvisible(REF Ref, REF rItem) {
    if (!GetZHM3Actor(Ref))
        return;
    ZGEOM *pObject = ZGEOM::RefToPtr(rItem);
    if (!pObject)
        return;
    if (IsGeomType<ZHM3ItemWeapon>(pObject)
        || IsGeomType<ZHM3ItemContainer>(pObject)
        || IsGeomType<ZHM3Item>(pObject))
        ZCheckVisible::m_pCheckVisible->UpdateSeeableItem(static_cast<ZItem *>(pObject));
}

// 0x00409288: Zhm3Actor__Makeiteminvisible (224 bytes)
void Zhm3Actor__Makeiteminvisible(REF Ref, REF rItem) {
    if (!GetZHM3Actor(Ref))
        return;
    ZGEOM *pObject = ZGEOM::RefToPtr(rItem);
    if (!pObject)
        return;
    if (IsGeomType<ZHM3ItemWeapon>(pObject)
        || IsGeomType<ZHM3ItemContainer>(pObject)
        || IsGeomType<ZHM3Item>(pObject))
        ZCheckVisible::m_pCheckVisible->RemoveSeeableItem(static_cast<ZItem *>(pObject));
}

// 0x00409368: Zhm3Actor__Makeactorvisible (60 bytes)
unsigned char Zhm3Actor__Makeactorvisible(REF Ref, REF rActor) {
    ZHM3Actor *pActor = GetZHM3Actor(rActor);
    if (!pActor)
        return false;
    ZCheckVisible::m_pCheckVisible->UpdateSeeableActor(pActor);
    return true;
}

// 0x004093a4: Zhm3Actor__Makeactorinvisible (60 bytes)
unsigned char Zhm3Actor__Makeactorinvisible(REF Ref, REF rActor) {
    ZHM3Actor *pActor = GetZHM3Actor(rActor);
    if (!pActor)
        return false;
    ZCheckVisible::m_pCheckVisible->RemoveSeeableActor(pActor);
    return true;
}

// 0x004093e0: Zhm3Actor__Removedecal (32 bytes)
void Zhm3Actor__Removedecal(REF Ref, int id) {
    ZCheckVisible::m_pCheckVisible->RemoveSeeable(id);
}

// 0x00409400: Zhm3Actor__Setvisibletypes (72 bytes)
int Zhm3Actor__Setvisibletypes(REF Ref, int lVisibleTypes) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return ZCheckVisible::m_pCheckVisible->SetVisibleTypes(pActor, lVisibleTypes);
    return 0;
}

// 0x00409448: Zhm3Actor__Getvisibletypes (56 bytes)
int Zhm3Actor__Getvisibletypes(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return ZCheckVisible::m_pCheckVisible->GetVisibleTypes(pActor);
    return 0;
}

// 0x00409480: Zhm3Actor__Setseerblind (76 bytes)
void Zhm3Actor__Setseerblind(REF Ref, unsigned char b) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        ZCheckVisible::m_pCheckVisible->SetSeerBlind(pActor, b != 0);
}

// 0x004094cc: Zhm3Actor__Disablevision (60 bytes)
unsigned char Zhm3Actor__Disablevision(REF Ref, REF rActor) {
    ZHM3Actor *pActor = GetZHM3Actor(rActor);
    if (!pActor)
        return false;
    ZCheckVisible::m_pCheckVisible->RemoveSeer(pActor);
    return true;
}

// 0x00409508: Zhm3Actor__Enablevision (64 bytes)
unsigned char Zhm3Actor__Enablevision(REF Ref, REF rActor) {
    ZHM3Actor *pActor = GetZHM3Actor(rActor);
    if (!pActor)
        return false;
    ZCheckVisible::m_pCheckVisible->AddSeer(pActor, 0xffff);
    return true;
}

// 0x00409548: Zhm3Actor__Disablepickupclothes (52 bytes)
void Zhm3Actor__Disablepickupclothes(REF Ref, REF rActor) {
    ZHM3Actor *pActor = GetZHM3Actor(rActor);
    if (pActor)
        pActor->DisablePickupClothes();
}

// 0x0040957c: Zhm3Actor__Enablepickupclothes (52 bytes)
void Zhm3Actor__Enablepickupclothes(REF Ref, REF rActor) {
    ZHM3Actor *pActor = GetZHM3Actor(rActor);
    if (pActor)
        pActor->EnablePickupClothes();
}

// 0x004095b0: Zhm3Actor__Getvisibleprojectileweapons (352 bytes)
int Zhm3Actor__Getvisibleprojectileweapons(REF Ref, REF &array, int capacity, REF rInvalidWeapon) {
    ZHM3Actor *pHM3Actor = GetZHM3Actor(Ref);
    if (!pHM3Actor)
        return 0;
    ZGEOM *pGeoms[10];
    int n = ZCheckVisible::m_pCheckVisible->GetVisibleSeeables(pHM3Actor, pGeoms, 10, SEEABLE_Item);
    int indx = 0;
    for (int i = 0; i < n; i++) {
        if (indx < capacity && pGeoms[i] && IsGeomType<ZHM3ItemWeapon>(pGeoms[i])) {
            ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(pGeoms[i]);
            ZHM3ItemTemplateWeapon *pTemplate = ZHM3ItemTool::GetHM3ItemTemplateWeapon(pWeapon);
            if (pTemplate->CanFireProjectiles() && pWeapon->GetProjectilesInMagazine() >= 2) {
                REF r = pGeoms[i]->GetRef();
                if (r != rInvalidWeapon) {
                    (&array)[indx] = r;
                    indx++;
                }
            }
        }
        if (indx == capacity)
            break;
    }
    return indx;
}

// 0x00409710: Zhm3Actor__Isitemedible (124 bytes)
unsigned char Zhm3Actor__Isitemedible(REF Ref, REF rItem) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rItem);
    if (!pObject)
        return 0;
    if (!IsGeomType<ZHM3Item>(pObject))
        return 0;
    return static_cast<ZHM3ItemTemplate *>(static_cast<ZItem *>(pObject)->GetItemTemplate())->IsEdible();
}

// 0x0040978c: Zhm3Actor__Isitemdrinkable (124 bytes)
unsigned char Zhm3Actor__Isitemdrinkable(REF Ref, REF rItem) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rItem);
    if (!pObject)
        return 0;
    if (!IsGeomType<ZHM3Item>(pObject))
        return 0;
    return static_cast<ZHM3ItemTemplate *>(static_cast<ZItem *>(pObject)->GetItemTemplate())->IsDrinkable();
}

// 0x00409808: Zhm3Actor__Getitemnumbitestotal (72 bytes)
int Zhm3Actor__Getitemnumbitestotal(REF Ref, REF rItem) {
    ZHM3Item *pItem = RefToHM3Item(rItem);
    if (pItem) {
        ZHM3ItemTemplate *pTemplate = static_cast<ZHM3ItemTemplate *>(pItem->GetItemTemplate());
        if (pTemplate)
            return pTemplate->GetNumBites();
    }
    return 0;
}

// 0x00409850: Zhm3Actor__Getitemnumbites (48 bytes)
int Zhm3Actor__Getitemnumbites(REF Ref, REF rItem) {
    ZHM3Item *pItem = RefToHM3Item(rItem);
    if (pItem)
        return pItem->GetNumBites();
    return 0;
}

// 0x00409880: Zhm3Actor__Removeitembite (416 bytes)
int Zhm3Actor__Removeitembite(REF Ref, REF rItem) {
    ZHM3Item *pItem = RefToHM3Item(rItem);
    if (pItem) {
        uint32 iNumBitesRemoved = pItem->RemoveBite();
        uint32 iNumBitesLeft = 0;
        uint32 iItemTemplateNumBites = 0;
        ZHM3ItemTemplate *pItemTemplate = static_cast<ZHM3ItemTemplate *>(pItem->GetItemTemplate());
        if (pItemTemplate) {
            iItemTemplateNumBites = pItemTemplate->GetNumBites();
            iNumBitesLeft = iItemTemplateNumBites - iNumBitesRemoved;
        }
        if (pItemTemplate->IsEdible() || pItemTemplate->IsDrinkable()) {
            if (iItemTemplateNumBites == 0)
                return iNumBitesLeft;
            switch (iNumBitesLeft) {
            case 0:
                if (pItemTemplate->IsEdible()) {
                    ZHM3Actor *pHM3Actor = GetZHM3Actor(Ref);
                    if (pHM3Actor) {
                        pHM3Actor->AttachLHandItem(0);
                        pItem->SetState(IS_HIDE, 0);
                        pItem->EnablePickup(false);
                    }
                }
                return 0;
            case 1: {
                ZHM3Actor *pHM3Actor = GetZHM3Actor(Ref);
                if (pHM3Actor) {
                    pHM3Actor->AttachLHandItem(0);
                    pItem->SetState(IS_EXTRA2, 0);
                    pHM3Actor->AttachLHandItem(rItem);
                }
                break;
            }
            default: {
                ZHM3Actor *pHM3Actor = GetZHM3Actor(Ref);
                if (pHM3Actor) {
                    pHM3Actor->AttachLHandItem(0);
                    pItem->SetState(IS_EXTRA1, 0);
                    pHM3Actor->AttachLHandItem(rItem);
                }
                break;
            }
            }
        }
        return iNumBitesLeft;
    }
    return 0;
}

// 0x00409a20: Zhm3Actor__Restoreitembites (68 bytes)
void Zhm3Actor__Restoreitembites(REF Ref, REF rItem, int iNumBites) {
    ZHM3Item *pItem = RefToHM3Item(rItem);
    if (pItem)
        pItem->RestoreBites(iNumBites);
}

// 0x00409a64: Zhm3Actor__Getiteminfectiontype (80 bytes)
int Zhm3Actor__Getiteminfectiontype(REF Ref, REF rItem) {
    ZHM3Item *pItem = RefToHM3Item(rItem);
    if (pItem) {
        uint32 properties = pItem->GetItemProperties();
        if ((properties & ePoisonInfected) == ePoisonInfected)
            return POISON;
        if (properties & eAnasteticInfected)
            return ANASTETIC;
        if (properties & eAphrodiciacInfected)
            return APHRODICIAC;
    }
    return UNKNOWN;
}

// 0x00409ab4: Zhm3Actor__Aimweaponatgeom (168 bytes)
void Zhm3Actor__Aimweaponatgeom(REF Ref, REF rGeom, float aimTime) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        float p0[3] = { 0.0f, 0.0f, 0.0f };
        if (rGeom)
            pActor->SetAimTarget(rGeom, p0, aimTime, 0, Animation::Neck);
        else
            pActor->RemoveAimTarget(0.0f, 0);
    }
}

// 0x00409b5c: Zhm3Actor__Aimweaponatpos (124 bytes)
void Zhm3Actor__Aimweaponatpos(REF Ref, v3 vPos, float aimTime) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        float vFloatPos[3];
        zmath::vset(vFloatPos, vPos.x, vPos.y, vPos.z);
        pActor->SetAimTarget(vFloatPos, aimTime, 0);
    }
}

// 0x00409bd8: Zhm3Actor__Fireweapon (204 bytes)
void Zhm3Actor__Fireweapon(REF Ref, unsigned char aim, float precision, unsigned char bWantSoundEvents) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman && pHitman->IsInCutsequence())
        return;
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor && pActor->GetRHandWeapon())
        pActor->FireWeapon(pActor->GetWeapon(), aim != 0, precision, bWantSoundEvents != 0);
}

// 0x00409ca4: Zhm3Actor__Playfireweaponsound (120 bytes)
void Zhm3Actor__Playfireweaponsound(REF Ref, REF rWeapon) {
    if (rWeapon) {
        ZGEOM *pWeapon = ZGEOM::RefToPtr(rWeapon);
        if (IsGeomType<ZHM3ItemWeapon>(pWeapon))
            static_cast<ZHM3ItemWeapon *>(pWeapon)->PlaySound(ZItemTemplateWeapon::eShot, eAudioEvent_SHOT);
    }
}

// 0x00409d1c: Zhm3Actor__M12_Albinofireweapon (152 bytes)
void Zhm3Actor__M12_Albinofireweapon(REF Ref, unsigned char aim, float precision, unsigned char bWantSoundEvents) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor && pActor->GetRHandWeapon())
        pActor->FireWeapon(pActor->GetWeapon(), aim != 0, precision, bWantSoundEvents != 0);
}

// 0x00409db4: Zhm3Actor__Triggerweaponpush (116 bytes)
unsigned char Zhm3Actor__Triggerweaponpush(REF Ref, REF rWeapon) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZItem *pWeapon = static_cast<ZItem *>(ZGEOM::RefToPtr(rWeapon));
        if (pWeapon) {
            ZItemTemplate *pTemplate = pWeapon->GetItemTemplate();
            if (pTemplate)
                return pActor->TriggerWeaponPush(static_cast<ZHM3ItemTemplateWeapon *>(pTemplate));
        }
    }
    return 0;
}

// 0x00409e28: Zhm3Actor__Isaiminposition (52 bytes)
unsigned char Zhm3Actor__Isaiminposition(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    bool bAimInPosition = false;
    if (pActor)
        bAimInPosition = pActor->IsAimInPosition();
    return bAimInPosition;
}

// 0x00409e5c: Zhm3Actor__Isaimingattarget (116 bytes)
unsigned char Zhm3Actor__Isaimingattarget(REF Ref, REF rTarget, float precision, REF &rColiRef, v3 &vColiPos) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    unsigned char aiming = 0;
    if (pActor && rTarget)
        aiming = pActor->IsAimingAtTarget(rTarget, precision, rColiRef, &vColiPos.x);
    return aiming;
}

// 0x00409ed0: Zhm3Actor__Reloadweapon (72 bytes)
unsigned char Zhm3Actor__Reloadweapon(REF Ref, unsigned char forceReload) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    unsigned char reloaded = 0;
    if (pActor)
        reloaded = pActor->ReloadWeapon(forceReload);
    return reloaded;
}

// 0x00409f18: Zhm3Actor__Numberofshotsleft (144 bytes)
int Zhm3Actor__Numberofshotsleft(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(pActor->GetWeapon()));
        if (IsGeomType<ZItemWeapon>(pWeapon))
            return pWeapon->GetProjectilesInMagazine();
    }
    return 0;
}

// 0x00409fa8: Zhm3Actor__Isbodyknownandunchanged (64 bytes)
unsigned char Zhm3Actor__Isbodyknownandunchanged(REF Ref, REF rBody) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    return pActor ? pActor->IsBodyKnownAndUnchanged(rBody) : 1;
}

// 0x00409fe8: Zhm3Actor__Registerdeadbody (64 bytes)
void Zhm3Actor__Registerdeadbody(REF Ref, REF rBody) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->RegisterDeadBody(rBody);
}

// 0x0040a028: Zhm3Actor__Isobjectvisible (92 bytes)
unsigned char Zhm3Actor__Isobjectvisible(REF Ref, REF rObj) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    unsigned char bVisible = 0;
    if (pActor && rObj) {
        ZCheckVisible *pCheckVisible = ZCheckVisible::m_pCheckVisible;
        bVisible = pCheckVisible->IsObjectVisibleToSeer(pActor, ZGEOM::RefToPtr(rObj));
    }
    return bVisible;
}

// 0x0040a084: Zhm3Actor__Objectisinfront (116 bytes)
unsigned char Zhm3Actor__Objectisinfront(REF Ref, REF rObj) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (!pActor)
        return 0;
    float vObjectInActorSpace[3];
    ZGEOM::RefToPtr(rObj)->GetWorldPosition(vObjectInActorSpace);
    pActor->GetLocalPoint(vObjectInActorSpace);
    return vObjectInActorSpace[2] <= 0.0f;
}

// 0x0040a0f8: Zhm3Actor__Chkcolibeforeactor (412 bytes)
float Zhm3Actor__Chkcolibeforeactor(REF Ref, float fDist, float fLength, v3 &colipoint) {
    ZHM3Actor *pHM3Actor = GetZHM3Actor(Ref);
    M33 m0;
    V3 vActorDir;
    V3 v0;
    V3 vStart;
    if (!pHM3Actor)
        return 0.0f;
    vsetzero(v0);
    mreset(m0);
    pHM3Actor->GetRootTM(m0, v0);
    v3copy(vActorDir, m0);
    vscalar(vActorDir, -fDist);
    vStart[0] = v0[0] + vActorDir[0];
    vStart[1] = v0[1] + vActorDir[1] + fLength;
    vStart[2] = v0[2] + vActorDir[2];
    COLI Coli;
    Coli.m_bBothSides = true;
    v3copy(Coli.lp, vStart);
    zmath::vset(Coli.ln, 0.0f, -(fLength + 10.0f), 0.0f);
    if (g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_All | COLIMASK_Background | COLIMASK_NoWalk | COLIMASK_Sight, -1, true, false)) {
        colipoint.x = Coli.cp[0];
        colipoint.y = Coli.cp[1];
        colipoint.z = Coli.cp[2];
        return Coli.cp[1] - v0[1];
    }
    colipoint.x = 0.0f;
    colipoint.y = 0.0f;
    colipoint.z = -fDist;
    pHM3Actor->GetRootPoint(&colipoint.x);
    return 0.0f;
}

// 0x0040a294: Zhm3Actor__Isitemininventory (96 bytes)
REF Zhm3Actor__Isitemininventory(REF Ref, const char *sTemplateName) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        CInventory *pInventory = static_cast<CInventory *>(pActor->FindEvent("Inventory"));
        if (pInventory)
            return pInventory->IsItemTypeInInventory(sTemplateName);
    }
    return 0;
}

// 0x0040a2f4: Zhm3Actor__Additemtoinventory (104 bytes)
unsigned char Zhm3Actor__Additemtoinventory(REF Ref, REF rItem) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (!pActor)
        return 0;
    CInventory *pInventory = static_cast<CInventory *>(pActor->FindEvent("Inventory"));
    if (!pInventory)
        return 0;
    return pInventory->AddItem(rItem) != 0;
}

// 0x0040a35c: Zhm3Actor__Removeitemfrominventory (136 bytes)
unsigned char Zhm3Actor__Removeitemfrominventory(REF Ref, REF rItem) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (!pActor)
        return 0;
    CInventory *pInventory = static_cast<CInventory *>(pActor->FindEvent("Inventory"));
    if (!pInventory)
        return 0;
    pInventory->RemoveItem(rItem);
    bool bInInventory = false;
    pInventory->IsItemInInventory(rItem, &bInInventory);
    return bInInventory;
}

// 0x0040a3e4: Zhm3Actor__Dumpinventorytoground (340 bytes)
void Zhm3Actor__Dumpinventorytoground(REF Ref) {
    ZHM3Actor *pHM3Actor = GetZHM3Actor(Ref);
    if (!pHM3Actor)
        return;
    CInventory *pInventory = static_cast<CInventory *>(pHM3Actor->FindEvent("Inventory"));
    if (!pInventory)
        return;
    const REFTAB *itemList = pInventory->GetInventoryList();
    V3 pos;
    M33 mat;
    pHM3Actor->GetRootTM(mat, pos);
    for (int i = 0; i < itemList->Count(); i++) {
        ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(itemList->GetRefNr(i)));
        pItem->SetRootTM(mat, pos);
        pItem->SetItemOwner(0, pHM3Actor->Parent()->Parent(), true, true);
        pItem->SetState(IS_SHOW, 0);
        pItem->SetState(IS_NORMAL, 0);
    }
}

// 0x0040a538: Zhm3Actor__Undress (248 bytes)
REF Zhm3Actor__Undress(REF Ref) {
    ZHM3Actor *pHM3Actor = GetZHM3Actor(Ref);
    if (!pHM3Actor)
        return 0;
    ZHM3HmAs *pHMAs = static_cast<ZHM3HmAs *>(ZGEOM::RefToPtr(pHM3Actor->GetHitmanAs()));
    if (!pHMAs)
        return 0;
    ZHM3ClothBundle *pClothBundle = pHMAs->GetClothBundle();
    if (!pClothBundle)
        return 0;
    M33 m;
    V3 p;
    ZMSG msg = g_pEngineData->RegisterZMsg("MSG_ChangeNude", 0, 0, 0);
    pHM3Actor->SendCommand(pHM3Actor, msg, 0);
    pHM3Actor->GetRootTM(m, p);
    pClothBundle->PlaceOnLevel(m, p);
    return pClothBundle->GetRef();
}

// 0x0040a630: Zhm3Actor__Dress (216 bytes)
unsigned char Zhm3Actor__Dress(REF Ref, REF rBundle) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (!pActor)
        return 0;
    ZHM3ClothBundle *pClothBundle = static_cast<ZHM3ClothBundle *>(ZGEOM::RefToPtr(rBundle));
    if (!pClothBundle)
        return 0;
    if (!pClothBundle->Active())
        return 0;
    if (!ZGEOM::RefToPtr(pClothBundle->m_rHitmanAs))
        return 0;
    ZMSG msg = g_pEngineData->RegisterZMsg("MSG_ChangeNormalCloth", 0, 0, 0);
    pActor->SendCommand(pActor, msg, 0);
    pClothBundle->RetireFromLevel();
    return 1;
}

// 0x0040a708: Zhm3Actor__Dialoglisten (128 bytes)
void Zhm3Actor__Dialoglisten(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        int32 lType;
        if (g_pSysInterface->FRand(0, 0) < 0.5f)
            lType = 0;
        else
            lType = 1;
        pActor->DialogListen(lType);
    }
}

// 0x0040a788: Zhm3Actor__Dialogtalk (128 bytes)
void Zhm3Actor__Dialogtalk(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        int32 lType;
        if (g_pSysInterface->FRand(0, 0) < 0.5f)
            lType = 0;
        else
            lType = 1;
        pActor->DialogTalk(lType);
    }
}

// 0x0040a808: Zhm3Actor__Throwknifeatref (80 bytes)
void Zhm3Actor__Throwknifeatref(REF Ref, REF rKnife, REF rTarget) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->ThrowKnifeAtRef(rKnife, rTarget);
}

// 0x0040a858: Zhm3Actor__Findsitdowngeom (136 bytes)
unsigned char Zhm3Actor__Findsitdowngeom(REF Ref, v3 &vPos, v3 &vDir, int &iIsBarChair, int iSitDirection, REF rGeom) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        bool bIsBarChair;
        bool bFound = pActor->FindSitDownGeom(&vPos.x, &vDir.x, bIsBarChair, iSitDirection, rGeom);
        iIsBarChair = bIsBarChair;
        return bFound;
    }
    return 0;
}

// 0x0040a8e0: Zhm3Actor__Sitdown (108 bytes)
int Zhm3Actor__Sitdown(REF Ref, anim avhIndexSitdown, unsigned char bMirror) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZAnimVariationHandle hAnim;
        hAnim.iIndex = avhIndexSitdown;
        return pActor->SitDown(pActor->GetAnimHeaderFromVariation(hAnim), bMirror != 0);
    }
    return 0;
}

// 0x0040a94c: Zhm3Actor__Sitdowninstant (108 bytes)
int Zhm3Actor__Sitdowninstant(REF Ref, anim avhIndexSitdown, unsigned char bMirror) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZAnimVariationHandle hAnim;
        hAnim.iIndex = avhIndexSitdown;
        return pActor->SitDownInstant(pActor->GetAnimHeaderFromVariation(hAnim), bMirror != 0);
    }
    return 0;
}

// 0x0040a9b8: Zhm3Actor__Movechairifapplicable (108 bytes)
unsigned char Zhm3Actor__Movechairifapplicable(REF Ref, anim avhIndex, unsigned char bReset) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZAnimVariationHandle hAnim;
        hAnim.iIndex = avhIndex;
        return pActor->StartActionMoveChairIfApplicable(pActor->GetAnimHeaderFromVariation(hAnim), bReset != 0);
    }
    return false;
}

// 0x0040aa24: Zhm3Actor__Movechair (100 bytes)
void Zhm3Actor__Movechair(REF Ref, anim avhIndex, unsigned char bReset) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZAnimVariationHandle hAnim;
        hAnim.iIndex = avhIndex;
        pActor->StartActionMoveChair(pActor->GetAnimHeaderFromVariation(hAnim), bReset != 0);
    }
}

// 0x0040aa88: Zhm3Actor__Situp (48 bytes)
void Zhm3Actor__Situp(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->SitUp();
}

// 0x0040aab8: Zhm3Actor__Findliedowngeom (100 bytes)
unsigned char Zhm3Actor__Findliedowngeom(REF Ref, v3 &vPos, v3 &vDir, unsigned char bFromLeft) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    return pActor ? pActor->FindLieDownGeom(&vPos.x, &vDir.x, bFromLeft) : 0;
}

// 0x0040ab1c: Zhm3Actor__Liedown (68 bytes)
int Zhm3Actor__Liedown(REF Ref, unsigned char bFromLeft) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (!pActor)
        return 0;
    return pActor->LieDown(bFromLeft);
}

// 0x0040ab60: Zhm3Actor__Findlightswitch (48 bytes)
REF Zhm3Actor__Findlightswitch(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (!pActor)
        return 0;
    return pActor->FindLightSwitch();
}

// 0x0040ab90: Zhm3Actor__Togglelightswitch (188 bytes)
void Zhm3Actor__Togglelightswitch(REF Ref, REF rSwitch, unsigned char bOn) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    ZGEOM *pGeom = ZGEOM::RefToPtr(rSwitch);
    if (pActor && pGeom) {
        if (bOn)
            pGeom->SendCommand(g_pEngineData->RegisterZMsg("ToggleOn", 0, 0, 0), 0, pActor);
        else
            pGeom->SendCommand(g_pEngineData->RegisterZMsg("ToggleOff", 0, 0, 0), 0, pActor);
    }
}

// 0x0040ac4c: Zhm3Actor__Getlightswitchstate (80 bytes)
unsigned char Zhm3Actor__Getlightswitchstate(REF Ref, REF rSwitch) {
    unsigned char bState = 1;
    ZGEOM *pObject = ZGEOM::RefToPtr(rSwitch);
    if (pObject) {
        ZLightSwitch *pSwitch = static_cast<ZLightSwitch *>(pObject->FindEvent("LightSwitch"));
        if (pSwitch)
            bState = pSwitch->GetState();
    }
    return bState;
}

// 0x0040ac9c: Zhm3Actor__Getbodyposition (44 bytes)
int Zhm3Actor__Getbodyposition(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        return pActor->m_eBodyPosition;
    return ZHM3Actor::eUnknown;
}

// 0x0040acc8: Zhm3Actor__Setbodyposition (44 bytes)
void Zhm3Actor__Setbodyposition(REF Ref, int iBodyPosition) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->m_eBodyPosition = static_cast<ZHM3Actor::EActorBodyPosition>(iBodyPosition);
}

// 0x0040acf4: Zhm3Actor__Setbodypositionunknown (40 bytes)
void Zhm3Actor__Setbodypositionunknown(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->m_eBodyPosition = ZHM3Actor::eUnknown;
}

// 0x0040ad1c: Zhm3Actor__Setbodypositionnormal (36 bytes)
void Zhm3Actor__Setbodypositionnormal(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->m_eBodyPosition = ZHM3Actor::eNormal;
}

// 0x0040ad40: Zhm3Actor__Sethmescort (108 bytes)
void Zhm3Actor__Sethmescort(REF Ref, REF rEscort) {
    if (IsGeomType<ZHM3Actor>(ZGEOM::RefToPtr(rEscort)))
        GetHM3GameData()->GetHitman()->m_pEscort = RefToHM3Actor(rEscort);
}

// 0x0040adac: Zhm3Actor__Gethmescort (36 bytes)
REF Zhm3Actor__Gethmescort(REF Ref) {
    return GetHM3GameData()->GetHitman()->m_pEscort->GetRef();
}

// 0x0040add0: Zhm3Actor__Playsound (136 bytes)
void Zhm3Actor__Playsound(REF Ref, eAudioEvent eEvent) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZGROUP *pGroup = pActor->m_pBaseGeom->ParentGroup();
        float vPosition[3];
        float mOrientation[3];
        mOrientation[2] = 1.0f;
        vreset(vPosition);
        mOrientation[0] = 0.0f;
        mOrientation[1] = 0.0f;
        pGroup->AddSound3d(mOrientation, vPosition, 0, eEvent, Ref, 0);
    }
}

// 0x0040ae58: Zhm3Actor__Isweaponallowed (376 bytes)
unsigned char Zhm3Actor__Isweaponallowed(REF Ref, REF rWeaponTemplate) {
    ZHM3HmAs *pHMAs = GetHM3GameData()->GetHitman()->m_pCurrentSuit;
    if (!pHMAs)
        return 0;
    REFTAB *pAllowedWeapons = &pHMAs->GetWeaponsAllowed();
    if (!pAllowedWeapons)
        return 0;
    if (pAllowedWeapons->Count()) {
        RefRun RRun;
        pAllowedWeapons->RunInitNxtRef(&RRun);
        for (REF rAllowedWeapon = pAllowedWeapons->RunNxtRef(&RRun); RRun._RunPtr;
            rAllowedWeapon = pAllowedWeapons->RunNxtRef(&RRun)) {
            ZGEOM *pAllowedWeapon = ZGEOM::RefToPtr(rAllowedWeapon);
            if (pAllowedWeapon) {
                if (IsGeomType<ZHM3ItemWeapon>(pAllowedWeapon)
                    || IsGeomType<ZHM3ItemTemplateWeapon>(pAllowedWeapon)) {
                    ZHM3ItemTemplateWeapon *pAWTemplate;
                    if (IsGeomType<ZHM3ItemWeapon>(pAllowedWeapon))
                        pAWTemplate = static_cast<ZHM3ItemWeapon *>(pAllowedWeapon)->GetHM3WeaponTemplate();
                    else
                        pAWTemplate = static_cast<ZHM3ItemTemplateWeapon *>(pAllowedWeapon);
                    if (!pAWTemplate)
                        return 0;
                    if (rWeaponTemplate == pAWTemplate->GetRef())
                        return 1;
                }
            }
        }
    }
    return 0;
}

// 0x0040afd0: Zhm3Actor__Isweaponfoundathitman (716 bytes)
unsigned char Zhm3Actor__Isweaponfoundathitman(REF Ref) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(
        ZGEOM::RefToPtr(GetHM3GameData()->GetGuardsFriskBox(Ref)));
    bool bRet = false;
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        bool bHandled = false;
        bRet = pLevelControl->IsWeaponFoundAtHitman(bHandled);
        if (bHandled)
            return bRet;
    }
    ZHitman3 *pHM = GetHM3GameData()->GetHitman();
    REFTAB *pInventory = pHM->GetInventory();
    ZHM3ItemContainer *pContainer;
    if (pInventory && pInventory->Count()) {
        RefRun RRun;
        REF rWeapon;
        pInventory->RunInitNxtRef(&RRun);
        for (rWeapon = pInventory->RunNxtRef(&RRun); RRun._RunPtr;
            rWeapon = pInventory->RunNxtRef(&RRun)) {
            ZGEOM *pWeapon = ZGEOM::RefToPtr(rWeapon);
            if (!pWeapon)
                continue;
            if (!IsGeomType<ZHM3ItemWeapon>(pWeapon))
                continue;
            ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(
                static_cast<ZItem *>(pWeapon)->GetItemTemplate());
            if (pTemplate) {
                EHM3ItemType ItemType = pTemplate->GetHM3ItemType();
                if (ItemType == eHM3CC_FiberWire_01 || ItemType == eHM3CC_Syringe_Anastetic_01
                    || ItemType == eHM3CC_Syringe_Laxative_01 || ItemType == eHM3CC_Syringe_Poison_01
                    || ItemType == eHM3RemoteBomb || ItemType == eHM3RemoteControl
                    || ItemType == eHM3CC_Syringe_HeartAttack_01 || ItemType == eHM3CC_Syringe_Antidote_01
                    || ItemType == eHM3NoType)
                    continue;
                if (Zhm3Actor__Isweaponallowed(Ref, pTemplate->GetRef()))
                    continue;
                if (pFriskBox && pFriskBox->IsIgnoredWeapon(rWeapon))
                    continue;
                if (!static_cast<ZHM3ItemWeapon *>(pWeapon)->IsDetectable())
                    continue;
                bRet = true;
                break;
            }
        }
        if (!bRet && pHM->IsCarryingSuitcase(true)) {
            pContainer = static_cast<ZHM3ItemContainer *>(pHM->GetLHandItem());
            if (pContainer->IsDetectable()) {
                const REFTAB *pCItems = pContainer->GetContainedItems();
                if (pCItems && pCItems->Count()) {
                    ZHM3ItemWeapon *pItem = static_cast<ZHM3ItemWeapon *>(ZGEOM::RefToPtr(pCItems->GetRefNr(0)));
                    if (pItem) {
                        bRet = pItem->IsDetectable() != 0;
                    }
                }
            }
        }
    }
    return bRet;
}

// 0x0040b29c: Zhm3Actor__Transferhitmanweaponstoactor (1020 bytes)
REF Zhm3Actor__Transferhitmanweaponstoactor(REF Ref) {
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        bool bHandled = false;
        pLevelControl->TransferHitmanWeaponsToActor(Ref, bHandled);
        if (bHandled)
            return 0;
    }
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(
        ZGEOM::RefToPtr(GetHM3GameData()->GetGuardsFriskBox(Ref)));
    ZHM3Actor *pHM3Actor = GetZHM3Actor(Ref);
    if (!pHM3Actor)
        return 0;
    ZHitman3 *pHM = GetHM3GameData()->GetHitman();
    ZEventBase *pEvent = pHM3Actor->FindEvent("Inventory");
    if (!pEvent)
        pHM3Actor->AddEvent("ZGEOM_Inventory");
    REFTAB rWeaponsNotToRemoveFromHM(5, 0);
    ZMSG msgAddItemToInventory = g_pEngineData->RegisterZMsg("MSG_ADDITEMTOINVENTORY", 0, 0, 0);
    REFTAB *pHMInventory = pHM->GetInventory();
    if (pHMInventory && pHMInventory->Count()) {
        RefRun RRun;
        pHMInventory->RunInitNxtRef(&RRun);
        for (REF rItem = pHMInventory->RunNxtRef(&RRun); RRun._RunPtr;
            rItem = pHMInventory->RunNxtRef(&RRun)) {
            ZGEOM *pWeapon = ZGEOM::RefToPtr(rItem);
            if (!pWeapon)
                continue;
            if (!IsGeomType<ZHM3ItemWeapon>(pWeapon))
                continue;
            ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(
                static_cast<ZItem *>(pWeapon)->GetItemTemplate());
            if (!pTemplate)
                continue;
            EHM3ItemType ItemType = pTemplate->GetHM3ItemType();
            bool bTransfer = false;
            if (ItemType != eHM3CC_FiberWire_01 && ItemType != eHM3CC_Syringe_Anastetic_01
                && ItemType != eHM3CC_Syringe_Laxative_01 && ItemType != eHM3CC_Syringe_Poison_01
                && ItemType != eHM3RemoteBomb && ItemType != eHM3RemoteControl
                && ItemType != eHM3CC_Syringe_HeartAttack_01 && ItemType != eHM3CC_Syringe_Antidote_01
                && ItemType != eHM3NoType
                && !Zhm3Actor__Isweaponallowed(Ref, pTemplate->GetRef())
                && (!pFriskBox || !pFriskBox->IsIgnoredWeapon(rItem)))
                bTransfer = static_cast<ZHM3ItemWeapon *>(pWeapon)->IsDetectable() != 0;
            if (bTransfer)
                pHM3Actor->SendCommand(msgAddItemToInventory, reinterpret_cast<void *>(rItem), 0);
            else
                rWeaponsNotToRemoveFromHM.Add(rItem);
        }
    }
    pHM->RemoveWeaponsFromInventory(&rWeaponsNotToRemoveFromHM);
    if (pHM->IsCarryingSuitcase(true)) {
        ZHM3ItemContainer *pContainer = static_cast<ZHM3ItemContainer *>(pHM->GetLHandItem());
        if (pContainer->IsDetectable()) {
            const REFTAB *pCItems = pContainer->GetContainedItems();
            if (pCItems && pCItems->Count()) {
                ZHM3ItemWeapon *pItem = static_cast<ZHM3ItemWeapon *>(
                    ZGEOM::RefToPtr(pCItems->GetRefNr(0)));
                if (pItem && pItem->IsDetectable()) {
                    pHM->StartActionPutDownSuitcase();
                    pFriskBox->AddSuitcase(pContainer->GetRef());
                    return pContainer->GetRef();
                }
            }
        }
    }
    GetHM3GameData()->GetHitman()->PlayTransferWeaponAnim();
    return 0;
}

// 0x0040b698: Zhm3Actor__Isonback (112 bytes)
unsigned char Zhm3Actor__Isonback(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        float mBone[12];
        pActor->GetIKBoneMat(pActor->PelvisBoneIndex(), mBone);
        return mBone[7] > 0.0f;
    }
    return 0;
}

// 0x0040b708: Zhm3Actor__Setneardeath (72 bytes)
void Zhm3Actor__Setneardeath(REF Ref, unsigned char bOnOff) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->flags.bits.m_bNearDeath = bOnOff;
}

// 0x0040b750: Zhm3Actor__Dropbloodstain (48 bytes)
void Zhm3Actor__Dropbloodstain(REF Ref) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->DropBloodStain();
}

// 0x0040b780: Zhm3Actor__Activatebloodspurt (104 bytes)
void Zhm3Actor__Activatebloodspurt(REF Ref, int iBoneId, v3 &vSpurtDir) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor && iBoneId) {
        float spurtDir[3] = { vSpurtDir.x, vSpurtDir.y, vSpurtDir.z };
        pActor->ActivateBloodSpurt(iBoneId, spurtDir, ZHM3Actor::eBloodSpurt);
    }
}

// 0x0040b7e8: Zhm3Actor__Wantbloodstain (68 bytes)
void Zhm3Actor__Wantbloodstain(REF Ref, unsigned char bWantIt) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->WantBloodStain(bWantIt);
}

// 0x0040b82c: Zhm3Actor__Setwantbloodonhit (72 bytes)
void Zhm3Actor__Setwantbloodonhit(REF Ref, unsigned char bWantIt) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor)
        pActor->flags2.bits.m_bWantBloodOnHit = bWantIt;
}

// 0x0040b874: Zhm3Actor__Isactor (88 bytes)
unsigned char Zhm3Actor__Isactor(REF Ref, REF rObj) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rObj);
    bool bIsActor = false;
    if (pGeom)
        bIsActor = IsGeomType<ZHM3Actor>(pGeom);
    return bIsActor;
}

// 0x0040b8cc: Zhm3Actor__Ishitmandraggingactor (68 bytes)
unsigned char Zhm3Actor__Ishitmandraggingactor(REF Ref, REF rObj) {
    ZHM3Actor *pActor = RefToHM3Actor(rObj);
    bool bDragging = false;
    if (pActor)
        bDragging = pActor->m_pDragPerson->GetRef() == GetHM3GameData()->m_rHitman;
    return bDragging;
}

// 0x0040b910: Zhm3Actor__Iswearingclothes (60 bytes)
unsigned char Zhm3Actor__Iswearingclothes(REF Ref, REF rObj) {
    ZHM3Actor *pObj = RefToHM3Actor(rObj);
    if (pObj)
        return pObj->IsWearingClothes();
    return 0;
}

// 0x0040b94c: Zhm3Actor__Getoriginalsuit (60 bytes)
REF Zhm3Actor__Getoriginalsuit(REF Ref, REF rActor) {
    ZHM3Actor *pActor = RefToHM3Actor(rActor);
    if (pActor)
        return pActor->GetHitmanAs();
    return 0;
}

// 0x0040b988: Zhm3Actor__Getflankingpos (80 bytes)
unsigned char Zhm3Actor__Getflankingpos(REF Ref, REF rTarget, eDirection dir, v3 &pos) {
    return GetZHM3Actor(Ref)->GetFlankingPos(rTarget, dir, &pos.x);
}

// 0x0040b9d8: Zhm3Actor__Getbodycheckposdir (84 bytes)
unsigned char Zhm3Actor__Getbodycheckposdir(REF Ref, REF rActor, v3 &pos, v3 &dir) {
    ZHM3Actor *pActor = RefToHM3Actor(rActor);
    return pActor ? pActor->GetBodyCheckPosDir(&pos.x, &dir.x) : 0;
}

// 0x0040ba2c: Zhm3Actor__Getposonpath (104 bytes)
void Zhm3Actor__Getposonpath(REF Ref, REF rActor, float fDist, v3 &pos) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->GetPosOnPath(rActor, fDist, &pos.x);
}

// 0x0040ba94: Zhm3Actor__Blowhitmandisguise (36 bytes)
void Zhm3Actor__Blowhitmandisguise(REF Ref) {
    GetHM3GameData()->GetHitman()->OnActorBlowingHitmansCover(Ref);
}

// 0x0040bab8: Zhm3Actor__Generateaudioevent (136 bytes)
void Zhm3Actor__Generateaudioevent(REF Ref, eAudioEvent AudioEvent) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZGROUP *pGroup = pActor->m_pBaseGeom->ParentGroup();
        float vPosition[3];
        float mOrientation[3];
        mOrientation[2] = 1.0f;
        vreset(vPosition);
        mOrientation[0] = 0.0f;
        mOrientation[1] = 0.0f;
        pGroup->AddSound3d(mOrientation, vPosition, 0, AudioEvent, Ref, 0);
    }
}

// 0x0040bb40: Zhm3Actor__Playactorspeech (676 bytes)
void Zhm3Actor__Playactorspeech(REF Ref, eAudioType type, eAudioEvent ev) {
    if (!g_pSysInterface->m_pSoundDll)
        return;
    ZHM3Actor *pHM3Actor = RefToHM3Actor(Ref);
    if (!pHM3Actor)
        return;
    if (GetHM3GameData()->GetHitman()->IsDead())
        return;
    if (pHM3Actor->flags2.bits.m_bInContainer)
        return;
#if !defined(OPENBLOOD_TARGET_PS2)
    // A pending injury or unconscious-state callback can run after death.
    // Suppress its voice and the sound event heard by nearby NPCs.
    if (pHM3Actor->IsDead() && (type == eAudioType_MOANING || type == eAudioType_PAIN || type == eAudioType_PAINSEVERE || type == eAudioType_SUFFERING))
        return;
#endif
    if (ev)
        Zhm3Actor__Generateaudioevent(Ref, ev);
    bool bValid = true;
    float fTimeAnyRepeat = 0.0f;
    float fTimePhraseRepeat = 0.0f;
    float fTimeActorRepeat = 0.0f;
    switch (type) {
    case eAudioType_DIE:
        fTimeAnyRepeat = 0.0f;
        fTimePhraseRepeat = 0.0f;
        fTimeActorRepeat = 0.0f;
        break;
    case eAudioType_IDLE:
        fTimeAnyRepeat = 2.0f;
        fTimeActorRepeat = 30.0f;
        fTimePhraseRepeat = 180.0f;
        break;
    case eAudioType_PANIC:
        fTimeAnyRepeat = 0.5f;
        fTimeActorRepeat = 5.0f;
        fTimePhraseRepeat = 15.0f;
        break;
    case eAudioType_FRISKSTART:
    case eAudioType_FRISKWEAPONFOUND:
    case eAudioType_FRISKCONFISCATE:
    case eAudioType_FRISKOK:
    case eAudioType_TRESPASS3:
    case eAudioType_TRESPASS2:
    case eAudioType_TRESPASS1:
    case eAudioType_FRISKHMRUNSTHROUGH:
    case eAudioType_FRISKHMWITHGUN1:
    case eAudioType_FRISKHMWITHGUN2:
    case eAudioType_FRISKHMWITHGUN3:
    case eAudioType_FRISKHMWONTSTANDSTILL1:
    case eAudioType_FRISKHMWONTSTANDSTILL2:
    case eAudioType_FRISKHMWONTSTANDSTILL3:
    case eAudioType_FRISKHMWITHGUNAGGRESSIVE1:
    case eAudioType_FRISKHMWITHGUNAGGRESSIVE2:
        fTimeAnyRepeat = 0.0f;
        fTimeActorRepeat = 0.0f;
        fTimePhraseRepeat = 5.0f;
        break;
    case eAudioType_CHATTER:
        fTimeAnyRepeat = 1.0f;
        fTimeActorRepeat = 5.0f;
        fTimePhraseRepeat = 120.0f;
        break;
    default:
    case eAudioType_PICKLOCKWARNING1:
    case eAudioType_PICKLOCKWARNING2:
    case eAudioType_LEAVEDOOR:
    case eAudioType_PUSHSHORT:
        bValid = false;
        break;
    case eAudioType_PAIN:
    case eAudioType_CUTTHROAT:
    case eAudioType_STRANGLE:
    case eAudioType_PUSHED:
    case eAudioType_MOANING:
    case eAudioType_SUFFERING:
    case eAudioType_NOTORIETYRECOGNITION:
    case eAudioType_NOTORIETYATTACK:
    case eAudioType_PAINSEVERE:
        fTimePhraseRepeat = 2.0f;
        break;
    case eAudioType_INTERESTINGSOUND:
    case eAudioType_STRANGESOUND:
    case eAudioType_SUSPICIOUSSOUND:
    case eAudioType_THREATENINGSOUND:
    case eAudioType_STANDDOWNINTERESTING:
    case eAudioType_STANDDOWNSTRANGE:
    case eAudioType_STANDDOWNSUSPICIOUS:
    case eAudioType_BODYLOSTCLOTHES:
    case eAudioType_BODYMOVED:
    case eAudioType_FINDWEAPON:
    case eAudioType_HMNEARBODY:
    case eAudioType_SEEBLOOD:
    case eAudioType_SEEBODY:
    case eAudioType_SEECORPSE:
    case eAudioType_HMTARGETED:
    case eAudioType_HMPICKLOCK:
    case eAudioType_HMSNEAKBY:
    case eAudioType_HMWINDOWWALL:
    case eAudioType_HMATTACKING:
    case eAudioType_HMSWAPINGCLOTHES:
    case eAudioType_HMDRAGMALEBODY:
    case eAudioType_HMDRAGFEMALEBODY:
    case eAudioType_HMHASGUN:
    case eAudioType_RUNFORBACKUP:
    case eAudioType_HMHASNOGUN:
    case eAudioType_LIGHTPLAYCANSEE:
    case eAudioType_LIGHTPLAYCANTSEE:
    case eAudioType_LIGHTPLAYWARNING1:
    case eAudioType_LIGHTPLAYWARNING2:
    case eAudioType_LIGHTPLAYWARNING3:
    case eAudioType_HUMANSHIELDSPOTSHIELD:
    case eAudioType_HUMANSHIELDHELDASSHIELD:
    case eAudioType_SEECORPSEFEMALE:
    case eAudioType_LIFTING:
    case eAudioType_BODYBAGGIN:
    case eAudioType_GUARDFINDBROKENCAMERA:
    case eAudioType_GUARDFINDSUITCASE:
    case eAudioType_HMSTEALSITEM:
    case eAudioType_RADIOCHATTER:
        fTimeAnyRepeat = 1.0f;
        fTimePhraseRepeat = 30.0f;
        fTimeActorRepeat = 3.0f;
        break;
    }
    if (!bValid)
        return;
    if (!GetHM3GameData()->GetLevelControl())
        return;
    if (type == eAudioType_IDLE) {
        ZROOM *pSoundRoom = g_pSysInterface->m_pSoundDll->GetListenerRoom();
        ZROOM *pOwnerRoom = pHM3Actor->m_pBaseGeom->GetOwnerRoom();
        bool bGraph = g_pSysInterface->m_pSoundDll->TestGraph(pSoundRoom->m_lSoundGraphId, pOwnerRoom->m_lSoundGraphId);
        ZGEOM *pListener = g_pSysInterface->m_pSoundDll->GetCameraListener();
        float dist = pHM3Actor->GetDistanceToObject(pListener);
        if (bGraph && dist < 3000.0f) {
        } else {
            return;
        }
    }
    pHM3Actor->PlaySpeechWithFilter(type, 0, fTimeActorRepeat, fTimeAnyRepeat, fTimePhraseRepeat);
}

// 0x0040bde4: Zhm3Actor__Playresourceasspeech (80 bytes)
int Zhm3Actor__Playresourceasspeech(REF Ref, int lResource) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    int iSpeech = 0;
    if (pActor)
        iSpeech = pActor->PlaySpeechResource(lResource, 0);
    return iSpeech;
}

// 0x0040be34: Zhm3Actor__Playlocaleresourceasspeech (132 bytes)
int Zhm3Actor__Playlocaleresourceasspeech(REF Ref, const char *sLocaleId) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (!pActor)
        return 0;
    Resource resource;
    g_pEngineData->m_pLocaleResources->GetResource(sLocaleId, &resource);
    uint32 lSoundResourceId = resource.GetSoundResourceId();
    if (lSoundResourceId)
        return pActor->PlaySpeechResource(lSoundResourceId, 0);
    return 0;
}

// 0x0040beb8: Zhm3Actor__Getlocalesoundresource (52 bytes)
int Zhm3Actor__Getlocalesoundresource(REF Ref, const char *sLocaleId) {
    Resource resource;
    g_pEngineData->m_pLocaleResources->GetResource(sLocaleId, &resource);
    return resource.GetSoundResourceId();
}

// 0x0040beec: Zhm3Actor__Playrandomlocaleresourceasspeech (232 bytes)
int Zhm3Actor__Playrandomlocaleresourceasspeech(REF Ref, const char *sLocaleId) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (!pActor)
        return 0;
    Resource resource;
    int count = g_pEngineData->m_pLocaleResources->GetNumElements(sLocaleId);
    if (!count)
        return 0;
    int index = int(g_pSysInterface->FRand(0, 0) * count);
    g_pEngineData->m_pLocaleResources->GetElementResource(sLocaleId, index, &resource);
    uint32 soundResourceId = resource.GetSoundResourceId();
    if (soundResourceId)
        return pActor->PlaySpeechResource(soundResourceId, 0);
    return 0;
}

// 0x0040bfd4: Zhm3Actor__Isspeechplaying (52 bytes)
unsigned char Zhm3Actor__Isspeechplaying(REF Ref) {
    ZLNKWHANDS *pActor = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(Ref));
    if (pActor)
        return pActor->IsSpeechPlaying();
    return false;
}

// 0x0040c008: Zhm3Actor__Stopspeech (52 bytes)
void Zhm3Actor__Stopspeech(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->StopSpeech(false);
}

// 0x0040c03c: Zhm3Actor__Bite (188 bytes)
void Zhm3Actor__Bite(REF Ref, anim avhIndex, v3 pos, v3 dir, float frame, float damage) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor) {
        ZAnimVariationHandle hAnim;
        hAnim.iIndex = avhIndex;
        pActor->Bite(Animation::ToIndex(pActor->GetAnimHeaderFromVariation(hAnim)), &pos.x, &dir.x, frame, damage);
    }
}

// 0x0040c0f8: Zhm3Actor__Punch (128 bytes)
void Zhm3Actor__Punch(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->Punch(g_pSysInterface->FRand(0, 0) > 0.5f);
}

// 0x0040c178: Zhm3Actor__Stungunattack (52 bytes)
void Zhm3Actor__Stungunattack(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->StunGunAttack();
}

// 0x0040c1ac: Zhm3Actor__Activaterigidbody (56 bytes)
void Zhm3Actor__Activaterigidbody(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->ActivateRigidBody(0);
}

// 0x0040c1e4: Zhm3Actor__Userigidbodyonpush (72 bytes)
void Zhm3Actor__Userigidbodyonpush(REF Ref, unsigned char bOnOff) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->flags.bits.m_bUseRigidBodyOnPush = bOnOff;
}

// 0x0040c22c: Zhm3Actor__Useubragdoll (68 bytes)
void Zhm3Actor__Useubragdoll(REF Ref, unsigned char bOnOff) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->flags.bits.m_bUseUBRagdoll = bOnOff;
}

// 0x0040c270: Zhm3Actor__Dragbody (116 bytes)
void Zhm3Actor__Dragbody(REF Ref, REF rBody) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor) {
        ZHM3Actor *pBody = RefToHM3Actor(rBody);
        if (pBody)
            pBody->DisableDrag(false);
        pActor->DragBody(pBody);
    }
}

// 0x0040c2e4: Zhm3Actor__Actorbeingpushed (52 bytes)
unsigned char Zhm3Actor__Actorbeingpushed(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    return pActor ? pActor->IsBeingPushed() : 0;
}

// 0x0040c318: Zhm3Actor__Isactorbeingkilled (44 bytes)
unsigned char Zhm3Actor__Isactorbeingkilled(REF Ref, REF rActor) {
    ZHM3Actor *pActor = RefToHM3Actor(rActor);
    return pActor ? (pActor->flags.bits.m_bIsBeingKilled ? 1 : 0) : 0;
}

// 0x0040c344: Zhm3Actor__Changeintobodybag (100 bytes)
void Zhm3Actor__Changeintobodybag(REF Ref, REF rBody) {
    ZHM3Actor *pBody = RefToHM3Actor(rBody);
    if (pBody) {
        ZGROUP *pBodyBagGroup = GetHM3GameData()->GetBodyBagGroup();
        if (pBodyBagGroup) {
            pBody->SetBodyBag();
            pBody->ChangeMesh(pBodyBagGroup);
        }
    }
}

// 0x0040c3a8: Zhm3Actor__Isbodybag (48 bytes)
unsigned char Zhm3Actor__Isbodybag(REF Ref, REF rBody) {
    ZHM3Actor *pActor = RefToHM3Actor(rBody);
    return pActor ? (pActor->flags.bits.m_bIsBodyBag ? 1 : 0) : 0;
}

// 0x0040c3d8: Zhm3Actor__Maybebodybagged (48 bytes)
unsigned char Zhm3Actor__Maybebodybagged(REF Ref, REF rBody) {
    ZHM3Actor *pActor = RefToHM3Actor(rBody);
    return pActor ? (pActor->flags.bits.m_bMayBeBodyBagged ? 1 : 0) : 0;
}

// 0x0040c408: Zhm3Actor__Setmaybebodybagged (72 bytes)
void Zhm3Actor__Setmaybebodybagged(REF Ref, unsigned char bOnOff) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->flags.bits.m_bMayBeBodyBagged = bOnOff;
}

// 0x0040c450: Zhm3Actor__Setignorehelprequests (72 bytes)
void Zhm3Actor__Setignorehelprequests(REF Ref, unsigned char bOnOff) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->flags.bits.m_bIgnoreHelpRequest = bOnOff;
}

// 0x0040c498: Zhm3Actor__Setissearching (72 bytes)
void Zhm3Actor__Setissearching(REF Ref, unsigned char bOnOff) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->flags.bits.m_bIsSearching = bOnOff;
}

// 0x0040c4e0: Zhm3Actor__Disabledrag (96 bytes)
void Zhm3Actor__Disabledrag(REF Ref, REF rBody) {
    ZHM3Actor *pBody = RefToHM3Actor(rBody);
    if (pBody) {
        RefToHM3Actor(rBody);
        pBody->DisableDrag(false);
    }
}

// 0x0040c540: Zhm3Actor__Getnumberofavailableragdolls (44 bytes)
int Zhm3Actor__Getnumberofavailableragdolls(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        return pActor->m_pBoneModify->NumberOfAvailableRagdolls();
    return 0;
}

// 0x0040c56c: Zhm3Actor__Setactorspecies (72 bytes)
void Zhm3Actor__Setactorspecies(REF Ref, int i) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor) {
        pActor->m_eActorSpecies = static_cast<EActorSpecies>(i);
        if (i != 0)
            pActor->flags.bits.m_bMayBeBodyBagged = false;
    }
}

// 0x0040c5b4: Zhm3Actor__Sendeventtoactorswithinbox (244 bytes)
void Zhm3Actor__Sendeventtoactorswithinbox(REF Ref, ZSC_EVENT rEvent, REF rBox) {
    ZGEOM *pBox = ZGEOM::RefToPtr(rBox);
    V3 position;
    V3 size;
    M33 matrix;
    ZActor *actors[32];
    pBox->GetRootTM(matrix, position);
    pBox->GetSize(size);
    ZGEOM *pSender = ZGEOM::RefToPtr(Ref);
    uint32 count = ZHM3Actor::GetListOfActorsWithinBox(actors, actors + 32, matrix, position, size);
    for (uint32 i = 0; i < count; ++i) {
        if (actors[i] != pSender)
            actors[i]->SendCommand(rEvent.zmsg, rEvent.pData, 0);
    }
}

// 0x0040c6a8: Zhm3Actor__Playanimwithcamerabone (152 bytes)
int Zhm3Actor__Playanimwithcamerabone(REF Ref, anim avhIndex) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (!pActor)
        return 0;
    ZAnimVariationHandle hAnim;
    hAnim.iIndex = avhIndex;
    int iAnim = Animation::ToIndex(pActor->GetAnimHeaderFromVariation(hAnim));
    if (iAnim == -1)
        return 0;
    return pActor->PlayAnimSegmentWithCameraBone(iAnim, 1, 0.0f, -1.0f, 1.0f);
}

// 0x0040c740: Zhm3Actor__Findclosestcharactertype (708 bytes)
REF Zhm3Actor__Findclosestcharactertype(REF Ref, int charMask, v3 vDir, float maxDistance) {
    ZHM3Actor *pHM3Actor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(Ref));
    if (!pHM3Actor)
        return 0;
    bool bCheckDir = vlen(&vDir.x) > 0.5f;
    if (bCheckDir)
        vnorm(&vDir.x);
    PF4::ZLocation m_MapLocation;
    PF4::ZInterface::ZResult m_aResults[32];
    V3 pos;
    int m_iActorType;
    int m_iNumberOfResults;
    REF rMinDistActor = 0;
    float fMinDist = maxDistance;
    pHM3Actor->GetWorldPosition(pos);
    g_pEngineData->m_pPathfinder4Data->MapLocation(pos, m_MapLocation);
    m_iActorType = g_pEngineData->m_pEntityTracker->ActorType();
    m_iNumberOfResults = g_pEngineData->m_pEntityTracker->GetClosest(m_MapLocation, m_aResults, 32, maxDistance, m_iActorType);
    int types[6] = { 1, 2, 4, 8, 16, 32 };
    for (int i = 0; i < m_iNumberOfResults; i++) {
        if (m_aResults[i].pNode->m_Type != m_iActorType)
            continue;
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(m_aResults[i].pNode->m_Data);
        if (!(types[pActor->m_eCharacterType] & charMask))
            continue;
        if (pActor == pHM3Actor)
            continue;
        if (pActor->GetActorState() != ZActor::ACTORSTATE_AWAKE)
            continue;
        if (pActor->GetTension() < 60.0f) {
            if (pActor->WillIgnoreHelpRequests())
                continue;
            if (bCheckDir) {
                V3 actorDir;
                pActor->GetWorldPosition(actorDir);
                vsub(actorDir, pos);
                vnorm(actorDir);
                if (ZDot(actorDir, &vDir.x) < 0.0f)
                    m_aResults[i].fDistance += maxDistance;
                if (m_aResults[i].fDistance < fMinDist) {
                    rMinDistActor = pActor->GetRef();
                    fMinDist = m_aResults[i].fDistance;
                }
            } else if (m_aResults[i].fDistance < fMinDist) {
                rMinDistActor = pActor->GetRef();
                fMinDist = m_aResults[i].fDistance;
            }
        }
    }
    return rMinDistActor;
}

// 0x0040ca04: Zhm3Actor__Disableragdollanddieanim (44 bytes)
void Zhm3Actor__Disableragdollanddieanim(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->flags2.bits.m_bDieWithoutRagdollOneshot = true;
}

// 0x0040ca30: Zhm3Actor__Dummy (8 bytes)
void Zhm3Actor__Dummy(REF Ref) {}

// 0x0040ca38: Zhm3Actor__Repairutilbox (96 bytes)
void Zhm3Actor__Repairutilbox(REF Ref, REF rUtilBox) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    ZGEOM *pUtilBox = ZGEOM::RefToPtr(rUtilBox);
    if (pUtilBox && pActor)
        pActor->StartActionRepairUtilBox(pUtilBox);
}

// 0x0040ca98: Zhm3Actor__Terminatecurrentlnkaction (52 bytes)
void Zhm3Actor__Terminatecurrentlnkaction(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->RemoveCurrentLnkAction();
}

// 0x0040cacc: Zhm3Actor__Getsecuritydeviceloopingsound (100 bytes)
int Zhm3Actor__Getsecuritydeviceloopingsound(REF Ref, REF rSecurityDevice) {
    if (!rSecurityDevice)
        return 0;
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rSecurityDevice));
    CMetalDetectorAudioDef *pAudioDef = static_cast<CMetalDetectorAudioDef *>(pItem->GetItemTemplate()->FindEvent("MetalDetectorAudioDef"));
    if (!pAudioDef)
        return 0;
    return pAudioDef->GetScannerLoop();
}

// 0x0040cb30: Zhm3Actor__Getsecuritydeviceweaponfoundsound (100 bytes)
int Zhm3Actor__Getsecuritydeviceweaponfoundsound(REF Ref, REF rSecurityDevice) {
    if (!rSecurityDevice)
        return 0;
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rSecurityDevice));
    CMetalDetectorAudioDef *pAudioDef = static_cast<CMetalDetectorAudioDef *>(pItem->GetItemTemplate()->FindEvent("MetalDetectorAudioDef"));
    if (!pAudioDef)
        return 0;
    return pAudioDef->GetWeaponFound();
}

// 0x0040cb94: Zhm3Actor__Activateragdollnextframe (52 bytes)
void Zhm3Actor__Activateragdollnextframe(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->ActivateRagdollNextFrame();
}

// 0x0040cbc8: Zhm3Actor__Activateragdoll (72 bytes)
unsigned char Zhm3Actor__Activateragdoll(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        return pActor->ActivateRagdoll(true, true, false);
    return false;
}

// 0x0040cc10: Zhm3Actor__Hitragdoll (156 bytes)
void Zhm3Actor__Hitragdoll(REF Ref, v3 position, v3 direction, float fForce) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor) {
        float vDirection[3] = { direction.x, direction.y, direction.z };
        float vPosition[3] = { position.x, position.y, position.z };
        pActor->HitRagdoll(vPosition, vDirection, fForce);
    }
}

// 0x0040ccac: Zhm3Actor__Ishitmanvisible (48 bytes)
unsigned char Zhm3Actor__Ishitmanvisible(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    return pActor ? (pActor->flags.bits.m_bHitmanVisible ? 1 : 0) : 0;
}

// 0x0040ccdc: Zhm3Actor__Setignoredisguise (72 bytes)
void Zhm3Actor__Setignoredisguise(REF Ref, unsigned char bValue) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->flags.bits.m_bIgnoreDisguise = bValue;
}

// 0x0040cd24: Zhm3Actor__Isignoredisguise (48 bytes)
unsigned char Zhm3Actor__Isignoredisguise(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    return pActor ? (pActor->flags.bits.m_bIgnoreDisguise ? 1 : 0) : 1;
}

// 0x0040cd54: Zhm3Actor__Canplayanimpf (160 bytes)
unsigned char Zhm3Actor__Canplayanimpf(REF Ref, anim avhIndex, int mode) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (!pActor)
        return 0;
    ZAnimVariationHandle hAnim;
    hAnim.iIndex = avhIndex;
    Animation::Header *pHeader = pActor->GetAnimHeaderFromVariation(hAnim);
    if (Animation::ToIndex(pHeader) < 0)
        return 0;
    if (!pHeader)
        return 0;
    bool bMirror = (mode & ANIMCON_Mirror) != 0;
    return pActor->CanPlayAnimSegmentPF(pHeader, 0.0f, static_cast<float>(pHeader->m_Frames - 1), bMirror);
}

// 0x0040cdf4: Zhm3Actor__Setposdiractor (136 bytes)
void Zhm3Actor__Setposdiractor(REF Ref, v3 &pos, v3 &dir) {
    ZGROUP *pParent = ZGEOM::RefToPtr(Ref)->m_pBaseGeom->ParentGroup();
    if (pParent) {
        M33 mDir;
        float vUp[3];
        zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
        createmat(mDir, &dir.x, vUp);
        static_cast<ZGEOM *>(pParent)->SetRootTM(mDir, &pos.x);
    }
}

// 0x0040ce7c: Zhm3Actor__Calculatestopdistancetoavoidobstacle (52 bytes)
float Zhm3Actor__Calculatestopdistancetoavoidobstacle(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (!pActor)
        return 0.0f;
    return pActor->CalculateStopDistanceToAvoidObstacle();
}

// 0x0040ceb0: Zhm3Actor__Setinterruptable (68 bytes)
void Zhm3Actor__Setinterruptable(REF Ref, unsigned char v) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->SetInterruptable(v);
}

// 0x0040cef4: Zhm3Actor__Positionlock (44 bytes)
void Zhm3Actor__Positionlock(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->ZActor::flags.bits.m_bPositionLock = true;
}

// 0x0040cf20: Zhm3Actor__Positionunlock (48 bytes)
void Zhm3Actor__Positionunlock(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->ZActor::flags.bits.m_bPositionLock = false;
}

// 0x0040cf50: Zhm3Actor__Isanimubanim (92 bytes)
unsigned char Zhm3Actor__Isanimubanim(REF Ref, anim AnimvhIndex) {
    ZHM3Actor *pActor = GetZHM3Actor(Ref);
    if (pActor) {
        ZAnimVariationHandle hAnim;
        hAnim.iIndex = AnimvhIndex;
        Animation::Header *pAnim = pActor->GetAnimHeaderFromVariation(hAnim);
        if (pAnim) {
            if (pAnim->m_OldControl & Animation::OLDCONTROL_UpperBody)
                return true;
        }
    }
    return false;
}

// 0x0040cfac: Zhm3Actor__Getangletoactor2 (84 bytes)
float Zhm3Actor__Getangletoactor2(REF Ref, REF rActor1, REF rActor2) {
    ZGEOM *pActor1 = ZGEOM::RefToPtr(rActor1);
    ZGEOM *pActor2 = ZGEOM::RefToPtr(rActor2);
    float fAngle = 0.0f;
    if (pActor1 && pActor2)
        fAngle = pActor1->GetAngleToObject(rActor2);
    return fAngle;
}

// 0x0040d000: Zhm3Actor__Addmouthemitter (64 bytes)
void Zhm3Actor__Addmouthemitter(REF Ref, REF rEmitter) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->AddMouthEmitter(rEmitter);
}

// 0x0040d040: Zhm3Actor__Removemouthemitter (64 bytes)
void Zhm3Actor__Removemouthemitter(REF Ref, REF rEmitter) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->RemoveMouthEmitter(rEmitter);
}

// 0x0040d080: Zhm3Actor__Onpickupitem (92 bytes)
void Zhm3Actor__Onpickupitem(REF Ref, REF rItem) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->OnPickupItem(static_cast<ZItem *>(ZGEOM::RefToPtr(rItem)));
}

// 0x0040d0dc: Zhm3Actor__Isenteringorleavingelevator (68 bytes)
unsigned char Zhm3Actor__Isenteringorleavingelevator(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor) {
        bool moving = pActor->m_sActorElevatorInfo.bMoving;
        eActorElevatorState state = pActor->m_sActorElevatorInfo.eAEState;
        return moving & ((state == AE_MOVE_INSIDEELEVATOR) | (state == AE_MOVE_OUTSIDEELEVATOR));
    }
    return 0;
}

// 0x0040d120: Zhm3Actor__Isinorusingelevator (88 bytes)
unsigned char Zhm3Actor__Isinorusingelevator(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        return (pActor->IsInElevator() != 0) | (pActor->m_sActorElevatorInfo.eAEState != 0);
    return 0;
}

// 0x0040d178: Zhm3Actor__Isinoutsidelocation (44 bytes)
unsigned char Zhm3Actor__Isinoutsidelocation(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    unsigned char outside = 0;
    if (pActor)
        outside = pActor->m_bIsInOutsideLocation;
    return outside;
}

// 0x0040d1a4: Zhm3Actor__Isinelevator (60 bytes)
REF Zhm3Actor__Isinelevator(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        return pActor->IsInElevator();
    return 0;
}

// 0x0040d1e0: Zhm3Actor__Getelevatorhatchgeom (168 bytes)
REF Zhm3Actor__Getelevatorhatchgeom(REF Ref) {
    REF rHatch = 0;
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor) {
        REF rElevator = pActor->IsInElevator();
        if (rElevator) {
            pActor->SendCommand(rElevator, g_pEngineData->RegisterZMsg("GetHatchGeom", 0, 0, 0), &rHatch);
            return rHatch;
        }
    }
    return 0;
}

// 0x0040d288: Zhm3Actor__Broadcasttoothersinelevator (264 bytes)
void Zhm3Actor__Broadcasttoothersinelevator(REF Ref, REF rElevator, ZSC_EVENT r) {
    ZHM3Actor *pSender = RefToHM3Actor(Ref);
    ZGROUP *pElevator = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rElevator));
    if (!pElevator)
        return;
    if (!pSender)
        return;
    const ZBaseGeom *pBaseGeom = 0;
    pBaseGeom = pElevator->m_pBaseGeom;
    if (!pBaseGeom)
        return;
    do {
        if (pBaseGeom) {
            if (IsGeomType<ZHM3Actor>(pBaseGeom)) {
                if (pBaseGeom->m_pExtraGeom != pSender)
                    pBaseGeom->m_pExtraGeom->SendCommand(r.zmsg, r.pData, 0);
            }
        }
        pElevator->RecurGetNext(&pBaseGeom);
    } while (pBaseGeom);
}

// 0x0040d390: Zhm3Actor__Isaccidentkilled (52 bytes)
unsigned char Zhm3Actor__Isaccidentkilled(REF Ref) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    unsigned char accidentKilled = 0;
    if (pActor)
        accidentKilled = pActor->flags.bits.m_bAccidentKilled ? 1 : 0;
    return accidentKilled;
}

// 0x0040d3c4: Zhm3Actor__Ispointinsideelevatorarea (304 bytes)
unsigned char Zhm3Actor__Ispointinsideelevatorarea(REF Ref, v3 vPos) {
    if (!ZGEOM::RefToPtr(Ref))
        return 0;
    REF rClosestElev = GetHM3GameData()->FindClosestElevator(Ref, 1000.0f);
    if (!rClosestElev)
        return 0;
    ZGEOM *pElevator = ZGEOM::RefToPtr(rClosestElev);
    V3 s0;
    V3 v0;
    V3 v1;
    V3 v2;
    M33 m0;
    zmath::vset(v1, vPos.x, vPos.y, vPos.z);
    pElevator->GetSize(s0);
    pElevator->GetRootTM(m0, v0);
    vsub(v2, v1, v0);
    vmtmul(v2, v2, m0);
    if (ZAbs(v2[0]) <= s0[0] && ZAbs(v2[2]) <= s0[2])
        return 1;
    return 0;
}

// 0x0040d4f4: Zhm3Actor__Setsuspectedsuit (72 bytes)
void Zhm3Actor__Setsuspectedsuit(REF Ref, REF rSuit) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor && rSuit)
        pActor->m_pSuspectedSuit = static_cast<ZHM3HmAs *>(ZGEOM::RefToPtr(rSuit));
}

// 0x0040d53c: Zhm3Actor__Ishitmanhidingbehindnextdoor (80 bytes)
unsigned char Zhm3Actor__Ishitmanhidingbehindnextdoor(REF Ref, REF &rDoor, v3 &vDoorCorner) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    return pActor ? pActor->IsHitmanHidingBehindNextDoor(rDoor, &vDoorCorner.x) : 0;
}

// 0x0040d58c: Zhm3Actor__Idlelookat (64 bytes)
void Zhm3Actor__Idlelookat(REF Ref, REF rLookAt) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->IdleLookAt(rLookAt);
}

// 0x0040d5cc: Zhm3Actor__Setdisableragdollforshots (68 bytes)
void Zhm3Actor__Setdisableragdollforshots(REF Ref, unsigned char bDisable) {
    ZHM3Actor *pActor = RefToHM3Actor(Ref);
    if (pActor)
        pActor->flags2.bits.m_bDisableRagdollForShots = bDisable;
}

