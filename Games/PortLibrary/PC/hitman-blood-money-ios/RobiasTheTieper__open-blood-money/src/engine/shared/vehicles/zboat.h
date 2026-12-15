#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZBOAT_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZBOAT_H

#include "engine/shared/vehicles/zsailing.h"
#include "engine/shared/vehicles/zboatmovemodelif.h"
#include "engine/shared/vehicles/boatmovemodel.h"
#include "engine/shared/vehicles/pathmover.h"

class ZBoat : public ZSailing, public ZBoatMoveModelIF {
public:
    ZBoat(const char *szName, ZBaseGeom *pBaseGeom);
    virtual ~ZBoat();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void InitRootTM(const float *mRootMat, const float *vRootPos);
    virtual void CopyData(const ZGEOM *pSrcGeom);
    virtual void ClassInit();
    virtual void InitSeatIndices();
    virtual int32 NumSeats();
    virtual const float Mass() const;
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;

private:
    ZBoatMoveModel m_BoatMoveModel;              // 0x1e0
    PathMover m_PathMover;                       // 0x26c
    V3 m_vInitialPos;                            // 0x5cc
    M33 m_mInitialMat;                           // 0x5d8
};

typedef char check_zboat_size[(sizeof(void *) != 4 || (sizeof(ZBoat) == 0x5fc)) ? 1 : -1];

#endif
