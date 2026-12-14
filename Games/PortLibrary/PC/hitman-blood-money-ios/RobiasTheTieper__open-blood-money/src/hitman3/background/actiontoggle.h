#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ACTIONTOGGLE_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ACTIONTOGGLE_H

class ZAction;
class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

class ZActionToggle : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZActionToggle();
    virtual ~ZActionToggle();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void TimeUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void End();
    void ToggleAction();

    static ZPropertyInfo Info;

private:
    ZRTString m_sActionName1;
    ZRTString m_sActionName2;
    ZMSG m_msg1;
    ZMSG m_msg2;
    float m_fDelay;
    ZAction *m_pAction;
    bool m_bAction1Active;
    float m_fToggleTime;
    REF m_rReceiver;
};

typedef char check_zactiontoggle_size[(sizeof(void *) != 4 || (sizeof(ZActionToggle) == 0x50)) ? 1 : -1];

#endif
