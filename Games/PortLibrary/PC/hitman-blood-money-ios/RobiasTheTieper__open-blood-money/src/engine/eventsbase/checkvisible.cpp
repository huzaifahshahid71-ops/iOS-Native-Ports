#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/eventsbase/coli.h"
#include "engine/system/abs.h"
#include "engine/system/zassert.h"
#include "engine/system/_ps2/dot.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/geomsextend/zctrliklnkobj.h"
#include "engine/enginedata/gamedata.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/globals/globals.h"
#include "engine/geomsextend/zactor.h"
#include "engine/geomsextend/zplayer.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/decalvisible.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "openblood/replaceable.h"

int g_lInvisible = 0;
ZCheckVisible *ZCheckVisible::m_pCheckVisible = 0;
SeeableType ZCheckVisible::m_CallbackWantedMask;
int g_iBlind = 0;

int g_iShowCellsForSeer = -1;
ZCellBitmap g_DebugShowCells;
const Locator Locator::Invalid(INVALID);

ZROUTCLASSINFO ZLIST_CheckVisible_ClassInfo("ZLIST_CheckVisible", sizeof(ZCheckVisible), 0, "CheckVisible", "ZLIST", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZCheckVisible> ZCheckVisible_Producer("ZLIST_CheckVisible",
    ZLIST_CheckVisible_ClassInfo);
ZFactoryProducer<ZCheckVisible> ZCheckVisible_Producer2("CheckVisible",
    ZLIST_CheckVisible_ClassInfo);

// 0x001d4e1c: ZSeeable::LoadSave (164 bytes)
void ZSeeable::LoadSave(ISerializerStream &stream, const bool bLoading) {
    stream.Exchange("type", type);
    if (type & SEEABLE_DecalMask) {
        stream.Exchange("wTime", wTime);
        stream.Exchange("wDecalType", wDecalType);
    } else {
        stream.Exchange("pSeeable", pSeeable);
    }
    stream.Exchange("pos", pos);
}

// 0x001d4ec0: ZSpaceCell::AddSeeable (76 bytes)
uint8 ZSpaceCell::AddSeeable(SeeableID id, bool bIsPlayer) {
    uint8 index;
    if (m_iNumSeeables >= SEEABLES_PER_CELL || (m_iNumSeeables >= SEEABLES_PER_CELL - 1 && !bIsPlayer)) {
        return ILLEGAL_INDEX;
    }
    index = m_iNumSeeables++;
    m_Seeables[index] = id;
    return index;
}

// 0x001d4f0c: ZSpaceCell::RemoveSeeable (120 bytes)
void ZSpaceCell::RemoveSeeable(uint8 index) {
    m_iNumSeeables--;
    if (index < m_iNumSeeables) {
        ZCheckVisible &vision = ZCheckVisible::Instance();
        for (uint8 m = index; m < m_iNumSeeables; m++) {
            m_Seeables[m] = m_Seeables[m + 1];
            vision.GetSeeable(m_Seeables[m]).DecrementLocatorIndex();
        }
    }
}

// 0x001d4f84: ZVisibilitySpace::Initialize (676 bytes)
void ZVisibilitySpace::Initialize() {
    zmath::vset(m_vLow, 1.0e38f, 1.0e38f, 1.0e38f);
    zmath::vset(m_vHigh, -1.0e38f, -1.0e38f, -1.0e38f);

    for (ZBaseGeom *pGeom = g_pEngineData->m_pRoot->m_pBaseGeom; pGeom;
        g_pEngineData->m_pRoot->RecurGetNext(const_cast<const ZBaseGeom **>(&pGeom))) {
        if (IsGeomType<ZROOM>(pGeom)) {
            ZROOM *pRoom = static_cast<ZROOM *>(pGeom->m_pExtraGeom);
            if (stristr(pRoom->Name(), "VisionSpaceBox")) {
                V3 RoomCen;
                V3 RoomSize;
                pGeom->GetRootBox(RoomCen, RoomSize);
                for (int i = 0; i < 3; i++) {
                    m_vHigh[i] = RoomCen[i] + RoomSize[i];
                    m_vLow[i] = RoomCen[i] - RoomSize[i];
                }
                break;
            }
            if (!stristr(pRoom->Name(), "backdrop") && pRoom != g_pEngineData->m_pRoot
                && !pRoom->NotInRoomTree()) {
                V3 RoomCen;
                V3 RoomSize;
                pGeom->GetRootBox(RoomCen, RoomSize);
                for (int i = 0; i < 3; i++) {
                    if (m_vHigh[i] < RoomCen[i] + RoomSize[i]) {
                        m_vHigh[i] = RoomCen[i] + RoomSize[i];
                    }
                    if (RoomCen[i] - RoomSize[i] < m_vLow[i]) {
                        m_vLow[i] = RoomCen[i] - RoomSize[i];
                    }
                }
            }
        }
    }

    m_vCellSize[0] = (m_vHigh[0] - m_vLow[0]) / ZCellCoordinate::XSEGMENTS;
    m_vCellSize[1] = m_vHigh[1] - m_vLow[1];
    m_vCellSize[2] = (m_vHigh[2] - m_vLow[2]) / ZCellCoordinate::ZSEGMENTS;

    m_vCellSizeInv[0] = 1.0f / m_vCellSize[0];
    m_vCellSizeInv[1] = 1.0f / m_vCellSize[1];
    m_vCellSizeInv[2] = 1.0f / m_vCellSize[2];
}

static inline int32 ZAbsInt(const int32 v) {
    return v < 0 ? -v : v;
}

static inline void MergeSignBit(float &fAxis, const float &fDirection) {
    reinterpret_cast<uint32 &>(fAxis) |= reinterpret_cast<const uint32 &>(fDirection) & 0x80000000;
}

// 0x001d5228: ZVisibilitySpace::UpdateSeeable (936 bytes)
Locator ZVisibilitySpace::UpdateSeeable(const SeeableID id, const Locator locator, float *pos, bool bIsPlayer) {
    const ZCellCoordinate new_cell_coordinate = FindCell(pos);
    if (new_cell_coordinate.IsValid()) {
        bool notify_movement;
        if (locator.IsValid()) {
            const int8 dist_x = ZAbsInt(locator.m_X - new_cell_coordinate.m_X);
            const int8 dist_y = ZAbsInt(locator.m_Y - new_cell_coordinate.m_Y);
            const int8 dist_z = ZAbsInt(locator.m_Z - new_cell_coordinate.m_Z);
            if (dist_x == 0 && dist_y == 0 && dist_z == 0) {
                return locator;
            }
            notify_movement = !(dist_x < 2 && dist_y < 2 && dist_z < 2);
            GetCell(locator).RemoveSeeable(locator.GetCellIndex());
        } else {
            notify_movement = true;
        }
        uint8 new_index = GetCell(new_cell_coordinate).AddSeeable(id, bIsPlayer);
        if (notify_movement && new_index != ZSpaceCell::ILLEGAL_INDEX) {
            ZCheckVisible::m_pCheckVisible->NotifySeersOfCellChange(id, new_cell_coordinate);
        }
        return Locator(new_cell_coordinate, new_index);
    }
    if (locator.IsValid()) {
        GetCell(locator).RemoveSeeable(locator.GetCellIndex());
    }
    return Locator::Invalid;
}

// 0x001d55d0: ZVisibilitySpace::RemoveSeeable (160 bytes)
void ZVisibilitySpace::RemoveSeeable(Locator locator) {
    if (locator.IsValid()) {
        GetCell(locator).RemoveSeeable(locator.GetCellIndex());
    }
}

// 0x001d5670: ZVisibilitySpace::AddSeeable (268 bytes)
Locator ZVisibilitySpace::AddSeeable(const float *pos, SeeableID id, bool bIsPlayer) {
    const ZCellCoordinate cell = FindCell(pos);
    Locator locator(cell, GetCell(cell).AddSeeable(id, bIsPlayer));
    return locator;
}

// 0x001d577c: ZCheckVisible::GetFreeSeeableSlot (88 bytes)
SeeableID ZCheckVisible::GetFreeSeeableSlot() {
    for (uint32 slot = 0; slot < 200; slot++) {
        if (m_Seeables[slot].pSeeable == 0) {
            if (slot >= m_iNumSeeables) {
                m_iNumSeeables = slot + 1;
            }
            return slot;
        }
    }
    return NOID;
}

// 0x001d57d4: ZCheckVisible::AddSeeable (240 bytes)
SeeableID ZCheckVisible::AddSeeable(ZGEOM *pObject, float *pos, SeeableType type) {
    SeeableID id = GetFreeSeeableSlot();
    if (id != NOID) {
        m_Seeables[id].pSeeable = pObject;
        m_Seeables[id].type = type;
        m_Seeables[id].locator = m_Space.AddSeeable(pos, id, type == SEEABLE_Player);
        vcopy(m_Seeables[id].pos, pos);
    }
    return id;
}

// 0x001d58c4: ZCheckVisible::FindSeeableID (92 bytes)
SeeableID ZCheckVisible::FindSeeableID(const ZGEOM *pObject) {
    for (uint32 id = 0; id < m_iNumSeeables; id++) {
        const ZSeeable &seeable = m_Seeables[id];
        if ((seeable.type & SEEABLE_DecalMask) == 0 && seeable.pSeeable == pObject) {
            return id;
        }
    }
    return NOID;
}

// 0x001d5920: ZCheckVisible::AddSeeableItem (100 bytes)
void ZCheckVisible::AddSeeableItem(ZItem *pItem) {
    V3 vPos;
    pItem->GetCen(vPos);
    pItem->GetRootPoint(vPos);
    SeeableID id = AddSeeable(pItem, vPos, SEEABLE_Item);
    if (id != NOID) {
        pItem->SetVisionID(id);
    }
}

// 0x001d5984: ZCheckVisible::AddSeeableActor (116 bytes)
void ZCheckVisible::AddSeeableActor(ZLNKWHANDS *pActor, SeeableType type) {
    if (pActor->GetVisionID() == NOID) {
        V3 vPos;
        pActor->GetVisionPos(vPos);
        pActor->SetVisionID(AddSeeable(pActor, vPos, type));
    }
}

// 0x001d59f8: ZCheckVisible::AddSeeableDecalIfNecessary (504 bytes)
void ZCheckVisible::AddSeeableDecalIfNecessary(const COLI *pColi, float fTimeout, uint8 type, float fMinDistance) {
    if (fMinDistance > -1.0f && DecalWithinDistance(pColi, type, fMinDistance)) {
        return;
    }
    SeeableID id = GetFreeSeeableSlot();
    if (id == NOID) {
        return;
    }
    if (m_iHighestSeeableDecalID < id) {
        m_iHighestSeeableDecalID = id;
    }
    ZSeeable &seeable = m_Seeables[id];
    V3 norm;
    pColi->Normal(norm);
    ZGEOM *pColiGeom = ZGEOM::RefToPtr(pColi->ColiRef);
    pColiGeom->GetRootVect(norm);
    vcopy(seeable.pos, pColi->cp);
    vaddscalar(seeable.pos, norm, 10.0f);
    seeable.locator = m_Space.AddSeeable(seeable.pos, id);
    seeable.wTime = static_cast<int16>(fTimeout * 60.0f);
    seeable.wDecalType = type;
    if (ZAbs(norm[1]) < 0.3f) {
        seeable.type = SEEABLE_WallDecal;
    } else {
        seeable.type = SEEABLE_GroundDecal;
    }
}

// 0x001d5bf0: ZCheckVisible::DecalWithinDistance (472 bytes)
bool ZCheckVisible::DecalWithinDistance(const COLI *pColi, uint8 type, float fMinDistance) {
    const ZCellCoordinate cell = m_Space.FindCell(pColi->cp);
    ZCellCoordinate c;
    ZCellCoordinate low;
    ZCellCoordinate high;
    const ZCellCoordinate dist = GetDistanceInCells(fMinDistance);
    ExcludeCellsByDistance(cell, dist, high, low);
    for (c.m_X = low.m_X; c.m_X <= high.m_X; c.m_X++) {
        for (c.m_Y = low.m_Y; c.m_Y <= high.m_Y; c.m_Y++) {
            for (c.m_Z = low.m_Z; c.m_Z <= high.m_Z; c.m_Z++) {
                if (CellHasDecalWithinDistance(c, type, pColi->cp, fMinDistance)) {
                    return true;
                }
            }
        }
    }
    return false;
}

// 0x001d5dc8: ZCheckVisible::CellHasDecalWithinDistance (252 bytes)
bool ZCheckVisible::CellHasDecalWithinDistance(ZCellCoordinate &c, uint8 type, const float *pos, float fDistance) {
    ZSpaceCell &cell = m_Space.GetCell(c);
    uint8 numSeeables = cell.GetNumSeeables();
    for (uint32 i = 0; i < numSeeables; i++) {
        const ZSeeable &seeable = m_Seeables[cell.GetSeeableID(i)];
        if ((seeable.type & SEEABLE_DecalMask) != 0 && seeable.wDecalType == type
            && vdist(pos, seeable.pos) < fDistance) {
            return true;
        }
    }
    return false;
}

// 0x001d5ec4: ZCheckVisible::UpdateSeeable (228 bytes)
void ZCheckVisible::UpdateSeeable(uint8 id, float *pos) {
    ZSeeable &seeable = m_Seeables[id];
    Locator loc = m_Space.UpdateSeeable(id, seeable.locator, pos, m_Seeables[id].type == SEEABLE_Player);
    seeable.locator = loc;
    vcopy(seeable.pos, pos);
}

// 0x001d5fa8: ZCheckVisible::UpdateSeeableActor (104 bytes)
void ZCheckVisible::UpdateSeeableActor(ZLNKWHANDS *pActor) {
    SeeableID id = pActor->GetVisionID();
    if (id == NOID) {
        AddSeeableActor(pActor, SEEABLE_Actor);
    } else {
        V3 vPos;
        pActor->GetVisionPos(vPos);
        UpdateSeeable(id, vPos);
    }
}

// 0x001d6010: ZCheckVisible::UpdateSeeableItem (120 bytes)
void ZCheckVisible::UpdateSeeableItem(ZItem *pItem) {
    uint32 id = pItem->GetVisionID();
    if (id == NOID) {
        AddSeeableItem(pItem);
    } else {
        V3 pos;
        pItem->GetCen(pos);
        pItem->GetRootPoint(pos);
        UpdateSeeable(id, pos);
    }
}

// 0x001d6088: ZCheckVisible::RemoveSeeableItem (68 bytes)
void ZCheckVisible::RemoveSeeableItem(ZItem *pItem) {
    uint32 id = pItem->GetVisionID();
    if (id != NOID) {
        RemoveSeeable(id);
        pItem->SetVisionID(NOID);
    }
}

// 0x001d60cc: ZCheckVisible::RemoveSeeableActor (152 bytes)
void ZCheckVisible::RemoveSeeableActor(ZLNKWHANDS *pActor) {
    uint32 id = pActor->GetVisionID();
    if (id != NOID && !(m_Seeables[id].locator == Locator::Invalid)) {
        RemoveSeeable(id);
        pActor->SetVisionID(NOID);
    }
}

// 0x001d6164: ZCheckVisible::RemoveSeeable (160 bytes)
void ZCheckVisible::RemoveSeeable(uint8 id) {
    SendNotVisibleToSpectators(id);
    m_Space.RemoveSeeable(m_Seeables[id].locator);
    if (id == m_iNumSeeables - 1) {
        m_iNumSeeables = id;
    }
    m_Seeables[id].pSeeable = 0;
}

// 0x001d6204: ZCheckVisible::ZCheckVisible (332 bytes)
ZCheckVisible::ZCheckVisible() {
    m_iHighestSeeableDecalID = -1;
    m_iCurrentIndex = 0;
    m_cCurrentCell.m_X = 0;
    m_cCurrentCell.m_Y = 0;
    m_cCurrentCell.m_Z = 0;
    m_fItemMaxDistance = 2000.0f;
    m_fWallDecalMaxDistance = 1500.0f;
    m_fGroundDecalMaxDistance = 600.0f;
    m_fVisionDistMultiplier = 1.0f;
    m_bResumeSeer = 0;
    m_iNumSeeables = 0;
    m_iNumSeers = 0;
    m_iCurrentSeer = 0;
    m_pCheckVisible = this;
    m_CallbackWantedMask = 0;
    memset(m_Seeables, 0, sizeof(m_Seeables));
    memset(m_Seers, 0, sizeof(m_Seers));
}
ZCheckVisible::~ZCheckVisible() {
    m_pCheckVisible = 0;
}

// 0x001d63c4: ZCheckVisible::NukeIt (12 bytes)
void ZCheckVisible::NukeIt() {
    m_pCheckVisible = 0;
}

// 0x001d63d0: ZCheckVisible::Init (64 bytes)
void ZCheckVisible::Init() {
    g_pGameData->AddEventToCheckPoint(this);
    m_Space.Initialize();
}

// 0x001d6410: ZCheckVisible::Init2 (8 bytes)
void ZCheckVisible::Init2() {}

// 0x001d6418: ZCheckVisible::GetCurrentSpectators (172 bytes)
uint32 ZCheckVisible::GetCurrentSpectators(ZGEOM *pObject, ZGEOM **pSpectators, uint32 iSpectatorsLength) {
    uint32 iCount = 0;
    SeeableID id = FindSeeableID(pObject);
    if (iSpectatorsLength == 0) {
        return 0;
    }
    for (uint32 iSeer = 0; iSeer < m_iNumSeers; iSeer++) {
        if (m_Seers[iSeer].Objects[id].GetVisible()) {
            pSpectators[iCount++] = m_Seers[iSeer].pSeer;
            if (iCount >= iSpectatorsLength) {
                break;
            }
        }
    }
    return iCount;
}

// 0x001d64c4: ZCheckVisible::GetVisibleSeeables (256 bytes)
uint32 ZCheckVisible::GetVisibleSeeables(ZLNKWHANDS *pSeer, ZGEOM **pSpectators, uint32 iSpectatorsLength, SeeableType types) {
    if (iSpectatorsLength == 0) {
        return 0;
    }
    int32 iSeer = -1;
    GetSeer(&iSeer, pSeer);
    uint32 iCount = 0;
    if (iSeer >= 0) {
        const SSeer &seer = m_Seers[iSeer];
        for (uint32 id = 0; id < m_iNumSeeables; id++) {
            const ZSeeable &seeable = m_Seeables[id];
            if ((seeable.type & SEEABLE_DecalMask) == 0 && (seeable.type & types) != 0
                && seer.Objects[id].GetVisible()) {
                pSpectators[iCount++] = seeable.pSeeable;
                if (iCount >= iSpectatorsLength) {
                    break;
                }
            }
        }
        return iCount;
    }
    return 0;
}

// 0x001d65c4: ZCheckVisible::NotifySeersOfCellChange (276 bytes)
void ZCheckVisible::NotifySeersOfCellChange(SeeableID id, const ZCellCoordinate &new_cell) {
    for (uint32 iSeer = 0; iSeer < m_iNumSeers; iSeer++) {
        SSeer &seer = m_Seers[iSeer];
        if (seer.Objects[id].GetVisible() && !new_cell.IsWithin(seer.m_cLowCell, seer.m_cHighCell)) {
            UpdateVisible(iSeer, id, false, false);
        }
    }
}

// 0x001d66d8: ZCheckVisible::SetVisibleTypes (100 bytes)
uint32 ZCheckVisible::SetVisibleTypes(ZGEOM *pSeer, uint32 lVisibleTypes) {
    char szDebugText[128];
    uint32 lOldTypes = 0;
    int32 iSeer;
    if (GetSeer(&iSeer, pSeer)) {
        lOldTypes = m_Seers[iSeer].lVisibleTypes;
        m_Seers[iSeer].lVisibleTypes = lVisibleTypes;
    }
    return lOldTypes;
}

// 0x001d673c: ZCheckVisible::GetVisibleTypes (76 bytes)
uint32 ZCheckVisible::GetVisibleTypes(ZGEOM *pSeer) {
    int32 iSeer;
    if (GetSeer(&iSeer, pSeer)) {
        return m_Seers[iSeer].lVisibleTypes;
    }
    return 0;
}

// 0x001d6788: ZCheckVisible::SendNotVisibleToSpectators (140 bytes)
void ZCheckVisible::SendNotVisibleToSpectators(uint8 id) {
    for (uint32 iSeer = 0; iSeer < m_iNumSeers; iSeer++) {
        SSeer &seer = m_Seers[iSeer];
        SSeerObject &object = seer.Objects[id];
        if (object.GetVisible()) {
            UpdateVisible(iSeer, id, false, false);
        }
    }
}

// 0x001d6814: ZCheckVisible::IsObjectVisibleToSeer (112 bytes)
bool ZCheckVisible::IsObjectVisibleToSeer(const ZGEOM *pSeer, ZGEOM *pObject) {
    int32 iSeer;
    if (GetSeer(&iSeer, pSeer)) {
        SeeableID id = FindSeeableID(pObject);
        return m_Seers[iSeer].Objects[id].GetVisible();
    }
    return false;
}

// 0x001d6884: ZCheckVisible::SetVisionRange (116 bytes)
void ZCheckVisible::SetVisionRange(ZGEOM *pSeer, float fRange) {
    char szDebugText[128];
    int32 lSeer;
    if (GetSeer(&lSeer, pSeer)) {
        float range = fRange >= 10.0f ? ZMIN(fRange, 10000.0f) : 10.0f;
        m_Seers[lSeer].fVisionRange = range;
    }
}

// 0x001d68f8: ZCheckVisible::SetSeerBlind (176 bytes)
void ZCheckVisible::SetSeerBlind(ZGEOM *pSeer, bool bBlind) {
    char szDebugText[128];
    int32 iSeer;
    if (GetSeer(&iSeer, pSeer)) {
        m_Seers[iSeer].bDisabled = bBlind;
        if (bBlind) {
            for (uint32 iSeeable = 0; iSeeable < m_iNumSeeables; iSeeable++) {
                if (m_Seeables[iSeeable].pSeeable) {
                    UpdateVisible(iSeer, iSeeable, false, false);
                }
            }
        }
    }
}

// 0x001d69a8: ZCheckVisible::SetFOV (152 bytes)
void ZCheckVisible::SetFOV(ZGEOM *pSeer, float fFov) {
    char szDebugText[128];
    int32 lSeer;
    if (GetSeer(&lSeer, pSeer)) {
        float fCone = fast_cos(DegToRad(fclamp(fFov, 0.0f, 360.0f) * 0.5f));
        m_Seers[lSeer].fVisionCone = fCone;
    }
}

// 0x001d6a40: ZCheckVisible::SetVerticalFOV (152 bytes)
void ZCheckVisible::SetVerticalFOV(ZGEOM *pSeer, float fFov) {
    char szDebugText[128];
    int32 lSeer;
    if (GetSeer(&lSeer, pSeer)) {
        float fCone = fast_cos(DegToRad(fclamp(fFov, 0.0f, 360.0f) * 0.5f));
        m_Seers[lSeer].fVerticalVisionCone = fCone;
    }
}

// 0x001d6ad8: ZCheckVisible::AddSeer (452 bytes)
uint32 ZCheckVisible::AddSeer(const ZGEOM *pSeer, uint32 lVisibleTypes) {
    int32 iSeer;
    if (GetSeer(&iSeer, pSeer)) {
        return iSeer;
    }
    if (m_iNumSeers >= MAX_SEERS) {
        return 0;
    }
    SSeer &seer = m_Seers[m_iNumSeers];
    memset(&seer, 0, sizeof(SSeer));
    seer.pSeer = const_cast<ZGEOM *>(pSeer);
    seer.fVisionCone = fast_cos(1.0471973f);
    seer.fVisionRange = 3000.0f;
    seer.fLightMultiplier = 1.0f;
    seer.lVisibleTypes = lVisibleTypes;
    seer.fVerticalVisionCone = 0.0f;
    seer.fSixthSenseRange = 0.0f;
    seer.lFlag = 0;
    seer.ttLastTimeChecked = g_pSysInterface->FrameTime;
    seer.fLastTimeFraction = 0.0f;
    vset(seer.vOffset, seer.fLastTimeFraction, seer.fLastTimeFraction, seer.fLastTimeFraction);
    if (IsGeomType<ZCTRLIKLNKOBJ>(pSeer)) {
        seer.lFlag |= SEERFLAG_CtrlLnkObj;
    }
    if (IsGeomType<ZActor>(pSeer)) {
        seer.lFlag |= SEERFLAG_Actor;
    }
    if (IsGeomType<ZPlayer>(pSeer)) {
        seer.lFlag |= SEERFLAG_Player;
    }
    uint32 iNewSeer = m_iNumSeers;
    m_iNumSeers = iNewSeer + 1;
    return iNewSeer;
}

// 0x001d6c9c: ZCheckVisible::GetSeer (68 bytes)
bool ZCheckVisible::GetSeer(int32 *iSeer, const ZGEOM *pSeer) const {
    for (uint32 index = 0; index < m_iNumSeers; index++) {
        if (m_Seers[index].pSeer == pSeer) {
            *iSeer = index;
            return true;
        }
    }
    return false;
}

// 0x001d6ce0: ZCheckVisible::RemoveSeer (120 bytes)
void ZCheckVisible::RemoveSeer(const ZGEOM *pSeer) {
    int32 iSeer;
    if (GetSeer(&iSeer, pSeer)) {
        if (iSeer == m_iNumSeers - 1) {
            m_iNumSeers = iSeer;
        } else {
#if defined(OPENBLOOD_TARGET_PS2)
            memcpy(&m_Seers[iSeer], &m_Seers[iSeer + 1], (m_iNumSeers - iSeer - 1) * sizeof(SSeer));
#else
            memmove(&m_Seers[iSeer], &m_Seers[iSeer + 1], (m_iNumSeers - iSeer - 1) * sizeof(SSeer));
#endif
            m_iNumSeers--;
        }
    }
}

// 0x001d6d58: ZCheckVisible::GetSeerPosDir (156 bytes)
void ZCheckVisible::GetSeerPosDir(float *vPos, float *vDir, ZGEOM *pSeer, const float *vOffset, bool bCtrlGeom) {
    if (bCtrlGeom) {
        static_cast<ZCTRLIKLNKOBJ *>(pSeer)->GetSeerPosDir(vPos, vDir);
    } else {
        float offsetX = vOffset[0];
        float offsetY = vOffset[1];
        float offsetZ = vOffset[2];
        vPos[0] = offsetX;
        vPos[1] = offsetY;
        vPos[2] = offsetZ;
        zmath::vset(vDir, 0.0f, 0.0f, -1.0f);
        pSeer->GetRootPoint(vPos);
        pSeer->GetRootVect(vDir);
    }
}

// 0x001d6df4: ZCheckVisible::UpdateVisible (544 bytes)
OBM_FN void ZCheckVisible::UpdateVisible(uint32 lSeer, SeeableID id, bool bVisible, bool bForceMessage) {
    SSeer &Seer = m_Seers[lSeer];
    SSeerObject &SeerObject = Seer.Objects[id];
    ZSeeable &seeable = m_Seeables[id];
    if (g_lInvisible) {
        if (seeable.type == SEEABLE_Player) {
            bVisible = false;
        }
    }
    if (g_iBlind) {
        bVisible = false;
    }
    if (seeable.IsDecal()) {
        if (bVisible && !SeerObject.GetVisible()) {
            SendDecalVisible(Seer.pSeer, seeable.wDecalType, *reinterpret_cast<v3 *>(seeable.pos), id);
        }
    } else {
        uint32 data[3];
        data[0] = seeable.pSeeable->GetRef();
        data[1] = 0;
        data[2] = 0;
        if (bVisible) {
            if (seeable.type == SEEABLE_Player) {
                if (IsGeomType<ZActor>(Seer.pSeer)) {
                    ZActor *pActor = static_cast<ZActor *>(Seer.pSeer);
                    bVisible = pActor->VerifyPlayerVisible();
                }
            }
            if ((!SeerObject.GetVisible() && bVisible) || bForceMessage) {
                Seer.pSeer->SendCommand(ZMSG_ObjectVisible, data, GetBaseGeom());
            }
        } else if (SeerObject.GetVisible()) {
            Seer.pSeer->SendCommand(ZMSG_ObjectNotVisible, data, GetBaseGeom());
        }
    }
    SeerObject.SetVisible(bVisible);
}

// 0x001d7014: ZCheckVisible::PruneSeeableDecals (316 bytes)
void ZCheckVisible::PruneSeeableDecals() {
    float fTicks = g_pSysInterface->DeltaFrameTime * 60.0f;
    uint16 iTicks = static_cast<uint16>(fTicks);
    m_fDeltaTimeFraction += fTicks - iTicks;
    if (m_fDeltaTimeFraction > 1.0f) {
        m_fDeltaTimeFraction -= 1.0f;
        iTicks++;
    }
    int16 iLastDecal = 0;
    for (int16 iSeeable = 0; iSeeable <= m_iHighestSeeableDecalID; iSeeable++) {
        ZSeeable &seeable = m_Seeables[iSeeable];
        if (seeable.pSeeable != 0 && (seeable.type & SEEABLE_DecalMask) != 0) {
            seeable.wTime -= iTicks;
            if (seeable.wTime < 0) {
                RemoveSeeable(iSeeable);
            } else {
                iLastDecal = iSeeable;
            }
        }
    }
    m_iHighestSeeableDecalID = iLastDecal;
}

// 0x001d7150: ZCheckVisible::FrameUpdate (3372 bytes)
void ZCheckVisible::FrameUpdate() {
    if (!m_iNumSeers) {
        return;
    }
    V3 vSeerPos;
    V3 vSeerDir;
    TIMETYPE ttCurrentTime = g_pSysInterface->FrameTime;
    ZCellCoordinate cHighCell;
    ZCellCoordinate cLowCell;
    V3 vX;
    V3 vZ;
    zmath::vset(vX, 1.0f, 0.0f, 0.0f);
    zmath::vset(vZ, 0.0f, 0.0f, 1.0f);
    uint32 lCheckLineColi = 5;
    if (g_pSysInterface->m_lFrameCount % 10 == 0) {
        PruneSeeableDecals();
    }
    static TIMETYPE fLastUpdateTime = 0;
    int iCheckCount = 0;
    for (uint32 iMaxActorsPerFrame = 20; iMaxActorsPerFrame != 0; m_iCurrentSeer++, iMaxActorsPerFrame--) {
        static TIMETYPE fLastZero = 0;
        if (m_iCurrentSeer >= m_iNumSeers) {
            if (fLastZero == ttCurrentTime) {
                return;
            }
            fLastUpdateTime = ttCurrentTime - fLastZero;
            fLastZero = ttCurrentTime;
            ZASSERT(fLastUpdateTime < 2.0f);
            m_iCurrentSeer = 0;
        }
        SSeer &seer = m_Seers[m_iCurrentSeer];
        int32 lTimeElapsed = seer.CalculateTimeElapsed(ttCurrentTime);
        if (!lTimeElapsed) {
            continue;
        }
        if (seer.bDisabled) {
            iMaxActorsPerFrame++;
            continue;
        }
        if (iCheckCount > m_iNumSeers) {
            return;
        }
        iCheckCount++;
        if (fLastUpdateTime > 0.6f || static_cast<float>(ttCurrentTime) - fLastZero > 0.6f) {
            if (!(seer.pSeer->m_pBaseGeom->m_lControl & BASEGEOM_InDrawList)) {
                if (g_pSysInterface->FRand(0, 0) < 0.7f) {
                    iMaxActorsPerFrame++;
                    continue;
                }
            }
        }
        GetSeerPosDir(vSeerPos, vSeerDir, seer.pSeer, seer.vOffset, (seer.lFlag & SEERFLAG_CtrlLnkObj) != 0);
        MergeSignBit(vX[0], vSeerDir[0]);
        MergeSignBit(vZ[2], vSeerDir[2]);
        const ZCellCoordinate cSeerCell = m_Space.FindCell(vSeerPos);
        if (!cSeerCell.IsValid()) {
            continue;
        }
        const ZCellCoordinate cCellVisionDistance = GetDistanceInCells(seer.fVisionRange);
        ExcludeCellsByDistance(cSeerCell, cCellVisionDistance, cHighCell, cLowCell);
        ExcludeCellsByAngleToAxis(seer, vSeerDir, vX, vZ, cSeerCell, cLowCell, cHighCell);
        ZCellCoordinate cCurrentCell;
        int8 iItem;
        if (m_bResumeSeer) {
            cCurrentCell = m_cCurrentCell;
        } else {
            cCurrentCell = cLowCell;
        }
        if (g_iShowCellsForSeer >= 0) {
            g_DebugShowCells.Clear();
        }
        ZCellBitmap LastFramesVisibleCells(seer.VisibleCells);
        for (cCurrentCell.m_X = cLowCell.m_X; cCurrentCell.m_X <= cHighCell.m_X; cCurrentCell.m_X++) {
            for (cCurrentCell.m_Y = cLowCell.m_Y; cCurrentCell.m_Y <= cHighCell.m_Y; cCurrentCell.m_Y++) {
                for (cCurrentCell.m_Z = cLowCell.m_Z; cCurrentCell.m_Z <= cHighCell.m_Z; cCurrentCell.m_Z++) {
                    V3 vDir;
                    V3 vDirNorm;
                    if (!IsCellInVisionCone(cCurrentCell, vSeerPos, vSeerDir, seer.fVisionCone, seer.fVerticalVisionCone)) {
                        continue;
                    }
                    if (g_iShowCellsForSeer >= 0) {
                        g_DebugShowCells.Set(cCurrentCell);
                    }
                    LastFramesVisibleCells.Clear(cCurrentCell);
                    ZSpaceCell &cell = m_Space.GetCell(cCurrentCell);
                    int8 iNumSeeables = cell.GetNumSeeables();
                    for (iItem = 0; iItem < iNumSeeables; iItem++) {
                        SeeableID id = cell.GetSeeableID(iItem);
                        ZSeeable &seeable = m_Seeables[id];
                        SSeerObject &seerobject = seer.Objects[id];
                        if (!(seer.lVisibleTypes & seeable.type)) {
                            continue;
                        }
                        if (!seeable.IsDecal() && seeable.pSeeable == seer.pSeer) {
                            continue;
                        }
                        if (seeable.locator == Locator::Invalid) {
                            UpdateVisible(m_iCurrentSeer, id, false, false);
                        }
                        int32 lTime = seerobject.GetDeltaTime() - lTimeElapsed;
                        if (seer.lFlag & SEERFLAG_Player) {
                            lTime = 0;
                        }
                        if (lTime > 0) {
                            seerobject.SetDeltaTime(lTime);
                            continue;
                        }
                        vsub(vDir, seeable.pos, vSeerPos);
                        float fDist = vnorm(vDirNorm, vDir);
                        float fSeerVisRange = seer.fVisionRange * m_fVisionDistMultiplier;
                        if (fDist > fSeerVisRange) {
                            UpdateVisible(m_iCurrentSeer, id, false, false);
                            continue;
                        }
                        if (seeable.type == SEEABLE_GroundDecal && fDist > m_fGroundDecalMaxDistance) {
                            continue;
                        }
                        if (seeable.type == SEEABLE_WallDecal && fDist > m_fWallDecalMaxDistance) {
                            continue;
                        }
                        if (seeable.type == SEEABLE_Item && fDist > m_fItemMaxDistance) {
                            continue;
                        }
                        if (seer.fSixthSenseRange <= 0.0001220703125f
                            || (seer.fSixthSenseRange > 0.0001220703125f && fDist > seer.fSixthSenseRange)) {
                            if (ZAbs(seer.fVerticalVisionCone - 1.0f) > 0.0001220703125f) {
                                M33 m;
                                V3 v;
                                V3 w;
                                v3copy(v, vDirNorm);
                                createmat(m, vSeerDir, 0);
                                vmtmul(v, m);
                                v3copy(w, v);
                                v[1] = 0.0f;
                                vnorm(v);
                                w[0] = 0.0f;
                                vnorm(w);
                                if (v[2] < seer.fVisionCone
                                    || (w[2] < seer.fVerticalVisionCone && w[2] > -seer.fVerticalVisionCone)) {
                                    UpdateVisible(m_iCurrentSeer, id, false, false);
                                    seerobject.SetDeltaTime(0);
                                    continue;
                                }
                            } else {
                                float r = ZDot(vSeerDir, vDirNorm);
                                if (r < seer.fVisionCone) {
                                    UpdateVisible(m_iCurrentSeer, id, false, false);
                                    seerobject.SetDeltaTime(0);
                                    continue;
                                }
                            }
                        }
                        if ((seer.lFlag & SEERFLAG_Actor) && (seeable.type & m_CallbackWantedMask) && !seeable.IsDecal()) {
                            if (!static_cast<ZActor *>(seer.pSeer)->WantToLookAt(seeable.pSeeable, seeable.type)) {
                                continue;
                            }
                        }
                        COLI Coli;
                        v3copy(Coli.lp, vSeerPos);
                        v3copy(Coli.ln, vDir);
                        if (g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_NoWalk, -1, true, true)) {
                            UpdateVisible(m_iCurrentSeer, id, false, false);
                            float fTime = fDist < 1000.0f ? fDist * 0.0005f : 1.0f;
                            int32 lDeltaTime = static_cast<int32>(fTime * 60.0f);
                            if (seeable.type == SEEABLE_Player) {
                                lDeltaTime >>= 2;
                            }
                            seerobject.SetDeltaTime(lDeltaTime);
                        } else {
                            seer.VisibleCells.Set(cCurrentCell);
                            UpdateVisible(m_iCurrentSeer, id, true, false);
                            if (!seeable.IsDecal()) {
                                seerobject.SetDeltaTime(60);
                            } else {
                                seerobject.SetDeltaTime(0x7f);
                            }
                        }
                        if (--lCheckLineColi == 0) {
                            m_cCurrentCell = cCurrentCell;
                            m_iCurrentIndex = iItem + 1;
                            m_bResumeSeer = 1;
                            break;
                        }
                        iNumSeeables = cell.GetNumSeeables();
                    }
                    if (!lCheckLineColi) {
                        break;
                    }
                }
                if (!lCheckLineColi) {
                    break;
                }
            }
            if (!lCheckLineColi) {
                break;
            }
        }
        seer.lFlag &= ~SEERFLAG_Player;
        seer.ttLastTimeChecked = ttCurrentTime;
        NotifyObjectsNotInCheckedCells(seer, LastFramesVisibleCells);
        if (!lCheckLineColi) {
            return;
        }
        seer.m_cLowCell = cLowCell;
        seer.m_cHighCell = cHighCell;
        m_bResumeSeer = 0;
    }
}

