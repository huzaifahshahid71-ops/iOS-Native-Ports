#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/FriskBox.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/abs.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/geomsextend/zitem.h"
#include "engine/eventsbase/action.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zlist.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/_ps2/dot.h"
#include "engine/shared/v3copy.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/perception.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/accessgranted.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/accessdenied.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/initiatefrisk.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/invalidclothdenymsg.h"
#include "engine/zstdlib/zscriptc_messages.h"

TypeID ZFriskBox::m_Id = 0;
TypeID ZFriskBox::m_Mask = 0;
ZFactoryProducer<ZFriskBox> ZFriskBox_Producer(0x200444,
    ZGEOMCLASSINFO("ZFriskBox", sizeof(ZFriskBox), 0, 0x200444, 0, "ZSTDOBJ",
        ZGeomValidator<ZFriskBox>::SetTypeIDAndMask, &ZFriskBox::m_Id, &ZFriskBox::m_Mask));
ZGEOMCLASSINFO &ZFriskBox::m_OldClassInfo = ZFriskBox_Producer.m_Data;
TypeID ZModifiableCloth::m_Id = 0;
TypeID ZModifiableCloth::m_Mask = 0;
ZFactoryProducer<ZModifiableCloth> ZModifiableCloth_Producer(0x20044a,
    ZGEOMCLASSINFO("ZModifiableCloth", sizeof(ZModifiableCloth), 0, 0x20044a, 0, "ZSTDOBJ",
        ZGeomValidator<ZModifiableCloth>::SetTypeIDAndMask, &ZModifiableCloth::m_Id, &ZModifiableCloth::m_Mask));
ZGEOMCLASSINFO &ZModifiableCloth::m_OldClassInfo = ZModifiableCloth_Producer.m_Data;
ZMessageResolver ZFriskBox::m_msgOverrideBoxColor("OverrideBoxColor");
ZMessageResolver ZFriskBox::m_msgInitiateFrisk("InitiateFrisk");
ZMessageResolver ZFriskBox::m_msgAccessDenied("FriskAccessDenied");
ZMessageResolver ZFriskBox::m_msgProtect("DoorProtect");
ZMessageResolver ZFriskBox::m_msgUnProtect("DoorUnProtect");
ZMessageResolver ZFriskBox::m_msgProtectedOpen("DoorProtectOpen");
ZROUTCLASSINFO ZGEOM_MetalDetectorAudioDef_ClassInfo("ZGEOM_MetalDetectorAudioDef", sizeof(CMetalDetectorAudioDef), 0,
    "MetalDetectorAudioDef", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CMetalDetectorAudioDef> CMetalDetectorAudioDef_Producer(
    "ZGEOM_MetalDetectorAudioDef", ZGEOM_MetalDetectorAudioDef_ClassInfo);
ZFactoryProducer<CMetalDetectorAudioDef> CMetalDetectorAudioDef_Producer2(
    "MetalDetectorAudioDef", ZGEOM_MetalDetectorAudioDef_ClassInfo);

// 0x002ed5b4: sConfiscatedSuitcase::sConfiscatedSuitcase (108 bytes)
// The record snapshots the item's root position into vSuitcaseSafePos; the
// matrix output is not used further, but the item virtual writes it.
sConfiscatedSuitcase::sConfiscatedSuitcase(REF rItem) {
    rSuitcase = rItem;
    bPlaced = false;
    float m0[9];
    static_cast<ZItem *>(ZGEOM::RefToPtr(rItem))->GetItemRootTM(m0, vSuitcaseSafePos);
    fAddTime = g_pSysInterface->FrameTime;
}

// 0x002ed620: ZFriskBox::PostLoad (236 bytes)
bool ZFriskBox::PostLoad(ISerializerStream &stream) {
    bool bRet = true;
    Display(true);
    CopyV3(m_vBiSize, m_vScale);
    m_vBiSize[2] *= 0.5f;
    SetV3(m_vOuterBoxSize, (m_vScale[0] * 2.0f + m_vXOOffset + m_vX1OOffset) * 0.5f, m_vScale[1],
        (m_vScale[2] + m_vZOOffset) * 0.5f);
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange("Vars", m_nVars);
    }
    return bRet;
}

// 0x002ed70c: ZFriskBox::PostSave (36 bytes)
void ZFriskBox::PostSave(ISerializerStream &stream) {
    stream.Exchange("Vars", m_nVars);
}

// 0x002ed730: ZFriskBox::ZFriskBox (452 bytes)
ZFriskBox::ZFriskBox(const char *Name, ZBaseGeom *pBaseGeom)
    : ZSTDOBJ(Name, pBaseGeom),
      m_rGuards(2),
      m_rPerfectHMAs(2),
      m_rForbiddenHMAs(2),
      m_rModifiableHMAs(2),
      m_rGuardPoints(2),
      m_rIgnoredWeapons(2),
      m_rClothBundleTracker(2, 2) {
    zmath::vset(m_vScale, 100.0f, 100.0f, 100.0f);
    vreset(m_vBiSize);
    m_vXOOffset = 50.0f;
    m_vZOOffset = 50.0f;
    m_vX1OOffset = 50.0f;
    zmath::vset(m_vOuterBoxSize, 150.0f, 100.0f, 150.0f);
    m_eOperation = eFriskOp_FO_Attack;
    m_nActiveInside = false;
    m_nInActiveInside = false;
    m_nOuterBoxInside = false;
    m_nWholeBoxInside = false;
    m_nHandled = false;
    m_nActorComingIn = false;
    m_nActorGoingOut = false;
    m_bEnabled = true;
    m_bEnableSurrendWeapon = true;
    m_bEnablePickupWeaponsItems = false;
    m_bSuitcaseChecked = false;
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
}

// 0x002ed8f4: ZFriskBox::CalcCenSize (76 bytes)
void ZFriskBox::CalcCenSize() {
    SetSize(m_vScale);
    SetRadius(vlen(m_pBaseGeom->m_vSize) + 1.0f);
}

// 0x002ed940: ZFriskBox::CheckPointInside (96 bytes)
bool ZFriskBox::CheckPointInside(const float *p0, float fDotDist) const {
    bool bResult;
    if (ZAbs(p0[0]) <= m_vScale[0] - fDotDist && ZAbs(p0[1]) <= m_vScale[1] - fDotDist && ZAbs(p0[2]) <= m_vScale[2] - fDotDist) {
        bResult = true;
    } else {
        bResult = false;
    }
    return bResult;
}

