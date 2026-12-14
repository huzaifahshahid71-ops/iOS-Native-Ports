#include "hitman3/characters/guardquartercontroller.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "hitman3/background/bodybagbox.h"
#include "engine/eventsbase/action.h"
#include "engine/enginedata/locale.h"
#include "hitman3/gui/ingamemap.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/gqcoffertask.h"

enum {
    MSG_GQCOfferTask = 0x801
};

// The offer-task message header builds the payload and sends it in one step.
static inline void SendGQCOfferTask(ZGEOM *pGeom, sGQCTask task) {
    zmsg_gqcoffertask _xmit_data;
    _xmit_data.task = task;
    pGeom->SendCommand(MSG_GQCOfferTask, &_xmit_data, 0);
}

#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/crt.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/system/abs.h"
#include "engine/zstdlib/zmath.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/system/minmaxoperator.h"

ZROUTCLASSINFO ZBoxPrimitive_ZGuardQuarterController_ClassInfo("ZBoxPrimitive_ZGuardQuarterController", sizeof(ZGuardQuarterController), 0, "ZGuardQuarterController", "ZBoxPrimitive", 0, 0, 0);
ZFactoryProducer<ZGuardQuarterController> ZGuardQuarterController_Producer("ZBoxPrimitive_ZGuardQuarterController", ZBoxPrimitive_ZGuardQuarterController_ClassInfo);
ZFactoryProducer<ZGuardQuarterController> ZGuardQuarterController_Producer2("ZGuardQuarterController", ZBoxPrimitive_ZGuardQuarterController_ClassInfo);
ZROUTCLASSINFO ZGEOM_ZWeaponStorage_ClassInfo("ZGEOM_ZWeaponStorage", sizeof(ZWeaponStorage), 0, "ZWeaponStorage", "ZGEOM", 0, 0, 0);
ZFactoryProducer<ZWeaponStorage> ZWeaponStorage_Producer("ZGEOM_ZWeaponStorage", ZGEOM_ZWeaponStorage_ClassInfo);
ZFactoryProducer<ZWeaponStorage> ZWeaponStorage_Producer2("ZWeaponStorage", ZGEOM_ZWeaponStorage_ClassInfo);
ZROUTCLASSINFO ZGEOM_ZHitmanWeaponStorage_ClassInfo("ZGEOM_ZHitmanWeaponStorage", sizeof(ZHitmanWeaponStorage), 0, "ZHitmanWeaponStorage", "ZGEOM", 0, 0, 0);
ZFactoryProducer<ZHitmanWeaponStorage> ZHitmanWeaponStorage_Producer("ZGEOM_ZHitmanWeaponStorage", ZGEOM_ZHitmanWeaponStorage_ClassInfo);
ZFactoryProducer<ZHitmanWeaponStorage> ZHitmanWeaponStorage_Producer2("ZHitmanWeaponStorage", ZGEOM_ZHitmanWeaponStorage_ClassInfo);

// 0x00397820: ZGuardQuarterController::ZGuardQuarterController (60 bytes)
ZGuardQuarterController::ZGuardQuarterController() {
    m_pWeaponStorage = 0;
}

// 0x0039785c: ZGuardQuarterController::Init (80 bytes)
void ZGuardQuarterController::Init() {
    m_iNrOfGuards = 0;
    m_iAvailableGuards = 0;
    ZGEOM *pWeaponStorage = ZGEOM::RefToPtr(m_rWeaponStorage);
    if (pWeaponStorage) {
        m_pWeaponStorage = static_cast<ZWeaponStorage *>(pWeaponStorage->FindEvent("ZWeaponStorage"));
    }
}

// 0x003978ac: ZGuardQuarterController::InitializeWeaponStorage (76 bytes)
void ZGuardQuarterController::InitializeWeaponStorage(REF rWeaponTemplate) {
    ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(ZGEOM::RefToPtr(rWeaponTemplate));
    if (m_pWeaponStorage != 0 && pTemplate != 0) {
        m_pWeaponStorage->InitializeStorageWithWeapon(pTemplate, 2);
    }
}

// 0x003978f8: ZGuardQuarterController::RegisterActor (84 bytes)
void ZGuardQuarterController::RegisterActor(REF rActor) {
    if (m_iNrOfGuards != 32) {
        m_iAvailableGuards |= 1 << m_iNrOfGuards;
        m_rGuards.Add(rActor);
        m_iNrOfGuards++;
    }
}

// 0x0039794c: ZGuardQuarterController::DelegateTask (212 bytes)
void ZGuardQuarterController::DelegateTask(sGQCTask task) {
    m_bTaskAccepted = false;
    for (int indx = 0; indx < m_iNrOfGuards; indx++) {
        if ((m_iAvailableGuards >> indx) & 1) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(m_rGuards.GetRefNr(indx));
            SendGQCOfferTask(pGeom, task);
            if (m_bTaskAccepted) {
                m_iAvailableGuards &= ~(1 << indx);
                break;
            }
        }
    }
}

