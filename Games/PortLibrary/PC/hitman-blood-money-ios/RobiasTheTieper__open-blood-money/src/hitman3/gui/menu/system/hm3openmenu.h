#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_SYSTEM_HM3OPENMENU_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_SYSTEM_HM3OPENMENU_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/audio/sounddefowner.h"
#include "common/zstl/zstlstring.h"

class ZGROUP;
class ZEventBase;
namespace RTP { struct ZPropertyInfo; }

class ZHM3OpenMenu : public CBaseEvent<ZGROUP> {
    friend struct cProperties;
public:
    ZHM3OpenMenu();
    virtual ~ZHM3OpenMenu();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual EEventPriority GetEventPriority() const;
    virtual void Init2();
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    virtual void CopyData(ZEventBase *pSource);
    static ZPropertyInfo Info;
    void ActivateMenu(const char *pszWindowName, bool bCheckForLevelList);

private:
    void Initialize();
    void GetMenuName(ZRTString &pszString);
    void SetMenuName(const ZRTString &pszString);

    zstring m_sWindowAfterTRC; // 0x30
    char m_szString[128]; // 0x3c
    bool m_bOpenReceived; // 0xbc
    bool m_bAddZWindowsToView; // 0xbd
    ZSDOwner m_SoundDef; // 0xc0
    ZMSG m_msgOpenMessage; // 0xd0
    REF m_rStartMovie; // 0xd4
    bool m_bWaitForTRCWindowClose; // 0xd8
};

typedef char check_zhm3openmenu_size[(sizeof(void *) != 4 || (sizeof(ZHM3OpenMenu) == 0xdc)) ? 1 : -1];

#endif
