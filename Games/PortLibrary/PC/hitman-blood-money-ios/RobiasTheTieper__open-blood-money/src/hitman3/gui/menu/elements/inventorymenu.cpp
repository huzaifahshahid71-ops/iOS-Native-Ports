#include "hitman3/gui/menu/elements/inventorymenu.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsbase/zcamera.h"
#include "hitman3/characters/hm3items.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/globals/globals.h"
#include "engine/geomsbase/zgroup.h"
#include "hitman3/gui/guitool.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/renderviewbase.h"
#include "engine/drawing/renderbase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/audio/sounddefowner.h"
#include "hitman3/gui/osdsound.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/zwindows/winsys.h"
#include "engine/audio/soundengine/sound.h"
#include "openblood/replaceable.h"

// 0x003c9158: ZHM3InventoryMenu::ZHM3InventoryMenu (236 bytes)
ZHM3InventoryMenu::ZHM3InventoryMenu() {
    ZNavigator();
    m_msgGetInventoryListPtr = g_pEngineData->RegisterZMsg("MSG_GETINVENTORYLISTPTR", 0, 0, 0);
    m_lCurrentFocused = 0;
    m_fNextItemPrio = 0.0f;
    m_fNextWeaponPrio = 1000.0f;
    m_bCreateItems = true;
    m_bTurning = false;
    m_lDir = 0;
    m_eLastItemType = eHM3CC_FiberWire_01;
    m_fLastFrame = 0.0f;
    m_lOldFocused = 0;
    m_iCoinIndex = 0;
    for (int i = 0; i < 10; i++)
        m_apCoins[i] = 0;
    m_bInitialized = false;
    m_bForceCancel = false;
}

// 0x003c9244: ZHM3InventoryMenu::Update (68 bytes)
void ZHM3InventoryMenu::Update(bool) {
    if (m_bInitialized) {
        SpinCircle(false);
        UpdateItemView();
    }
}

// 0x003c9288: ZHM3InventoryMenu::Click (240 bytes)
void ZHM3InventoryMenu::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (!m_bInitialized)
        return;
    if (m_fMenuOpenTime != 0.0f) {
        if (m_fMenuOpenTime + 0.1f < g_pSysInterface->m_fActualTime)
            m_fMenuOpenTime = 0.0f;
    }
    if (m_fMenuOpenTime != 0.0f)
        return;
    switch (eEvent) {
    case eZW_LEFT:
    case eZW_MWHEELUP:
        TurnLeft(1);
        UpdateItemInfo();
        break;
    case eZW_RIGHT:
    case eZW_MWHEELDOWN:
        TurnRight(1);
        UpdateItemInfo();
        break;
    }
}

