#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ENVSAMPLER_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ENVSAMPLER_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

enum UPDATE_FREQUENCY {
    UF_ONCE = 0,
    UF_SLOW = 1,
    UF_FAST = 2
};

class ZEnvSampler : public ZSTDOBJ {
public:
    ZEnvSampler(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZEnvSampler();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *pZGeom);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

    uint32 m_lIdentifier;               // 0x10
    float m_fCameraFar;                 // 0x14
    float m_fFogNear;                   // 0x18
    float m_fFogFar;                    // 0x1c
    unsigned int m_lFogColor;           // 0x20
    UPDATE_FREQUENCY m_eUpdateFrequency; // 0x24
    bool m_bCurrentRoomOnly;            // 0x28
};

typedef char check_zenvsampler_size[(sizeof(void *) != 4 || (sizeof(ZEnvSampler) == 0x2c)) ? 1 : -1];

#endif