// 0x00397a20: ZGuardQuarterController::AcceptTask (20 bytes)
void ZGuardQuarterController::AcceptTask(sGQCTask task) {
    m_bTaskAccepted = true;
}

// 0x00397a34: ZGuardQuarterController::TaskDone (96 bytes)
void ZGuardQuarterController::TaskDone(REF rGuard) {
    int iGuard = 0;
    while (m_rGuards.GetRefNr(iGuard) != rGuard) {
        iGuard++;
    }
    m_iAvailableGuards |= 1 << iGuard;
}

// 0x00397a94: ZGuardQuarterController::ActorNotAvailable (100 bytes)
void ZGuardQuarterController::ActorNotAvailable(REF rGuard) {
    int iGuard = 0;
    while (m_rGuards.GetRefNr(iGuard) != rGuard) {
        iGuard++;
    }
    m_iAvailableGuards &= ~(1 << iGuard);
}

// 0x00397af8: ZGuardQuarterController::CanAddWeaponToStorage (76 bytes)
bool ZGuardQuarterController::CanAddWeaponToStorage(REF rWeapon) {
    ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(ZGEOM::RefToPtr(rWeapon));
    if (pWeapon != 0 && m_pWeaponStorage != 0) {
        return m_pWeaponStorage->CanAddWeaponToStorage(pWeapon);
    }
    return false;
}

// 0x00397b44: ZGuardQuarterController::PlaceWeaponInStorage (80 bytes)
void ZGuardQuarterController::PlaceWeaponInStorage(REF rWeapon) {
    ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(ZGEOM::RefToPtr(rWeapon));
    if (pWeapon != 0 && m_pWeaponStorage != 0) {
        m_pWeaponStorage->PlaceWeaponInStorage(pWeapon);
    }
}

// 0x00397b94: ZGuardQuarterController::RemoveWeaponFromStorage (80 bytes)
void ZGuardQuarterController::RemoveWeaponFromStorage(REF rWeapon) {
    ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(ZGEOM::RefToPtr(rWeapon));
    if (pWeapon != 0 && m_pWeaponStorage != 0) {
        m_pWeaponStorage->RemoveWeaponFromStorage(pWeapon);
    }
}

// 0x00397be4: ZGuardQuarterController::GetStoragePosDirRef (132 bytes)
void ZGuardQuarterController::GetStoragePosDirRef(float *pos, float *dir, REF &rBox) {
    M33 mRoot;
    rBox = m_rWeaponStorage;
    m_pBaseGeom->GetRootTM(mRoot, pos);
    v3copy(dir, mRoot);
    if (m_pWeaponStorage != 0) {
        m_pWeaponStorage->GetStoragePosDir(pos, dir);
    }
}

// 0x00397c68: ZGuardQuarterController::IsWeaponInStorage (96 bytes)
bool ZGuardQuarterController::IsWeaponInStorage(REF rWeaponTemplate) {
    ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(ZGEOM::RefToPtr(rWeaponTemplate));
    if (pTemplate) {
        EHM3ItemType eWeaponType = pTemplate->GetHM3ItemType();
        if (m_pWeaponStorage) {
            return m_pWeaponStorage->IsWeaponInStorage(eWeaponType);
        }
    }
    return false;
}

// 0x00397cc8: ZGuardQuarterController::GetWeaponRefFromStorage (100 bytes)
REF ZGuardQuarterController::GetWeaponRefFromStorage(REF rWeaponTemplate) {
    ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(ZGEOM::RefToPtr(rWeaponTemplate));
    if (pTemplate) {
        EHM3ItemType eWeaponType = pTemplate->GetHM3ItemType();
        if (m_pWeaponStorage) {
            return m_pWeaponStorage->GetWeaponRefFromStorage(eWeaponType);
        }
    }
    return 0;
}