// 0x003c9378: ZHM3InventoryMenu::Setup (1044 bytes)
ZGUIElementLink ZHM3InventoryMenu::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->AddRecieveAllInput(this);
    g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Inventory_Open);
    zstring szLocaleKey;
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetSystem()->SetShowMouse(false);
    m_pParent = pParent;
    m_pResourceManager = pResourceManager;
    m_fMenuOpenTime = g_pSysInterface->m_fActualTime;
    ZColorSet *pColorSetLightBluegreen = g_pGameData->m_pMenuElements->GetColorSet("LightBluegreen");
    float fXOffset = 76.0f;
    float fYOffset = 12.0f;
    v2copy(m_v2DefaultPos, v2Pos);
    V2 v2OffsetPos;
    V2 v2LocalPos;
    for (int i = 0; i < NUM_OF_TEXTOBJ; i++) {
        switch (i) {
        case ITEMNAME:
            v2OffsetPos[0] = 84.0f;
            v2OffsetPos[1] = fYOffset;
            v2add(v2LocalPos, m_v2DefaultPos, v2OffsetPos);
            m_apText[i] = pResourceManager->GetTextGroup(v2LocalPos, m_pColorSet, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
            break;
        case ITEMELABORATION:
            v2OffsetPos[0] = 178.0f;
            v2OffsetPos[1] = fYOffset;
            v2add(v2LocalPos, m_v2DefaultPos, v2OffsetPos);
            m_apText[i] = pResourceManager->GetTextGroup(v2LocalPos, pColorSetLightBluegreen, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
            break;
        case AMMOLEFT:
            v2OffsetPos[0] = fXOffset;
            v2OffsetPos[1] = 36.0f + (i - AMMOLEFT) * 18.0f;
            m_pDescription = pResourceManager->GetTextGroup(v2LocalPos, m_pColorSet, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_TEXT, true, ZResourceManager::ELEFT);
        case AMMO:
        case CAPACITY:
        case LENGTH:
            v2OffsetPos[0] = fXOffset;
            v2OffsetPos[1] = 36.0f + (i - AMMOLEFT) * 18.0f;
            v2add(v2LocalPos, m_v2DefaultPos, v2OffsetPos);
            m_apText[i] = pResourceManager->GetTextGroup(v2LocalPos, m_pColorSet, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
            break;
        case WEIGHT:
        case CONCEALABLE:
        case TWOHANDED:
            v2OffsetPos[0] = 286.0f;
            v2OffsetPos[1] = 36.0f + (i - WEIGHT) * 18.0f;
            v2add(v2LocalPos, m_v2DefaultPos, v2OffsetPos);
            m_apText[i] = pResourceManager->GetTextGroup(v2LocalPos, m_pColorSet, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
            break;
        }
        if (i < AMMOLEFT)
            continue;
        v2OffsetPos[0] = 0.0f;
        v2OffsetPos[1] = 0.0f;
        v2add(v2LocalPos, v2LocalPos, v2OffsetPos);
        m_apTypeText[i - AMMOLEFT] = pResourceManager->GetTextGroup(v2LocalPos, pColorSetLightBluegreen, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
    }
    InitInventoryList();
    UpdateItemInfo();
    m_bInitialized = true;
    g_pGameData->GetAudioOSDInterface().StopCurrentSound();
    ZSoundObject *pSoundObject = g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Inventory_Open);
    if (pSoundObject) {
        pSoundObject->SoundCon &= ~SOUNDCON_Paused;
    }
    return ZNavigator::Setup(v2Pos, pResourceManager, pParent);
}

// 0x003c978c: ZHM3InventoryMenu::ReleaseResources (188 bytes)
void ZHM3InventoryMenu::ReleaseResources(ZResourceManager *pResourceManager) {
    m_bInitialized = false;
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->RemoveRecieveAllInput(this);
    CloseInventoryMenu();
    CloseItemView();
    for (int i = 0; i < NUM_OF_TEXTOBJ; i++) {
        pResourceManager->ReleaseTextGroup(m_apText[i]);
        m_apText[i] = 0;
        if (i >= AMMOLEFT) {
            pResourceManager->ReleaseTextGroup(m_apTypeText[i - AMMOLEFT]);
            m_apTypeText[i - AMMOLEFT] = 0;
        }
    }
    pResourceManager->ReleaseTextGroup(m_pDescription);
    ZNavigator::ReleaseResources(pResourceManager);
}

// 0x003c9848: ZHM3InventoryMenu::InitInventoryList (1484 bytes)
void ZHM3InventoryMenu::InitInventoryList() {
    if (m_bCreateItems) {
        m_pItemViewGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "ItemViewGroup")));
        m_pItemViewCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "ItemViewCamera")));
        m_pItemViewCamera->DeactivateCam();
    }
    sInventoryEntry Entry;
    m_lCurrentFocused = 0;
    m_lDir = 0;
    m_fNextWeaponPrio = 1000.0f;
    m_bTurning = false;
    m_InventoryEntryList.m_lNrEntries = 0;
    m_fNextItemPrio = 0.0f;
    ZItem *pHolsterItem = GetHM3GameData()->GetHitman()->GetRHandItem();
    if (pHolsterItem != 0 && GetHM3GameData()->GetHitman()->IsDualWeaponsEquipped()) {
        pHolsterItem = GetHM3GameData()->GetHitman()->m_pDualWeaponsPickupItem;
    }
    bool bCoinAdded = false;
    bool bCancelAdded = false;
    if (pHolsterItem != 0) {
        Entry.m_eItemType = ZHM3ItemTool::GetHM3Type(pHolsterItem);
        Entry.m_eSpecEntry = eHM3SEHolster;
        Entry.m_pItem = pHolsterItem;
        m_InventoryEntryList.Add(Entry, m_fNextWeaponPrio--);
        m_eLastItemType = Entry.m_eItemType;
        bCoinAdded = Entry.m_eItemType == eHM3ItemCoin;
        Entry.m_eItemType = eHM3NoType;
        Entry.m_eSpecEntry = eHM3SECancel;
        Entry.m_pItem = 0;
        m_InventoryEntryList.Add(Entry, m_fNextWeaponPrio--);
        bCancelAdded = true;
    }
    ZItem *pLHandItem = GetHM3GameData()->GetHitman()->GetLHandItem();
    if (GetHM3GameData()->GetHitman()->IsCarryingSuitcase(false)) {
        Entry.m_eItemType = ZHM3ItemTool::GetHM3Type(pLHandItem);
        Entry.m_eSpecEntry = eHM3SESuitCase;
        Entry.m_pItem = pLHandItem;
        m_InventoryEntryList.Add(Entry, m_fNextItemPrio++);
    }
    if (!GetHM3GameData()->GetHitman()->IsItemInInventory(const_cast<char *>(ZHM3ItemTool::GetHM3ItemName(m_eLastItemType)), true)) {
        if (m_eLastItemType == eHM3ItemCoin) {
            bCoinAdded = false;
        } else {
            m_eLastItemType = eHM3CC_FiberWire_01;
        }
    }
    REFTAB *prtBaseContent = GetHM3GameData()->GetHitman()->GetInventory();
    if (prtBaseContent != 0) {
        RefRun RRun;
        prtBaseContent->RunInitNxtRef(&RRun);
        REF ref = prtBaseContent->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(ref));
            if (pItem != 0 && IsGeomType<ZItem>(pItem) && pItem != pHolsterItem) {
                bool bIsCoin = false;
                if (IsGeomType<ZHM3Item>(pItem)
                    && static_cast<ZHM3Item *>(pItem)->GetHM3ItemType() == eHM3ItemCoin) {
                    bIsCoin = true;
                    if (!bCoinAdded) {
                        bCoinAdded = true;
                        FillEntry(pItem);
                    }
                    if (m_bCreateItems && m_iCoinIndex < 10) {
                        m_apCoins[m_iCoinIndex++] = pItem;
                    }
                }
                if (!bIsCoin) {
                    FillEntry(pItem);
                }
                if (pHolsterItem == 0 && !bCancelAdded && ZHM3ItemTool::GetHM3Type(pItem) != eHM3NoType
                    && m_eLastItemType == ZHM3ItemTool::GetHM3Type(pItem)) {
                    Entry.m_eItemType = eHM3NoType;
                    Entry.m_eSpecEntry = eHM3SECancel;
                    Entry.m_pItem = 0;
                    m_InventoryEntryList.Add(Entry, m_fNextWeaponPrio--);
                    bCancelAdded = true;
                }
            }
            ref = prtBaseContent->RunNxtRef(&RRun);
        }
        if (!bCoinAdded) {
            AddCoin();
        }
    }
    if (pHolsterItem != 0) {
        InitCircle(ZHM3ItemTool::GetHM3Type(pHolsterItem), eHM3SEHolster);
    } else {
        InitCircle(m_eLastItemType, eHM3SENoSpec);
    }
}