// 0x001d7e7c: ZCheckVisible::NotifyObjectsNotInCheckedCells (1204 bytes)
void ZCheckVisible::NotifyObjectsNotInCheckedCells(SSeer &seer, ZCellBitmap &LastFramesVisibleCells) {
    ZCellCoordinate c;
    ZCellCoordinate lower;
    lower = seer.m_cLowCell.Shift(-1, -1, -1);
    ZCellCoordinate higher;
    higher = seer.m_cHighCell.Shift(1, 1, 1);

    for (c.m_X = lower.m_X; c.m_X <= higher.m_X; c.m_X++) {
        for (c.m_Y = lower.m_Y; c.m_Y <= higher.m_Y; c.m_Y++) {
            for (c.m_Z = lower.m_Z; c.m_Z <= higher.m_Z; c.m_Z++) {
                const bool bIsBorderCell = c.m_X == lower.m_X || c.m_X == higher.m_X
                    || c.m_Y == lower.m_Y || c.m_Y == higher.m_Y
                    || c.m_Z == lower.m_Z || c.m_Z == higher.m_Z;
                if (LastFramesVisibleCells.IsSet(c)
                    || (bIsBorderCell && !c.IsWithin(seer.m_cLowCell, seer.m_cHighCell))) {
                    ZSpaceCell &cell = m_Space.GetCell(c);
                    uint32 num = cell.GetNumSeeables();
                    for (uint8 i = 0; i < num; i++) {
                        UpdateVisible(m_iCurrentSeer, cell.GetSeeableID(i), false, false);
                    }
                }
            }
        }
    }
}