// 0x00397d2c: ZGuardQuarterController::GetClosestBodyBagBox (344 bytes)
REF ZGuardQuarterController::GetClosestBodyBagBox(ZGEOM *pActor) {
    float fZero = 0.0f;
    float vActorPos[3];
    vActorPos[2] = fZero;
    vActorPos[1] = fZero;
    vActorPos[0] = fZero;
    float fClosestDistance = 7000.0f;
    pActor->GetRootPoint(vActorPos);
    int iBodyBagBoxTypeId = GetHM3GameData()->GetPFBodyBagBoxTypeId();
    PF4::ZLocation kLocation;
    g_pEngineData->m_pPathfinder4Data->MapLocation(vActorPos, kLocation);
    ZEntityTracker::ZResult aResults[20];
    unsigned int iNrOfResults = g_pEngineData->m_pEntityTracker->GetClosest(kLocation, aResults, 20, fClosestDistance, iBodyBagBoxTypeId);
    int iClosest = -1;
    for (unsigned int iResult = 0; iResult < iNrOfResults; iResult++) {
        PF4::ZMetaNode *pNode = aResults[iResult].pNode;
        if (pNode->m_Type == iBodyBagBoxTypeId && static_cast<ZBodyBagBox *>(pNode->m_Data)->m_iCapacity > 0 && aResults[iResult].fDistance < fClosestDistance) {
            fClosestDistance = aResults[iResult].fDistance;
            iClosest = iResult;
        }
    }
    ZGEOM *pClosest = iClosest != -1 ? static_cast<ZGEOM *>(aResults[iClosest].pNode->m_Data) : m_pBaseGeom;
    return pClosest->GetRef();
}

// 0x00397e84: ZGuardQuarterController::DecreaseBodyBagBoxCapacity (104 bytes)
void ZGuardQuarterController::DecreaseBodyBagBoxCapacity(REF rBox) {
    ZGEOM *pBox = ZGEOM::RefToPtr(rBox);
    if (pBox && IsGeomType<ZBodyBagBox>(pBox)) {
        static_cast<ZBodyBagBox *>(pBox)->m_iCapacity--;
    }
}

// 0x00397eec: ZWeaponStorage::ZWeaponStorage (56 bytes)
ZWeaponStorage::ZWeaponStorage() {
    m_iNrOfRiflesInBox = 0;
    m_iNrOfPistolsInBox = 0;
}

// 0x00397f24: ZWeaponStorage::Init (116 bytes)
void ZWeaponStorage::Init() {
    memset(m_aWeapons, 0, sizeof(m_aWeapons));
    m_pBaseGeom->GetRootTM(m_mMat, m_vPos);
    float *vSize = m_vSize;
    zmath::vset(vSize, 50.0f, 20.0f, 25.0f);
}

// 0x00397f98: ZWeaponStorage::PostLoad (120 bytes)
bool ZWeaponStorage::PostLoad(ISerializerStream &stream) {
    bool bLoaded = ZEventBase::PostLoad(stream);
    m_pBaseGeom->GetRootTM(m_mMat, m_vPos);
    float *vSize = m_vSize;
    zmath::vset(vSize, 50.0f, 20.0f, 25.0f);
    return bLoaded;
}

// 0x00398010: ZWeaponStorage::InitializeStorageWithWeapon (172 bytes)
void ZWeaponStorage::InitializeStorageWithWeapon(ZHM3ItemTemplateWeapon *pTemplate, int iMaxWeaponsOfType) {
    if (NrOfWeaponInStorage(pTemplate->GetHM3ItemType()) < iMaxWeaponsOfType) {
        ZItem *pItem = pTemplate->CreateItem(g_pEngineData->m_pRoot, ITEM_RESOURCE_ID, false, false);
        if (pItem) {
            PlaceWeaponInStorage(static_cast<ZHM3ItemWeapon *>(pItem));
        }
    }
}

// 0x003980bc: ZWeaponStorage::IsRifle (64 bytes)
bool ZWeaponStorage::IsRifle(ZHM3ItemWeapon *pWeapon) {
    WEAPONTYPE eWeaponType = pWeapon->GetWeaponTemplate()->GetWeaponType();
    return eWeaponType >= WT_SUBMACHINEGUN && eWeaponType <= WT_SHOTGUN;
}

// 0x003980fc: ZWeaponStorage::UpdateStorage (292 bytes)
void ZWeaponStorage::UpdateStorage() {
    bool bWeaponsRemoved = false;
    for (int i = 0; i < m_iNrOfRiflesInBox + m_iNrOfPistolsInBox; i++) {
        if (m_aWeapons[i]->GetItemOwner() != 0) {
            RemoveWeapon(m_aWeapons[i]);
            bWeaponsRemoved = true;
        } else {
            float fZero = 0.0f;
            V3 pos;
            pos[2] = fZero;
            pos[1] = fZero;
            pos[0] = fZero;
            ZHM3ItemWeapon *pAWeapon = m_aWeapons[i];
            pAWeapon->GetRootPoint(pos);
            m_pBaseGeom->GetLocalPoint(pos);
            float fDeltaHack = 1.0f;
            if (ZAbs(pos[0]) > m_vSize[0] + fDeltaHack || ZAbs(pos[2]) > m_vSize[2] + fDeltaHack) {
                RemoveWeapon(m_aWeapons[i]);
                bWeaponsRemoved = true;
            }
        }
    }
    if (bWeaponsRemoved) {
        RepositionWeapons();
    }
}