// 0x003c9e14: ZHM3InventoryMenu::AddCoin (152 bytes)
void ZHM3InventoryMenu::AddCoin() {
    m_iCoinIndex = (m_iCoinIndex + 1) % 10;
    if (m_apCoins[m_iCoinIndex] != 0) {
        FillEntry(m_apCoins[m_iCoinIndex]);
        GetHM3GameData()->GetHitman()->AddItemToInventory(m_apCoins[m_iCoinIndex]->GetRef());
    }
}

// 0x003c9eac: ZHM3InventoryMenu::FillEntry (348 bytes)
void ZHM3InventoryMenu::FillEntry(ZItem *pItem) {
    sInventoryEntry Entry;
    ZHM3ItemTemplate *pHM3ItemTemplate = ZHM3ItemTool::GetHM3ItemTemplate(pItem);
    Entry.m_pItem = pItem;
    if (pHM3ItemTemplate) {
        Entry.m_eItemType = pHM3ItemTemplate->GetHM3ItemType();
        if (Entry.m_eItemType == eHM3Binoculars) {
            Entry.m_eSpecEntry = eHM3SEUse;
        } else {
            Entry.m_eSpecEntry = eHM3SENoSpec;
        }
        m_InventoryEntryList.Add(Entry, m_fNextItemPrio++);
        return;
    }
    ZHM3ItemTemplateWeapon *pHM3ItemTemplateWeapon = ZHM3ItemTool::GetHM3ItemTemplateWeapon(pItem);
    if (pHM3ItemTemplateWeapon) {
        Entry.m_eItemType = pHM3ItemTemplateWeapon->GetHM3ItemType();
        Entry.m_eSpecEntry = eHM3SENoSpec;
        m_InventoryEntryList.Add(Entry, m_fNextWeaponPrio--);
        return;
    }
    if (!IsGeomType<ZHM3ItemContainer>(pItem)) {
        return;
    }
    if (GetHM3GameData()->GetHitman()->IsItemSuitcase(pItem, false)) {
        return;
    }
    Entry.m_eItemType = ZHM3ItemTool::GetHM3Type(pItem);
    if (Entry.m_eItemType == eHM3ContainerCake || Entry.m_eItemType == eHM3ContainerCakeHack01) {
        Entry.m_eSpecEntry = eHM3SENoSpec;
    } else {
        Entry.m_eSpecEntry = eHM3SESuitCase;
    }
    m_InventoryEntryList.Add(Entry, m_fNextItemPrio++);
}

// 0x003ca008: ZHM3InventoryMenu::InitCircle (152 bytes)
void ZHM3InventoryMenu::InitCircle(EHM3ItemType eItemType, EHM3SpecEntry eSpecEntry) {
    if (eItemType != eHM3NoType || eSpecEntry != eHM3SENoSpec) {
        bool bFound = false;
        ZStackArrayInsert<192, sInventoryEntry, float> &entries = m_InventoryEntryList;
        uint32 lNrEntries = entries.m_lNrEntries;
        uint32 i;
        for (i = 0; i < lNrEntries; i++) {
            sInventoryEntry &entry = entries.m_Array[i];
            if (eItemType != eHM3NoType) {
                if (entry.m_eItemType != eItemType) {
                    continue;
                }
            } else if (entry.m_eSpecEntry != eSpecEntry) {
                continue;
            }
            bFound = true;
            break;
        }
        if (bFound) {
            m_lCurrentFocused = i;
        }
    }
    CalculateItemPositions();
    OpenItemView();
}