// 0x002ed9a0: ZFriskBox::CheckGeomInsideEnterBox (280 bytes)
bool ZFriskBox::CheckGeomInsideEnterBox(const ZGEOM *pGeom, float fDotDist) const {
    V3 v0;
    V3 p0;
    V3 vOffset;
    M33 m0;
    GetRootTM(m0, v0);
    pGeom->GetCen(p0);
    pGeom->GetRootPoint(p0);
    vsub(p0, p0, v0);
    vmtmul(p0, m0);
    zmath::vset(vOffset, 0.0f, 0.0f, m_vBiSize[2]);
    vsub(p0, vOffset);
    bool bResult;
    if (ZAbs(p0[0]) <= m_vBiSize[0] - fDotDist && ZAbs(p0[1]) <= m_vBiSize[1] - fDotDist && ZAbs(p0[2]) <= vOffset[2] - fDotDist) {
        bResult = true;
    } else {
        bResult = false;
    }
    return bResult;
}

// 0x002edab8: ZFriskBox::CheckGeomInsideExitBox (284 bytes)
bool ZFriskBox::CheckGeomInsideExitBox(const ZGEOM *pGeom, float fDotDist) const {
    V3 v0;
    V3 p0;
    V3 vOffset;
    M33 m0;
    GetRootTM(m0, v0);
    pGeom->GetCen(p0);
    pGeom->GetRootPoint(p0);
    vsub(p0, v0);
    vmtmul(p0, m0);
    vOffset[0] = 0.0f;
    vOffset[1] = 0.0f;
    vOffset[2] = -m_vBiSize[2];
    vsub(p0, vOffset);
    bool bResult;
    if (ZAbs(p0[0]) <= m_vBiSize[0] - fDotDist && ZAbs(p0[1]) <= m_vBiSize[1] - fDotDist && ZAbs(p0[2]) <= m_vBiSize[2] - fDotDist) {
        bResult = true;
    } else {
        bResult = false;
    }
    return bResult;
}

// 0x002edbd4: ZFriskBox::CheckGeomInsideOuterBox (336 bytes)
bool ZFriskBox::CheckGeomInsideOuterBox(const ZGEOM *pGeom, float fDotDist) const {
    V3 v0;
    V3 p0;
    V3 vOffset;
    M33 m0;
    pGeom->GetCen(p0);
    pGeom->GetRootPoint(p0);
    GetRootTM(m0, v0);
    vsub(p0, p0, v0);
    vmtmul(p0, m0);
    float fXDiff = (m_vXOOffset - m_vX1OOffset) * 0.5f;
    zmath::vset(vOffset, fXDiff, 0.0f, (m_vScale[2] + m_vZOOffset) * 0.5f);
    vsub(p0, vOffset);
    bool bResult;
    if (ZAbs(p0[0]) <= m_vOuterBoxSize[0] - fDotDist && ZAbs(p0[1]) <= m_vOuterBoxSize[1] - fDotDist && ZAbs(p0[2]) <= m_vOuterBoxSize[2] - fDotDist) {
        bResult = true;
    } else {
        bResult = false;
    }
    return bResult;
}

// 0x002edd24: ZFriskBox::CopyData (216 bytes)
void ZFriskBox::CopyData(const ZGEOM *Source) {
    const ZFriskBox *pSource = static_cast<const ZFriskBox *>(Source);
    ZFriskBox *pWalkSource = const_cast<ZFriskBox *>(pSource);
    ZGEOM::CopyData(Source);
    CopyV3(m_vScale, pSource->m_vScale);
    SetSize(m_vScale);
    if (pSource->m_rGuards.Count() != 0) {
        if (&pWalkSource->m_rGuards) {
            RefRun RRun;
            (&pWalkSource->m_rGuards)->RunInitNxtRef(&RRun);
            for (REF r = (&pWalkSource->m_rGuards)->RunNxtRef(&RRun); RRun._RunPtr; r = (&pWalkSource->m_rGuards)->RunNxtRef(&RRun)) {
                m_rGuards.Add(r);
            }
        }
    }
    Display(true);
}

// 0x002eddfc: ZFriskBox::ClassInit (20 bytes)
void ZFriskBox::ClassInit() {
    ZSTDOBJ::ClassInit();
}

// 0x002ede10: ZFriskBox::ClassInit2 (20 bytes)
void ZFriskBox::ClassInit2() {
    ZGEOM::ClassInit2();
}

// 0x002ede24: ZFriskBox::PostClassInit2 (40 bytes)
// The frisk box completes its own post-load setup first, then forwards the
// second post-load pass to the scene-object base class.
void ZFriskBox::PostClassInit2() {
    InitFriskBox();
    ZGEOM::PostClassInit2();
}

// 0x002ede4c: ZFriskBox::InitFriskBox (420 bytes)
void ZFriskBox::InitFriskBox() {
    if (m_rGuards.Count() == 0) {
        DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        return;
    }
    REF rFriskBox = GetRef();
    if (&m_rGuards != 0) {
        RefRun RRun;
        (&m_rGuards)->RunInitNxtRef(&RRun);
        REF rGuard = (&m_rGuards)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pGuard = ZGEOM::RefToPtr(rGuard);
            if (pGuard) {
                GetHM3GameData()->RegisterFriskGuard(rGuard, rFriskBox);
                if (m_bEnableSurrendWeapon) {
                    ZAction *pAction = GetSurrendWeaponAction(pGuard);
                    if (!pAction) {
                        pAction = ZAction::AddAction(pGuard, "AllLevels/Actions/Surrend Weapons",
                            "AllLevels/Actions/Surrend Weapons", AT_SURRENDWEAPON, 0x84b,
                            rGuard, 100, 0);
                        pAction->m_msgActionHide = ZMSG_HideSurrendWeaponAction;
                        pAction->m_msgActionShow = ZMSG_ShowSurrendWeaponAction;
                        pAction->Hide();
                    }
                }
            }
            rGuard = (&m_rGuards)->RunNxtRef(&RRun);
        }
    }
    if (m_rProtectedDoor) {
        REF r = GetRef();
        SendCommand(m_rProtectedDoor, m_msgProtect, &r);
    }
}

