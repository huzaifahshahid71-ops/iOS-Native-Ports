#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/lightswitch.h"
#include "hitman3/background/affectedbylightswitch.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/action.h"
#include "openblood/crt.h"

ZROUTCLASSINFO ZGEOM_LightSwitch_ClassInfo("ZGEOM_LightSwitch", sizeof(ZLightSwitch), 0,
    "LightSwitch", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZLightSwitch> ZLightSwitch_Producer("ZGEOM_LightSwitch", ZGEOM_LightSwitch_ClassInfo);
ZFactoryProducer<ZLightSwitch> ZLightSwitch_Producer2("LightSwitch", ZGEOM_LightSwitch_ClassInfo);
ZMessageResolver ZLightSwitch::s_msgToggleOn("ToggleOn");
ZMessageResolver ZLightSwitch::s_msgToggleOff("ToggleOff");
ZMessageResolver ZLightSwitch::s_msgToggleOnAsFriends("ToggleOnAsFriends");
ZMessageResolver ZLightSwitch::s_msgToggleOffAsFriends("ToggleOffAsFriends");
ZMessageResolver ZLightSwitch::s_msgActionMessage("ToggleLight");
ZMessageResolver ZLightSwitch::s_msgActivateDelayed("ActivateDelayed");
ZMessageResolver ZLightSwitch::s_msgDeactivateDelayed("DeactivateDelayed");
ZMessageResolver ZLightSwitch::s_msgMainPowerOn("MainPowerOn");
ZMessageResolver ZLightSwitch::s_msgMainPowerOff("MainPowerOff");

// 0x002f1314: ZLightSwitch::ZLightSwitch (180 bytes)
ZLightSwitch::ZLightSwitch()
    : m_AffectedRooms(5, 0), m_OnGeoms(1, 0), m_OffGeoms(1, 0), m_FriendSwitches(2, 0), m_List(5, 0), m_Subscribers(1, 0) {
    m_bAllBroken = false;
    m_pParentSwitch = 0;
    m_bState = true;
    m_fDelay = 0.1f;
    m_bMainPower = true;
}

// 0x002f13c8: ZLightSwitch::~ZLightSwitch (112 bytes)
ZLightSwitch::~ZLightSwitch() {}

// 0x002f14b8: ZLightSwitch::Init (740 bytes)
void ZLightSwitch::Init() {
    ZROOM *pRoom = GetBaseGeom()->GetOwnerRoom();
    if (!m_pParentSwitch) {
        if (pRoom != g_pEngineData->m_pRoot) {
            const ZBaseGeom *pBaseGeom;
            REF rSwitch;
            RefRun RRun;

            if (!m_AffectedRooms.Exists(pRoom->GetRef()))
                m_AffectedRooms.Add(pRoom->GetRef());
            for (pBaseGeom = m_pBaseGeom->Parent()->m_pBaseGeom; pBaseGeom; m_pBaseGeom->Parent()->RecurGetNext(&pBaseGeom)) {
                if (!IsGeomType<ZGROUP>(pBaseGeom)) {
                    if (strcasecmp(m_pBaseGeom->Name(), BaseGeomName(pBaseGeom)) != 0) {
                        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
                        if (pGeom->FindEvent("LightSwitch"))
                            m_FriendSwitches.Add(pGeom->GetRef());
                    }
                }
            }
            if (&m_FriendSwitches) {
                (&m_FriendSwitches)->RunInitNxtRef(&RRun);
                for (rSwitch = (&m_FriendSwitches)->RunNxtRef(&RRun); RRun._RunPtr; rSwitch = (&m_FriendSwitches)->RunNxtRef(&RRun)) {
                    ZGEOM *pGeom = ZGEOM::RefToPtr(rSwitch);
                    if (pGeom)
                        static_cast<ZLightSwitch *>(pGeom->FindEvent("LightSwitch"))->SetParent(m_pBaseGeom);
                }
            }
        }
        if (m_OnGeoms.Count() > 0)
            AddOnGeoms(&m_OnGeoms);
        if (m_OffGeoms.Count() > 0)
            AddOffGeoms(&m_OffGeoms);
    } else {
        ZLightSwitch *pLightSwitch = static_cast<ZLightSwitch *>(m_pParentSwitch->FindEvent("LightSwitch"));
        if (!m_bInitiallyOn)
            pLightSwitch->SetInitiallyOn(false);
        if (m_AffectedRooms.Count() > 0) {
            pLightSwitch->AddAffectedRooms(&m_AffectedRooms);
            m_AffectedRooms.Clear();
        }
        if (m_OnGeoms.Count() > 0) {
            pLightSwitch->AddOnGeoms(&m_OnGeoms);
            m_OnGeoms.Clear();
        }
        if (m_OffGeoms.Count() > 0) {
            pLightSwitch->AddOffGeoms(&m_OffGeoms);
            m_OffGeoms.Clear();
        }
    }
}

// 0x002f179c: ZLightSwitch::Init2 (580 bytes)
void ZLightSwitch::Init2() {
    if (!m_pParentSwitch) {
        PopulateOnOffLists();
        if (&m_OnGeoms) {
            RefRun run;
            (&m_OnGeoms)->RunInitNxtRef(&run);
            REF rOnGeom = (&m_OnGeoms)->RunNxtRef(&run);
            while (run._RunPtr) {
                if (!rOnGeom) {
                    (&m_OnGeoms)->RunDelRef(&run);
                } else {
                    ZGEOM *pOnGeom = ZGEOM::RefToPtr(rOnGeom);
                    if (pOnGeom->FindEvent("AffectedByLightSwitch")) {
                        if (!m_List.Exists(rOnGeom))
                            m_List.Add(rOnGeom);
                        (&m_OnGeoms)->RunDelRef(&run);
                    }
                }
                rOnGeom = (&m_OnGeoms)->RunNxtRef(&run);
            }
        }
        if (&m_OffGeoms) {
            RefRun run;
            (&m_OffGeoms)->RunInitNxtRef(&run);
            REF rOffGeom = (&m_OffGeoms)->RunNxtRef(&run);
            while (run._RunPtr) {
                if (!rOffGeom) {
                    (&m_OffGeoms)->RunDelRef(&run);
                } else {
                    ZGEOM *pOffGeom = ZGEOM::RefToPtr(rOffGeom);
                    if (pOffGeom->FindEvent("AffectedByLightSwitch")) {
                        if (!m_List.Exists(rOffGeom))
                            m_List.Add(rOffGeom);
                        (&m_OffGeoms)->RunDelRef(&run);
                    }
                }
                rOffGeom = (&m_OffGeoms)->RunNxtRef(&run);
            }
        }
        m_bState = m_bInitiallyOn;
    }
    ZROOM *pRoom = GetBaseGeom()->GetOwnerRoom();
    if (!pRoom)
        return;
    if (pRoom == g_pEngineData->m_pRoot)
        return;
    ZAction::AddAction(m_pBaseGeom, "AllLevels/Actions/ToggleLight", "ToggleLight",
        AT_USELIGHTSWITCH, s_msgActionMessage.m_MessageID, GetBaseGeom()->GetRef(), 100, 50)
        ->Show();
}

// 0x002f19e0: ZLightSwitch::PostInit (104 bytes)
void ZLightSwitch::PostInit() {
    if (!m_pParentSwitch) {
        Toggle(false, false);
        SendMessageToFriendSwitches(m_bState ? s_msgToggleOn : s_msgToggleOff, true);
    }
}

// 0x002f1a48: ZLightSwitch::Command (840 bytes)
int32 ZLightSwitch::Command(ZMSG Msg, void *pData) {
    if (!m_pParentSwitch) {
        if (Msg == MSG_LightSwitchSubscribe) {
            if (pData) {
                if (*static_cast<REF *>(pData) != 0) {
                    if (!m_Subscribers.Exists(*static_cast<REF *>(pData)))
                        m_Subscribers.Add(*static_cast<REF *>(pData));
                }
            }
            return 0;
        } else if (Msg == s_msgActivateDelayed) {
            m_bState = false;
            ActivateFrameUpdate(false);
            return 0;
        } else if (Msg == s_msgDeactivateDelayed) {
            m_bState = true;
            ActivateFrameUpdate(false);
            return 0;
        } else if (Msg == s_msgToggleOn || Msg == s_msgToggleOff) {
            PlaySwitchSound();
            if (Msg == s_msgToggleOn) {
                if (m_bState)
                    return 0;
                m_bState = true;
            } else if (Msg == s_msgToggleOff) {
                if (!m_bState)
                    return 0;
                m_bState = false;
            }
            Toggle(false, false);
            NotifyLevelControl(false);
            SendMessageToFriendSwitches(Msg, true);
            return 0;
        } else if (Msg == s_msgActionMessage) {
            PlaySwitchSound();
            m_bState = !m_bState;
            Toggle(false, false);
            NotifyLevelControl(false);
            if (m_bState)
                SendMessageToFriendSwitches(s_msgToggleOn, true);
            else
                SendMessageToFriendSwitches(s_msgToggleOff, true);
            return 0;
        } else if (Msg == s_msgMainPowerOn && !m_bMainPower) {
            m_bMainPower = true;
            if (m_bState && !m_bAllBroken) {
                Toggle(false, false);
                NotifyLevelControl(false);
            }
            return 0;
        } else if (Msg == s_msgMainPowerOff && m_bMainPower) {
            m_bMainPower = false;
            if (m_bState && !m_bAllBroken) {
                Toggle(false, true);
                NotifyLevelControl(true);
            }
            SetLightStateInAffectedRooms(eBroken);
            return 0;
        }
    } else if (Msg == s_msgActivateDelayed || Msg == s_msgDeactivateDelayed || Msg == s_msgMainPowerOn || Msg == s_msgMainPowerOff) {
        m_pParentSwitch->SendCommand(Msg, 0, 0);
    } else if (Msg == s_msgActionMessage) {
        PlaySwitchSound();
        SendMessageToFriendSwitches(Msg, false);
    } else if (Msg == s_msgToggleOn) {
        PlaySwitchSound();
        SendMessageToFriendSwitches(Msg, false);
    } else if (Msg == s_msgToggleOff) {
        PlaySwitchSound();
        SendMessageToFriendSwitches(Msg, false);
    } else if (Msg != s_msgToggleOnAsFriends) {
        if (Msg == s_msgToggleOffAsFriends) {
            if (m_bState)
                m_bState = false;
        }
    } else if (!m_bState) {
        m_bState = true;
    }
    return 0;
}

// 0x002f1d90: ZLightSwitch::FrameUpdate (140 bytes)
void ZLightSwitch::FrameUpdate() {
    if (m_fDelay > 0.0f) {
        m_fDelay -= g_pSysInterface->m_fActualTimeDelta;
        return;
    }
    if (m_List.Count() == 0) {
        DeactivateFrameUpdate();
    }
    m_fDelay = 0.1f;
    Toggle(true, false);
}

// 0x002f1e1c: ZLightSwitch::IsSubscribed (104 bytes)
bool ZLightSwitch::IsSubscribed(ZHM3Actor *pActor) const {
    bool subscribed = false;
    if (pActor) {
        subscribed = true;
        if (m_Subscribers.Count()) {
            subscribed = m_Subscribers.Exists(pActor->GetRef());
        }
    }
    return subscribed;
}

// 0x002f1e84: ZLightSwitch::Toggle (600 bytes)
void ZLightSwitch::Toggle(bool bFirstOnly, bool bMainPowerJustSetOff) {
    bool bState;
    REF rGeom;
    RefRun RRun;

    if (m_bAllBroken)
        return;
    if (!m_bMainPower) {
        if (!bMainPowerJustSetOff)
            return;
    }
    RemoveBrokenLights();
    bState = m_bMainPower ? m_bState : false;
    if (&m_List) {
        (&m_List)->RunInitNxtRef(&RRun);
        for (rGeom = (&m_List)->RunNxtRef(&RRun); RRun._RunPtr; rGeom = (&m_List)->RunNxtRef(&RRun)) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
            static_cast<ZAffectedByLightSwitch *>(
                pGeom->FindEvent("AffectedByLightSwitch"))
                ->SetActive(bState);
            if (bFirstOnly) {
                (&m_List)->RunDelRef(&RRun);
                break;
            }
        }
    }
    if (&m_OnGeoms) {
        REF rOnGeom;
        RefRun RRun;
        (&m_OnGeoms)->RunInitNxtRef(&RRun);
        for (rOnGeom = (&m_OnGeoms)->RunNxtRef(&RRun); RRun._RunPtr; rOnGeom = (&m_OnGeoms)->RunNxtRef(&RRun)) {
            ZGEOM *pOnGeom = ZGEOM::RefToPtr(rOnGeom);
            if (!pOnGeom) {
                (&m_OnGeoms)->RunDelRef(&RRun);
            } else {
                ZAffectedByLightSwitch::SetActive(pOnGeom, bState);
                if (bFirstOnly) {
                    (&m_OnGeoms)->RunDelRef(&RRun);
                    break;
                }
            }
        }
    }
    if (&m_OffGeoms) {
        REF rOffGeom;
        RefRun RRun;
        (&m_OffGeoms)->RunInitNxtRef(&RRun);
        for (rOffGeom = (&m_OffGeoms)->RunNxtRef(&RRun); RRun._RunPtr; rOffGeom = (&m_OffGeoms)->RunNxtRef(&RRun)) {
            ZGEOM *pOffGeom = ZGEOM::RefToPtr(rOffGeom);
            if (!pOffGeom) {
                (&m_OffGeoms)->RunDelRef(&RRun);
            } else {
                ZAffectedByLightSwitch::SetActive(pOffGeom, !bState);
                if (bFirstOnly) {
                    (&m_OffGeoms)->RunDelRef(&RRun);
                    break;
                }
            }
        }
    }
    SetLightStateInAffectedRooms(m_bState ? eOn : eOff);
}