// 0x00398220: ZWeaponStorage::RepositionWeapons (552 bytes)
void ZWeaponStorage::RepositionWeapons() {
    int iRifle = 0;
    int iPistol = 0;
    // One slot per weapon; 1/13 of the usable box width.
    float s = (m_vSize[0] * 2.0f - 20.0f) / 13.0f;
    for (int i = 0; i < m_iNrOfRiflesInBox + m_iNrOfPistolsInBox; i++) {
        V3 ws;
        V3 p;
        m_aWeapons[i]->GetSize(ws);
        if (IsRifle(m_aWeapons[i])) {
            vaddscalar(p, m_vPos, m_mMat, 1.0f);
            vaddscalar(p, p, &m_mMat[6], iRifle * s - m_vSize[0] + 10.0f);
            p[1] += 20.0f;
            iRifle++;
        } else {
            vaddscalar(p, m_vPos, m_mMat, 17.0f);
            vaddscalar(p, p, &m_mMat[6], iPistol * s - m_vSize[0] + 10.0f);
            iPistol++;
        }
        M33 weaponMat;
        v3copy(weaponMat, &m_mMat[6]);
        v3copy(&weaponMat[3], m_mMat);
        v3copy(&weaponMat[6], &m_mMat[3]);
        vneg(&weaponMat[3]);
        vneg(weaponMat);
        m_aWeapons[i]->Place(weaponMat, p);
    }
}

// 0x00398448: ZWeaponStorage::CanAddWeaponToStorage (160 bytes)
bool ZWeaponStorage::CanAddWeaponToStorage(ZHM3ItemWeapon *pWeapon) {
    if (!pWeapon->GetWeaponTemplate()->CanFireProjectiles()) {
        return false;
    }
    if (m_iNrOfRiflesInBox + m_iNrOfPistolsInBox >= MAX_WEAPONS_IN_BOX) {
        return false;
    }
    if (IsRifle(pWeapon) && m_iNrOfRiflesInBox >= MAX_RIFLES_IN_BOX) {
        return false;
    }
    return m_iNrOfPistolsInBox < MAX_PISTOLS_IN_BOX;
}

// 0x003984e8: ZWeaponStorage::AddWeapon (108 bytes)
bool ZWeaponStorage::AddWeapon(ZHM3ItemWeapon *pWeapon) {
    int iNrOfWeapons = m_iNrOfRiflesInBox + m_iNrOfPistolsInBox;
    if (iNrOfWeapons >= 28) {
        return false;
    }
    m_aWeapons[iNrOfWeapons] = pWeapon;
    if (IsRifle(pWeapon)) {
        m_iNrOfRiflesInBox++;
    } else {
        m_iNrOfPistolsInBox++;
    }
    return true;
}

// 0x00398554: ZWeaponStorage::RemoveWeapon (200 bytes)
bool ZWeaponStorage::RemoveWeapon(ZHM3ItemWeapon *pWeapon) {
    int iIndex = -1;
    for (int i = 0; i < 28; i++) {
        if (m_aWeapons[i] == pWeapon) {
            iIndex = i;
            break;
        }
    }
    if (iIndex == -1) {
        return false;
    }
    int iNrOfWeapons = m_iNrOfRiflesInBox + m_iNrOfPistolsInBox;
    if (iNrOfWeapons >= 2) {
        m_aWeapons[iIndex] = m_aWeapons[iNrOfWeapons - 1];
        m_aWeapons[iNrOfWeapons - 1] = 0;
    } else {
        m_aWeapons[iIndex] = 0;
    }
    if (IsRifle(pWeapon)) {
        m_iNrOfRiflesInBox--;
    } else {
        m_iNrOfPistolsInBox--;
    }
    return true;
}

// 0x0039861c: ZWeaponStorage::PlaceWeaponInStorage (88 bytes)
void ZWeaponStorage::PlaceWeaponInStorage(ZHM3ItemWeapon *pWeapon) {
    UpdateStorage();
    if (AddWeapon(pWeapon)) {
        RepositionWeapons();
    }
}

// 0x00398674: ZWeaponStorage::RemoveWeaponFromStorage (88 bytes)
void ZWeaponStorage::RemoveWeaponFromStorage(ZHM3ItemWeapon *pWeapon) {
    UpdateStorage();
    if (RemoveWeapon(pWeapon)) {
        RepositionWeapons();
    }
}

// 0x003986cc: ZWeaponStorage::GetStoragePosDir (108 bytes)
void ZWeaponStorage::GetStoragePosDir(float *pos, float *dir) {
    ZGEOM *pUsePos = ZGEOM::RefToPtr(m_rUsePos);
    if (pUsePos != 0) {
        M33 mRoot;
        pUsePos->GetRootTM(mRoot, pos);
        v3copy(dir, mRoot);
        vneg(dir);
    }
}

