#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZMESSAGE_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZMESSAGE_H

#include "engine/serializerlib/ext_zmsg.h"

// Payload of the explosion splash message: the splash direction and the
// damage it carries.
struct SSplashDamageInfo {
    V3 vDir;
    float fDamage;
};

#endif
