#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_M13POSCONTROLLER_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_M13POSCONTROLLER_H

class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

class ZM13PosController : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZM13PosController();
    virtual ~ZM13PosController();
    const ZPropertyInfo &GetProperties() const;
    int GetIndex(ZGEOM *pActor);
    void AddActor(ZGEOM *pActor);
    void RemoveActor(ZGEOM *pActor);
    void AdjustPosToPathfinder(float *pos);
    void GetPosition(ZGEOM *pActor, float *pos);

    static ZPropertyInfo Info;

private:
    ZGEOM *m_aActors[10];
    int m_iNrOfActors;
};

typedef char check_zm13poscontroller_size[(sizeof(void *) != 4 || (sizeof(ZM13PosController) == 0x5c)) ? 1 : -1];

#endif