// 0x00398738: ZWeaponStorage::NrOfWeaponInStorage (160 bytes)
int ZWeaponStorage::NrOfWeaponInStorage(EHM3ItemType eWeaponType) {
    int iCount = 0;
    for (int i = 0; i < m_iNrOfRiflesInBox + m_iNrOfPistolsInBox; i++) {
        if (eWeaponType == m_aWeapons[i]->GetHM3ItemType()) {
            iCount++;
        }
    }
    return iCount;
}

// 0x003987d8: ZWeaponStorage::IsWeaponInStorage (148 bytes)
bool ZWeaponStorage::IsWeaponInStorage(EHM3ItemType eWeaponType) {
    for (int i = 0; i < m_iNrOfRiflesInBox + m_iNrOfPistolsInBox; i++) {
        if (eWeaponType == m_aWeapons[i]->GetHM3ItemType()) {
            return true;
        }
    }
    return false;
}

// 0x0039886c: ZWeaponStorage::GetWeaponRefFromStorage (172 bytes)
REF ZWeaponStorage::GetWeaponRefFromStorage(EHM3ItemType eWeaponType) {
    for (int i = 0; i < m_iNrOfRiflesInBox + m_iNrOfPistolsInBox; i++) {
        if (eWeaponType == m_aWeapons[i]->GetHM3ItemType()) {
            return m_aWeapons[i]->GetRef();
        }
    }
    return 0;
}

// 0x00398918: ZHitmanWeaponStorage::sStorageGrid::sStorageGrid (20 bytes)
ZHitmanWeaponStorage::sStorageGrid::sStorageGrid() {
    ResetStorage();
}

// 0x0039892c: ZHitmanWeaponStorage::sStorageGrid::ResetStorage (12 bytes)
void ZHitmanWeaponStorage::sStorageGrid::ResetStorage() {
    m_aLayers[0] = 0;
    m_aLayers[1] = 0;
}

// 0x00398938: ZHitmanWeaponStorage::sStorageGrid::InitializeSlotSize (136 bytes)
void ZHitmanWeaponStorage::sStorageGrid::InitializeSlotSize(float *vContainerSize) {
    float fSizeX = vContainerSize[0];
    float fSizeY = vContainerSize[1];
    float fSizeZ = vContainerSize[2];
    float *pSlotSize = m_vSlotSize;
    zmath::vset(pSlotSize, fSizeX, fSizeY, fSizeZ);
    m_vSlotSize[0] = (m_vSlotSize[0] - 4.0f) * 0.125f;
    m_vSlotSize[2] = (m_vSlotSize[2] - 6.5f) * 0.25f;
    m_vSlotSize[1] = m_vSlotSize[1] * 0.5f;
}

// 0x003989c0: ZHitmanWeaponStorage::sStorageGrid::CalculateLocalSlotCenterPosition (236 bytes)
void ZHitmanWeaponStorage::sStorageGrid::CalculateLocalSlotCenterPosition(float *vCenterPos, int iLayer, int iIndx, int iSlots) {
    float x = m_vSlotSize[0] * -8.0f;
    float z = m_vSlotSize[2] * -4.0f;
    zmath::vset(vCenterPos, x, 0.0f, z);
    int column = iIndx % 8;
    int row = (iIndx - column) / 8;
    vCenterPos[0] += column * (2.0f * m_vSlotSize[0]) + iSlots * m_vSlotSize[0];
    vCenterPos[1] = iLayer * (2.0f * m_vSlotSize[1]) + m_vSlotSize[1];
    vCenterPos[2] += m_vSlotSize[2] * 8.0f + 2.5f - (row * (2.0f * m_vSlotSize[2]) + m_vSlotSize[2]);
}

// 0x00398aac: ZHitmanWeaponStorage::sStorageGrid::FindConsecutiveFreeSlots (192 bytes)
void ZHitmanWeaponStorage::sStorageGrid::FindConsecutiveFreeSlots(int iSlots, int &iLayer, int &iIndx) {
    iLayer = -1;
    iIndx = -1;
    int lastStartSlot = 9 - iSlots;
    int searchMask = 1;
    for (int i = 1; i < iSlots; i++) {
        searchMask <<= 1;
        searchMask |= 1;
    }
    int slotMask = searchMask;
    const int32 *pLayerBits = m_aLayers;
    for (int layer = 0; layer < 2; layer++) {
        searchMask = slotMask;
        for (int row = 0; row < 4; row++) {
            for (int startSlot = 0; startSlot < lastStartSlot; startSlot++) {
                if (startSlot != 0) {
                    searchMask <<= 1;
                }
                if ((searchMask & *pLayerBits) == 0) {
                    iIndx = row * 8 + startSlot;
                    iLayer = layer;
                    return;
                }
            }
            searchMask <<= iSlots;
        }
        pLayerBits++;
    }
}

