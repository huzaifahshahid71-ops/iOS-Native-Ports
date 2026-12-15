#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_MIRRORINTACT_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_MIRRORINTACT_H

#include "openblood/engine_types.h"
#include "engine/eventsbase/checkinside.h"

class ZMirrorIntact : public CCheckInside {
    friend struct cProperties;
public:
    ZMirrorIntact();
    virtual ~ZMirrorIntact();
    const ZPropertyInfo &GetProperties() const;
    void Init2();
    virtual void SendMessage(ZMSG Msg);

    static ZPropertyInfo Info;

private:
    REF m_rMirror;
    bool m_bMirrorBroken;
    bool m_bHaveShotActivate;
};

typedef char check_zmirrorintact_size[(sizeof(void *) != 4 || (sizeof(ZMirrorIntact) == 0x54)) ? 1 : -1];

#endif