// 0x003ca0a0: ZHM3InventoryMenu::CalculateItemPositions (812 bytes)
void ZHM3InventoryMenu::CalculateItemPositions() {
    if (m_pItemViewCamera && m_pItemViewGroup) {
        m_fRadius = m_InventoryEntryList.m_lNrEntries * 17.0f + 10.0f;
        ZStackArrayInsert<192, sInventoryEntry, float> &entries = m_InventoryEntryList;
        uint32 iEntryNum = m_lCurrentFocused;
        M33 m0;
        mreset(m0);
        mrotaxis(-55.0f, 0.0f, 1.0f, 0.0f, m0);
        for (uint32 i = 0; i < m_InventoryEntryList.m_lNrEntries;) {
            sInventoryEntry *pEntry = &entries.m_Array[iEntryNum];
            if (pEntry->m_eSpecEntry == eHM3SECancel) {
                pEntry->m_p3DItem = 0;
                i++;
                iEntryNum = (iEntryNum + 1) % m_InventoryEntryList.m_lNrEntries;
            } else {
                ZItemTemplate *pItemTemplate = pEntry->m_pItem->GetItemTemplate();
                g_pEngineData->DisableResources();
                pEntry->m_p3DItem = pItemTemplate->CreateItemAndActuallyUseDestinationParameter(m_pItemViewGroup, 0x4954454D, true, false);
                pEntry->m_p3DItem->MakeDynamic(true);
                pEntry->m_p3DItem->SetAutoRoomAssign(false);
                g_pEngineData->EnableResources();
                g_pEngineData->UnlockMinMax();
                pEntry->m_p3DItem->m_pBaseGeom->CalcMaxMin();
                g_pEngineData->LockMinMax();
                if (IsGeomType<ZHM3ItemWeaponCustomTemplate>(pItemTemplate)) {
                    static_cast<ZHM3ItemWeaponCustom *>(pEntry->m_p3DItem)->ApplyUpgrades(false);
                }
                V3 p0;
                vreset(p0);
                pEntry->m_fCurrentAngle = 6.2831855f / m_InventoryEntryList.m_lNrEntries * i + 1.5707964f;
                i++;
                CalcCurrentPosition(p0, m_fRadius, pEntry->m_fCurrentAngle);
                V3 vSize;
                V3 vCen;
                ZGUITool::GetCenSize(pEntry->m_p3DItem, vCen, vSize);
                vsub(p0, vCen);
                pEntry->m_p3DItem->SetMatPos(m0, p0);
                iEntryNum = (iEntryNum + 1) % m_InventoryEntryList.m_lNrEntries;
            }
        }
    }
}

// 0x003ca3cc: ZHM3InventoryMenu::CalcCurrentPosition (128 bytes)
void ZHM3InventoryMenu::CalcCurrentPosition(float *pPos, float fRadius, float fAngle) {
    float fRadiusX = fRadius * 0.6f;
    float fRadiusZ = fRadius * 2.0f;
    pPos[0] = fRadiusX * fast_cos(fAngle);
    pPos[1] = 0.0f;
    pPos[2] = -(fRadiusZ + fRadiusZ * fast_sin(-fAngle));
}

