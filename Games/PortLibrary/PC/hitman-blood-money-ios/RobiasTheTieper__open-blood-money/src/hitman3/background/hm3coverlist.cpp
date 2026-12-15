#include "engine/system/_ps2/dot.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/pathfinder4/pf4interface.h"
#include "hitman3/background/hm3coverlist.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/pathfinder4/tracker.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/ztreegroup.h"
#include "engine/eventsbase/coli.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/zstdlib/zmath.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/shared/v3copy.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/fastboxcoli.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zstring.h"

enum eCornerType {
    CORNER = 0,
    N1 = 1,
    N2 = 2,
    INVALID = 3
};

enum EType {
    CT_CORNER = 0,
    CT_CYLINDER = 1,
    CT_COVER = 2,
    CT_LOW = 3,
    CT_LAST = 4
};

struct STempCover {
    V3 vPos;
    EType eType;
    V3 n1;
    V3 n2;
    union {
        float fRadius;
        eCornerType eCorner;
    };
};

class ZHM3CoverFinder {
public:
    ZHM3CoverFinder();
    STempCover *GetCovers();
    void CountCoverTypes(int32 *aCoverCounts);
    int32 FindCovers();

private:
    int32 CreateCornerCoverFromMaster(ZGEOM *pGeom, STempCover *pDest, bool bCheckCover) const;
    int32 CreateCornerCover(ZGEOM *pGeom, STempCover *pDest) const;
    int32 CreateCylindricalCover(ZGEOM *pGeom, STempCover *pDest) const;
    int32 CreateBoxCover(ZGEOM *pGeom, STempCover *pDest, bool bCheckCover) const;
    bool ShootIntoGround(float *pos) const;
    eCornerType CheckCornerCover(float *pos, float *normal1, float *normal2, bool bCheckCover) const;
    void CalculateCheckDirections(V3 *direction, float *mat, float *vSize, float *vUp) const;

    STempCover m_aTempCovers[2048];
    int32 m_iNumCovers;
};

typedef char check_stempcover_size[(sizeof(void *) != 4 || (sizeof(STempCover) == 0x2c)) ? 1 : -1];
typedef char check_zhm3coverfinder_size[(sizeof(void *) != 4 || (sizeof(ZHM3CoverFinder) == 0x16004)) ? 1 : -1];

template <> void ISerializerStream::Exchange<int>(const char *name, int32 &data);
template <> void ISerializerStream::Exchange<unsigned int>(const char *name, uint32 &data);