// 0x002f20dc: QSortCompareFunc_ActorSwitchDist (44 bytes)
int QSortCompareFunc_ActorSwitchDist(const void *elem1, const void *elem2) {
    const SActorSwitchDist *pFirst = static_cast<const SActorSwitchDist *>(elem1);
    const SActorSwitchDist *pSecond = static_cast<const SActorSwitchDist *>(elem2);
    if (pFirst->fDist < pSecond->fDist) {
        return -1;
    }
    if (pSecond->fDist < pFirst->fDist) {
        return 1;
    }
    return 0;
}

// 0x002f2108: ZLightSwitch::NotifyLevelControl (380 bytes)
void ZLightSwitch::NotifyLevelControl(bool bLightJustBroke) {
    if (m_pParentSwitch)
        return;
    if (m_bAllBroken || !m_bMainPower) {
        if (!bLightJustBroke)
            return;
    }
    enum { MaxNotifiedActors = 8 };
    SActorSwitchDist List[MaxNotifiedActors];
    SActorSwitchDist *pDist = List;
    int i;
    for (i = MaxNotifiedActors - 1; i != -1; i--) {
        pDist->rActor = 0;
        pDist->rSwitch = 0;
        pDist->fDist = 0.0f;
        pDist++;
    }
    FindActors(List, MaxNotifiedActors);
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (!pLevelControl)
        return;
    ZGEOM *pGeom = pLevelControl->m_pBaseGeom;
    REF ractor1 = List[0].rActor;
    REF ractor2 = List[1].rActor;
    REF ractor3 = List[2].rActor;
    REF ractor4 = List[3].rActor;
    REF ractor5 = List[4].rActor;
    REF ractor6 = List[5].rActor;
    REF ractor7 = List[6].rActor;
    REF ractor8 = List[7].rActor;
    REF rswitch1 = List[0].rSwitch;
    REF rswitch2 = List[1].rSwitch;
    REF rswitch3 = List[2].rSwitch;
    REF rswitch4 = List[3].rSwitch;
    REF rswitch5 = List[4].rSwitch;
    REF rswitch6 = List[5].rSwitch;
    REF rswitch7 = List[6].rSwitch;
    REF rswitch8 = List[7].rSwitch;
    int istate;
    if (!m_bAllBroken && m_bMainPower)
        istate = m_bState;
    else
        istate = eBroken;
    zmsg_levelctrl_lightswitchchanged _xmit_data;
    _xmit_data.ractor1 = ractor1;
    _xmit_data.ractor2 = ractor2;
    _xmit_data.ractor3 = ractor3;
    _xmit_data.ractor4 = ractor4;
    _xmit_data.ractor5 = ractor5;
    _xmit_data.ractor6 = ractor6;
    _xmit_data.ractor7 = ractor7;
    _xmit_data.ractor8 = ractor8;
    _xmit_data.rswitch1 = rswitch1;
    _xmit_data.rswitch2 = rswitch2;
    _xmit_data.rswitch3 = rswitch3;
    _xmit_data.rswitch4 = rswitch4;
    _xmit_data.rswitch5 = rswitch5;
    _xmit_data.rswitch6 = rswitch6;
    _xmit_data.rswitch7 = rswitch7;
    _xmit_data.rswitch8 = rswitch8;
    _xmit_data.istate = istate;
    pGeom->SendCommand(MSG_LevelCtrlLightSwitchChanged, &_xmit_data, 0);
}