// 0x003ca44c: ZHM3InventoryMenu::UpdateItemView (1180 bytes)
void ZHM3InventoryMenu::UpdateItemView() {
    V3 p0;
    V3 p1;
    V3 v0;
    M33 m0;
    float fCamY = 50.0f;
    float fResolutionOffset = (g_pSysInterface->m_lResolution[1] - 448.0f) / 30.0f + -5.0f;
    zmath::vset(p0, 0.0f, fCamY, 140.0f);
    zmath::vset(p1, 0.0f, fResolutionOffset, 0.0f);
    vsub(v0, p1, p0);
    vnorm(v0);
    createmat(m0, v0, 0);
    if (m_pItemViewCamera) {
        m_pItemViewCamera->SetMatPos(m0, p0);
        m_pItemViewCamera->SetFOV(fCamY);
    }
    float fStep = static_cast<float>(g_pSysInterface->m_fActualTime - m_fSwitchTime) * 0.8f;
    if (m_lDir != 0) {
        for (uint32 i = 0; i < m_InventoryEntryList.Count(); i++) {
            sInventoryEntry *pEntry = &m_InventoryEntryList[i];
            int32 lDirSign = (m_lDir > 0) ? 1 : -1;
            pEntry->m_fCurrentAngle += lDirSign * fStep;
            if (m_lDir > 0 && pEntry->m_fNextAngle <= pEntry->m_fCurrentAngle || m_lDir < 0 && pEntry->m_fCurrentAngle <= pEntry->m_fNextAngle) {
                for (uint32 j = 0; j < m_InventoryEntryList.Count(); j++) {
                    V3 vSize;
                    V3 vCen;
                    pEntry = &m_InventoryEntryList[j];
                    pEntry->m_fCurrentAngle = pEntry->m_fNextAngle;
                    CalcCurrentPosition(pEntry->m_v3Position, m_fRadius, pEntry->m_fNextAngle);
                    if (pEntry->m_p3DItem) {
                        ZGUITool::GetCenSize(pEntry->m_p3DItem, vCen, vSize);
                        vsub(pEntry->m_v3Position, vCen);
                        pEntry->m_p3DItem->SetPos(pEntry->m_v3Position);
                    }
                }
                m_lDir -= lDirSign;
                m_bTurning = false;
                m_fLastFrame = g_pSysInterface->m_fActualTime;
                break;
            }
            CalcCurrentPosition(pEntry->m_v3Position, m_fRadius, pEntry->m_fCurrentAngle);
            if (pEntry->m_p3DItem) {
                V3 vSize;
                V3 vCen;
                ZGUITool::GetCenSize(pEntry->m_p3DItem, vCen, vSize);
                vsub(pEntry->m_v3Position, vCen);
                pEntry->m_p3DItem->SetPos(pEntry->m_v3Position);
            }
        }
        if (!m_bTurning && m_lDir != 0)
            SpinCircle(true);
    } else {
        float fElapsed = g_pSysInterface->m_fActualTime - m_fLastFrame;
        sInventoryEntry *pEntry = &m_InventoryEntryList[m_lCurrentFocused];
        m_fLastFrame = g_pSysInterface->m_fActualTime;
        V3 vRotX;
        vreset(vRotX);
        if (pEntry->m_p3DItem) {
            if (m_lCurrentFocused != m_lOldFocused) {
                pEntry->m_p3DItem->GetMat(m_RotMat);
                m_lOldFocused = m_lCurrentFocused;
            }
            zmath::vset(vRotX, 0.0f, fElapsed, 0.0f);
            mrot(m_RotMat, vRotX);
            pEntry->m_p3DItem->SetMat(m_RotMat);
        }
    }
    if (!m_pItemViewCamera->IsActive())
        m_pItemViewCamera->ActivateCam();
}

static const uint32 ITEM_VIEW_ID = 0x29a;

// 0x003ca8e8: ZHM3InventoryMenu::OpenItemView (296 bytes)
void ZHM3InventoryMenu::OpenItemView() {
    float *pXAxis = &m_RotMat[0];
    zmath::vset(pXAxis, 1.0f, 0.0f, 0.0f);
    float *pYAxis = &m_RotMat[3];
    zmath::vset(pYAxis, 0.0f, 1.0f, 0.0f);
    float *pZAxis = &m_RotMat[6];
    zmath::vset(pZAxis, 0.0f, 0.0f, -1.0f);
    if (m_bCreateItems) {
        IView *pIView = g_pSysInterface->WindowFirst->FindView(ITEM_VIEW_ID);
        pIView->AddCamera(m_pItemViewCamera);
        ZGROUP *pParent = m_pItemViewCamera->m_pBaseGeom->ParentGroup();
        m_pItemViewCamera->m_pBaseGeom->ParentGroup()->m_pBaseGeom->ParentGroup()->Hide(true);
        pParent->m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
        m_pItemViewCamera->SetCameraRoot(pParent->GetRef());
        m_bCreateItems = false;
        m_pItemViewCamera->CameraType = 5;
        m_pItemViewCamera->CameraCon |= CAMERA_OVERLAY | CAMERA_FOG_DISABLED | CAMERA_DISABLE_GATES;
    }
}

// 0x003caa10: ZHM3InventoryMenu::CloseItemView (172 bytes)
void ZHM3InventoryMenu::CloseItemView() {
    if (!m_pItemViewGroup) {
        return;
    }
    if (!m_pItemViewCamera) {
        return;
    }
    m_pItemViewCamera->DeactivateCam();
    for (uint32 i = 0; i < m_InventoryEntryList.Count(); i++) {
        sInventoryEntry *pEntry = &m_InventoryEntryList[i];
        if (pEntry->m_p3DItem) {
            pEntry->m_p3DItem->Delete();
        }
        pEntry->m_p3DItem = 0;
    }
    m_InventoryEntryList.Clear();
}