// 0x001d8330: ZCheckVisible::IsCellInVisionCone (8 bytes)
bool ZCheckVisible::IsCellInVisionCone(ZCellCoordinate &cell, float *vSeerPos, float *vSeerDir, float fVisionCone, float fVerticalVisionCone) {
    return true;
}

// 0x001d8338: ZCheckVisible::ExcludeCellsByDistance (152 bytes)
void ZCheckVisible::ExcludeCellsByDistance(const ZCellCoordinate &cSeerCell, const ZCellCoordinate &cCellVisionDistance, ZCellCoordinate &cHighCell, ZCellCoordinate &cLowCell) {
    int32 iHighX = cSeerCell.m_X + cCellVisionDistance.m_X;
    if (iHighX > ZCellCoordinate::XSEGMENTS - 1) {
        iHighX = ZCellCoordinate::XSEGMENTS - 1;
    }
    cHighCell.m_X = iHighX;
    int32 iHighY = cSeerCell.m_Y + cCellVisionDistance.m_Y;
    if (iHighY > ZCellCoordinate::YSEGMENTS - 1) {
        iHighY = ZCellCoordinate::YSEGMENTS - 1;
    }
    cHighCell.m_Y = iHighY;
    int32 iHighZ = cSeerCell.m_Z + cCellVisionDistance.m_Z;
    if (iHighZ > ZCellCoordinate::ZSEGMENTS - 1) {
        iHighZ = ZCellCoordinate::ZSEGMENTS - 1;
    }
    cHighCell.m_Z = iHighZ;
    int32 iLowX = cSeerCell.m_X - cCellVisionDistance.m_X;
    int32 iLowY = cSeerCell.m_Y - cCellVisionDistance.m_Y;
    int32 iLowZ = cSeerCell.m_Z - cCellVisionDistance.m_Z;
    if (iLowX < 0) {
        iLowX = 0;
    }
    if (iLowY < 0) {
        iLowY = 0;
    }
    if (iLowZ < 0) {
        iLowZ = 0;
    }
    cLowCell.m_X = iLowX;
    cLowCell.m_Y = iLowY;
    cLowCell.m_Z = iLowZ;
}