// 0x00398b6c: ZHitmanWeaponStorage::sStorageGrid::OccupySlots (76 bytes)
void ZHitmanWeaponStorage::sStorageGrid::OccupySlots(int iLayer, int iIndx, int iSlots) {
    int slotMask = 1;
    for (int i = 1; i < iSlots; i++) {
        slotMask <<= 1;
        slotMask |= 1;
    }
    slotMask <<= iIndx;
    m_aLayers[iLayer] |= slotMask;
}

// 0x00398bb8: ZHitmanWeaponStorage::ZHitmanWeaponStorage (68 bytes)
ZHitmanWeaponStorage::ZHitmanWeaponStorage() {
    m_iNrOfRiflesInBox = 0;
    m_iNrOfPistolsInBox = 0;
    m_fAllowUpdateStorageTime = 0.0f;
}

// 0x00398bfc: ZHitmanWeaponStorage::Init (156 bytes)
void ZHitmanWeaponStorage::Init() {
    memset(m_aWeapons, 0, sizeof(m_aWeapons));
    m_pBaseGeom->GetRootTM(m_mMat, m_vPos);
    float *vSize = m_vSize;
    zmath::vset(vSize, 68.0f, 15.0f, 25.0f);
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->SetHitmanWeaponStorage(this);
    }
}

// 0x00398c98: ZHitmanWeaponStorage::Init2 (304 bytes)
void ZHitmanWeaponStorage::Init2() {
    ZAction *pAction = static_cast<ZAction *>(m_pBaseGeom->AddEvent("ZGEOM_Action"));
    const char *szActionName = g_pEngineData->m_pLocaleResources->GetResourceText("", "/AllLevels/Actions/UseHMWeaponStorage");
    REF rHitman = GetHM3GameData()->m_rHitman;
    pAction->Initialize(szActionName, 0, AT_HMUSEWEAPONSTORAGE, 0, rHitman, 100, 0, 0);
    if (GetHM3GameData()->GetIngameMap()
        && (GetHM3GameData()->GetDifficulty() < 2 || m_eType == NORMAL)) {
        SIconInstance sInstance;
        if (m_eType == NORMAL) {
            sInstance.iIconIndex = CMapObject::ICA;
        } else {
            sInstance.iIconIndex = CMapObject::InterestPoint;
        }
        sInstance.bVisible = true;
        sInstance.rGeomObj = m_pBaseGeom->GetRef();
        GetHM3GameData()->GetIngameMap()->AddIcon(&sInstance, false);
    }
    m_Storage.InitializeSlotSize(m_vSize);
}

// 0x00398dc8: ZHitmanWeaponStorage::PostLoad (128 bytes)
bool ZHitmanWeaponStorage::PostLoad(ISerializerStream &stream) {
    bool bLoaded = ZEventBase::PostLoad(stream);
    m_pBaseGeom->GetRootTM(m_mMat, m_vPos);
    float *vSize = m_vSize;
    zmath::vset(vSize, 68.0f, 15.0f, 25.0f);
    RepositionWeapons();
    return bLoaded;
}

// 0x00398e48: ZHitmanWeaponStorage::IsRifle (64 bytes)
bool ZHitmanWeaponStorage::IsRifle(ZHM3ItemWeapon *pWeapon) {
    WEAPONTYPE eWeaponType = pWeapon->GetWeaponTemplate()->GetWeaponType();
    return eWeaponType >= WT_SUBMACHINEGUN && eWeaponType <= WT_SHOTGUN;
}

// 0x00398e88: ZHitmanWeaponStorage::UpdateStorage (320 bytes)
void ZHitmanWeaponStorage::UpdateStorage() {
    bool bWeaponsRemoved = false;
    for (int i = 0; i < m_iNrOfRiflesInBox + m_iNrOfPistolsInBox; i++) {
        bool bHidden = m_aWeapons[i]->m_pBaseGeom->IsHidden();
        if (m_aWeapons[i]->GetItemOwner() != 0 || bHidden) {
            RemoveWeapon(m_aWeapons[i]);
            bWeaponsRemoved = true;
        } else {
            V3 pos;
            ZHM3ItemWeapon *pAWeapon = m_aWeapons[i];
            pAWeapon->GetCen(pos);
            m_aWeapons[i]->GetRootPoint(pos);
            m_pBaseGeom->GetLocalPoint(pos);
            float fDeltaHack = 1.0f;
            if (ZAbs(pos[0]) > m_vSize[0] + fDeltaHack || ZAbs(pos[2]) > m_vSize[2] + fDeltaHack) {
                RemoveWeapon(m_aWeapons[i]);
                bWeaponsRemoved = true;
            }
        }
    }
    if (bWeaponsRemoved) {
        RepositionWeapons();
    }
}