// 0x002edff0: ZFriskBox::ClassFrameUpdate (168 bytes)
void ZFriskBox::ClassFrameUpdate() {
    if (m_bEnabled) {
        UpdateOuterBox();
        UpdateWholeBox();
        UpdateBiDirectionalBox();
        UpdateSuitcaseStates();
        if (m_nOuterBoxInside) {
            if (!m_bSuitcaseChecked) {
                if (GetHM3GameData()->GetHitman()->IsCarryingSuitcase(true)) {
                    m_nHandled = false;
                    m_bSuitcaseChecked = true;
                }
            }
        }
    }
}

// 0x002ee098: ZFriskBox::ClassCommand (240 bytes)
int32 ZFriskBox::ClassCommand(ZMSG Msg, void *pData) {
    if (Msg == m_msgAccessDenied) {
        SFriskAccessEntry *pEntry = static_cast<SFriskAccessEntry *>(pData);
        pEntry->info.iDeniedCount = AccesDenied(ZGEOM::RefToPtr(pEntry->rSuit), true);
    } else if (Msg == ZMSG_FriskAccessGranted) {
        SFriskAccessEntry *pEntry = static_cast<SFriskAccessEntry *>(pData);
        AccessGranted(ZGEOM::RefToPtr(pEntry->rSuit));
    } else if (Msg == m_msgProtectedOpen) {
        REF *pRefs = static_cast<REF *>(pData);
        ZHM3GameData *pGameData = GetHM3GameData();
        if (pRefs[1] == pGameData->GetHitmanRef()) {
            ZHitman3 *pHitman = pGameData->GetHitman();
            if (m_nActorComingIn && (!IsAccessGranted(pHitman) || IsForbiddenHMA(pHitman))) {
                SetHitmanIntrudedFriskBox();
            }
        }
    }
    return 0;
}

// 0x002ee188: ZFriskBox::UpdateOuterBox (304 bytes)
void ZFriskBox::UpdateOuterBox() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (!pHitman) {
        return;
    }
    if (CheckGeomInsideOuterBox(pHitman, -10.0f)) {
        if (!m_nOuterBoxInside) {
            if (GetHM3GameData()->GetHitman()->IsCarryingSuitcase(false)) {
                m_bSuitcaseChecked = true;
            } else {
                m_bSuitcaseChecked = false;
            }
            m_nOuterBoxInside = true;
        }
        return;
    }
    if (m_nOuterBoxInside) {
        m_nOuterBoxInside = false;
        if (CheckGeomInsideExitBox(pHitman, -10.0f)) {
            return;
        }
        REF rActorFriskingHM = GetHM3GameData()->m_rActorFriskingHM;
        if (rActorFriskingHM) {
            ZGEOM::RefToPtr(rActorFriskingHM)->SendCommand(ZMSG_StopFollowFriskTarget, 0, 0);
        }
        m_nHandled = false;
    }
}

// 0x002ee2b8: ZFriskBox::UpdateWholeBox (260 bytes)
void ZFriskBox::UpdateWholeBox() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman) {
        V3 TrackPos;
        pHitman->GetCen(TrackPos);
        pHitman->GetRootPoint(TrackPos);
        GetLocalPoint(TrackPos);
        if (CheckPointInside(TrackPos, -10.0f)) {
            if (!m_nWholeBoxInside) {
                m_nWholeBoxInside = true;
            }
        } else if (m_nWholeBoxInside) {
            m_nWholeBoxInside = false;
            if (m_nActorComingIn && m_nInActiveInside) {
                m_nHandled = false;
            }
            m_nActorComingIn = false;
            m_nActorGoingOut = false;
        }
    }
}

// 0x002ee3bc: ZFriskBox::UpdateBiDirectionalBox (536 bytes)
void ZFriskBox::UpdateBiDirectionalBox() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (!pHitman) {
        return;
    }
    if (CheckGeomInsideEnterBox(pHitman, -10.0f)) {
        if (!m_nActiveInside) {
            m_nActiveInside = true;
            if (!m_nActorGoingOut) {
                m_nActorComingIn = true;
            }
        }
        if (m_nActorComingIn) {
            if (!m_nHandled) {
                InitiateFrisk(pHitman, 0);
            }
        }
        if (IsGeomType<ZHitman3>(pHitman) && IsForbiddenHMA(pHitman) && m_nActorGoingOut) {
            SetHitmanIntrudedFriskBox();
        }
    } else if (m_nActiveInside) {
        m_nActiveInside = false;
    }
    if (CheckGeomInsideExitBox(pHitman, -10.0f)) {
        if (!m_nInActiveInside) {
            m_nInActiveInside = true;
            if (!m_nActorComingIn) {
                m_nActorGoingOut = true;
            }
        }
        if (IsGeomType<ZHitman3>(pHitman) && !IsAccessGranted(pHitman) && m_nActorComingIn) {
            SetHitmanIntrudedFriskBox();
        }
    } else if (m_nInActiveInside) {
        m_nInActiveInside = false;
    }
}