// 0x002f2284: ZLightSwitch::FindActors (964 bytes)
void ZLightSwitch::FindActors(SActorSwitchDist *pList, unsigned int iMaxActors) {
    const float fMaxActorDistance = 2000.0f;
    uint32 iNumActors = 0;
    ZGEOM *pSwitch = m_pBaseGeom;
    float fLargestDistance = 0.0f;
    uint32 iLargestIndex = 999;
    if (&m_AffectedRooms) {
        RefRun roomRun;
        (&m_AffectedRooms)->RunInitNxtRef(&roomRun);
        REF rRoom = (&m_AffectedRooms)->RunNxtRef(&roomRun);
        while (roomRun._RunPtr) {
            ZROOM *pRoom = static_cast<ZROOM *>(ZGEOM::RefToPtr(rRoom));
            ZPoolAllocRefTab *pGeoms = pRoom->m_pDynamicGeoms;
            if (pGeoms) {
                RefRun geomRun;
                pGeoms->RunInitNxtRef(&geomRun);
                REF rGeom = pGeoms->RunNxtRef(&geomRun);
                while (geomRun._RunPtr) {
                    ZBaseGeom *pBaseGeom = reinterpret_cast<ZBaseGeom *>(rGeom);
                    if (IsGeomType<ZGROUP>(pBaseGeom)) {
                        for (ZBaseGeom *pGroupMember =
                                 static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom)->m_pGroupFirst;
                            pGroupMember; pGroupMember = pGroupMember->Next()) {
                            if (IsGeomType<ZHM3Actor>(pGroupMember)) {
                                ZGEOM *pActorGeom = pGroupMember->m_pExtraGeom;
                                if (IsSubscribed(static_cast<ZHM3Actor *>(pActorGeom))) {
                                    float fDist = pActorGeom->GetDistanceToObject(pSwitch);
                                    if (fDist > fMaxActorDistance)
                                        continue;
                                    REF rSwitch = m_pBaseGeom->GetRef();
                                    if (&m_FriendSwitches) {
                                        RefRun friendRun;
                                        (&m_FriendSwitches)->RunInitNxtRef(&friendRun);
                                        REF rFriendSwitch = (&m_FriendSwitches)->RunNxtRef(&friendRun);
                                        while (friendRun._RunPtr) {
                                            ZGEOM *pFriendSwitch = ZGEOM::RefToPtr(rFriendSwitch);
                                            float fFriendDist =
                                                pFriendSwitch->GetDistanceToObject(pActorGeom);
                                            if (fFriendDist < fDist) {
                                                fDist = fFriendDist;
                                                rSwitch = rFriendSwitch;
                                            }
                                            rFriendSwitch = (&m_FriendSwitches)->RunNxtRef(&friendRun);
                                        }
                                    }
                                    if (fDist < fLargestDistance || iNumActors < iMaxActors) {
                                        if (iNumActors < iMaxActors) {
                                            if (fDist > fLargestDistance) {
                                                fLargestDistance = fDist;
                                                iLargestIndex = iNumActors;
                                            }
                                            pList[iNumActors].rActor = pActorGeom->GetRef();
                                            pList[iNumActors].rSwitch = rSwitch;
                                            pList[iNumActors].fDist = fDist;
                                            iNumActors++;
                                        } else {
                                            pList[iLargestIndex].rActor = pActorGeom->GetRef();
                                            pList[iLargestIndex].rSwitch = rSwitch;
                                            pList[iLargestIndex].fDist = fDist;
                                            float fNewLargestDist = 0.0f;
                                            uint32 iNewLargestIndex = 0;
                                            for (uint32 i = 0; i < iMaxActors; i++) {
                                                if (pList[i].fDist > fNewLargestDist) {
                                                    fNewLargestDist = pList[i].fDist;
                                                    iNewLargestIndex = i;
                                                }
                                            }
                                            fLargestDistance = fNewLargestDist;
                                            iLargestIndex = iNewLargestIndex;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    rGeom = pGeoms->RunNxtRef(&geomRun);
                }
            }
            rRoom = (&m_AffectedRooms)->RunNxtRef(&roomRun);
        }
    }
    qsort(pList, iNumActors, sizeof(SActorSwitchDist), QSortCompareFunc_ActorSwitchDist);
}

// 0x002f2648: ZLightSwitch::PopulateOnOffLists (520 bytes)
void ZLightSwitch::PopulateOnOffLists() {
    m_List.Clear();
    if (&m_AffectedRooms) {
        RefRun run;
        (&m_AffectedRooms)->RunInitNxtRef(&run);
        REF rGeom = (&m_AffectedRooms)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
            if (pGeom && IsGeomType<ZROOM>(pGeom)) {
                ZROOM *pRoom = static_cast<ZROOM *>(pGeom);
                pRoom->m_LightSwitches.Add(m_pBaseGeom->GetRef());
                if (&m_FriendSwitches) {
                    RefRun friendRun;
                    (&m_FriendSwitches)->RunInitNxtRef(&friendRun);
                    REF rSwitch = (&m_FriendSwitches)->RunNxtRef(&friendRun);
                    while (friendRun._RunPtr) {
                        ZGEOM *pSwitch = ZGEOM::RefToPtr(rSwitch);
                        if (pSwitch)
                            pRoom->m_LightSwitches.Add(pSwitch->GetRef());
                        rSwitch = (&m_FriendSwitches)->RunNxtRef(&friendRun);
                    }
                }
                const ZBaseGeom *pChildGeom = pGeom->m_pBaseGeom;
                while (pChildGeom) {
                    if (pChildGeom) {
                        ZAffectedByLightSwitch *pAffected = static_cast<ZAffectedByLightSwitch *>(
                            pChildGeom->m_pExtraGeom->FindEvent("AffectedByLightSwitch"));
                        if (pAffected && !pAffected->m_bAssigned) {
                            if (!m_List.Exists(ZGeomBuffer::m_Instance->GeomPtrToRef(pChildGeom))) {
                                m_List.Add(ZGeomBuffer::m_Instance->GeomPtrToRef(pChildGeom));
                                pAffected->m_bAssigned = true;
                            }
                        }
                    }
                    pGeom->RecurGetNext(&pChildGeom);
                }
            }
            rGeom = (&m_AffectedRooms)->RunNxtRef(&run);
        }
    }
}

// 0x002f2850: ZLightSwitch::SendMessageToFriendSwitches (256 bytes)
void ZLightSwitch::SendMessageToFriendSwitches(ZMSG Msg, bool bConvert) {
    if (bConvert) {
        if (Msg == s_msgToggleOn) {
            Msg = s_msgToggleOnAsFriends;
        } else if (Msg == s_msgToggleOff) {
            Msg = s_msgToggleOffAsFriends;
        }
    }
    if (m_pParentSwitch) {
        m_pParentSwitch->SendCommand(Msg, 0, 0);
    } else if (&m_FriendSwitches) {
        RefRun run;
        (&m_FriendSwitches)->RunInitNxtRef(&run);
        REF rFriend = (&m_FriendSwitches)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pFriend = ZGEOM::RefToPtr(rFriend);
            if (pFriend) {
                pFriend->SendCommand(Msg, 0, 0);
            }
            rFriend = (&m_FriendSwitches)->RunNxtRef(&run);
        }
    }
}

// 0x002f2950: ZLightSwitch::PlaySwitchSound (192 bytes)
void ZLightSwitch::PlaySwitchSound() {
    if (m_rSwitchSound) {
        V3 vSoundPos;
        ZBaseGeom *pCenterGeom = m_pBaseGeom->m_pBaseGeom;
        const float *pCenter = pCenterGeom->m_vCen;
        float x = pCenterGeom->m_vCen[0];
        float y = pCenter[1];
        float z = pCenter[2];
        vSoundPos[0] = x;
        vSoundPos[1] = y;
        vSoundPos[2] = z;
        vmtmul(vSoundPos, pCenterGeom->m_mMat);
        ZBaseGeom *pBaseGeom = m_pBaseGeom->m_pBaseGeom;
        const float *pPos = pBaseGeom->m_vPos;
        vSoundPos[0] += pBaseGeom->m_vPos[0];
        vSoundPos[1] += pPos[1];
        vSoundPos[2] += pPos[2];
        pBaseGeom->ParentGroup()->AddSound3d(pBaseGeom->m_mMat, vSoundPos, m_rSwitchSound, 0, 0, 0);
    }
}

// 0x002f2a10: ZLightSwitch::SetLightStateInAffectedRooms (224 bytes)
void ZLightSwitch::SetLightStateInAffectedRooms(uint32 iState) {
    if (&m_AffectedRooms) {
        RefRun run;
        (&m_AffectedRooms)->RunInitNxtRef(&run);
        REF rRoom = (&m_AffectedRooms)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pRoom = ZGEOM::RefToPtr(rRoom);
            if (pRoom && IsGeomType<ZROOM>(pRoom)) {
                static_cast<ZROOM *>(pRoom)->m_iLightState = iState;
            }
            rRoom = (&m_AffectedRooms)->RunNxtRef(&run);
        }
    }
}

// 0x002f2af0: ZLightSwitch::AddAffectedRooms (188 bytes)
void ZLightSwitch::AddAffectedRooms(REFTAB *pRooms) {
    if (pRooms) {
        RefRun run;
        pRooms->RunInitNxtRef(&run);
        REF rRoom = pRooms->RunNxtRef(&run);
        while (run._RunPtr) {
            if (!m_AffectedRooms.Exists(rRoom)) {
                m_AffectedRooms.Add(rRoom);
            }
            rRoom = pRooms->RunNxtRef(&run);
        }
    }
}

// 0x002f2bac: ZLightSwitch::AddOnGeoms (260 bytes)
void ZLightSwitch::AddOnGeoms(REFTAB *pGeoms) {
    if (pGeoms) {
        RefRun run;
        pGeoms->RunInitNxtRef(&run);
        REF rGeom = pGeoms->RunNxtRef(&run);
        while (run._RunPtr) {
            if (!rGeom) {
                pGeoms->RunDelRef(&run);
            } else {
                if (!m_OnGeoms.Exists(rGeom)) {
                    m_OnGeoms.Add(rGeom);
                }
                ZAffectedByLightSwitch *pAffected = static_cast<ZAffectedByLightSwitch *>(ZGEOM::RefToPtr(rGeom)->FindEvent("AffectedByLightSwitch"));
                if (pAffected) {
                    pAffected->m_bAssigned = true;
                }
            }
            rGeom = pGeoms->RunNxtRef(&run);
        }
    }
}

// 0x002f2cb0: ZLightSwitch::AddOffGeoms (260 bytes)
void ZLightSwitch::AddOffGeoms(REFTAB *pGeoms) {
    if (pGeoms) {
        RefRun run;
        pGeoms->RunInitNxtRef(&run);
        REF rGeom = pGeoms->RunNxtRef(&run);
        while (run._RunPtr) {
            if (!rGeom) {
                pGeoms->RunDelRef(&run);
            } else {
                if (!m_OffGeoms.Exists(rGeom)) {
                    m_OffGeoms.Add(rGeom);
                }
                ZAffectedByLightSwitch *pAffected = static_cast<ZAffectedByLightSwitch *>(ZGEOM::RefToPtr(rGeom)->FindEvent("AffectedByLightSwitch"));
                if (pAffected) {
                    pAffected->m_bAssigned = true;
                }
            }
            rGeom = pGeoms->RunNxtRef(&run);
        }
    }
}

// 0x002f2db4: ZLightSwitch::CheckIfAllBroken (188 bytes)
void ZLightSwitch::CheckIfAllBroken() {
    if (m_pParentSwitch) {
        static_cast<ZLightSwitch *>(m_pParentSwitch->FindEvent("LightSwitch"))->CheckIfAllBroken();
        return;
    }
    RemoveBrokenLights();
    if (m_List.Count() <= 0 && m_bState) {
        if (m_bMainPower) {
            m_bState = false;
            Toggle(false, false);
            SetLightStateInAffectedRooms(eBroken);
        }
        m_bAllBroken = true;
        if (m_bMainPower) {
            NotifyLevelControl(true);
        }
    }
}

// 0x002f2e70: ZLightSwitch::RemoveBrokenLights (176 bytes)
void ZLightSwitch::RemoveBrokenLights() {
    if (&m_List) {
        RefRun run;
        (&m_List)->RunInitNxtRef(&run);
        REF rLight = (&m_List)->RunNxtRef(&run);
        while (run._RunPtr) {
            if (!ZGEOM::RefToPtr(rLight)->FindEvent("AffectedByLightSwitch")) {
                (&m_List)->RunDelRef(&run);
            }
            rLight = (&m_List)->RunNxtRef(&run);
        }
    }
}

// 0x002f2f20: __static_initialization_and_destruction_0 (1336 bytes)

// 0x002f3458: global constructors keyed to ZGEOM_LightSwitch_ClassInfo (28 bytes)

// 0x002f3474: global destructors keyed to ZGEOM_LightSwitch_ClassInfo (28 bytes)

// 0x0045f464: ZLightSwitch::GetProperties (12 bytes)
const ZPropertyInfo &ZLightSwitch::GetProperties() const {
    return Info;
}

// 0x0045f470: ZFactoryProducer<ZLightSwitch>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZLightSwitch>::Create(ZROUTCLASSINFO &);