// 0x003caabc: ZHM3InventoryMenu::SpinCircle (364 bytes)
void ZHM3InventoryMenu::SpinCircle(bool bLocaleCall) {
    if (!m_bTurning) {
        if (!bLocaleCall)
            m_fSwitchTime = g_pSysInterface->m_fActualTime;
        if (m_lDir != 0) {
            m_bTurning = true;
            float fAdd;
            if (m_lDir > 0)
                fAdd = 6.2831855f / m_InventoryEntryList.m_lNrEntries;
            else
                fAdd = -6.2831855f / m_InventoryEntryList.m_lNrEntries;
            for (uint32 i = 0; i < m_InventoryEntryList.m_lNrEntries; i++) {
                sInventoryEntry *pEntry = &m_InventoryEntryList[i];
                pEntry->m_fNextAngle = pEntry->m_fCurrentAngle + fAdd;
                if (pEntry->m_fNextAngle > 6.2831855f) {
                    pEntry->m_fNextAngle -= 6.2831855f;
                    pEntry->m_fCurrentAngle -= 6.2831855f;
                }
                if (pEntry->m_fNextAngle < -6.2831855f) {
                    pEntry->m_fNextAngle += 6.2831855f;
                    pEntry->m_fCurrentAngle += 6.2831855f;
                }
            }
        }
    }
}