// 0x002ee5d4: ZFriskBox::InitiateFrisk (700 bytes)
void ZFriskBox::InitiateFrisk(ZGEOM *pGeomToFrisk, int nActorIdx) {
    if (IsGeomType<ZActor>(pGeomToFrisk)) {
        return;
    }
    ZGEOM *pGuard = 0;
    REF rGuard = GetClosestGuard(pGeomToFrisk);
    pGuard = ZGEOM::RefToPtr(rGuard);
    REF rModifiableCloth = IsHMHasModifiableCloth(pGeomToFrisk);
    if (IsIgnoredHMA(pGeomToFrisk)) {
        if (pGuard) {
            m_nHandled = true;
            zmsg_accessgranted _xmit_data;
            REF raccessgrantedtarget = pGeomToFrisk->GetRef();
            _xmit_data.raccessgrantedtarget = raccessgrantedtarget;
            _xmit_data.bperfectcloth = 1;
            pGuard->SendCommand(ZMSG_AccessGranted, &_xmit_data, 0);
        }
        AccessGranted(pGeomToFrisk);
    } else if (IsForbiddenHMA(pGeomToFrisk)) {
        if (!pGuard) {
            return;
        }
        m_nHandled = true;
        AccesDenied(pGeomToFrisk, false);
        zmsg_accessdenied _xmit_data;
        REF rdenytarget = pGeomToFrisk->GetRef();
        _xmit_data.rdenytarget = rdenytarget;
        pGuard->SendCommand(ZMSG_AccessDenied, &_xmit_data, 0);
    } else if (rModifiableCloth) {
        if (IsValidModifiableCloth(rModifiableCloth)) {
            if (!static_cast<ZModifiableCloth *>(ZGEOM::RefToPtr(rModifiableCloth))->m_bGetFrisked) {
                if (pGuard) {
                    m_nHandled = true;
                    zmsg_accessgranted _xmit_data;
                    REF raccessgrantedtarget = pGeomToFrisk->GetRef();
                    _xmit_data.raccessgrantedtarget = raccessgrantedtarget;
                    _xmit_data.bperfectcloth = 0;
                    pGuard->SendCommand(ZMSG_AccessGranted, &_xmit_data, 0);
                }
                AccessGranted(pGeomToFrisk);
            } else {
                ZHM3GameData *pGameData = GetHM3GameData();
                if (pGameData->m_rActorFriskingHM) {
                    return;
                }
                if (!pGuard) {
                    return;
                }
                pGameData->m_rActorFriskingHM = rGuard;
                pGameData->m_eFriskOperation = m_eOperation;
                m_nHandled = true;
                ResetAccessGranted(pGeomToFrisk);
                zmsg_initiatefrisk _xmit_data;
                REF rfrisktarget = pGeomToFrisk->GetRef();
                _xmit_data.rfrisktarget = rfrisktarget;
                pGuard->SendCommand(ZMSG_InitiateFrisk, &_xmit_data, 0);
            }
        } else {
            if (!pGuard) {
                return;
            }
            m_nHandled = true;
            AccesDenied(pGeomToFrisk, false);
            zmsg_invalidclothdenymsg _xmit_data;
            REF rdenytarget = pGeomToFrisk->GetRef();
            _xmit_data.rdenytarget = rdenytarget;
            pGuard->SendCommand(ZMSG_InvalidClothDenyMsg, &_xmit_data, 0);
        }
    } else {
        ZHM3GameData *pGameData = GetHM3GameData();
        if (pGameData->m_rActorFriskingHM) {
            return;
        }
        if (!pGuard) {
            return;
        }
        pGameData->m_rActorFriskingHM = rGuard;
        pGameData->m_eFriskOperation = m_eOperation;
        m_nHandled = true;
        ResetAccessGranted(pGeomToFrisk);
        zmsg_initiatefrisk _xmit_data;
        REF rfrisktarget = pGeomToFrisk->GetRef();
        _xmit_data.rfrisktarget = rfrisktarget;
        pGuard->SendCommand(ZMSG_InitiateFrisk, &_xmit_data, 0);
    }
}

// 0x002ee890: ZFriskBox::GetClosestGuard (1604 bytes)
REF ZFriskBox::GetClosestGuard(ZGEOM *pGeomToFrisk) {
    float fDist = 1.0e38f;
    V3 v0;
    V3 v1;
    V3 v2;
    V3 vHMHead;
    M33 m0;
    REF rRet = 0;
    REF rGuard;
    REF rClosestGuard = 0;
    RefRun RRun;
    vreset(v0);
    pGeomToFrisk->GetRootPoint(v0);
    static_cast<ZLNKOBJ *>(pGeomToFrisk)->GetBoneMatPos(m0, vHMHead, HEAD);
    pGeomToFrisk->GetRootPoint(vHMHead);
    if (&m_rGuards) {
        (&m_rGuards)->RunInitNxtRef(&RRun);
        rGuard = (&m_rGuards)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            vset(v1, 0.0f, 0.0f, 0.0f);
            vreset(v2);
            ZActor *pActor = static_cast<ZActor *>(ZGEOM::RefToPtr(rGuard));
            if (pActor && pActor->GetActorState() == ZActor::ACTORSTATE_AWAKE) {
                pActor->GetRootPoint(v1);
                vsub(v2, v0, v1);
                if (vlen(v2) < fDist) {
                    rClosestGuard = rGuard;
                    fDist = vlen(v2);
                }
            }
            rGuard = (&m_rGuards)->RunNxtRef(&RRun);
        }
    }
    fDist = 1.0e38f;
    if (&m_rGuards) {
        (&m_rGuards)->RunInitNxtRef(&RRun);
        rGuard = (&m_rGuards)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            vset(v1, 0.0f, 0.0f, 0.0f);
            vreset(v2);
            ZActor *pActor = static_cast<ZActor *>(ZGEOM::RefToPtr(rGuard));
            if (pActor && pActor->GetActorState() == ZActor::ACTORSTATE_AWAKE && ZCheckVisible::m_pCheckVisible->IsObjectVisibleToSeer(ZGEOM::RefToPtr(rGuard), pGeomToFrisk)) {
                pActor->GetRootPoint(v1);
                vsub(v2, v0, v1);
                if (vlen(v2) < fDist) {
                    rRet = rGuard;
                    fDist = vlen(v2);
                }
            }
            rGuard = (&m_rGuards)->RunNxtRef(&RRun);
        }
    }
    if (rRet) {
        if (rClosestGuard && rRet != rClosestGuard) {
            M33 m0;
            M33 m1;
            vset(v1, 0.0f, 0.0f, 0.0f);
            vset(v2, 0.0f, 0.0f, 0.0f);
            ZGEOM *pClosestGuard = ZGEOM::RefToPtr(rClosestGuard);
            pClosestGuard->GetRootTM(m1, v1);
            pGeomToFrisk->GetRootTM(m0, v0);
            v3copy(v0, m0);
            v3copy(v1, m1);
            vneg(v0);
            vneg(v1);
            vnorm(v0);
            vnorm(v1);
            if (ZDot(v0, v1) < 0.0f) {
                COLI coli;
                V3 vActorHead;
                M33 m1;
                static_cast<ZLNKOBJ *>(pClosestGuard)->GetBoneMatPos(m1, vActorHead, HEAD);
                pClosestGuard->GetRootPoint(vActorHead);
                v3copy(coli.lp, vHMHead);
                vsub(coli.ln, vActorHead, vHMHead);
                coli.m_bBothSides = false;
                if (!g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_NoWalk, -1, true, false)) {
                    rRet = rClosestGuard;
                }
            }
        }
    }
    if (!rRet) {
        if (&m_rGuards) {
            RefRun RRun;
            (&m_rGuards)->RunInitNxtRef(&RRun);
            rGuard = (&m_rGuards)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                vset(v1, 0.0f, 0.0f, 0.0f);
                vreset(v2);
                ZActor *pActor = static_cast<ZActor *>(ZGEOM::RefToPtr(rGuard));
                if (pActor && pActor->GetActorState() == ZActor::ACTORSTATE_AWAKE) {
                    pActor->GetRootPoint(v1);
                    vsub(v2, v0, v1);
                    if (vlen(v2) < 100.0f) {
                        COLI coli;
                        V3 vActorHead;
                        M33 m1;
                        static_cast<ZLNKOBJ *>(pActor)->GetBoneMatPos(m1, vActorHead, HEAD);
                        pActor->GetRootPoint(vActorHead);
                        v3copy(coli.lp, vHMHead);
                        vsub(coli.ln, vActorHead, vHMHead);
                        coli.m_bBothSides = false;
                        if (!g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_NoWalk, -1, true, false)) {
                            return rGuard;
                        }
                    }
                }
                rGuard = (&m_rGuards)->RunNxtRef(&RRun);
            }
        }
    }
    return rRet;
}

