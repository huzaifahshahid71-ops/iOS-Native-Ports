#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZCAR_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZCAR_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/shared/vehicles/zdriving.h"
#include "engine/shared/vehicles/zcarmovemodelif.h"
#include "engine/shared/vehicles/orgcarmovemodel.h"
#include "engine/shared/vehicles/pathmover.h"

struct ZCarLayoutCheck;

class ZCar : public ZDriving, public ZCarMoveModelIF {
    friend struct cProperties;
    friend struct ZCarLayoutCheck;

public:
    ZCar(const char *szName, ZBaseGeom *pBaseGeom);
    virtual ~ZCar();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CopyData(const ZGEOM *pSrcGeom);
    virtual void ClassInit();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void InitSeatIndices();
    virtual int32 NumSeats();
    virtual void ClassFrameUpdate();
    virtual const float Mass() const;
    void SetCarRootTM(const float *m, const float *p);
    void SetCarPosDir(const float *pos, const float *dir);
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;

private:
    OrgCarMoveModel m_CarMoveModel;               // 0x208
    PathMover m_PathMover;                        // 0x36c
    V3 m_vInitialPos;                             // 0x6cc
    M33 m_mInitialMat;                            // 0x6d8
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zcar_size[(sizeof(ZCar) == 0x6fc) ? 1 : -1];
typedef char check_zcar_align[(__alignof__(ZCar) == 4) ? 1 : -1];

#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
struct ZCarLayoutCheck {
    typedef char check_zcar_carmovemodel_offset[(OPENBLOOD_MEMBER_OFFSET(ZCar, m_CarMoveModel) == 0x208) ? 1 : -1];
    typedef char check_zcar_pathmover_offset[(OPENBLOOD_MEMBER_OFFSET(ZCar, m_PathMover) == 0x36c) ? 1 : -1];
    typedef char check_zcar_initialpos_offset[(OPENBLOOD_MEMBER_OFFSET(ZCar, m_vInitialPos) == 0x6cc) ? 1 : -1];
    typedef char check_zcar_initialmat_offset[(OPENBLOOD_MEMBER_OFFSET(ZCar, m_mInitialMat) == 0x6d8) ? 1 : -1];
};
#undef OPENBLOOD_MEMBER_OFFSET
#endif

#endif