// 0x001d83d0: ZCheckVisible::ExcludeCellsByAngleToAxis (152 bytes)
void ZCheckVisible::ExcludeCellsByAngleToAxis(SSeer &seer, float *vSeerDir, float *vX, float *vZ, const ZCellCoordinate &cSeerCell, ZCellCoordinate &cLowCell, ZCellCoordinate &cHighCell) {
    float fDotX = ZDot(vSeerDir, vX);
    float fDotZ = ZDot(vSeerDir, vZ);
    if (fDotX < seer.fVisionCone) {
        if (vSeerDir[2] > 0.0f) {
            cLowCell.m_Z = cSeerCell.m_Z;
        } else {
            cHighCell.m_Z = cSeerCell.m_Z;
        }
    }
    if (fDotZ < seer.fVisionCone) {
        if (vSeerDir[0] > 0.0f) {
            cLowCell.m_X = cSeerCell.m_X;
        } else {
            cHighCell.m_X = cSeerCell.m_X;
        }
    }
}

// 0x001d8468: ZCheckVisible::CheckPointLoad (96 bytes)
void ZCheckVisible::CheckPointLoad(ZCheckPointBuffer &CheckPointBuffer) {
    for (uint32 iSeer = 0; iSeer < m_iNumSeers; iSeer++) {
        SSeer *pSeer = &m_Seers[iSeer];
        if (pSeer->pSeer) {
            for (uint32 iObject = 0; iObject < 200; iObject++) {
                pSeer->Objects[iObject].SetVisible(false);
            }
        }
    }
}