// 0x003cac28: ZHM3InventoryMenu::UpdateItemInfo (2712 bytes)
OBM_FN void ZHM3InventoryMenu::UpdateItemInfo() {
    sInventoryEntry *pEntry = 0;
    if (m_InventoryEntryList.Count() != 0) {
        pEntry = &m_InventoryEntryList[m_lCurrentFocused];
    }
    if (!pEntry) {
        return;
    }
    bool bIsShootingWeapon = ZHM3ItemTool::IsShootingWeapon(pEntry->m_eItemType);
    bool bHasDescription = false;
    zstring szLocale;
    zstring szType;
    const char *pszAllLevelsItems = "AllLevels/Items/";
    const char *pszAllLevelsInterface = "AllLevels/Interface/";
    for (int i = 0; i < NUM_OF_TEXTOBJ; i++) {
        m_apText[i]->SetText("");
        if (i >= AMMOLEFT) {
            m_apTypeText[i - AMMOLEFT]->SetText("");
        }
        m_pDescription->SetText("");
    }
    ZHM3ItemWeapon *pWeapon = 0;
    if (bIsShootingWeapon) {
        if (IsGeomType<ZHM3ItemWeapon>(pEntry->m_pItem)) {
            pWeapon = static_cast<ZHM3ItemWeapon *>(pEntry->m_pItem);
        }
    }
    for (int i = 0; i < NUM_OF_TEXTOBJ; i++) {
        szLocale.clean();
        switch (i) {
        case ITEMNAME:
            if (pEntry->m_eSpecEntry == eHM3SECancel) {
                szLocale.format("%s%s", pszAllLevelsInterface, "Cancel");
            } else {
                szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Shortname");
                if (!g_pEngineData->m_pLocaleResources->HasResource(szLocale.c_str())) {
                    szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Longname");
                }
            }
            break;
        case ITEMELABORATION:
            V3 pos;
            GetRightPosOfTextGroup(m_apText[ITEMNAME], pos, 5);
            m_apText[i]->SetPos(pos);
            if (pEntry->m_eSpecEntry == eHM3SEHolster) {
                szLocale.format("%s%s", pszAllLevelsInterface, "Holster");
            } else if (pEntry->m_eSpecEntry == eHM3SEUse) {
                szLocale.format("%s%s", pszAllLevelsInterface, "Use");
            } else if (pEntry->m_eSpecEntry == eHM3SESuitCase
                && IsGeomType<ZHM3ItemContainer>(pEntry->m_pItem)) {
                ZHM3ItemContainer *pContainer = static_cast<ZHM3ItemContainer *>(pEntry->m_pItem);
                const REFTAB *pRtContainedItems = pContainer->GetContainedItems();
                if (pRtContainedItems && pRtContainedItems->Count() != 0) {
                    szLocale.format("%s%s", pszAllLevelsInterface, "Unpack");
                }
            } else {
                szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Type");
                if (!g_pEngineData->m_pLocaleResources->HasResource(szLocale.c_str())) {
                    szLocale.clean();
                }
            }
            break;
        case AMMOLEFT:
            szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Description");
            if (g_pEngineData->m_pLocaleResources->HasResource(szLocale.c_str())) {
                bHasDescription = true;
            } else {
                szType.clean();
                szLocale.clean();
                if (pWeapon) {
                    szType.format("%s%s", pszAllLevelsInterface, "AmmoLeft");
                    int32 iNumAmmo = 0;
                    ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(pEntry->m_pItem);
                    ZHM3ItemAmmo *pAmmo = GetHM3GameData()->GetHitman()->GetInventoryAmmoFor(pWeapon);
                    if (pAmmo) {
                        iNumAmmo = pAmmo->GetNrProjectiles();
                    }
                    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
                    if (pHitman->IsDualWeaponsEquipped()) {
                        pWeapon = static_cast<ZHM3ItemWeapon *>(pHitman->GetRHandWeapon());
                        ZHM3ItemWeapon *pLeft = static_cast<ZHM3ItemWeapon *>(pHitman->GetLHandWeapon());
                        if (pWeapon) {
                            iNumAmmo += pWeapon->GetProjectilesInMagazine();
                        }
                        if (pLeft) {
                            iNumAmmo += pLeft->GetProjectilesInMagazine();
                        }
                    } else {
                        iNumAmmo += pWeapon->GetProjectilesInMagazine();
                    }
                    szLocale.format("%d", iNumAmmo);
                } else {
                    if (pEntry->m_eItemType == eHM3NoType) {
                        bHasDescription = false;
                    } else {
                        szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Longname");
                        if (g_pEngineData->m_pLocaleResources->HasResource(szLocale.c_str())) {
                            bHasDescription = true;
                        }
                    }
                }
            }
            break;
        case AMMO:
            szType.format("%s%s", pszAllLevelsInterface, "AmmoType");
            if (ZHM3ItemTool::IsCustomWeapon(pEntry->m_eItemType)) {
                ZWeaponUpgradeUtils upgradeUtils;
                EUpgradeType upgradeType;
                bool bFirst = true;
                while (upgradeUtils.GetNextEnabledUpgrade(pEntry->m_eItemType, upgradeType, bFirst)) {
                    bFirst = false;
                    if (striwcmp(upgradeUtils.UpgradeTypeToName(upgradeType), "Ammo*") != 0) {
                        continue;
                    }
                    szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), upgradeUtils.UpgradeTypeToName(upgradeType));
                    break;
                }
            }
            if (szLocale.empty()) {
                szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Caliber");
            }
            break;
        case CAPACITY:
            szType.format("%s%s", pszAllLevelsInterface, "Capacity");
            if (pWeapon) {
                if (pWeapon->GetAmmoTemplate()) {
                    szLocale.format("%d", pWeapon->GetProjectilesPerMagazine());
                }
            }
            break;
        case LENGTH:
            szType.format("%s%s", pszAllLevelsInterface, "Length");
            szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Length");
            break;
        case WEIGHT:
            szType.format("%s%s", pszAllLevelsInterface, "Weight");
            szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Weight");
            break;
        case CONCEALABLE:
            szType.format("%s%s", pszAllLevelsInterface, "Concealable");
            if (pWeapon->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
                szLocale.format("%s%s", pszAllLevelsInterface, "Yes");
            } else {
                szLocale.format("%s%s", pszAllLevelsInterface, "No");
            }
            break;
        case TWOHANDED:
            szType.format("%s%s", pszAllLevelsInterface, "TwoHanded");
            if (pWeapon->GetItemTemplate()->GetItemHands() == IH_TWOHANDED
                || ZHM3ItemTool::GetHM3Type(pEntry->m_pItem) == eHM3CustomHardballerPickup) {
                szLocale.format("%s%s", pszAllLevelsInterface, "Yes");
            } else {
                szLocale.format("%s%s", pszAllLevelsInterface, "No");
            }
            break;
        }
        if (i >= AMMOLEFT && bIsShootingWeapon && !bHasDescription) {
            V3 pos;
            if (!szType.empty()) {
                m_apTypeText[i - AMMOLEFT]->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("", szType.c_str()));
            } else {
                m_apTypeText[i - AMMOLEFT]->SetText("");
            }
            GetRightPosOfTextGroup(m_apTypeText[i - AMMOLEFT], pos, 5);
            m_apText[i]->SetPos(pos);
        }
        if (!szLocale.empty()) {
            if (bHasDescription) {
                V2 v2OffsetPos;
                V2 v2LocalPos;
                v2OffsetPos[0] = 76.0f;
                v2OffsetPos[1] = 36.0f;
                v2add(v2LocalPos, m_v2DefaultPos, v2OffsetPos);
                SetLineWidth(m_pDescription, 360);
                SetLineSpace(m_pDescription, -4);
                m_pDescription->SetPos(v2LocalPos[0], v2LocalPos[1], 0.0f);
                if (pEntry->m_eItemType == eHM3Binoculars) {
                    sSuitcaseItem suitcaseItem;
                    if (GetHM3GameData()->GetLevelLinking()->GetSuitcaseItem(pEntry->m_eItemType, suitcaseItem)
                        && (suitcaseItem.lUpgradeMask & (1 << IU_IMPROVED_BINOCULAR_OPTICS))) {
                        zstring szUpgrade;
                        szUpgrade.clean();
                        szUpgrade.format("%s%s/%s", pszAllLevelsItems, "Equip_ImprovedBinocularOptics", "Description");
                        if (g_pEngineData->m_pLocaleResources->HasResource(szUpgrade.c_str())) {
                            szLocale = szUpgrade;
                        }
                    }
                }
                m_pDescription->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("", szLocale.c_str()));
            } else {
                m_apText[i]->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("", szLocale.c_str()));
            }
        } else {
            m_apText[i]->SetText("");
        }
        if (i < AMMOLEFT) {
            continue;
        }
        if (bHasDescription || !bIsShootingWeapon) {
            break;
        }
    }
}