// 0x00398fc8: ZHitmanWeaponStorage::RepositionWeapons (756 bytes)
void ZHitmanWeaponStorage::RepositionWeapons() {
    m_Storage.m_aLayers[0] = 0;
    m_Storage.m_aLayers[1] = 0;
    M33 weaponMat;
    V3 temp;
    M33 tempMat;
    mcpy(weaponMat, m_mMat);
    temp[0] = weaponMat[3];
    temp[1] = weaponMat[4];
    temp[2] = weaponMat[5];
    float x = weaponMat[0];
    float y = weaponMat[1];
    float z = weaponMat[2];
    weaponMat[3] = x;
    weaponMat[4] = y;
    weaponMat[5] = z;
    x = temp[0];
    y = temp[1];
    z = temp[2];
    weaponMat[0] = x;
    weaponMat[1] = y;
    weaponMat[2] = z;
    vneg(weaponMat + 6);
    vneg(weaponMat + 3);
    vneg(weaponMat);
    mrotaxis(-120.0f, m_mMat[6], m_mMat[7], m_mMat[8], tempMat);
    mmmul(weaponMat, tempMat);
    for (int i = 0; i < m_iNrOfRiflesInBox + m_iNrOfPistolsInBox; i++) {
        V3 pCenter;
        V3 p;
        V3 s;
        ZHM3ItemTool::GetCenSize(m_aWeapons[i], pCenter, s);
        vabs(s, s);
        float m = ZMAX(s[2], ZMAX(s[1], s[0]));
        int slots = static_cast<int>(m / m_Storage.m_vSlotSize[0] + 0.9f);
        if (slots > 8) {
            slots = 8;
        }
        int layer;
        int indx;
        m_Storage.FindConsecutiveFreeSlots(slots, layer, indx);
        if (indx != -1) {
            m_Storage.CalculateLocalSlotCenterPosition(p, layer, indx, slots);
            m_Storage.OccupySlots(layer, indx, slots);
            m_pBaseGeom->GetRootPoint(p);
            m_aWeapons[i]->Place(weaponMat, p);
            ZHM3ItemTool::GetBBOffsetSize(m_aWeapons[i], pCenter, s);
            M33 mMain;
            V3 vMain;
            m_aWeapons[i]->GetMain()->GetMatPos(mMain, vMain);
            vmmul(pCenter, pCenter, mMain);
            vadd(pCenter, vMain);
            m_aWeapons[i]->GetRootPoint(pCenter);
            V3 dir;
            vsub(dir, p, pCenter);
            vadd(p, dir);
            m_aWeapons[i]->Place(weaponMat, p);
        }
    }
}

// 0x003992bc: ZHitmanWeaponStorage::AddWeapon (108 bytes)
bool ZHitmanWeaponStorage::AddWeapon(ZHM3ItemWeapon *pWeapon) {
    int iNrOfWeapons = m_iNrOfRiflesInBox + m_iNrOfPistolsInBox;
    if (iNrOfWeapons >= 28) {
        return false;
    }
    m_aWeapons[iNrOfWeapons] = pWeapon;
    if (IsRifle(pWeapon)) {
        m_iNrOfRiflesInBox++;
    } else {
        m_iNrOfPistolsInBox++;
    }
    return true;
}

// 0x00399328: ZHitmanWeaponStorage::RemoveWeapon (200 bytes)
bool ZHitmanWeaponStorage::RemoveWeapon(ZHM3ItemWeapon *pWeapon) {
    int iIndex = -1;
    for (int i = 0; i < 28; i++) {
        if (m_aWeapons[i] == pWeapon) {
            iIndex = i;
            break;
        }
    }
    if (iIndex == -1) {
        return false;
    }
    int iNrOfWeapons = m_iNrOfRiflesInBox + m_iNrOfPistolsInBox;
    if (iNrOfWeapons >= 2) {
        m_aWeapons[iIndex] = m_aWeapons[iNrOfWeapons - 1];
        m_aWeapons[iNrOfWeapons - 1] = 0;
    } else {
        m_aWeapons[iIndex] = 0;
    }
    if (IsRifle(pWeapon)) {
        m_iNrOfRiflesInBox--;
    } else {
        m_iNrOfPistolsInBox--;
    }
    return true;
}

// 0x003993f0: ZHitmanWeaponStorage::PlaceWeaponInStorage (104 bytes)
void ZHitmanWeaponStorage::PlaceWeaponInStorage(ZHM3ItemWeapon *pWeapon) {
    ZCheckVisible::m_pCheckVisible->RemoveSeeableItem(pWeapon);
    UpdateStorage();
    if (AddWeapon(pWeapon)) {
        RepositionWeapons();
    }
}