// 0x001d84c8: ZCheckVisible::PostLoad (328 bytes)
bool ZCheckVisible::PostLoad(ISerializerStream &stream) {
    bool b = ZEventBase::PostLoad(stream);
    if (stream.TestStreamFilter(1 << ISerializerStream::CONTENT_SavedGame)) {
        for (uint32 iSeer = 0; iSeer < m_iNumSeers; iSeer++) {
            m_Seers[iSeer].LoadSave(stream, true);
        }
        for (uint32 iSeeable = 0; iSeeable < m_iNumSeeables; iSeeable++) {
            m_Seeables[iSeeable].LoadSave(stream, true);
            if (m_Seeables[iSeeable].pSeeable) {
                m_Seeables[iSeeable].locator = m_Space.AddSeeable(m_Seeables[iSeeable].pos, iSeeable);
            }
        }
    }
    return b;
}

// 0x001d8610: ZCheckVisible::PostSave (196 bytes)
void ZCheckVisible::PostSave(ISerializerStream &stream) {
    for (uint32 iSeer = 0; iSeer < m_iNumSeers; iSeer++) {
        m_Seers[iSeer].LoadSave(stream, false);
    }
    for (uint32 iSeeable = 0; iSeeable < m_iNumSeeables; iSeeable++) {
        m_Seeables[iSeeable].LoadSave(stream, false);
    }
}

