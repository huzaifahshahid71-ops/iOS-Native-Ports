#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_WINEVENTS_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_WINEVENTS_H

#include "openblood/engine_types.h"

union _evdata {
    uint32 _uint;
    int32 _int;
    float _float;

    _evdata() {}
    _evdata(unsigned int value) { _uint = value; }
    _evdata(int value) { _int = value; }
    _evdata(float value) { _float = value; }
    _evdata(const _evdata &other) { _uint = other._uint; }
    operator uint32() const { return _uint; }
    operator int32() const { return _int; }
    operator float() const { return _float; }
    operator double() const { return _float; }
    operator bool() const { return _uint != 0; }
    bool operator!=(const _evdata e) const { return _uint != e._uint; }
#if !defined(OPENBLOOD_TARGET_PS2)
    _evdata(REF value) { _uint = static_cast<uint32>(value); }
    operator REF() const { return _uint; }
#endif
};

enum ZWM_MESSAGE {
    ZWM_COMMAND = 1,
    ZWM_MOUSEMOVE = 2,
    ZWM_KEYDOWN = 4,
    ZWM_KEYREPEAT = 8,
    ZWM_KEYUP = 16,
    ZWM_FOCUSRECEIVED = 32,
    ZWM_FOCUSLOST = 64,
    ZWM_CLICK = 128,
    ZWM_WINDOWOPEN = 256,
    ZWM_WINDOWCLOSE = 512,
    ZWN_FIRSTNOTIFY = 65536,
    ZWN_SLIDERCHANGE = 65536,
    ZWN_SCROLLBARCHANGE = 524288,
    ZWN_FOCUSCHANGED = 1048576,
    ZWN_STATECHANGED = 2097152
};

struct ZWMEVENT {
    REF Target;          // 0x00
    ZWM_MESSAGE Message; // 0x04
    _evdata Param1;      // 0x08
    _evdata Param2;      // 0x0c
    bool Return;         // 0x10
};

typedef char check_zwmevent_size[(sizeof(void *) != 4 || (sizeof(ZWMEVENT) == 0x14)) ? 1 : -1];

#endif
