#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_WINEVENT_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_WINEVENT_H

class ZWINDOW;
class ZWINGROUP;

#include "engine/geomsbase/cbaseevent.h"
#include "engine/zwindows/winevents.h"

class ZWINDOWS;

template <class T>
class CWinEvent : public CBaseEvent<T> {
public:
    virtual void Init();
    virtual int32 Command(ZMSG Msg, void *pData);
    virtual ZWINDOWS *GetSystem() const;
    virtual bool WndMessage(ZWMEVENT *pMsg);
    virtual bool OnCommand(uint32 iCommand);
    virtual bool OnMouseMove(float *vPosition);
    virtual bool OnKeyUp(uint32 lKey);
    virtual bool OnKeyDown(uint32 lKey);
    virtual bool OnKeyPress(uint32 lKey);
    virtual bool OnFocusReceived(REF rPrevFocus);
    virtual bool OnFocusLost(REF rNextFocus);
    virtual bool OnClick(float fx, float fy);
    virtual bool OnWindowOpen(REF rPrevWindow, bool bPush);
    virtual bool OnWindowClose(REF rNextWindow, bool bPush);
    virtual bool OnSliderChange(REF rSlider, uint32 iValue);
    virtual bool OnFocusChanged(REF rPrev, REF rNext);
};

#endif
