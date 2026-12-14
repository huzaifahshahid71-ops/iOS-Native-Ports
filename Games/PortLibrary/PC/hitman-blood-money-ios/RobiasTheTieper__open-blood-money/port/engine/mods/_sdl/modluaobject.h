#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODLUAOBJECT_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODLUAOBJECT_H

#include "openblood/engine_types.h"

namespace RTP {
struct cNode;
}

enum EModPropKind {
    MOD_PROP_OTHER,
    MOD_PROP_FLOAT,
    MOD_PROP_INT,
    MOD_PROP_UINT,
    MOD_PROP_BOOL,
    MOD_PROP_UINT8,
    MOD_PROP_INT8,
    MOD_PROP_INT16,
    MOD_PROP_UINT16,
    MOD_PROP_COLOR,
    MOD_PROP_AUDIOREF,
    MOD_PROP_MSG,
    MOD_PROP_TIME,
    MOD_PROP_STRING,
    MOD_PROP_FILENAME,
    MOD_PROP_GEOMREF,
    MOD_PROP_REFTAB,
    MOD_PROP_REFTAB32,
    MOD_PROP_PTR_GEOM,
    MOD_PROP_PTR_GROUP,
    MOD_PROP_PTR_ACTOR,
    MOD_PROP_PTR_ROOM,
    MOD_PROP_PTR_ITEM,
    MOD_PROP_PTR_WEAPON,
    MOD_PROP_FLOATS,
    MOD_PROP_INTS,
    MOD_PROP_UINTS,
    MOD_PROP_GEOMREFS,
    MOD_PROP_ENUM,
    MOD_PROP_VBOOL,
    MOD_PROP_VFLOAT,
    MOD_PROP_VINT,
    MOD_PROP_VUINT,
    MOD_PROP_VCOLOR,
    MOD_PROP_VGEOMREF,
    MOD_PROP_VFLOAT3,
    MOD_PROP_VFLOAT4,
    MOD_PROP_VFLOAT9,
    MOD_PROP_VSTRING
};

struct SModProperty {
    const RTP::cNode *pNode;
    const char *pszClass;
    const char *pszName;
    const char *pszType;
    uint8 eKind;
    uint8 lCount;
    bool bNoGetter;
    bool bNoSetter;
};

extern const SModProperty g_aModProperties[];
extern const int32 g_lModPropertyCount;

#endif
