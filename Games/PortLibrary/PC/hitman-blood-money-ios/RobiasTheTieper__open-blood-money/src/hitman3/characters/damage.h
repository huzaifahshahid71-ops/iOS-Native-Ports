#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_DAMAGE_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_DAMAGE_H

#include "openblood/engine_types.h"

struct _zmsg_actordamage {
    float vhitlocationx;
    float vhitlocationy;
    float vhitlocationz;
    float vhitdirectionx;
    float vhitdirectiony;
    float vhitdirectionz;
    int idamage;
    REF rowner;
    const char *shitanim;
    int ihitlink;
    int idamagetype;
    int ibigforce;
    REF rweapon;
    int ianimmode;
};

typedef _zmsg_actordamage zmsg_actordamage;

typedef char check_zmsg_actordamage_size[(sizeof(void *) != 4 || (sizeof(zmsg_actordamage) == 0x38)) ? 1 : -1];

#endif