// 0x001d86d4: ZCheckVisible::SSeer::LoadSave (356 bytes)
void ZCheckVisible::SSeer::LoadSave(ISerializerStream &stream, const bool bLoading) {
    if (bLoading) {
        memset(this, 0, sizeof(SSeer));
        ttLastTimeChecked = g_pSysInterface->FrameTime;
        REF r;
        stream.Exchange("pSeer", r);
        pSeer = ZGEOM::RefToPtr(r);
    } else {
        REF r = pSeer->GetRef();
        stream.Exchange("pSeer", r);
    }
    stream.Exchange("bDisabled", bDisabled);
    stream.Exchange("lVisibleTypes", lVisibleTypes);
    stream.Exchange("fVisionRange", fVisionRange);
    stream.Exchange("fVisionCone", fVisionCone);
    stream.Exchange("fVerticalVisionCone", fVerticalVisionCone);
    stream.Exchange("fLightMultiplier", fLightMultiplier);
    stream.Exchange("fSixthSenseRange", fSixthSenseRange);
    stream.Exchange("vOffset", vOffset);
    stream.Exchange("lFlag", lFlag);
}

// 0x004462e8: ZVisibilitySpace::ZVisibilitySpace (84 bytes)
ZVisibilitySpace::ZVisibilitySpace() {}

// 0x0044633c: ZCheckVisible::GetProperties (12 bytes)
const ZPropertyInfo &ZCheckVisible::GetProperties() const {
    return Info;
}

// 0x00446348: ZCheckVisible::GetDistanceInCells (216 bytes)
ZCellCoordinate ZCheckVisible::GetDistanceInCells(const float fDist) {
    ZCellCoordinate res;
    res.m_X = static_cast<int8>(fDist / m_Space.GetCellSize()[0] + 0.5f);
    res.m_Y = static_cast<int8>(fDist / m_Space.GetCellSize()[1] + 0.5f);
    res.m_Z = static_cast<int8>(fDist / m_Space.GetCellSize()[2] + 0.5f);
    if (res.m_X < 1) {
        res.m_X = 1;
    }
    if (res.m_Y < 1) {
        res.m_Y = 1;
    }
    if (res.m_Z < 1) {
        res.m_Z = 1;
    }
    return res;
}

// 0x00446420: ZFactoryProducer<ZCheckVisible>::Create (96 bytes)
template ZBaseConRout *ZFactoryProducer<ZCheckVisible>::Create(ZROUTCLASSINFO &);