// 0x002eeed4: ZFriskBox::IsIgnoredHMA (60 bytes)
bool ZFriskBox::IsIgnoredHMA(ZGEOM *pGeomToFrisk) {
    return m_rPerfectHMAs.Exists(static_cast<ZHitman3 *>(pGeomToFrisk)->m_pCurrentSuit->GetRef()) != 0;
}

// 0x002eef10: ZFriskBox::IsForbiddenHMA (60 bytes)
bool ZFriskBox::IsForbiddenHMA(ZGEOM *pGeomToFrisk) {
    return m_rForbiddenHMAs.Exists(static_cast<ZHitman3 *>(pGeomToFrisk)->m_pCurrentSuit->GetRef()) != 0;
}

// 0x002eef4c: ZFriskBox::IsHMHasModifiableCloth (208 bytes)
REF ZFriskBox::IsHMHasModifiableCloth(ZGEOM *pGeomToFrisk) {
    if (m_rModifiableHMAs.Count() == 0) {
        return 0;
    }
    REF rCurrentHMA = static_cast<ZHitman3 *>(pGeomToFrisk)->m_pCurrentSuit->GetRef();
    if (&m_rModifiableHMAs) {
        RefRun RRun;
        (&m_rModifiableHMAs)->RunInitNxtRef(&RRun);
        for (REF r = (&m_rModifiableHMAs)->RunNxtRef(&RRun); RRun._RunPtr; r = (&m_rModifiableHMAs)->RunNxtRef(&RRun)) {
            ZModifiableCloth *pCloth = static_cast<ZModifiableCloth *>(ZGEOM::RefToPtr(r));
            if (pCloth && pCloth->m_rHMAs == rCurrentHMA) {
                return r;
            }
        }
    }
    return 0;
}

// 0x002ef01c: ZFriskBox::IsValidModifiableCloth (36 bytes)
bool ZFriskBox::IsValidModifiableCloth(REF rModifiableCloth) {
    return static_cast<ZModifiableCloth *>(ZGEOM::RefToPtr(rModifiableCloth))->IsClothModifiedToValidCloth();
}

// 0x002ef040: ZFriskBox::IsAccessGranted (128 bytes)
bool ZFriskBox::IsAccessGranted(ZGEOM *pGeomToFrisk) {
    ZHM3HmAs *pSuit = static_cast<ZHitman3 *>(pGeomToFrisk)->m_pCurrentSuit;
    REF rSuit = pSuit->GetRef();
    bool bGranted;
    if (!m_rClothBundleTracker.Exists(rSuit)) {
        SFriskAccessInfo *pInfo = reinterpret_cast<SFriskAccessInfo *>(m_rClothBundleTracker.Add(rSuit));
        pInfo->iDeniedCount = 0;
        bGranted = false;
        pInfo->bGranted = 0;
    } else {
        SFriskAccessEntry *pEntry = reinterpret_cast<SFriskAccessEntry *>(m_rClothBundleTracker.Find(rSuit));
        bGranted = pEntry->info.bGranted == 1;
    }
    return bGranted;
}

// 0x002ef0c0: ZFriskBox::AccesDenied (184 bytes)
int ZFriskBox::AccesDenied(ZGEOM *pGeomToFrisk, bool bInc) {
    int iDeniedCount = 0;
    ZHM3HmAs *pSuit = static_cast<ZHitman3 *>(pGeomToFrisk)->m_pCurrentSuit;
    REF rSuit = pSuit->GetRef();
    if (!m_rClothBundleTracker.Exists(rSuit)) {
        SFriskAccessInfo *pInfo = reinterpret_cast<SFriskAccessInfo *>(m_rClothBundleTracker.Add(rSuit));
        if (bInc) {
            pInfo->iDeniedCount = 1;
            iDeniedCount = 1;
        } else {
            pInfo->iDeniedCount = 0;
        }
        pInfo->bGranted = 0;
    } else {
        SFriskAccessEntry *pEntry = reinterpret_cast<SFriskAccessEntry *>(m_rClothBundleTracker.Find(rSuit));
        if (bInc) {
            pEntry->info.iDeniedCount++;
        }
        pEntry->info.bGranted = 0;
        iDeniedCount = pEntry->info.iDeniedCount;
    }
    return iDeniedCount;
}

// 0x002ef178: ZFriskBox::ResetAccessGranted (112 bytes)
void ZFriskBox::ResetAccessGranted(ZGEOM *pGeomToFrisk) {
    ZHM3HmAs *pSuit = static_cast<ZHitman3 *>(pGeomToFrisk)->m_pCurrentSuit;
    REF rSuit = pSuit->GetRef();
    if (!m_rClothBundleTracker.Exists(rSuit)) {
        SFriskAccessInfo *pInfo = reinterpret_cast<SFriskAccessInfo *>(m_rClothBundleTracker.Add(rSuit));
        pInfo->iDeniedCount = 0;
        pInfo->bGranted = 0;
    } else {
        reinterpret_cast<SFriskAccessEntry *>(m_rClothBundleTracker.Find(rSuit))->info.bGranted = 0;
    }
}