// 0x00399458: ZHitmanWeaponStorage::EmptyStorage (128 bytes)
void ZHitmanWeaponStorage::EmptyStorage(ZLevelLinking *pLevelLinking) {
    for (int i = 0; i < m_iNrOfRiflesInBox + m_iNrOfPistolsInBox; i++) {
        pLevelLinking->AddAvailableItem(m_aWeapons[i], false);
    }
}

// 0x003994d8: ZHitmanWeaponStorage::CanAddWeaponToStorage (504 bytes)
bool ZHitmanWeaponStorage::CanAddWeaponToStorage(ZHM3ItemWeapon *pWeapon) {
    if (GetHM3GameData()->GetHitman()->IsDualWeaponsEquipped()) {
        return false;
    }
    EHM3ItemType eWeaponType = pWeapon->GetHM3ItemType();
    if (!ZHM3ItemTool::IsCustomWeapon(eWeaponType)) {
        ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
        if (pLevelLinking != 0 && !pLevelLinking->IsItemAllowedAvailable(eWeaponType)) {
            return false;
        }
    }
    if (g_pSysInterface->FrameTime > m_fAllowUpdateStorageTime) {
        UpdateStorage();
        m_fAllowUpdateStorageTime = g_pSysInterface->FrameTime + 1.0f;
    }
    for (int i = 0; i < m_iNrOfRiflesInBox + m_iNrOfPistolsInBox; i++) {
        if (m_aWeapons[i]->GetHM3ItemType() == eWeaponType) {
            return false;
        }
    }
    V3 pCenter;
    V3 s;
    ZHM3ItemTool::GetCenSize(pWeapon, pCenter, s);
    vabs(s, s);
    float m = ZMAX(s[2], ZMAX(s[1], s[0]));
    int slots = static_cast<int>(m / m_Storage.m_vSlotSize[2] + 0.5f);
    if (slots > 8) {
        slots = 8;
    }
    int layer;
    int indx;
    m_Storage.FindConsecutiveFreeSlots(slots, layer, indx);
    return indx != -1;
}

// 0x003996d0: ZHitmanWeaponStorage::NrOfCustomWeaponsInStorage (152 bytes)
int ZHitmanWeaponStorage::NrOfCustomWeaponsInStorage() {
    int iCount = 0;
    for (int i = 0; i < m_iNrOfRiflesInBox + m_iNrOfPistolsInBox; i++) {
        if (ZHM3ItemTool::IsCustomWeapon(m_aWeapons[i]->GetHM3ItemType())) {
            iCount++;
        }
    }
    return iCount;
}

// 0x00399768: __static_initialization_and_destruction_0 (1372 bytes)

// 0x00399cc4: global constructors keyed to ZBoxPrimitive_ZGuardQuarterController_ClassInfo (28 bytes)

// 0x00399ce0: global destructors keyed to ZBoxPrimitive_ZGuardQuarterController_ClassInfo (28 bytes)

// 0x0046765c: ZWeaponStorage::~ZWeaponStorage (36 bytes)
ZWeaponStorage::~ZWeaponStorage() {
}

// 0x00467680: ZWeaponStorage::~ZWeaponStorage (64 bytes)

// 0x004676c0: ZHitmanWeaponStorage::~ZHitmanWeaponStorage (36 bytes)
ZHitmanWeaponStorage::~ZHitmanWeaponStorage() {
}

// 0x004676e4: ZHitmanWeaponStorage::~ZHitmanWeaponStorage (64 bytes)

// 0x00467724: ZGuardQuarterController::~ZGuardQuarterController (72 bytes)
ZGuardQuarterController::~ZGuardQuarterController() {
}

// 0x0046776c: ZGuardQuarterController::~ZGuardQuarterController (88 bytes)

// 0x004677c4: ZWeaponStorage::GetProperties (12 bytes)
const ZPropertyInfo &ZWeaponStorage::GetProperties() const {
    return Info;
}

// 0x004677d0: ZHitmanWeaponStorage::GetProperties (12 bytes)
const ZPropertyInfo &ZHitmanWeaponStorage::GetProperties() const {
    return Info;
}

// 0x004677dc: ZGuardQuarterController::GetProperties (12 bytes)
const ZPropertyInfo &ZGuardQuarterController::GetProperties() const {
    return Info;
}

// 0x004677e8: ZGuardQuarterController::CopyData (8 bytes)
void ZGuardQuarterController::CopyData(ZEventBase *pSource) {}

// 0x004677f0: ZFactoryProducer<ZGuardQuarterController>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZGuardQuarterController>::Create(ZROUTCLASSINFO &);

// 0x0046784c: ZFactoryProducer<ZWeaponStorage>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZWeaponStorage>::Create(ZROUTCLASSINFO &);

// 0x004678a8: ZFactoryProducer<ZHitmanWeaponStorage>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHitmanWeaponStorage>::Create(ZROUTCLASSINFO &);
