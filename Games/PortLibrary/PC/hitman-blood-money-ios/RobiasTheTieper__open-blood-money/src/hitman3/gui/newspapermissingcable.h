#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_NEWSPAPERMISSINGCABLE_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_NEWSPAPERMISSINGCABLE_H

#include "openblood/engine_types.h"
#include "engine/zwindows/winevent.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }

class ZNewsPaperMissingCable : public CWinEvent<ZWINGROUP> {
    friend struct cProperties;
public:
    ZNewsPaperMissingCable();
    ~ZNewsPaperMissingCable();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();

    virtual bool OnCommand(uint32 iCommand);
    virtual bool OnWindowOpen(REF rPrevWindow, bool bPush);
private:
    REF m_rCustomFrame; // 0x30
    REF m_rButtonText; // 0x34
};

typedef char check_znewspapermissingcable_size[(sizeof(void *) != 4 || (sizeof(ZNewsPaperMissingCable) == 0x38)) ? 1 : -1];

#endif