// 0x002ef1e8: ZFriskBox::AccessGranted (124 bytes)
void ZFriskBox::AccessGranted(ZGEOM *pGeomToFrisk) {
    ZHM3HmAs *pSuit = static_cast<ZHitman3 *>(pGeomToFrisk)->m_pCurrentSuit;
    REF rSuit = pSuit->GetRef();
    if (!m_rClothBundleTracker.Exists(rSuit)) {
        SFriskAccessInfo *pInfo = reinterpret_cast<SFriskAccessInfo *>(m_rClothBundleTracker.Add(rSuit));
        pInfo->iDeniedCount = 0;
        pInfo->bGranted = 1;
    } else {
        SFriskAccessEntry *pEntry = reinterpret_cast<SFriskAccessEntry *>(m_rClothBundleTracker.Find(rSuit));
        pEntry->info.iDeniedCount = 0;
        pEntry->info.bGranted = 1;
    }
}

// 0x002ef264: ZFriskBox::SetHitmanIntrudedFriskBox (344 bytes)
void ZFriskBox::SetHitmanIntrudedFriskBox() {
    if (&m_rGuards) {
        RefRun run;
        (&m_rGuards)->RunInitNxtRef(&run);
        REF rGuard = (&m_rGuards)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rGuard));
            if (pActor) {
                V3 v0;
                V3 v1;
                V3 v2;
                vreset(v0);
                vreset(v1);
                GetHM3GameData()->GetHitman()->GetRootPoint(v0);
                pActor->GetRootPoint(v1);
                if (vdist(v0, v1) < m_vScale[0]) {
                    SendDirectIntrudedPerception(pActor);
                }
                pActor->hitmanTrackingFlags.bits.m_bHitmanIntrudedFriskBox = true;
                pActor->m_tFriskBoxIntrusionStartTime = g_pSysInterface->FrameTime;
            }
            rGuard = (&m_rGuards)->RunNxtRef(&run);
        }
    }
    GetHM3GameData()->GetHitman()->SendObjectVisibleUpdate();
}

// 0x002ef3bc: ZFriskBox::SendDirectIntrudedPerception (328 bytes)
void ZFriskBox::SendDirectIntrudedPerception(ZGEOM *pTargetActor) {
    V3 v0;
    V3 v1;
    v3 pos;
    vreset(v0);
    vreset(v1);
    GetHM3GameData()->GetHitman()->GetRootPoint(v0);
    pTargetActor->GetRootPoint(v1);
    pos.x = v0[0];
    pos.y = v0[1];
    pos.z = v0[2];
    SendPerceptionCommand(pTargetActor, ePerceptionType_HitmanIntrudedFriskBox, vdist(v0, v1), pos, GetHM3GameData()->m_rHitman, eInterestlevel_Threatening, GetHM3GameData()->GetHitman()->m_pCurrentSuit->GetRef(), g_pSysInterface->FrameTime, ePerceptionInfo_NONE);
}

// 0x002ef504: ZFriskBox::AddGuardToFriskBox (280 bytes)
void ZFriskBox::AddGuardToFriskBox(REF rGuard) {
    if (!m_rGuards.Exists(rGuard)) {
        m_rGuards.Add(rGuard);
        ZGEOM *pGuard = ZGEOM::RefToPtr(rGuard);
        REF rThis = GetRef();
        GetHM3GameData()->RegisterFriskGuard(rGuard, rThis);
        if (m_bEnableSurrendWeapon) {
            ZAction *pAction = GetSurrendWeaponAction(pGuard);
            if (!pAction) {
                pAction = ZAction::AddAction(pGuard, "AllLevels/Actions/Surrend Weapons",
                    "AllLevels/Actions/Surrend Weapons", AT_SURRENDWEAPON, 0x84b,
                    rGuard, 100, 0);
                pAction->m_msgActionHide = ZMSG_HideSurrendWeaponAction;
                pAction->m_msgActionShow = ZMSG_ShowSurrendWeaponAction;
                pAction->Hide();
            }
        }
    }
    if (m_rGuards.Count() == 1) {
        EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    }
}

// 0x002ef61c: ZFriskBox::RemoveGuardFromFriskBox (208 bytes)
void ZFriskBox::RemoveGuardFromFriskBox(REF rGuardToRemove) {
    if (m_rGuards.Count() == 0) {
        return;
    }
    if (m_rGuards.Exists(rGuardToRemove)) {
        m_rGuards.Remove(rGuardToRemove);
        GetHM3GameData()->DeRegisterFriskGuard(rGuardToRemove);
        ZGEOM *pGuard = ZGEOM::RefToPtr(rGuardToRemove);
        ZAction *pAction = GetSurrendWeaponAction(pGuard);
        if (pAction) {
            pGuard->RemoveEventFromList(pAction);
        }
    }
    if (m_rGuards.Count() == 0) {
        DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    }
}

// 0x002ef6ec: ZFriskBox::GetSurrendWeaponAction (520 bytes)
ZAction *ZFriskBox::GetSurrendWeaponAction(ZGEOM *pActor) {
    if (!pActor->ChkEvents()) {
        return 0;
    }
    if (&pActor->pExData->_Events) {
        ZGeomEventListBuffers::ValueRun RRun;
        pActor->pExData->_Events.InitValueRun(RRun);
        REF Ref = pActor->pExData->_Events.GetValueFromValueRun(RRun);
        while (RRun.m_bFin != true) {
            ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
            if (pAction && pAction->EventName() && !striwcmp(pAction->EventName(), "Action") && pAction->GetType() == AT_SURRENDWEAPON) {
                return pAction;
            }
            pActor->pExData->_Events.NextValueRun(RRun);
            RRun.m_bRunRemove = false;
            Ref = pActor->pExData->_Events.GetValueFromValueRun(RRun);
        }
        return 0;
    }
    return 0;
}

// 0x002ef8f4: ZFriskBox::IsIgnoredWeapon (356 bytes)
bool ZFriskBox::IsIgnoredWeapon(REF rWeapon) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rWeapon);
    if (IsGeomType<ZItem>(pGeom)) {
        if (!IsGeomType<ZHM3ItemWeapon>(pGeom)) {
            return true;
        }
    }
    if (IsGeomType<ZItemTemplate>(pGeom)) {
        if (!IsGeomType<ZHM3ItemTemplateWeapon>(pGeom)) {
            return true;
        }
    }
    if (m_rIgnoredWeapons.Count() == 0) {
        return false;
    }
    REF rWeaponTemplate = static_cast<ZItem *>(ZGEOM::RefToPtr(rWeapon))->GetItemTemplate()->GetRef();
    if (m_rIgnoredWeapons.Exists(rWeapon) || m_rIgnoredWeapons.Exists(rWeaponTemplate)) {
        return true;
    }
    return false;
}

