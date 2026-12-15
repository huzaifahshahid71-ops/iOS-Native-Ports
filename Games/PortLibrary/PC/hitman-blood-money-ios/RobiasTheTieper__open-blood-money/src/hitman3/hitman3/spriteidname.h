#ifndef OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_SPRITEIDNAME_H
#define OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_SPRITEIDNAME_H

#include "openblood/engine_types.h"
#include "hitman3/characters/hm3items.h"
#include "engine/drawing/zprimcontrolbase.h"

struct SSpriteIdName {
    EOSD_SPRITE_ID eSpriteId;
    const char *szName;
    uint32 iDrawMode;
    bool bDrawLast;
    SPRITETYPE eSpriteType;
};

typedef char check_sspriteidname_size[(sizeof(void *) != 4 || (sizeof(SSpriteIdName) == 0x14)) ? 1 : -1];

extern SSpriteIdName g_asSpriteIdName[17];
extern SSpriteIdName g_InvalidSprite;

#endif
