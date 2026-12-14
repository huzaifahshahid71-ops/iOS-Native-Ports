#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_HM3COVERLIST_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_HM3COVERLIST_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/pathfinder4/pf4interface.h"
#include "hitman3/background/hm3coverpoint.h"

class ZGEOM;

class ZHM3CoverList : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZHM3CoverList();
    virtual ~ZHM3CoverList();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual void PostSave(ISerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init();
    virtual void CopyData(ZEventBase *pSource);
    virtual void TimeUpdate();
    int IsPointInOccupiedList(int indx);
    bool AddOccupiedCover(int indx);
    bool RemoveOccupiedCover(int indx);
    void ReleaseCoversOccupiedBy(ZGEOM *pOwner);
    void OccupyCover(int indx, REF rOwner, REF rThreat);
    void ReleaseCover(int indx);
    int getCoversIndexesAroundPos(float *pos, float fMaxDistance, int maxIndexes, int *indx);
    int GetPissCoverIndx(REF rMe, float fMaxDistance);
    int GetBestCoverIndx(REF rMe, REF rThreat, float fMaxDistance, eDirection eDir);
    int GetBestCoverIndx(REF rMe, float *threatPos, float fMaxDistance, eDirection eDir, ZGEOM *pThreatGeom);
    ZHM3CoverPoint *GetCoverPoint(int indx);

    static ZPropertyInfo Info;

private:
    ZHM3CoverPoint **m_pPointList;          // 0x30
    ZHM3CoverPoint *m_pAllocatedPoints[4];  // 0x34
    int m_iCoverPoints;                     // 0x44
    PF4::ZMetaNode *m_pPFNodes;            // 0x48
    int m_iPFCoverTypeId;                   // 0x4c
    int m_aOccupiedCovers[50];              // 0x50
    int m_iOccupiedCovers;                  // 0x118
    int m_iUpdateCounter;                   // 0x11c
};

typedef char check_zhm3coverlist_size[(sizeof(void *) != 4 || (sizeof(ZHM3CoverList) == 0x120)) ? 1 : -1];

#endif
