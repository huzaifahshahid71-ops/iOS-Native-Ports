#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_ADDRESOURCESFRONTEND_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_ADDRESOURCESFRONTEND_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZGROUP;

class ZAddResourcesFrontend : public CBaseEvent<ZGROUP> {
public:
    ZAddResourcesFrontend();
    virtual ~ZAddResourcesFrontend();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual EEventPriority GetEventPriority() const;
    virtual void Init2();
    virtual void CopyData(ZEventBase *pSource);
    static ZPropertyInfo Info;
};

class ZAddResourcesBriefing : public CBaseEvent<ZGROUP> {
public:
    ZAddResourcesBriefing();
    virtual ~ZAddResourcesBriefing();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual EEventPriority GetEventPriority() const;
    virtual void Init2();
    virtual void CopyData(ZEventBase *pSource);
    static ZPropertyInfo Info;
};

typedef char check_zaddresourcesfrontend_size[(sizeof(void *) != 4 || (sizeof(ZAddResourcesFrontend) == 0x30)) ? 1 : -1];
typedef char check_zaddresourcesbriefing_size[(sizeof(void *) != 4 || (sizeof(ZAddResourcesBriefing) == 0x30)) ? 1 : -1];

#endif