// 0x002efa58: ZFriskBox::PlayFriskOKAnimMirrored (316 bytes)
bool ZFriskBox::PlayFriskOKAnimMirrored(REF rFriskGuard) {
    ZGEOM *pGuard = ZGEOM::RefToPtr(rFriskGuard);
    V3 vPassingDir;
    V3 vright;
    V3 vleft;
    V3 v0;
    V3 vr;
    V3 vl;
    zmath::vset(vPassingDir, 0.0f, 0.0f, -1.0f);
    GetRootVect(vPassingDir);
    vreset(v0);
    GetRootPoint(v0);
    zmath::vset(vright, -50.0f, 0.0f, 0.0f);
    zmath::vset(vleft, 50.0f, 0.0f, 0.0f);
    pGuard->GetRootPoint(vright);
    pGuard->GetRootPoint(vleft);
    vsub(vr, v0, vright);
    vsub(vl, v0, vleft);
    bool bResult;
    if (vlen(vr) < vlen(vl)) {
        bResult = false;
    } else {
        bResult = true;
    }
    return bResult;
}

// 0x002efb94: ZFriskBox::UpdateSuitcaseStates (472 bytes)
void ZFriskBox::UpdateSuitcaseStates() {
    for (uint32 lEntryNr = 0; lEntryNr < m_AConfSuitCases.Count(); lEntryNr++) {
        sConfiscatedSuitcase *pElem = &m_AConfSuitCases[lEntryNr];
        ZItem *pSuitcase = static_cast<ZItem *>(ZGEOM::RefToPtr(pElem->rSuitcase));
        if (!pElem->bPlaced) {
            if (g_pSysInterface->FrameTime > pElem->fAddTime + 120.0f) {
                m_AConfSuitCases.RemoveAt(lEntryNr--);
            }
        } else {
            M33 m0;
            V3 v0;
            pSuitcase->GetMainItemRootTM(m0, v0);
            if (vdist(v0, pElem->vSuitcaseSafePos) > 300.0f) {
                m_AConfSuitCases.RemoveAt(lEntryNr--);
            }
        }
    }
}

// 0x002efd6c: ZFriskBox::AddSuitcase (196 bytes)
void ZFriskBox::AddSuitcase(REF rSuitcase) {
    for (int i = 0; i < m_AConfSuitCases.Count(); i++) {
        if (m_AConfSuitCases[i].rSuitcase == rSuitcase) {
            return;
        }
    }
    sConfiscatedSuitcase sElem(rSuitcase);
    m_AConfSuitCases.Add(sElem);
}

// 0x002efe30: ZFriskBox::RemoveSuitcase (140 bytes)
void ZFriskBox::RemoveSuitcase(REF rSuitcase) {
    for (uint32 i = 0; i < m_AConfSuitCases.m_lNrEntries; i++) {
        if (m_AConfSuitCases[i].rSuitcase == rSuitcase) {
            m_AConfSuitCases.RemoveAt(i);
            return;
        }
    }
}

// 0x002efebc: ZFriskBox::SetSuitcasePlaced (176 bytes)
void ZFriskBox::SetSuitcasePlaced(REF rSuitcase) {
    for (int i = 0; i < m_AConfSuitCases.m_lNrEntries; i++) {
        sConfiscatedSuitcase &entry = m_AConfSuitCases[i];
        if (entry.rSuitcase == rSuitcase) {
            entry.bPlaced = true;
            M33 m0;
            static_cast<ZItem *>(ZGEOM::RefToPtr(rSuitcase))->GetMainItemRootTM(m0, entry.vSuitcaseSafePos);
            return;
        }
    }
    AddSuitcase(rSuitcase);
    SetSuitcasePlaced(rSuitcase);
}

// 0x002eff6c: ZFriskBox::IsHitmanCarryingConfSuitcase (296 bytes)
bool ZFriskBox::IsHitmanCarryingConfSuitcase() {
    ZHitman3 *pHM = GetHM3GameData()->GetHitman();
    if (!pHM->IsCarryingSuitcase(true)) {
        return false;
    }
    for (int i = 0; i < m_AConfSuitCases.Count(); i++) {
        ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(m_AConfSuitCases[i].rSuitcase));
        if (pItem->GetItemOwner() && pItem->GetItemOwner() == pHM) {
            if (m_AConfSuitCases[i].fAddTime + 1.0f < g_pSysInterface->FrameTime) {
                return true;
            }
        }
    }
    return false;
}

// 0x002f0094: ZModifiableCloth::ZModifiableCloth (64 bytes)
ZModifiableCloth::ZModifiableCloth(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_rHMAs = 0;
    m_rInventoryItem = 0;
    m_rHeadWear = 0;
    m_rAttachedBodyItem = 0;
}

// 0x002f00d4: ZModifiableCloth::ClassInit (36 bytes)
void ZModifiableCloth::ClassInit() {
    DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
}

// 0x002f00f8: ZModifiableCloth::CopyData (8 bytes)
void ZModifiableCloth::CopyData(const ZGEOM *Source) {}

