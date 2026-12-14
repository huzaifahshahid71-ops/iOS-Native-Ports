#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ZELEVATORBOUND_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ZELEVATORBOUND_H

#include "openblood/engine_types.h"
#include "openblood/eglobaltreetype.h"
#include "engine/geomsbase/zstdobj.h"

class ISerializerStream;

struct ZELEVATORBOUNDLayoutCheck;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZELEVATORBOUND : public ZSTDOBJ {
    friend struct ZELEVATORBOUNDLayoutCheck;
public:
    ZELEVATORBOUND(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZELEVATORBOUND();
    virtual void CalcCenSize();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    eGlobalTreeType GetBoundTreeType();
    bool PostLoad(ISerializerStream &stream);

private:
    bool m_bHasTopBox;     // 0x0f, in the tail padding of ZGEOM
    V3 m_vTopBoxSize;      // 0x10
    V3 m_vTopBoxCenter;    // 0x1c
};

typedef char check_zelevatorbound_size[(sizeof(void *) != 4 || (sizeof(ZELEVATORBOUND) == 0x28)) ? 1 : -1];
typedef char check_zelevatorbound_align[(sizeof(void *) != 4 || (__alignof__(ZELEVATORBOUND) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZELEVATORBOUNDLayoutCheck {
    typedef char check_zelevatorbound_basegeom_offset[((unsigned int)&(((ZELEVATORBOUND *)0)->m_pBaseGeom) == 0x4) ? 1 : -1];
    typedef char check_zelevatorbound_topboxsize_offset[((unsigned int)&(((ZELEVATORBOUND *)0)->m_vTopBoxSize) == 0x10) ? 1 : -1];
    typedef char check_zelevatorbound_topboxcenter_offset[((unsigned int)&(((ZELEVATORBOUND *)0)->m_vTopBoxCenter) == 0x1c) ? 1 : -1];
};
#endif

#endif
