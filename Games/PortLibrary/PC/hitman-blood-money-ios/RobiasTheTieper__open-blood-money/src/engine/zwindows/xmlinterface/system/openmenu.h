#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_OPENMENU_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_OPENMENU_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/audio/sounddefowner.h"

class ZGROUP;
struct ZRTString;

class ZOpenMenu : public CBaseEvent<ZGROUP> {
    friend struct cProperties;
public:
    ZOpenMenu();
    virtual ~ZOpenMenu();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual EEventPriority GetEventPriority() const;
    virtual void Init2();
    virtual void CopyData(ZEventBase *pSource);
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    static ZPropertyInfo Info;
    void GetMenuName(ZRTString &pszString);
    void SetMenuName(const ZRTString &pszString);

private:
    void Initialize();
    char m_szString[128];
    bool m_bAddZWindowsToView;
    ZSDOwner m_SoundDef;
    ZMSG m_msgOpenMessage;
    TIMETYPE m_fOpenDelay;
};

typedef char check_zopenmenu_size[(sizeof(void *) != 4 || (sizeof(ZOpenMenu) == 0xcc)) ? 1 : -1];

#endif