// 0x002f0100: ZModifiableCloth::IsClothModifiedToValidCloth (1036 bytes)
bool ZModifiableCloth::IsClothModifiedToValidCloth() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (m_rInventoryItem) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(m_rInventoryItem);
        if (pGeom) {
            if (IsGeomType<ZItem>(pGeom) && !pHitman->IsItemInInventory(m_rInventoryItem)) {
                return false;
            }
            if (IsGeomType<ZItemTemplate>(pGeom) && !pHitman->IsItemTemplateInInventory(m_rInventoryItem)) {
                return false;
            }
        } else {
            return false;
        }
    }
    if (m_rHeadWear) {
        ZGEOM *pHeadWear = ZGEOM::RefToPtr(m_rInventoryItem);
        ZGEOM *pCurrentHeadWear = pHitman->m_pHeadWear;
        if (!pHeadWear) {
            return false;
        }
        if (!pCurrentHeadWear) {
            return false;
        }
        if (IsGeomType<ZItem>(pHeadWear) && pCurrentHeadWear->GetRef() != m_rHeadWear) {
            return false;
        }
        if (IsGeomType<ZItemTemplate>(pHeadWear) && static_cast<ZItem *>(pCurrentHeadWear)->GetItemTemplate()->GetRef() != m_rHeadWear) {
            return false;
        }
    }
    if (m_rAttachedBodyItem) {
        ZGEOM *pAttachedItem = ZGEOM::RefToPtr(m_rAttachedBodyItem);
        ZGEOM *pCurrentAttachedItem = pHitman->m_pAttachedItem;
        if (!pAttachedItem) {
            return false;
        }
        if (!pCurrentAttachedItem) {
            return false;
        }
        if (IsGeomType<ZItem>(pAttachedItem) && pCurrentAttachedItem->GetRef() != m_rAttachedBodyItem) {
            return false;
        }
        if (IsGeomType<ZItemTemplate>(pAttachedItem) && static_cast<ZItem *>(pCurrentAttachedItem)->GetItemTemplate()->GetRef() != m_rHeadWear) {
            return false;
        }
    }
    if (m_pAccessoryItemsList && pHitman->m_iNumAccessoryGeoms) {
        SAccessoryGeom *pHMAccessoryGeoms = pHitman->m_aAccessoryGeoms;
        int8 iNumAccessoryGeoms = pHitman->m_iNumAccessoryGeoms;
        bool abFoundMatch[3];
        for (int32 i = 0; i < iNumAccessoryGeoms; i++) {
            abFoundMatch[i] = false;
        }
        if (m_pAccessoryItemsList->m_pZList) {
            RefRun RRun;
            m_pAccessoryItemsList->m_pZList->RunInitNxtRef(&RRun);
            REF rGeom = m_pAccessoryItemsList->m_pZList->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                for (int8 i = 0; i < iNumAccessoryGeoms; i++) {
                    if (rGeom == pHMAccessoryGeoms[i].rGeom) {
                        abFoundMatch[i] = true;
                        bool bFoundAll = true;
                        for (int8 j = 0; j < iNumAccessoryGeoms; j++) {
                            if (!abFoundMatch[j]) {
                                bFoundAll = false;
                                break;
                            }
                        }
                        if (bFoundAll) {
                            return true;
                        }
                    }
                }
                rGeom = m_pAccessoryItemsList->m_pZList->RunNxtRef(&RRun);
            }
            return false;
        }
        return false;
    }
    if (m_rInvalidatingItem) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(m_rInvalidatingItem);
        if (pGeom) {
            if (IsGeomType<ZItem>(pGeom)) {
                if (pHitman->IsItemInInventory(m_rInvalidatingItem)) {
                    return false;
                }
            } else if (IsGeomType<ZItemTemplate>(pGeom)) {
                if (pHitman->IsItemTemplateInInventory(m_rInvalidatingItem)) {
                    return false;
                }
            }
        }
    }
    return true;
}

// 0x002f050c: CMetalDetectorAudioDef::Init (20 bytes)
void CMetalDetectorAudioDef::Init() {
    DeactivateFrameUpdate();
}

// 0x002f0520: CMetalDetectorAudioDef::Command (8 bytes)
int32 CMetalDetectorAudioDef::Command(ZMSG Msg, void *pData) { return 0; }

// 0x002f0528: __static_initialization_and_destruction_0 (1656 bytes)

// 0x002f0ba0: global constructors keyed to ZFriskBox::m_Id (28 bytes)

// 0x002f0bbc: global destructors keyed to ZFriskBox::m_Id (28 bytes)

// 0x0045edd0: ZFriskBox::~ZFriskBox (108 bytes)
ZFriskBox::~ZFriskBox() {}

// 0x0045ee3c: ZFriskBox::~ZFriskBox (112 bytes)

// 0x0045eeac: ZModifiableCloth::~ZModifiableCloth (36 bytes)
ZModifiableCloth::~ZModifiableCloth() {}

// 0x0045eed0: ZModifiableCloth::~ZModifiableCloth (52 bytes)

// 0x0045ef04: ZFriskBox::GetProperties (12 bytes)
const ZPropertyInfo &ZFriskBox::GetProperties() const {
    return Info;
}

// 0x0045ef10: ZFriskBox::GetObjectId (12 bytes)
TypeID ZFriskBox::GetObjectId() const {
    return m_Id;
}

// 0x0045ef1c: ZFriskBox::GetObjectIdAndMask (28 bytes)
void ZFriskBox::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045ef38: ZFriskBox::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZFriskBox::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045ef44: ZModifiableCloth::GetProperties (12 bytes)
const ZPropertyInfo &ZModifiableCloth::GetProperties() const {
    return Info;
}

// 0x0045ef50: ZModifiableCloth::GetObjectId (12 bytes)
TypeID ZModifiableCloth::GetObjectId() const {
    return m_Id;
}

// 0x0045ef5c: ZModifiableCloth::GetObjectIdAndMask (28 bytes)
void ZModifiableCloth::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045ef78: ZModifiableCloth::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZModifiableCloth::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045ef84: CMetalDetectorAudioDef::GetProperties (12 bytes)
const ZPropertyInfo &CMetalDetectorAudioDef::GetProperties() const {
    return Info;
}

// 0x0045ef90: CMetalDetectorAudioDef::~CMetalDetectorAudioDef (36 bytes)
CMetalDetectorAudioDef::~CMetalDetectorAudioDef() {}

// 0x0045eff4: CMetalDetectorAudioDef::CopyData (20 bytes)
void CMetalDetectorAudioDef::CopyData(ZEventBase *pSource) {
    CMetalDetectorAudioDef *source = static_cast<CMetalDetectorAudioDef *>(pSource);
    m_iScannerLoop = source->m_iScannerLoop;
    m_iWeaponFound = source->m_iWeaponFound;
}

// 0x0045f008: ZGeomValidator<ZFriskBox>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZFriskBox>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045f01c: ZGeomValidator<ZModifiableCloth>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZModifiableCloth>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045f030: ZFactoryProducer<ZFriskBox>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZFriskBox>::Create(ZGEOMCLASSINFO &);

// 0x0045f078: ZFactoryProducer<ZModifiableCloth>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZModifiableCloth>::Create(ZGEOMCLASSINFO &);

// 0x0045f0c0: ZFactoryProducer<CMetalDetectorAudioDef>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<CMetalDetectorAudioDef>::Create(ZROUTCLASSINFO &);

// 0x0045f124: znew_placement<ZFriskBox, char const*, ZBaseGeom*> (48 bytes)
template ZFriskBox *znew_placement<ZFriskBox, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0045f154: znew_placement<ZModifiableCloth, char const*, ZBaseGeom*> (48 bytes)
template ZModifiableCloth *znew_placement<ZModifiableCloth, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

