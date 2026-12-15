#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_FURNITURE_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_FURNITURE_H

class ZGEOM;
class ZHM3Actor;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "openblood/crt.h"

enum EFurnitureType {
    CHAIR = 0,
    MOVEABLECHAIR = 1,
    BARCHAIR = 2,
    SOFA_2PERS = 3,
    SOFA_3PERS = 4,
    BED = 5
};

class ZFurniture : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend class ZHM3Actor;
public:
    struct ZBits : ZStructureBase {
        ZBits() {
            memset(this, 0, sizeof(ZBits));
        }
        bool bPulledIn;
        bool bSofaLeftSideUser;
        bool bSofaRightSideUser;
        bool bSofaCenterSideUser;
        static ZPropertyInfo Info;
    };

    ZFurniture();
    virtual ~ZFurniture();
    const ZPropertyInfo &GetProperties() const;
    void Init2();
    int32 Command(ZMSG Msg, void *pData);
    void SetPulledIn(bool bPulledIn);
    bool IsOccupied() const;
    bool IsDeadActorInsideBounds() const;
    uint8 AddUser(ZHM3Actor *pActor, float &fOffsetX);
    void RemoveUser(ZHM3Actor *pActor);
    uint8 GetType() const { return m_iType; }
    bool GetPulledIn() { return m_Bits.bPulledIn; }

    static ZPropertyInfo Info;

private:
    EFurnitureType m_iType;
    uint8 m_iMaxNumUsers;
    V3 m_vResetPos;
    uint8 m_iNumUsers;
    ZBits m_Bits;
};

typedef char check_zfurniture_size[(sizeof(void *) != 4 || (sizeof(ZFurniture) == 0x4c)) ? 1 : -1];

#endif
