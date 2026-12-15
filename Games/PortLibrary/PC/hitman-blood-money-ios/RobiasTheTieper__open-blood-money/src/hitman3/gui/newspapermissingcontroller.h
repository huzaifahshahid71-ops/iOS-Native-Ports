#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_NEWSPAPERMISSINGCONTROLLER_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_NEWSPAPERMISSINGCONTROLLER_H

#include "openblood/engine_types.h"
#include "engine/zwindows/winevent.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }

class ZNewsPaperMissingController : public CWinEvent<ZWINGROUP> {
    friend struct cProperties;
public:
    ZNewsPaperMissingController();
    ~ZNewsPaperMissingController();
    const ZPropertyInfo &GetProperties() const;
    bool OnWindowClose(REF rNextWindow, bool bPop);
    static ZPropertyInfo Info;
    void Init();

    virtual int32 Command(ZMSG Msg, void *pData);
    virtual bool OnKeyPress(uint32 lKey);
    virtual bool OnWindowOpen(REF rPrevWindow, bool bPush);
private:
    REF m_rCustomFrame; // 0x30
    bool m_bOpen; // 0x34
    bool m_bMissingCable; // 0x35
    unsigned char unknown_036[2];
};

typedef char check_znewspapermissingcontroller_size[(sizeof(void *) != 4 || (sizeof(ZNewsPaperMissingController) == 0x38)) ? 1 : -1];

#endif
