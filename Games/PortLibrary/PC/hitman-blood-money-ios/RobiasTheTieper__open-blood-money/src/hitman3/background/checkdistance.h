#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CHECKDISTANCE_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CHECKDISTANCE_H

class ISerializerStream;

#include "engine/geomsbase/cbaseevent.h"
class ZGEOM;
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"

struct ZCheckDistanceLayoutCheck;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZCheckDistance : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend struct ZCheckDistanceLayoutCheck;

public:
    virtual ~ZCheckDistance();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgDeactivate;
    void Init();
    bool PostLoad(ISerializerStream &stream);
    ZCheckDistance();
    void CopyData(ZEventBase *pSource);
    void TimeUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void ZeroBit(int32 nBitIdx, int32 &BitField);
    void SetBit(int32 nBitIdx, int32 &BitField);
    bool GetBit(int32 nBitIdx, int32 &BitField);

private:
    REFTAB m_TrackedObjects;       // 0x30 references this event reacts to
    float m_fXZDistance;           // 0x4c activation radius in the ground plane
    float m_fYDistance;            // 0x50 activation radius along the vertical
    int32 m_nInside;               // 0x54 number of tracked objects inside
    bool m_bActive;                // 0x58 whether activation was reported
    unsigned char unknown_059[3];  // 0x59 alignment
};

typedef char check_checkdistance_size[(sizeof(void *) != 4 || (sizeof(ZCheckDistance) == 0x5c)) ? 1 : -1];
typedef char check_checkdistance_align[(sizeof(void *) != 4 || (__alignof__(ZCheckDistance) == 4)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
struct ZCheckDistanceLayoutCheck {
    typedef char check_checkdistance_trackedobjects_offset[((unsigned int)&(((ZCheckDistance *)0)->m_TrackedObjects) == 0x30) ? 1 : -1];
    typedef char check_checkdistance_xzdistance_offset[((unsigned int)&(((ZCheckDistance *)0)->m_fXZDistance) == 0x4c) ? 1 : -1];
    typedef char check_checkdistance_ydistance_offset[((unsigned int)&(((ZCheckDistance *)0)->m_fYDistance) == 0x50) ? 1 : -1];
    typedef char check_checkdistance_inside_offset[((unsigned int)&(((ZCheckDistance *)0)->m_nInside) == 0x54) ? 1 : -1];
    typedef char check_checkdistance_active_offset[((unsigned int)&(((ZCheckDistance *)0)->m_bActive) == 0x58) ? 1 : -1];
};
#endif

#endif