ZROUTCLASSINFO ZGEOM_CoverList_ClassInfo("ZGEOM_CoverList", sizeof(ZHM3CoverList), 0,
    "CoverList", "ZGEOM", 0, ZEventBase::ROUTCASE_TimeUpdate | ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZHM3CoverList> ZHM3CoverList_Producer("ZGEOM_CoverList", ZGEOM_CoverList_ClassInfo);
ZFactoryProducer<ZHM3CoverList> ZHM3CoverList_Producer2("CoverList", ZGEOM_CoverList_ClassInfo);

// 0x002e822c: ZHM3CoverList::ZHM3CoverList (76 bytes)
ZHM3CoverList::ZHM3CoverList() {
    m_iCoverPoints = 0;
    m_pPFNodes = 0;
    m_iOccupiedCovers = 0;
    m_iUpdateCounter = 0;
    memset(m_pAllocatedPoints, 0, sizeof(m_pAllocatedPoints));
}

// 0x002e8278: ZHM3CoverList::~ZHM3CoverList (136 bytes)
ZHM3CoverList::~ZHM3CoverList() {
    delete m_pPFNodes;
    m_pPFNodes = 0;
    int i = 0;
    do {
        delete[] m_pAllocatedPoints[i];
        m_pAllocatedPoints[i] = 0;
        i++;
    } while (i < 4);
}

// 0x002e8300: ZHM3CoverList::~ZHM3CoverList (152 bytes)

// 0x002e8398: ZHM3CoverList::CopyData (8 bytes)
void ZHM3CoverList::CopyData(ZEventBase *pSource) {}

// 0x002e83a0: ZHM3CoverList::Init (1252 bytes)
void ZHM3CoverList::Init() {
    ZHM3CoverFinder Finder;
    int32 aCoverCounts[CT_LAST];
    m_iCoverPoints = Finder.FindCovers();
    Finder.CountCoverTypes(aCoverCounts);
    if (m_iCoverPoints > 0) {
        m_pPointList = new ZHM3CoverPoint *[m_iCoverPoints];
    } else {
        m_pPointList = 0;
    }
    STempCover *pTempCovers = Finder.GetCovers();
    ZHM3CoverCorner *pCornerCovers = 0;
    if (aCoverCounts[CT_CORNER]) {
        pCornerCovers = new ZHM3CoverCorner[aCoverCounts[CT_CORNER]];
    }
    m_pAllocatedPoints[CT_CORNER] = pCornerCovers;
    ZHM3CylindricalCover *pCylinderCovers = 0;
    if (aCoverCounts[CT_CYLINDER]) {
        pCylinderCovers = new ZHM3CylindricalCover[aCoverCounts[CT_CYLINDER]];
    }
    m_pAllocatedPoints[CT_CYLINDER] = pCylinderCovers;
    ZHM3CoverPoint *pCovers = 0;
    if (aCoverCounts[CT_COVER]) {
        pCovers = new ZHM3CoverPoint[aCoverCounts[CT_COVER]];
    }
    m_pAllocatedPoints[CT_COVER] = pCovers;
    ZHM3LowCover *pLowCovers = 0;
    if (aCoverCounts[CT_LOW]) {
        pLowCovers = new ZHM3LowCover[aCoverCounts[CT_LOW]];
    }
    m_pAllocatedPoints[CT_LOW] = pLowCovers;
    for (int i = 0; i < m_iCoverPoints; i++) {
        switch (pTempCovers[i].eType) {
        case CT_CORNER:
            pCornerCovers->Init(pTempCovers[i].vPos, pTempCovers[i].n1, pTempCovers[i].n2, static_cast<ZHM3CoverCorner::eCornerType>(pTempCovers[i].eCorner));
            m_pPointList[i] = pCornerCovers;
            pCornerCovers++;
            break;
        case CT_CYLINDER:
            pCylinderCovers->Init(pTempCovers[i].vPos, pTempCovers[i].fRadius);
            m_pPointList[i] = pCylinderCovers;
            pCylinderCovers++;
            break;
        case CT_COVER:
            pCovers->Init(pTempCovers[i].vPos, pTempCovers[i].n1, pTempCovers[i].n2);
            m_pPointList[i] = pCovers;
            pCovers++;
            break;
        case CT_LOW:
            pLowCovers->Init(pTempCovers[i].vPos, pTempCovers[i].n1, pTempCovers[i].n2);
            m_pPointList[i] = pLowCovers;
            pLowCovers++;
            break;
        default:
            ZDebugBreak();
            break;
        }
    }
    m_pPFNodes = m_iCoverPoints ? new PF4::ZMetaNode[m_iCoverPoints] : 0;
    PF4::ZInterface *pPathFinder = g_pEngineData->m_pPathfinder4Data;
    m_iPFCoverTypeId = pPathFinder->GetMetaId();
    for (int i = 0; i < m_iCoverPoints; i++) {
        PF4::ZMetaNode metaNode;
        metaNode.m_Type = m_iPFCoverTypeId;
        metaNode.m_Data = reinterpret_cast<void *>(i);
        m_pPFNodes[i] = metaNode;
        PF4::ZLocation loc;
        pPathFinder->MapLocation(m_pPointList[i]->m_vPos, loc);
        pPathFinder->AddNode(&m_pPFNodes[i], loc);
    }
    if (m_iCoverPoints > 0) {
        GetHM3GameData()->m_rCoverList = m_Ref;
    }
}

// 0x002e8884: ZHM3CoverList::TimeUpdate (168 bytes)
void ZHM3CoverList::TimeUpdate() {
    if (m_iOccupiedCovers == 0) {
        DeactivateTimeUpdate();
        return;
    }
    for (int i = 0; i < 3; i++) {
        ZHM3CoverPoint *point = m_pPointList[m_aOccupiedCovers[m_iUpdateCounter]];
        point->CheckCover();
        m_iUpdateCounter++;
        if (m_iUpdateCounter >= m_iOccupiedCovers) {
            m_iUpdateCounter = 0;
            return;
        }
    }
}

// 0x002e892c: ZHM3CoverList::OccupyCover (160 bytes)
void ZHM3CoverList::OccupyCover(int indx, REF rOwner, REF rThreat) {
    ZGEOM *pOwner = ZGEOM::RefToPtr(rOwner);
    ZGEOM *pThreat = ZGEOM::RefToPtr(rThreat);
    ZHM3CoverPoint *pCover = m_pPointList[indx];
    if (pCover) {
        ReleaseCoversOccupiedBy(pOwner);
        if (AddOccupiedCover(indx)) {
            pCover->OccupyCover(pOwner, pThreat);
        }
    }
}

// 0x002e89cc: ZHM3CoverList::ReleaseCoversOccupiedBy (136 bytes)
void ZHM3CoverList::ReleaseCoversOccupiedBy(ZGEOM *pOwner) {
    for (int i = 0; i < m_iOccupiedCovers; i++) {
        int iPoint = m_aOccupiedCovers[i];
        if (m_pPointList[iPoint]->GetOwner() == pOwner) {
            ReleaseCover(iPoint);
        }
    }
}

// 0x002e8a54: ZHM3CoverList::ReleaseCover (76 bytes)
void ZHM3CoverList::ReleaseCover(int indx) {
    ZHM3CoverPoint *pCover = m_pPointList[indx];
    if (pCover && RemoveOccupiedCover(indx)) {
        pCover->ReleaseCover();
    }
}

// 0x002e8aa0: ZHM3CoverList::IsPointInOccupiedList (60 bytes)
int ZHM3CoverList::IsPointInOccupiedList(int indx) {
    for (int i = 0; i < m_iOccupiedCovers; i++) {
        if (m_aOccupiedCovers[i] == indx) {
            return i;
        }
    }
    return -1;
}

// 0x002e8adc: ZHM3CoverList::AddOccupiedCover (128 bytes)
bool ZHM3CoverList::AddOccupiedCover(int indx) {
    bool bAdded = false;
    if (IsPointInOccupiedList(indx) == -1 && m_iOccupiedCovers <= 48) {
        if (m_iOccupiedCovers == 0) {
            ActivateTimeUpdate(0.0f);
        }
        m_aOccupiedCovers[m_iOccupiedCovers++] = indx;
        bAdded = true;
    }
    return bAdded;
}

// 0x002e8b5c: ZHM3CoverList::RemoveOccupiedCover (96 bytes)
bool ZHM3CoverList::RemoveOccupiedCover(int indx) {
    int iIndex = IsPointInOccupiedList(indx);
    bool bRemoved = true;
    if (iIndex != -1) {
        m_aOccupiedCovers[iIndex] = m_aOccupiedCovers[m_iOccupiedCovers - 1];
        m_iOccupiedCovers--;
    } else {
        bRemoved = false;
    }
    return bRemoved;
}

// 0x002e8bbc: ZHM3CoverList::GetPissCoverIndx (320 bytes)
int ZHM3CoverList::GetPissCoverIndx(REF rMe, float fMaxDistance) {
    ZGEOM *pMe = ZGEOM::RefToPtr(rMe);
    if (!pMe) {
        return -1;
    }
    V3 myPos;
    pMe->GetWorldPosition(myPos);
    PF4::ZLocation m_MapLocation;
    g_pEngineData->m_pPathfinder4Data->MapLocation(myPos, m_MapLocation);
    ZEntityTracker::ZResult results[40];
    uint32 num = g_pEngineData->m_pEntityTracker->GetClosest(m_MapLocation, results, 40, fMaxDistance, m_iPFCoverTypeId);
    int bestIndx = -1;
    float fMinDist = fMaxDistance;
    for (uint32 i = 0; i < num; i++) {
        if (results[i].pNode->m_Type != m_iPFCoverTypeId) {
            continue;
        }
        ZHM3CoverPoint *point = m_pPointList[static_cast<int>(reinterpret_cast<uintptr>(results[i].pNode->m_Data))];
        if (point->GetCoverType() != eCOVERCORNER && point->GetCoverType() != eCOVERCYLINDER) {
            continue;
        }
        if (results[i].fDistance < fMinDist) {
            fMinDist = results[i].fDistance;
            bestIndx = static_cast<int>(reinterpret_cast<uintptr>(results[i].pNode->m_Data));
        }
    }
    return bestIndx;
}

// 0x002e8cfc: ZHM3CoverList::GetBestCoverIndx (612 bytes)
int ZHM3CoverList::GetBestCoverIndx(REF rMe, float *threatPos, float fMaxDistance, eDirection eDir, ZGEOM *pThreatGeom) {
    ZGEOM *pMe = ZGEOM::RefToPtr(rMe);
    if (!pMe) {
        return -1;
    }
    V3 myPos;
    pMe->GetWorldPosition(myPos);
    PF4::ZLocation m_MapLocation;
    g_pEngineData->m_pPathfinder4Data->MapLocation(myPos, m_MapLocation);
    ZEntityTracker::ZResult results[40];
    uint32 num = g_pEngineData->m_pEntityTracker->GetClosest(m_MapLocation, results, 40, fMaxDistance, m_iPFCoverTypeId);
    V3 up;
    up[0] = 0.0f;
    up[2] = 0.0f;
    up[1] = 1.0f;
    int bestPointIndx = -1;
    float fBest = -1.0f;
    for (uint32 i = 0; i < num; i++) {
        if (results[i].pNode->m_Type != m_iPFCoverTypeId) {
            continue;
        }
        ZHM3CoverPoint *point = m_pPointList[static_cast<int>(reinterpret_cast<uintptr>(results[i].pNode->m_Data))];
        if (point->GetOwner()) {
            continue;
        }
        if (!point->IsCover(threatPos)) {
            continue;
        }
        if (eDir != eDirection_ANY) {
            if (eDir == eDirection_TOWARDS) {
                if (!point->IsCoverBetween(myPos, threatPos)) {
                    continue;
                }
            }
            if (eDir == eDirection_AWAY) {
                if (!point->IsCoverAwayFromThreat(myPos, threatPos)) {
                    continue;
                }
            }
            if (eDir == eDirection_FLANKING) {
                if (!point->IsCoverFlankingThreat(myPos, threatPos, pThreatGeom)) {
                    continue;
                }
            }
        }
        float q = point->GetQuality(threatPos) * (1.0f - results[i].fDistance / fMaxDistance);
        if (q > fBest && q > 0.1f) {
            fBest = q;
            bestPointIndx = static_cast<int>(reinterpret_cast<uintptr>(results[i].pNode->m_Data));
        }
    }
    return bestPointIndx;
}

// 0x002e8f60: ZHM3CoverList::GetBestCoverIndx (192 bytes)
int ZHM3CoverList::GetBestCoverIndx(REF rMe, REF rThreat, float fMaxDistance, eDirection eDir) {
    ZGEOM *pThreat = ZGEOM::RefToPtr(rThreat);
    if (!rMe || !pThreat) {
        return -1;
    }
    V3 threatPos;
    pThreat->GetWorldPosition(threatPos);
    int iBest = GetBestCoverIndx(rMe, threatPos, fMaxDistance, eDir, pThreat);
    if (iBest != -1) {
        OccupyCover(iBest, rMe, rThreat);
    }
    return iBest;
}

// 0x002e9020: ZHM3CoverList::getCoversIndexesAroundPos (584 bytes)
int ZHM3CoverList::getCoversIndexesAroundPos(float *pos, float fMaxDistance, int maxIndexes, int *indx) {
    PF4::ZLocation m_MapLocation;
    g_pEngineData->m_pPathfinder4Data->MapLocation(pos, m_MapLocation);
    ZEntityTracker::ZResult results[40];
    uint32 num = g_pEngineData->m_pEntityTracker->GetClosest(m_MapLocation, results, 40, fMaxDistance, m_iPFCoverTypeId);
    int nPoints = 0;
    float LowestQual = 10.0f;
    int LowestQualIndex = 0;
    for (uint32 i = 0; i < num; i++) {
        if (results[i].pNode->m_Type != m_iPFCoverTypeId) {
            continue;
        }
        ZHM3CoverPoint *point = m_pPointList[static_cast<int>(reinterpret_cast<uintptr>(results[i].pNode->m_Data))];
        if (point->GetOwner()) {
            continue;
        }
        if (!point->IsCover(pos)) {
            continue;
        }
        if (nPoints < maxIndexes) {
            indx[nPoints++] = static_cast<int>(reinterpret_cast<uintptr>(results[i].pNode->m_Data));
            float q = point->GetQuality(pos);
            if (q < LowestQual) {
                LowestQual = q;
                LowestQualIndex = nPoints - 1;
            }
        } else {
            float q = point->GetQuality(pos);
            if (LowestQual < q) {
                indx[LowestQualIndex] = static_cast<int>(reinterpret_cast<uintptr>(results[i].pNode->m_Data));
                LowestQual = 10.0f;
                for (int j = 0; j < maxIndexes; j++) {
                    float fQuality = m_pPointList[indx[j]]->GetQuality(pos);
                    if (fQuality < LowestQual) {
                        LowestQual = fQuality;
                        LowestQualIndex = j;
                    }
                }
            }
        }
    }
    return nPoints;
}

// 0x002e9268: ZHM3CoverList::GetCoverPoint (20 bytes)
ZHM3CoverPoint *ZHM3CoverList::GetCoverPoint(int indx) {
    return m_pPointList[indx];
}

// 0x002e927c: ZHM3CoverList::PostLoad (304 bytes)
bool ZHM3CoverList::PostLoad(ISerializerStream &stream) {
    bool bRet = ZEventBase::PostLoad(stream);
    if (stream.IsSavedGame()) {
        stream.Exchange("m_iOccupiedCovers", m_iOccupiedCovers);
        for (int i = 0; i < m_iOccupiedCovers; i++) {
            REF r;
            stream.Exchange("OccupiedCoverIndx", m_aOccupiedCovers[i]);
            stream.Exchange("rOwner", r);
            m_pPointList[m_aOccupiedCovers[i]]->m_pOwner = ZGEOM::RefToPtr(r);
            stream.Exchange("rThreat", r);
            m_pPointList[m_aOccupiedCovers[i]]->m_pThreat = ZGEOM::RefToPtr(r);
        }
    }
    return bRet;
}

// 0x002e93ac: ZHM3CoverList::PostSave (272 bytes)
void ZHM3CoverList::PostSave(ISerializerStream &stream) {
    if (stream.IsSavedGame()) {
        stream.Exchange("m_iOccupiedCovers", m_iOccupiedCovers);
        for (int i = 0; i < m_iOccupiedCovers; i++) {
            REF r;
            stream.Exchange("OccupiedCoverIndx", m_aOccupiedCovers[i]);
            r = m_pPointList[m_aOccupiedCovers[i]]->m_pOwner->GetRef();
            stream.Exchange("rOwner", r);
            r = m_pPointList[m_aOccupiedCovers[i]]->m_pThreat->GetRef();
            stream.Exchange("rThreat", r);
        }
    }
}

// 0x002e94bc: ZHM3CoverFinder::ZHM3CoverFinder (44 bytes)
ZHM3CoverFinder::ZHM3CoverFinder() {
    m_iNumCovers = 0;
    memset(m_aTempCovers, 0, sizeof(m_aTempCovers));
}

// 0x002e94e8: ZHM3CoverFinder::FindCovers (656 bytes)
int32 ZHM3CoverFinder::FindCovers() {
    const ZBaseGeom *pBaseGeom = g_pEngineData->m_pRoot->m_pBaseGeom;
    while (pBaseGeom) {
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        const char *szName = pGeom->Name();
        if (striwcmp(szName, "*cover_corner*") == 0) {
            int32 iCreated = CreateCornerCoverFromMaster(pGeom, &m_aTempCovers[m_iNumCovers], striwcmp(szName, "*nocheck*") != 0);
            m_iNumCovers += iCreated;
            if (iCreated) {
                pGeom->Hide(true);
            } else {
                V3 pos1;
                V3 pos2;
                V3 posText;
                vreset(pos1);
                pGeom->GetRootPoint(pos1);
                CopyV3(pos2, pos1);
                CopyV3(posText, pos1);
                pos1[1] = pos1[1] - 1000.0f;
                posText[1] = posText[1] + 150.0f;
                pos2[1] = pos2[1] + 1000.0f;
            }
            pGeom->Hide(true);
        }
        if (striwcmp(szName, "*covercorner*") == 0) {
            int32 iCreated = CreateCornerCover(pGeom, &m_aTempCovers[m_iNumCovers]);
            m_iNumCovers += iCreated;
            if (iCreated) {
                pGeom->Hide(true);
            }
        } else if (striwcmp(szName, "*covercylinder*") == 0) {
            int32 iCreated = CreateCylindricalCover(pGeom, &m_aTempCovers[m_iNumCovers]);
            m_iNumCovers += iCreated;
            if (iCreated) {
                pGeom->Hide(true);
            }
        } else if (striwcmp(szName, "*coverbox*") == 0) {
            int32 iCreated = CreateBoxCover(pGeom, &m_aTempCovers[m_iNumCovers], striwcmp(szName, "*nocheck*") != 0);
            m_iNumCovers += iCreated;
            if (iCreated) {
                pGeom->Hide(true);
            }
        }
        g_pEngineData->m_pRoot->RecurGetNext(&pBaseGeom);
    }
    return m_iNumCovers;
}

// 0x002e9778: ZHM3CoverFinder::CountCoverTypes (148 bytes)
void ZHM3CoverFinder::CountCoverTypes(int32 *aCoverCounts) {
    memset(aCoverCounts, 0, CT_LAST * sizeof(int32));
    for (int32 i = 0; i < m_iNumCovers; i++) {
        aCoverCounts[m_aTempCovers[i].eType]++;
    }
}

// 0x002e980c: ZHM3CoverFinder::GetCovers (8 bytes)
STempCover *ZHM3CoverFinder::GetCovers() {
    return m_aTempCovers;
}

// 0x002e9814: ZHM3CoverFinder::CreateCornerCoverFromMaster (1140 bytes)
int32 ZHM3CoverFinder::CreateCornerCoverFromMaster(ZGEOM *pGeom, STempCover *pDest, bool bCheckCover) const {
    V3 vBox;
    M33 mBox;
    V3 checkPos[2];
    V3 checkDir[2];
    V3 height;
    pGeom->GetRootTM(mBox, vBox);
    zmath::vset(height, 0.0f, 50.0f, 0.0f);
    vaddscalar(checkPos[0], vBox, &mBox[3], 50.0f);
    vadd(checkPos[0], height);
    vscalar(checkDir[0], &mBox[6], 50.0f);
    vaddscalar(checkPos[0], checkPos[0], checkDir[0], -0.1f);
    vaddscalar(checkPos[1], vBox, &mBox[6], 50.0f);
    vadd(checkPos[1], height);
    vscalar(checkDir[1], &mBox[3], 50.0f);
    vaddscalar(checkPos[1], checkPos[1], checkDir[1], -0.1f);
    COLI rColi;
    bool bColi[2];
    if (bCheckCover) {
        rColi.m_bBothSides = false;
        for (int i = 0; i < 2; i++) {
            vcopy(rColi.lp, checkPos[i]);
            vcopy(rColi.ln, checkDir[i]);
            rColi.t = 1.0f;
            bColi[i] = g_pEngineData->m_pRoot->ChkLineColi(&rColi, GT_StdObjs, COLIMASK_Background, -1, true, false);
            if (bColi[i]) {
                rColi.Normal(checkDir[i]);
                ZGEOM *pGeomCOLI = ZGEOM::RefToPtr(rColi.ColiRef);
                pGeomCOLI->GetRootVect(checkDir[i]);
                checkDir[i][1] = 0.0f;
                vnorm(checkDir[i]);
                vaddscalar(checkPos[i], rColi.lp, rColi.ln, rColi.t);
            }
        }
    } else {
        for (int i = 0; i < 2; i++) {
            bColi[i] = true;
            checkDir[i][1] = 0.0f;
            vnorm(checkDir[i]);
        }
    }
    if (bColi[0] && bColi[1]) {
        V3 temp;
        vsub(temp, checkPos[0], checkPos[1]);
        vaddscalar(checkPos[0], checkPos[1], checkDir[0], ZDot(temp, checkDir[0]) + 10.0f);
        vaddscalar(checkPos[0], checkPos[0], checkDir[1], 10.0f);
        if (ShootIntoGround(checkPos[0])) {
            if (checkPos[0][1] > vBox[1] + 10.0f) {
                return 0;
            }
            eCornerType type = CheckCornerCover(checkPos[0], checkDir[0], checkDir[1], bCheckCover);
            if (type != INVALID) {
                pDest->eType = CT_CORNER;
                pDest->eCorner = type;
                vcopy(pDest->vPos, checkPos[0]);
                vcopy(pDest->n1, checkDir[0]);
                vcopy(pDest->n2, checkDir[1]);
                return 1;
            }
        }
    }
    return 0;
}

// 0x002e9c88: ZHM3CoverFinder::CreateCornerCover (1360 bytes)
int32 ZHM3CoverFinder::CreateCornerCover(ZGEOM *pGeom, STempCover *pDest) const {
    COLI rColi;
    V3 vBox;
    V3 vUp;
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    M33 mBox;
    mreset(mBox);
    pGeom->GetRootMat(mBox);
    pGeom->GetCen(vBox);
    pGeom->GetRootPoint(vBox);
    rColi.m_bBothSides = false;
    V3 vSize;
    pGeom->GetSize(vSize);
    V3 vDirection[4];
    bool bColi[4] = { false, false, false, false };
    CalculateCheckDirections(vDirection, mBox, vSize, vUp);
    V3 vLn[4];
    V3 vNormal[4];
    int iCollisions = 0;
    int iCoversCreated = 0;
    for (int i = 0; i < 4; i++) {
        vadd(rColi.lp, vBox, vDirection[i]);
        vcopy(rColi.ln, vDirection[i]);
        vneg(rColi.ln);
        rColi.t = 1.0f;
        bColi[i] = g_pEngineData->m_pRoot->ChkLineColi(&rColi, GT_StdObjs, 0xff, -1, true, false);
        if (bColi[i]) {
            iCollisions++;
            vscalar(vLn[i], rColi.ln, rColi.t - 1.0f);
            rColi.Normal(vNormal[i]);
            ZGEOM *pGeomCOLI = ZGEOM::RefToPtr(rColi.ColiRef);
            pGeomCOLI->GetRootVect(vNormal[i]);
            vNormal[i][1] = 0.0f;
            vnorm(vNormal[i]);
            V3 temp;
            V3 temp2;
            vadd(temp, rColi.lp, rColi.ln);
            vadd(temp, vBox, vLn[i]);
            vaddscalar(temp2, temp, vNormal[i], 20.0f);
        } else {
            V3 temp;
            vadd(temp, rColi.lp, rColi.ln);
        }
    }
    if (iCollisions < 2) {
        return 0;
    }
    iCoversCreated = 0;
    for (int i = 0; i < 2; i++) {
        if (bColi[i]) {
            V3 cornerPos1;
            V3 cornerPos2;
            vadd(cornerPos1, vBox, vLn[i]);
            for (int j = 2; j < 4; j++) {
                if (bColi[j]) {
                    V3 temp;
                    vadd(temp, vBox, vLn[j]);
                    vsub(temp, temp, cornerPos1);
                    if (ZDot(temp, vNormal[i]) > 0.0f) {
                        continue;
                    }
                    vadd(cornerPos2, cornerPos1, vLn[j]);
                    vaddscalar(cornerPos2, cornerPos2, vNormal[i], 5.0f);
                    vaddscalar(cornerPos2, cornerPos2, vNormal[j], 5.0f);
                    if (ShootIntoGround(cornerPos2)) {
                        eCornerType type = CheckCornerCover(cornerPos2, vNormal[i], vNormal[j], true);
                        if (type != INVALID) {
                            pDest[iCoversCreated].eType = CT_CORNER;
                            pDest[iCoversCreated].eCorner = type;
                            vcopy(pDest[iCoversCreated].vPos, cornerPos2);
                            vcopy(pDest[iCoversCreated].n1, vNormal[i]);
                            vcopy(pDest[iCoversCreated].n2, vNormal[j]);
                            iCoversCreated++;
                        }
                    }
                }
            }
        }
    }
    return iCoversCreated;
}

// 0x002ea1d8: ZHM3CoverFinder::CreateCylindricalCover (1276 bytes)
int32 ZHM3CoverFinder::CreateCylindricalCover(ZGEOM *pGeom, STempCover *pDest) const {
    COLI rColi;
    V3 vBox;
    V3 vUp;
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    M33 mBox;
    mreset(mBox);
    pGeom->GetRootMat(mBox);
    pGeom->GetCen(vBox);
    pGeom->GetRootPoint(vBox);
    rColi.m_bBothSides = true;
    vcopy(rColi.lp, vBox);
    V3 vSize;
    pGeom->GetSize(vSize);
    V3 vDirection[4];
    bool bColi[4] = { false, false, false, false };
    CalculateCheckDirections(vDirection, mBox, vSize, vUp);
    V3 vLn[4];
    for (int i = 0; i < 2; i++) {
        vcopy(rColi.ln, vDirection[i]);
        rColi.t = 1.0f;
        bColi[i] = g_pEngineData->m_pRoot->ChkLineColi(&rColi, GT_StdObjs, COLIMASK_Background, -1, true, false);
        if (bColi[i]) {
            vscalar(vLn[i], rColi.ln, rColi.t);
        }
    }
    V3 p1;
    V3 p2;
    vadd(p1, rColi.lp, vLn[0]);
    vadd(p2, rColi.lp, vLn[1]);
    vadd(rColi.lp, p1, p2);
    vscalar(rColi.lp, 0.5f);
    float radius1 = vdist(p1, p2) * 0.5f;
    for (int i = 2; i < 4; i++) {
        vcopy(rColi.ln, vDirection[i]);
        rColi.t = 1.0f;
        bColi[i] = g_pEngineData->m_pRoot->ChkLineColi(&rColi, GT_StdObjs, COLIMASK_Background, -1, true, false);
        if (!bColi[i]) {
            return 0;
        }
        vscalar(vLn[i], rColi.ln, rColi.t);
    }
    vadd(p1, rColi.lp, vLn[2]);
    vadd(p2, rColi.lp, vLn[3]);
    V3 pos;
    vadd(pos, p1, p2);
    vscalar(pos, 0.5f);
    float radius = vdist(p1, p2) * 0.5f;
    radius = ZMAX(radius, radius1);
    V3 size;
    zmath::vset(size, radius + 5.0f, 100.0f, radius + 5.0f);
    vnorm(vLn[2]);
    V3 temp;
    vaddscalar(temp, pos, vLn[2], radius + 30.0f);
    if (!ShootIntoGround(temp)) {
        return 0;
    }
    temp[1] = temp[1] + size[1] + 15.0f;
    temp[0] = pos[0];
    temp[2] = pos[2];
    char aColiData[16384];
    ZCollisionBox *pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(aColiData, sizeof(aColiData));
    pCollisionBox->SetBox(mBox, temp, size);
    pCollisionBox->GetStrips(COLIMASK_Background);
    uint32 lNrStripsNear = pCollisionBox->StripCount();
    zmath::vset(size, radius + ZHM3CylindricalCover::m_sfCylCoverDist, 100.0f, radius + ZHM3CylindricalCover::m_sfCylCoverDist);
    pCollisionBox->SetBox(mBox, temp, size);
    pCollisionBox->GetStrips(COLIMASK_Background);
    uint32 lNrStripsWide = pCollisionBox->StripCount();
    ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
    if (lNrStripsNear != lNrStripsWide) {
        return 0;
    }
    pDest->eType = CT_CYLINDER;
    vcopy(pDest->vPos, pos);
    pDest->fRadius = radius;
    return 1;
}

// 0x002ea6d4: ZHM3CoverFinder::CreateBoxCover (1808 bytes)
int32 ZHM3CoverFinder::CreateBoxCover(ZGEOM *pGeom, STempCover *pDest, bool bCheckCover) const {
    V3 vBox;
    V3 vUp;
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    M33 mBox;
    mreset(mBox);
    pGeom->GetRootMat(mBox);
    pGeom->GetCen(vBox);
    pGeom->GetRootPoint(vBox);
    V3 vSize;
    pGeom->GetSize(vSize);
    bool bHigh;
    if (vSize[1] < 50.0f) {
        bHigh = false;
    } else {
        bHigh = true;
    }
    float distFromBox = 55.0f;
    V3 vCoverPos[4];
    vaddscalar(vCoverPos[0], vBox, &mBox[0], vSize[2] + distFromBox);
    vaddscalar(vCoverPos[1], vBox, &mBox[0], -(vSize[2] + distFromBox));
    vaddscalar(vCoverPos[2], vBox, &mBox[6], vSize[0] + distFromBox);
    vaddscalar(vCoverPos[3], vBox, &mBox[6], -(vSize[0] + distFromBox));
    PF4::ZInterface *pPathFinder = g_pEngineData->m_pPathfinder4Data;
    ZFastBoxColi FastBox(0.0f, 0x20);
    V3 vCheckBoxSize;
    zmath::vset(vCheckBoxSize, 45.0f, bHigh ? 90.0f : 65.0f, 45.0f);
    int32 iCoversCreated = 0;
    float fCoverWidth = 90.0f;
    for (int i = 0; i < 4; i++) {
        V3 vShiftDirection;
        float s;
        if (i < 2) {
            if (vSize[0] < 45.0f) {
                continue;
            }
            s = vSize[0] * 2.0f;
            vcopy(vShiftDirection, &mBox[6]);
        } else {
            if (vSize[2] < 45.0f) {
                continue;
            }
            s = vSize[2] * 2.0f;
            vcopy(vShiftDirection, &mBox[0]);
        }
        int nCovers = static_cast<int>(s / fCoverWidth);
        vaddscalar(vCoverPos[i], vCoverPos[i], vShiftDirection, -nCovers * fCoverWidth * 0.5f);
        vaddscalar(vCoverPos[i], vCoverPos[i], vShiftDirection, -45.0f);
        for (int j = 0; j < nCovers; j++) {
            vaddscalar(vCoverPos[i], vCoverPos[i], vShiftDirection, 90.0f);
            if (!ShootIntoGround(vCoverPos[i])) {
                continue;
            }
            if (!pPathFinder->PositionInside(vCoverPos[i])) {
                continue;
            }
            if (vBox[1] - vCoverPos[i][1] <= vSize[1] * 0.9f) {
                continue;
            }
            V3 temp;
            vcopy(temp, vCoverPos[i]);
            temp[1] += vCheckBoxSize[1] + 15.0f;
            FastBox.SetBox(temp, mBox, vCheckBoxSize, true);
            if (FastBox.GetNumFaces() != 0) {
                continue;
            }
            V3 checkDir[4];
            vscalar(checkDir[0], &mBox[0], -100.0f);
            vscalar(checkDir[1], &mBox[0], 100.0f);
            vscalar(checkDir[2], &mBox[6], -100.0f);
            vscalar(checkDir[3], &mBox[6], 100.0f);
            V3 n1;
            vcopy(n1, checkDir[i]);
            vnorm(n1);
            V3 n2;
            if (bCheckCover) {
                COLI rColi;
                vcopy(rColi.lp, vCoverPos[i]);
                rColi.m_bBothSides = true;
                rColi.lp[1] += bHigh ? 80.0f : 45.0f;
                vcopy(rColi.ln, checkDir[i]);
                rColi.ln[1] = 0.0f;
                rColi.t = 1.0f;
                if (!g_pEngineData->m_pRoot->ChkLineColi(&rColi, GT_StdObjs, COLIMASK_Background | COLIMASK_NoWalk, -1, true, false)) {
                    continue;
                }
                vcopy(rColi.lp, vCoverPos[i]);
                rColi.lp[1] += bHigh ? 145.0f : 85.0f;
                vscalar(rColi.ln, 2.0f);
                rColi.t = 1.0f;
                if (g_pEngineData->m_pRoot->ChkLineColi(&rColi, GT_StdObjs, COLIMASK_Background | COLIMASK_NoWalk, -1, true, false)) {
                    continue;
                }
                vcopy(n1, rColi.ln);
                vnorm(n1);
            }
            V3 axis;
            zmath::vset(axis, 0.0f, -1.0471975f, 0.0f);
            vrot(n1, axis);
            zmath::vset(axis, 0.0f, 2.094395f, 0.0f);
            vrot(n2, n1, axis);
            if (bHigh) {
                pDest[iCoversCreated].eType = CT_COVER;
                vcopy(pDest[iCoversCreated].vPos, vCoverPos[i]);
                vcopy(pDest[iCoversCreated].n1, n1);
                vcopy(pDest[iCoversCreated].n2, n2);
                iCoversCreated++;
            } else {
                pDest[iCoversCreated].eType = CT_LOW;
                vcopy(pDest[iCoversCreated].vPos, vCoverPos[i]);
                vcopy(pDest[iCoversCreated].n1, n1);
                vcopy(pDest[iCoversCreated].n2, n2);
                iCoversCreated++;
            }
        }
    }
    return iCoversCreated;
}

// 0x002eade4: ZHM3CoverFinder::ShootIntoGround (212 bytes)
bool ZHM3CoverFinder::ShootIntoGround(float *pos) const {
    float fDown = -30.0f;
    COLI rColi;
    rColi.lp[0] = pos[0];
    rColi.lp[2] = pos[2];
    rColi.lp[1] = pos[1] - fDown;
    rColi.m_bBothSides = true;
    zmath::vset(rColi.ln, 0.0f, fDown, 0.0f);
    vscalar(rColi.ln, 6.0f);
    if (g_pEngineData->m_pRoot->ChkLineColi(&rColi, GT_StdObjs, COLIMASK_Sight, -1, true, false)) {
        v3copy(pos, rColi.cp);
        return true;
    }
    return false;
}

// 0x002eaeb8: ZHM3CoverFinder::CheckCornerCover (1052 bytes)
eCornerType ZHM3CoverFinder::CheckCornerCover(float *pos, float *normal1, float *normal2, bool bCheckCover) const {
    V3 boxPos;
    V3 topboxPos;
    V3 coverCenterPos;
    V3 size;
    V3 topboxsize;
    V3 centerSize;
    float dist = ZHM3CoverCorner::m_sfCornerDist * 0.5f;
    M33 mBox;
    char aColiData[65536];

    zmath::vset(size, dist, 80.0f, dist);
    vaddscalar(boxPos, pos, normal1, dist);
    vaddscalar(boxPos, boxPos, normal2, -dist);
    boxPos[1] += size[1] + 10.0f;
    createmat(mBox, normal1, 0);
    v3copy(topboxsize, size);
    topboxsize[1] *= 0.5f;
    v3copy(topboxPos, boxPos);
    topboxPos[1] += topboxsize[1];
    vaddscalar(coverCenterPos, pos, normal1, -dist);
    vaddscalar(coverCenterPos, coverCenterPos, normal2, -dist);
    v3copy(centerSize, topboxsize);
    centerSize[1] *= 0.5f;
    coverCenterPos[1] = topboxPos[1] - centerSize[1];
    ZCollisionBox *pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(aColiData, 0x10000);
    if (bCheckCover) {
        for (int i = 0; i < 2; i++) {
            pCollisionBox->SetBox(mBox, coverCenterPos, centerSize);
            pCollisionBox->GetStrips(COLIMASK_Background);
            if (!pCollisionBox->CheckBoxCollision(mBox, coverCenterPos, centerSize)) {
                ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
                return INVALID;
            }
            coverCenterPos[1] += centerSize[1] * 2.0f;
        }
    }
    bool n1BoxOk = true;
    bool n1TopBoxOk = true;
    pCollisionBox->SetBox(mBox, boxPos, size);
    pCollisionBox->GetStrips(COLIMASK_Background);
    if (pCollisionBox->CheckBoxCollision(mBox, boxPos, size)) {
        n1BoxOk = false;
        n1TopBoxOk = pCollisionBox->CheckBoxCollision(mBox, topboxPos, topboxsize) == 0;
    }
    vaddscalar(boxPos, pos, normal2, dist);
    vaddscalar(boxPos, normal1, -dist);
    boxPos[1] += size[1] + 10.0f;
    createmat(mBox, normal2, 0);
    v3copy(topboxPos, boxPos);
    topboxPos[1] += topboxsize[1];
    bool n2BoxOk = true;
    bool n2TopBoxOk = true;
    pCollisionBox->SetBox(mBox, boxPos, size);
    pCollisionBox->GetStrips(COLIMASK_Background);
    if (pCollisionBox->CheckBoxCollision(mBox, boxPos, size)) {
        n2BoxOk = false;
        n2TopBoxOk = pCollisionBox->CheckBoxCollision(mBox, topboxPos, topboxsize) == 0;
    }
    ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
    if (!n1BoxOk && !n2BoxOk)
        return INVALID;
    if (n1BoxOk && n2BoxOk)
        return CORNER;
    if (n1BoxOk && n2TopBoxOk)
        return N1;
    if (n2BoxOk && n1TopBoxOk)
        return N2;
    return INVALID;
}

// 0x002eb2d4: ZHM3CoverFinder::CalculateCheckDirections (292 bytes)
void ZHM3CoverFinder::CalculateCheckDirections(V3 *direction, float *mat, float *vSize, float *vUp) const {
    float dot = ZDot(mat, vUp);
    int iDir1;
    if (0.01f < dot * dot)
        iDir1 = 3;
    else
        iDir1 = 0;
    float fSize1 = vSize[2];
    dot = ZDot(&mat[6], vUp);
    int iDir2;
    if (0.01f < dot * dot)
        iDir2 = 3;
    else
        iDir2 = 6;
    float fSize2 = vSize[0];
    vscalar(direction[0], &mat[iDir1], fSize1);
    vscalar(direction[1], direction[0], -1.0f);
    vscalar(direction[2], &mat[iDir2], fSize2);
    vscalar(direction[3], direction[2], -1.0f);
}

// 0x002eb3f8: __static_initialization_and_destruction_0 (616 bytes)

// 0x002eb660: global constructors keyed to ZGEOM_CoverList_ClassInfo (28 bytes)

// 0x002eb67c: global destructors keyed to ZGEOM_CoverList_ClassInfo (28 bytes)

// 0x0045ed58: ZHM3CoverList::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CoverList::GetProperties() const {
    return Info;
}

// 0x0045ed64: ZFactoryProducer<ZHM3CoverList>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3CoverList>::Create(ZROUTCLASSINFO &);