// 0x003cb6c0: ZHM3InventoryMenu::TurnRight (168 bytes)
void ZHM3InventoryMenu::TurnRight(unsigned int iNumItems) {
    if (m_InventoryEntryList.m_lNrEntries != 0 && m_lDir <= 0 && m_bInitialized) {
        g_pGameData->GetAudioOSDInterface().SetEnsureOneChannel(false);
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Inventory_Scroll);
        m_lCurrentFocused += iNumItems;
        g_pGameData->GetAudioOSDInterface().SetEnsureOneChannel(true);
        m_lCurrentFocused %= m_InventoryEntryList.m_lNrEntries;
        m_lDir--;
    }
}

// 0x003cb768: ZHM3InventoryMenu::TurnLeft (172 bytes)
void ZHM3InventoryMenu::TurnLeft(unsigned int iNumItems) {
    if (m_InventoryEntryList.m_lNrEntries != 0 && m_lDir >= 0 && m_bInitialized) {
        g_pGameData->GetAudioOSDInterface().SetEnsureOneChannel(false);
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Inventory_Scroll);
        g_pGameData->GetAudioOSDInterface().SetEnsureOneChannel(true);
        if (m_lCurrentFocused < iNumItems) {
            m_lCurrentFocused = m_lCurrentFocused + m_InventoryEntryList.m_lNrEntries - iNumItems;
        } else {
            m_lCurrentFocused -= iNumItems;
        }
        m_lDir++;
    }
}

// 0x003cb814: ZHM3InventoryMenu::CloseInventoryMenu (308 bytes)
void ZHM3InventoryMenu::CloseInventoryMenu() {
    if (GetHM3GameData()->GetHitman()->IsFiringWeapon()) {
        GetHM3GameData()->GetHitman()->ResetFireWeapon();
    }
    ZStackArrayInsert<192, sInventoryEntry, float> &entries = m_InventoryEntryList;
    if (entries.m_lNrEntries != 0) {
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        sInventoryEntry *pEntry = &entries.m_Array[m_lCurrentFocused];
        if (pEntry->m_eSpecEntry == eHM3SECancel || m_bForceCancel) {
            m_bForceCancel = false;
            g_pGameData->GetAudioOSDInterface().SetEnsureOneChannel(false);
            g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Inventory_Close);
            g_pGameData->GetAudioOSDInterface().SetEnsureOneChannel(true);
            return;
        }
        if (pEntry->m_eSpecEntry == eHM3SEHolster) {
            pHitman->UseItem(0);
            return;
        }
        if (pEntry->m_eSpecEntry == eHM3SENoSpec || pEntry->m_eSpecEntry == eHM3SESuitCase || pEntry->m_eSpecEntry == eHM3SEUse) {
            pHitman->UseItem(pHitman->GetItemInInventory(pEntry->m_eItemType));
            if (pEntry->m_eItemType == eHM3ItemCoin) {
                m_eLastItemType = pEntry->m_eItemType;
            }
        }
    }
}

// 0x003cb948: ZHM3InventoryMenu::Holster (388 bytes)
void ZHM3InventoryMenu::Holster() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman->IsOnMovementGuide()) {
        return;
    }
    if (pHitman->m_bMountingWallFromBelow) {
        return;
    }
    ZItem *pHolsterItem = GetHM3GameData()->GetHitman()->GetRHandItem();
    if (pHolsterItem != 0) {
        if (pHitman->IsDualWeaponsEquipped() && pHitman->IsDualWeapon(pHolsterItem)) {
            m_eLastItemType = ZHM3ItemTool::GetHM3Type(pHitman->m_pDualWeaponsPickupItem);
        } else {
            m_eLastItemType = ZHM3ItemTool::GetHM3Type(pHolsterItem);
        }
        if (IsGeomType<ZHM3ItemWeapon>(pHolsterItem)) {
            pHolsterItem->SetState(IS_NORMAL, 0);
        }
        pHitman->UseItem(0);
        return;
    }
    if (m_eLastItemType != eHM3NoType) {
        if (!GetHM3GameData()->GetHitman()->IsItemInInventory(const_cast<char *>(ZHM3ItemTool::GetHM3ItemName(m_eLastItemType)), true)) {
            if (m_eLastItemType == eHM3ItemCoin) {
                AddCoin();
            } else {
                m_eLastItemType = eHM3CC_FiberWire_01;
            }
        }
        pHitman->UseItem(pHitman->GetItemInInventory(m_eLastItemType));
    }
}

template uint32 ZStackArrayInsert<192, sInventoryEntry, float>::Add(const sInventoryEntry &lValue, float SortValue);
